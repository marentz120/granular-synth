# Phase 3 — Implementation Stack Synchronization & Evidence Handoff Plan

**Status:** documentary audit; no branch synchronization authorized or performed  
**Source branch:** `phase3/architecture-completion-audit`  
**Review baseline:** repository PR #6 documentation line and implementation PRs #14–#18 as visible on 2026-12-01.

## 1. Current source-of-truth split

| Line | Evidence in GitHub | What it establishes | What it does not establish |
|---|---|---|---|
| PR #6 — Phase 3 architecture audit | Open documentation PR; its README indexes the PRE-BND, global-vector, evidence and closure documents | Architectural contracts, traceability and unresolved gates | Integrated executable admission, callback fencing, bounded resource coordinator or verified runtime behavior |
| PR #14 — Milestone A | C++20 framework-independent build/test foundation; its stated base is the Phase 3 docs branch | A build/test foundation and Linux-local verification | Platform approval, deployment target, device integration, DSP or host implementation |
| PR #15 — domain value types | FrameCount, SampleOffset, Generation, LayerIndex and SampleRate validation | Narrow value-type contracts and tests | Q-T17 supported-rate matrix, resource admission or product-level capacity |
| PR #16 — borrowed bus views | Mono/stereo borrowed buffer views and extent validation | Non-owning buffer-view contract | Process callback, allocation policy, device lifecycle or RT-safety proof |
| PR #17 — process block view | Borrowed process-call envelope with four fixed layer routes | Shape/lifetime validation for a process block | Event ordering, callback implementation, DSP, allocation policy or device integration |
| PR #18 — render capacity | RenderCapacity and generation/capacity checks in ProcessBlockView; CI workflow moved to macos-15 | Exact generation and inclusive frame-capacity validation; CI runner configuration change | macOS deployment-target decision, callback quiescence, global reservation or measured product capacity |

The implementation PR descriptions explicitly state that the stack is unmerged and that the reported local build/test results are Linux results. PR #18 says the macOS workflow result must not be claimed until it has actually run. Therefore this plan treats these PRs as separate evidence-bearing proposals, not as one integrated implementation.

## 2. Non-negotiable interpretation

1. The implementation line is useful evidence for narrow value/view contracts only.
2. A passing value validation is not a reservation, a local admission transaction, or proof that no side effect precedes admission.
3. `RenderCapacity` is a caller-supplied bound. It is not the Q-T07 global CPU/memory budget and does not prove bounded Voice/Grain pools.
4. A `Generation` equality check rejects mismatched identities at the process-view boundary; it does not prove device callback registration fencing, callback return, producer quiescence, or reclamation.
5. A borrowed view's lifetime statement does not establish reader-lease accounting or safe asynchronous retention.
6. CI runner OS (`macos-15`) is not a deployment-target approval. Q-T03 remains open.
7. PR #18's own owner-decision section identifies two build foundations (A0 and Milestone A/B), a stale PR #6 base, and the fact that the docs chain and implementation line have not been synchronized.

## 3. PRE-BND evidence disposition

| Boundary | Existing implementation evidence | Disposition |
|---|---|---|
| PRE-BND-01…08 | No matching implementation claim established by PR #14–#18 descriptions | Open; documentary contract only |
| PRE-BND-09 | ProcessBlockView + RenderCapacity + Generation checks | Partial shape/capacity/identity validation only; no device registration, callback fence or global reservation proof |
| PRE-BND-10 | No MIDI producer/queue implementation claimed | Open |
| PRE-BND-11 | Render frame-capacity validation only | Partial process-block bound; no Voice/Grain slot admission or pool enforcement |
| PRE-BND-12…14 | No retirement, callback reclamation or shutdown/quarantine implementation claimed | Open |

No PRE-BND boundary is VERIFIED by this audit.

## 4. Safe synchronization sequence (proposal, not authorization)

### S0 — Freeze evidence snapshots
- Record exact head SHA, base SHA, changed-file list and PR description for #6 and #14–#18.
- Keep all source branches immutable during the audit.
- Do not infer integration from a conflict-free trial merge.

### S1 — Resolve build-foundation ownership
- Inventory root `CMakeLists.txt`, `.gitignore`, CI workflows, warning flags, test harness and RT-safety guard from both A0 and Milestone A/B.
- Compare behavior and test coverage, not just filenames.
- Record the selected source of truth only after explicit owner authorization.
- Until then, do not merge either competing foundation or copy files across lines.

### S2 — Preserve the narrow proven contracts
- Keep domain value types, borrowed bus views, process-block envelope and render-capacity validation independently reviewable.
- Require each port/adaptation to retain the existing validation semantics and tests.
- Do not upgrade their evidence status beyond the exact claim actually tested.

### S3 — Reconcile architecture contracts to implementation
- For each PRE-BND, identify a concrete implementation symbol only when it exists on the selected line.
- Record reservation identity, local claim, first side effect, failure path and release predicate separately.
- A missing symbol remains a gap; do not invent placeholder API names.

### S4 — Re-establish integrated evidence
- After owner-authorized synchronization, run only the build/test checks explicitly authorized for that implementation task.
- Keep Linux, macOS CI, hardware, real-time-safety, benchmark and memory-capacity evidence as distinct claims.
- No test or benchmark is authorized by this document.

## 5. Owner decision boundary

**Blocking decision:** choose the disposition of the competing A0 foundation.

- **Option A — Retire A0:** formally retire PR #7–#10 and use the Milestone A/B foundation as the sole implementation line.
- **Option B — Port selected A0 safeguards:** authorize a scoped port of the RtGuard allocation guard, warning module and no-framework guard into the Milestone A/B line, verify them there, then formally retire A0.

PR #18 recommends Option B because it identifies the RtGuard harness as the only automated real-time-safety check in either line. That recommendation is evidence, not owner approval. No option is selected here.

Automation may continue read-only documentation and traceability work, but must not merge, rebase, cherry-pick, copy build files, change branch ancestry or claim the competing foundations reconciled until the owner decision is recorded.

## 6. Explicitly open evidence gates

- Q-T01: framework and licensing disposition.
- Q-T03: deployment target and architecture support.
- Q-T07: finite CPU/memory envelope and enforcement evidence.
- Q-T12: approved parameter registry semantics.
- Q-T15: persistence schema and durability.
- Q-T16: decoder workspace and opaque allocation bounds.
- Q-T17: supported device/rate/buffer matrix and callback lifecycle evidence.
- AC-AUD-028: Global Freeze mixed-result policy.
- Multiple-open-document policy.
- Build-foundation ownership decision described above.

## 7. Consistency and scope

This plan preserves DEC-017/018/020 and the four-layer R1 constraint; DEC-025/042 persistence and Freeze semantics; and DEC-043 Standalone-first sequencing. AU/VST3 remain product formats but host engineering/research stays deferred until the Standalone readiness gate. No DSP, Plugin Shell, AU/VST3 host implementation, benchmark, hardware test, Phase 5 execution, merge or branch synchronization was performed.

**Readiness is not advanced by this document.** The existing documentary snapshot remains 7/66 and R1 traceability remains 124/124 until a defined readiness criterion is actually evidenced and closed.


## 8. Post-SYNC-01 repository-state reconciliation — 2026-12-01

A later repository event must be distinguished from the owner decision requested in §5:

- PR #10 (SYNC-01) is currently **open, Draft and unmerged**. Its head is `impl/integrated-phase4-a0` at `7e2b52e923bf7e1cb4123fdb6306a439cdbc47bf`; its description records an internal two-parent integration commit `7e2b52e` bringing the A0 build/test skeleton onto the Phase 4 documentation base.
- This establishes a proposed/recorded synchronization result on PR #10's head. It does **not** establish that GitHub merged PR #10, that PR #6's Phase 3 branch contains that tree, or that the owner selected §5 Option A or Option B for the competing implementation foundations.
- PR #18 remains open, Draft and unmerged, based on `implementation/process-block-view`; its head is `implementation/render-capacity` at `fb6ce0cd317aed1df29fefd83bae48582da872c4`. Its narrow RenderCapacity/ProcessBlockView evidence remains separate from PR #6 and does not prove PRE-BND admission, callback fencing or global resource reservation.
- PR #6 remains open, Draft and unmerged at its own head. No branch ancestry, source-tree synchronization or implementation evidence transfer is inferred from PR #10's internal merge commit.

**Disposition:** §5 remains unresolved for the purpose of Phase 3 implementation-stack synchronization. The automation may continue read-only/documentation reconciliation, but must not merge PRs, rebase/cherry-pick, copy implementation files or claim the two foundations have been unified. The narrow A0 integration described by PR #10 is recorded as an event, not treated as a decision selecting the surviving foundation.

This addendum changes no product decision, implementation authorization, build foundation, branch ancestry or readiness state. DEC-043 remains Standalone-first; AU/VST3 host research and engineering remain deferred. Readiness remains 7/66 and R1 traceability remains 124/124.


## 9. Fresh PR-head and ancestry recheck — 2026-12-02

This addendum supersedes earlier PR-head identifiers where they differ. Fresh GitHub metadata:

| PR | Base branch / SHA | Head branch / SHA | Current evidence |
|---|---|---|---|
| #6 | main / 8229c15d457c05eb85f2d93093ad9ee418b9842a | phase3/architecture-completion-audit / be3a99f5f6687cf1e511637d2a567972328a2c5e | Documentation authority line; 1,122 commits reported |
| #7 | phase3/architecture-completion-audit / f4c5285a9e51b9c855a099ce7d4ac0131a4472ea | phase3/a0-framework-free-build / 96ecf43203509b75cbb4cbd8f7e44fe6d5cc0621 | Separate A0 foundation |
| #10 | phase4/ui-ux-specification / fb11b4b43d91581208cf9d2120e8b7c66b6ea666 | impl/integrated-phase4-a0 / 7e2b52e923bf7e1cb4123fdb6306a439cdbc47bf | SYNC-01 proposal; open/Draft |
| #13 | docs/market-research-product-review / ff3578bf646c03e7195122c76d825615a8bfe5ef | docs/cr001-canonical-reconciliation / f118b6e2447643a59f8dc686d9adf1fb6cc764e4 | Separate requirements reconciliation |
| #14 | phase3/architecture-completion-audit / 9190eda69f65216b41fe9a38059b99106bc3c30c | implementation/standalone-core-foundation / 7a9d4d84ce46a23186728eb582834e3186e74fed | Milestone A, older Phase 3 base |
| #15 | implementation/standalone-core-foundation / 7a9d4d84ce46a23186728eb582834e3186e74fed | implementation/core-domain-types / defd61fb5b7bd2c1eb245b41b58a7069ee508f0c | Directly stacked on #14 |
| #16 | implementation/core-domain-types / defd61fb5b7bd2c1eb245b41b58a7069ee508f0c | implementation/audio-buffer-views / 5445c97cf715e30ea74787a1aee28f3caecff41d | Directly stacked on #15 |
| #17 | implementation/audio-buffer-views / 5445c97cf715e30ea74787a1aee28f3caecff41d | implementation/process-block-view / 4247f9b64e9a7c198447adffb824d05b4510cfec | Directly stacked on #16 |
| #18 | implementation/process-block-view / 4247f9b64e9a7c198447adffb824d05b4510cfec | implementation/render-capacity / fb6ce0cd317aed1df29fefd83bae48582da872c4 | Directly stacked on #17 |

### 9.1 Exact comparison results

- #7 head versus #14 head: diverged, 360 commits ahead / 10 behind.
- #6 head versus #14 head: diverged, 15 commits ahead / 655 behind from the selected comparison endpoints. The Milestone A line is based on an older Phase 3 commit; it does not contain the current #6 documentation tree.
- Adjacent increments #15→#16, #16→#17 and #17→#18 are linear: 7, 9 and 6 commits ahead respectively.
- PR #18 changes eight paths: workflow, CMake, two documentation status/task files, two core headers and two test files. The inspected sources support caller-supplied frame-capacity validation and exact generation matching only. They add no coordinator, reservation receipt, callback fence, reader lease, retirement ticket or shutdown protocol.
- PR #18's task file marks the immediate RenderCapacity task complete on 2026-11-30 and requires a new task definition before further implementation. No new implementation task is inferred or authorized here.

### 9.2 Corrected interpretation

1. Current PR #6 head is be3a99f5; older snapshots must not be cited as current.
2. #14–#18 form a linear internal stack rooted at an older #6 base, not synchronized to current #6.
3. PR #7 is a competing A0 foundation. PR #10's Phase 4 integration proposal does not resolve the owner choice between A0 and Milestone A/B.
4. PR #13's 172 requirement rows (128 R1) are a different inventory from PR #6's 124/124 R1 acceptance/release-gate links. Both figures measure different things.
5. No branch operation, merge, rebase, cherry-pick, code copy, test, benchmark or gate promotion was performed.

### 9.3 Next task

Continue documentary work only: produce a source-symbol-to-PRE-BND crosswalk pinned to the exact #18 head and current #6 revision, emphasizing negative boundaries—what the existing validation does not reserve, fence, drain or reclaim. Do not define a new implementation task until the owner-selected build foundation and explicit authorization are recorded.


## 10. Live update — exact-head A0 CI and corrected ancestry counts (2026-12-03)

This addendum supersedes stale PR-head values and comparison counts in earlier sections where they conflict with the live metadata below.

| PR | Base | Head | State | Exact-head CI evidence |
|---|---|---|---|---|
| #6 | `main` @ `8229c15d457c05eb85f2d93093ad9ee418b9842a` | `phase3/architecture-completion-audit` @ `9523ec1b747b698fa4fdf04d25f71978bc0733db` | Open / Draft / unmerged | Not asserted by this A0 check |
| #7 | `phase3/architecture-completion-audit` @ `f4c5285a9e51b9c855a099ce7d4ac0131a4472ea` | `phase3/a0-framework-free-build` @ `96ecf43203509b75cbb4cbd8f7e44fe6d5cc0621` | Open / Draft / unmerged; mergeable=false | Run [46118911899](https://github.com/marentz120/granular-synth/actions/runs/46118911899): 5/5 jobs completed successfully |
| #10 | `phase4/ui-ux-specification` @ `fb11b4b43d91581208cf9d2120e8b7c66b6ea666` | `impl/integrated-phase4-a0` @ `7e2b52e923bf7e1cb4123fdb6306a439cdbc47bf` | Open / Draft / unmerged | Run [46134456692](https://github.com/marentz120/granular-synth/actions/runs/46134456692): 5/5 jobs completed successfully; separate Phase 4-based integration line |

The PR #7 run jobs are clang-format (advisory), macOS 15 Intel ci-release, macOS 15 Intel ci-debug, macOS 15 ci-debug and macOS 15 ci-release. The advisory formatter job's success is recorded as its job conclusion only, not as a strict formatter gate or a zero-diagnostics measurement.

A fresh branch-ref comparison reports Phase 3 ahead by 1,032 commits and A0 ahead by 10 commits, diverged from merge base `f4c5285a9e51b9c855a099ce7d4ac0131a4472ea`. This updates the older 1,030-commit figure. PR #10's successful run does not synchronize PR #6 or change PR #7 ancestry.

**Disposition:** exact-head A0 CI is now evidenced; ancestry synchronization is still an owner decision. Preserve both branches and continue read-only reconciliation. No branch ref was changed, no merge/rebase/retarget/cherry-pick/code copy was performed, and no implementation or readiness claim was promoted.

The DECISIONS_LOG blob SHA remains `967a29083b3760f34bb5e46d15dcb659d4c2194e`. DEC-043 Standalone-first remains in force; readiness remains 7/66 and R1 traceability 124/124. A0 CI does not authorize A1, DSP, Plugin Shell, AU/VST3 host work, benchmark or hardware testing.

## 11. Next documentary task

Refresh the source-symbol-to-PRE-BND crosswalk against exact PR #18 head `fb6ce0cd317aed1df29fefd83bae48582da872c4` and PR #6 head `9523ec1b747b698fa4fdf04d25f71978bc0733db`. Keep the comparison negative-boundary focused: frame-capacity validation and generation matching do not prove global reservation, allocation materialization, callback/reader quiescence, completion fencing, retirement or shutdown. Do not define a new implementation task or change branch ancestry without the required owner authorization.
