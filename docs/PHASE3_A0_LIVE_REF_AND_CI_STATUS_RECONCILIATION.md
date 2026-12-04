# Phase 3 A0 Live Ref and CI Status Reconciliation

**Audit date:** 2026-12-03  
**Authority:** live GitHub PR metadata and commit comparison  
**Scope:** A0 governance, ancestry and evidence only; no implementation changes.

## 1. Live pull-request state

| Item | Live value |
|---|---|
| PR #6 | Open, Draft, unmerged; head `08a87b074cd999cb9cee5e089c1a0c9c5aa977a1` |
| PR #6 base | `main` at `8229c15d457c05eb85f2d93093ad9ee418b9842a` |
| PR #7 | Open, Draft, unmerged; head `96ecf43203509b75cbb4cbd8f7e44fe6d5cc0621` |
| PR #7 base | `phase3/architecture-completion-audit` at `f4c5285a9e51b9c855a099ce7d4ac0131a4472ea` |
| Current PR #6 branch ref | `phase3/architecture-completion-audit` |

The two PRs remain separate and neither was merged by this audit.

## 2. Ancestry finding

A live compare of PR #7 head to PR #6 head reports:

- merge base: `f4c5285a9e51b9c855a099ce7d4ac0131a4472ea`;
- current PR #6 head is 1,030 commits ahead of that merge base;
- PR #7 head is 10 commits ahead of that same merge base;
- compare status: **diverged** (1,030 ahead / 10 behind).

This is not merely an outdated label in a document: PR #7's current base SHA is the historical merge base, not PR #6's current head. The current PR #6 branch has accumulated substantial documentation work since the A0 base was recorded.

**Disposition:** do not rebase, retarget, merge, or synchronize automatically. The owner authorization for A0 requires a dedicated branch and exact base recording; the current relationship must be reviewed before any ancestry-changing operation. A0 implementation may remain independently reviewable against its recorded base, but it does not inherit later Phase 3 documentation automatically.

## 3. Verification claims: what remains valid

The A0 authorization is explicit and limited to the framework-free CMake/C++20 build and headless test skeleton. It does not authorize A1, framework selection, DSP, Plugin Shell, AU/VST3 host implementation, benchmark, hardware validation, or merge.

Previously recorded CI evidence remains historical evidence for the exact commit named in the A0 authorization/evidence record. It must not be restated as current-head CI. The live PR metadata shows PR #7 head `96ecf43203509b75cbb4cbd8f7e44fe6d5cc0621`; the prior documented CI evidence names a different commit. No passing check for the exact current PR #7 head was established in this audit.

The earlier 82 clang-format diagnostics also remain a historical reported failure until a check on the exact current head demonstrates otherwise. Do not claim they are fixed or still present without that exact-head check.

## 4. Phase 3 authority consistency

The current PR #6 readiness gate still records 7/66 documentary checklist items and 124/124 R1 traceability links. Those links are documentary mappings, not executed product tests. SG-00 still requires separate owner authorization for the next implementation phase. A0's bounded authorization does not close that criterion.

DEC-043 Standalone-first remains the active execution boundary. AU/VST3 research artifacts in PR #6 remain documentary/future-format material; no host implementation is authorized by this reconciliation.

## 5. Required next actions

1. Obtain a current exact-head check/CI report for PR #7 head `96ecf43203509b75cbb4cbd8f7e44fe6d5cc0621`, including the formatting job.
2. If a new base is needed, request explicit owner direction on whether to synchronize A0 with the current PR #6 head or preserve its original authorized base. Do not infer this from the A0 authorization.
3. After any authorized synchronization, rerun the full A0 validation matrix on the resulting exact head and update the evidence record.
4. Stop at A0. A1 requires separate explicit owner authorization.

## 6. Actions not taken

No branch ref was moved. No rebase, merge, retarget, cherry-pick, code change, DSP, Plugin Shell, AU/VST3 host implementation, benchmark, hardware test, or Phase 5 execution was performed.


## 7. Exact-head CI update — 2026-12-03

This section supersedes the exact-head CI statements in §§1, 3 and 5 above where they said no current-head run had been established.

Fresh PR metadata and workflow-run lookup:

| Item | Verified value |
|---|---|
| PR #6 head | `9523ec1b747b698fa4fdf04d25f71978bc0733db` |
| PR #6 base | `main` @ `8229c15d457c05eb85f2d93093ad9ee418b9842a` |
| PR #7 head | `96ecf43203509b75cbb4cbd8f7e44fe6d5cc0621` |
| PR #7 base | `phase3/architecture-completion-audit` @ `f4c5285a9e51b9c855a099ce7d4ac0131a4472ea` |
| PR #7 workflow run | [46118911899](https://github.com/marentz120/granular-synth/actions/runs/46118911899) — completed, success, queried by the exact PR #7 head SHA |
| PR #10 head | `7e2b52e923bf7e1cb4123fdb6306a439cdbc47bf` |
| PR #10 workflow run | [46134456692](https://github.com/marentz120/granular-synth/actions/runs/46134456692) — completed, success, queried by the exact PR #10 head SHA |

The PR #7 run contains five completed successful jobs: clang-format (advisory), macOS 15 Intel ci-release, macOS 15 Intel ci-debug, macOS 15 ci-debug and macOS 15 ci-release. This is current-head CI evidence for that exact A0 commit. The formatter job is explicitly advisory; its successful job conclusion must not be rewritten as a strict required check or as a separately measured zero-violation count without inspecting its log semantics.

The PR #10 run also has five successful jobs, but it validates the separate SYNC-01 integration head on the Phase 4 documentation base. It is not evidence that PR #6 or PR #7 has been synchronized to that tree.

A fresh compare of branch refs reports `phase3/architecture-completion-audit` versus `phase3/a0-framework-free-build` as diverged: Phase 3 is 1,032 commits ahead and A0 is 10 commits ahead, with merge base `f4c5285a9e51b9c855a099ce7d4ac0131a4472ea`. The 10-commit A0 side is still not integrated into the current PR #6 branch. PR #7 remains open, Draft and unmerged; its mergeability is false in current metadata.

**Updated disposition:** the earlier missing exact-head CI evidence is now satisfied for PR #7 head `96ecf432...`. The ancestry/synchronization decision remains unresolved and is independent of CI. No branch operation, merge, retarget, rebase, cherry-pick or code copy was performed. The 82-format-diagnostic historical note is superseded only as a statement of missing current-head CI; the advisory job's success is not a numeric formatter report.

DECISIONS_LOG remains byte-identical at blob SHA `967a29083b3760f34bb5e46d15dcb659d4c2194e`. DEC-043 remains Standalone-first. Readiness remains 7/66 and R1 traceability 124/124; CI success does not close a Phase 3 product/readiness gate or authorize A1.

## 8. Remaining actions

1. Preserve the current A0 branch and its verified exact-head CI as independently reviewable evidence.
2. Obtain owner direction before any ancestry-changing synchronization with current PR #6.
3. Keep A1, DSP, Plugin Shell, AU/VST3 host engineering, benchmark, hardware validation and merge outside this authorization.
