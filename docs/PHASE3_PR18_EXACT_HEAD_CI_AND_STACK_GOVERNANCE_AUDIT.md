# Phase 3 — PR #18 Exact-HEAD CI and Stack Governance Audit

**Audit date:** 2026-12-03  
**Scope:** Read-only verification of PR #18 and its relationship to the Phase 3 architecture and A0 build line.  
**Status:** Evidence reconciliation only. No implementation, benchmark, hardware test, rebase, merge or owner decision is performed here.

## 1. Exact PR identity

PR #18 is open, Draft and unmerged.

- Head branch: `implementation/render-capacity`
- Head SHA: `fb6ce0cd317aed1df29fefd83bae48582da872c4`
- Base branch: `implementation/process-block-view`
- Base SHA: `4247f9b64e9a7c198447adffb824d05b4510cfec`
- PR metadata reports 6 commits and 8 changed files.

The PR is a child in the Milestone A implementation stack, not a direct update to PR #6's architecture branch.

## 2. Exact-HEAD GitHub check-run evidence

The GitHub Check Runs API for the exact head SHA returned two check runs:

| Check | Conclusion | Interpretation |
|---|---|---|
| macOS 15 / Release | **success** | Release job completed successfully |
| macOS 15 / Debug | **cancelled** | No successful Debug result; cancellation is not a test failure and not a pass |

The commit Status API returned `pending` with zero legacy statuses. Therefore the exact-HEAD result is **mixed/incomplete**, not “CI green” and not “5/5 passed”.

The successful Release job is dated 2026-11-30. The Debug job was cancelled. The PR description's statement that the macOS result is available “in the checks below” must be read with this distinction; only Release is successful in the retrieved exact-head check-run set.

Links:
- [PR #18](https://github.com/marentz120/granular-synth/pull/18)
- [Exact-head Actions run](https://github.com/marentz120/granular-synth/actions/runs/46500843179)
- [Release job](https://github.com/marentz120/granular-synth/actions/runs/46500843179/job/142147942765)
- [Debug job](https://github.com/marentz120/granular-synth/actions/runs/46500843179/job/142147939341)

Local Linux GCC/Clang, sanitizer, clang-tidy and mutation results described in PR #18 are author-reported local evidence. They are useful but do not substitute for the cancelled macOS Debug job or target-device evidence.

## 3. What PR #18 proves — and does not prove

The PR description and implementation scope establish local contracts for:
- inclusive frame-count capacity admission, including zero-frame behavior;
- exact generation equality;
- process-block generation/capacity/extent validation;
- no allocation, locking, throwing or I/O added to the described validation path.

They do **not** establish:
- global/root resource reservation or atomic multi-domain admission;
- physical allocation extent ownership or reservation-enforced materialization;
- callback-entry closure or in-flight callback quiescence;
- reader lease closure, audio-consumer drain or completion-writer fencing;
- retirement credits, safe reclamation or shutdown quarantine;
- finite numeric Q-T07 capacities or Q-T16 decoder workspace bounds.

Accordingly, RenderCapacity is a local admission predicate, not a Resource Coordinator or memory-reservation implementation.

## 4. Stack governance: A0 versus Milestone A

PR #18 explicitly records two competing build foundations:
- A0: PR #7, with SYNC-01 represented by PR #10 on a Phase 4 base;
- Milestone A: PRs #14–#18, with the `GranularSynth::Core` implementation line.

PR #18 states that both lines touch root build/CI files and cannot both be merged unchanged. It recommends porting A0's RtGuard allocation guard, warning module and no-framework guard into Milestone A before retiring A0. This is a recommendation in the PR description, **not an owner decision**.

PR #10's title/body describes a synchronization merge result, but its PR remains open and unmerged according to current PR metadata. Its base is `phase4/ui-ux-specification`; it is not evidence that A0 has been adopted into the Phase 3 architecture branch.

No branch was modified and no stack choice was made in this audit.

## 5. Consistency with approved product decisions

- DEC-043 remains Standalone-first; AU/VST3 host engineering remains deferred until the Standalone readiness gate.
- DEC-004/026 continue to define AU and VST3 as approved R1 product formats. This audit does not narrow product scope.
- Q-T03 remains open: the macOS 15 CI runner is not a minimum deployment-target decision.
- Q-T07 remains open: no numeric global resource/grain capacity is approved or measured.
- Callback/device lifecycle claims remain constrained by the existing Standalone Executor and Callback Quiescence Evidence Gate; stop/dispose/unregister is not silently treated as an in-flight callback drain.
- PR #6's documented baseline remains 7/66 documentary readiness and 124/124 R1 traceability links. Neither number is an executed-test or engineering-closure score.

## 6. Required next evidence

1. Obtain a successful Debug check on the exact current PR #18 head (or a newer head) before describing macOS Debug+Release as verified.
2. Re-read the exact check-runs and commit-status endpoints after any rerun; do not infer success from workflow existence or PR prose.
3. Resolve the A0/Milestone A ownership decision before merging either competing build foundation. If the owner selects the PR #18 recommendation, record an explicit receipt and define the exact port/review criteria for RtGuard, warning policy and no-framework guard.
4. Keep the PR #18 local-capacity claims separate from the global Resource Coordinator, callback/reader quiescence and reclamation evidence.
5. Do not start AU/VST3 host engineering, DSP, Plugin Shell, benchmarks, hardware tests or Phase 5 execution under this audit.

## 7. Non-closure statement

This audit adds no product decision, API/ABI, synchronization primitive, executor, numeric capacity, CI pass, test result or readiness criterion. No gate is closed. PR #6 and PR #18 remain open and unmerged.
