# Phase 3 Replay Namespace Capacity and Worker Termination Proof

**Version:** 0.1 — worker-capability fencing and replay-capacity refinement (2026-11-29)  
**Status:** Conditional Standalone architecture contract; execution model, maxima and implementation remain OPEN.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 host callbacks and host-state records remain deferred.  
**Authority:** DEC-025/028/042/043; GS-NFR-001/005/008; GS-SMG-001…021; GS-PRS-001…009; IF-01/03/05/06/07/11.  
**Related contracts:** Replay Compaction and Generation Fencing; Bounded Permit and Completion Record Capacity; Resource Coordinator; Threading and Ownership; Interface Contracts.

## 1. Finding and proof boundary

The replay-compaction contract requires proof that no old worker can still write to a completion destination or produce an unrepresented side effect. The phrase “worker completed” is not sufficiently precise: task execution ending, terminal-result publication, result consumption, producer retry closure and writer revocation are different facts and may occur at different times.

This audit separates those facts into independently observable monotonic barriers. It defines the minimum worker capability contract and the record lifetimes required for safe reuse. It does not select a thread pool, task executor, cancellation API, lock/atomic primitive, queue topology, timeout or numeric maximum.

The proof is conditional. A finite capacity claim remains OPEN until the selected Standalone execution model supplies enforceable bounds and evidence for every required barrier.

## 2. Identity and pre-dispatch reservation

Before dispatch, the non-RT owner reserves and binds all of the following to one immutable attempt:

- root ID and root generation;
- producer slot and non-reused producer epoch;
- operation sequence, kind and payload digest;
- unique attempt ID and worker/executor slot generation;
- allocation permit and candidate allocation identity, where applicable;
- completion-destination ID and destination generation;
- the job, execution, attempt, replay and completion capacity records required by the domain.

The worker receives these identities and the already-reserved destination. It cannot mint a new attempt, destination or operation identity after a lost acknowledgement. It cannot mutate the global memory ledger, active runtime generation or replay table directly.

The completion destination is single-owner for the assigned attempt. A destination generation is never reused while any old writer capability can still address it.

## 3. Independent lifecycle facts — not one linear state machine

The coordinator tracks the following monotonic facts separately:

| Fact | Meaning | What it does **not** prove |
|---|---|---|
| Dispatched | The immutable attempt and destination were handed to an executor | That execution started or ended |
| ExecutionTerminated | The task/worker can no longer execute this attempt | That its result was consumed or producer retries closed |
| SideEffectScopeClosed | The attempt can no longer create, modify or leave an unrepresented allocation/candidate side effect | That its completion destination is no longer writable |
| TerminalOutcomePublished | One authoritative success or definitive no-side-effect failure was published | That the writer capability is fenced or the coordinator consumed the result |
| WriterFenced | No actor from this attempt can write to the completion destination again | That the coordinator consumed the already-published result |
| ResultConsumed | The coordinator read and reconciled the immutable result exactly once | That the producer can no longer retry the operation |
| ProducerRetryClosed | The producer acknowledged the result/window or its epoch was sealed and fenced | That the worker has terminated or relinquished its destination |

Cancellation is an orthogonal request flag. CancelRequested does not advance any of these facts. A timeout, queue drain without producer closure, generation mismatch, or cancellation acknowledgement is not by itself a worker fence.

The facts may become observable in different orders. In particular, result consumption may precede writer fencing, and worker termination may precede producer retry closure. The implementation must not collapse these into one “done” bit unless its selected execution contract proves that the underlying events are inseparable.

## 4. Worker capability and terminal publication contract

Each dispatched attempt receives one bounded writer capability for its exact completion destination and one bounded side-effect scope for its candidate allocation/operation identity.

The minimum contract is:

1. The worker may report only against the immutable attempt, root/producer generations, permit and destination it received.
2. It may write one authoritative terminal outcome. Duplicate delivery/replay is handled by the coordinator's stable operation identity; it is not permission for a second worker write.
3. The terminal outcome is valid only after the worker's side-effect scope is closed: no later allocation, mutation, publication or unrepresented side effect may occur for that attempt.
4. The worker must relinquish its destination-writer capability through a separately observable fence. If the selected executor cannot provide a provable final-write/relinquish contract, the owner must establish the fence by joining/draining the relevant execution source off RT.
5. After WriterFenced, no code path, deferred callback, completion retry or executor continuation may write to that destination generation.
6. The worker never writes into a destination belonging to a newer attempt or generation. A stale result is rejected before ledger mutation, but its old destination remains reserved until WriterFenced and result reconciliation.

A worker may perform unrelated cleanup after relinquishing the completion destination only if that cleanup cannot touch the attempt's allocation, ledger, candidate, result destination or any state whose lifetime is being reclaimed. If this cannot be proved, the stronger ExecutionTerminated barrier is required before reclamation.

## 5. Valid and invalid fencing evidence

A selected implementation may use one of these evidence classes, or another reviewed equivalent:

| Evidence class | Minimum proof obligation | Status |
|---|---|---|
| Final writer-capability release | The last permitted destination write publishes a one-shot closed state; the owner observes it with the required synchronization and the worker contract forbids all later destination access | Candidate contract; primitive not selected |
| Executor join/termination | A non-RT owner joins or otherwise receives a documented guarantee that the exact task/worker has terminated and cannot run a deferred continuation | Requires selected executor/API evidence |
| Executor close-and-drain | Dispatch is sealed for the exact producer epoch; all accepted tasks and callbacks are drained; no producer can enqueue more work; all writers are accounted for | Requires selected executor/API evidence |
| Explicit task-group fence | The task group reports completion only after all member work and completion writes have ceased | Requires selected API guarantee |

The following are **not** sufficient evidence on their own:

- cancellation requested or acknowledged;
- timeout elapsed;
- a terminal result became visible;
- the coordinator consumed the result;
- the producer stopped sending new requests but an already-dispatched worker remains live;
- a queue appears empty while an old producer can still enqueue;
- a generation/epoch was incremented without fencing old writers;
- process restart is assumed to have resolved a persistent or externally visible side effect.

If no valid fence can be established, the attempt remains charged and its destination is quarantined from reuse. New work is rejected/deferred at the non-RT admission boundary. This is a capacity loss, not permission to reclaim unsafely.

## 6. Independent reclamation conditions

| Resource/record | Earliest safe release condition |
|---|---|
| Execution slot | ExecutionTerminated is established |
| Job/attempt execution record | ExecutionTerminated and terminal outcome reconciled; any required candidate disposal/ownership transfer is complete |
| Completion destination | WriterFenced **and** ResultConsumed/reconciled |
| Permit / allocation reservation | Definitive side-effect outcome is reconciled; materialized bytes transfer to the allocation record and remain charged through disposal/quiescence |
| Replay/idempotency record | Terminal result consumed, ProducerRetryClosed or safely retired epoch, WriterFenced, and the contiguous watermark may advance |
| Producer namespace/epoch | No accepted retry source remains; all its attempts and completion writers are fenced; all results are consumed/reconciled |
| Persistent disposal record | Confirmed disposal and result consumption under the persistent owner namespace |

A consumed result does not free a destination while an old writer can still touch it. A fenced writer does not free a replay result while the producer can still retry and require the authoritative outcome. Worker termination does not release a live allocation. These are separate capacities and ownership lifetimes.

## 7. Root close, epoch retirement and failure handling

Root close is rejected/deferred while any child attempt has an unresolved side-effect scope, unknown outcome, unfenced writer, unconsumed result, live reader/lease or untransferred retirement obligation.

The preferred contract is to drain all child workers and reconcile their results before root-local replay compaction. If a future design permits a worker obligation to outlive the root, it must transfer the attempt, completion destination, allocation identity and disposal/replay ownership to a separately bounded persistent namespace **before** root close; no such persistent-worker policy is selected here.

Epoch retirement seals new dispatch/retry admission, closes the producer retry source, drains/fences every accepted attempt, consumes all terminal results, transfers surviving allocations, and only then advances the epoch floor and contiguous compaction watermark.

Failure cases remain conservative:

- **OutcomeUnknown:** retain permit, attempt, job, completion destination, replay record and full possible allocation extent.
- **Worker crash/abandonment without definitive result:** do not infer no allocation; retain/quarantine the obligation until an owner can prove the outcome or apply an explicitly approved recovery policy.
- **Late result:** validate the complete identity and destination generation before any ledger mutation; reject stale identity without reusing its old destination prematurely.
- **Duplicate terminal message:** return/reconcile the original result; never apply a second ledger transition.
- **Capacity exhaustion:** reject/defer before dispatch/claim; preserve the old valid runtime; no callback waits or allocates fallback storage.

## 8. Capacity model and enforcement

For each domain d, keep these dimensions distinct:

- J_d: maximum admitted preparation-job records, including queued and dispatched work until its job lifecycle is safely closed;
- X_d: maximum simultaneously executing worker/task slots;
- Cw_d: maximum outstanding worker completion destinations for attempts whose writer is not fenced **or** whose result is not yet consumed/reconciled;
- K_d and B_{d,k}: replay namespace and retained operation-window maxima from the Replay Compaction audit;
- I_d: replay/idempotency records per root;
- A_d: admitted root transactions per domain.

The per-domain inequalities are conditional:

J_max >= Σ(d in D) A_d × J_d  
X_max >= Σ(d in D) A_d × X_d  
Cw_max >= Σ(d in D) A_d × Cw_d + Cw_persist_max  
I_d >= I_control_d + Σ(k=1..K_d) B_{d,k}

Cw_d counts one destination per admitted attempt until **both** writer fencing and result consumption/reconciliation are complete; do not count the same destination twice merely because both conditions are pending. X_d is execution concurrency, not completion capacity. J_d includes queued work and is not interchangeable with either. Existing P_max remains publication-result capacity, not worker completion capacity.

Every contributing slot is reserved before dispatch/claim. A full job, execution, completion, replay or allocation-record pool rejects/defer the operation before it can create an asynchronous obligation. If a persistent worker namespace is not implemented, root close must drain all worker obligations and Cw_persist_max is zero by contract; it must not be assumed zero if workers can actually outlive roots.

No value is assigned to J_d, X_d, Cw_d, Cw_persist_max, K_d, B_{d,k} or A_d. These maxima require a bounded topology/configuration or selected API guarantees and remain OPEN.

## 9. Real-time boundary

All dispatch, cancellation, join/drain, fencing, result consumption, replay acknowledgement, compaction, disposal and ledger reconciliation occur on non-RT owner contexts.

Audio render, MIDI ingress and device callbacks never:
- wait for worker termination, join, drain, cancellation or acknowledgement;
- reserve or allocate a completion destination;
- inspect replay namespaces or mutate operation sequence state;
- block on a coordinator, task executor or global quiescence;
- allocate fallback records, compact replay state or destroy worker-owned objects.

A stalled or un-fenceable worker consumes its reserved capacity. Non-RT admission applies backpressure; the real-time path remains bounded and non-blocking.

## 10. Planned validation fixtures — not executed

| Fixture | Scenario | Required oracle |
|---|---|---|
| RES-WORK-01 | Cancellation is requested while an attempt is running | No execution, writer, result or allocation capacity is released solely by the request |
| RES-WORK-02 | Terminal result is visible while the worker may still write | Completion destination remains reserved until a separate valid WriterFence |
| RES-WORK-03 | WriterFence occurs before coordinator result consumption | Destination remains reserved until result is consumed/reconciled |
| RES-WORK-04 | Result is consumed before WriterFence | Result is reconciled, but destination generation is not reused |
| RES-WORK-05 | Selected executor join/close-and-drain is used as the fence | Fence covers the exact producer epoch, accepted tasks and deferred callbacks; no late writer remains |
| RES-WORK-06 | Old worker reports after root/producer generation changes | Stale result is rejected before permit/allocation/ledger mutation; old destination remains quarantined until fenced |
| RES-WORK-07 | Duplicate terminal publication or completion delivery | One authoritative result and one ledger transition; duplicate cannot write into a reused destination |
| RES-WORK-08 | Worker abandons/crashes with OutcomeUnknown | Full conservative charge and destination remain held; no timeout-based release |
| RES-WORK-09 | Root close races a queued/running/unfenced child attempt | Root close/compaction is deferred until drain/reconciliation or an explicitly bounded persistent transfer |
| RES-WORK-10 | Job, execution or completion capacity is saturated | New work is rejected before dispatch; active runtime remains valid; no RT wait, fallback allocation or record overwrite |

These are planned design fixtures only. They are not formal acceptance IDs, executed tests, benchmark authorization or implementation evidence.

## 11. Evidence still required

| Evidence | Required source | State |
|---|---|---|
| Worker/executor topology | Approved Standalone implementation design and bounded configuration | OPEN |
| Execution termination guarantee | Selected executor/task API contract and shutdown/drain semantics | OPEN |
| Writer-fence guarantee | One-shot writer-capability protocol or documented join/drain guarantee | OPEN |
| Side-effect closure | Allocator/decoder/task contract proving no side effect after terminal outcome | OPEN |
| Deferred callback inventory | Complete list of callbacks/continuations that can retain or write a destination | OPEN |
| J_d, X_d, Cw_d maxima | Bounded job/worker/completion topology per domain | OPEN |
| Producer retry acknowledgement | Result-consumption and epoch-retirement contract | OPEN |
| Crash/abandon recovery | Explicit recovery evidence/policy for ambiguous side effects | OPEN |
| Persistent worker ownership | Decision whether workers may outlive roots and, if so, bounded persistent capacity | OPEN |

This work does not require a new product-owner choice. It deliberately leaves implementation-dependent evidence open rather than selecting an executor or worker model by assumption.

## 12. Disposition and non-claims

This proof separates execution termination, side-effect closure, terminal publication, writer fencing, result consumption and producer retry closure. It closes the terminology gap in the replay protocol but does **not** close finite-capacity or liveness claims until §11 is evidenced and enforced.

DEC-025/028/042/043 and DECISIONS_LOG.md are unchanged. AC-AUD-028 and multiple-open-document policy remain owner-gated. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124. No readiness gate is closed.

No code, DSP, Plugin Shell, UI, AU/VST3 host research or implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution or PR merge was performed.


## 7. Domain inventory and callback-fence cross-reference — 2026-11-29

The concrete Standalone operation inventory is maintained in [PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md](PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md). This proof remains the canonical per-attempt worker capability/fence contract; the matrix adds domain ownership and callback/reader distinctions without changing its independent barrier model.

In particular, device-builder termination is not audio-consumer quiescence, MIDI control-plane completion is not callback-producer quiescence, serializer completion is not reader quiescence, and a retirement request is not disposal completion. All associated capacity remains charged until the exact applicable fence and consumer/reader release are established.

## 8. Completion destination versus writer capability identity — 2026-11-30

Crosswalk: [Cross-Domain Reservation Identity Propagation Audit](PHASE3_CROSS_DOMAIN_RESERVATION_IDENTITY_PROPAGATION_AUDIT.md).

The worker is assigned a CompletionDestinationID/DestinationGeneration as writable storage and an AttemptID/WriterGeneration as the capability to write to that destination. These identities are linked by the pre-dispatch record but are not the same identity.

- The destination generation protects storage reuse.
- The writer generation protects the exact attempt's write authority.
- TerminalOutcome identifies the immutable result, not the storage or writer.
- Destination reuse requires WriterFenced and ResultConsumed/reconciled; ProducerRetryClosed additionally governs replay compaction.
- A stale writer cannot target a newer destination generation even if a slot or address is reused.

No executor, writer-fence mechanism, ABI or capacity is selected.
