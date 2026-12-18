# GRANULAR SYNTH — Implementation Status

**Updated:** 2026-12-18  
**Owner approvals:** DEC-061, DEC-062 and DEC-063 approved by Adam on 2026-12-15.  
**Active implementation line:** `implementation/sampler-loop-release-v0`.  
**Execution boundary:** macOS Standalone, framework-independent C++20 core only.

## Current state

The owner authorized incremental R1 audio-engine implementation under DEC-068. PR #32 begins the engine with immutable sample views and cubic interpolation primitives. PR #33 adds a single-head Sampler playback cursor with one-shot, wrap and bounce modes. PR #35 adds a bounded granular voice kernel. PR #36 integrates prepared Sampler/Granular kernels into four layer outputs and a master mix. PR #37 adds a caller-capacity SamplerLayer with sample-frame ADSR, note-on/off and deterministic note rejection when the voice pool is full.

The Phase 3 documentation consolidation was merged to main in PR #20. The implementation stack now contains the standalone C++20 foundation (PR #25), runtime lifecycle model (PR #28), SPSC ownership transfer (PR #29), bounded activation/shutdown coordinator (PR #30), and framework-independent Audio Path block contract (PR #31). PRs #25 and #28–#31 remain separate Draft pull requests; none has been merged or released.

## Implemented in PR #25

- C++20 framework-independent `gs_core` interface target.
- Shared compiler warning policy and warnings-as-errors CI presets.
- Floating-point compiler constraints; no claim of engine-level determinism.
- Mechanical no-framework include guard for public core headers.
- Test-only global `new`/`delete` RtGuard instrumentation; not a real-time-safety proof.
- CMake Debug/Release presets and macOS 15 CI workflow.
- Core value types: `FrameCount`, `SampleOffset`, `Generation`, `LayerIndex`, `SampleRate`.
- Borrowed mono/stereo audio bus views with extent validation.
- Borrowed `ProcessBlockView` envelope with main/layer input/output views.
- `RenderCapacity` with caller-supplied maximum and exact generation validation.
 
## Implemented in PR #28–#31

- PR #28 / DEC-064: value-only generation lifecycle state model with legal-transition validation.
- PR #29 / DEC-065: fixed-capacity SPSC ownership-transfer queue with release/acquire ordering, producer ownership preservation on full, and concurrent stress coverage.
- PR #30 / DEC-066: one-active/one-pending activation coordinator, bounded Render-boundary work, retirement backpressure, stop acknowledgment and quiescent shutdown handoff.
- PR #30 verification: 50,000-generation concurrent producer/render/housekeeping stress test; exactly-once destruction ledger; Linux ThreadSanitizer.
- PR #31 / DEC-067: header-only Audio Path entry utility around ProcessBlockView; noexcept processor contract; deterministic silence on processor failure; zero-frame no-op behavior; selected allocation instrumentation.


## Test targets

Eighteen CTest entries are registered:
- `gs.build_smoke`
- `gs.core_types`
- `gs.audio_bus_views`
- `gs.render_capacity`
- `gs.process_block_views`
- `gs.runtime_lifecycle`
- `gs.spsc_transfer_queue`
- `gs.runtime_activation_coordinator`
- `gs.audio_process_contract`
- `gs.dsp_primitives`
- `gs.sampler_playback_cursor`
- `gs.granular_voice`
- `gs.four_layer_audio_engine`
- `gs.sampler_layer`
- `gs.granular_layer`
- `gs.offline_render`
- `gs.rt_guard`
- `gs.no_framework_in_core`

The latest PR #31 head is undergoing macOS 15 Debug/Release CI and Linux ThreadSanitizer. Do not claim exact-head success until all jobs complete and test logs are inspected. PR #30's latest base head was verified by run #256 (macOS Debug/Release and Linux ThreadSanitizer all passed).

## Explicitly not implemented

Full musical grain parameter model, approved voice-stealing policy/MPE, hardware audio callback/device adapter, CoreAudio/CoreMIDI, FX, sequencer runtime, application shell/UI, parameter registry, persistence implementation, AU/VST3 code, supported sample-rate/buffer matrix, and measured performance budget remain outstanding. The offline render test validates deterministic Sampler continuity across variable block sizes; it is not a measured performance or audio-quality certification. The four-layer mixer rejects overlapping scratch/output spans but does not prove all adapter-level aliasing policies. PR #32 adds DSP primitives; PR #33 adds a single-head playback cursor with one-shot, wrap and bounce modes. The Audio Path entry contract is not a hardware callback and does not prove complete RT safety.

## Pull request status

- PR #19 — governance approvals: merged.
- PR #20 — consolidated Phase 3 documentation package: merged.
- PR #25 — standalone core foundation: Draft, open, unmerged.
- PR #28 — runtime generation lifecycle: Draft, open, unmerged.
- PR #29 — SPSC ownership transfer: Draft, open, unmerged.
- PR #30 — bounded activation/retirement/shutdown coordinator: Draft, open, unmerged.
- PR #31 — framework-independent Audio Path entry contract: Draft, open, unmerged.\n- PR #32 — Audio Engine DSP primitives: Draft, open, unmerged.\n- PR #33 — Sampler playback cursor (one-shot, wrap, bounce): Draft, open, unmerged.
- PR #6, #7, #10, #14–#18, and #21–#24: closed/superseded; history retained.
- No merge or release is authorized.

## Owner-approved decisions

| ID | Decision | Status |
|---|---|---|
| DEC-061 | Canonical authorization and Milestone A synchronization/CI | Approved 2026-12-15 |
| DEC-062 | Consolidate Milestone A and port bounded A0 safeguards | Approved 2026-12-15 |
| DEC-063 | Freeze Phase 3 analysis-document production and consolidate closure package | Approved 2026-12-15 |
| DEC-064 | Bounded runtime generation lifecycle state model | Approved 2026-12-16 |
| DEC-065 | Bounded SPSC runtime ownership transfer | Approved 2026-12-18 |
| DEC-066 | Bounded activation, retirement and shutdown coordination | Implementation authorized within proposal boundaries |
| DEC-067 | Framework-independent Audio Path block-processing entry contract | Approved 2026-12-18 |\n| DEC-068 | Owner-authorized incremental R1 audio-engine implementation | Approved 2026-12-18 |

## Remaining gates

Q-T01/Q-T03/Q-T07/Q-T12/Q-T15/Q-T16/Q-T17 and SG-00…SG-11 remain open. No framework, supported OS/architecture promise, numeric resource limit, production audio behavior or readiness closure is implied by this foundation.
