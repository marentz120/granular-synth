# GRANULAR SYNTH — Implementation Status

**Updated:** 2026-12-15  
**Owner approval:** DEC-061, DEC-062 and DEC-063 approved by Adam on 2026-12-15.  
**Active implementation line:** `implementation/standalone-core-foundation`  
**Source of truth:** repository commits, PRs and CI evidence. This status does not convert documentation coverage into product completion.

## Current phase

**Phase 3 — Architecture Closure.** Phases 1–2 are merged. Phase 3 remains open; PR #6 remains Draft and unmerged. The Standalone readiness gates SG-00…SG-11 remain open unless their individual owner/evidence criteria are satisfied.

## Approved scope

- Synchronize and stabilize the existing framework-independent Milestone A core.
- Port A0's compiler warning policy, floating-point compiler constraints, mechanical no-framework include guard, CMake presets/CI coverage and test-only RtGuard instrumentation.
- Validate Debug and Release on macOS 15.
- Keep Milestone A as the only active build foundation; do not duplicate A0's root CMake project.
- Freeze new Phase 3 analysis-document production and consolidate closure evidence into the existing Standalone closure dossier and DSP architecture document. Preserve historical source documents.

## Implemented in the Milestone A branch

- C++20 framework-independent core interface target.
- CMake warning and floating-point compiler policy modules.
- CMake Debug/Release CI presets with warnings-as-errors.
- macOS 15 CI workflow.
- Mechanical public-core no-framework include guard.
- Test-only global new/delete allocation guard and dedicated tests.

**Important:** RtGuard is instrumentation of the test executable, not proof of audio callback real-time safety.

## Pull request state

| PR | Work | State | Evidence / limitation |
|---|---|---|---|
| #6 | Phase 3 architecture documentation | Draft, unmerged | Closure consolidation still required; no readiness gate is automatically closed. |
| #14 | Milestone A C++20/CMake build foundation | Draft, unmerged | Contains the A0 safeguard port; macOS 15 Debug/Release CI pending verification. |
| #15 | Core domain value types | Draft, unmerged | Local Linux tests reported; no product DSP. |
| #16 | Borrowed mono/stereo audio bus views | Draft, unmerged | Local Linux tests reported; no callback/device integration. |
| #17 | Borrowed process-block envelope | Draft, unmerged | Local Linux tests reported; no callback/real-time proof. |
| #18 | Render capacity and generation validation | Draft, unmerged | macOS 15 Release pass reported by PR author; Debug evidence still needs confirmation. |
| #19 | Governance and canonical authorization | Merged | DEC-061…063 owner approval and authorization baseline merged. |

## Not implemented

- Production DSP, grain scheduler, sampler engine, voice allocator or effects.
- Audio callback or real-time event/command queue.
- CoreAudio/CoreMIDI or audio-device integration.
- Standalone UI/application shell.
- Parameter registry/public parameter IDs or persistence implementation.
- AU/VST3 implementation.
- Performance benchmarks, measured CPU/RAM/grain limits or hardware validation.

## Owner-approved governance decisions

| ID | Decision | Status |
|---|---|---|
| DEC-061 | Canonical authorization and Milestone A synchronization/CI increment | Approved 2026-12-15 |
| DEC-062 | Keep Milestone A and port bounded A0 safeguards | Approved 2026-12-15 |
| DEC-063 | Freeze Phase 3 document production and consolidate closure package | Approved 2026-12-15 |

## Phase 3 documentation policy

No new `PHASE3_*` analysis documents. Consolidate authoritative outcomes into the existing `PHASE3_STANDALONE_CLOSURE_DOSSIER.md` and `DSP_ARCHITECTURE.md`; preserve and index/archive source documents rather than deleting history. PR #6 must not be merged as-is.

## Progress accounting

- Governance approval and PR #19: merged.
- Milestone A safeguard port: implemented in branch; CI evidence pending.
- Milestone A macOS Debug/Release: pending verified run.
- Phase 3 closure dossier consolidation: not yet completed.
- DSP/audio product implementation: not started.
- R1 product completion: not measurable from build-foundation progress.
