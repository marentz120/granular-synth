# GRANULAR SYNTH — Implementation Status

**Updated:** 2026-12-18  
**Owner approvals:** DEC-061, DEC-062 and DEC-063 (2026-12-15); DEC-064 (2026-12-16); DEC-065 (2026-12-18).  
**Active implementation line:** PR #25 foundation, with stacked runtime increments #28 → #29 → #30.  
**Execution boundary:** macOS Standalone, framework-independent C++20 core; runtime ownership work remains headless and does not implement hardware audio behavior.

## Current state

The Phase 3 documentation consolidation was merged to main in PR #20. PR #25 is the foundation branch based on main. PRs #28, #29 and #30 are deliberately stacked on the preceding implementation branch and remain separate Draft PRs.

## Implemented in PR #25 — Foundation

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

## Runtime increments

- **PR #28 — Lifecycle state model:** value-only generation lifecycle states and deterministic transitions. Approved scope DEC-064. No resource ownership is implied by a reclaimable lifecycle state.
- **PR #29 — SPSC ownership transfer:** fixed-capacity single-producer/single-consumer transfer queues with release/acquire indices, compile-time lock-free index requirement, and selected allocation guard coverage. Approved scope DEC-065.
- **PR #30 — Activation/retirement/shutdown coordinator:** one active handle and at most one pending handle; bounded render-boundary activation; retirement-full deferral; stop acknowledgment and quiescent publication drain after producer join. Executed within the bounded DEC-066 proposal under the owner's standing instruction dated 2026-12-18.

## Verified CI evidence

All evidence below is tied to the exact PR head SHA and GitHub Actions run. macOS 15, Xcode 16.4, Apple Clang 17.0.0, CMake 4.5.1.

| PR | Head SHA | Run | Debug | Release | CTest |
|---|---|---:|---|---|---:|
| #25 | `43276e706027730d27840a35d95c13ce68510c34` | [49772782692](https://github.com/marentz120/granular-synth/actions/runs/49772782692) | Pass | Pass | 7/7 each |
| #28 | `01ea62a3538e833af4c1064e639f4bf6fcd9ef4b` | [49819579480](https://github.com/marentz120/granular-synth/actions/runs/49819579480) | Pass | Pass | 8/8 each |
| #29 | `ae6c920d28e0dc2e1e299f833d730b10d99e9a5d` | [50339252979](https://github.com/marentz120/granular-synth/actions/runs/50339252979), targeted Release rerun | Pass | Pass | 9/9 each |
| #30 | `6980551bdba9166102062bc799cc63067a5ef0dc` | [50342179471](https://github.com/marentz120/granular-synth/actions/runs/50342179471) | Pass | Pass | 10/10 each |

PR #29's first Release attempt was cancelled; the individual rerun completed successfully and its log confirms 9/9 tests passed. The current code head is verified in both configurations. Earlier failed or cancelled runs on superseded SHAs are not evidence against the latest head.

The status-document refresh commit `aeb57c31de27fdefbb52d93c0040fc64fb4c7303` was also validated by run [50345648462](https://github.com/marentz120/granular-synth/actions/runs/50345648462), with 7/7 CTest passing in both Debug and Release.

## Review status

- PR #25: no formal GitHub review recorded.
- PR #28: one technical COMMENT review recorded; no blocking defect was reported within DEC-064 scope. The review explicitly warns that lifecycle reclaimability does not prove external resource release.
- PR #29: no formal GitHub review recorded.
- PR #30: no formal GitHub review recorded; internal code inspection found no blocking defect in the bounded sequential ownership path. Concurrency stress/TSAN and independent review remain open gates.

## Explicitly not implemented or proven

No production DSP, audio callback, grain scheduler, sampler runtime, voice allocator, FX, sequencer runtime, audio device/MIDI integration, application shell/UI, parameter registry, persistence implementation, AU/VST3 code or measured performance budget.

Passing CI proves only the registered headless tests on the declared macOS runner. RtGuard instruments selected global `new`/`delete` operations only; it is not a complete real-time-safety proof. No hardware audio behavior has been demonstrated.

## Pull request and governance status

- PR #19 — governance approvals: merged.
- PR #20 — consolidated Phase 3 documentation package: merged.
- PR #25 — foundation: Draft, open, unmerged.
- PR #28 — lifecycle state model: Draft, open, unmerged.
- PR #29 — SPSC ownership transfer: Draft, open, unmerged.
- PR #30 — activation/retirement/shutdown coordinator: Draft, open, unmerged.
- No merge or Release is authorized by this status update.

## Owner-approved decisions and execution basis

| ID | Decision | Status |
|---|---|---|
| DEC-061 | Canonical authorization and Milestone A synchronization/CI | Approved 2026-12-15 |
| DEC-062 | Consolidate Milestone A and port bounded A0 safeguards | Approved 2026-12-15 |
| DEC-063 | Freeze Phase 3 analysis-document production and consolidate closure package | Approved 2026-12-15 |
| DEC-064 | Bounded runtime lifecycle state model | Approved 2026-12-16 |
| DEC-065 | Bounded SPSC runtime ownership transfer | Approved 2026-12-18 |
| DEC-066 | Bounded activation/retirement/shutdown coordinator | Implementation permitted within proposal under standing owner instruction dated 2026-12-18; proposal is not a scope expansion |

Production queue capacities, admission policy, memory/resource budgets, DSP, audio callback/device integration, framework selection and hardware performance remain unresolved and are not inferred from these increments.

## Remaining gates

- Complete PR #29 Release rerun on the exact head.
- Independent technical reviews for PR #25, #29 and #30.
- Concurrency stress and TSAN evidence for ownership/coordinator behavior.
- Explicit owner/repository workflow disposition before any merge.
- Separate product/architecture decisions for unresolved numeric budgets, admission policy, DSP/audio behavior, device integration and framework selection.
