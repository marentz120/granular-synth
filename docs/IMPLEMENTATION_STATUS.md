# GRANULAR SYNTH — Implementation Status

**Updated:** 2026-12-20  
**Owner approvals:** DEC-061 through DEC-068 are recorded in `docs/DECISIONS_LOG.md`; DEC-068 authorizes incremental R1 engine implementation. DEC-030 governs Sampler Loop Release ON/OFF.  
**Execution boundary:** Framework-independent C++20 engine core; headless validation only.

## R1 scope and runtime contract

Four independent layers, each selecting Sampler or Granular. Caller-owned/prepared bounded voice and grain storage. Sample-frame ADSR and note lifecycle. Four-layer stereo master mix. Deterministic headless offline rendering.

Render-path constraints: no allocation/deallocation, locks, waits, I/O, logging, UI, or framework calls. Sample decoding, preparation, allocation and reclamation remain outside Render. Capacities remain caller-supplied; no numeric CPU/RAM/voice/grain budgets or supported sample-rate/buffer guarantees are established.

## Implemented stack

- PR #25: standalone C++20 foundation, borrowed audio views, ProcessBlockView, RenderCapacity, strict warnings, no-framework guard and test-only RtGuard instrumentation.
- PR #28 / DEC-064: generation lifecycle value model.
- PR #29 / DEC-065: fixed-capacity SPSC ownership transfer with release/acquire ordering and producer ownership preservation on full.
- PR #30 / DEC-066: bounded activation/retirement/shutdown coordinator.
- PR #31 / DEC-067: framework-independent Audio Path block contract.
- PR #32: immutable sample views and cubic interpolation primitives.
- PR #33: Sampler one-shot playback cursor.
- PR #34: Sampler wrap/bounce loops.
- PR #35: bounded Granular kernel.
- PR #36: four-layer render and master mixer; earlier build failure was addressed by commit `a699d9fe70db1a5011840bf531f1d4aefa9666e2`.
- PR #39: caller-capacity Sampler voice layer and sample-frame ADSR note lifecycle.
- PR #40: Granular voice/layer increment.
- PR #41: deterministic headless offline rendering.
- PR #42: DEC-030 Sampler Loop Release ON/OFF integration.
- PR #43: deterministic Granular offline golden render across variable block boundaries.
- PR #44: repeated Granular lifecycle stress with caller-owned storage and selected allocation/deallocation guard.
- PR #45: repeated four-layer Sampler/Granular lifecycle stress across 1,024 cycles.
- PR #46: four-layer Note Off → ADSR Release → voice/grain retirement integration test.
- PR #48: test-only RT Guard coverage for ADSR and repeated four-layer lifecycle renders, plus CI trigger support for stacked implementation branches. No production DSP or resource budget changed.
- PR #49: documentation-only exact-head and validation-status update.
- PR #50 (in progress): preparation-time finite PCM validation and a mechanical Render API source guard.

## Exact-head PR snapshot — 2026-12-20

All listed PRs were fetched from GitHub during this update. They remain open, Draft and unmerged.

| PR | Head SHA | Base SHA |
|---|---|---|
| #31 | `b97bc2e854408efb6d5c311b8c337b179ff8b7c2` | `856d1d7e1d763d97f1fc25c9719620874ec9d926` |
| #32 | `e2aef855207774a60e5279498bcd79cd849701ee` | `b97bc2e854408efb6d5c311b8c337b179ff8b7c2` |
| #33 | `e19a744de8a3307b2c65f2ee7d86f6e9de636eb2` | `16dc6cf9a1390c426c7cdb4640c3d15b0ff2560b` |
| #34 | `487aea2916d972c45bbe2e69a06de36554a31698` | `a9a602ac73c8f845370b198dc66f22c16f4de0ce` |
| #35 | `47e667defde4f2a2a3a2c0ba11d0f4665b8873ef` | `6123f5df0c87b4dcdb1dc1fe7e278b4756e6b4ab` |
| #36 | `04be22b6670fbce942b4d08e556959d75b73eb2b` | `5ef5f1e9c6c3c59eb71a6c0244de4674dbe1e0f6` |
| #39 | `2033355c6516615b6c51fa116529ee1bc977a163` | `a699d9fe70db1a5011840bf531f1d4aefa9666e2` |
| #40 | `22fcd6cd7454dd194d37af5d4948fe0837aa0e0d` | `ff7da330f0c89abf3290e85af52deae2eeb497a2` |
| #41 | `4f57b09457d23d91476d90f65fc10f98e64e08a9` | `f0a1b12953f726b35e700d44ee1a630cb1420734` |
| #42 | `e68f857e449e3a7189d009992923c131a8ac3149` | `45f8723813055a9ac01be39f562f8c1453544a6f` |
| #43 | `5beddeb70d6f87791552c4251c6a6d2e9ad895df` | `e68f857e449e3a7189d009992923c131a8ac3149` |
| #44 | `ab5bdc508499d18a0040d2fcff2916b1568aa624` | `5beddeb70d6f87791552c4251c6a6d2e9ad895df` |
| #45 | `3f0398bea2d705db797bf6c72eb41af0281f6bea` | `ab5bdc508499d18a0040d2fcff2916b1568aa624` |
| #46 | `8eff05025c9a878b89997fd8d99d859d12b18e6b` | `3f0398bea2d705db797bf6c72eb41af0281f6bea` |
| #48 | `6146bcdaab6915f700af06131134425e5bad709b` | `8eff05025c9a878b89997fd8d99d859d12b18e6b` |
| #49 (previous head) | `a603b19b70c718a2bc145da07b3f07b5fd99a833` | `6146bcdaab6915f700af06131134425e5bad709b` |
| #49 (current head) | `303a4827fcd11f8017daae17d7ef952aaa7c30a2` | `6146bcdaab6915f700af06131134425e5bad709b` |

The user-supplied PR #42 SHA `a5df5a491ada0609f91daf642f48a2b748f11e86` is an earlier historical reference, not the current PR #42 head or its current base.

## CI evidence

### PR #42 exact HEAD

Commit: `e68f857e449e3a7189d009992923c131a8ac3149`

- Push Run #358: [50431932428](https://github.com/marentz120/granular-synth/actions/runs/50431932428) — all three jobs completed successfully.
- Push Run #359: [50437898715](https://github.com/marentz120/granular-synth/actions/runs/50437898715) — all three jobs completed successfully.
- macOS 15 Debug: 18/18 CTest targets.
- macOS 15 Release: 18/18 CTest targets.
- Linux ThreadSanitizer: 2/2 targeted concurrency tests.

The PR #42 Release-specific test additions currently exercise Loop Release ON/OFF only on forward Wrap with unit increment. Existing playback tests separately cover forward/reverse Wrap and Bounce, but the release-specific matrix does not yet combine ON/OFF with Bounce, reverse playback, and non-unit increments. This is an open validation gap, not a confirmed production defect. Verify boundary exit position and subsequent one-shot stop behavior before closing this gate. The gap was recorded in the PR #42 conversation on 2026-12-20.

### PR #43–#46 exact-head CI evidence

| PR | Head SHA | Push runs | macOS 15 Debug/Release | Linux TSan |
|---|---|---|---|---|
| #43 | `5beddeb70d6f87791552c4251c6a6d2e9ad895df` | #361, #362 | all jobs success | success |
| #44 | `ab5bdc508499d18a0040d2fcff2916b1568aa624` | #363, #364 | all jobs success | success |
| #45 | `3f0398bea2d705db797bf6c72eb41af0281f6bea` | #368, #369 | all jobs success | success |
| #46 | `8eff05025c9a878b89997fd8d99d859d12b18e6b` | #370 | all jobs success | success |

The exact-head workflow-run records were fetched on 2026-12-20. Each listed run reports successful completion for macOS 15 Debug, macOS 15 Release and Linux ThreadSanitizer. The PR-event query returned no separate pull_request run for these four SHAs; the successful push runs are the recorded exact-head evidence. These run records establish job success; the exact per-run CTest counts should be taken from the corresponding job logs, not inferred from the PR descriptions.

## PR #48 exact HEAD

Commit: `6146bcdaab6915f700af06131134425e5bad709b`

- Push Run #372: [50559579638](https://github.com/marentz120/granular-synth/actions/runs/50559579638) — all three jobs completed successfully.
- Pull Request Run #373: [50559642236](https://github.com/marentz120/granular-synth/actions/runs/50559642236) — all three jobs completed successfully.
- A later Push Run #374: [50581044839](https://github.com/marentz120/granular-synth/actions/runs/50581044839) — all three jobs completed successfully.
- macOS 15 Debug: 18/18 CTest targets.
- macOS 15 Release: 18/18 CTest targets.
- Linux ThreadSanitizer: 2/2 targeted concurrency tests.

### PR #49 exact HEAD before this documentation refresh

Commit: `a603b19b70c718a2bc145da07b3f07b5fd99a833`

- Push Run #375: [50581048416](https://github.com/marentz120/granular-synth/actions/runs/50581048416) — all three jobs completed successfully.
- Pull Request Run #376: [50581053884](https://github.com/marentz120/granular-synth/actions/runs/50581053884) — all three jobs completed successfully.
- macOS 15 Debug: 18/18 CTest targets.
- macOS 15 Release: 18/18 CTest targets.
- Linux ThreadSanitizer: 2/2 targeted concurrency tests.

The 18 registered CTest targets are:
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
- `gs.sample_buffer_validation`
- `gs.realtime_core_guard`

Linux TSan is intentionally scoped by the current workflow to `gs.spsc_transfer_queue` and `gs.runtime_activation_coordinator`; it is not an 18-target TSan run. Earlier slice PRs register fewer CTest targets; their test counts must not be compared as if each historical slice were the final 18-target integration.

### PR #49 current exact HEAD — 2026-12-20

Commit: `303a4827fcd11f8017daae17d7ef952aaa7c30a2`

- Push Run #379: [50656936942](https://github.com/marentz120/granular-synth/actions/runs/50656936942) — Linux TSan, macOS 15 Debug and macOS 15 Release jobs all completed successfully.
- Pull Request Run #380: [50656940406](https://github.com/marentz120/granular-synth/actions/runs/50656940406) — all three jobs completed successfully.
- Both macOS jobs completed Configure, Build and Test successfully; the Linux job completed Configure, Build and targeted concurrency tests successfully.
- The available job-step summaries confirm successful Test steps. Exact per-run CTest totals were not exposed in the retrieved job summaries, so no 18/18 claim is made for this new head.
- No retry was needed.

## RT safety limits and remaining risks

The test-only RtGuard instruments selected global C++ `new/delete` operators. It does not independently prove absence of direct `malloc/free`, locks, waits, I/O, logging, or all blocking system calls throughout the production render call graph.

The current offline tests place guarded render calls inside the guard and inspect results after leaving it. This is useful regression evidence, not a complete RT-safety proof.

Remaining gates:
- Independent external review of the integrated engine and Loop Release behavior.
- Production Render Call Graph audit for allocation/deallocation, locks, waits, I/O and logging.
- Loop Release boundary coverage across Wrap/Bounce and forward/reverse playback, including non-unit increments.
- Headless golden-output and long-run validation on the final integration head.
- Full 18-target macOS Debug/Release and targeted Linux TSan on the exact final integration head.

Do not claim device playback, complete RT safety, audio-quality certification, or measured performance without separate evidence.

## Review and release policy

PRs #31–#36 and #39–#42, plus PRs #48 and #49, remain open and Draft. GitHub currently reports no formal review submissions or inline review threads on PR #42, #48, or #49. Keep the stack open until independent review exists, exact-head CI is complete, and no open risk remains. Preserve all existing base branches.

No Release is authorized.

## Explicit non-goals

Hardware/device callbacks, CoreAudio/CoreMIDI, JUCE or other frameworks, UI, AU/VST3 adapters, sequencer, effects, recording/Freeze, release packaging, numeric resource budgets, and supported sample-rate/buffer guarantees remain outside R1 engine scope.


## PR #49 current exact-head CI — 2026-12-20 18:30 UTC

Commit: `d9f4de701712afd0c8251d30312a3e66eb1aadb0`

- Push Run #381: [50663393799](https://github.com/marentz120/granular-synth/actions/runs/50663393799) — macOS 15 Debug, macOS 15 Release, and Linux ThreadSanitizer all completed successfully.
- Pull Request Run #382: [50663400378](https://github.com/marentz120/granular-synth/actions/runs/50663400378) — all three jobs completed successfully.
- Both macOS jobs explicitly report 18/18 CTest targets passed in Debug and Release.
- Linux TSan explicitly reports 2/2 targeted concurrency tests passed: `gs.spsc_transfer_queue` and `gs.runtime_activation_coordinator`.
- No retry was needed. This evidence is attached to the exact PR #49 head above; the PR remains Draft pending independent review and remaining RT/Loop Release validation.

## Current follow-up snapshot — 2026-12-21 10:29 UTC

This section supersedes earlier historical PR #42 status entries above for current-state reporting. Historical SHAs and run records remain retained as audit history.

### PR #42 current exact HEAD

- Current PR head: `10def56dc2ed4b270360299ab7abd0287f1ae415`
- Head branch: `implementation/sampler-loop-release-v0`
- Base branch: `implementation/offline-render-v0`
- Base SHA reported by the PR: `45f8723813055a9ac01be39f562f8c1453544a6f`
- Push Run #393: [50743330580](https://github.com/marentz120/granular-synth/actions/runs/50743330580), created 2026-12-21 06:29:33 UTC.
- Run #393 completed successfully: macOS 15 Debug 18/18 CTest, macOS 15 Release 18/18 CTest, and Linux ThreadSanitizer 2/2 targeted concurrency tests.
- Exact-head workflow-run lookup returned no separate `pull_request` event for this SHA. The successful Push run is the exact-head evidence; no duplicate run was started.
- PR #42 remains open and Draft. Its review-submissions and inline-review-comment endpoints currently return empty lists. Independent review is still missing.

The current Loop Release test additions on this head cover Forward Wrap (+2), Reverse Wrap (-2), Forward Bounce (+2), and Reverse Bounce (-2), each with Loop Release ON/OFF. The reflected-half Reverse Bounce regression is included. These tests passed as part of Run #393.

### Current stacked validation PRs

The following PR heads and their recorded exact-head Push/PR workflow results were re-fetched from GitHub on 2026-12-21:

| PR | Current head SHA | Base SHA | Exact-head workflow evidence |
|---|---|---|---|
| #43 | `5beddeb70d6f87791552c4251c6a6d2e9ad895df` | `e68f857e449e3a7189d009992923c131a8ac3149` | Push runs 361/362: all three jobs successful |
| #44 | `ab5bdc508499d18a0040d2fcff2916b1568aa624` | `5beddeb70d6f87791552c4251c6a6d2e9ad895df` | Push runs 363/364: all three jobs successful |
| #45 | `3f0398bea2d705db797bf6c72eb41af0281f6bea` | `ab5bdc508499d18a0040d2fcff2916b1568aa624` | Push runs 368/369: all three jobs successful |
| #46 | `8eff05025c9a878b89997fd8d99d859d12b18e6b` | `3f0398bea2d705db797bf6c72eb41af0281f6bea` | Push run 370: all three jobs successful |
| #48 | `6146bcdaab6915f700af06131134425e5bad709b` | `8eff05025c9a878b89997fd8d99d859d12b18e6b` | Push runs 372/374 and PR run 373: all three jobs successful |
| #49 | `609ea6c7889495be2d76462d71ddf84e4816ff16` | `6146bcdaab6915f700af06131134425e5bad709b` | Push run 383 and PR run 384: all three jobs successful |

For PRs #43–#46 and current PR #49 head, the fetched workflow job summaries establish successful Configure/Build/Test and Linux TSan steps where applicable. Do not infer an exact 18/18 CTest count unless the corresponding job log explicitly reports it. PR #48's recorded evidence explicitly reports 18/18 Debug, 18/18 Release, and 2/2 TSan.

### Current RT-safety and review limits

PR #48's RtGuard instruments selected global C++ `new/delete` operators. It does not prove absence of direct `malloc/free`, locks, waits, I/O, logging, or blocking calls throughout every production render call path. A complete production Render Call Graph audit remains open.

PR #49 and PR #42 currently have no formal review submissions or inline review comments. No independent reviewer is recorded. Keep the stacked PRs open and Draft until independent review, complete RT-safety audit, final exact-head integration validation, and all other acceptance gates are satisfied. Preserve existing base branches. No merge or release is authorized by this status update.


## Incremental engine validation — 2026-12-21

The next engine slice adds two independent safeguards without changing playback or Render semantics:

- validate_sample_pcm scans immutable prepared mono/stereo PCM outside Render and reports the first NaN/Inf location. It does not mutate or normalize sample data.
- gs.realtime_core_guard performs a conservative source-token scan across production core and engine code for common blocking, I/O, logging and C allocation APIs. It is a regression guard, not a proof of real-time safety.
- New CTest targets: gs.sample_buffer_validation and gs.realtime_core_guard; expected total: 20.
- DEC-069 records the scope and limitations.

PR #50 is a Draft implementation slice stacked on PR #49. Exact-head CI and independent review are pending.


### Render call-graph audit — 2026-12-21

Added RENDER_CALL_GRAPH_AUDIT.md. The source inspection found no direct forbidden API calls in the reviewed production Render path. It identified caller-capacity-scaled voice/grain loops, full grain-pool scans on spawn/retirement, unmeasured libm timing and incomplete indirect/platform API coverage as remaining risks. This is not a complete RT-safety proof. See DEC-069 and the audit document.
