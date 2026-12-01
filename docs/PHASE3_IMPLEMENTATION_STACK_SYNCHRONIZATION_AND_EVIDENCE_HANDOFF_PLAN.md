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
