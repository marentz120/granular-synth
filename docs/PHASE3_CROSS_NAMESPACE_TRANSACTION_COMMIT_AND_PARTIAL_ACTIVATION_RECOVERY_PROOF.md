# Phase 3 Cross-Namespace Transaction Commit, Partial Activation & Recovery Proof

**Version:** 0.1 — Standalone transaction/partial-activation contract (2026-11-30)  
**Status:** Proposed documentary contract and planned test design only. No transaction API, commit coordinator, executor, synchronization primitive, compensation policy, numeric capacity or implementation is approved.  
**Execution scope:** macOS Standalone under DEC-043. AU/VST3 host-specific transaction and lifecycle behavior remains deferred.  
**Authority:** DEC-025/028/039/040/042/043; IF-01/03/05/06/07/09/11/12; GS-ARC-006/007; GS-MID-001…008; GS-PRS-001…009; GS-SMG-001…021; GS-NFR-001/005/008.  
**Normative companions:** [Per-Namespace Rollover Linearization and Reuse-Gate Matrix](PHASE3_PER_NAMESPACE_ROLLOVER_LINEARIZATION_AND_REUSE_GATE_MATRIX.md), [Resource Coordinator Admission Transaction Audit](PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md), [Shutdown Reservation Manifest and Pre-Seal Gate](PHASE3_SHUTDOWN_RESERVATION_MANIFEST_AND_PRE_SEAL_GATE_CONTRACT.md), [Callback Failure and Quarantine Recovery State Machine](PHASE3_CALLBACK_FAILURE_TIMEOUT_AND_QUARANTINE_RECOVERY_STATE_MACHINE.md).

## 1. Purpose and proof boundary

The per-namespace matrix defines where each namespace changes authority. It does not by itself define how one user-visible or lifecycle operation coordinates several namespaces when preparation or activation succeeds in some participants and fails or becomes ambiguous in another.

This document defines a **cross-namespace transaction envelope** and recovery contract. It is deliberately narrower than a universal distributed transaction protocol:

- The Resource Coordinator remains the serialized non-real-time authority for shared reservation and ledger accounting. It is not the semantic owner of document, render, device, MIDI, persistence or callback state.
- Each participant retains its own namespace owner, generation, expected revision, prepare result, commit linearization point and release predicates.
- A transaction may group participants for one logical product boundary, or may describe a dependency-ordered sequence of independently visible commits. These are different transaction classes and must not be conflated.
- A successful prepare is not activation. A successful participant commit is not proof that every other participant committed.
- An ambiguous acknowledgement is **OutcomeUnknown**, not failure and not success. The original transaction and participant identities remain retained for reconciliation.

The objective is to make every partial state explicit, recoverable and correctly charged without inventing product behavior or promising atomicity that the selected platform/API cannot prove.

## 2. Safety invariants

1. **Immutable participant set.** Once admission succeeds, the transaction's participant identities, namespace generations, expected revisions, reservation provenance and commit policy are immutable. A retry cannot silently add, remove or rebind a participant.
2. **Prepare is non-authoritative.** Candidate resources and prepared participant state remain private to the transaction until that participant's documented commit point.
3. **Pre-reserve recovery.** Before the first externally visible or irreversible side effect, reserve the completion, reconciliation, abort/disposal and any required compensation/recovery records and resource headroom.
4. **Exact commit.** A participant commit validates its exact predecessor generation, expected domain revision and reservation/ledger revision. Duplicate commit requests are idempotent for the same transaction/participant identity.
5. **No fictional rollback.** Once a participant's commit has become externally visible or irreversible, the system must not report that the entire operation was rolled back merely because another participant failed. Use a proven compensation or forward-recovery operation with its own identity and reservation; otherwise retain/quarantine the partial state.
6. **OutcomeUnknown retains ownership.** Timeout, lost acknowledgement, process interruption or a missing status report cannot release the candidate, predecessor, destination, callback anchor, reader, writer, queue or reservation.
7. **Old and new coexistence is charged.** Until each old participant's exact fences and release predicates hold, predecessor resources remain charged alongside successor resources.
8. **No stale cross-namespace mutation.** A result from one participant may update only its exact original transaction/participant record. It cannot advance an unrelated namespace or successor generation.
9. **No implicit product policy.** Atomicity, subset success, fallback device choice, implicit discard, silence substitution or user-visible degraded behavior is not inferred where the approved decisions/specifications leave it open.
10. **Real-time isolation.** Audio, device and MIDI callbacks do not run the transaction coordinator, wait for another namespace, allocate recovery records, block, log, reconcile or perform compensation.

## 3. Transaction classes

| Class | Contract | Examples / boundary |
|---|---|---|
| **A — Single-authority atomic publication** | One owning domain prepares a complete candidate and exposes it at one domain-owned linearization point. No subset of the candidate is visible. | Restore/runtime replacement; render graph publication where the candidate is complete before the audio safe-point swap. |
| **B — Multi-participant single logical boundary** | Several participants prepare independently, but product semantics require one logical visibility boundary. Every required participant must be ready for that boundary. | Global Freeze across four layers under DEC-042. The mixed-result preparation policy remains blocked by AC-AUD-028; this document does not select all-or-nothing versus successful-subset behavior. Until that owner decision is recorded, no subset activation policy may be inferred. |
| **C — Dependency-ordered independent commits** | Participants have separate authority points. The dependency graph determines which commits may proceed; the aggregate state is a vector, not one boolean. A later failure triggers forward recovery, proven compensation or quarantine. | Device/runtime/render reconfiguration; MIDI endpoint, producer epoch and queue-set transition. No cross-domain atomicity is claimed unless a separate contract proves it. |
| **D — Durable/external commit** | Prepare and verify a candidate before the external replacement/publication point. After an ambiguous or committed external effect, reconcile the same operation identity; do not create a new logical save/collect/transfer. | Project Save, Collect and persistent ownership transfer. Exact filesystem durability and replacement guarantees remain Q-T15 evidence, not assumed here. |

The transaction class is part of the immutable admitted envelope. A caller cannot change from Class B to Class C after a participant fails merely to make a partial result appear successful.

## 4. Transaction envelope and participant record

The following are conceptual identity fields, not a selected binary layout or public ABI:

| Field | Purpose |
|---|---|
| TransactionID + TransactionGeneration | Stable identity for one cross-domain attempt and its retries |
| Canonical parent operation tuple | Idempotency identity and payload binding |
| RootID + RootGeneration | Parent document/lifecycle scope where applicable |
| TransactionClass + immutable policy revision | Determines atomic-boundary, dependency-ordered or durable-commit rules |
| ParticipantID + namespace/object identity | Names one semantic owner and stable resource/slot |
| Expected predecessor generation + expected domain revision | Prevents stale or check-then-commit publication |
| ReservationID/Generation + admission LedgerRevision | Proves pre-reserved byte and non-byte capacity |
| Candidate ResourceID/Generation and predecessor ResourceID/Generation | Keeps old/new storage identities distinct |
| Prepare receipt and commit receipt | Exact, idempotent participant evidence |
| External side-effect / transfer identity | Correlates filesystem, device, endpoint or persistent-owner outcome |
| Recovery disposition + recovery revision | Records abort, forward recovery, compensation, OutcomeUnknown or quarantine |

A transaction record does not replace the Resource Coordinator ledger, participant state, shutdown manifest, replay log or callback anchor. It references their exact identities.

## 5. Lifecycle and participant state vector

### 5.1 Aggregate lifecycle

`Created → Admitted → Preparing → Prepared → CommitAuthorized → Committing → Committed`

Failure paths are explicit:

- Before any participant is externally visible: `AbortPending → Aborting → Aborted`, but only after every prepared candidate is safely disposed and its exact completion/reader/writer obligations are reconciled.
- After one or more commits: `Partial → Recovering`, then `Committed`, `Compensated` or `Quarantined` according to evidence. “Rollback complete” is not a valid aggregate state unless every visible effect has a proven inverse.
- On ambiguous acknowledgement: `OutcomeUnknown`; query/replay the same TransactionID and ParticipantID. Do not issue a replacement identity.
- During close/shutdown: the transaction remains in the accepted set and is represented by its exact participant obligations in the Shutdown Reservation Manifest.

### 5.2 Per-participant states

Each participant independently reports one of:

- `NotStarted`
- `Prepared`
- `CommitRequested`
- `Committed`
- `RejectedBeforeCommit`
- `OutcomeUnknown`
- `CompensationPrepared`
- `Compensated`
- `Quarantined`

A terminal aggregate label is derived from the full vector plus policy. It is never inferred from the last callback, one successful participant or UI timeout. Duplicate reports are idempotent; conflicting reports for the same identity are retained as an invariant/evidence failure and cannot overwrite the first authoritative receipt.

## 6. Prepare barrier

Before the first participant can commit, the transaction owner must prove:

1. The immutable participant set and transaction class are known.
2. Every participant has one owner, stable namespace identity, expected predecessor generation and expected domain revision.
3. The global reservation vector covers candidate bytes, old/new coexistence, permits, worker attempts, readers, completion destinations, reconciliation, retirement, abort/disposal and any policy-required recovery path.
4. Every participant has prepared its candidate without publishing it to the active runtime, routing path, project reference or external observer.
5. Every preparation result has a pre-reserved completion destination and exact writer capability.
6. The transaction's commit, abort and recovery status records are available before crossing the first side-effect boundary.
7. The Resource Coordinator has validated the exact reservation and ledger revision; each domain owner has validated its own domain revision.
8. No prepare step holds a coordinator serialization resource while waiting for a worker, callback, reader, platform API or another participant.

If any required participant cannot prepare, a Class A or Class B transaction does not enter CommitAuthorized. For Class C, only participants explicitly independent of the failed prerequisite may proceed, and only if that independence is part of the admitted dependency graph. Otherwise the transaction aborts before visibility.

## 7. Commit rules and partial activation

### 7.1 Single logical boundary

For Class A/B, the owning domain or explicitly approved boundary owner validates the complete prepared set and expected revisions at the commit point. The new state becomes authoritative only at that boundary. If validation fails before the boundary, the predecessor remains authoritative and the candidate stays owned for safe abort/disposal.

For Global Freeze, DEC-042 requires application across all four layers at one logical boundary. AC-AUD-028 still asks whether mixed-result preparation means successful-subset or all-or-nothing. Until the owner resolves that policy, no implementation or documentation may select one. The four participant outcomes remain individually recorded and retained; no silent subset publication is authorized by this proof.

### 7.2 Dependency-ordered commits

For Class C, the dependency graph is a directed acyclic prerequisite relation for the admitted attempt. A participant may commit only after all of its declared prerequisites have authoritative commit receipts. The transaction does not manufacture a global linearization point.

If a later participant fails after a predecessor committed:

- Keep the committed participant authoritative under its committed generation.
- Keep uncommitted candidates private and owned.
- Do not route new work through an uncommitted dependent participant.
- Execute only a pre-reserved, explicitly defined forward-recovery or compensation path.
- If neither path is proven, mark the affected participant and dependent closure Quarantined; independent domains may continue safe operation only where their contracts prove independence.
- Do not free the old generation merely because the successor is partially active.

### 7.3 Durable/external commit

For Save/Collect/persistent transfer, distinguish candidate preparation, content verification, external replacement/publication, and reconciliation. A lost acknowledgement after the external commit is OutcomeUnknown; recovery inspects the exact candidate/destination/transaction identity and repeats only idempotent verification/reconciliation. It must not create a second save or transfer identity or overwrite a newer document generation.

Restore remains a Class A candidate publication: the source file and current runtime remain authoritative until the complete migrated/decoded candidate validates and publishes. A partially prepared candidate is never exposed as the active project.

## 8. Domain-specific partial-activation matrix

| Operation | Participants / dependency | Required commit boundary | Partial failure disposition |
|---|---|---|---|
| Restore / migration | Source file, candidate project state, decoded assets, runtime graph, reader leases | One complete active-runtime publication after full validation | Keep source/current runtime authoritative; retain and safely dispose candidate; no partial document activation |
| Global Freeze | Four layer snapshot participants plus shared transaction/root state | One logical boundary across all four layers under DEC-042 | Mixed-result policy remains AC-AUD-028 owner-gated; do not infer subset or all-or-nothing |
| Device reconfiguration | Device configuration, IOProc registration/anchor, render generation, source readers | Domain-owned device and render commits with explicit dependency; no universal atomic point assumed | Do not publish dependent render state before device prerequisites; old callback/render resources remain retained until all independent fences/drains close |
| MIDI reconnect | Endpoint, producer epoch, queue-set generation, routing consumer | Ingress/routing gate for successor queue set; platform producer closure is separate | Do not route successor events through an uncommitted queue; retain old producer/queue and reconcile old events under old identity |
| Save / autosave | Immutable snapshot, serializer readers, staged file, verified replacement, dirty generation | Exact external replacement/commit boundary after complete required payload verification | OutcomeUnknown reconciles same save identity; stale snapshot N cannot mark N+1 clean; required recording/Freeze payload cannot be omitted |
| Collect external assets | Source readers, copy candidate, digest/verification, project reference update | Project references update only after candidate copy verifies | Keep original source and old project references; retain candidate for retry/disposal |
| Recording finalization | Recording writer, committed-frame watermark, page/resource publication, reader leases | Final watermark and publication commit under recording owner | No completion/Freeze/Save claim may include uncommitted frames; retain writer/page until exact writer and reader predicates close |
| Shutdown | Root admission, accepted transactions, close-scope operations, callback/worker/reader/disposal owners | Atomic manifest validate-and-seal for exact accepted set and ledger revision | Independent safe drains may continue; no CleanShutdownEligible while any applicable participant is pending, OutcomeUnknown or quarantined |

This matrix refines existing contracts; it does not add a new product fallback, user-visible degraded mode, device-selection rule or persistence guarantee.

## 9. Recovery decision table

| Observed condition | Required recovery | Forbidden shortcut |
|---|---|---|
| Prepare failure before any commit | Abort private candidates; reconcile all reservations and dispose after exact quiescence | Publishing the successful subset unless its transaction class/policy explicitly allows it |
| Commit rejected at stale revision | Keep predecessor authoritative; re-prepare as a new transaction only after the old attempt is terminally reconciled | Rebinding old receipts to a newer generation |
| Commit acknowledgement missing | Query/replay the same transaction and participant IDs; retain all relevant charges | Treat timeout as failure, issue a new identity or free candidate |
| Partial Class C commit | Continue declared forward recovery, proven compensation or quarantine | Claim global rollback or expose dependent uncommitted state |
| Compensation needed | Admit a new, linked compensation operation with its own reservation, completion and idempotency identity | Mutating the original commit receipt or assuming compensation is infallible |
| External durable commit ambiguous | Inspect/verify the exact staged/destination identity and reconcile the same operation | Write a second logical save/transfer or overwrite a newer generation |
| Callback/worker/reader fence unresolved | Preserve exact old anchor/payload/attempt/lease/resource and quarantine | Reclaim on timeout, cancellation, queue-empty observation or UI dismissal |
| Generation/sequence exhausted | Fail closed and retain old obligations pending a separately proven safe namespace replacement | Wrap, reset, alias or reuse an identity |

## 10. Reservation, memory and threading consequences

- The reservation vector must include every participant's candidate plus all still-live predecessor resources. A transaction-level total cannot hide domain-specific coexistence peaks.
- Commit, abort, compensation and reconciliation records are separate obligations unless a documented coexistence proof establishes safe slot transfer. Compensation capacity is reserved before the original transaction crosses an irreversible boundary if compensation is part of its admitted recovery policy.
- A prepared candidate that never commits still consumes bytes/records until exact disposal completion and ledger reconciliation.
- A committed participant transfers only the exact resource/ownership identities named by its receipt. The transaction aggregate does not own every participant resource by implication.
- The Resource Coordinator serializes admission/accounting only. It does not hold its serialization lock across participant preparation, external API calls, callbacks, worker waits or file I/O.
- Render/device/MIDI callbacks use only pre-published bounded state and local admission checks. They cannot participate in cross-domain commit, compensation or recovery coordination.
- Status propagation is revisioned and monotonic per participant. Aggregate status is derived from a consistent participant-revision vector; a stale status cannot erase a newer partial/quarantine state.
- Shutdown manifests reference the same transaction/participant identities and accepted-set revision. A transaction cannot escape shutdown accounting by moving to a successor namespace.

No executor, lock, queue, atomic primitive, memory order, callback algorithm, filesystem protocol or numeric capacity is selected.

## 11. Planned verification oracles

Each fixture is planned design evidence only. The common oracle records TransactionID, immutable class/policy revision, exact participant set, namespace/object identity, predecessor/successor generation, expected domain/ledger revision, ReservationID and byte/non-byte delta, prepare/commit receipt, externally visible state, recovery identity, participant state vector, exact writer/reader/callback/consumer fences, quarantine state and final reuse decision.

| Fixture | Requirement / decision linkage | Stimulus | Required observable |
|---|---|---|---|
| RES-XACT-01 | IF-01/03/11; GS-NFR-005/008 | Participant set or policy revision changes after admission | Reject mutation; original envelope remains immutable |
| RES-XACT-02 | IF-01/03/11; Q-T07 | One participant lacks byte or record reservation | No prepare side effect or participant dispatch; predecessor state unchanged |
| RES-XACT-03 | IF-03/05/06/07/11 | Required prepare fails before any commit | No participant becomes visible; exact candidate/reservation cleanup only after quiescence |
| RES-XACT-04 | IF-01/03/11; GS-NFR-005/008 | Duplicate prepare/commit request for same participant identity | Idempotent same receipt; no second charge or publication |
| RES-XACT-05 | IF-01/03/05/06/07/09/11 | Participant reports commit with stale domain or ledger revision | Commit rejected before mutation; predecessor remains authoritative |
| RES-XACT-06 | IF-03/05/06/07/09/11 | Class C prerequisite commits, dependent participant rejects | Dependency remains blocked; aggregate reports Partial/Recovering, not Committed |
| RES-XACT-07 | IF-01/03/11; GS-NFR-005/008 | Commit succeeds externally but acknowledgement is lost | OutcomeUnknown; same IDs retained and queried/reconciled |
| RES-XACT-08 | IF-01/03/11; GS-NFR-005/008 | Compensation request is retried or acknowledged ambiguously | One linked compensation identity and exact-once accounting |
| RES-XACT-09 | DEC-042; AC-AUD-028; IF-05/06/07 | Four-layer Freeze preparation has mixed outcomes | No inferred policy; no subset activation until owner decision is recorded |
| RES-XACT-10 | DEC-025/042; IF-05/06/07/11 | Restore candidate fails after some assets decode | Existing runtime/source remains authoritative; candidate safely retained/disposed |
| RES-XACT-11 | DEC-025; Q-T15; IF-06/07/11 | Save replacement succeeds but acknowledgement is lost | Same save identity is verified; newer dirty generation remains dirty |
| RES-XACT-12 | Q-T17; IF-05/07/11 | Device candidate commits while callback/render successor is not safely activatable | No dependent render publication; old anchor/render resources remain charged |
| RES-XACT-13 | DEC-039; GS-MID-001…008; IF-09 | MIDI endpoint transition succeeds but successor queue/producer gate fails | No event retagging or cross-generation routing; old queue retained |
| RES-XACT-14 | GS-SMG-001…021; IF-05/06/07 | Recording finalization races a page publication and reader acquisition | Exact watermark/lease order; no uncommitted frame or page reuse |
| RES-XACT-15 | GS-PRS-001…009; IF-03/11 | Shutdown begins with a partially committed transaction | Exact participant set appears in manifest; no clean-shutdown eligibility |
| RES-XACT-16 | DEC-025/042; IF-06/07/11 | Persistent ownership transfer is OutcomeUnknown during root close | Same TransferID/ResourceID retained; no root-local compaction or double charge |
| RES-XACT-17 | IF-03/05/06/07/09/11 | Recovery worker stalls while independent participant is safely draining | Affected closure quarantined; independent safe drain proceeds without lock/wait cycle |
| RES-XACT-18 | GS-NFR-005/008; IF-01/03/11 | Transaction/participant generation or sequence exhausts during partial recovery | Fail closed; no wrap, rebinding, unsafe release or successor mutation |

All 18 fixtures are planned only. They add no formal acceptance IDs and have not been executed.

## 12. Traceability and open evidence

| Requirement / decision | Contract obligation | Planned fixtures |
|---|---|---|
| DEC-042; AC-AUD-028; GS-SMG-001…021 | Four-layer Freeze retains one logical boundary; mixed preparation policy is not inferred | RES-XACT-09 |
| DEC-025/042; GS-PRS-001…009 | Restore, Save and persistent transfer preserve complete required payload and exact source/runtime authority | RES-XACT-10/11/16 |
| GS-ARC-006/007; Q-T17 | Device/render/callback participants retain independent activation and quiescence barriers | RES-XACT-12 |
| DEC-039; GS-MID-001…008 | MIDI endpoint, producer and queue-set transitions do not retag old events | RES-XACT-13 |
| GS-SMG-001…021; GS-NFR-001/005/008 | Recording/page/reader/worker/completion obligations remain exact and charged through partial recovery | RES-XACT-02…08/14/17/18 |
| GS-PRS-001…009; IF-03/11/12 | Shutdown manifest captures the exact transaction/participant accepted set | RES-XACT-15/16 |
| DEC-004/026/043 | AU/VST3 product scope remains approved; active architecture work remains Standalone-only | No host fixture added |

Open evidence remains: Q-T01/Q-T03 framework, licensing, macOS target and executor; Q-T07 finite CPU/memory/concurrency maxima; Q-T15 container, migration and filesystem durability; Q-T16 decoder workspace; Q-T17 platform callback no-future-entry and in-flight-return evidence; AC-AUD-028 Global Freeze mixed-result policy; multiple-open-document policy; and process-exit behavior with an externally reachable unresolved callback anchor.

## 13. Explicit non-decisions and scope guardrails

This proof does not select a global transaction manager, distributed commit protocol, lock ordering implementation, scheduler, compensation policy for any particular domain, callback API, filesystem durability guarantee, device fallback, user-visible degraded mode, process-exit policy, token/record ABI, numeric capacity or readiness status.

No product requirement or decision is added or changed. DECISIONS_LOG is not modified. The documentary readiness snapshot remains 7/66 and R1 acceptance/release-gate traceability remains 124/124. No readiness gate is closed.

No source code, DSP, Plugin Shell, UI, AU/VST3 host research/implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or PR merge is authorized or performed.
