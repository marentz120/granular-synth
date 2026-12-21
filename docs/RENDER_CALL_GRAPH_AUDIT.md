# Render Call-Graph Audit — R1 Audio Engine

**Date:** 2026-12-21  
**Render-path source snapshot:** PR #49 head `2ea325364b1e61acbbee97b5f3382b16fd966712`.  
**Current documentation/tooling snapshot:** PR #51 head `73c41616bf9a2e0b4a134581c8d7c8423da8b544`.  
**Status:** Static source audit with an explicit change-impact record; not a real-time-safety certification.

## 0. Audit scope and subsequent changes

The call graph and work-bound findings below were inspected against the production Render implementation at PR #49. PR #50 adds a preparation-only PCM validator, its tests, and the first mechanical source-token guard; its diff does not change the production Render implementation. PR #51 extends that guard and updates this audit/documentation; it also does not change DSP, Sampler, Granular, ownership, or Render behavior. Accordingly, the call-graph findings remain applicable to the unchanged Render implementation, while the guard inventory below reflects PR #51. This is not a claim that every production source file was re-audited at PR #51 HEAD.

The PCM validator must remain in Loader/Housekeeping preparation and must never be called from Render. The token guard remains a spelling-based regression check, not a substitute for call-graph review or platform/runtime evidence.

## 1. Audited entry and call graph

The current synchronous path is:

```text
process_audio_block
  └─ FourLayerAudioEngine::operator()
      └─ FourLayerAudioEngine::process
          ├─ validate caller scratch extents
          ├─ collect 18 maximum scratch/output ranges and reject overlap
          ├─ for each of four layers
          │   ├─ SamplerPlaybackCursor::next_frame
          │   │   ├─ CubicHermiteInterpolator::read / read_periodic / read_mirrored
          │   │   └─ SamplerPlaybackCursor::advance
          │   ├─ SamplerLayer::render_add
          │   │   └─ SamplerVoice::render_add
          │   │       ├─ SamplerPlaybackCursor::next_frame
          │   │       └─ AdsrEnvelope::next_sample
          │   └─ GranularLayer::render_add
          │       └─ GranularVoice::render_add
          │           ├─ spawn_grain (when scheduler reaches its boundary)
          │           ├─ CubicHermiteInterpolator::read_periodic
          │           └─ AdsrEnvelope::next_sample
          ├─ copy/mono-center layer outputs
          └─ sum four layers into the main output

If the processor reports failure, process_audio_block clears active channels in the main and four layer output buses before returning.
```

## 2. Direct source findings

The inspected production methods use stack values, fixed std::array storage, borrowed std::span views, arithmetic, bounded loops, std::fill/std::copy, and floating-point math. No direct calls to heap allocation/deallocation, mutexes, waits, file I/O, console output or logging were found in the inspected Render call graph.

The new gs.realtime_core_guard adds a conservative source-token regression scan for common blocking, I/O, logging and C allocation APIs. It complements, but does not replace, this audit. The inventory was expanded under DEC-070 to include additional standard synchronization primitives (shared locks, condition_variable_any, jthread, barrier, latch, counting_semaphore and atomic wait/notify), explicit C++ new/delete, aligned allocation entry points and syslog calls. The expanded scan remains spelling-based and is not a proof against aliases, wrappers, indirect calls or platform APIs.

## 3. Work bounds and unresolved constraints

| Area | Current bound | Remaining qualification |
|---|---|---|
| Layer traversal | Exactly four layers | Product scope fixed by R1 |
| Scratch/output range checks | At most 18 ranges; pairwise comparison | Fixed small bound |
| Frames per call | RenderCapacity supplied by caller | No approved product maximum |
| Sampler voices per layer | Caller-owned span length | Finite for a prepared instance, but no approved global maximum |
| Granular voices per layer | Caller-owned span length | Finite for a prepared instance, but no approved global maximum |
| Grains per voice | Caller-owned span length | Finite for a prepared instance, but no approved global maximum |
| Granular per-frame accumulation | Every rendered frame scans the full `grain_storage_` span for each active GranularVoice | Render work scales with frames × grain capacity, including inactive slots |
| Granular spawn search | Linear scan of grain storage for the first inactive slot | Occurs on each scheduled spawn; cost scales with supplied grain capacity |
| Granular retirement/reset | `clear_runtime` scans the full grain storage | Can occur from Render when the envelope completes; adds a capacity-scaled cleanup pass |
| Interpolation / loop phase | Fixed arithmetic plus std::fmod | Platform libm timing has not been measured |
| Failure silencing | At most five buses × two channels | Fixed by the bus contract |

The code is structurally finite for a prepared instance because its spans have fixed extents during the call. It does not yet have approved numeric maxima for voices, grains, frames or aggregate work. Therefore no worst-case execution-time or CPU-headroom claim can be made.

For a `GranularLayer` with `V` prepared voices, `F` frames in the current block, and `Gᵢ` grain slots in voice `i`, the current render traversal performs a full grain-span scan on every frame of every voice. Its dominant grain-iteration term is therefore proportional to `F × ΣGᵢ` (or `O(F × V × G)` when capacities are uniform), even when most slots are inactive. Scheduled spawn searches and release-completion cleanup add further capacity-scaled passes. These are finite for a prepared instance, but the API currently admits caller-supplied capacities without product maxima; no WCET or CPU-headroom claim follows from finiteness alone.

## 4. Real-time evidence limits

- RtGuard detects selected global C++ new/delete activity only.
- The new source-token guard detects a limited set of common API spellings. It can miss aliases, wrappers, indirect calls, platform APIs, syscalls and behavior inside system libraries.
- Neither guard proves the absence of all allocation, deallocation, locks, waits, I/O or unbounded work.
- No target-hardware timing, worst-case execution-time, CPU-load, denormal, priority-inversion or device-callback measurements were performed by this audit.
- The audit does not establish that borrowed sample/window/scratch memory has correct ownership in every future host integration; callers must keep it valid for the full render lifetime.

## 5. Prioritized follow-up

1. **Capacity admission:** define and validate prepared-instance admission limits only after reference-hardware measurements and owner approval. Until then, caller-supplied capacities remain explicit and no product budget is invented.
2. **Granular retirement cost:** evaluate an active-index structure or another bounded retirement representation to avoid scanning the entire grain pool on a release-completion path. Any replacement must preserve deterministic behavior and be tested against current golden outputs.
3. **Platform evidence:** add supported-platform checks for allocation families and synchronization/blocking APIs beyond selected global new/delete instrumentation.
4. **Performance harness:** measure Sampler, Granular and four-layer worst-case candidates on the approved reference machine before asserting CPU feasibility.
5. **Ownership integration:** connect prepared sample assets to the existing generation publication/retirement path before any file decoder or device callback is introduced.

## 6. Audit conclusion

No direct forbidden API call was identified in the inspected production Render path. The remaining material risk is not an observed mutex or allocation; it is the absence of approved numeric admission limits and measured worst-case cost, plus incomplete coverage of indirect/platform APIs. Keep the complete RT-safety gate open until those items have evidence.

This document is an engineering audit record, not a claim of full RT safety or product acceptance.
