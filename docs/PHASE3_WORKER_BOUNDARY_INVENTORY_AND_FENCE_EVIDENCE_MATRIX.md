# Phase 3 Worker Boundary Inventory and Fence Evidence Matrix

**Version:** 0.1 — Standalone worker-domain inventory and fence evidence refinement (2026-11-29)  
**Status:** Conditional architecture contract and evidence register; no executor, callback API, synchronization primitive, worker count or numeric capacity is approved.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 host callbacks, plugin workers and host-specific callback evidence remain deferred.  
**Authority:** DEC-020/025/028/039/040/042/043; GS-ARC-006/007; GS-MID-001…008; GS-PRS-001…009; GS-SMG-001…021; GS-NFR-001/005/008; IF-01/03/05/06/07/09/11.  
**Related contracts:** Replay Namespace Capacity and Worker Termination Proof; Threading and Ownership; Resource Coordinator; Standalone Device/App Lifecycle; Standalone MIDI Lifecycle; State I/O Scheduling; Sample and State Lifecycle.

## 1. Finding and purpose

The existing worker-termination proof defines the independent barriers required for one asynchronous attempt. The remaining gap is inventory completeness: every Standalone path that can dispatch work, retain a source, create a candidate, publish a result, register a callback or dispose an object must be mapped to the same boundary contract.

This matrix distinguishes five different kinds of activity:

1. **Non-RT worker task:** executes bounded or chunked preparation, analysis, copy, serialization, configuration or disposal work.
2. **Callback producer:** a platform MIDI/device callback that emits into preallocated storage. It is not automatically a worker and must not be made to wait for worker completion.
3. **Audio/render callback:** the real-time consumer/owner of active runtime state. It is not a worker and never joins, drains, cancels or reconciles workers.
4. **Serialized coordinator/service:** owns admission, generation, dispatch and result reconciliation. It may use an existing non-RT service context; this document does not require a dedicated thread.
5. **Reader/lease holder:** an independent operation reading immutable assets, recording pages, Freeze snapshots or state staging. A reader may be a worker, but reader quiescence is a separate lifetime fact.

A finite worker count alone is not a complete safety proof. The design must also bound queued jobs, executing attempts, completion destinations, source readers, callback producer streams, consumer quiescence, retirement records and persistent disposal obligations.

## 2. Normative boundary record

Every asynchronous attempt must be represented before dispatch by a non-RT-owned boundary record. This is a proposed logical record, not a public ABI or prescribed in-memory layout.

| Field | Required meaning |
|---|---|
| Root identity | Root transaction ID and non-reused root generation |
| Operation identity | Producer slot/epoch, monotonic sequence, operation kind and payload digest |
| Attempt identity | Unique attempt ID and worker/executor slot generation |
| Domain owner | One named lifecycle owner responsible for the operation's side effects and terminal status |
| Execution class | Non-RT worker, callback producer, audio callback, coordinator or reader; do not label all asynchronous activity “worker” |
| Inputs | Immutable source/allocation/page generations and exact reader leases held |
| Side-effect scope | Candidate allocations, file/staging outputs, decoder handles and other resources the attempt may create or mutate |
| Admission | Root-inherited reservation and single-use permits for each materialization |
| Completion destination | Pre-reserved destination ID and non-reused destination generation |
| Cancellation | Request flag only; never a termination/fence fact |
| Barrier evidence | Per-attempt observations and their evidence source for execution closure, side-effect closure, writer fencing, result reconciliation, retry closure and reader quiescence |
| Ownership disposition | Candidate disposed, resource transferred to a persistent owner, or still retained/quarantined |

A worker cannot create a new attempt identity, permit, allocation record or completion destination after an ambiguous acknowledgement. A child task inherits its root reservation; it may receive a disjoint sub-allocation permit, but it cannot open a second spendable budget for the same physical payload.

## 3. Standalone worker and callback inventory

The table is the minimum inventory derived from the current lifecycle specifications. It does not assert that each row requires a dedicated thread or a distinct executor.

| Domain / operation | Producer and execution boundary | Reads and side effects | Required closure/fence evidence | Failure and ownership rule |
|---|---|---|---|---|
| Sample load / decode | Asset service or UI request; non-RT loader/decode attempt | Reads external file; creates decoded sample, guard regions, metadata and decoder workspace | Exact attempt execution ends; decoder/file handles and side-effect scope close; terminal result is published and its destination is fenced; any partial allocation is disposed or transferred | Previous active sample remains authoritative. Partial output remains charged until disposed. Q-T16 decoder-private workspace is unknown until bounded by selected API evidence. |
| Optional sample analysis | Loader/asset owner dispatches separate cancellable analysis attempts | Reads immutable sample data; creates waveform/onset/centroid/zero-crossing products | Source read lease remains until analysis reader quiesces; analysis writer is fenced; result is consumed or stale result rejected | Analysis must not hold the audio publication slot. Cancellation does not release the source lease while a scan can still read. |
| Project open / restore / migration | Document service owns one root; parse, migration, asset resolution, decode, graph and render preparation are child attempts | Reads project container and external assets; creates candidate document/runtime, decoded payloads and staging | Every child attempt has its own execution/side-effect/result/fence evidence. Root publication is separate. Candidate readers quiesce and failed candidate resources are disposed before reservation release | Old document/runtime remains authoritative until complete validation and safe-point publication. Multiple-open-document behavior remains owner-open; no concurrency is inferred. |
| Save / autosave / recovery / export | State-I/O owner creates a root or bounded child operation; capture, copy, serializer and file-commit phases are separately accounted where independently active | Reads immutable snapshots and leased recording/Freeze pages; writes staging or a temporary output file | Each reader is quiescent before its lease release. Serializer/file writer closes its handles and cannot write again. Result is reconciled. Persistence commit (verify/replace or output completion) is distinct from worker completion | Cancellation retains leases until readers stop and staging is disposed. Failed save preserves active recording and prior valid project. A serializer result is not a file commit. |
| Freeze / recording snapshot copy | Freeze/recording coordinator owns the root; each independent copy reader is separately registered | Reads exact source generation/frame range under a retention lease; writes immutable snapshot staging | Each reader proves quiescence and destination-writer fencing; all per-layer outcomes are reconciled before the approved transaction publication rule is applied | Recording continues in separately admitted writable capacity. AC-AUD-028 remains owner-gated; this matrix does not choose all-or-nothing versus successful-subset Global Freeze behavior. |
| Audio-device/render configuration preparation | Device coordinator dispatches a non-RT render-configuration builder | Creates candidate immutable configuration, preallocated scratch and device-facing resources | Builder attempt terminates and result is consumed; separately, the old audio callback generation must be proven quiescent before old configuration storage is reclaimed | Candidate failure leaves old configuration authoritative where still valid, or the documented stopped/unavailable state. Builder termination does not prove old callback quiescence. Q-T17 and platform API evidence remain open. |
| MIDI endpoint / queue-set preparation | MIDI device service performs enumeration/connect/reconnect and prepares a candidate queue set off callback | Reads endpoint metadata; creates parser state, bounded queue slots and connection-generation records | Control-plane task is fenced; separately, old platform callbacks must be quiescent and the audio consumer must have relinquished old queue records before queue storage is reclaimed | MIDI callbacks are producer streams, not worker tasks. Unregister/stop return is insufficient unless the selected API proves no callback is in flight. No callback allocates, waits or drains. |
| Retirement / disposal collector | Resource Coordinator or lifecycle owner dispatches a non-RT collector operation after retirement eligibility | Reads retired allocation identities and disposal obligations; destroys candidate/retired objects and returns accounting outcomes | All readers/callback consumers are quiescent; destructor and any represented cleanup side effects finish; completion writer is fenced; disposal result is consumed | No final destruction on RT. A destructor that schedules deferred work creates a new bounded child obligation or transfers ownership; it cannot be treated as disposed merely because the destructor returned. |
| Application close / shutdown orchestration | Application coordinator on a non-RT lifecycle path; not a render worker | Stops new admission/dispatch, seals generations, requests cancellation/stop, coordinates save/recovery and retirement | All relevant child attempts are reconciled or explicitly transferred to a bounded persistent owner; audio and platform callback sources are stopped/quiescent before their storage is reclaimed | Process exit is not proof of save success or worker termination. The UI/audio callback must not perform joins or large cleanup. |

### 3.1 Activities that are not worker tasks

- The audio render callback is a real-time consumer and runtime owner.
- MIDI/device callbacks are callback producers. Their callback concurrency and unregister/quiescence guarantees are API-specific.
- The Resource Coordinator is a serialized non-RT authority; a dedicated thread is not selected.
- A reader lease is a lifetime obligation, not an executor identity.
- The retirement collector is a non-RT disposal task, even when it is scheduled by an existing housekeeping service.
- Optional parallel RT rendering remains disabled for initial R1 unless separately justified under Q-T08; it is outside this worker inventory.

## 4. Barrier evidence matrix

The following barriers are independent. A domain may require only a subset, but the owner must state which ones apply and why.

| Barrier | Evidence required | Insufficient by itself |
|---|---|---|
| ExecutionTerminated | Exact task/worker identity can no longer execute the attempt or a deferred continuation; selected executor provides a documented join/termination or equivalent | Cancellation request, timeout, task removed from a queue, worker-pool idle snapshot |
| SideEffectScopeClosed | No later allocation, mutation, publication, file write or unrepresented side effect can arise from the attempt | Function returned if deferred callbacks/continuations remain possible |
| TerminalOutcomePublished | One authoritative immutable outcome is visible in the pre-reserved destination after its side-effect scope closes | A log message, UI status or partial progress update |
| WriterFenced | No actor from the exact attempt/generation can write to the completion destination again | Result visible, result consumed, queue empty, epoch increment, cancellation acknowledgement |
| ResultConsumed | Coordinator consumed and reconciled the authoritative outcome exactly once | Producer acknowledgement or task termination |
| ProducerRetryClosed | Producer cannot retry an older operation identity, or its epoch is sealed and fenced | Wall-clock TTL, UI dismissal, process-local sequence reset |
| SourceReaderQuiescent | Every reader of the exact source/page/allocation generation has relinquished its lease or handle | Commit watermark, cancellation flag, serializer phase change |
| CallbackProducerQuiescent | Selected platform API or adapter serialization contract proves no callback from the retired source generation is executing or can begin | Unregister request alone, endpoint disappearance, callback silence |
| AudioConsumerQuiescent | Selected audio lifecycle contract proves no render callback can access the retired configuration/queue generation | Candidate builder completion or device-selection UI change |
| DisposalComplete | Owned payload and all represented cleanup are disposed; final completion is published, fenced and consumed | Retirement request, destructor entry, pointer swap, accounting estimate |

A fence must identify the exact attempt, producer epoch, destination generation or callback source being closed. A global “executor stopped” observation is acceptable only if its documented semantics cover all accepted work and deferred callbacks for the relevant epoch. A broad pool-idle observation is not sufficient.

## 5. Cross-domain close and reclamation protocol

The proposed non-RT close protocol is:

1. **Close admission:** stop accepting new child operations for the root generation and seal its dispatch window.
2. **Stop producers:** request cancellation/stop for queued or active work and prevent new callback registrations for the retiring source generation. Cancellation remains only a request.
3. **Establish task barriers:** obtain execution termination and side-effect closure for each attempt; publish one terminal outcome or retain OutcomeUnknown.
4. **Fence and reconcile:** establish the exact completion-writer fence, consume/reconcile the result once, and close producer retry capability before replay compaction.
5. **Transfer survivors:** transfer live allocation/disposal identities to a bounded persistent owner before root-local records are compacted. Keep physical bytes and persistent disposal records charged.
6. **Quiesce readers and callbacks:** wait on a non-RT coordinator/service path for source readers, MIDI/device producers and audio consumers to relinquish the exact generations they reference.
7. **Dispose:** dispatch non-RT retirement/disposal only after all applicable readers and callback consumers are quiescent.
8. **Release accounting:** consume the disposal completion, release allocation/retirement/lease records exactly once, and compact root replay only after retry closure and no stale writer can address reused storage.

The protocol is not a requirement to block the UI thread. It is a requirement that the lifecycle owner keep the operation pending until its evidence obligations are met. Audio render and MIDI/device callbacks never join, drain, wait, cancel, fence, reconcile or dispose.

## 6. Capacity and admission implications

Existing symbols remain canonical:

- A_d: admitted root transactions.
- J_d: admitted queued/dispatched job records through safe job closure.
- X_d: simultaneously executing attempts.
- Cw_d: completion destinations retained until writer fencing and result reconciliation.
- Existing replay, permit, allocation, reader-lease, producer-queue and retirement capacities remain separate dimensions.

For every domain d, dispatch must be rejected/deferred before side effects if its job, execution, permit/allocation, replay, completion or required reader capacity cannot be reserved. Callback producer activation has its own pre-registration queue-set reservation and producer-stream maximum; it is not charged as a worker merely to make the model appear finite.

Do not collapse J_d, X_d and Cw_d. Do not count a MIDI endpoint as one producer stream without API serialization evidence. Do not count a render-configuration builder's completion as proof that the old audio callback is quiescent. Do not count a reader's cancellation as lease release.

No numeric maxima, worker pool, task API, callback API, queue primitive, timeout, lock/atomic primitive or memory budget is selected here. Q-T16 decoder-private workspace, Q-T17 device callback guarantees, MIDI API callback concurrency, save/restore job maxima and persistent disposal capacity remain evidence gates.

## 7. Planned validation fixtures

These are design fixtures only. They are not formal AC IDs, executed tests or authorization to begin Phase 5.

| Fixture | Scenario | Required observable/assertion | Requirement linkage |
|---|---|---|---|
| RES-FENCE-01 | Inventory completeness audit | Every asynchronous dispatch/callback activation/reader registration has a named owner, root/epoch, capacity reservation, destination and applicable fence evidence | GS-NFR-001/005/008 |
| RES-FENCE-02 | Child decode/analysis under one restore root | Child work inherits the root envelope; no duplicate headroom charge; each attempt has independent completion and reader records | GS-PRS-001…009; GS-SMG-001…021 |
| RES-FENCE-03 | Cancel sample decode after partial materialization | Partial bytes remain charged until decoder scope closes and the non-RT owner disposes them; active sample remains unchanged | GS-SMG-001…006; GS-NFR-001/008 |
| RES-FENCE-04 | Cancel optional analysis while reading a sample | Source lease remains until reader quiescence; stale analysis result cannot occupy the sample publication slot | GS-SMG-001…006; GS-NFR-005/008 |
| RES-FENCE-05 | Close restore root with queued/running child attempts | No root compaction or candidate release before child termination, writer fencing, result reconciliation and disposal/transfer | GS-PRS-001…009; GS-NFR-005/008 |
| RES-FENCE-06 | Cancel save while serializer/copy reader is active | Snapshot leases and staging remain charged until all readers stop; no false save success or active-recording mutation | DEC-025; GS-PRS-001…009 |
| RES-FENCE-07 | Freeze and export use the same source generation concurrently | Each reader owns its lease; one reader's completion/cancel cannot release the other's lease | DEC-020/042; GS-SMG-001…021 |
| RES-FENCE-08 | Configuration builder finishes while an old render callback remains in flight | Candidate result may be reconciled, but old configuration bytes remain charged until audio-consumer quiescence | GS-ARC-006/007; GS-NFR-001/008 |
| RES-FENCE-09 | MIDI endpoint unregisters while an old callback is in flight | Old queue generation remains charged until callback-producer quiescence and audio-consumer drain; no callback wait or free | GS-MID-001…008; GS-NFR-001/008 |
| RES-FENCE-10 | Retirement destructor schedules deferred cleanup | Disposal is not complete until the nested obligation is represented, fenced and consumed, or ownership is explicitly transferred | GS-SMG-001…021; GS-NFR-001/005/008 |
| RES-FENCE-11 | Application shutdown with an unresolved worker or pending save | No implicit success or premature release; recovery evidence and bounded ownership remain intact | GS-PRS-001…009; GS-NFR-001/008 |
| RES-FENCE-12 | Job/completion/reader/producer capacity saturation | Reject before dispatch, lease registration or callback activation; no fallback allocation, overwrite or RT wait | GS-NFR-001/005/008 |
| RES-FENCE-13 | Stale completion arrives after root close and persistent transfer | Reject before current-ledger mutation; old destination/ownership is retained until its exact fence and reconciliation | GS-NFR-005/008; GS-SMG-001…021 |

No fixture was executed. No benchmark, hardware test, process-memory measurement or Phase 5 run was performed.

## 8. Open evidence and governance boundaries

- Exact task executor semantics, task identity, deferred-continuation behavior and join/drain guarantees remain OPEN.
- Audio-device API stop/reconfigure callback-quiescence semantics remain OPEN under Q-T17 and the framework/macOS target gates.
- MIDI endpoint callback serialization, unregister and in-flight callback semantics remain OPEN until the Standalone MIDI API is selected.
- AudioToolbox/private decoder workspace and any internal asynchronous activity remain OPEN under Q-T16.
- State-I/O job multiplicity, reader multiplicity, persistence durability and output-file commit guarantees remain OPEN under Q-T15.
- Worker, producer, reader, callback, completion and persistent-disposal maxima remain OPEN. Four layers, four Global Freeze participants and five recording targets are not concurrency caps.
- AC-AUD-028 remains an owner decision for mixed-result Global Freeze preparation. This matrix does not choose all-or-nothing or successful-subset publication.
- Multiple-open-document policy remains owner-gated.
- DEC-025/028/039/040/042/043 are preserved. No product behavior, framework, API, worker model or numeric capacity is approved by this audit.

## 9. Phase 3 disposition

This inventory closes a documentation gap between the generic worker-fence proof and the concrete Standalone lifecycle domains. It strengthens SG-01/02/05/06/07/10 and IF-03/05/06/07/09/11, but closes no readiness gate. The documentary 7/66 snapshot and 124/124 R1 acceptance/release-gate traceability count remain unchanged.

No source code, DSP, Plugin Shell, UI, AU/VST3 host work, benchmark, hardware test, process-memory measurement, Phase 5 execution or PR merge is included or authorized.

## 10. API-evidence crosswalk for executor and callback quiescence — 2026-11-29

The exact API-evidence classification and close-and-drain ordering are maintained in [PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md](PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md).

- OperationQueue cancellation is cooperative; accepted work and completion delivery remain owned until terminal drain. Detached/nested work must be represented as child obligations.
- Core Audio IOProc stop/destroy, Core MIDI source disconnect/port dispose, property-listener removal and AudioConverter disposal are not presumed to drain an invocation already in flight.
- Callback entry closure and return are distinct from audio-consumer queue drain and source-reader lease release.
- A callback generation is not reclaimable merely because its generation is stale. The callback context must remain valid until no new entry is possible and all prior entries have returned.
- Missing/failed API fence evidence retains the old context and its capacity charge; the coordinator rejects/defer replacement off RT.

RES-QUIESCE-01…15 are planned only. No executor/API/primitive or numeric maximum is selected.
## 11. Callback-context reclamation crosswalk — 2026-11-29

The [Callback Context Reclamation Protocol and Test Oracle](PHASE3_CALLBACK_CONTEXT_RECLAMATION_PROTOCOL_AND_TEST_ORACLE.md) refines the callback-facing rows in this inventory.

| Domain | Stable anchor obligation | Payload/queue obligation | Independent release evidence |
|---|---|---|---|
| Audio device / render IOProc | Retain the registered callback anchor until exact no-future-entry and anchor-invocation drain | Retain render/device payload through admitted callback uses and old audio-consumer references | API-specific source fence, admitted-use drain, audio-consumer drain and any reader leases |
| MIDI receive | Retain receive/refCon anchor while a late receive callback remains possible | Retain queue-set/payload until admitted producer use ends and old events are consumed/rejected | API-specific producer fence plus independent audio-consumer drain |
| Property listener | Retain listener block/context anchor through queued or in-flight listener delivery | Retain listener payload until admitted uses and dependent work close | Exact dispatch-queue/listener-generation drain and completion reconciliation |
| AudioConverter input callback | Retain converter callback anchor through active converter/input callback use | Retain converter and supplied buffers through active conversion and reader use | Active-call/input-callback closure, source-reader release and non-RT disposal |

The table does not assert that any reviewed platform unregister/stop/dispose call supplies these fences. Exact API evidence remains OPEN. Worker termination, callback-producer quiescence, anchor drain, payload-use drain, audio-consumer drain and source-reader quiescence remain distinct.

RES-CTX-01…14 are planned only. No API, anchor layout, callback concurrency maximum or capacity is selected.

## 12. Completion producer/consumer and capacity crosswalk — 2026-11-30

The [Per-Domain Completion Producer/Consumer and Capacity Reconciliation Matrix](PHASE3_PER_DOMAIN_COMPLETION_PRODUCER_CONSUMER_AND_CAPACITY_RECONCILIATION_MATRIX.md) composes this worker/callback inventory with the terminal/status/reconciliation taxonomy.

It preserves the distinction between non-RT worker terminal producers, MIDI/device callback event producers, the audio render consumer, domain status owners and the serialized Resource Coordinator. In particular, callback event publication is not a worker terminal outcome; builder/serializer completion is not callback/reader quiescence or durable file commit. The matrix maps each domain to the existing A_d/J_d/X_d/Cw_d, typed outcome, S_max/P_max, R_max, L_max and replay/persistent-owner dimensions without introducing a duplicate pool.

No API, executor, callback maximum, record layout or numeric capacity is selected. All RES-PCC fixtures are planned only.
