# Phase 3 Generation Rollover and Stale-Message Rejection Proof

**Version:** 0.1 — Standalone generation-rollover proof (2026-11-30)  
**Status:** Proposed documentary contract. No generation encoding, sequence width, API/ABI, executor, synchronization primitive, platform fence, numeric capacity or implementation is approved.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 host-specific generations, callback identities and host-state mappings remain deferred.  
**Authority:** DEC-025/028/039/040/042/043; IF-01/03/05/06/07/09/11/12; GS-ARC-006/007; GS-MID-001…008; GS-SMG-001…021; GS-PRS-001…009; GS-NFR-001/005/008.  
**Related contracts:** Cross-Domain Reservation Identity Propagation Audit; Replay Compaction and Generation Fencing Audit; Replay Namespace Capacity and Worker Termination Proof; Callback Context Reclamation Protocol; Shutdown Reservation Manifest and Pre-Seal Gate Contract; Resource Coordinator; Threading and Ownership.

## 1. Finding and objective

The existing Standalone documents define independent generation scopes and require stale-message rejection before current-state or ledger mutation. They also distinguish writer fencing, producer quiescence, consumer drain, reader quiescence, result reconciliation and resource disposal.

The remaining gap is a single rollover proof that composes these rules across the moment a successor generation becomes authoritative. A generation change is not a global fence. It changes the authority for one namespace; it does not prove that work from the prior namespace has stopped, that its messages are harmless, or that its storage can be reused.

This document defines the required ordering and the permitted treatment of late messages. It is deliberately a logical protocol, not an implementation prescription.

The safety objective is:

1. A successor generation is fully reserved and prepared before activation.
2. One explicit linearization point determines which generation is authoritative for new work.
3. Messages from a prior generation cannot mutate successor state.
4. Already accepted old work can still be reconciled against its original identities without being redirected to successor storage.
5. Every independent writer, producer, callback, consumer and reader obligation is fenced or drained under its own identity.
6. Replay, completion and resource storage is not reused until all applicable old-generation obligations are closed.
7. Persistent disposal obligations survive root rollover and root-local compaction.

This is a conditional safety proof. It does not establish finite latency, scheduler fairness, platform callback guarantees, a numeric rollover namespace or process-memory bounds.

## 2. Independent generation namespaces

A generation value is meaningful only with its owner, namespace and object identity. The following scopes are independent and must never be compared as if they were one global counter.

| Namespace | Identity scope | What rollover changes | What rollover does not prove |
|---|---|---|---|
| Root/document | RootID + RootGeneration | Which document/root transaction accepts new child operations | Worker termination, reader release or persistent-resource disposal |
| Producer/replay | ProducerSlot + ProducerEpoch + sequence floor | Which producer incarnation may submit new operations/retries | Callback return, queue drain or worker-writer fencing |
| Worker execution | WorkerSlot + WorkerSlotGeneration + AttemptID | Which attempt owns a reused executor slot | Side-effect closure or completion-destination reuse |
| Completion storage | CompletionDestinationID + DestinationGeneration | Which attempt may write a particular bounded result destination | That the writer is fenced or the result is reconciled |
| Writer capability | AttemptID + WriterGeneration | Which exact attempt retains write authority | That the destination is free merely because a result is visible |
| Resource/page | ResourceID + ResourceGeneration; PageID + PageGeneration | Which allocation/page incarnation is authoritative | That old readers or callbacks no longer reference the prior incarnation |
| Reader | LeaseID + ReaderGeneration and exact source/page generations | Which reader-retention obligation is live | That another reader or source generation is released |
| Runtime/render | RuntimeGeneration + RenderGeneration | Which prepared render graph/pool is active | Device callback quiescence or old voice/grain retirement |
| Device callback | RegistrationID + RegistrationGeneration + stable anchor/payload generation | Which registration may enter the callback payload | No-future-entry or in-flight callback return |
| MIDI topology | QueueSetID + QueueSetGeneration; ProducerSlot + ProducerEpoch | Which queue topology and producer incarnation are current | Old queue consumer drain or callback producer quiescence |
| Shutdown | ShutdownGeneration + ManifestRevision + LedgerRevision | Which accepted-set snapshot is being sealed | That referenced obligations are already released or transferred |

A generation token must be paired with the stable identity it versions. A pointer, address, array index, queue position, endpoint label, filename, slot number or unqualified integer is not a generation-safe identity.

No generation scope may be incremented as a substitute for fencing another scope. Root rollover does not fence a worker; queue-set rollover does not fence a producer callback; render rollover does not drain an audio consumer; payload rollover does not make an externally reachable dispatch anchor reclaimable.

## 3. Rollover state machine

The logical protocol is composed from the following states. The implementation may represent them differently, but it must preserve their ordering and evidence.

| State | Required invariant | Admission / ownership rule |
|---|---|---|
| R0 — Current(g) | Generation g is authoritative for its namespace | New operations may be admitted only against g and its current reservation/ledger revision |
| R1 — SuccessorReserved(g+1) | Successor identity and all required byte/non-byte capacity are reserved | g remains authoritative; no successor side effect is externally visible |
| R2 — SuccessorPrepared(g+1) | Candidate payload, bounded destinations, local claims and required retirement path are complete | g remains authoritative; failed preparation disposes the candidate under its own identity |
| R3 — RolloverCommit | One serialized or domain-specific linearization point validates expected g, successor g+1 and the exact ledger/domain revision | Authority changes once; ordinary new admission to g is sealed for this namespace |
| R4 — SuccessorCurrent(g+1) | New work validates against g+1 | g is stale for new state-changing operations; old accepted obligations remain addressable only by their original identities |
| R5 — OldNamespaceDraining(g) | Each applicable old producer/writer/reader/consumer/callback is independently fenced or drained | Old destinations, queues, pages, anchors and resources remain charged while any obligation is unresolved |
| R6 — OldNamespaceClosed(g) | Retry closure, writer fencing, result consumption/reconciliation and required quiescence predicates are satisfied | Old replay and metadata may be compacted only over a safe contiguous prefix |
| R7 — OldStorageReclaimable(g) | No old identity can write, read, enter, consume or require the storage being reclaimed | Non-RT disposal/reclamation may occur; exact release transitions are applied once |

R3 is the only point that changes authority for new operations in that namespace. Preparation is not activation. A generation increment observed outside the owning commit protocol is not proof of a committed rollover.

If R3 cannot validate the expected predecessor generation or the exact reservation/ledger revision, the commit is rejected and g remains authoritative. A partially prepared successor is retained for safe abort/disposal; it is not published by retrying against a different current generation.

### 3.1 No global generation shortcut

A multi-domain operation may require coordinated generation changes, but it must retain each participant's own namespace and generation. For example, device reconfiguration may coordinate DeviceConfigGeneration, RegistrationGeneration, RenderGeneration and ResourceGeneration. They are validated as a related set at the relevant commit boundary; they are not collapsed into one counter.

Global Freeze similarly retains one root transaction/logical boundary and four distinct layer participant/source identities. Its mixed-result policy remains governed by AC-AUD-028 and is not resolved here.

## 4. Late-message disposition: reject, reconcile or drain

Not every message from an old generation is handled by dropping it. The decisive distinction is whether it attempts a new side effect, reports an already accepted side effect, or closes an old obligation.

| Message class | Old-generation condition | Permitted disposition | Forbidden behavior |
|---|---|---|---|
| New user/domain operation | Root, producer epoch, queue or expected-current generation is retired | Reject before admission, dispatch, publication or ledger mutation | Rebind to the successor generation or mint a replacement replay identity |
| Retry of an accepted operation | Same canonical tuple/digest remains in the retained replay namespace | Return the original authoritative admission/result | Repeat the side effect or create a new attempt/destination |
| Retry below compacted floor / retired producer epoch | Identity is outside the retained namespace | Reject as stale before mutation; preserve the compaction floor/epoch retirement evidence | Interpret it as a new sequence or use wall-clock TTL as proof |
| Late worker completion | Attempt belongs to an old root/operation | Reconcile only against its original pre-reserved CompletionDestinationID/DestinationGeneration if the exact writer capability and destination remain valid | Route to the current destination, mutate successor state, or discard the old obligation solely because the root changed |
| Completion with stale/reused destination generation | Destination no longer names the attempt's original storage | Reject from successor storage; retain/quarantine the old destination and accounting until its writer is fenced and the outcome is reconciled by a valid path | Redirect the writer or overwrite the successor slot |
| Writer-fence notification | AttemptID/WriterGeneration matches an old accepted attempt | Close only that writer capability; preserve the terminal-result and result-consumption obligations independently | Release the destination if ResultConsumed/reconciliation is still absent |
| Reader release | LeaseID/ReaderGeneration and exact source/page generation match an old lease | Idempotently close only that lease; update old-page retention once | Decrement a new page generation or release another reader's lease |
| Callback invocation | Registration/anchor/payload generation is stale | Deny payload admission before payload dereference; an invocation admitted before the seal must finish against the old context | Dereference a successor payload through an old registration |
| MIDI event | ProducerEpoch or QueueSetGeneration is retired | Reject before routing into the successor topology; retain old queue until producer fence and consumer disposition complete | Re-label the event with the new epoch or route it by endpoint name alone |
| Render command / publication result | Expected Runtime/RenderGeneration is no longer current | Reject stale command before swap; reconcile an already accepted command against its original result destination | Apply the command to the successor graph or release the displaced generation on enqueue alone |
| Retirement/disposal completion | ResourceID/ResourceGeneration or DisposalOperationID does not match the retained ticket | Reject the mismatched completion; retain the exact old ticket/resource in quarantine for reconciliation | Release a newer allocation that reuses the same address/slot |
| Shutdown manifest | ShutdownGeneration, ManifestRevision or LedgerRevision changed after validation | Withhold seal and rebuild/revalidate the same accepted-set snapshot at the serialized gate | Rebind a manifest entry to a newer identity or seal from a stale snapshot |

### 4.1 Three classes of old messages

1. **Stale new work:** reject before any side effect.
2. **Late report for accepted work:** accept only into its original generation-bound destination and only to reconcile the original operation; it cannot mutate successor authority.
3. **Old-obligation closure:** accept only when the exact old identity and generation match; it may release only the old record/resource class governed by its predicate.

This distinction prevents two opposite errors: allowing old work to affect new state, and dropping an old completion/fence/release message that is still required to close a previously accepted obligation.

## 5. Independent fences required before reuse

Rollover changes authority, but storage reuse is a later event. The following evidence remains independent.

| Fence / closure fact | Proves | Does not prove |
|---|---|---|
| Admission seal for namespace g | No new ordinary operation is accepted into g | Previously accepted producers/workers have stopped |
| Producer no-future-entry fence | No new callback invocation can begin for that producer/registration | Already admitted callback invocations have returned |
| In-flight callback return / use drain | All pre-seal callback uses have left the protected payload | Audio consumer or source reader has released it |
| Consumer drain/rejection | Old queue records are consumed or rejected under the old queue identity | Producer callback is quiescent or the queue payload is disposed |
| Worker execution termination | The executor is no longer running the attempt | Its external side effects are closed or its writer capability is fenced |
| Side-effect-scope closure | The attempt can no longer create new externally visible effects | Completion destination is reusable |
| WriterFenced | The exact AttemptID/WriterGeneration can no longer write its destination | Terminal result is consumed/reconciled |
| ResultConsumed / CoordinatorReconciled | The authoritative outcome has been applied once | The old writer is fenced |
| ProducerRetryClosed | No producer can require an old replay result again | A worker cannot still write an old completion destination |
| SourceReaderQuiescent | Exact old reader leases are gone | Callback payloads or audio consumers are quiescent |
| AudioConsumerQuiescent | Old render/queue payloads are no longer consumed | Device callback entry is impossible |
| DisposalComplete | The exact resource generation is destroyed/released off RT | Other independent metadata, replay or lease records are released |

A record, queue, page, completion destination, anchor, payload or resource is reusable only after every fence relevant to that object class has been established. A generic Done bit is not a substitute.

## 6. Cross-domain rollover ordering

The following ordering rules compose the per-domain lifecycle contracts without choosing a platform API or executor.

### 6.1 Root/document reopen and restore

- Allocate a new RootID/RootGeneration and reserve its complete root envelope before candidate creation.
- Keep the prior root's accepted-set manifest, worker destinations, reader leases and persistent-transfer obligations under the old root identity.
- At the root commit point, new child operations bind only to the new RootGeneration.
- A delayed old child is rejected before side effects. A late completion for an already accepted old child may reconcile only against its original destination.
- Before old root-local replay compaction, close producer retry, fence all writers, reconcile terminal outcomes and transfer any surviving ResourceID/Generation disposal identity to the persistent namespace using its original TransferID.
- A root close never destroys or re-identifies a resource still owned by a persistent owner.

### 6.2 Device and render reconfiguration

- Reserve and prepare the successor device/render resources and all old-generation retirement/completion paths before activation.
- DeviceConfigGeneration, RegistrationGeneration, RenderGeneration and ResourceGeneration are validated as separate but related identities.
- The selected platform lifecycle must prove no-future-entry and in-flight callback return for the old registration. The new render generation cannot make an old callback safe by itself.
- Audio-consumer drain, source-reader quiescence and old payload disposal remain separate barriers.
- If the platform API cannot prove the required callback fence, retain the old anchor/payload and capacity in quarantine; do not reuse its storage.

### 6.3 MIDI reconnect

- Prepare the successor QueueSetID/Generation and reserve all producer, event, completion/diagnostic and retirement capacities before enabling its producers.
- Each callback event retains its ProducerSlot/Epoch and QueueSetGeneration.
- Retiring an old producer requires both no-future-entry/in-flight return evidence and a separate consumer disposition for its old queue.
- Old events are never relabeled into the successor queue set. An old queue remains charged until its exact consumer/rejection and disposal predicates hold.

### 6.4 Worker and completion-slot reuse

- Each attempt receives one immutable AttemptID/WorkerSlotGeneration, one destination identity/generation and one WriterGeneration before dispatch.
- A successor attempt cannot inherit the old writer capability or write to its destination.
- Slot reuse requires execution/side-effect closure as applicable, WriterFenced, terminal-result consumption/reconciliation and ProducerRetryClosed for replay storage.
- If any fact is unknown, the old destination remains charged or quarantined; the new attempt must use separately reserved capacity or be rejected before dispatch.

### 6.5 Sample/page/runtime replacement

- The successor ResourceID/Generation and any new page/pool generation are reserved before materialization/publication.
- Publication validates the expected active Runtime/ResourceGeneration and commits once.
- Old readers retain their exact source/page generation until their LeaseID is released.
- Old voice/grain/callback references and audio-consumer use are retired separately.
- A release for an old page/resource cannot decrement the accounting of a successor that reuses a physical slot or address.

### 6.6 Shutdown

- The shutdown manifest is a projection of canonical live identities and exact revisions, not a second ledger.
- Validate-and-seal is atomic with respect to the accepted set and ledger revision.
- A changed generation or revision blocks the seal; no manifest entry is silently rebound.
- After seal, only pre-reserved close/reconciliation/disposal paths may progress.
- Persistent disposal identities survive root-local replay cleanup; process-exit behavior with an unresolved externally reachable callback anchor remains an open evidence/policy gate.

## 7. Replay compaction and sequence/epoch exhaustion

Replay compaction is permitted only over a contiguous prefix for which all of the following hold:

1. Every operation in the prefix has a definitive terminal outcome or a definitive no-side-effect rejection.
2. The outcome has been consumed and reconciled exactly once.
3. ProducerRetryClosed is proven for every producer namespace that could retry the prefix.
4. Every completion writer capable of touching the relevant destination has been fenced.
5. No accepted child, worker, callback or transfer can still require the compacted record.
6. Any live resource's disposal identity has been transferred to persistent ownership before root-local identity storage is reclaimed.
7. The compaction floor/retired epoch is itself retained so a delayed old identity is rejected rather than interpreted as new.

Sequence and epoch values are non-reused within their defined namespace. No sequence wrap, epoch reuse or generation ABA is permitted. Concrete integer width and encoding remain open. If a selected representation approaches exhaustion and no safe namespace replacement/reinitialization protocol is proven, admission must fail closed before issuing an identity that could collide; silent wrap is forbidden.

Wall-clock TTL, queue emptiness, cancellation, timeout, root close, result visibility and generation increment alone are never compaction or reuse predicates.

## 8. Atomic rejection and ledger invariants

For every state-changing message, the owning boundary validates the complete identity tuple before mutation:

- owner namespace and canonical operation tuple/digest;
- exact RootID/RootGeneration and parent-child relation;
- relevant producer/worker/writer/destination/resource/reader/page/runtime/queue/registration generation;
- expected current domain generation;
- ReservationID/Generation and applicable LedgerRevision;
- destination and side-effect-scope binding;
- exact-once replay/result state.

A mismatch produces a typed stale, conflict, duplicate or OutcomeUnknown disposition. It must not partially update bytes, non-byte capacities, ownership, status or the current generation.

A late report for already accepted work is the exception only in the sense that it may close the original old obligation. It must still match the original destination, writer and operation identities and must never be rebound to successor state.

Physical bytes remain charged by exact ResourceID/ResourceGeneration. Lease, queue, callback, writer, replay, completion, retirement, disposal and quarantine records remain separate non-byte obligations unless a separately proved slot-sharing contract applies. Rollover never creates a second byte charge for the same physical allocation and never erases an unresolved old-generation charge.

## 9. Planned deterministic design fixtures — not executed

These fixtures are additional cross-domain rollover oracles. They do not replace RES-IDP-01…18, add formal R1 acceptance IDs or authorize Phase 5 execution.

| Fixture | Stimulus | Required observable / oracle |
|---|---|---|
| RES-GEN-01 | Successor prepared while predecessor remains current | New work remains bound to predecessor until the single rollover commit; candidate side effects remain hidden |
| RES-GEN-02 | Expected predecessor generation changes before commit | Commit rejected atomically; predecessor remains authoritative; candidate remains owned for abort/disposal |
| RES-GEN-03 | Delayed child operation arrives after RootGeneration rollover | Stale child rejected before dispatch, permit claim or ledger mutation |
| RES-GEN-04 | Old accepted worker completion arrives after successor root activation | Completion reconciles only through its original destination/writer identities; successor state is unchanged |
| RES-GEN-05 | Old completion destination slot is proposed for reuse before WriterFenced | Reuse denied; old destination remains charged/quarantined |
| RES-GEN-06 | WriterFenced arrives before ResultConsumed/reconciliation | Writer capability closes, but destination and result record remain unavailable for reuse |
| RES-GEN-07 | ResultConsumed arrives before WriterFenced | Result reconciles once, but destination remains unavailable for reuse |
| RES-GEN-08 | Callback invocation races the old-registration admission seal | Invocation is either counted before the seal and drains against the old payload, or denied before payload dereference |
| RES-GEN-09 | Old MIDI producer event arrives after QueueSetGeneration changes | Event is rejected before successor routing; old queue remains until producer fence and consumer disposition |
| RES-GEN-10 | Old page lease is released after a page slot is reused | Only the exact old LeaseID/PageGeneration is closed; successor page accounting is unchanged |
| RES-GEN-11 | Old RenderGeneration still has voice/grain or audio-consumer references | Retirement/reclamation is withheld until the exact old references and consumer use drain |
| RES-GEN-12 | Replay compaction requested while a producer can still retry or a writer is unfenced | Compaction floor does not advance; old identity remains replay-addressable |
| RES-GEN-13 | Sequence/epoch representation reaches its configured exhaustion boundary | New identity issuance fails closed; no wrap, reuse or alias to an existing operation |
| RES-GEN-14 | Root-local replay is compacted while a live allocation has persistent disposal ownership | Persistent ResourceID/Generation and DisposalOperationID remain reachable and charged after root cleanup |
| RES-GEN-15 | Disposal completion targets a reused ResourceID slot with a different ResourceGeneration | Stale completion cannot release successor bytes or retirement records |
| RES-GEN-16 | Shutdown manifest revision changes after validation but before seal | Seal is withheld; accepted-set/ledger snapshot is revalidated without rebinding identities |

**Shared oracle:** canonical operation tuple/digest; namespace owner; all relevant generation scopes; predecessor/successor authority; rollover linearization result; original destination/writer identity; exact lease/resource/queue/anchor identity; stale/duplicate/conflict/OutcomeUnknown disposition; ledger revision; exact-once transition count; independent fence facts; physical-byte and non-byte deltas; retained/quarantine state; release predicate.

All RES-GEN fixtures are planned only. No test, benchmark, hardware exercise or implementation is claimed.

## 10. Traceability and decision consistency

- The contract refines GS-NFR-001/005/008, GS-PRS-001…009, GS-SMG-001…021, GS-ARC-006/007 and GS-MID-001…008 through IF-01/03/05/06/07/09/11/12.
- DEC-025 recording payload and external-asset semantics remain unchanged.
- DEC-028's product/runtime behavior remains unchanged.
- DEC-039 MIDI clock-loss behavior and DEC-040 mono live-input routing remain unchanged.
- DEC-042 immutable Freeze Source Snapshot behavior and four-layer logical boundary remain unchanged.
- DEC-043 keeps active engineering Standalone-only; AU/VST3 host-specific generation/identity work remains deferred. This does not revoke the approved product-format scope in DEC-004/DEC-026.
- AC-AUD-028 mixed-result Global Freeze policy and multiple-open-document policy remain owner-gated.
- Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17, all finite concurrency maxima, callback/API guarantees, executor/writer-fence evidence, sequence width, process-exit policy and numeric capacities remain open.
- The DECISIONS_LOG content/blob SHA must remain unchanged. The 7/66 documentary readiness snapshot and 124/124 R1 acceptance/release-gate traceability baseline remain unchanged; no readiness criterion is closed by this proposal.

## 11. Explicit non-claims and disposition

This document does not select a generation integer width, token ABI, queue, lock, atomic primitive, executor, callback algorithm, retry timeout, API, framework, allocator, numeric capacity, process-memory budget or shutdown process-exit policy. It does not establish liveness, fairness, real-time safety, platform callback quiescence or a finite process-memory bound.

Use this proof as the cross-domain ordering contract for generation rollover and stale-message handling. Before implementation, each proposed fence must be tied to the selected executor/platform contract and validated with the planned deterministic fixtures.

No source code, DSP, Plugin Shell, UI, AU/VST3 host research/implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or merge is performed by this document.

## 12. Per-namespace linearization and physical reuse gates — 2026-11-30
The [Per-Namespace Rollover Linearization and Reuse-Gate Matrix](PHASE3_PER_NAMESPACE_ROLLOVER_LINEARIZATION_AND_REUSE_GATE_MATRIX.md) refines the generic R0…R7 protocol into owner-specific authority and storage gates.

- Authority rollover, old-obligation closure and physical storage reuse are separate events.
- Root, producer/replay, worker slot, completion destination, writer capability, resource/page, reader lease, runtime/render, device callback/anchor/payload, MIDI queue topology, shutdown manifest and persistent disposal each have a named owner and a namespace-specific linearization point.
- A successor may become authoritative while old obligations drain only if old/new coexistence capacity is already reserved and all old messages remain bound to their original identities.
- Completion-destination reuse requires both exact WriterFenced and ResultConsumed/Reconciled; replay compaction additionally requires retry closure and a safe contiguous watermark.
- Device/MIDI external no-future-entry, admitted-callback return, consumer drain, worker side-effect closure, reader quiescence and disposal are not implied by local generation commit.
- Sequence/generation exhaustion remains fail-closed; no wrap, reset or implicit namespace reinitialization is introduced.

RES-RLG-01…18 are planned fixtures only. This matrix closes no SG criterion and selects no API, token ABI, executor, synchronization primitive, platform fence or numeric capacity.
