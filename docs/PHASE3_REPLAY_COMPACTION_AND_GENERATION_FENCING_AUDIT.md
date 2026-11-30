# Phase 3 Replay Compaction and Generation Fencing Audit

**Version:** 0.1 — bounded replay-retention protocol proposal (2026-11-29)  
**Status:** Conditional architecture contract; namespace/window maxima and implementation remain OPEN.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 host callbacks and host-state records remain deferred.  
**Authority:** DEC-025/028/042/043; GS-NFR-001/005/008; GS-SMG-001…021; GS-PRS-001…009; IF-01/03/05/06/07/11.  
**Related contracts:** Bounded Permit and Completion Record Capacity Proof; Materialization Permit Lifecycle and Idempotent Accounting; Resource Coordinator; Threading and Ownership; Capacity Evidence and Enforcement Matrix.

## 1. Finding and objective

The bounded permit proof correctly identifies that stable operation IDs are not sufficient to bound replay storage. It requires either a finite per-root operation count or safe compaction after producer/worker fencing and terminal-outcome consumption. This audit turns that prerequisite into a reviewable protocol contract without selecting a queue, lock, atomic primitive, token ABI, timeout or numeric capacity.

The objective is to guarantee all of the following:

1. A retry inside the retained replay window returns the original authoritative result and does not repeat a side effect.
2. A conflicting payload under the same operation identity is rejected.
3. A compacted identity can never be interpreted as a new operation.
4. A delayed worker result cannot mutate a newer root, producer epoch or allocation generation.
5. Replay records are reclaimed only after no accepted producer/worker can still require or write them.
6. Persistent allocations retain their later disposal identity after the creating root closes.
7. Every record and completion destination is admitted before the asynchronous boundary that can produce it.

This is a conditional safety protocol. It does not establish liveness, a numeric retention window or bounded wall-clock completion latency.

## 2. Canonical operation identity

Every side-effecting coordinator operation has one immutable identity:

`(domain, owner_namespace, root_id, root_generation, producer_slot, producer_epoch, sequence, operation_kind)`

The operation record also stores a canonical request-payload digest and the authoritative terminal result when one exists.

- `root_generation` prevents a request from an earlier root incarnation being accepted by a reused logical root name.
- `producer_slot` identifies a bounded replay namespace owned by one producer/service/worker-result source.
- `producer_epoch` is a non-reused incarnation token for that slot.
- `sequence` is strictly increasing within that epoch and is never wrapped or reused.
- `operation_kind` prevents a sequence from being reinterpreted as a different transition.
- The payload digest distinguishes an identical retry from a conflicting reuse of the same identity.

A worker receives the operation identity and pre-reserved completion destination at dispatch. It does not mint a replacement identity after an ambiguous acknowledgement. Retries preserve the original identity. A conflicting digest, kind, root or epoch is rejected without ledger mutation.

A sequence number alone is not globally unique. The complete tuple is the identity; allocation addresses and reusable ring indices are never identities.

## 3. Bounded replay namespace

For each admission domain `d`:

- `K_d` = maximum independently active replay namespaces (producer/service/worker-result slots) per root.
- `B_{d,k}` = maximum retained sequence window for namespace `k`, including unresolved operations and terminal results not yet safe to compact.
- `I_control_d` = maximum coordinator-owned control-operation records per root that are not charged to a producer namespace.
- `I_d` remains the canonical maximum idempotency/replay records per root.

The required per-root relationship is:

`I_d >= I_control_d + Σ(k=1..K_d) B_{d,k}`

The existing global inequality remains:

`IdempotencySlots >= Σ(d in D) (A_d × I_d) + I_persist_max`

`K_d`, every `B_{d,k}`, and `I_control_d` must be finite and enforced. A worker-thread maximum alone is insufficient: a completed worker's unacknowledged result may still occupy a replay slot, while an in-flight worker may hold both a replay record and a separate completion destination. Do not merge those dimensions without a no-coexistence/record-transfer proof.

Admission reserves the replay record before accepting the operation or crossing its side-effecting boundary. When a namespace window is full, the owner rejects/defer new work. It never overwrites the oldest record to make room.

The persistent-disposal term `I_persist_max` remains separate. A live allocation transferred beyond root close must retain its disposal/release identity under a durable owner namespace until confirmed disposal and result consumption.

## 4. Safe compaction watermark

For one producer slot and epoch, compaction is prefix-based. Let `W_p` be the greatest contiguous sequence watermark for which every operation at or below the watermark satisfies all applicable conditions:

1. **Authoritative terminal outcome:** the operation is no longer Issued, Claimed, OutcomeUnknown or otherwise unresolved.
2. **Result consumed:** the coordinator has reconciled the reserved completion and the result consumer has acknowledged consumption; an unconsumed result remains replayable.
3. **No outstanding writer:** every worker/producer capable of writing a completion for the compacted operation has completed or has been definitively fenced from that destination. A cancellation request or elapsed time is not a fence.
4. **Retry closure:** the source has acknowledged that it will not retry any sequence at or below the watermark, or the entire producer epoch has been retired and fenced.
5. **Ownership transfer:** any allocation that remains live has its allocation identity, byte charge and future disposal identity transferred to its durable owner before root-scoped replay state is compacted.

Only a contiguous prefix may be compacted. An out-of-order terminal result above a gap remains retained; the watermark cannot jump over an unresolved or unacknowledged lower sequence.

After compaction, the namespace retains a bounded high-water floor and epoch fence. Any request with a sequence at or below the floor, or from an older epoch, is rejected as `StaleCompacted`; it is never re-executed and never allowed to release or decrement a newer allocation. The floor is a rejection boundary, not a cached result.

If the producer has not acknowledged result consumption, keep the original result. If a worker may still write to its reserved completion destination, keep that destination unavailable even if the replay index could otherwise be compacted. Reuse of completion storage requires proof that the old writer can no longer touch it.

## 5. Epoch retirement and generation fencing

A producer slot has at most the explicitly bounded number of active epochs admitted by its domain envelope. The conservative baseline is one active epoch per stable producer slot; any multi-epoch overlap must be separately bounded in `K_d` and its record/completion envelope.

To retire an epoch:

1. Seal the epoch against new operation admission.
2. Stop issuing new child work and close all producer-side retry windows.
3. Resolve every claimed attempt to a definitive terminal outcome. `OutcomeUnknown` blocks retirement.
4. Consume every reserved worker/collector completion and prove no old writer can still access its destination.
5. Transfer live allocations and their later disposal identities to persistent owner records.
6. Commit the final contiguous compaction watermark.
7. Advance the slot's non-reused epoch floor; only then may old replay records and epoch-local metadata be reclaimed.

A new epoch cannot reuse the previous epoch token. Sequence rollover is handled by retiring and fencing the current epoch before creating a new one; arithmetic wrap is forbidden. Checked sequence arithmetic must fail closed before wrap.

A stale result from a retired epoch is rejected before any permit, allocation, byte ledger, status or generation state is touched. If an old worker's side effects cannot be ruled out, the operation remains OutcomeUnknown and its records/bytes remain charged; generation fencing cannot manufacture evidence that allocation did not occur.

## 6. Root close and persistent allocation handoff

Root close is a seal-and-drain operation, not a replay-table flush.

- No new child operations are admitted after sealing.
- All child operations, attempts, terminal outcomes, leases, reader registrations, retirement obligations and completion writes must be reconciled or explicitly transferred.
- Root-scoped replay state is compacted only through its safe contiguous watermark.
- A materialized allocation that survives root close transfers to a durable allocation owner with its physical allocation identity, byte charge, generation and disposal-operation namespace.
- Its later disposal uses the persistent namespace covered by `I_persist_max` and `D_persist_max`; root compaction must not erase that obligation.
- Root, producer-slot or allocation-owner identifiers are not reused while any old worker, reader, lease, disposal or completion can still refer to them.

An unresolved OutcomeUnknown, unconsumed completion or untransferred live allocation prevents the relevant close/compaction step. No TTL or process restart assumption overrides these conditions.

## 7. Ordering, ownership and real-time boundary

The serialized non-RT coordinator owns sequence assignment, replay lookup, payload-digest comparison, acknowledgement, watermark advancement, epoch retirement and compaction. The owning service/worker receives only the identity and pre-reserved result destination it needs.

Audio render, MIDI ingress and device callbacks never:
- assign operation sequences or consult replay tables;
- allocate, resize, compact or reclaim replay records;
- wait for producer/worker fencing or result acknowledgement;
- retry coordinator operations or mutate the resource ledger;
- create fallback completion storage.

Capacity exhaustion is handled before dispatch/claim/publication by rejecting or deferring work and retaining the previous valid generation. A full replay window is backpressure, not permission to evict.

## 8. Failure and saturation behavior

| Condition | Required behavior |
|---|---|
| Replay namespace or sequence window full | Reject/defer before side effect; retain every existing replayable result |
| Same identity and same payload | Return the original recorded result; no second side effect or ledger mutation |
| Same identity with different kind/payload/generation | Reject as identity conflict; preserve the original record |
| Out-of-order completion with a lower gap | Retain later result; do not advance the contiguous watermark |
| Result consumed but worker can still write | Keep the completion destination and do not reuse its storage |
| Cancellation while allocator outcome is unknown | Keep permit, attempt, replay, allocation and completion charges |
| Producer acknowledgement absent | Keep the result replayable; no TTL-based eviction |
| Old epoch/sequence arrives after compaction | Reject as stale before touching current-generation state |
| Persistent allocation outlives root | Transfer and retain persistent disposal identity; do not count it as root-local free capacity |
| Sequence arithmetic would wrap | Seal/reject the epoch and require a new fenced epoch; never wrap |

## 9. Planned validation fixtures — not executed

| Fixture | Scenario | Required oracle |
|---|---|---|
| RES-REPLAY-01 | Identical request retry within retained window | Original result is returned; one logical side effect and one ledger transition |
| RES-REPLAY-02 | Same identity reused with different payload or operation kind | Conflict is rejected; original record and accounting remain unchanged |
| RES-REPLAY-03 | Out-of-order terminal results with a lower unresolved sequence | Watermark stops before the gap; later records remain retained |
| RES-REPLAY-04 | Result acknowledged while an old worker may still write its completion destination | Replay/result semantics and completion storage are not reclaimed prematurely |
| RES-REPLAY-05 | Delayed old sequence arrives after safe compaction | Request is rejected as stale; no permit, allocation or byte-ledger mutation occurs |
| RES-REPLAY-06 | Producer epoch retirement and sequence rollover | Old epoch is fenced before a new non-reused epoch is admitted; no arithmetic wrap or alias |
| RES-REPLAY-07 | Root closes while a materialized allocation remains live | Allocation and disposal identity transfer to persistent owner; `I_persist_max` remains charged |
| RES-REPLAY-08 | OutcomeUnknown races cancellation, retry and attempted compaction | No watermark advance or record/byte release until definitive reconciliation |
| RES-REPLAY-09 | Replay window or namespace capacity is exhausted | New operation is rejected before side effect; no record is overwritten and no callback waits |

These are design fixtures only. They are not formal acceptance IDs, executed tests, benchmark authorization or implementation evidence.

## 10. Evidence still required

| Quantity / fact | Evidence required | Current state |
|---|---|---|
| `K_d` replay namespaces per root | Bounded producer/service/worker-result topology and owner inventory | OPEN |
| `B_{d,k}` retained sequence window | Maximum admitted operations and acknowledgement/compaction cadence per namespace | OPEN |
| `I_control_d` | Bounded coordinator control-operation inventory | OPEN |
| Producer acknowledgement contract | Defined result-consumption acknowledgement and crash/restart behavior | OPEN |
| Worker fence proof | Selected execution model's guarantee that a retired worker cannot write or cause an unrepresented side effect | OPEN |
| Persistent disposal namespace | Bounded long-lived allocation-owner/disposal inventory | OPEN |
| Epoch/sequence representation | Checked non-wrapping representation and non-reuse lifecycle | OPEN |

No numeric window, TTL, retry timeout, worker count, queue topology, synchronization primitive, public token ABI, framework, allocator or host API is selected. Q-T07/Q-T15/Q-T16/Q-T17 and the existing owner gates remain unchanged.

## 11. Disposition and non-claims

This proposal makes the replay-compaction prerequisite reviewable and ties it to bounded per-root namespace/window capacity, contiguous acknowledgement watermarks, worker fencing and persistent disposal ownership. It does not close the capacity proof while any row in §10 is OPEN or unenforced.

DEC-025/028/042/043 and DECISIONS_LOG are unchanged. AC-AUD-028 and multiple-open-document policy remain owner-gated. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124. No readiness gate is closed.

No code, DSP, Plugin Shell, UI, AU/VST3 host research or implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution or PR merge was performed.


## 12. Worker termination and completion-writer fencing — 2026-11-29

The [Replay Namespace Capacity and Worker Termination Proof](PHASE3_REPLAY_NAMESPACE_CAPACITY_AND_WORKER_TERMINATION_PROOF.md) refines the worker-fence prerequisite.

- Execution termination, side-effect-scope closure, terminal-result publication, completion-writer fencing, coordinator result consumption and producer retry closure are independent monotonic facts.
- Cancellation, timeout, result visibility, result consumption, epoch increment and an apparently empty queue are not worker fences by themselves.
- A completion destination is reusable only after its writer is fenced **and** its result is consumed/reconciled. A replay record remains until producer retry closure or safe epoch retirement also permits contiguous compaction.
- A worker is bound before dispatch to one immutable attempt, permit/allocation identity and generation-bound completion destination. Stale results are rejected before ledger mutation; old destinations remain reserved until fenced.
- Job (J_d), execution (X_d), worker-completion (Cw_d) and replay (I_d) capacities are distinct. All are reserved before dispatch/claim; saturation rejects/defer on the non-RT owner.
- The selected executor's join/drain or final-writer-release guarantee, side-effect closure and all numeric maxima remain OPEN.

RES-WORK-01…10 are planned only. No worker model, executor, synchronization primitive, timeout or numeric capacity is selected.

## 8. Request-handle mapping and cross-domain identity crosswalk — 2026-11-30

Normative crosswalk: [Cross-Domain Reservation Identity Propagation Audit](PHASE3_CROSS_DOMAIN_RESERVATION_IDENTITY_PROPAGATION_AUDIT.md).

- The canonical replay tuple in §2 remains the only idempotency identity for a side-effecting coordinator operation.
- If an implementation/API retains a local RequestID, it is a stable lookup/correlation handle to exactly one canonical tuple and payload digest. It cannot be retargeted, regenerated on retry or used as a second replay namespace.
- RootGeneration, ProducerEpoch, WorkerSlotGeneration, WriterGeneration, DestinationGeneration and ResourceGeneration remain independent scopes; advancing one does not fence the others.
- CompletionDestinationID/DestinationGeneration identifies writable result storage. AttemptID/WriterGeneration identifies the writer capability. Both WriterFenced and ResultConsumed/reconciled are required before destination reuse.
- This crosswalk adds no sequence width, ID encoding, API, queue, executor, timeout or capacity decision.

RES-IDP-01…18 are planned only and remain linked to the Phase 5 design backlog.


## 13. Successor rollover and stale-message disposition — 2026-11-30

Normative companion: [Generation Rollover and Stale-Message Rejection Proof](PHASE3_GENERATION_ROLLOVER_AND_STALE_MESSAGE_REJECTION_PROOF.md).

- Replay namespace retirement is downstream of generation rollover, not synonymous with it. A successor ProducerEpoch may become authoritative while old accepted operations remain retained for exact result reconciliation.
- A stale new operation is rejected before mutation. A late completion for an already accepted operation is not blindly dropped: it may reconcile only through its original CompletionDestinationID/DestinationGeneration and AttemptID/WriterGeneration, if that exact path remains valid.
- ProducerRetryClosed, WriterFenced, ResultConsumed/CoordinatorReconciled and side-effect-scope closure remain separate. Compaction cannot advance merely because a new epoch or root is active.
- Compaction retains the floor/retired-epoch evidence needed to reject delayed identities. Sequence or epoch wrap/reuse is forbidden; if the selected representation cannot issue a unique successor safely, admission fails closed.
- Resource, reader, callback, queue and shutdown generations remain independent from replay ProducerEpoch. Advancing the replay floor cannot release a page, callback payload, completion destination or persistent disposal obligation.

RES-GEN-03/04/05/06/07/09/12/13/14/15/16 complement RES-REPLAY and RES-IDP fixtures; all remain planned only.
