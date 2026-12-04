# Phase 3 — Conditional-Cell Descriptor Catalog and Claim-Gate Mapping

**Version:** 0.1 — 39-cell descriptor catalog (2026-11-30)  
**Status:** Proposed documentary/test-design catalog only. No executable test schema, harness, test execution, implementation evidence or readiness closure is claimed.  
**Scope:** macOS Standalone under DEC-043. AU/VST3 remain approved R1 product formats under DEC-004/026; host-specific engineering remains deferred.  
**Source branch baseline:** `phase3/architecture-completion-audit` at `e3e4b80a26e4e528d0425a3f1f6462b370e03ecb` (the commit read before this catalog was added).  
**Normative inputs:** [Conditional Cell Prerequisite and Evidence-Gate Matrix](PHASE3_CONDITIONAL_CELL_PREREQUISITE_AND_EVIDENCE_GATE_MATRIX.md), [Conditional-Cell Execution Descriptor and Result Taxonomy](PHASE3_CONDITIONAL_CELL_EXECUTION_DESCRIPTOR_AND_RESULT_TAXONOMY.md), [State/Cut Cell-to-Oracle Traceability](PHASE3_STATE_CUT_CELL_TO_ORACLE_TRACEABILITY_AND_RESIDUAL_COVERAGE_AUDIT.md), [Phase 5 Test Design Backlog](PHASE5_TEST_DESIGN_BACKLOG.md), [Capacity Dimension Ownership and Source Closure Register](PHASE3_CAPACITY_DIMENSION_OWNERSHIP_AND_SOURCE_CLOSURE_REGISTER.md), [Worker Boundary Inventory and Fence Evidence Matrix](PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md).

## 1. Purpose and catalog boundary

This catalog expands the existing 39 conditional (C) cells into one reviewable descriptor row per existing key. It does not create new test fixtures, acceptance IDs, state/cut cells or product decisions.

- Canonical matrix: 14 states × 7 cuts = 98 cells: 57 Reachable, 39 Conditional, 2 contract-based N/A.
- Applicable cell subcases: 96 existing `RES-CELL-xx/FC-y` keys (57 R + 39 C).
- This catalog: exactly the 39 C keys; the 57 R keys remain governed by the cell-to-oracle audit and descriptor contract.
- Existing `RES-FSC-01…18` composite fixtures remain separate and are not aliases for cell descriptors.
- No Phase 5 execution is authorized. The catalog is a design artifact, not an executable runner contract.

## 2. Descriptor identity and composition

Each row below is a logical descriptor keyed by the existing `RES-CELL-xx/FC-y` value. The key is reused unchanged. Local claim handles are suffixes such as `#MODEL`, `#CAPACITY` and `#DURABILITY`; these are documentation handles only, not new fixture or acceptance IDs.

A complete instantiated descriptor is composed from:

1. The catalog row's exact trigger, gate condition and deterministic model assertion.
2. The state-specific identity envelope in §4.
3. The failure-cut identity/revision envelope in §5.
4. The shared reservation/accounting contract in §6.
5. The claim-specific evidence scope and result rules in §7.
6. The exact source and environment provenance in §8.

A field that is not applicable must be explicitly recorded as N/A with a reason; it must not be silently omitted where omission could be mistaken for a missing validation.

## 3. Catalog of all 39 conditional cells

| Existing descriptor key | State | Cut | Exact trigger / prerequisite | Evidence / owner gate (verbatim condition retained) | Deterministic MODEL oracle | Claim families |
|---|---|---|---|---|---|---|
| `RES-CELL-00/FC-1` | FS-00 — Stable runtime | FC-1 | A new root/child operation is accepted and enters Prepare while the existing runtime remains live; candidate and predecessor obligations coexist. | CAP (Q-T07) for real admission/cleanup maxima; no owner policy is implied. | Inject Prepare failure; prove candidate remains unpublished, predecessor remains authoritative, and candidate cleanup stays charged. | MODEL; CAPACITY — Q-T07 |
| `RES-CELL-00/FC-2` | FS-00 — Stable runtime | FC-2 | Root/runtime generation or the captured ledger/domain revision changes after capture but before commit validation. | No external gate; deterministic revision/generation mutation is sufficient. | Reject the stale commit before ledger mutation; preserve the stable runtime and original operation identity. | MODEL |
| `RES-CELL-00/FC-3` | FS-00 — Stable runtime | FC-3 | A cross-domain child/root transaction has at least two participants; one participant commits before a dependent participant fails. | CAP (Q-T07) for finite recovery/terminal destinations. | Preserve committed authority, block dependent activation, and retain pre-reserved recovery or quarantine obligations. | MODEL; CAPACITY — Q-T07 |
| `RES-CELL-00/FC-4` | FS-00 — Stable runtime | FC-4 | An accepted participant may have crossed an external side-effect boundary but its terminal acknowledgement is absent or ambiguous. | Participant-specific: PERSIST (Q-T15), PLATFORM (Q-T17/Q-T01/Q-T03), or DECODE (Q-T16). | Reconcile the same operation/participant/destination identity; never retry under a new identity or release its charge. | MODEL; DURABILITY — Q-T15; DECODER — Q-T16; PLATFORM — Q-T01/Q-T03/Q-T17 |
| `RES-CELL-00/FC-6` | FS-00 — Stable runtime | FC-6 | Shutdown begins after at least one root/child operation is accepted against the stable runtime. | Only the accepted-set members' gates apply: PERSIST, PLATFORM or DECODE as relevant; no second document is assumed. | Manifest the exact accepted set and withhold clean status while any referenced obligation remains unresolved. | MODEL; DURABILITY — Q-T15; DECODER — Q-T16; PLATFORM — Q-T01/Q-T03/Q-T17 |
| `RES-CELL-01/FC-3` | FS-01 — Recording + per-layer Freeze | FC-3 | Recording and per-layer Freeze are represented as distinct accepted participants and one participant crosses its commit boundary before another fails. | CAP (Q-T07) for page, lease, writer and terminal maxima; this is not Global Freeze. | Preserve the committed participant and keep the failed candidate/reader/writer obligations charged; do not expose a partial aggregate. | MODEL; CAPACITY — Q-T07 |
| `RES-CELL-01/FC-4` | FS-01 — Recording + per-layer Freeze | FC-4 | Freeze snapshot or recording finalization may have published while its acknowledgement is lost or delayed. | PERSIST (Q-T15) if the outcome includes persisted Freeze/recording state; PLATFORM (Q-T17) only for an actual external callback fence. | Reconcile the original snapshot/writer/operation identity and retain its pages and completion records until definitive disposition. | MODEL; DURABILITY — Q-T15; PLATFORM — Q-T01/Q-T03/Q-T17 |
| `RES-CELL-01/FC-6` | FS-01 — Recording + per-layer Freeze | FC-6 | Shutdown begins while a recording writer, per-layer Freeze snapshot, source reader or dependent consumer is still accepted. | CAP (Q-T07); PERSIST (Q-T15) for pending saved state; PLATFORM (Q-T17) if callback/consumer closure is involved. | Include each accepted writer/snapshot/reader obligation in the manifest; no page or snapshot is reclaimed merely because shutdown started. | MODEL; CAPACITY — Q-T07; DURABILITY — Q-T15; PLATFORM — Q-T01/Q-T03/Q-T17 |
| `RES-CELL-02/FC-3` | FS-02 — Recording + Save | FC-3 | Save's Class-D transaction has distinct staged-payload/manifest/container participants and a failure occurs after one durable participant commits. | PERSIST (Q-T15) and CAP (Q-T07) for staging, terminal and reconciliation records. | Preserve the exact committed durable state; do not report aggregate Save success or discard the uncommitted remainder. | MODEL; CAPACITY — Q-T07; DURABILITY — Q-T15 |
| `RES-CELL-02/FC-4` | FS-02 — Recording + Save | FC-4 | A file/container commit may have occurred but the caller did not receive a definitive durable acknowledgement. | PERSIST (Q-T15). | Query/reconcile the same Save identity and destination; do not create a second Save or mark a newer recording watermark clean. | MODEL; DURABILITY — Q-T15 |
| `RES-CELL-02/FC-6` | FS-02 — Recording + Save | FC-6 | Shutdown is accepted while Save's captured reader, serializer, staging or durable-commit obligation remains live. | PERSIST (Q-T15); CAP (Q-T07) for the retained reader/staging/completion envelope. | Manifest the exact Save snapshot and destination; withhold clean close until durable outcome and reader release are reconciled. | MODEL; CAPACITY — Q-T07; DURABILITY — Q-T15 |
| `RES-CELL-03/FC-3` | FS-03 — Freeze snapshot + Save | FC-3 | Save over an immutable Freeze snapshot has multiple publication/durability participants and one commits before another fails. | PERSIST (Q-T15) and CAP (Q-T07). | Keep the captured Freeze generation immutable and preserve the committed Save participant; no snapshot rebinding or early lease release. | MODEL; CAPACITY — Q-T07; DURABILITY — Q-T15 |
| `RES-CELL-03/FC-4` | FS-03 — Freeze snapshot + Save | FC-4 | Save acknowledgement is ambiguous after a possible durable commit of the captured Freeze snapshot. | PERSIST (Q-T15). | Reconcile the same Save ID and exact snapshot generation/range; do not infer commit from serializer completion. | MODEL; DURABILITY — Q-T15 |
| `RES-CELL-03/FC-6` | FS-03 — Freeze snapshot + Save | FC-6 | Shutdown begins while the Freeze snapshot reader and Save staging/durable destination are both accepted. | PERSIST (Q-T15); CAP (Q-T07) for reader/staging retention. | Keep the snapshot and Save reader lease valid and represented until the durable outcome and all readers close. | MODEL; CAPACITY — Q-T07; DURABILITY — Q-T15 |
| `RES-CELL-04/FC-3` | FS-04 — Recording + Freeze + Save | FC-3 | Recording, Freeze and Save are admitted as distinct participants; at least one commits before a dependent participant fails. | CAP (Q-T07) and PERSIST (Q-T15); do not apply AC-AUD-028 unless the scenario is explicitly FS-09 Global Freeze. | Preserve every committed participant and block the dependent closure; retain writer, snapshot, reader, staging and recovery records. | MODEL; CAPACITY — Q-T07; DURABILITY — Q-T15 |
| `RES-CELL-04/FC-4` | FS-04 — Recording + Freeze + Save | FC-4 | The Save/recording durable outcome is ambiguous after a possible publication while the other operations continue. | PERSIST (Q-T15); PLATFORM (Q-T17) only if an external callback/consumer acknowledgement is part of the injected path. | Reconcile the same operation and watermark; no duplicate write, rebinding or clean-watermark advance. | MODEL; DURABILITY — Q-T15; PLATFORM — Q-T01/Q-T03/Q-T17 |
| `RES-CELL-04/FC-6` | FS-04 — Recording + Freeze + Save | FC-6 | Shutdown begins before the composite recording/Freeze/Save participant set has fully reconciled. | PERSIST (Q-T15), CAP (Q-T07), and PLATFORM (Q-T17) only for live device/callback obligations. | Seal the exact participant set and retain all writer/snapshot/reader/staging obligations; no clean status while any remains open. | MODEL; CAPACITY — Q-T07; DURABILITY — Q-T15; PLATFORM — Q-T01/Q-T03/Q-T17 |
| `RES-CELL-05/FC-4` | FS-05 — Sample replacement + old readers | FC-4 | Sample replacement or Collect may have crossed a publication/filesystem boundary but the result acknowledgement is unknown. | PERSIST (Q-T15) only when Collect/project-container mutation is involved; DECODE (Q-T16) for opaque decoder behavior. | Reconcile the original sample/asset identity; do not duplicate Collect or release old readers on an ambiguous publication result. | MODEL; DURABILITY — Q-T15; DECODER — Q-T16 |
| `RES-CELL-05/FC-6` | FS-05 — Sample replacement + old readers | FC-6 | Shutdown begins while old sample readers/voices, replacement preparation or decoder work remains accepted. | DECODE (Q-T16), PLATFORM (Q-T17) for audio-consumer quiescence, and CAP (Q-T07) for retained sample/reader capacity. | Keep old sample storage and reader leases alive until the exact reader, consumer and worker predicates close. | MODEL; CAPACITY — Q-T07; DECODER — Q-T16; PLATFORM — Q-T01/Q-T03/Q-T17 |
| `RES-CELL-06/FC-4` | FS-06 — Device reconfiguration + old callback | FC-4 | A device reconfiguration call or external device transition has an ambiguous result after a possible OS-side effect. | PLATFORM (Q-T01/Q-T03/Q-T17); exact selected API and target evidence is still open. | The model may inject unknown outcome; integration must retain both old/candidate ownership until API-specific authority and callback evidence resolve. | MODEL; PLATFORM — Q-T01/Q-T03/Q-T17 |
| `RES-CELL-06/FC-6` | FS-06 — Device reconfiguration + old callback | FC-6 | Shutdown begins while an old IOProc/callback anchor, in-flight invocation or audio-consumer reference may remain. | PLATFORM (Q-T03/Q-T17); CAP (Q-T07) for anchor/payload/consumer maxima. | Retain the stable anchor and payload; stop/destroy/timeout alone cannot authorize reclamation or clean status. | MODEL; CAPACITY — Q-T07; PLATFORM — Q-T01/Q-T03/Q-T17 |
| `RES-CELL-07/FC-4` | FS-07 — MIDI reconnect + old producer/consumer | FC-4 | MIDI reconnect/disconnect or queue-set publication may have taken effect while its acknowledgement is unknown. | PLATFORM (Q-T01/Q-T03/Q-T17); Core MIDI callback serialization and in-flight semantics remain open. | Reconcile the same endpoint/producer epoch/queue-set identity; never retag old events into the successor queue. | MODEL; PLATFORM — Q-T01/Q-T03/Q-T17 |
| `RES-CELL-07/FC-6` | FS-07 — MIDI reconnect + old producer/consumer | FC-6 | Shutdown begins while an old MIDI receive callback/producer or consumer backlog remains live. | PLATFORM (Q-T17); CAP (Q-T07) for producer anchors, queue sets and backlog. | Keep the producer anchor and queue-set generation charged until producer return and consumer disposition are independently proven. | MODEL; CAPACITY — Q-T07; PLATFORM — Q-T01/Q-T03/Q-T17 |
| `RES-CELL-08/FC-4` | FS-08 — Restore + current runtime | FC-4 | Restore candidate publication or its durable project-state outcome may have committed while the acknowledgement is unknown. | PERSIST (Q-T15) and DECODE (Q-T16); PLATFORM (Q-T17) only if the current runtime callback is part of the close path. | Reconcile the same Restore/candidate identity; keep the predecessor authoritative until one complete publication is confirmed. | MODEL; DURABILITY — Q-T15; DECODER — Q-T16; PLATFORM — Q-T01/Q-T03/Q-T17 |
| `RES-CELL-08/FC-6` | FS-08 — Restore + current runtime | FC-6 | Shutdown begins while Restore decode/migration and the predecessor runtime coexist. | PERSIST (Q-T15), DECODE (Q-T16), and PLATFORM (Q-T17) for any live audio callback/consumer. | Manifest both predecessor and candidate obligations; retain candidate staging and predecessor runtime until their own close predicates resolve. | MODEL; DURABILITY — Q-T15; DECODER — Q-T16; PLATFORM — Q-T01/Q-T03/Q-T17 |
| `RES-CELL-09/FC-3` | FS-09 — Global Freeze | FC-3 | At least one of the four Global Freeze participants has a different prepare/commit outcome from another participant. | OWNER (AC-AUD-028); CAP (Q-T07) remains required for any eventual policy implementation. | Only identity retention, outcome capture and dependent-closure assertions are policy-neutral; successful-subset versus all-or-nothing behavior is blocked. | MODEL; CAPACITY — Q-T07; OWNER — AC-AUD-028 |
| `RES-CELL-09/FC-4` | FS-09 — Global Freeze | FC-4 | A participant or aggregate Global Freeze acknowledgement is unknown after a possible participant publication. | OWNER (AC-AUD-028) for aggregate/mixed-result disposition; PERSIST (Q-T15) for persisted snapshot outcome. | Reconcile the same four participant IDs and aggregate ID; do not infer a subset result or synthesize a successful aggregate. | MODEL; DURABILITY — Q-T15; OWNER — AC-AUD-028 |
| `RES-CELL-09/FC-6` | FS-09 — Global Freeze | FC-6 | Shutdown begins before all four Global Freeze participants and the aggregate result are terminal/reconciled. | OWNER (AC-AUD-028) for policy-dependent final disposition; PERSIST (Q-T15) for pending persisted snapshot. | Manifest all four participant identities and the aggregate; clean status remains withheld until the owner-governed outcome and close predicates resolve. | MODEL; DURABILITY — Q-T15; OWNER — AC-AUD-028 |
| `RES-CELL-10/FC-4` | FS-10 — Shutdown pre-seal | FC-4 | The shutdown pre-seal/manifest result is ambiguous: the exact accepted-set seal may have committed but its acknowledgement is missing. | PERSIST (Q-T15) only if the manifest/seal is durable; PLATFORM (Q-T17) if unresolved callback fences are represented. | Reconcile the same ManifestID and LedgerRevision; never create a second accepted set or treat an unknown seal as clean. | MODEL; DURABILITY — Q-T15; PLATFORM — Q-T01/Q-T03/Q-T17 |
| `RES-CELL-11/FC-0` | FS-11 — Partial quarantine | FC-0 | A new admission is attempted while a quarantined obligation already consumes a required byte or non-byte dimension. | CAP (Q-T07) for finite enforced maxima; multiple-open-document policy is not assumed. | Reject the whole new bundle before side effects if the retained quarantine leaves any dimension unavailable; do not borrow quarantined capacity. | MODEL; CAPACITY — Q-T07 |
| `RES-CELL-11/FC-1` | FS-11 — Partial quarantine | FC-1 | A new Prepare attempts to reuse storage, anchor, lease or completion capacity still owned by quarantine. | CAP (Q-T07). | Keep the quarantined identity charged; candidate preparation may use only independently proven disjoint capacity. | MODEL; CAPACITY — Q-T07 |
| `RES-CELL-11/FC-2` | FS-11 — Partial quarantine | FC-2 | A quarantine/retention transition changes the ledger or domain revision after a candidate captured its expected revision. | No external gate; deterministic revision mutation is sufficient. | Reject the stale candidate before mutation; preserve quarantine ownership and the current ledger revision. | MODEL |
| `RES-CELL-11/FC-3` | FS-11 — Partial quarantine | FC-3 | An independent multi-participant transaction partially commits while a quarantined dependency closure remains unresolved. | CAP (Q-T07) for independent recovery and terminal destinations. | Preserve committed authority, block the quarantined dependent closure and prove disjoint capacity before any unrelated progress. | MODEL; CAPACITY — Q-T07 |
| `RES-CELL-11/FC-6` | FS-11 — Partial quarantine | FC-6 | Shutdown begins while one or more quarantined obligations remain represented by accepted work or persistent ownership. | CAP (Q-T07); PERSIST (Q-T15) for durable disposal; PLATFORM (Q-T17) for callback/producer anchors. | Keep quarantine in the exact manifest/owner set and withhold clean status; process-exit behavior remains a separate open policy/evidence gate. | MODEL; CAPACITY — Q-T07; DURABILITY — Q-T15; PLATFORM — Q-T01/Q-T03/Q-T17 |
| `RES-CELL-12/FC-3` | FS-12 — Persistent disposal after root close | FC-3 | Persistent ownership transfer has source and destination participants; source transfer commits before destination reconciliation fails. | PERSIST (Q-T15) and CAP (Q-T07) for transfer/reconciliation/disposal records. | Preserve the committed source/destination authority vector; keep one physical ResourceID charge and the exact TransferID until reconciliation. | MODEL; CAPACITY — Q-T07; DURABILITY — Q-T15 |
| `RES-CELL-12/FC-4` | FS-12 — Persistent disposal after root close | FC-4 | A durable ownership-transfer or disposal acknowledgement is lost after the destination may have committed. | PERSIST (Q-T15). | Reconcile the same TransferID/ResourceID and destination generation; do not duplicate bytes or free source ownership on OutcomeUnknown. | MODEL; DURABILITY — Q-T15 |
| `RES-CELL-12/FC-6` | FS-12 — Persistent disposal after root close | FC-6 | Shutdown begins while persistent disposal remains pending after the originating root has closed. | PERSIST (Q-T15); PLATFORM (Q-T17) only if the resource also retains callback/reader obligations. | Keep the persistent owner and disposal identity in the close set after root close; no root-local cleanup may erase it. | MODEL; DURABILITY — Q-T15; PLATFORM — Q-T01/Q-T03/Q-T17 |
| `RES-CELL-13/FC-4` | FS-13 — Cross-domain admitted bundle | FC-4 | Any participant in an admitted cross-domain bundle has an unknown terminal/external outcome after another participant may have committed. | Participant-specific PERSIST/PLATFORM/DECODE gates plus CAP (Q-T07) for retained result/recovery capacity. | Reconcile the immutable participant graph by original IDs; preserve committed authority and retain unresolved charges. | MODEL; CAPACITY — Q-T07; DURABILITY — Q-T15; DECODER — Q-T16; PLATFORM — Q-T01/Q-T03/Q-T17 |
| `RES-CELL-13/FC-6` | FS-13 — Cross-domain admitted bundle | FC-6 | Shutdown begins before all participants in the admitted bundle are terminal, reconciled or transferred. | Participant-specific PERSIST/PLATFORM/DECODE gates plus CAP (Q-T07); no second root is assumed. | Seal the exact accepted participant set and ledger revision; withhold clean status until every applicable participant/fence/disposal predicate closes. | MODEL; CAPACITY — Q-T07; DURABILITY — Q-T15; DECODER — Q-T16; PLATFORM — Q-T01/Q-T03/Q-T17 |

**Coverage check:** 39/39 unique conditional keys cataloged. State distribution: FS-00=5, FS-01=3, FS-02=3, FS-03=3, FS-04=3, FS-05=2, FS-06=2, FS-07=2, FS-08=2, FS-09=3, FS-10=1, FS-11=5, FS-12=3, FS-13=2. Gate mentions (non-exclusive, because one cell may have multiple conditional claims): CAP: 21 cells; PERSIST: 25 cells; DECODE: 8 cells; PLATFORM: 18 cells; OWNER: 3 cells. Counts are mentions, not a count of distinct external artifacts or closed gates.

## 4. State-specific identity envelope

The state identifier in each catalog row selects the applicable identity set below. The instantiated descriptor must include exact values/generations for every identity that participates in the chosen trigger; descriptive labels or pointer/slot addresses are not substitutes.

| State | Required identity envelope when applicable |
|---|---|
| FS-00 | RootID/RootGeneration; child OperationID and TransactionID; ParticipantID set; predecessor and candidate RuntimeGeneration; ReservationID/Generation; ResourceID/Generation set; domain and LedgerRevision. |
| FS-01 | RecordingSessionID; WriterID/WriterGeneration; committed watermark; FreezeSnapshotID/Generation and captured range; page/allocation ResourceIDs; ReaderLeaseID/ReaderGeneration; consumer/voice references where applicable. |
| FS-02 | SaveID/TransactionID; source snapshot/runtime generation and captured watermark; destination/container/manifest identity; serializer attempt; staging ResourceIDs; source ReaderLeaseID; durable-commit/terminal-result identity. |
| FS-03 | FreezeSnapshotID/Generation; immutable captured range/watermark; SaveID; destination identity; every snapshot ReaderLeaseID/ReaderGeneration; staging and completion destination identities. |
| FS-04 | RecordingSessionID/WriterGeneration/watermark; FreezeSnapshotID/Generation; SaveID/TransactionID; participant graph; source/page ResourceIDs; ReaderLeaseIDs; staging and terminal/reconciliation destinations. |
| FS-05 | SampleAssetID and ResourceID/Generation; replacement operation/attempt; old and candidate sample generations; ReaderLeaseID/ReaderGeneration; voice/grain/consumer references; Collect/container identity only when that path is instantiated. |
| FS-06 | DeviceConfigID/Generation; IOProc/registration identity; stable CallbackAnchorID/Generation; PayloadContextID/Generation; RenderGeneration; audio-consumer epoch/reference; preparation attempt and completion destination. |
| FS-07 | MIDI endpoint identity; ProducerID/ProducerEpoch; callback anchor/payload generation; QueueSetID/Generation; consumer identity/sequence/backlog; reconnect operation and terminal destination. |
| FS-08 | RestoreID/TransactionID; project-container and migration identity; predecessor Root/RuntimeGeneration; candidate Root/RuntimeGeneration; decoder attempt/workspace identity; publication identity; current callback/consumer references when applicable. |
| FS-09 | GlobalFreezeTransactionID and AggregateID; exactly four approved participant identities; each participant's layer/snapshot generation, captured range and outcome; aggregate revision; any persisted destination identity. |
| FS-10 | ShutdownTransactionID; ManifestID/ManifestRevision; exact accepted-operation/participant set; captured LedgerRevision; each writer/worker/reader/callback/producer/consumer/disposal obligation and its owning reservation. |
| FS-11 | QuarantineID; original OperationID/ParticipantID/ResourceID and generations; retained ReservationID and dimension vector; quarantine/ledger revision; independent-progress proof identity where applicable. |
| FS-12 | TransferID; source and destination PersistentOwnerID/Generation; ResourceID/Generation; disposal identity/attempt; reader/callback/consumer obligations that outlive the root; durable transfer result. |
| FS-13 | RootID/RootGeneration; immutable TransactionID and ParticipantID graph; per-participant operation/attempt and commit state; ReservationID set; identity-unioned ResourceID set; domain/LedgerRevision; completion/recovery destinations. |

## 5. Failure-cut identity and revision envelope

| Cut | Additional identities/revisions required |
|---|---|
| FC-0 Admission | AdmissionAttemptID; complete requested participant set; captured global vector/LedgerRevision; exact ReservationID and reservation generation; ResourceID/allocation-generation union; every retained quarantine identity that consumes a requested dimension. |
| FC-1 Prepare | CandidateID/Generation; predecessor authority identity; PrepareAttemptID; captured domain and LedgerRevision; reservation/permit identities; candidate cleanup and completion destinations. |
| FC-2 Commit validation | Original OperationID/TransactionID; captured versus current domain revision and LedgerRevision; expected versus observed root/resource generation; exact candidate/participant identity. |
| FC-3 Partial activation | Immutable ParticipantID set and dependency graph revision; per-participant prepared/committed/failed state; commit authority identity; recovery/compensation/quarantine reservation and destination identities. |
| FC-4 OutcomeUnknown | Original operation/participant/attempt identity; exact external destination/endpoint/container; WriterGeneration or ProducerEpoch where applicable; terminal-result/reconciliation identity; captured watermark and revisions. Reconciliation reuses the original operation identity. |
| FC-6 Shutdown seal | ShutdownTransactionID; ManifestID/Revision; exact accepted-set digest/identity; captured LedgerRevision; every unresolved reservation, participant, writer, worker, reader, callback, producer, consumer, persistent-transfer and disposal identity. |

FC-5 has no conditional cells in the current 14-state matrix; its reachable-cell obligations remain covered by the canonical cell-to-oracle audit. This is not a claim that reclamation is unconditional or already proven.

## 6. Reservation footprint and accounting contract

Every descriptor must point to the canonical root reservation and ledger entries; it must not invent a second recovery pool.

- **Physical bytes:** union by exact ResourceID + allocation generation. Shared bytes are charged once; old and candidate allocations coexist only when they are distinct live allocations.
- **Pages:** pinned pages, writable pages and page-table/metadata records remain separate dimensions.
- **Readers:** ReaderLease records and the underlying retained page/sample allocations are distinct; neither is inferred from the other.
- **Writers and publication:** writer capability, attempt, watermark, publication result and completion destination remain distinct.
- **Device/audio:** callback anchors, payload contexts, in-flight invocations, audio-consumer references, render pools and scratch/workspace remain distinct.
- **MIDI:** producer anchors/epochs, queue-set slots, consumer backlog and endpoint registrations remain distinct.
- **Workers/replay:** job slots, execution termination, side-effect-scope closure, terminal result, completion writer fence, result consumption and producer retry closure remain distinct.
- **Recovery:** abort, reconciliation, forward recovery, compensation and quarantine destinations must be reserved before the corresponding irreversible boundary.
- **Unknown outcome:** an unresolved or unfenced identity remains charged/quarantined; timeout, cancellation, queue emptiness or test teardown is not a release predicate.

A descriptor records the vector by dimension and exact source revision. It does not claim a finite maximum until Q-T07 has an approved source, unit, lifetime, enforced pre-boundary limit and saturation evidence for that dimension.

## 7. Claim-level mapping and disposition rules

Every descriptor contains one policy-neutral MODEL claim plus only those external claims actually activated by the instantiated path.

| Claim family | Gate mapping | Current disposition |
|---|---|---|
| MODEL | SYN and deterministic model prerequisites; no external gate where the source matrix says none | Specified, unexecuted. Future ELIGIBLE requires an authorized runner, instantiated trigger, pinned source/test revisions and complete model oracle. |
| CAPACITY | Q-T07 | BLOCKED for finite production maxima/saturation until every relevant dimension has an approved source and enforced bound. Symbolic conservation is not a finite-capacity result. |
| DURABILITY | Q-T15 | BLOCKED until the selected container/commit/crash-recovery semantics and evidence are approved. |
| DECODER | Q-T16 | BLOCKED for private workspace/format/active-call claims until the selected decoder and its workspace/lifecycle evidence are known. |
| PLATFORM | Q-T01/Q-T03/Q-T17 | BLOCKED for real Core Audio/Core MIDI/executor entry, return, stop/unregister and consumer-fence claims until the exact target/API semantics are evidenced. |
| OWNER | AC-AUD-028 | BLOCKED for Global Freeze mixed-result aggregate disposition. Structural participant retention and outcome capture remain policy-neutral. |
| ROOT-OWNER | Multiple-open-document policy | BLOCKED only if a descriptor explicitly instantiates a second root/document; the current state matrix does not assume one. |
| LIVENESS | Executor fairness/service evidence | BLOCKED as a separate liveness claim; no safety oracle or finite reservation inequality proves eventual service. |

**Conditional gate interpretation:** phrases such as “participant-specific,” “only if,” and “where applicable” are normative. The runner must evaluate the actual instantiated path and create only the relevant claim records. It must not treat alternatives as simultaneously required, nor omit a gate that the chosen participant actually crosses.

**Result taxonomy:** NOT_APPLICABLE (trigger absent), BLOCKED (trigger exists but claim gate/harness/evidence is missing), ELIGIBLE (all prerequisites and evidence authority exist; not yet run), RUNNING, PASS, FAIL or INCONCLUSIVE. No catalog row currently has an execution result. A model claim cannot produce a scenario-level PASS while a separate required claim remains BLOCKED.

## 8. Provenance and source pinning

The pre-catalog source baseline read for this revision was:

| Source | Blob SHA |
|---|---|
| Conditional prerequisite/evidence matrix | `6f0fb0d23dc3622a8bdb7e2cdf595ba37dfb8b72` |
| Execution descriptor/result taxonomy | `4c4f85603ae4d30715a9f9d02e22e8d742cc1b90` |
| Phase 5 Test Design Backlog | `5ce9785a20b431adcf72f571405586c985c33f38` |
| Architecture Traceability | `b1d90d608d34b9882f453bb1fa752e1a3c3b067c` |
| Standalone Readiness Gate | `1a5fbd3df3d10cf2b519828922ffa80a6e002f09` |
| DECISIONS_LOG | `967a29083b3760f34bb5e46d15dcb659d4c2194e` |

Every future executed claim result must additionally pin the exact source commit, descriptor revision, test implementation commit/build, environment, evaluated trigger, identity/generation tuple, domain/LedgerRevision, reservation occupancy, fault/schedule trace, owner receipts and artifact hashes. A branch URL without a commit/blob revision is not sufficient closure provenance.

## 9. Decision, gate and scope consistency

- `DECISIONS_LOG.md` is not modified by this catalog. Its current blob SHA is `967a29083b3760f34bb5e46d15dcb659d4c2194e`.
- DEC-025 recording persistence, DEC-042's four-participant Global Freeze logical boundary and DEC-043 Standalone-first sequencing are preserved.
- DEC-004/026 approved AU/VST3 R1 product-format scope is preserved; no host-specific descriptor or host engineering is introduced here.
- AC-AUD-028 remains open; no successful-subset or all-or-nothing Global Freeze policy is inferred.
- Multiple-open-document policy remains open and is not assumed.
- Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17 remain open as applicable. No Q-T gate or SG criterion is closed.
- Documentary readiness remains 7/66; R1 acceptance/release-gate traceability remains 124/124.
- No API/ABI, executor, synchronization primitive, numeric capacity, persistence policy, decoder choice, recovery algorithm or owner decision is selected.

## 10. Explicit non-authorization

This catalog does not authorize source code, DSP, Plugin Shell, UI, AU/VST3 host implementation/prototype, benchmark, process-memory measurement, hardware testing, Phase 5 execution, release or PR merge. PR #6 remains Draft and unmerged.
