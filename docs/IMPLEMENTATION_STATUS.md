# GRANULAR SYNTH — Implementation Status

**Updated:** 2026-12-18  
**Owner approvals:** DEC-061/062/063 (2026-12-15), DEC-064 (2026-12-16), DEC-065/067/068 (2026-12-18); DEC-066 implementation remains bounded by its proposal.  
**Active implementation line:** `implementation/sampler-playback-v0`.  
**Execution boundary:** framework-independent C++20 core; no device/framework/UI integration.

## Current state

The owner authorized incremental R1 audio-engine implementation under DEC-068. PR #32 adds immutable non-owning sample views and cubic interpolation. PR #33 adds a single-head Sampler one-shot playback cursor with forward/reverse and crop-bounded interpolation. These are initial primitives, not a complete Sampler or Granular engine.

The implementation stack is intentionally chained:
- PR #25: standalone C++20 foundation.
- PR #28: value-only generation lifecycle.
- PR #29: bounded SPSC ownership transfer.
- PR #30: bounded activation/retirement/shutdown coordination.
- PR #31: framework-independent Audio Path entry contract.
- PR #32: sample views and DSP interpolation primitives.
- PR #33: Sampler one-shot playback cursor.

All remain separate Draft PRs; none of these PRs has been merged or released.

## Implemented in PR #25

- Framework-independent C++20 `gs_core`, warning policy and deterministic compiler settings.
- Mechanical no-framework include guard.
- Test-only global new/delete RtGuard instrumentation; not a real-time-safety proof.
- Core value types, borrowed mono/stereo audio bus views, ProcessBlockView and caller-supplied RenderCapacity.

## Implemented in PR #28–#31

- PR #28 / DEC-064: value-only generation lifecycle state model.
- PR #29 / DEC-065: fixed-capacity SPSC ownership transfer with release/acquire ordering and producer ownership preservation on full.
- PR #30 / DEC-066: one-active/one-pending activation coordinator, bounded Render-boundary work, retirement backpressure, stop acknowledgement and quiescent shutdown handoff.
- PR #31 / DEC-067: synchronous noexcept block-processing entry, failure silencing and zero-frame no-op behavior.

## Implemented in PR #32–#33

- PR #32 / DEC-068: immutable, non-owning mono/stereo SampleBufferView over caller-prepared float PCM.
- PR #32: stateless four-point Catmull-Rom cubic interpolation with deterministic endpoint clamping.
- PR #33: single-head one-shot Sampler cursor, forward/reverse playback, caller-supplied source-frame increment, fractional reads and crop-bounded interpolation.
- No owning sample storage, decoding, sample-rate conversion, production capacities or resource budgets are included.

## CTest inventory

Thirteen CTest entries are registered on the PR #33 stack:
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
- `gs.rt_guard`
- `gs.no_framework_in_core`

## CI evidence and limits

CI is commit-scoped. PR descriptions record exact HEAD SHAs and run IDs. The latest observed state before this documentation-only correction:
- PR #25 HEAD `6ce9fe3502c4e0cad6521c7044b47f28bef6c11e`: PR run #249 passed macOS Debug and Release, 7/7 each.
- PR #28 HEAD `01ea62a3538e833af4c1064e639f4bf6fcd9ef4b`: run #226 passed Debug and Release, 8/8 each.
- PR #29 HEAD `ae6c920d28e0dc2e1e299f833d730b10d99e9a5d`: run #238 passed Debug and Release, 9/9 each.
- PR #30 HEAD `856d1d7e1d763d97f1fc25c9719620874ec9d926`: run #256 passed Debug and Release, 10/10 each; Linux TSan selected concurrency tests passed 2/2.
- PR #31 HEAD `b97bc2e854408efb6d5c311b8c337b179ff8b7c2`: run #267 Release passed 11/11; Linux TSan selected concurrency tests passed 2/2; Debug remained queued.
- PR #32 HEAD `e2aef855207774a60e5279498bcd79cd849701ee`: run #307 Linux TSan passed the selected concurrency tests 2/2; macOS Debug/Release remain queued.
- PR #33 HEAD `d2956671244c058b405bfe5c2eef4c7056f96207`: run #309 Linux TSan passed the selected concurrency tests 2/2 and compiled DSP/Sampler targets; macOS Debug/Release remain queued. The previous Debug failure on parent HEAD `a9a602ac73c8f845370b198dc66f22c16f4de0ce` was caused by float-valued `NAN`/`INFINITY` macros under Apple Clang `-Wdouble-promotion`; both call sites are now explicitly double-typed.
- PR #38 HEAD `841e8903a3b158823dd139ecb9681ff4c3dcab52`: run #319 macOS Debug/Release are queued; the one-line C++20 target-feature correction for canonical mainline is not yet verified.

Linux TSan currently runs only `gs.spsc_transfer_queue` and `gs.runtime_activation_coordinator`; it does not execute all thirteen CTests. RtGuard and TSan are partial evidence, not proof of complete real-time safety.

## Explicitly not implemented

No complete Sampler or Granular engine, grain scheduler, voice allocator, four-layer renderer, offline renderer, owning sample storage, decoder, sample-rate converter, hardware audio callback/device adapter, CoreAudio/CoreMIDI, FX, sequencer runtime, application shell/UI, parameter registry, persistence, AU/VST3, supported sample-rate/buffer matrix, or measured performance budget.

## Pull request status

- PR #19 — governance approvals: merged.
- PR #20 — consolidated Phase 3 documentation package: merged.
- PR #25 — standalone core foundation: Draft, open, unmerged.
- PR #28 — runtime generation lifecycle: Draft, open, unmerged.
- PR #29 — SPSC ownership transfer: Draft, open, unmerged.
- PR #30 — bounded activation/retirement/shutdown coordinator: Draft, open, unmerged.
- PR #31 — framework-independent Audio Path entry contract: Draft, open, unmerged.
- PR #32 — Audio Engine DSP primitives: Draft, open, unmerged.
- PR #33 — Sampler one-shot playback cursor: Draft, open, unmerged.
- PR #38 — canonical mainline C++20 RtGuard target fix: Draft, open, unmerged. PR #37 was closed as a duplicate because its `fix/**` branch name did not trigger the repository's `implementation/**` push workflow.

PR #25 still targets `main`, while DEC-062 identifies `implementation/standalone-core-mainline` as the canonical implementation line. PR #38 repairs the separate mainline C++20 compile failure; it does not retarget or consolidate the PR #25 stack.

The owner's standing merge authorization permits merge only when all relevant exact-head CI passes, the required independent review is recorded, and no material risk or decision blocker remains. No Release or publication is authorized.

## Owner-approved decisions

| ID | Decision | Status |
|---|---|---|
| DEC-061 | Canonical authorization and Milestone A synchronization/CI | Approved 2026-12-15 |
| DEC-062 | Consolidate Milestone A and port bounded A0 safeguards | Approved 2026-12-15 |
| DEC-063 | Freeze Phase 3 analysis-document production and consolidate closure package | Approved 2026-12-15 |
| DEC-064 | Bounded runtime generation lifecycle state model | Approved 2026-12-16 |
| DEC-065 | Bounded SPSC runtime ownership transfer | Approved 2026-12-18 |
| DEC-066 | Bounded activation, retirement and shutdown coordination | Implementation authorized within proposal boundaries |
| DEC-067 | Framework-independent Audio Path block-processing entry contract | Approved 2026-12-18 |
| DEC-068 | Owner-authorized incremental R1 audio-engine implementation | Approved 2026-12-18 |

## Remaining gates

Q-T01/Q-T03/Q-T07/Q-T12/Q-T15/Q-T16/Q-T17 and SG-00…SG-11 remain open. No framework, supported OS/architecture promise, numeric resource limit, production audio behavior or readiness closure is implied by this foundation.
