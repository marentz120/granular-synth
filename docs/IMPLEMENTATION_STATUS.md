# GRANULAR SYNTH — Implementation Status

**Updated:** 2026-12-15  
**Owner approvals:** DEC-061, DEC-062 and DEC-063 approved by Adam on 2026-12-15.  
**Active implementation line:** `implementation/standalone-core-stack-synchronized` (consolidates the previous #14–#18 stack).  
**Execution boundary:** macOS Standalone, framework-independent C++20 core only.

## Current state

This branch consolidates the previously stacked Milestone A/B core changes onto the current Phase 3 architecture base, avoiding the 750-commit divergence that made PR #14 unmergeable.

## Implemented in this branch

- C++20 framework-independent `gs_core` interface target.
- Shared compiler warning policy and warnings-as-errors CI presets.
- Floating-point compiler constraints; no claim of engine-level determinism.
- Mechanical no-framework include guard for public core headers.
- Test-only global `new`/`delete` RtGuard instrumentation; not a real-time-safety proof.
- CMake Debug/Release presets and macOS 15 CI workflow.
- Core value types: `FrameCount`, `SampleOffset`, `Generation`, `LayerIndex`, `SampleRate`.
- Borrowed mono/stereo audio bus views with extent validation.
- Borrowed `ProcessBlockView` envelope with main/layer output and input views.
- `RenderCapacity` with caller-supplied maximum and exact generation validation.

## Test targets

- `gs.build_smoke`
- `gs.core_types`
- `gs.audio_bus_views`
- `gs.render_capacity`
- `gs.process_block_views`
- `gs.rt_guard`
- `gs.no_framework_in_core`

The macOS 15 Debug and Release CI jobs must both complete successfully, and every CTest entry must pass, before this branch is called macOS-verified. Linux results remain separate from macOS evidence.

## Explicitly not implemented

No production DSP, audio callback, grain scheduler, sampler runtime, voice allocator, FX, sequencer runtime, audio device/MIDI integration, application shell/UI, parameter registry, persistence implementation, AU/VST3 code or measured performance budget.

## Owner-approved decisions

| ID | Decision | Status |
|---|---|---|
| DEC-061 | Canonical authorization and Milestone A synchronization/CI | Approved 2026-12-15 |
| DEC-062 | Consolidate Milestone A and port bounded A0 safeguards | Approved 2026-12-15 |
| DEC-063 | Freeze Phase 3 analysis-document production and consolidate closure package | Approved 2026-12-15 |

## Remaining gates

Q-T01/Q-T03/Q-T07/Q-T12/Q-T15/Q-T16/Q-T17 and SG-00…SG-11 remain open. No framework, supported OS/architecture promise, numeric resource limit, production audio behavior or readiness closure is implied by this foundation.
