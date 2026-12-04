# Phase 3 — Conditional Cell Prerequisite and Evidence-Gate Matrix

**Version:** 0.1 — Conditional-cell activation/evidence crosswalk (2026-11-30)  
**Status:** Proposed documentary gate map and planned-oracle prerequisites only. No tests, implementation, platform behavior, finite capacity, owner decision or readiness-gate closure is claimed.  
**Scope:** macOS Standalone under DEC-043. AU/VST3 remain approved R1 product formats under DEC-004/026; host-specific engineering and research remain deferred.  
**Authority:** DEC-025/028/039/040/042/043; AC-AUD-028; Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17; IF-01/03/05/06/07/09/11/12.  
**Normative sources:** [State/Cut Cell-to-Oracle Traceability](PHASE3_STATE_CUT_CELL_TO_ORACLE_TRACEABILITY_AND_RESIDUAL_COVERAGE_AUDIT.md), [Feasible-State × Failure-Cut Cross-Product](PHASE3_FEASIBLE_STATE_FAILURE_CUT_CROSS_PRODUCT_COVERAGE_AUDIT.md), [Standalone Executor and Callback Quiescence Evidence Gate](PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md), [Worker Boundary Inventory and Fence Evidence Matrix](PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md), [Readiness Gate](PHASE3_STANDALONE_ARCHITECTURE_READINESS_GATE.md).

## 1. Purpose and disposition

The 14-state × 7-cut register contains 98 documentary cells: 57 Reachable (R), 39 Conditional (C) and 2 contract-based N/A. The cell-to-oracle audit assigns a stable key to all 96 R/C subcases. This document resolves the remaining activation ambiguity for the 39 C cells: what exact scenario must exist, what evidence gate applies, and what may be asserted without pretending that the external or owner gate is closed.

**Reconciliation:**
- 39/39 conditional cells have an explicit scenario prerequisite and a gate classification below.
- 39/39 retain their existing C classification; none is promoted to R or N/A.
- All 39 have a deterministic model-level assertion, but that is test-design eligibility only—not test execution or runtime/platform proof.
- The three FS-09 Global Freeze conditional cells retain the AC-AUD-028 owner gate for policy-dependent outcome assertions.
- The two existing N/A cells remain FS-08 × FC-3 (Restore Class A single publication) and FS-10 × FC-3 (shutdown partial drain is not activation).
- RES-CELL-xx/FC-y keys and RES-FSC-01…18 composite fixtures are unchanged. No new formal acceptance IDs are introduced.

## 2. Gate vocabulary

| Code | Gate | What it controls |
|---|---|---|
| SYN | Scenario prerequisite / deterministic fault injection | The overlap, accepted operation, revision race or ambiguous result must be explicitly created. If absent, the conditional subcase is Not Applicable for that run—not Passed. |
| CAP | Q-T07 finite capacity evidence | Actual pool maxima, occupancy and saturation claims. Symbolic fail-closed model assertions may be designed, but no numeric bound is inferred. |
| PERSIST | Q-T15 persistence/durability evidence | Container, durable commit, migration, Collect, ownership-transfer and durable acknowledgement semantics. |
| DECODE | Q-T16 decoder evidence | Decoder format/workspace, active-call and worker lifecycle. Opaque decoder-private workspace is never assumed to be zero. |
| PLATFORM | Q-T01/Q-T03/Q-T17 platform/executor evidence | Selected framework/target, Core Audio/Core MIDI concurrency, callback entry/return, consumer drain and exact platform fences. |
| OWNER | AC-AUD-028 owner decision | Global Freeze mixed-result preparation and policy-dependent aggregate outcome. Structural identity/retention assertions remain policy-neutral. |
| ROOT-OWNER | Multiple-open-document policy | Root/document concurrency only if a scenario explicitly adds another open document. The current 14-state set does not assume a second root. |
| LIVE | Executor fairness/liveness evidence | Eventual service and starvation claims. Safety oracles in this matrix do not establish liveness. |

A cell can carry multiple gates. A gate controls only the claim it owns: for example, Q-T17 does not block a pure stale-generation model, but it does block a claim that a real Core Audio/Core MIDI unregister operation prevents all future or in-flight callbacks.

## 3. Complete conditional-cell prerequisite matrix

| Cell key | Exact prerequisite to instantiate the conditional cut | Evidence/owner gate | Deterministic model-level assertion available without closing the external gate |
|---|---|---|---|
| `RES-CELL-00/FC-1` | A new root/child operation is accepted and enters Prepare while the existing runtime remains live; candidate and predecessor obligations coexist. | CAP (Q-T07) for real admission/cleanup maxima; no owner policy is implied. | Inject Prepare failure; prove candidate remains unpublished, predecessor remains authoritative, and candidate cleanup stays charged. |
| `RES-CELL-00/FC-2` | Root/runtime generation or the captured ledger/domain revision changes after capture but before commit validation. | No external gate; deterministic revision/generation mutation is sufficient. | Reject the stale commit before ledger mutation; preserve the stable runtime and original operation identity. |
| `RES-CELL-00/FC-3` | A cross-domain child/root transaction has at least two participants; one participant commits before a dependent participant fails. | CAP (Q-T07) for finite recovery/terminal destinations. | Preserve committed authority, block dependent activation, and retain pre-reserved recovery or quarantine obligations. |
| `RES-CELL-00/FC-4` | An accepted participant may have crossed an external side-effect boundary but its terminal acknowledgement is absent or ambiguous. | Participant-specific: PERSIST (Q-T15), PLATFORM (Q-T17/Q-T01/Q-T03), or DECODE (Q-T16). | Reconcile the same operation/participant/destination identity; never retry under a new identity or release its charge. |
| `RES-CELL-00/FC-6` | Shutdown begins after at least one root/child operation is accepted against the stable runtime. | Only the accepted-set members' gates apply: PERSIST, PLATFORM or DECODE as relevant; no second document is assumed. | Manifest the exact accepted set and withhold clean status while any referenced obligation remains unresolved. |
| `RES-CELL-01/FC-3` | Recording and per-layer Freeze are represented as distinct accepted participants and one participant crosses its commit boundary before another fails. | CAP (Q-T07) for page, lease, writer and terminal maxima; this is not Global Freeze. | Preserve the committed participant and keep the failed candidate/reader/writer obligations charged; do not expose a partial aggregate. |
| `RES-CELL-01/FC-4` | Freeze snapshot or recording finalization may have published while its acknowledgement is lost or delayed. | PERSIST (Q-T15) if the outcome includes persisted Freeze/recording state; PLATFORM (Q-T17) only for an actual external callback fence. | Reconcile the original snapshot/writer/operation identity and retain its pages and completion records until definitive disposition. |
| `RES-CELL-01/FC-6` | Shutdown begins while a recording writer, per-layer Freeze snapshot, source reader or dependent consumer is still accepted. | CAP (Q-T07); PERSIST (Q-T15) for pending saved state; PLATFORM (Q-T17) if callback/consumer closure is involved. | Include each accepted writer/snapshot/reader obligation in the manifest; no page or snapshot is reclaimed merely because shutdown started. |
| `RES-CELL-02/FC-3` | Save's Class-D transaction has distinct staged-payload/manifest/container participants and a failure occurs after one durable participant commits. | PERSIST (Q-T15) and CAP (Q-T07) for staging, terminal and reconciliation records. | Preserve the exact committed durable state; do not report aggregate Save success or discard the uncommitted remainder. |
| `RES-CELL-02/FC-4` | A file/container commit may have occurred but the caller did not receive a definitive durable acknowledgement. | PERSIST (Q-T15). | Query/reconcile the same Save identity and destination; do not create a second Save or mark a newer recording watermark clean. |
| `RES-CELL-02/FC-6` | Shutdown is accepted while Save's captured reader, serializer, staging or durable-commit obligation remains live. | PERSIST (Q-T15); CAP (Q-T07) for the retained reader/staging/completion envelope. | Manifest the exact Save snapshot and destination; withhold clean close until durable outcome and reader release are reconciled. |
| `RES-CELL-03/FC-3` | Save over an immutable Freeze snapshot has multiple publication/durability participants and one commits before another fails. | PERSIST (Q-T15) and CAP (Q-T07). | Keep the captured Freeze generation immutable and preserve the committed Save participant; no snapshot rebinding or early lease release. |
| `RES-CELL-03/FC-4` | Save acknowledgement is ambiguous after a possible durable commit of the captured Freeze snapshot. | PERSIST (Q-T15). | Reconcile the same Save ID and exact snapshot generation/range; do not infer commit from serializer completion. |
| `RES-CELL-03/FC-6` | Shutdown begins while the Freeze snapshot reader and Save staging/durable destination are both accepted. | PERSIST (Q-T15); CAP (Q-T07) for reader/staging retention. | Keep the snapshot and Save reader lease valid and represented until the durable outcome and all readers close. |
| `RES-CELL-04/FC-3` | Recording, Freeze and Save are admitted as distinct participants; at least one commits before a dependent participant fails. | CAP (Q-T07) and PERSIST (Q-T15); do not apply AC-AUD-028 unless the scenario is explicitly FS-09 Global Freeze. | Preserve every committed participant and block the dependent closure; retain writer, snapshot, reader, staging and recovery records. |
| `RES-CELL-04/FC-4` | The Save/recording durable outcome is ambiguous after a possible publication while the other operations continue. | PERSIST (Q-T15); PLATFORM (Q-T17) only if an external callback/consumer acknowledgement is part of the injected path. | Reconcile the same operation and watermark; no duplicate write, rebinding or clean-watermark advance. |
| `RES-CELL-04/FC-6` | Shutdown begins before the composite recording/Freeze/Save participant set has fully reconciled. | PERSIST (Q-T15), CAP (Q-T07), and PLATFORM (Q-T17) only for live device/callback obligations. | Seal the exact participant set and retain all writer/snapshot/reader/staging obligations; no clean status while any remains open. |
| `RES-CELL-05/FC-4` | Sample replacement or Collect may have crossed a publication/filesystem boundary but the result acknowledgement is unknown. | PERSIST (Q-T15) only when Collect/project-container mutation is involved; DECODE (Q-T16) for opaque decoder behavior. | Reconcile the original sample/asset identity; do not duplicate Collect or release old readers on an ambiguous publication result. |
| `RES-CELL-05/FC-6` | Shutdown begins while old sample readers/voices, replacement preparation or decoder work remains accepted. | DECODE (Q-T16), PLATFORM (Q-T17) for audio-consumer quiescence, and CAP (Q-T07) for retained sample/reader capacity. | Keep old sample storage and reader leases alive until the exact reader, consumer and worker predicates close. |
| `RES-CELL-06/FC-4` | A device reconfiguration call or external device transition has an ambiguous result after a possible OS-side effect. | PLATFORM (Q-T01/Q-T03/Q-T17); exact selected API and target evidence is still open. | The model may inject unknown outcome; integration must retain both old/candidate ownership until API-specific authority and callback evidence resolve. |
| `RES-CELL-06/FC-6` | Shutdown begins while an old IOProc/callback anchor, in-flight invocation or audio-consumer reference may remain. | PLATFORM (Q-T03/Q-T17); CAP (Q-T07) for anchor/payload/consumer maxima. | Retain the stable anchor and payload; stop/destroy/timeout alone cannot authorize reclamation or clean status. |
| `RES-CELL-07/FC-4` | MIDI reconnect/disconnect or queue-set publication may have taken effect while its acknowledgement is unknown. | PLATFORM (Q-T01/Q-T03/Q-T17); Core MIDI callback serialization and in-flight semantics remain open. | Reconcile the same endpoint/producer epoch/queue-set identity; never retag old events into the successor queue. |
| `RES-CELL-07/FC-6` | Shutdown begins while an old MIDI receive callback/producer or consumer backlog remains live. | PLATFORM (Q-T17); CAP (Q-T07) for producer anchors, queue sets and backlog. | Keep the producer anchor and queue-set generation charged until producer return and consumer disposition are independently proven. |
| `RES-CELL-08/FC-4` | Restore candidate publication or its durable project-state outcome may have committed while the acknowledgement is unknown. | PERSIST (Q-T15) and DECODE (Q-T16); PLATFORM (Q-T17) only if the current runtime callback is part of the close path. | Reconcile the same Restore/candidate identity; keep the predecessor authoritative until one complete publication is confirmed. |
| `RES-CELL-08/FC-6` | Shutdown begins while Restore decode/migration and the predecessor runtime coexist. | PERSIST (Q-T15), DECODE (Q-T16), and PLATFORM (Q-T17) for any live audio callback/consumer. | Manifest both predecessor and candidate obligations; retain candidate staging and predecessor runtime until their own close predicates resolve. |
| `RES-CELL-09/FC-3` | At least one of the four Global Freeze participants has a different prepare/commit outcome from another participant. | OWNER (AC-AUD-028); CAP (Q-T07) remains required for any eventual policy implementation. | Only identity retention, outcome capture and dependent-closure assertions are policy-neutral; successful-subset versus all-or-nothing behavior is blocked. |
| `RES-CELL-09/FC-4` | A participant or aggregate Global Freeze acknowledgement is unknown after a possible participant publication. | OWNER (AC-AUD-028) for aggregate/mixed-result disposition; PERSIST (Q-T15) for persisted snapshot outcome. | Reconcile the same four participant IDs and aggregate ID; do not infer a subset result or synthesize a successful aggregate. |
| `RES-CELL-09/FC-6` | Shutdown begins before all four Global Freeze participants and the aggregate result are terminal/reconciled. | OWNER (AC-AUD-028) for policy-dependent final disposition; PERSIST (Q-T15) for pending persisted snapshot. | Manifest all four participant identities and the aggregate; clean status remains withheld until the owner-governed outcome and close predicates resolve. |
| `RES-CELL-10/FC-4` | The shutdown pre-seal/manifest result is ambiguous: the exact accepted-set seal may have committed but its acknowledgement is missing. | PERSIST (Q-T15) only if the manifest/seal is durable; PLATFORM (Q-T17) if unresolved callback fences are represented. | Reconcile the same ManifestID and LedgerRevision; never create a second accepted set or treat an unknown seal as clean. |
| `RES-CELL-11/FC-0` | A new admission is attempted while a quarantined obligation already consumes a required byte or non-byte dimension. | CAP (Q-T07) for finite enforced maxima; multiple-open-document policy is not assumed. | Reject the whole new bundle before side effects if the retained quarantine leaves any dimension unavailable; do not borrow quarantined capacity. |
| `RES-CELL-11/FC-1` | A new Prepare attempts to reuse storage, anchor, lease or completion capacity still owned by quarantine. | CAP (Q-T07). | Keep the quarantined identity charged; candidate preparation may use only independently proven disjoint capacity. |
| `RES-CELL-11/FC-2` | A quarantine/retention transition changes the ledger or domain revision after a candidate captured its expected revision. | No external gate; deterministic revision mutation is sufficient. | Reject the stale candidate before mutation; preserve quarantine ownership and the current ledger revision. |
| `RES-CELL-11/FC-3` | An independent multi-participant transaction partially commits while a quarantined dependency closure remains unresolved. | CAP (Q-T07) for independent recovery and terminal destinations. | Preserve committed authority, block the quarantined dependent closure and prove disjoint capacity before any unrelated progress. |
| `RES-CELL-11/FC-6` | Shutdown begins while one or more quarantined obligations remain represented by accepted work or persistent ownership. | CAP (Q-T07); PERSIST (Q-T15) for durable disposal; PLATFORM (Q-T17) for callback/producer anchors. | Keep quarantine in the exact manifest/owner set and withhold clean status; process-exit behavior remains a separate open policy/evidence gate. |
| `RES-CELL-12/FC-3` | Persistent ownership transfer has source and destination participants; source transfer commits before destination reconciliation fails. | PERSIST (Q-T15) and CAP (Q-T07) for transfer/reconciliation/disposal records. | Preserve the committed source/destination authority vector; keep one physical ResourceID charge and the exact TransferID until reconciliation. |
| `RES-CELL-12/FC-4` | A durable ownership-transfer or disposal acknowledgement is lost after the destination may have committed. | PERSIST (Q-T15). | Reconcile the same TransferID/ResourceID and destination generation; do not duplicate bytes or free source ownership on OutcomeUnknown. |
| `RES-CELL-12/FC-6` | Shutdown begins while persistent disposal remains pending after the originating root has closed. | PERSIST (Q-T15); PLATFORM (Q-T17) only if the resource also retains callback/reader obligations. | Keep the persistent owner and disposal identity in the close set after root close; no root-local cleanup may erase it. |
| `RES-CELL-13/FC-4` | Any participant in an admitted cross-domain bundle has an unknown terminal/external outcome after another participant may have committed. | Participant-specific PERSIST/PLATFORM/DECODE gates plus CAP (Q-T07) for retained result/recovery capacity. | Reconcile the immutable participant graph by original IDs; preserve committed authority and retain unresolved charges. |
| `RES-CELL-13/FC-6` | Shutdown begins before all participants in the admitted bundle are terminal, reconciled or transferred. | Participant-specific PERSIST/PLATFORM/DECODE gates plus CAP (Q-T07); no second root is assumed. | Seal the exact accepted participant set and ledger revision; withhold clean status until every applicable participant/fence/disposal predicate closes. |

## 4. Execution and evidence tiers

### Tier A — deterministic contract model

All 39 conditional cells can be represented in a deterministic model by explicitly creating the stated overlap, revision change, participant ordering or ambiguous-result injection. The model must use stable operation/participant/resource IDs and explicit generations/revisions. A missing prerequisite is reported as **Not Applicable for this run**, never as a pass.

### Tier B — platform integration

FS-06 and FS-07, plus any other row whose accepted set includes an active device/MIDI callback or audio consumer, require Q-T01/Q-T03/Q-T17 evidence before real platform claims. The existing Apple-reference review does not establish a universal in-flight drain for IOProc stop/destroy, Core MIDI disconnect/dispose, property-listener removal or AudioConverter disposal. Keep external no-future-entry, invocation return, audio-consumer drain and reader quiescence separate.

### Tier C — persistence/durability integration

Save, Restore, Collect, durable Freeze state and persistent ownership-transfer rows require Q-T15 evidence before claiming file/container commit, durable acknowledgement, crash recovery or migration behavior. Serializer completion, footer construction or a local rename attempt is not by itself a durable-commit proof.

### Tier D — capacity enforcement

Rows marked CAP require Q-T07 to establish finite enforced maxima and actual saturation points. Until then, only symbolic vector conservation and parameterized fail-closed behavior may be specified. No numeric threshold or process-memory bound is inferred; Q-T16 decoder-private workspace remains a separate unknown.

### Tier E — owner policy

FS-09 × FC-3/FC-4/FC-6 remains policy-gated by AC-AUD-028. The model may prove that all four participant identities/results are retained and that no aggregate success is fabricated. It may not assert successful-subset publication or all-or-nothing behavior before the owner decision. No other state in this matrix inherits that Global Freeze policy gate.

### Tier F — liveness and process exit

No cell-level safety assertion proves executor fairness, starvation freedom or a universal process-exit callback fence. These remain separate evidence items; timeout, queue emptiness, cancellation, stop/destroy return and generation increment are not release predicates.

## 5. Runner and reporting rules

1. Evaluate the scenario prerequisite before executing a conditional subcase.
2. If absent, report **Not Applicable — prerequisite absent** with the missing prerequisite; do not count it as passed or failed.
3. If present but an evidence gate is open, run only the policy-neutral deterministic model assertion, if authorized by the eventual test plan; report the integration claim as **Blocked by Q-Txx / AC-AUD-028**.
4. Keep model, platform integration, persistence integration and capacity evidence as separate result dimensions. A model pass cannot upgrade an external evidence gate.
5. Preserve the original RES-CELL-xx/FC-y key. Do not mint a new acceptance ID or silently reclassify C.
6. Do not force an OS callback, durable commit, concurrent operation or owner policy merely to make a conditional test execute.
7. No Phase 5 execution is authorized by this matrix.

## 6. Decision and traceability consistency

- DECISIONS_LOG.md remains unchanged; expected blob SHA: `967a29083b3760f34bb5e46d15dcb659d4c2194e`.
- DEC-025 recording persistence, DEC-042 four-layer Global Freeze logical boundary and DEC-043 Standalone-first sequencing remain unchanged.
- DEC-004/026 approved AU/VST3 R1 format scope is preserved; no host-specific engineering/research is reactivated.
- AC-AUD-028 remains open. Multiple-open-document policy remains open and is not assumed by the current 14-state matrix.
- Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17 remain open. No Q-T gate or SG criterion is closed.
- R1 acceptance/release-gate traceability remains 124/124 documentary links; Standalone readiness remains 7/66.
- No API/ABI, executor, callback primitive, numeric capacity, recovery algorithm, persistence policy or product decision is selected.

## 7. Scope guardrails

No source code, DSP, Plugin Shell, UI, AU/VST3 host research/implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or PR merge was performed or authorized.
