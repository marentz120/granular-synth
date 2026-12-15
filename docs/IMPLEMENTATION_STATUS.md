# GRANULAR SYNTH — Implementation Status

**Updated:** 2026-12-15  
**Owner approvals:** DEC-061, DEC-062 and DEC-063 approved by Adam on 2026-12-15.  
**Active implementation line:** `implementation/standalone-core-mainline-v3` (synchronized replacement for the former #14–#18 stack).  
**Execution boundary:** macOS Standalone, framework-independent C++20 core only.

## Current state

This branch is based on the final consolidated documentation package branch and contains the complete Milestone A/B core source stack. The former implementation branches were based on an older Phase 3 commit and diverged from the current Phase 3 branch by 750 commits. Their code has been consolidated here to provide a clean, reviewable PR diff.

## Implemented in this branch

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

## Test targets

Seven CTest entries are registered:
- `gs.build_smoke`
- `gs.core_types`
- `gs.audio_bus_views`
- `gs.render_capacity`
- `gs.process_block_views`
- `gs.rt_guard`
- `gs.no_framework_in_core`

The macOS 15 Debug and Release jobs must both complete successfully, and every CTest entry must pass, before this branch is called macOS-verified. Historical Linux GNU/Clang results remain separate from macOS evidence.

## Explicitly not implemented

No production DSP, audio callback, grain scheduler, sampler runtime, voice allocator, FX, sequencer runtime, audio device/MIDI integration, application shell/UI, parameter registry, persistence implementation, AU/VST3 code or measured performance budget.

## Pull request status

- PR #19 — governance approvals: merged.
- PR #20 — consolidated Phase 3 documentation package: Draft, awaiting review.
- PR #24 — synchronized Milestone A/B code stack: Draft, awaiting macOS CI and code review.
- PR #6 and PRs #14–#18: closed as superseded; source branches and history retained.
- PRs #21–#23: closed as superseded by the final linear PR chain.

## Owner-approved decisions

| ID | Decision | Status |
|---|---|---|
| DEC-061 | Canonical authorization and Milestone A synchronization/CI | Approved 2026-12-15 |
| DEC-062 | Consolidate Milestone A and port bounded A0 safeguards | Approved 2026-12-15 |
| DEC-063 | Freeze Phase 3 analysis-document production and consolidate closure package | Approved 2026-12-15 |

## Remaining gates

Q-T01/Q-T03/Q-T07/Q-T12/Q-T15/Q-T16/Q-T17 and SG-00…SG-11 remain open. No framework, supported OS/architecture promise, numeric resource limit, production audio behavior or readiness closure is implied by this foundation.
