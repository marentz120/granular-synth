# Phase 3 — Feasible-State × Failure-Cut Cross-Product Coverage Audit

**Version:** 0.1 — Standalone feasible-state/failure-cut cross-product (2026-11-30)  
**Status:** Proposed documentary reachability and coverage audit; 18 planned deterministic fixtures only. No numeric capacity, recovery policy, implementation, benchmark, Phase 5 execution or readiness-gate closure is approved.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 remain approved R1 product formats under DEC-004/026; host-specific engineering remains deferred.  
**Authority:** DEC-017/019/020/025/028/039/040/042/043; AC-AUD-028; Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17; IF-01/03/05/06/07/09/11/12; GS-ARC-006/007; GS-MID-001…008; GS-PRS-001…009; GS-SMG-001…021; GS-NFR-001/005/008.  
**Normative companions:** [Feasible-State Capacity Enumeration and Global Reservation Vector Proof](PHASE3_FEASIBLE_STATE_CAPACITY_ENUMERATION_AND_GLOBAL_RESERVATION_VECTOR_PROOF.md), [Per-Operation Failure-Cut Reachability and Incremental Recovery-Vector Audit](PHASE3_PER_OPERATION_FAILURE_CUT_REACHABILITY_AND_INCREMENTAL_RECOVERY_VECTOR_AUDIT.md), [Failure-Cut Evidence Provenance and Recovery-Capacity Matrix](PHASE3_FAILURE_CUT_EVIDENCE_PROVENANCE_AND_RECOVERY_CAPACITY_MATRIX.md), [Resource Coordinator Admission Transaction Audit](PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md), [Threading and Ownership Specification](THREADING_AND_OWNERSHIP_SPECIFICATION.md).

## 1. Purpose and proof boundary

The feasible-state proof defines 14 system states and the global byte/non-byte reservation vector. The operation audit defines eight operation families across FC-0…FC-6. The missing cross-product view is whether a failure cut remains safe when the operation is embedded in a required or admitted concurrent state, including obligations owned by other domains.

This audit therefore:

1. classifies all **14 × 7 = 98 state/cut cells** using the existing reachability vocabulary;
2. distinguishes a cut belonging to the state itself from a cut introduced by a concurrent operation;
3. records the canonical dimensions that remain live at the cut;
4. identifies high-risk cross-domain intersections not isolated by an operation-only table; and
5. adds targeted planned fixtures without creating a new capacity pool or changing a product decision.

This is a **coverage and reachability audit**, not a proof that every reachable cut has a selected recovery algorithm or sufficient numeric capacity. The global vector remains symbolic. Unknown dimensions remain OPEN, not zero. A state/cut cell marked Reachable does not imply that its implementation or recovery path exists.

## 2. Notation and interpretation

| Mark | Meaning |
|---|---|
| **R** | Reachable in the state itself or in an operation required to establish/maintain that state. |
| **C** | Conditional on a concurrent operation, selected persistence/platform behavior, external acknowledgement, or owner-gated policy. The condition is not assumed true. |
| **N/A** | Not a distinct cut under the current state/transaction contract. This is not a claim that the failure is impossible elsewhere. |

The columns are the existing cuts:

- **FC-0 Admission:** complete bundle cannot be reserved or a pre-boundary claim is rejected.
- **FC-1 Prepare:** candidate/job/materialization fails before authority changes.
- **FC-2 Commit validation:** expected generation/revision/ledger identity is stale or invalid before mutation.
- **FC-3 Partial activation:** at least one independently visible participant commits while a dependent participant does not.
- **FC-4 OutcomeUnknown:** an external or participant side effect may have committed but its acknowledgement/result is ambiguous.
- **FC-5 Fence/reclamation:** a writer, producer, callback, reader, consumer or disposal predicate is not yet proven.
- **FC-6 Shutdown seal:** shutdown overlaps accepted work or cannot atomically seal/reconcile the accepted set.

A cell may be reached by more than one operation in the state. The matrix classifies the state envelope, not a new transaction class. Operation-specific restrictions in the per-operation audit continue to govern: Restore is Class A; Save is Class D; device/MIDI/recording are Class C; Global Freeze is Class B; shutdown is an accepted-set close graph; persistent transfer is a durable handoff.

## 3. State × failure-cut matrix

The state identifiers and descriptions are inherited unchanged from the Feasible-State Capacity Enumeration proof.

| Feasible state | FC-0 | FC-1 | FC-2 | FC-3 | FC-4 | FC-5 | FC-6 |
|---|---:|---:|---:|---:|---:|---:|---:|
| FS-00 Stable runtime | R | C | C | C | C | R | C |
| FS-01 Recording + per-layer Freeze | R | R | R | C | C | R | C |
| FS-02 Recording + Save | R | R | R | C | C | R | C |
| FS-03 Freeze snapshot + Save | R | R | R | C | C | R | C |
| FS-04 Recording + Freeze + Save | R | R | R | C | C | R | C |
| FS-05 Sample replacement + old readers | R | R | R | R | C | R | C |
| FS-06 Device reconfiguration + old callback | R | R | R | R | C | R | C |
| FS-07 MIDI reconnect + old producer/consumer | R | R | R | R | C | R | C |
| FS-08 Restore + current runtime | R | R | R | N/A | C | R | C |
| FS-09 Global Freeze | R | R | R | C | C | R | C |
| FS-10 Shutdown pre-seal | R | R | R | N/A | C | R | R |
| FS-11 Partial quarantine | C | C | C | C | R | R | C |
| FS-12 Persistent disposal after root close | R | R | R | C | C | R | C |
| FS-13 Cross-domain admitted bundle | R | R | R | R | C | R | C |

### 3.1 Cell interpretation

- **FS-00:** admission and reclamation are inherent to a live runtime; preparation, validation, partial activation, unknown acknowledgement and shutdown are conditional on a new operation overlapping the stable state.
- **FS-01:** recording and per-layer Freeze require admission, preparation and publication validation. FC-3 remains conditional because the exact per-layer publication transaction boundary is not inferred here. Source-reader and retained-page reclamation are independently reachable.
- **FS-02/FS-03:** Save and its serializer/readers are active in the state; Save FC-3 remains conditional on the still-open Q-T15 durable-container/commit protocol. Recording or Freeze ownership is not released by Save completion.
- **FS-04:** all three workflows coexist. The cut must be evaluated against the identity-union of recording pages/writable headroom, Freeze snapshot/leases and Save staging/readers/results. FC-3 is conditional on the actual participant boundaries; no shared-payload byte is charged twice.
- **FS-05:** sample replacement has a candidate and an old generation with readers, so prepare, validation, partial successor publication and old-generation reclamation are reachable. An ambiguous publication acknowledgement is conditional.
- **FS-06:** device/render preparation and participant activation may overlap an old callback. Callback no-future-entry, in-flight return, consumer drain and resource disposal remain independent; an ambiguous platform/participant acknowledgement is conditional.
- **FS-07:** producer/queue-set transition and old consumer backlog make partial routing and reclamation reachable. Producer callback return is distinct from consumer drain; ambiguous endpoint/routing acknowledgement is conditional.
- **FS-08:** Restore retains the current runtime while preparing a candidate. FC-3 is N/A under the Class A single runtime publication contract; exposing child commits would violate/reopen that classification. Publication acknowledgement ambiguity and old-reader reclamation remain possible.
- **FS-09:** all four Global Freeze participant outcomes and the aggregate are represented. FC-3 is conditional and owner-gated by AC-AUD-028; the matrix does not select subset activation or all-or-nothing behavior.
- **FS-10:** shutdown has admission, prepare, validation, unresolved-outcome and reclamation states; partial drain is not product activation, so FC-3 is N/A. FC-6 is the state’s defining boundary.
- **FS-11:** admission/preparation/validation/activation in an affected domain are conditional on proven disjointness; unknown outcomes and retained fence/reclamation obligations are intrinsic to quarantine. Quarantine does not make its capacity available to unrelated work.
- **FS-12:** persistent disposal requires admission, preparation and ownership validation. Partial handoff and unknown acknowledgement are conditional on separately observable destination/source commits. Reclamation remains reachable but is gated by exact destination ownership and disposal evidence.
- **FS-13:** every operation admitted into the bundle contributes its own cuts. Partial activation and reclamation are reachable; FC-4/FC-6 are conditional on an ambiguous participant or shutdown overlap.

## 4. Cross-product accounting invariants

Every cell uses the same canonical identity-aware accounting rules. It does not add a second “failure-cut pool”.

### 4.1 Physical bytes

For each state/cut pair, take the union of distinct ResourceID/allocation-generation identities across all live domains:

`B_cut = bytes(identity_union(active, candidate, staging, reserved, retiring, quarantined, persistent))`

- A shared immutable sample or Freeze payload is charged once by its physical allocation identity.
- A copy, conversion, serializer staging buffer or moving-reallocation destination is a distinct allocation.
- Reserved-but-unmaterialized extent transfers to the allocation identity under the same charge.
- Old and successor generations coexist until their own reader/consumer/fence/disposal predicates pass.
- Opaque decoder-private workspace and platform-private buffers remain separate unknown terms under Q-T16/Q-T03; they are not set to zero.

### 4.2 Non-byte dimensions remain separate

The cross-product must retain, where applicable:

- root transactions and child operations;
- preparation jobs, worker attempts and execution slots;
- permit, replay, terminal, reconciliation and status records;
- reader instances and generation-bound lease records;
- pinned pages and writable-page headroom;
- writer capabilities, recording attempts and writer-fence receipts;
- audio/device callback anchors and in-flight callbacks;
- MIDI producer anchors/epochs and producer callbacks;
- queue-set slots and consumer backlog;
- render/voice/grain pool slots;
- retirement tickets, disposal completions and persistent ownership identities;
- shutdown manifest entries and quarantine/lifecycle records.

An endpoint count is not a producer-stream maximum; a callback-anchor count is not an in-flight callback count; a page count is not a lease-record count; and a byte budget is not proof that any of these non-byte pools fit.

### 4.3 Root/child and shared-pool conservation

- A child operation inherits the already admitted root envelope. It cannot reserve the same headroom again under a second root charge.
- A distinct child allocation or non-byte obligation still consumes its own identity/dimension.
- A shared physical slot may represent multiple logical obligations only under the existing composite-record proof: disjoint fields, exact generation ownership, independent writer/consumer rules and a release predicate covering every represented obligation.
- If the proof does not apply, count distinct slots. No cross-domain aliasing is inferred from matching names or similar lifetimes.
- Any extension is admitted atomically before the next allocation or irreversible boundary. A failed dimension rejects the complete bundle without partial ledger mutation.

## 5. High-risk cross-domain intersections

These intersections require explicit cross-product coverage because independent operation audits do not, by themselves, prove their simultaneous occupancy or release behavior.

| Intersection | Primary cuts | Distinct obligations that must coexist | Required disposition |
|---|---|---|---|
| FS-04 Recording + Freeze + Save | FC-0/1/2/4/5/6 | writer attempt/fence, pinned and writable pages, Freeze snapshot, source/Save reader leases, serializer staging, terminal/reconciliation, retirement/disposal | Atomic admission; same capture generation; independent lease release; no clean close while any accepted reader/writer remains |
| FS-05 Sample replacement + FS-06 Device/render reconfiguration | FC-0/1/3/5 | old sample readers, candidate sample, old/candidate render generations, callback anchor/payload, voice/grain references, retirement and disposal | One global bundle; no local subsystem spends the same headroom; each old generation waits on its own readers/consumer |
| FS-06 Device callback + FS-07 MIDI producer/consumer | FC-0/3/4/5 | device callback anchors/in-flight callbacks, MIDI producer anchors/epochs, queue sets, consumer backlog, separate terminal/fence records | Callback and producer capacities remain distinct; producer return cannot release device callback storage and vice versa |
| FS-08 Restore + FS-02 Save | FC-0/1/2/4/5 | current runtime, Restore candidate/decode workspace, Save snapshot generation, independent readers/leases, serializer staging, child attempts and results | Root/child accounting is identity-aware; Save cannot silently rebind to Restore candidate or a newer generation |
| FS-09 Global Freeze + recording + Save | FC-0/1/3/4/5 | four participant identities/results, aggregate result, recording pages/writable headroom, source snapshot, Save readers/staging | Reserve all four participant envelopes and overlapping recording/Save obligations; preserve AC-AUD-028 without selecting mixed-result policy |
| FS-10 Shutdown + FS-04 recording/Freeze/Save | FC-5/6 | accepted root/child set, writer and reader identities, four Freeze participants if applicable, Save destination, manifest and close-scope records | Validate-and-seal exact accepted set; manifest references existing reservations; no clean status until all required predicates resolve |
| FS-10 Shutdown + FS-06 old callback | FC-5/6 | callback registration/anchor/payload, no-future-entry evidence, in-flight return, audio-consumer drain, render retirement and manifest | Stop/destroy/timeout is not a platform fence; preserve exact anchor and withhold clean status |
| FS-11 Quarantine + FS-12 persistent disposal | FC-4/5/6 | quarantined old allocation/anchor/lease, TransferID, destination owner record, persistent disposal identity and replay retention | No capacity borrowing or physical reuse before destination ownership and all applicable fences are proven |
| FS-13 Multi-domain admitted bundle | FC-0/2/3/4/5/6 | all distinct domain reservations, participant/dependency set, terminal/reconciliation destinations, independent fences and manifest | Whole-bundle admission; immutable participant graph; dependent closure blocked after partial commit; exact accepted-set shutdown |

## 6. Coverage crosswalk to existing planned fixtures

The prior fixture families remain the baseline for single-state and operation-level behavior. The new cross-product fixtures below add simultaneous-state assertions; they do not replace or duplicate the prior oracles.

| Feasible-state family | Existing baseline fixtures |
|---|---|
| FS-00 stable runtime/global occupancy | RES-GVEC-01…18; RES-CAPOWN-01…12 |
| FS-01 per-layer Freeze/recording retention | RES-OPFC-10/11; RES-FCE-11/14; existing recording/Freeze lifecycle fixtures |
| FS-02 recording + Save | RES-OPFC-03/04; RES-FCE-04/14 |
| FS-03 Freeze snapshot + Save | RES-OPFC-03/04/12; RES-FCE-11/14 |
| FS-04 recording + Freeze + Save | RES-FCE-14; RES-OPFC-17 |
| FS-05 sample replacement + old readers | RES-MAT-01…27; RES-PRE-01…14; RES-OPFC-05 |
| FS-06 device/render + old callback | RES-OPFC-05…07; RES-FCE-10/11 |
| FS-07 MIDI producer/queue transition | RES-OPFC-08/09; RES-FCE-11 |
| FS-08 Restore + current runtime | RES-OPFC-01/02; RES-FCE-03…05 |
| FS-09 Global Freeze | RES-OPFC-12; RES-CUT-11; RES-FCE-14 |
| FS-10 shutdown pre-seal | RES-CUT-17; RES-FCE-12/13; RES-OPFC-13/14 |
| FS-11 partial quarantine | RES-CUT-13/16/17; RES-FCE-10/11/13 |
| FS-12 persistent disposal after root close | RES-OPFC-15/16; RES-FCE-15/18 |
| FS-13 cross-domain admitted bundle | RES-GVEC-01…18; RES-FCE-01/14; RES-OPFC-17/18 |

The crosswalk records planned design coverage, not executed evidence. A fixture family is not a substitute for checking the exact state/cut preconditions and identity oracle in the new cross-product fixtures.

## 7. New planned deterministic fixtures — not executed

Contract: this audit. The following 18 fixtures are design oracles only; they are not formal acceptance IDs and do not authorize Phase 5 execution.

| Fixture | State/cut intersection | Stimulus | Required observable / oracle |
|---|---|---|---|
| RES-FSC-01 | FS-04 × FC-0 | Recording + Freeze + Save requests are admitted while one non-byte dimension (for example, a lease, writable-page or terminal slot) is unavailable | Reject the complete bundle before side effects; no partial lease/page/serializer charge; existing writer and Freeze ownership remain intact |
| RES-FSC-02 | FS-04 × FC-1 | One preparation/materialization fails after other participants have prepared | Preserve every accepted identity; dispose only unpublished candidates after exact writer/reader fences; no peer lease or shared payload is released by another participant's failure |
| RES-FSC-03 | FS-04 × FC-2 | LedgerRevision or one domain revision changes between snapshot capture and admission/commit validation | Reject before mutation; retain exact existing reservations; no stale capture is rebound to a newer recording or Freeze generation |
| RES-FSC-04 | FS-04 × FC-4 | Save/Freeze acknowledgement is lost after a possible participant commit while recording continues | OutcomeUnknown retains the same TransactionID/ParticipantID/ResourceID and capture boundary; reconcile without duplicate bytes, leases or side effects |
| RES-FSC-05 | FS-05 + FS-06 × FC-0 | Sample replacement and device/render reconfiguration request overlapping old-reader/callback and candidate capacity | Coordinator admits the complete cross-domain union or rejects it atomically; old sample/render/callback remain valid; no independent local budget double-spends headroom |
| RES-FSC-06 | FS-05 + FS-06 × FC-3 | Device participant commits while dependent render successor or sample publication is not yet authoritative | Preserve committed device authority; block dependent activation; retain old sample readers/render/callback and use only pre-reserved recovery or quarantine |
| RES-FSC-07 | FS-06 + FS-07 × FC-0 | Device callback and MIDI producer/queue successor are admitted concurrently with one shared ledger | Callback-anchor/in-flight and producer-anchor/queue capacities are separate dimensions; rejection of either rejects the complete declared bundle |
| RES-FSC-08 | FS-06 + FS-07 × FC-5 | Device callback return and MIDI producer return/consumer drain arrive independently and out of order | Each exact anchor/queue is released only by its own no-future-entry/return/consumer predicates; no cross-domain fence substitution |
| RES-FSC-09 | FS-08 + FS-02 × FC-1 | Restore decode/migration and Save serializer staging/readers overlap | Root/child jobs inherit root reservation; independent Save leases and staging remain charged; failure of one candidate does not release the other's reader or bytes |
| RES-FSC-10 | FS-08 + FS-02 × FC-4 | Restore publication or Save durable acknowledgement becomes OutcomeUnknown while the other operation continues | Same operation identity is reconciled against its original destination; no cross-rebind between current runtime, Restore candidate and Save snapshot |
| RES-FSC-11 | FS-09 + recording + Save × FC-0 | Four-participant Global Freeze overlaps recording writable-page retention and Save staging/readers | Reserve four participant outcomes plus aggregate and all recording/Save dimensions atomically; no double-count of shared snapshot bytes; AC-AUD-028 remains unresolved |
| RES-FSC-12 | FS-09 + recording + Save × FC-1/3 | One Freeze participant preparation fails or becomes unknown while recording/Save remain active | Preserve all four participant identities and aggregate; no subset activation or inferred all-or-nothing policy; recording/Save ownership remains independent |
| RES-FSC-13 | FS-10 + FS-04 × FC-6 | Shutdown starts while recording, Freeze and Save have accepted readers/writer/participant obligations | Manifest contains the exact accepted root/child and participant identities/revisions; seal is withheld on mismatch; no clean status while required obligations remain |
| RES-FSC-14 | FS-10 + FS-06 × FC-5/6 | Shutdown overlaps an old device callback with unknown platform no-future-entry or in-flight return | Preserve callback anchor/payload/render charge; manifest names exact registration generation; stop/destroy/timeout cannot authorize reuse or clean exit |
| RES-FSC-15 | FS-11 + FS-12 × FC-4/5 | A quarantined allocation/anchor outlives its root while persistent transfer/disposal acknowledgement is unknown | Retain one physical ResourceID charge and both required metadata identities; no unrelated domain borrows retained capacity; same TransferID reconciles |
| RES-FSC-16 | FS-13 × FC-3 | A multi-domain bundle partially commits and one participant fails | Immutable participant/dependency set; committed participants remain authoritative; dependent closure is blocked; recovery is pre-reserved forward recovery, separately admitted compensation or quarantine |
| RES-FSC-17 | FS-13 × FC-5 | Callback, producer, reader, consumer, writer and disposal fences complete in different orders | No generic Done bit or first-arriving fence releases another identity; physical reuse waits for the complete predicate set of that resource |
| RES-FSC-18 | FS-13 × FC-6 | Shutdown begins after a multi-domain bundle is admitted but before every participant is terminal/reconciled | Manifest references every accepted participant and canonical reservation/ledger revision; validate-and-seal fails on set drift; clean status remains false |

**Shared oracle:** feasible-state ID; cut ID; immutable operation/transaction/participant/dependency identities; root/child and namespace generations; expected/current domain and ledger revisions; identity-unioned ResourceID byte extents; separate lease/page/writer/callback/producer/queue/job/terminal/reconciliation/retirement/disposal/quarantine/manifest occupancy; exact owner receipts; independent fence evidence; same-identity OutcomeUnknown reconciliation; exact physical-reuse and clean-shutdown decisions.

## 8. Evidence gaps and owner-gated boundaries

- **Q-T07:** no numeric memory, voice/grain, worker, reader, producer, callback, queue, completion, retirement or quarantine maxima are selected. This audit does not claim that the symbolic envelope is finite.
- **Q-T16:** decoder-private workspace is unknown until the selected decoder/API evidence establishes its bound.
- **Q-T17:** device callback no-future-entry, in-flight return and MIDI producer callback/consumer guarantees remain platform evidence gates.
- **Q-T15:** Save FC-3 and durable acknowledgement semantics remain conditional on the selected container/codec/file-commit design.
- **AC-AUD-028:** four Global Freeze participants and aggregate are always represented; mixed preparation publication/rollback semantics remain an owner decision. No subset or all-or-nothing policy is selected.
- **Multiple open documents:** no second document/root is assumed. Multi-document overlap remains owner-gated.
- **Process exit:** no external callback anchor is reclaimed merely because process shutdown is requested or an API call returns.
- **Executor liveness/fairness:** this matrix is a safety/coverage model, not proof that every queued operation eventually runs.

No owner decision is newly required to record these boundaries. If a future implementation needs to choose one of the owner-gated policies, it must stop at that decision rather than infer it from this audit.

## 9. Traceability and closure disposition

- The 14 feasible-state IDs and their meanings remain owned by the Feasible-State Capacity Enumeration proof.
- The FC-0…FC-6 meanings and operation transaction classes remain owned by the Per-Operation Failure-Cut audit and Cross-Domain Dependency Graph.
- The vector remains the existing Resource Coordinator/global reservation vector. This audit adds no pool, no numeric maximum and no capacity charge.
- RES-FSC-01…18 are planned fixtures only. They add no formal R1 acceptance IDs and are not executed tests.
- R1 acceptance/release-gate traceability remains 124/124 as recorded in the current PR baseline; this audit adds cross-product validation design, not test evidence.
- The documentary Standalone readiness snapshot remains 7/66. No SG criterion, Q-T gate or owner decision is closed.
- DECISIONS_LOG.md is not modified. DEC-017/019/020/025/028/039/040/042/043 remain authoritative. DEC-043 keeps active engineering Standalone-only without changing approved AU/VST3 R1 product scope.

No source code, DSP, Plugin Shell, UI, AU/VST3 host implementation/research, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or PR merge was performed.


## 10. Cell-level oracle companion — 2026-11-30

The [State/Cut Cell-to-Oracle Traceability and Residual Coverage Audit](PHASE3_STATE_CUT_CELL_TO_ORACLE_TRACEABILITY_AND_RESIDUAL_COVERAGE_AUDIT.md) assigns a stable planned oracle key to every R/C cell in this audit's 14 × 7 matrix.

- 98 cells remain classified as 57 R, 39 C and 2 N/A.
- The 96 non-N/A cells map to RES-CELL-00…13 with subcase keys RES-CELL-xx/FC-y.
- The two N/A cells remain FS-08 × FC-3 (Restore Class A single publication) and FS-10 × FC-3 (shutdown partial drain is not activation).
- RES-FSC-01…18 continue to cover selected composite cross-state intersections; they are not conflated with the 96 cell-isolation subcases.
- All RES-CELL fixtures are planned only. This companion adds no formal acceptance IDs, executed results, numeric capacity or readiness-gate closure.

## 11. Conditional-cell prerequisite and evidence-gate companion — 2026-11-30

The [Conditional Cell Prerequisite and Evidence-Gate Matrix](PHASE3_CONDITIONAL_CELL_PREREQUISITE_AND_EVIDENCE_GATE_MATRIX.md) supplies the exact trigger and gate for each of the 39 C cells.

- The 57 R / 39 C / 2 N/A classification is preserved.
- Conditional cells are activated only when their stated overlap, revision race, external acknowledgement or owner-governed condition exists.
- Q-T07 capacity, Q-T15 durability, Q-T16 decoder and Q-T01/Q-T03/Q-T17 platform evidence are separate gates; a synthetic model event does not close them.
- AC-AUD-028 applies only to policy-dependent Global Freeze cells in FS-09. No second open document is inferred.
- No fixture, formal acceptance ID, numeric capacity or readiness closure is added.
