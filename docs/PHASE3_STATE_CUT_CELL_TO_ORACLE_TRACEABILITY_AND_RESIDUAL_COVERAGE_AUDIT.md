# Phase 3 — State/Cut Cell-to-Oracle Traceability and Residual Coverage Audit

**Version:** 0.1 — Standalone state/cut cell-level oracle register (2026-11-30)  
**Status:** Proposed documentary traceability and planned deterministic fixtures only. No test execution, implementation evidence, benchmark, numeric capacity, owner decision or readiness-gate closure is claimed.  
**Scope:** macOS Standalone under DEC-043. AU/VST3 remain approved R1 product formats under DEC-004/026; host-specific engineering and research remain deferred.  
**Authority:** DEC-017/019/020/025/028/039/040/042/043; AC-AUD-028; Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17; IF-01/03/05/06/07/09/11/12; GS-ARC-006/007; GS-MID-001…008; GS-PRS-001…009; GS-SMG-001…021; GS-NFR-001/005/008.  
**Normative sources:** [Feasible-State × Failure-Cut Cross-Product Coverage Audit](PHASE3_FEASIBLE_STATE_FAILURE_CUT_CROSS_PRODUCT_COVERAGE_AUDIT.md), [Per-Operation Failure-Cut Reachability and Incremental Recovery-Vector Audit](PHASE3_PER_OPERATION_FAILURE_CUT_REACHABILITY_AND_INCREMENTAL_RECOVERY_VECTOR_AUDIT.md), [Phase 5 Test Design Backlog](PHASE5_TEST_DESIGN_BACKLOG.md), [Architecture Traceability](PHASE3_ARCHITECTURE_TRACEABILITY.md).

## 1. Purpose and proof boundary

The companion cross-product audit classifies 14 feasible states against FC-0…FC-6, producing 98 documentary cells, and defines 18 cross-state fixtures. Its state-level crosswalk did not yet give every individual cell a stable, independently addressable test-oracle key.

This audit closes that documentary seam by:

1. preserving the 14 state definitions and seven cut meanings without modification;
2. assigning one stable cell-subcase key to every R or C cell;
3. assigning an explicit state invariant and cut oracle to each cell;
4. preserving N/A only where the existing transaction contract has no distinct partial-activation cut;
5. separating cell-isolation fixtures from the existing cross-state RES-FSC fixtures; and
6. identifying the evidence and owner gates that still prevent execution or closure.

This is not a claim that 98 tests have run or passed. The 96 non-N/A subcases below are planned only. The 14 fixture families are a compact parameterized representation: RES-CELL-xx/FC-y identifies one exact state/cut subcase. A C cell is enabled only when its stated overlap, external acknowledgement, platform event or owner-approved condition exists.

## 2. Coverage semantics

| Classification | Meaning | Test-design treatment |
|---|---|---|
| R | Reachable in the state itself or in an operation required to establish/maintain it | Planned cell subcase is applicable |
| C | Conditional on a concurrent operation, external acknowledgement, platform event or owner-gated policy | Planned subcase is conditional; do not force the condition or infer policy |
| N/A | Not a distinct cut under the current state/transaction contract | No test subcase; retain the contract rationale |
| Direct cell oracle | Exact state and cut are isolated by RES-CELL-xx/FC-y | Cell-level planned oracle exists |
| Composite oracle | A multi-state overlap is exercised by RES-FSC-01…18 | Additional cross-state coverage; not a substitute for cell isolation |
| Inherited baseline | Existing operation/capacity/lifecycle fixture family supplies prerequisite assertions | Supporting coverage only; the RES-CELL oracle remains the cell-level key |

The cell key is formed mechanically from the state row and cut column. For example, FS-06 × FC-5 is RES-CELL-06/FC-5. No new formal GS acceptance ID is created.

## 3. Complete 14 × 7 cell register

Each R/C cell below has exactly one planned cell-subcase key. The two N/A cells deliberately have no key.

| Feasible state | FC-0 Admission | FC-1 Prepare | FC-2 Commit validation | FC-3 Partial activation | FC-4 OutcomeUnknown | FC-5 Fence/reclamation | FC-6 Shutdown seal | Fixture family |
|---|---|---|---|---|---|---|---|---|
| FS-00 Stable runtime | R · RES-CELL-00/FC-0 | C · RES-CELL-00/FC-1 | C · RES-CELL-00/FC-2 | C · RES-CELL-00/FC-3 | C · RES-CELL-00/FC-4 | R · RES-CELL-00/FC-5 | C · RES-CELL-00/FC-6 | RES-CELL-00 |
| FS-01 Recording + per-layer Freeze | R · RES-CELL-01/FC-0 | R · RES-CELL-01/FC-1 | R · RES-CELL-01/FC-2 | C · RES-CELL-01/FC-3 | C · RES-CELL-01/FC-4 | R · RES-CELL-01/FC-5 | C · RES-CELL-01/FC-6 | RES-CELL-01 |
| FS-02 Recording + Save | R · RES-CELL-02/FC-0 | R · RES-CELL-02/FC-1 | R · RES-CELL-02/FC-2 | C · RES-CELL-02/FC-3 | C · RES-CELL-02/FC-4 | R · RES-CELL-02/FC-5 | C · RES-CELL-02/FC-6 | RES-CELL-02 |
| FS-03 Freeze snapshot + Save | R · RES-CELL-03/FC-0 | R · RES-CELL-03/FC-1 | R · RES-CELL-03/FC-2 | C · RES-CELL-03/FC-3 | C · RES-CELL-03/FC-4 | R · RES-CELL-03/FC-5 | C · RES-CELL-03/FC-6 | RES-CELL-03 |
| FS-04 Recording + Freeze + Save | R · RES-CELL-04/FC-0 | R · RES-CELL-04/FC-1 | R · RES-CELL-04/FC-2 | C · RES-CELL-04/FC-3 | C · RES-CELL-04/FC-4 | R · RES-CELL-04/FC-5 | C · RES-CELL-04/FC-6 | RES-CELL-04 |
| FS-05 Sample replacement + old readers | R · RES-CELL-05/FC-0 | R · RES-CELL-05/FC-1 | R · RES-CELL-05/FC-2 | R · RES-CELL-05/FC-3 | C · RES-CELL-05/FC-4 | R · RES-CELL-05/FC-5 | C · RES-CELL-05/FC-6 | RES-CELL-05 |
| FS-06 Device reconfiguration + old callback | R · RES-CELL-06/FC-0 | R · RES-CELL-06/FC-1 | R · RES-CELL-06/FC-2 | R · RES-CELL-06/FC-3 | C · RES-CELL-06/FC-4 | R · RES-CELL-06/FC-5 | C · RES-CELL-06/FC-6 | RES-CELL-06 |
| FS-07 MIDI reconnect + old producer/consumer | R · RES-CELL-07/FC-0 | R · RES-CELL-07/FC-1 | R · RES-CELL-07/FC-2 | R · RES-CELL-07/FC-3 | C · RES-CELL-07/FC-4 | R · RES-CELL-07/FC-5 | C · RES-CELL-07/FC-6 | RES-CELL-07 |
| FS-08 Restore + current runtime | R · RES-CELL-08/FC-0 | R · RES-CELL-08/FC-1 | R · RES-CELL-08/FC-2 | N/A — Class A single publication | C · RES-CELL-08/FC-4 | R · RES-CELL-08/FC-5 | C · RES-CELL-08/FC-6 | RES-CELL-08 |
| FS-09 Global Freeze | R · RES-CELL-09/FC-0 | R · RES-CELL-09/FC-1 | R · RES-CELL-09/FC-2 | C · RES-CELL-09/FC-3 | C · RES-CELL-09/FC-4 | R · RES-CELL-09/FC-5 | C · RES-CELL-09/FC-6 | RES-CELL-09 |
| FS-10 Shutdown pre-seal | R · RES-CELL-10/FC-0 | R · RES-CELL-10/FC-1 | R · RES-CELL-10/FC-2 | N/A — partial drain is not activation | C · RES-CELL-10/FC-4 | R · RES-CELL-10/FC-5 | R · RES-CELL-10/FC-6 | RES-CELL-10 |
| FS-11 Partial quarantine | C · RES-CELL-11/FC-0 | C · RES-CELL-11/FC-1 | C · RES-CELL-11/FC-2 | C · RES-CELL-11/FC-3 | R · RES-CELL-11/FC-4 | R · RES-CELL-11/FC-5 | C · RES-CELL-11/FC-6 | RES-CELL-11 |
| FS-12 Persistent disposal after root close | R · RES-CELL-12/FC-0 | R · RES-CELL-12/FC-1 | R · RES-CELL-12/FC-2 | C · RES-CELL-12/FC-3 | C · RES-CELL-12/FC-4 | R · RES-CELL-12/FC-5 | C · RES-CELL-12/FC-6 | RES-CELL-12 |
| FS-13 Cross-domain admitted bundle | R · RES-CELL-13/FC-0 | R · RES-CELL-13/FC-1 | R · RES-CELL-13/FC-2 | R · RES-CELL-13/FC-3 | C · RES-CELL-13/FC-4 | R · RES-CELL-13/FC-5 | C · RES-CELL-13/FC-6 | RES-CELL-13 |

**Reconciliation:** 14 × 7 = 98 cells: 57 R, 39 C and 2 N/A. Therefore 96 planned cell subcases exist. The counts are derived from the preserved cross-product matrix, not from test execution.

## 4. Cut-level oracle contract

The state invariant in §5 is combined with exactly one of these cut oracles. A subcase passes only if both layers of the oracle hold.

| Cut | Required observable / oracle |
|---|---|
| FC-0 Admission | Reject the complete declared bundle before its first side effect if any byte or non-byte dimension is unavailable. The ledger and all pre-existing owner identities remain unchanged; no partial lease, page, queue, writer or completion claim is left behind. |
| FC-1 Prepare | A failed candidate remains unpublished. The predecessor/state owner remains authoritative. Candidate allocations and child obligations stay charged until their own exact disposal, reader and writer predicates close. |
| FC-2 Commit validation | A stale generation, participant set, domain revision or LedgerRevision is rejected before ledger mutation. No operation, snapshot, destination or result is rebound to a newer identity. |
| FC-3 Partial activation | Preserve every participant already committed; block the dependent closure; do not report aggregate success. Continue only with already-reserved forward recovery, separately admitted compensation or quarantine. Apply the state-specific N/A/owner gate without inference. |
| FC-4 OutcomeUnknown | Retain the same transaction, participant, operation, destination and ResourceID identities and their charges. Reconcile the original outcome; never retry as a new identity or duplicate the external side effect. |
| FC-5 Fence/reclamation | Release each exact anchor, payload, page, reader, writer, queue, render generation or disposal record only after its own applicable no-future-entry, admitted-use return, consumer drain, reader quiescence, writer fence and non-RT disposal predicates are evidenced. |
| FC-6 Shutdown seal | Validate and seal the exact accepted set and ledger revision. Every accepted obligation remains represented in the manifest. No clean status is emitted while required work, result reconciliation, callback/reader/worker/persistence or disposal remains unresolved. |

A generic completion flag, timeout, empty queue, stop/destroy return, generation increment or process-exit request is not a substitute for the exact predicate required by the resource owner.

## 5. State-specific invariant composed with the cut oracle

| State | Invariant that every applicable cell must preserve |
|---|---|
| FS-00 | The existing runtime generation remains authoritative while a new operation is admitted as a child/root transaction. A failed new operation cannot mutate or reclaim the stable runtime. |
| FS-01 | Recording writer/watermark, per-layer Freeze source snapshot, pinned pages, writable headroom and independent reader/lease records remain distinct. No partial Freeze descriptor is exposed and no recorder overwrites a leased page. |
| FS-02 | Save captures one immutable generation/watermark. Recording may advance independently; a Save of N cannot mark N+1 clean. Serializer completion is not durable commit. |
| FS-03 | The exact immutable Freeze snapshot generation/range remains readable through every Save reader. Later mutation cannot rebind the captured snapshot or release another reader's lease. |
| FS-04 | Recording, Freeze and Save use one coherent capture boundary while writer, snapshot, pinned/writable pages, reader leases, serializer staging and completion records retain independent lifetimes. |
| FS-05 | The old sample remains valid for every old reader/voice/grain until its exact lease and consumer predicates close. Candidate publication does not release old-generation storage. |
| FS-06 | Device authority, callback registration/anchor/payload, in-flight callback return, audio-consumer drain and old/candidate render generations remain separate. Device stop/destroy alone is not a reuse fence. |
| FS-07 | MIDI producer epoch, producer callback anchor, active/candidate/retiring queue sets and consumer backlog remain distinct. Old events are never retagged into the successor generation. |
| FS-08 | Restore remains Class A: the current runtime is authoritative until one complete candidate publication. FC-3 is N/A; candidate failure never creates a second active document/runtime. |
| FS-09 | Four exact Global Freeze participant identities and one logical aggregate boundary remain represented. Mixed preparation remains owner-gated by AC-AUD-028; no subset or all-or-nothing result is inferred. |
| FS-10 | Shutdown retains the exact accepted root/child set, reservations, owner receipts and manifest revision. Partial drain is not activation; clean status waits for all required close predicates. |
| FS-11 | Quarantined obligations remain charged and owned. Unrelated progress is permitted only with proven disjoint capacity and dependency closure; no quarantined capacity is borrowed or treated as free. |
| FS-12 | TransferID and ResourceID bind source/destination ownership. Physical bytes are counted once, but coexisting owner/replay/disposal records remain charged until destination reconciliation and exact disposal evidence. |
| FS-13 | The immutable participant/dependency set and global reservation vector are admitted atomically. Root/child capacity is not double-reserved; distinct obligations remain distinct; partial commits preserve exact committed authority. |

## 6. Relationship to existing composite and inherited fixture families

The new RES-CELL families isolate each single-state/cut cell. They do not replace the existing operation-level, capacity, lifecycle or cross-state tests.

### 6.1 Existing composite cross-state fixtures

| Existing fixtures | Composite scenario retained |
|---|---|
| RES-FSC-01…04 | Recording + Freeze + Save admission, preparation, validation and ambiguous acknowledgement |
| RES-FSC-05/06 | Sample replacement + device/render reconfiguration; atomic admission and partial activation |
| RES-FSC-07/08 | Device callback + MIDI producer/consumer; distinct capacities and out-of-order fences |
| RES-FSC-09/10 | Restore + Save; independent candidate/snapshot/durable identities |
| RES-FSC-11/12 | Four-participant Global Freeze + recording + Save; AC-AUD-028 remains open |
| RES-FSC-13/14/18 | Shutdown overlapping accepted recording/Freeze/Save and old callback obligations |
| RES-FSC-15/17 | Quarantine + persistent disposal; exact identity and independent fence closure |
| RES-FSC-16 | Multi-domain partial commit and dependent-closure blocking |

These composite fixtures are additional coverage. They are not counted as one-to-one coverage of the 98 single-state cells.

### 6.2 Inherited state-level baseline families

| State | Existing supporting fixture families |
|---|---|
| FS-00 | RES-GVEC-01…18; RES-CAPOWN-01…12 |
| FS-01 | RES-OPFC-10/11; RES-FCE-11/14; recording/Freeze lifecycle fixtures |
| FS-02 | RES-OPFC-03/04; RES-FCE-04/14 |
| FS-03 | RES-OPFC-03/04/12; RES-FCE-11/14 |
| FS-04 | RES-FCE-14; RES-OPFC-17 |
| FS-05 | RES-MAT-01…27; RES-PRE-01…14; RES-OPFC-05 |
| FS-06 | RES-OPFC-05…07; RES-FCE-10/11 |
| FS-07 | RES-OPFC-08/09; RES-FCE-11 |
| FS-08 | RES-OPFC-01/02; RES-FCE-03…05 |
| FS-09 | RES-OPFC-12; RES-CUT-11; RES-FCE-14 |
| FS-10 | RES-CUT-17; RES-FCE-12/13; RES-OPFC-13/14 |
| FS-11 | RES-CUT-13/16/17; RES-FCE-10/11/13 |
| FS-12 | RES-OPFC-15/16; RES-FCE-15/18 |
| FS-13 | RES-GVEC-01…18; RES-FCE-01/14; RES-OPFC-17/18 |

The inherited families supply operation and dimension assertions. The RES-CELL subcase adds the missing explicit state/cut pairing and composed oracle. No family is treated as an executed result.

## 7. Residual coverage disposition

| Item | Result |
|---|---|
| State/cut classifications | 98/98 mapped to the preserved R/C/N/A matrix |
| Non-N/A cell oracles | 96/96 assigned a unique RES-CELL-xx/FC-y subcase |
| N/A cells | 2/2 have an explicit transaction-contract rationale |
| Cell fixture families | 14 planned families, RES-CELL-00…13 |
| Composite cross-state fixtures | Existing RES-FSC-01…18 retained independently |
| Executed tests / passing results | 0 claimed |
| Numeric capacity or liveness proof | Not established by this audit |

The previous residual was not a missing state classification; it was the lack of a stable cell-level oracle key. That documentary gap is now mapped. The substantive engineering residuals remain:

- **Q-T07:** finite enforced CPU/memory/voice/grain/worker/reader/producer/callback/queue/completion/retirement/quarantine maxima and measured evidence remain open.
- **Q-T16:** opaque decoder-private workspace remains unknown; no total process-memory bound is claimed.
- **Q-T17:** device callback no-future-entry, in-flight return, MIDI producer and consumer quiescence require exact platform/API evidence.
- **Q-T15:** persistence/container/codec/durable-commit semantics remain open; Save FC-3 stays conditional.
- **AC-AUD-028:** Global Freeze mixed-preparation policy remains an owner decision; FS-09 FC-3/FC-4 cannot be executed as a policy assertion until resolved.
- **Multiple open documents:** no second root/document is assumed or selected.
- **Executor liveness/fairness and process-exit behavior:** safety oracles do not establish eventual service or a universal external callback fence.

The 96 subcases are planned test design, not Phase 5 authorization. Conditional subcases are not forced where the prerequisite state or approved policy is absent.

## 8. Decision, requirement and readiness consistency

- DECISIONS_LOG.md is not modified. Its current blob SHA remains 967a29083b3760f34bb5e46d15dcb659d4c2194e.
- DEC-025 recording persistence, DEC-042 Source Snapshot/one logical four-layer Freeze boundary and DEC-043 Standalone-first sequencing remain unchanged.
- DEC-004/026 approved AU/VST3 product-format scope is preserved; no host-specific engineering or research is reactivated.
- AC-AUD-028 and multiple-open-document policy remain owner-gated.
- The recorded R1 acceptance/release-gate traceability baseline remains 124/124 documentary links.
- The recorded Standalone readiness snapshot remains 7/66. No SG criterion or Q-T gate is closed by adding planned fixture keys.
- No numeric limit, API/ABI, executor, allocator, synchronization primitive, timeout, recovery algorithm or product policy is selected.

## 9. Scope guardrails

No source code, DSP, Plugin Shell, UI, AU/VST3 host research/implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or PR merge is authorized or performed by this audit.

## Conditional-cell prerequisite and evidence-gate crosswalk — 2026-11-30

The [Conditional Cell Prerequisite and Evidence-Gate Matrix](PHASE3_CONDITIONAL_CELL_PREREQUISITE_AND_EVIDENCE_GATE_MATRIX.md) expands the 39 C classifications into explicit scenario prerequisites, deterministic model assertions and separate platform, persistence, capacity and owner gates.

- Every C cell remains C; no conditional cell is promoted to Reachable or N/A.
- A missing scenario prerequisite is Not Applicable for that run, not a pass.
- A deterministic model assertion does not close Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17 or prove external API behavior.
- FS-09 × FC-3/FC-4/FC-6 retains AC-AUD-028 for policy-dependent Global Freeze outcomes; structural identity/retention assertions remain policy-neutral.
- The current 14-state matrix does not assume multiple open documents.
- RES-CELL-xx/FC-y keys, 96 planned subcases and RES-FSC-01…18 are unchanged. No Phase 5 execution is authorized.
