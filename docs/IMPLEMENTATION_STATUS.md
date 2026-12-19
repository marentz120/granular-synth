# GRANULAR SYNTH — Implementation Status

**Updated:** 2026-12-19
**Owner approvals:** DEC-061 through DEC-068 are recorded in `docs/DECISIONS_LOG.md`; DEC-068 authorizes incremental R1 engine implementation.
**Active implementation line:** `implementation/sampler-loop-release-v0`
**Execution boundary:** Framework-independent C++20 engine core; headless validation only.

## R1 scope

Four independent layers, each selecting Sampler or Granular. Caller-owned/prepared bounded voice and grain storage. Sample-frame ADSR and note lifecycle. Four-layer stereo master mix. Deterministic headless offline rendering.

Render-path constraints: no allocation/deallocation, locks, waits, I/O, logging, UI, or framework calls. Sample decoding, preparation, allocation and reclamation remain outside Render through the bounded ownership-transfer model. Capacities remain caller-supplied; no numeric CPU/RAM/voice/grain budgets or supported sample-rate/buffer guarantees are established.

## Implemented stack

- PR #25: standalone C++20 foundation, borrowed audio views, ProcessBlockView, RenderCapacity, strict warnings, no-framework guard and test-only RtGuard instrumentation.
- PR #28 / DEC-064: generation lifecycle value model.
- PR #29 / DEC-065: fixed-capacity SPSC ownership transfer with release/acquire ordering and producer ownership preservation on full.
- PR #30 / DEC-066: bounded activation/retirement/shutdown coordinator.
- PR #31 / DEC-067: framework-independent Audio Path block contract.
- PR #32: immutable sample views and cubic interpolation primitives.
- PR #33: Sampler one-shot playback cursor.
- PR #34: Sampler wrap/bounce loops. HEAD `487aea2916d972c45bbe2e69a06de36554a31698`; Run #50401936381 passed macOS 15 Debug/Release and Linux TSan. Its branch currently registers 13 CTest targets; this is a slice-level result, not the full 18-target integration result.
- PR #35: bounded Granular kernel.
- PR #36: four-layer render and master mixer.
- PR #37: closed, unmerged DEC-062 Mainline C++20 safeguard attempt; superseded by PR #38.
- PR #38: open Draft DEC-062 Mainline C++20 safeguard; exact-head CI still requires verification.
- PR #39: caller-capacity Sampler voice layer and sample-frame ADSR note lifecycle.
- PR #40: Granular voice/layer increment.
- PR #41: deterministic headless offline rendering.
- PR #42: DEC-030 Sampler Loop Release ON/OFF integration.

## Exact-head integration evidence

PR #42 HEAD before this status-document update:
`3ff118454abddb8063129855756958de5be0ec86`

Run #50410704540 was fetched for that exact commit SHA. Its macOS 15 Debug and Release jobs both completed Configure, Build and Test successfully. Both logs explicitly report `100% tests passed out of 18`. Linux ThreadSanitizer completed successfully, including the SPSC ownership and activation-coordinator concurrency tests.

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

This is CI evidence for the tested commit, not a complete real-time-safety proof, audio-quality certification, device playback test, or performance guarantee. The current status-document content is included in the tested PR #42 HEAD above; Run #50410704540 is exact-head CI evidence.

## Current review and integration gates

The requested PR stack (#31–#36 and #39–#42) remains open and Draft. No independent external review is recorded for PR #42. Do not merge until the required independent review exists and the exact current HEAD has complete relevant CI with no open risk.

The PR stack is intentionally chained; preserve every existing base branch. No Release is authorized.

## Explicitly outside R1 engine scope

Hardware/device callbacks, CoreAudio/CoreMIDI, JUCE or other frameworks, UI, AU/VST3 adapters, sequencer, effects, recording/Freeze, release packaging, numeric resource budgets and supported sample-rate/buffer guarantees.

## Remaining gates

- Obtain an independent review of the integrated engine/Loop Release behavior.
- Inspect Loop Release boundary behavior across Wrap/Bounce and forward/reverse playback, including non-unit increments.
- Re-run full 18-target macOS Debug/Release and Linux TSan on the exact final integration HEAD.
- Perform headless golden-output and long-run validation; distinguish these from CI smoke tests.
- Do not claim device playback, full RT safety, or measured performance without separate evidence.
