# Phase 3 Cross-Domain Reservation Identity Propagation Audit

**Version:** 0.1 — Standalone identity-propagation audit (2026-11-30)  
**Status:** Proposed documentary contract and terminology reconciliation. No public ABI, concrete record layout, API, implementation, numeric capacity or platform guarantee is approved.  
**Scope:** macOS Standalone under DEC-043. AU/VST3 host engineering and host research remain deferred.  
**Authority:** DEC-017/019/020/025/028/039/040/042/043; IF-01/03/05/06/07/09/11/12; Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17; SG-01…SG-11.  
**Related contracts:** [Pre-Boundary Enforcement](PHASE3_PRE_BOUNDARY_ENFORCEMENT_CONTRACT_AUDIT.md), [Resource Coordinator](PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md), [Permit Lifecycle](PHASE3_MATERIALIZATION_PERMIT_LIFECYCLE_AND_IDEMPOTENT_ACCOUNTING_AUDIT.md), [Replay Compaction](PHASE3_REPLAY_COMPACTION_AND_GENERATION_FENCING_AUDIT.md), [Worker Termination](PHASE3_REPLAY_NAMESPACE_CAPACITY_AND_WORKER_TERMINATION_PROOF.md), [Reservation-to-Ledger Transfer](PHASE3_RESERVATION_TO_LEDGER_RECONCILIATION_AND_OWNERSHIP_TRANSFER_PROOF.md), [Threading and Ownership](THREADING_AND_OWNERSHIP_SPECIFICATION.md).

## 1. Purpose and audit finding

The current Standalone contracts already define root generations, replay operation tuples, reservation identities, materialization permits, worker attempts, completion destinations, allocation identities, reader leases, transfer IDs, callback generations and shutdown-manifest revisions. The remaining gap is a single cross-domain propagation map proving which identity is created at each boundary, which parent it inherits, which generation it is scoped to, and which later transition is allowed to consume or release it.

The audit found two terminology seams that must not be silently treated as equivalent:

1. The Resource Coordinator request record says “operation/request ID”, while Replay Compaction defines the immutable canonical operation tuple. The former must resolve to the latter; it must not become a second idempotency namespace.
2. The Reservation-to-Ledger transfer table uses “CompletionID + WriterGeneration” for a result destination, while the worker contract uses “completion-destination ID + destination generation” and separately scopes the writer to an attempt. A writable destination and the capability of its writer are different identities.

This document proposes a consistent logical vocabulary and a boundary-by-boundary crosswalk. It does not add an identity service, new pool, public type or product behavior.

## 2. Canonical identity layers

Identity is a tuple of immutable values and generation scopes. It is not a pointer, address, array index, queue position, filename, endpoint display name or reusable slot number.

| Layer | Canonical logical identity | Purpose | Must not be substituted by |
|---|---|---|---|
| Root | RootID + RootGeneration | One admitted document/application transaction envelope and stale-root rejection | Document tab index or reused root handle |
| Domain operation | Domain + OwnerNamespace + RootID/Generation + ProducerSlot + ProducerEpoch + Sequence + OperationKind + PayloadDigest | Replay/idempotency identity for one side-effecting coordinator operation | Request arrival time, sequence alone, attempt ID or UI request |
| Request handle | RequestID, if retained by an API | Lookup/correlation handle resolving to exactly one canonical domain operation | Independent replay key or a fresh ID on retry |
| Reservation | ReservationID + ReservationGeneration, linked to Root and canonical operation | One atomic byte/non-byte ledger commitment; LedgerRevision validates the state against which it was admitted | Permit, physical allocation or current ledger revision alone |
| Permit | PermitID + permit generation, linked to root, reservation, owner, category, allocation identity and maximum extent | One single-use materialization authorization | Reusable byte budget or allocation itself |
| Attempt | AttemptID + WorkerSlotGeneration, linked to one canonical operation and at most one claimed permit | One execution attempt and its side-effect scope | Retry message, worker pointer or permit ID alone |
| Completion destination | CompletionDestinationID + DestinationGeneration | One bounded writable result destination reserved before dispatch | Terminal outcome, completion consumer or writer capability |
| Writer capability | AttemptID + WriterGeneration | Authority of one attempt to write its assigned destination; revocable/fenced independently | Destination generation or “worker done” status |
| Terminal result | Immutable TerminalOutcome identity/version linked to operation and attempt | Authoritative success or definitive no-side-effect failure | Completion destination or UI status |
| Physical resource | ResourceID + ResourceGeneration | One allocation/object generation whose bytes are charged once | Address, shared alias, slot index or PermitID |
| Reader lease | LeaseID + ReaderGeneration, linked to parent operation and exact source/page generations and range | One independent reader retention obligation | ResourceID, committed watermark or another reader's lease |
| Producer stream | ProducerSlot + ProducerEpoch, linked to endpoint/registration and queue generation | One proven callback producer incarnation | Endpoint count, MIDI channel or queue address |
| Queue set | QueueSetID + QueueSetGeneration | One active/candidate/retiring ingress topology | Producer epoch or endpoint identity alone |
| Callback registration/anchor | RegistrationID + RegistrationGeneration; anchor identity remains stable for its external reachability lifetime | External callback entry and dispatch-anchor reclamation | Payload ResourceID or callback stop result |
| Payload/use | Payload ResourceID/Generation plus bounded Invocation/Use identity where required | Reclaimable callback context and in-flight payload access | Dispatch anchor or registration identity |
| Retirement/disposal | RetirementTicketID linked to ResourceID/Generation; DisposalOperationID in the owning namespace | One displaced-generation handoff and its confirmed disposal | Publication command, ticket enqueue or worker completion alone |
| Ownership transfer | TransferID linked to exact ResourceID/Generation, source/destination owner and source/destination reservation records | Idempotent owner handoff without duplicate physical-byte charge | Root close, pointer assignment or timeout |
| Shutdown | ShutdownGeneration + ManifestRevision, with entries referencing canonical live identities | Accepted-set snapshot and atomic validate-and-seal | New resource identity or duplicate ledger |

The canonical replay tuple and the local handles above are related but not interchangeable. A local handle may index a record; it cannot authorize a second side effect or release unless it resolves to the same immutable canonical tuple and generation.

### 2.1 Generation scopes are independent

The following generations have different owners and lifetimes:

- RootGeneration: document/root transaction incarnation.
- ProducerEpoch: callback producer incarnation and retry namespace.
- WorkerSlotGeneration: executor slot reuse protection.
- WriterGeneration / DestinationGeneration: writer capability and result-storage reuse protection.
- ResourceGeneration: physical allocation/object incarnation.
- ReaderGeneration plus SourceGeneration/PageGeneration: reader and source-range incarnation.
- Runtime/RenderGeneration: active DSP/runtime configuration incarnation.
- QueueSetGeneration: ingress topology incarnation.
- RegistrationGeneration and PayloadGeneration: external callback registration versus reclaimable payload.
- ShutdownGeneration / ManifestRevision: close transaction and the accepted-set/ledger snapshot.

No comparison, equality or increment of one scope proves retirement of another. In particular, incrementing a root, queue, device or runtime generation does not fence an old writer, callback or reader.

## 3. Identity propagation invariants

1. **Create once, propagate unchanged.** The non-RT owner creates the canonical operation identity before admission/dispatch. Every child record carries a parent link; retries reuse the original identity and payload digest.
2. **Root inheritance is not identity reuse.** A child operation has its own canonical operation identity and sequence while inheriting the exact RootID/RootGeneration and root reservation envelope.
3. **Reservation continuity.** ReservationID/Generation and its LedgerRevision are carried through permit issue/claim, preparation, publication, retirement and reconciliation. A ledger revision is a validation version, not a replacement reservation identity.
4. **Permit-to-allocation conversion.** A permit is single-use. Materialization binds the preassigned ResourceID/Generation to that permit/attempt; the physical byte charge moves from reserved maximum to actual allocation bytes without a second charge.
5. **Attempt-to-destination binding.** One AttemptID receives one pre-reserved CompletionDestinationID/DestinationGeneration and one writer capability. A retry after an ambiguous acknowledgement does not mint a new attempt or destination.
6. **Destination and writer are separate.** The destination is reusable only after its exact writer capability is fenced and the terminal result is consumed/reconciled. Result visibility or consumption alone is insufficient.
7. **Lease exactness.** LeaseID binds one reader to exact source/page generations, frame range, committed watermark, reader owner and parent operation. Releasing one lease cannot release another reader or a newer page incarnation.
8. **Publication preserves resource identity.** A pointer/safe-point publication changes ownership/state of the same ResourceID/Generation; it does not create a second physical allocation. A displaced generation receives its own retirement ticket before publication.
9. **Transfer is identity-preserving.** TransferID names one source-to-destination handoff for the same ResourceID/Generation. OutcomeUnknown is reconciled with the same TransferID; no replacement transfer or duplicate byte charge is permitted.
10. **Manifest is a projection.** A shutdown manifest entry references the canonical identities and owner evidence already held by the coordinator/domain. It does not mint replacement operation, allocation, lease or completion identities.
11. **Stale rejection precedes mutation.** Root, producer, destination, resource, page, queue, callback and shutdown generations are validated before ledger/status/ownership mutation.
12. **Release is exact-once and class-specific.** A lease release, writer fence, result reconciliation, callback quiescence, retirement completion, disposal and persistent transfer release different dimensions under their own identity and predicate.

## 4. Crosswalk across the 14 pre-boundary operations

| Boundary | Identity created or bound before crossing | Identity carried into later stages | Stale/conflict rejection point | Release/reconciliation evidence |
|---|---|---|---|---|
| PRE-BND-01 — document root | RootID/RootGeneration; canonical root operation; root ReservationID/Generation; initial LedgerRevision | Child operation identities inherit root; candidate document/runtime generation remains distinct | Root generation and document lifecycle revision before candidate creation/child dispatch | Accepted child set terminal/reconciled; readers/workers closed; surviving resources transferred before root close |
| PRE-BND-02 — sample/decode | Child operation; PermitID; preassigned ResourceID/Generation per allocation/chunk; AttemptID and completion destination before worker dispatch | Chunk identity remains linked to source asset/content identity and root reservation; each independent chunk has its own permit/resource | Permit claim and allocation result validate root, attempt, category, resource generation and extent before ledger mutation | Definitive attempt outcome, writer fence, result reconciliation; candidate disposal or later reader/retirement lifecycle |
| PRE-BND-03 — restore/migration | Restore child operation; source project identity/revision; candidate document/runtime generation; per-chunk permits/resources; reader leases; worker destinations | Candidate publication command and displaced runtime retirement ticket reference the exact candidate/old generations | Source revision, root generation, permit/resource generation and expected current runtime generation | Candidate commit or disposal; source readers quiescent; old runtime retirement; file/project ownership remains distinct |
| PRE-BND-04 — Save/export/recovery | Snapshot operation; source document/runtime generation; LeaseID/ReaderGeneration for each reader and exact Source/PageGeneration/range; staging ResourceIDs | Serializer AttemptID/destination; file-staging/commit identity separate from runtime generation | Validate each lease and source/page generation before exposing range; stale watermark/range rejected | Reader quiescence and lease release; staging disposal or file commit reconciliation; no runtime resource release inferred from file commit |
| PRE-BND-05 — recording | RecordingSessionID/Generation; writer identity/epoch; writable-page ResourceID/PageGeneration; finalization operation and result destination | Committed watermark and each page generation flow to Freeze/Save/export readers through separate LeaseIDs | Writer/session generation and page generation checked before write/rotation/finalization | Writer finalization/side-effect closure; readers release exact leases; pages reclaimed only under page and allocation predicates |
| PRE-BND-06 — Freeze | One root Freeze operation and logical boundary; four layer participant identities; each participant's source generation and LeaseID; snapshot ResourceID/Generation | One transaction publication command/result; each immutable snapshot retains its own resource identity | All required participant/lease identities and policy are validated before descriptor/command exposure; AC-AUD-028 remains unresolved | One safe-point outcome; per-snapshot readers/retirement/disposal reconcile independently; no mixed-result policy inferred |
| PRE-BND-07 — structural replacement | Candidate operation/resource generation; expected old active ResourceID/Generation; command ID; publication-result destination; retirement ticket bound to each distinct displaced generation | Audio safe-point command carries candidate and exact retirement credit; active generation changes at one linearization point | Expected active generation and ticket/resource match checked before swap | Old readers/callbacks/voices quiesce; collector disposes; ticket and bytes release once |
| PRE-BND-08 — worker dispatch | Canonical operation tuple; AttemptID; WorkerSlotGeneration; bounded side-effect scope; optional PermitID/ResourceID; CompletionDestinationID/Generation and WriterCapability | Worker reports only against assigned identities; coordinator receives immutable TerminalOutcome | Attempt, root/producer epoch, permit/allocation and destination generations checked before ledger mutation | Execution termination, side-effect closure, WriterFenced, ResultConsumed and ProducerRetryClosed remain independent |
| PRE-BND-09 — device/render callback | DeviceConfigGeneration and RenderGeneration; RegistrationID/Generation; stable anchor; payload ResourceID/Generation; invocation/use capacity | Callback invocation references exact anchor/payload generation; candidate render publication references old-generation retirement ticket | Registration and render generation checked before enable/activation; stale callback denied before payload dereference | External no-future-entry, in-flight return, payload-use drain, audio-consumer drain, source-reader quiescence and non-RT disposal as applicable |
| PRE-BND-10 — MIDI producer | Endpoint identity; ProducerSlot/ProducerEpoch; RegistrationID/Generation; QueueSetID/Generation; source-local sequence | Every event carries endpoint/producer/queue generation and sequence; consumer validates before routing | Old producer epoch or queue generation rejected before consumer/ledger mutation | Producer callback fence, in-flight return, queue consumer drain/rejection and old queue-set retirement are distinct |
| PRE-BND-11 — render note/grain slot | Runtime/RenderGeneration; fixed pool generation; slot identity/generation; bounded voice/grain identity if the engine contract needs it | Audio consumer uses only pre-admitted slot and generation; no coordinator identity creation on RT | Local bounded generation/slot check before claim; stale pool generation rejected | Voice/grain no longer references generation; non-RT retirement/disposal completes before slot/resource reuse |
| PRE-BND-12 — retirement/disposal | RetirementTicketID bound to exact ResourceID/Generation; DisposalOperationID; AttemptID/destination if asynchronous; persistent namespace if it outlives root | Same allocation identity and byte charge follow the owner handoff; disposal result references same operation/resource generation | Ticket, resource, owner and disposal operation identity validated before dispatch/release | Reader/callback/consumer quiescence, definitive disposal result, writer fence and result reconciliation |
| PRE-BND-13 — callback context | RegistrationID/Generation; stable DispatchAnchor identity; Payload ResourceID/Generation; bounded invocation/use identity | Acquire/seal applies to exact anchor generation; payload remains separately identified and reclaimable | Linearizable admission seal before payload dereference; stale registration cannot enter a reused payload | External no-future-entry plus admitted-use, audio-consumer and source-reader drains; anchor and payload release independently |
| PRE-BND-14 — shutdown seal | RootID/RootGeneration; ShutdownGeneration; accepted-set operation identities; ManifestRevision and LedgerRevision; close-only destinations | Manifest entries reference the same root/child/attempt/reader/callback/retirement/disposal/TransferID identities | Validate-and-seal rechecks the exact manifest and ledger revisions at one serialized linearization point | Every entry terminally reconciled, released or validly transferred; persistent identities survive root-local compaction |

A domain may add local identity fields where its source contract requires them. It may not omit a parent/generation link or reinterpret a local identifier as a different resource class.

## 5. Retry, duplicate and unknown-outcome rules

| Condition | Required behavior |
|---|---|
| Same canonical operation tuple and same payload digest | Return the original authoritative admission/result; do not repeat side effect or ledger mutation |
| Same tuple with different operation kind, owner, generation or digest | Identity conflict; preserve original record and reject before mutation |
| Same RequestID resolving to a different canonical tuple | Reject as request-handle collision; no alias retargeting |
| Same PermitID claimed by the same AttemptID | Return recorded claim/outcome; no second allocation attempt |
| Same PermitID claimed by another AttemptID | Reject; permit remains bound to the original attempt |
| Terminal result arrives after destination generation was retired | Reject before current ledger mutation; retain old destination until its writer is fenced and result is reconciled |
| Same ResourceID address/slot is reused with a new ResourceGeneration | Stale release/lease/publication for the prior generation cannot affect the new resource |
| Duplicate LeaseID release | Return already-released for that exact lease generation; no second decrement |
| Transfer acknowledgement is lost | Keep OutcomeUnknown and reconcile the same TransferID; preserve one byte charge and conservative source/destination record occupancy |
| Replay sequence is at/below compacted floor or producer epoch is retired | Reject as stale before permit, allocation, status or ledger mutation |
| Manifest/LedgerRevision changes during pre-seal validation | Do not seal; rebuild/revalidate the same accepted-set snapshot under the serialized gate |

Cancellation, timeout, queue emptiness, worker “done”, callback stop success, result visibility, UI status and generation increment are not identity-release evidence.

## 6. Terminology reconciliation required across documents

The following vocabulary is recommended for cross-document consistency. These are logical names only, not approved ABI fields:

| Existing wording | Canonical wording for future edits | Clarification |
|---|---|---|
| operation/request ID | Canonical OperationIdentity; optional RequestID handle | RequestID resolves to one canonical tuple and is never a second replay key |
| CompletionID + WriterGeneration (used as a destination pair) | CompletionDestinationID + DestinationGeneration | WriterCapability is separately AttemptID + WriterGeneration |
| CompletionID (when meaning a result record) | TerminalOutcome identity/version | Do not use the result identity as the writable storage identity |
| generation (unqualified) | Name the exact scope: Root, ProducerEpoch, WorkerSlot, Writer, Destination, Resource, Reader, Page, Runtime, QueueSet, Registration, Payload or Shutdown | No cross-scope implication |
| resource/asset ID | ResourceID + ResourceGeneration | Physical-byte deduplication is by exact allocation generation |
| transfer ID | TransferID linked to ResourceID/Generation and source/destination owner | One ID per handoff; same ID on ambiguous retry |
| manifest entry | Reference to canonical live identity | No duplicate resource or byte charge |

The existing [Reservation-to-Ledger proof](PHASE3_RESERVATION_TO_LEDGER_RECONCILIATION_AND_OWNERSHIP_TRANSFER_PROOF.md) should use CompletionDestinationID + DestinationGeneration for the writable target and keep AttemptID + WriterGeneration for the writer capability. Until all references are reconciled, consumers must treat the distinction above as the safe interpretation and must not reuse a destination based only on a CompletionID/result acknowledgement.

## 7. Shared test oracle

Every identity-propagation fixture should capture, where applicable:

- PRE-BND boundary ID and domain owner;
- canonical operation tuple and payload digest;
- RootID/RootGeneration and child-parent relationship;
- ReservationID/Generation and admission LedgerRevision;
- PermitID, AttemptID, WorkerSlotGeneration and side-effect-scope status;
- CompletionDestinationID/DestinationGeneration, WriterCapability and TerminalOutcome;
- ResourceID/ResourceGeneration and exact physical-byte delta;
- LeaseID/ReaderGeneration plus source/page generations, range and watermark;
- ProducerSlot/Epoch, QueueSetID/Generation or RegistrationID/Generation;
- command/publication/retirement/disposal/TransferID;
- current authoritative document/runtime/device/queue generation;
- duplicate/conflict/stale/OutcomeUnknown disposition;
- writer, producer, callback, consumer and reader fence facts;
- exact-once ledger transition/reconciliation count;
- terminal/quarantine/transfer state and independent release predicate.

The oracle must compare identities and generation scopes, not pointer values or timing. A passing design fixture is not an executed test result.

## 8. Planned design fixtures — not executed

| Fixture | Stimulus | Required observable / oracle |
|---|---|---|
| RES-IDP-01 | Retry one root operation with identical tuple/digest | Same Root/Operation/Reservation identities and one ledger transition |
| RES-IDP-02 | Reuse an operation tuple with a different payload digest | Conflict rejected before mutation; original result retained |
| RES-IDP-03 | Reuse a logical root handle with a newer RootGeneration | Delayed child from prior generation rejected before side effect |
| RES-IDP-04 | Retry a RequestID mapped to another canonical operation | Handle collision rejected; no alias retargeting |
| RES-IDP-05 | Claim one PermitID twice using the same AttemptID, then another AttemptID | Same-attempt retry is idempotent; second attempt is rejected |
| RES-IDP-06 | Chunked decode produces multiple allocations under one parent operation | Each chunk has its own permit/resource generation; parent/root envelope is not double charged |
| RES-IDP-07 | Deliver an old worker result to a destination slot after a newer generation exists | Stale result rejected before current ledger mutation; old writer/destination remains retained until fenced/reconciled |
| RES-IDP-08 | Consume terminal result before WriterFenced | Completion destination is not reused until both facts hold |
| RES-IDP-09 | Two readers lease the same page generation and one releases | One pinned-page unit remains until the final exact lease is released; lease records remain independent |
| RES-IDP-10 | Duplicate/stale lease release after page-slot reuse | No double decrement and no effect on the newer PageGeneration |
| RES-IDP-11 | Recording writer rotates page/session generation while a Save reader retains the prior page | Writer, page, lease and serializer identities remain distinct and generation-correct |
| RES-IDP-12 | Four-layer Freeze prepares participants from different source generations | One root transaction/boundary; four exact participant/source/lease identities; AC-AUD-028 remains unresolved |
| RES-IDP-13 | Structural publication displaces an old runtime while candidate is prepared | Retirement ticket is bound to the exact old ResourceID/Generation; candidate and old resource are not aliased |
| RES-IDP-14 | Device callback from a prior registration reaches a reused payload slot | Registration/anchor/payload generations reject stale access before dereference |
| RES-IDP-15 | MIDI reconnect creates a new producer epoch and queue set | Old events are rejected; endpoint identity does not substitute for producer/queue generation |
| RES-IDP-16 | Ownership transfer acknowledgement is lost after possible commit | Same TransferID reconciles OutcomeUnknown; one ResourceID byte charge and conservative metadata capacity remain |
| RES-IDP-17 | Root closes while a live allocation has persistent disposal ownership | Same ResourceID/Generation and disposal identity transfer to persistent namespace before root-local compaction |
| RES-IDP-18 | Shutdown manifest is validated while LedgerRevision or one referenced generation changes | Seal is withheld; no manifest entry is rebound to a new identity |

These fixtures add no formal acceptance IDs and are planned only. They do not authorize Phase 5 execution, benchmark, hardware testing or implementation.

## 9. Decisions, evidence and open gates

- DECISIONS_LOG must remain byte-identical. DEC-025, DEC-028, DEC-039, DEC-040, DEC-042 and DEC-043 are preserved.
- DEC-043 keeps active execution Standalone-only. AU/VST3 product-format scope under DEC-004/026 is not revoked, but no host-specific identity or interface work is activated here.
- DEC-025 recording payload and external asset semantics, and DEC-042 immutable Freeze Source Snapshot semantics, remain unchanged.
- AC-AUD-028 mixed-result Global Freeze policy remains owner-gated. Multiple-open-document policy remains owner-gated.
- Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17 and all finite maxima remain open.
- No numeric capacity, sequence width, retry timeout, API, allocator, executor, synchronization primitive, record ABI, callback fence, process-exit policy or persistence format is selected.
- The 7/66 documentary readiness snapshot and 124/124 R1 acceptance/release-gate traceability baseline are unchanged. No SG criterion is closed.

**Disposition:** use this audit as the identity crosswalk for the 14 PRE-BND operations. Before implementation, reconcile the two terminology seams in §1/§6 and prove each local identity mapping against the selected executor/platform contracts. No code, DSP, Plugin Shell, UI, AU/VST3 host work, benchmark, hardware test, process-memory measurement or Phase 5 execution is performed by this document.


## 10. Generation rollover composition — 2026-11-30

Normative companion: [Generation Rollover and Stale-Message Rejection Proof](PHASE3_GENERATION_ROLLOVER_AND_STALE_MESSAGE_REJECTION_PROOF.md).

- The generation crosswalk now has an explicit successor lifecycle: reserve, prepare, commit at one namespace-specific linearization point, reject stale new work, drain/fence old obligations, close retry/reconciliation, then reclaim old storage.
- Generation scopes remain independent. Root, producer, worker-slot, writer, completion-destination, resource/page, reader, runtime/render, callback-registration/payload, queue-set and shutdown generations cannot fence one another.
- Old messages are classified as stale new work, late reports for already accepted work, or old-obligation closure. Late accepted work may reconcile only against its original generation-bound destination; it may never be rebound to successor state.
- A rollover commit does not release old records, payloads or bytes. Producer no-future-entry, callback return, consumer drain, writer fence, result reconciliation, reader quiescence and disposal remain independent predicates.
- Sequence/epoch wrap and reuse remain forbidden. Concrete width/encoding and any safe namespace-reinitialization protocol remain open; exhaustion fails closed rather than aliasing an existing identity.

RES-GEN-01…16 are planned documentary fixtures only. They add no formal acceptance IDs and do not authorize Phase 5 execution.

## 11. Namespace linearization and identity reuse crosswalk — 2026-11-30
Normative companion: [Per-Namespace Rollover Linearization and Reuse-Gate Matrix](PHASE3_PER_NAMESPACE_ROLLOVER_LINEARIZATION_AND_REUSE_GATE_MATRIX.md).

- Canonical operation, reservation, permit, attempt, destination, writer, resource, lease, producer/queue, callback/anchor, transfer and manifest identities remain bound to their exact namespace and parent operation.
- The crosswalk now distinguishes authority commit, old-obligation closure and physical record/resource reuse; none is inferred from a generation increment.
- A local namespace may roll while another drains only when old/new coexistence capacity is reserved and old messages remain attached to their original destinations. Cross-namespace messages cannot release unrelated capacity.
- Reusable slots require a namespace-specific predicate. Completion destination, worker slot, producer queue, reader/page, render pool, callback anchor/payload and shutdown records do not share one generic release rule.
- The 14 PRE-BND identities and RES-IDP-01…18 remain unchanged; this is a refinement of their lifecycle mapping, not a new operation identity or API.

RES-RLG-01…18 are planned only. No token ABI, numeric capacity, namespace reset policy or owner decision is selected.
