# Phase 3 — Cross-Domain Transaction Dependency Graph and Failure-Cut Analysis

**Version:** 0.1 — Standalone transaction dependency/failure-cut contract (2026-11-30)  
**Status:** Proposed documentary analysis and planned test design only. No transaction manager, recovery algorithm, executor, synchronization primitive, numeric capacity, platform guarantee or implementation is approved.  
**Execution scope:** macOS Standalone under DEC-043. AU/VST3 host-specific transaction graphs and host research remain deferred.  
**Authority:** DEC-025/028/039/040/042/043; AC-AUD-028; IF-01/03/05/06/07/09/11/12; GS-ARC-006/007; GS-MID-001…008; GS-PRS-001…009; GS-SMG-001…021; GS-NFR-001/005/008.  
**Normative companions:** [Cross-Namespace Transaction Commit and Partial-Activation Recovery Proof](PHASE3_CROSS_NAMESPACE_TRANSACTION_COMMIT_AND_PARTIAL_ACTIVATION_RECOVERY_PROOF.md), [Cross-Domain Wait-For Ordering and Deadlock Analysis](PHASE3_CROSS_DOMAIN_WAIT_FOR_ORDERING_AND_DEADLOCK_ANALYSIS.md), [Per-Namespace Rollover Linearization and Reuse-Gate Matrix](PHASE3_PER_NAMESPACE_ROLLOVER_LINEARIZATION_AND_REUSE_GATE_MATRIX.md), [Resource Coordinator Admission Transaction Audit](PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md).

## 1. Purpose and proof boundary

The existing transaction proof defines transaction classes, immutable participant sets, prepare/commit receipts, partial activation and same-identity recovery. The wait-for analysis defines how to avoid synchronous hold-and-wait cycles. Neither artifact alone gives reviewers one operation-by-operation view of:

- the prerequisite DAG that must be satisfied before each participant may commit;
- the exact commit boundary after which the predecessor can no longer be treated as wholly authoritative;
- the failure cut at which forward progress must stop, while ownership and accounting remain safe;
- the dependent participant closure that must remain blocked or quarantined;
- the independent work that may continue without depending on the failed participant.

This document composes those contracts into a **transaction dependency graph and failure-cut register** for Standalone. It is a structural review artifact, not a runtime liveness proof, a distributed transaction protocol or an authorization to implement.

The analysis does not infer new product behavior. In particular, it does not resolve AC-AUD-028, multiple-open-document policy, device fallback, partial Freeze behavior, implicit discard, silence substitution, persistence durability or process-exit policy.

## 2. Graph vocabulary — keep four graph types separate

A single generic graph would conflate ordering, ownership and blocking. Every reviewed operation therefore keeps these edge classes distinct.

| Edge class | Notation | Meaning | What it proves |
|---|---|---|---|
| Prerequisite | `A ⇒ B` | B cannot enter its next state until A has authoritative evidence | A required ordering relation; not a synchronous wait |
| Commit authority | `A -commit→ B` | A's owning commit receipt is a precondition for B's authority transition | Which participant may become authoritative next |
| Ownership / retention | `A —retains→ R` | A keeps a resource, lease, record or capacity obligation alive | What must remain charged across a cut |
| Completion delivery | `A —publishes→ C → B` | A publishes to a pre-reserved bounded destination C for B | A delivery path; it must not synchronously wait for B |
| Recovery | `Failure(A) ⇒ Reconcile / ForwardRecover / Compensate / Quarantine` | The permitted disposition after a failure or ambiguous result | The same-identity or separately admitted recovery path |

A **failure cut** is a set of failed, rejected, unavailable or evidence-incomplete nodes/edges that prevents a required downstream transition. It is not automatically a deadlock. A failure cut becomes a capacity deadlock only if actors synchronously wait while retaining resources needed by the actors that could release those resources; that separate claim must be evaluated with the wait-for graph.

Do not treat these as equivalent:
- prerequisite cycle vs synchronous wait-for cycle;
- participant failure vs unknown acknowledgement;
- local commit vs aggregate transaction completion;
- authority rollover vs old-obligation closure;
- old-obligation closure vs physical storage reuse;
- timeout vs fence evidence;
- quarantine vs successful recovery.

## 3. Modeling rules

1. **Start from the admitted envelope.** The transaction class, participant set, parent operation tuple, namespace generations, expected revisions, reservation provenance and recovery policy are immutable after admission.
2. **Model only declared participants.** A node cannot be silently added after admission. If a required participant or dependency is unknown, the graph is incomplete and the affected commit is blocked.
3. **Mark edge authority.** Every edge is classified as product-required, architecture-required, platform-evidence-gated or owner-gated. An assumed edge is not a commit precondition until its source is established.
4. **Keep commit points owner-specific.** The Resource Coordinator proves shared reservation and ledger accounting. It does not commit document, render, device, MIDI, callback or persistence state on behalf of those owners.
5. **Represent participant state as a vector.** Aggregate success is derived from the immutable policy and all participant receipts; it is not the last callback or one Boolean.
6. **Pre-reserve every post-cut obligation.** Terminal outcome, reconciliation, abort/disposal, quarantine and any policy-required forward-recovery/compensation capacity must exist before the first irreversible or externally visible effect.
7. **Do not claim rollback after visibility.** A committed participant remains authoritative unless a separately admitted and proven compensation changes it.
8. **Preserve same-identity recovery.** OutcomeUnknown is reconciled against the original TransactionID, ParticipantID, external side-effect identity and generation. It is not retried as a new logical operation.
9. **Retain predecessor and candidate together where required.** Old/new coexistence, readers, callback anchors, writers, queues, completion destinations and disposal records remain charged until their own predicates close.
10. **Keep real-time contexts out of coordination.** Audio, device and MIDI callbacks do not traverse the transaction DAG, wait for participants, acquire the Resource Coordinator, allocate recovery records or perform compensation.

## 4. Common transaction DAG and cut states

### 4.1 Logical phase graph

`Request → ImmutableEnvelope → AtomicAdmission → PrepareParticipants → ValidateAllRequiredReceipts → CommitAccordingToClass → ReconcileAggregate → ReleaseWhenEachPredicateHolds`

The graph branches by transaction class:

- **Class A:** one owner publishes a complete candidate at one domain boundary.
- **Class B:** multiple participants share one required logical visibility boundary. The owner-gated policy remains unresolved for Global Freeze.
- **Class C:** participants commit independently in a declared DAG. The aggregate is a participant-state vector; a dependent node cannot commit before its prerequisite receipts.
- **Class D:** an external/durable side effect has its own commit boundary and same-identity reconciliation.

The transaction class cannot be changed after a cut merely to permit a successful subset or disguise partial activation.

### 4.2 Failure-cut taxonomy

| Cut | Location | Required disposition | Authority / storage consequence |
|---|---|---|---|
| FC-0 Admission | Before any participant side effect | Reject the whole bundle atomically | No partial reservation, dispatch, registration or publication |
| FC-1 Prepare | Candidate preparation before first commit | Keep predecessor authoritative; abort or retain private candidates until exact cleanup evidence | Candidate bytes and completion/disposal obligations remain charged until safe release |
| FC-2 Commit validation | Stale generation, domain revision or ledger revision before a participant commit | Reject that participant commit; preserve its predecessor | No partial ledger mutation; dependent commits remain blocked |
| FC-3 Partial activation | One or more Class C participants committed, a later required participant failed | Preserve committed participants; block dependent closure; use declared forward recovery, separately reserved compensation or quarantine | No aggregate rollback claim; predecessor/candidate resources coexist as required |
| FC-4 OutcomeUnknown | Commit or external effect may have occurred but acknowledgement is missing | Query/replay the same identity and reconcile authoritative evidence | Retain all potentially affected resources and reservations |
| FC-5 Fence / reclamation | Authority moved but callback, producer, consumer, reader, writer or disposal evidence is incomplete | Keep old generation retained or quarantined | No slot, page, queue, anchor, payload or allocation reuse |
| FC-6 Shutdown seal | Accepted set or ledger revision changes, or an accepted transaction remains unresolved | Withhold clean seal; revalidate exact manifest/ledger snapshot | Accepted obligations remain represented and close-scope capacity stays reserved |

A cut closes only when its named evidence is authoritative. A timeout, empty queue observation, cancellation request, UI dismissal or generation increment is not cut-closure evidence.

## 5. Operation dependency graphs and failure cuts

The graphs below express only dependencies already supported by the approved product decisions and current architecture contracts. Where platform or owner evidence is missing, the edge is explicitly gated rather than guessed.

### 5.1 Restore / migration — Class A

**Prerequisite graph**

`RootAdmission + FullCandidateReservation ⇒ SourceSnapshot/ReaderLeases ⇒ DecodeAndMigrationChildren ⇒ CandidateValidation ⇒ ExactGenerationAndLedgerValidation ⇒ RuntimePublicationCommit ⇒ OldRuntimeReader/ConsumerDrain ⇒ RetirementAndDisposal`

**Cuts**
- Before runtime publication: source project and current runtime remain authoritative; candidate children and readers are aborted or retained for exact disposal.
- At commit validation: reject stale root/domain/ledger revision before publication; do not rebind candidate receipts.
- After publication acknowledgement is lost: OutcomeUnknown on the same transaction/participant identity; inspect the committed runtime generation rather than issuing a second restore.
- During old-runtime drain: new runtime may remain authoritative, but old storage is not reusable until its reader, consumer, voice/grain and disposal predicates close.

**Independent progress:** unrelated domains may continue only if their resource and authority dependencies are disjoint. Current-runtime operation during candidate preparation is preserved; no claim is made that a failed platform/device dependency can be bypassed.

### 5.2 Save / autosave / recovery / collect — Class D

**Prerequisite graph**

`CaptureCommittedGenerationAndWatermark ⇒ AcquireExactReaderLeases ⇒ SerializeRequiredPayload ⇒ StageCandidate ⇒ VerifyCandidate ⇒ ExternalReplacementOrReferenceCommit ⇒ ReconcilePersistedGenerationAndDirtyState`

The recording writer may continue independently after a coherent committed range is captured; Save does not acquire authority to stop recording. DEC-025 recording payload and DEC-042 Freeze snapshot identity/range remain part of required state.

**Cuts**
- Before external replacement: previous destination and project references remain authoritative; discard/retain the candidate according to exact writer/reader/disposal evidence.
- During verification: no incomplete candidate is reported as complete or referenced by the project.
- After possible external replacement with missing acknowledgement: OutcomeUnknown; inspect the same staged/destination/operation identity and reconcile it once.
- If the live document advances from generation N to N+1 while N is saved: N's receipt cannot mark N+1 clean.

**Independent progress:** recording and unrelated runtime work may continue without waiting for serialization. A serializer cannot hold a coordinator serialization resource while waiting for file I/O or a reader.

### 5.3 Device reconfiguration / render successor — Class C, evidence-gated edges

**Prerequisite graph**

`GlobalReservation ⇒ DeviceCandidatePreparation`
`GlobalReservation ⇒ CallbackAnchor/PayloadPreparation`
`GlobalReservation ⇒ RenderCandidatePreparation`
`DeviceCommitReceipt ⇒ AnyRenderActivationThatDependsOnTheNewDevice`
`CallbackAdmission/PlatformFence/InvocationReturn + AudioConsumerDrain ⇒ OldCallbackPayloadAndRenderReclamation`

The first three preparations may be independent if the admitted operation declares them so. The exact platform callback no-future-entry and in-flight-return guarantees remain Q-T17 evidence gates. Device preparation success is not callback quiescence and is not render activation.

**Cuts**
- Device candidate failure before commit: old device/render authority remains; candidate is safely disposed after exact cleanup.
- Device commit succeeds but dependent render candidate is not activatable: retain the committed device participant and block dependent render activation; use only a declared recovery path or quarantine.
- Old callback fence is unknown: keep its anchor/payload and old render dependencies charged; do not infer quiescence from stop/destroy return or timeout.
- A late callback is rejected before payload dereference only if the local admission/seal contract proves that check; platform no-future-entry remains separate.

**Independent progress:** non-dependent preparation and safe old-generation drains may proceed. No callback waits for the transaction or coordinator.

### 5.4 MIDI endpoint reconnect / queue-set transition — Class C, evidence-gated edges

**Prerequisite graph**

`GlobalReservation ⇒ EndpointCandidateAndQueueSetPreparation ⇒ RoutingAuthorityGateCommit`
`OldProducerNoFutureEntry + InFlightProducerReturn + OldConsumerDisposition ⇒ OldQueueSetReclamation`

Endpoint identity, ProducerEpoch, QueueSetGeneration and consumer progress remain separate. DEC-039 clock authority and loss semantics remain unchanged.

**Cuts**
- Endpoint preparation succeeds but queue-set preparation/admission fails: do not route new events through the candidate; old topology remains authoritative where its platform source is still valid.
- Routing gate commits but old producer callbacks remain in flight: successor routing may use only its exact queue generation; old queue/anchor stays retained.
- Old consumer backlog remains: do not reuse or retag the old queue.
- Endpoint disconnect or missing callback fence: quarantine the exact old producer/queue closure; no silent event migration.

**Independent progress:** already admitted events may be consumed under their original queue generation. New producer activation waits for the exact successor admission gate.

### 5.5 Recording finalization / page publication — Class C within recording ownership

**Prerequisite graph**

`WriterAdmissionSeal ⇒ WriterSideEffectClosure ⇒ FinalCommittedFrameWatermark ⇒ Page/RangePublicationReceipt ⇒ ReaderLeaseAcquisitionAgainstPublishedGeneration ⇒ CompletionAndReconciliation`

The writer fence, committed-frame watermark, page publication and reader lease are separate facts. A reader cannot observe a range merely because a writer reports completion.

**Cuts**
- Writer termination without side-effect closure: no final watermark and no disposal.
- Watermark committed but publication receipt missing: keep the range private/retained; no Save/Freeze/export claim may include it.
- Publication succeeds but reader acquisition races: serialize the exact page-generation/lease transition; do not expose an unleased range.
- Reader release is delayed: pinned page and lease records remain charged independently.

**Independent progress:** the next recording generation may proceed only with its own pre-reserved writable and completion capacity; this document does not select a recording-overlap policy beyond existing product contracts.

### 5.6 Global Freeze — Class B, owner-gated mixed-result policy

**Prerequisite graph**

`RootReservation ⇒ FourExactLayerSnapshotPreparations ⇒ FourParticipantReceipts ⇒ OneLogicalGlobalFreezeBoundary`

DEC-042 requires the four layers to apply Global Freeze at one logical boundary. AC-AUD-028 remains unresolved on mixed preparation results.

**Cut:** if one or more participant preparations fail or become OutcomeUnknown, retain the exact four participant outcomes and all source leases/candidates. Do not publish a successful subset, and do not silently select all-or-nothing abort semantics as a product policy. The aggregate remains unresolved/blocked pending the owner decision and exact recovery evidence.

No implementation may translate this open policy into a default subset, retry-until-success or hidden fallback.

### 5.7 Shutdown — accepted-set and close-scope dependency

**Prerequisite graph**

`StopNewRootAdmission ⇒ SnapshotAcceptedTransactionAndParticipantSet ⇒ ValidateManifestAndLedgerRevision ⇒ AtomicValidateAndSeal ⇒ CloseScopeDrainOfWorkers/Callbacks/Readers/Recording/Freeze/Persistence/Retirement/Disposal ⇒ FinalLedgerReconciliation`

The pre-seal manifest must include every admitted transaction and participant identity, including partial and OutcomeUnknown states. The post-seal close-scope work uses previously reserved capacity.

**Cuts**
- Accepted-set or ledger revision changes before seal: withhold seal and revalidate the same snapshot; do not omit or rebind an entry.
- A callback/worker/reader/transaction remains unresolved: keep its exact obligation and capacity; no CleanShutdownEligible.
- Process-exit behavior with an externally reachable unresolved callback anchor remains open; this graph does not authorize unsafe exit or an invented timeout.

**Independent progress:** safe drains can proceed in parallel only where the shutdown DAG and wait-for audit show no shared held-resource cycle.

### 5.8 Persistent ownership transfer — durable handoff

**Prerequisite graph**

`PrepareTransfer(ResourceID/Generation, TransferID) ⇒ ValidateDestinationAndLedgerRevision ⇒ CommitPersistentOwner ⇒ Acknowledge/ReconcileSameTransferID ⇒ RootLocalReplayCompaction`

**Cut:** if acknowledgement is lost after possible commit, keep the same TransferID and ResourceID charged in the conservative ownership state. Root-local replay records cannot be compacted until the destination owner and exact charge are reconciled. A second transfer identity is not a retry.

## 6. Failure-cut matrix

| Operation | Earliest cut that blocks visibility | Post-visibility/ambiguous cut | Must remain retained | Permitted recovery class |
|---|---|---|---|---|
| Restore | Candidate decode/validation or exact commit validation | Runtime publication acknowledgement unknown | Source/current runtime, candidate and exact readers until disposition | Same-ID reconcile; otherwise candidate disposal/quarantine |
| Save | Snapshot/lease/serialization/verification before replacement | External replacement acknowledgement unknown | Snapshot readers, staged candidate, destination identity and dirty-generation evidence | Same-ID verify/reconcile |
| Device/render | Required device/callback/render prerequisite not prepared | Device participant committed but dependent render or callback state unresolved | Old/new device, anchor, payload and render resources as applicable | Declared forward recovery or affected-closure quarantine |
| MIDI reconnect | Endpoint/queue candidate or routing gate not ready | Successor routing committed while old producer/consumer remains unresolved | Old queue/anchor and successor queue under separate generations | Same-ID reconcile; no event retagging |
| Recording finalize | Writer/side-effect closure or final watermark absent | Publication/reader acknowledgement unknown | Writer destination, page generation, completion and leases | Exact completion reconciliation or quarantine |
| Global Freeze | Any required participant is not authoritatively prepared | Mixed/unknown participant result at logical boundary | All exact participant/source/candidate identities | Owner decision + same-ID evidence; no inferred policy |
| Shutdown | Manifest/ledger snapshot fails validate-and-seal | Post-seal close obligation remains unknown | Exact accepted set and close-scope reservations | Continue safe independent drains; no clean status |
| Persistent transfer | Destination/ledger validation fails | Transfer commit acknowledgement unknown | ResourceID, TransferID, bytes and both ownership records as required | Same-ID transfer reconciliation |

## 7. Failure-closure and recovery rules

1. **Block the dependency closure, not the whole application by default.** A failed node blocks all required descendants in its admitted DAG. Unrelated components may continue only when their ownership and capacity dependencies are proven disjoint.
2. **Preserve committed authority.** After a Class C commit, keep that participant's receipt and generation authoritative. Do not roll it back by editing its receipt or relabeling the aggregate.
3. **Compensate as a new operation.** Compensation requires a new canonical operation identity, linked to the original transaction, and its own admission, completion, reconciliation and release path. It is not presumed available.
4. **Forward recovery must be declared.** A recovery edge must name its prerequisite receipts, target generations, reservation provenance and terminal oracle before the original transaction crosses the irreversible boundary.
5. **Quarantine is a valid safe terminal disposition for the affected closure.** It preserves identity and charges; it is not a successful product outcome or permission to discard state.
6. **OutcomeUnknown is not a failure cut that permits cleanup.** It is an evidence cut: retain resources and query/reconcile the same identity.
7. **No dependent activation from telemetry.** Status messages and diagnostics may expose progress but cannot authorize commit, release or clean shutdown without the owning receipt/fence.
8. **No timeout-based cut closure.** Timeouts may trigger reporting or a separately approved recovery attempt; they do not prove callback return, worker termination, writer fencing, reader quiescence or durable replacement.
9. **No cross-domain charge theft.** Quarantined or unresolved capacity cannot be borrowed by an unrelated transaction merely because its owner is no longer making progress.
10. **Do not collapse failure and deadlock analysis.** A failed dependency may be safely blocked with no wait edge; a wait-for cycle requires a separate actor/held-resource proof.

## 8. Reservation, memory and threading consequences

- Before admission, reserve the feasible union of participant candidates, predecessor coexistence, readers/leases, callback anchors/payloads, producer queues, worker attempts, terminal results, reconciliation, abort/disposal and any declared recovery/compensation path.
- The Resource Coordinator remains the sole shared ledger authority. Participant owners retain semantic commit and local release authority.
- A failure cut does not release bytes or slots. Each resource remains charged until its own exact WriterFenced, ProducerQuiescent, CallbackQuiescent, AudioConsumerDrained, ReaderQuiescent, ResultConsumed/Reconciled and DisposalComplete predicates hold, as applicable.
- Quarantine records and their retained payloads are part of the admitted capacity vector. If failure-retention capacity cannot be reserved, reject before the first side effect.
- No candidate may allocate an unbounded recovery record after failure. The post-cut path must use pre-reserved bounded destinations or remain safely retained.
- The coordinator does not hold its serialization resource while waiting for a participant, worker, reader, callback, file operation or platform API.
- Real-time callbacks only observe pre-published bounded state and perform local bounded admission/generation checks. They do not traverse this graph, block, allocate, free, log, reconcile or compensate.
- A structurally acyclic prerequisite graph is not a liveness proof. Finite maxima, executor scheduling, callback no-future-entry/in-flight-return guarantees and independent completion-consumer progress remain evidence requirements.

## 9. Planned deterministic verification oracles — not executed

The following fixtures are planned design oracles only. They add no formal acceptance IDs and do not authorize Phase 5 execution.

| Fixture | Requirement / decision linkage | Stimulus | Required observable / oracle |
|---|---|---|---|
| RES-CUT-01 | IF-01/03/11; GS-NFR-005/008 | Participant/dependency set changes after admission | Reject graph mutation; immutable transaction envelope and original reservation remain authoritative |
| RES-CUT-02 | DEC-025; GS-PRS-001…009; Q-T15 | Restore decode/migration child fails before candidate validation | Current runtime/source remains authoritative; exact child/reader/candidate obligations are retained or safely disposed |
| RES-CUT-03 | IF-03/05/07/11; GS-ARC-006/007 | Restore candidate validates but commit sees stale runtime/ledger revision | Reject before publication; no partial ledger mutation; predecessor remains authoritative |
| RES-CUT-04 | DEC-025/042; Q-T15 | Save staging or verification fails before external replacement | Previous destination/project references remain authoritative; candidate cleanup waits for exact writer/reader evidence |
| RES-CUT-05 | DEC-025; Q-T15; GS-NFR-005/008 | External Save replacement may have committed but acknowledgement is lost | OutcomeUnknown; same save/transaction identity is inspected and reconciled exactly once |
| RES-CUT-06 | Q-T17; IF-05/07/11 | Device candidate commits while dependent render/callback participant fails | Preserve committed participant; block dependent activation; retain old/new resources; no fictional rollback |
| RES-CUT-07 | Q-T17; GS-ARC-006/007 | Device stop/destroy returns but no authoritative no-future-entry/in-flight-return proof exists | Old anchor/payload/render resources remain charged or quarantined; no reuse |
| RES-CUT-08 | DEC-039; GS-MID-001…008; IF-09 | MIDI endpoint is available but successor queue-set admission fails | No successor routing/activation; no event retagging; old topology remains under exact identity |
| RES-CUT-09 | GS-MID-001…008; Q-T17 | Successor queue-set commits while old producer callback is still in flight | Old queue/anchor remains retained; successor events use only successor generation |
| RES-CUT-10 | DEC-025/042; GS-SMG-001…021 | Recording finalization races writer closure, watermark, page publication and reader acquisition | No uncommitted frame exposed; each fence/receipt is separately observed; exact lease/page generation is retained |
| RES-CUT-11 | DEC-042; AC-AUD-028; GS-SMG-021 | Global Freeze has mixed or OutcomeUnknown participant preparations | No subset activation and no inferred all-or-nothing policy; four identities and reservations remain visible |
| RES-CUT-12 | IF-03/05/06/07/09/11 | Class C prerequisite commits and a required dependent participant fails | Dependency closure stays blocked; committed participant remains authoritative; aggregate is Partial/Recovering or Quarantined |
| RES-CUT-13 | IF-01/03/11; GS-NFR-005/008 | Failure requires compensation but no compensation reservation/receipt destination was admitted | No compensation side effect begins; affected closure remains retained/quarantined |
| RES-CUT-14 | IF-01/03/11; GS-NFR-005/008 | Delayed participant receipt arrives after its expected generation/revision is superseded | Reject stale mutation; reconcile only exact original identity where permitted |
| RES-CUT-15 | IF-01/03/11; GS-NFR-005/008 | Recovery retry follows OutcomeUnknown | Same TransactionID/ParticipantID/external identity; no duplicate side effect or ledger charge |
| RES-CUT-16 | Q-T07; GS-NFR-001/005/008 | Quarantine/failure-retention capacity is exhausted at admission | Reject before side effect; existing quarantined obligations are not overwritten or borrowed |
| RES-CUT-17 | GS-PRS-001…009; IF-03/11/12; Q-T17 | Shutdown begins with partial transaction and unresolved callback fence | Exact participants appear in manifest; seal/clean status withheld; safe independent drains may continue |
| RES-CUT-18 | DEC-025/042; IF-03/11/12 | Persistent transfer acknowledgement is lost while root close/compaction begins | Same TransferID/ResourceID reconciles; no root-local compaction, double charge or ownership gap |

**Shared oracle:** immutable transaction class/participant/dependency set; edge type and authority; exact owner/generation/domain revision; commit receipts; reservation/ledger provenance and revision; participant state vector; failed-node descendant closure; old/new byte and non-byte occupancy; callback/worker/writer/producer/reader/consumer evidence; OutcomeUnknown/quarantine state; same-identity recovery; and exact release predicate.

## 10. Traceability and open evidence

| Requirement / decision family | Dependency/failure-cut obligation | Planned fixtures |
|---|---|---|
| DEC-025; GS-PRS-001…009; Q-T15 | Save/Restore/Collect retain complete payload, source/runtime authority and same-identity external commit reconciliation | RES-CUT-02…05/18 |
| DEC-042; AC-AUD-028; GS-SMG-001…021 | Four-layer Freeze retains one logical boundary and all participant identities; mixed-result policy remains owner-gated | RES-CUT-10/11 |
| GS-ARC-006/007; Q-T17 | Device/render/callback dependency and fence cuts retain old generations until exact platform and consumer evidence | RES-CUT-06/07/17 |
| DEC-039; GS-MID-001…008 | MIDI endpoint/producer/queue/consumer transitions preserve exact generations and do not retag old events | RES-CUT-08/09 |
| GS-SMG-001…021; GS-NFR-001/005/008 | Recording watermark, page/reader lifetime, bounded completion and quarantine capacity survive partial failure | RES-CUT-10/12/13/16 |
| GS-PRS-001…009; IF-03/11/12 | Shutdown manifest includes exact transaction/participant identities and blocks false clean status | RES-CUT-17/18 |
| DEC-004/026/043 | AU/VST3 remain approved product formats; active architecture and this graph remain Standalone-only | No host fixture added |

Open evidence remains Q-T01/Q-T03 framework, licensing, macOS target and executor; Q-T07 finite CPU/memory/concurrency maxima and failure-retention capacity; Q-T15 container/migration/filesystem durability; Q-T16 decoder-private workspace; Q-T17 platform callback no-future-entry and in-flight-return evidence; AC-AUD-028 Global Freeze mixed-result policy; multiple-open-document policy; scheduler fairness; and process-exit behavior with an externally reachable unresolved callback anchor.

## 11. Explicit non-decisions and scope guardrails

This analysis does not select a transaction manager, DAG executor, compensation algorithm, forward-recovery policy for any particular product operation, device fallback, MIDI fallback, process-exit policy, API/ABI, lock order, scheduler, numeric capacity, timeout or retry limit. It does not prove deadlock freedom, scheduler fairness, bounded completion time, platform callback quiescence, filesystem durability or finite process memory.

No product requirement or decision is added, changed or superseded. DEC-025/028/039/040/042/043 remain authoritative; AC-AUD-028 and multiple-open-document policy remain owner-gated. The documentary readiness snapshot remains 7/66 and R1 acceptance/release-gate traceability remains 124/124. No readiness gate is closed.

No source code, DSP, Plugin Shell, UI, AU/VST3 host research/implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or PR merge is authorized or performed.

## 12. Per-operation reachability and incremental recovery-vector refinement — 2026-11-30

Normative companion: [Per-Operation Failure-Cut Reachability and Incremental Recovery-Vector Audit](PHASE3_PER_OPERATION_FAILURE_CUT_REACHABILITY_AND_INCREMENTAL_RECOVERY_VECTOR_AUDIT.md).

The operation/cut matrix refines §5–§8 without changing the existing prerequisite DAGs or transaction classes. It makes explicit that:

- Restore's Class A contract has no distinct partial-activation cut; Save's Class D FC-3 depends on the unselected Q-T15 durable commit protocol.
- Device/render, MIDI and recording partial states are reachable Class C states; committed participants remain authoritative and dependent activation is blocked.
- Global Freeze's mixed preparation remains owner-gated by AC-AUD-028. Shutdown's partial drains are close-scope progress, not product activation.
- Persistent transfer may expose a conditional destination-commit/source-reconciliation split; one ResourceID remains one byte charge while metadata identities may coexist.
- FC-6 is a cross-operation cut when shutdown overlaps an accepted operation. The manifest references existing reservations and adds only incremental close-scope records.

RES-OPFC-01…18 are planned only. No transaction class, product policy, recovery algorithm, numeric capacity, executor or liveness claim is changed.
