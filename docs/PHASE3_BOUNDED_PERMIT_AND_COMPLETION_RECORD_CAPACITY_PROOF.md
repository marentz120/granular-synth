# Phase 3 Bounded Permit and Completion Record Capacity Proof

**Version:** 0.1 — symbolic permit, replay-record and completion-capacity proof (2026-11-29)  
**Status:** Conditional architecture proof; finite maxima, record layouts and implementation remain OPEN.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 host callbacks and host-state records remain deferred.  
**Authority:** DEC-025/028/042/043; GS-NFR-001/005/008; GS-SMG-001…021; GS-PRS-001…009; IF-03/05/06/07/11.  
**Related contracts:** Materialization Permit Lifecycle and Idempotent Accounting; Reservation-Enforced Materialization; Resource Coordinator; Bounded Retirement and Completion Capacity; Standalone Admission Concurrency Envelope; Threading and Ownership.

## 1. Finding and proof boundary

The permit lifecycle now defines single-use, generation-bound transitions and requires permit, allocation/accounting and terminal-completion capacity before a worker may claim an allocation. The remaining gap is a finite capacity proof for those records.

A byte reservation alone is insufficient. A permit can be within its byte extent while the system lacks a slot to represent its allocation, retain an idempotency result, receive the worker outcome or record disposal. Starting such work would create an unaccounted asynchronous obligation.

This audit derives the record-capacity dimensions from bounded root transactions and bounded per-root operation envelopes. It deliberately leaves every maximum symbolic until supported by an approved product constraint, selected Standalone API guarantee, explicit bounded configuration or separately authorized measurement.

The proof is conditional: if a contributing maximum is OPEN or not enforced before the corresponding operation starts, the associated finite-capacity claim is also OPEN.

## 2. Record classes and distinct lifetimes

| Record class | What it represents | Earliest safe reclamation |
|---|---|---|
| Root transaction record | Root ID/generation, admitted envelope and child-operation ownership | Root is sealed; all children, attempts, outcomes, leases and retirement obligations are terminal; stale messages are fenced |
| Permit record | One single-use allocation authorization and its state | Terminal result has been observed and no accepted replay can require the record |
| Idempotency/replay record | Stable issue, claim, extension, revoke, cancel, materialization or disposal request identity and recorded result | Replay is impossible by a bounded protocol rule, not merely because time elapsed |
| Attempt record | One claimed worker attempt that may still be allocating or reporting | Definitive result is reconciled and consumed |
| Materialization outcome record | One durable result for a claimed allocation attempt | Coordinator has observed and reconciled the result |
| Allocation/accounting record | One physical allocation identity, including candidate, active, retiring or disposal-pending state | Confirmed non-RT disposal/reuse after all readers quiesce |
| Extension/cancellation result record | One asynchronous reservation-extension or cancellation outcome | Authoritative owner result is observed; any claimed allocation remains separately accounted |
| Disposal completion record | One disposal operation and its terminal result | Disposal is confirmed and the coordinator has consumed the result |
| Retirement/reader record | Existing retirement tickets, handoff/completion destinations and generation-bound leases | Existing retirement/lease release conditions are satisfied |

A logical capacity dimension is not automatically a separate physical allocation. If one preallocated record is transferred between states, count its backing storage once only after proving that the states cannot coexist and that the transfer cannot lose an outcome. If two records can coexist, both capacities are required.

Record-slot capacity and physical bytes are separate ledger dimensions. The backing storage for every table, pool, queue, status cell and metadata block is charged once by physical allocation identity in the byte ledger.

## 3. Permit and record retention by state

| Permit/allocation condition | Required retained capacity |
|---|---|
| Draft / rejected before issue | No permit or allocation slot is consumed |
| Issued, not claimed | Permit and issue-idempotency records remain; the pre-claim allocation-record and terminal-outcome capacity reservation remains attached to the permit |
| Claimed / allocator in flight | Permit, attempt, allocation-record reservation and materialization-outcome destination remain unavailable |
| OutcomeUnknown | Same full capacity as an in-flight claim remains charged; timeout does not free any record or byte reservation |
| Materialized | Permit result remains replay-safe; the reserved allocation record becomes the live allocation record; unconsumed materialization outcome remains until observed |
| FailedNoAllocation / Revoked | Terminal permit result and replay identity remain until safe compaction; unused byte extent returns once; unused allocation reservation may return only with definitive no-block evidence |
| OvershootObserved | Actual allocation identity/bytes, violation status and disposal path remain represented; publication is forbidden |
| DisposalPending | Allocation record, disposal operation identity and disposal completion destination remain reserved |
| Released | Allocation bytes/slot are released after confirmed disposal; replay tombstone remains only until the generation/request replay boundary is safely closed |

A successful materialization transfers the reserved allocation-record slot into the allocation lifecycle; it must not allocate a second bookkeeping slot after the physical allocation already exists. The physical byte charge transfers from permit maximum to actual allocation bytes under the same root accounting identity, as specified by the permit lifecycle contract.

## 4. Symbolic capacity model

Let D be the set of Standalone admission domains:

- sample decode, copy and replacement;
- project save, restore and migration;
- recording and Freeze capture;
- device and render-generation reconfiguration;
- MIDI topology and queue-generation replacement;
- runtime graph, FX and bounded voice/grain-pool replacement.

For each domain d:

- A_d = maximum simultaneously admitted root transactions in that domain.
- PM_d = maximum permit records retained per root, including terminal permit results that remain replayable.
- I_d = maximum distinct idempotency/replay records retained per root across issue, claim, extension, revoke, cancellation, materialization and disposal operations.
- W_d = maximum claimed attempts per root whose allocation result is in flight or unresolved.
- G_d = maximum pre-reserved allocation-record slots per root attached to permits that have not yet produced a definitive materialization/no-allocation result.
- Cmat_d = maximum materialization outcome records per root that may be outstanding or unconsumed.
- Cext_d = maximum extension-decision records per root that may be outstanding or unconsumed.
- Ccancel_d = maximum cancellation/revoke outcome records per root that may be outstanding or unconsumed.
- D_d = maximum disposal operations per root whose completion has not yet been consumed.

Additional global maxima:

- A_live_max = maximum materialized allocation records simultaneously in Candidate, Prepared, PublishPending, Active, Retiring or DisposalPending states across all owners. It includes allocations that outlive the root transaction that created them.
- D_persist_max = maximum concurrent disposal-completion obligations for long-lived allocations whose originating root has already closed.
- I_persist_max = maximum replay/idempotency records for disposal/release operations on allocations whose originating root has closed but whose allocation lifecycle remains live.
- RootMax = maximum admitted root transaction records across all domains.
- ReplayMax = maximum replay/idempotency records retained across all admitted roots.
- CompletionMax = maximum simultaneously outstanding completion records across all asynchronous boundaries.

The minimum separate-pool inequalities are:

- RootSlots >= Σ(d in D) A_d.
- PermitSlots >= Σ(d in D) (A_d × PM_d).
- IdempotencySlots >= Σ(d in D) (A_d × I_d) + I_persist_max.
- AttemptSlots >= Σ(d in D) (A_d × W_d).
- PreReservedAllocationSlots >= Σ(d in D) (A_d × G_d).
- MaterializationOutcomeSlots >= Σ(d in D) (A_d × Cmat_d).
- ExtensionOutcomeSlots >= Σ(d in D) (A_d × Cext_d).
- CancellationOutcomeSlots >= Σ(d in D) (A_d × Ccancel_d).
- AllocationRecordSlots >= A_live_max + PreReservedAllocationSlots.
- DisposalCompletionSlots >= D_persist_max + Σ(d in D) (A_d × D_d).

If completion classes share one physical pool and their lifetimes can overlap, the shared pool must cover the sum of the applicable materialization, extension, cancellation, disposal, publication, preparation and retirement completion maxima. The existing S_max, P_max, J_max, R_max and L_max obligations from the bounded-retirement proof remain in force. A shared pool may use a smaller bound only when a record-transfer/no-coexistence proof demonstrates that the same slot is safely reused; an assumed optimization is not a proof.

The equations count record identities, not byte sizes. Record backing bytes must additionally be included in the global byte ledger using the actual bounded layout, alignment and allocator overhead. No record stride or byte total is selected here.

## 5. Replay retention is a capacity problem

Stable operation IDs make retries idempotent, but they do not by themselves bound storage. If every distinct request result is retained forever, I_d and ReplayMax can grow without limit even when only a small number of workers are active at once.

A finite proof therefore requires one of the following bounded protocol properties:

1. A finite enforced maximum number of distinct operations admitted during each root generation; or
2. A monotonic per-generation operation sequence / compaction watermark, combined with generation fencing that makes every compacted older identity permanently stale rather than a new request.

The selected implementation may use another mechanism, but it must prove the same properties:

- identical retries inside the replayable range return the original result without consuming another slot;
- conflicting payloads under one identity are rejected and cannot mutate accounting;
- compaction cannot occur while a worker, producer, callback or child operation may still return an old result;
- a late result below the committed watermark or from a retired generation is rejected as stale and cannot recreate a permit or release a new allocation;
- root IDs/generations are never reused in a way that aliases a prior operation;
- wall-clock TTL alone is not sufficient evidence while an old worker or message may still be live.

If no finite operation-count or safe-compaction/fencing rule is established, the idempotency-record capacity proof remains OPEN. The system must backpressure new work rather than evict a result that may still be replayed.

## 6. Admission and asynchronous-boundary ordering

1. Root admission reserves its root record and the bounded child-operation envelope against the shared coordinator.
2. Permit issue reserves a permit record and issue-idempotency result before the issue result is exposed.
3. Before claim, the coordinator reserves the attempt record, allocation/accounting slot and materialization terminal-outcome destination required by the existing permit contract.
4. The worker starts only after a successful claim. The worker never allocates a bookkeeping record or chooses a new attempt identity after an ambiguous acknowledgement.
5. Materialization, extension, cancellation and disposal each write to a destination reserved before their asynchronous boundary. No result is dropped, overwritten or left dependent on an unbounded retry queue.
6. The coordinator consumes the result once, transfers the relevant record/byte ownership, and retains replay data until the safe compaction condition is met.
7. Disposal completion is consumed before allocation bytes/records and the corresponding disposal/idempotency state can be released.
8. Root close seals new child work first. Every materialized allocation must either remain explicitly root-owned (in which case the root cannot close) or be transferred to a durable domain owner with its allocation/disposal identity preserved. The root cannot release its record or replay state while any permit, attempt, unknown outcome, lease, untransferred allocation, retirement ticket or completion remains live. Replay records for transferred allocations' later disposal/release remain covered by I_persist_max.

All ledger mutation and record compaction remain non-real-time responsibilities. Audio render and MIDI/device callbacks never claim permits, reserve records, wait for capacity, retry outcomes, compact tombstones, allocate or free.

## 7. Capacity exhaustion and fail-closed behavior

| Exhausted dimension | Required behavior |
|---|---|
| Root or child-operation slots | Reject/defer the new root/child before work starts |
| Permit or idempotency slots | Do not issue a permit; do not evict a replayable result |
| Attempt or materialization-outcome slots | Do not claim/start the allocator attempt |
| Pre-reserved allocation-record slot | Do not claim the permit; no physical allocation begins |
| Extension/cancellation result slots | Do not cross the asynchronous boundary; retain the prior admitted state |
| Allocation-record slots | Reject the materialization before allocation, or keep the existing candidate/runtime authoritative |
| Disposal-completion slots | Do not dispatch a disposal whose result cannot be represented; retain bytes and ownership |
| Shared completion pool | Reject/defer the producer operation before publication/claim; never block render or overwrite another owner's record |

An OutcomeUnknown record is not reclaimable by timeout. A stalled reader or collector keeps its own lease/retirement/completion capacity occupied. Backpressure may reduce availability, but early release, lost completion, double decrement or render-thread waiting is forbidden.

## 8. Required overlap and owner-gated behavior

The capacity envelope must cover the existing required overlaps: recording with Freeze/save, Freeze with save, sample replacement with old readers, device reconfiguration with an old callback, MIDI reconnect with old producer/consumer generations, and restore while the prior runtime remains active.

Global Freeze remains one root transaction with four layer participants. Capacity planning must account for all four candidate snapshot/materialization and abort/disposal obligations that may coexist. This is a conservative resource bound only; it does not choose successful-subset versus all-or-nothing publication. AC-AUD-028 remains owner-gated.

The multiple-open-document policy remains owner-gated. Until it is decided, no concurrent-document maximum is inferred from the one-root examples in this audit.

## 9. Domain evidence register

| Domain / capacity | Required evidence source | Enforcement point | Current state |
|---|---|---|---|
| A_d — simultaneous roots | Approved document/session policy and bounded coordinator configuration | Root admission | OPEN |
| PM_d/G_d — permits and pre-reserved allocation records | Bounded decode/copy/chunk policy and per-operation allocation inventory | Permit issue/claim | OPEN |
| I_d/I_persist_max — replay/idempotency retention | Bounded operation sequence or safe compaction watermark plus producer/worker generation fencing, including disposal identities after root transfer | Issue/terminal-result compaction and persistent-allocation disposal | OPEN |
| W_d — claimed attempts | Bounded worker/attempt admission and allocator-call ownership | Permit claim | OPEN |
| Cmat_d/Cext_d/Ccancel_d — outcome records | Enumerated async boundaries and maximum in-flight operations | Before each async boundary | OPEN |
| A_live_max — live allocation records | Bounded asset, runtime, recording, Freeze, queue and render-generation inventories | Materialization admission and ownership transfer | OPEN; Q-T07/Q-T15/Q-T16 evidence applies |
| D_d/D_persist_max — disposal completions | Bounded collector/disposal scheduling and retirement inventory | Before disposal dispatch | OPEN |
| Shared CompletionMax | Coexistence analysis across all completion classes and record-transfer proof | Root admission / child admission | OPEN |
| R_max/S_max/P_max/J_max/L_max | Bounded-retirement and Standalone concurrency-envelope evidence | Structural publication / reader registration | OPEN |

No API callback serialization, worker count, allocator property, queue primitive, retry timeout, record layout, numeric capacity or memory budget is inferred. Q-T07 still requires separately authorized reference-machine evidence. Opaque decoder-private workspace remains a Q-T16 evidence gap.

## 10. Planned validation fixtures — not executed

| Fixture | Requirement linkage | Scenario | Required oracle |
|---|---|---|---|
| RES-MAT-18 | GS-NFR-005/008 | Permit or idempotency table reaches its enforced capacity | New issue is rejected before a permit becomes visible; no replayable result is evicted |
| RES-MAT-19 | GS-NFR-001/005/008 | Allocation-record slot unavailable before claim | Claim/allocator start is rejected; no physical block is created |
| RES-MAT-20 | GS-NFR-001/005/008 | Materialization outcome slot unavailable | Worker attempt is not started; every admitted attempt has a reserved terminal destination |
| RES-MAT-21 | GS-NFR-001/005/008; GS-ARC-006/007 | Parallel child permits approach the root/global record envelope | Aggregate record and byte use remains within admitted maxima; next child is rejected before claim |
| RES-MAT-22 | GS-NFR-005/008 | OutcomeUnknown persists while retries and cancellation arrive | Permit, attempt, allocation reservation, outcome record and byte maximum remain charged; no timeout release or replacement attempt |
| RES-MAT-23 | GS-NFR-005/008; GS-SMG-001…021; GS-PRS-001…009 | Duplicate terminal result within the replayable range | Original result is returned; no new slot or second ledger mutation occurs |
| RES-MAT-24 | GS-NFR-005/008 | Stale operation arrives after generation fencing/compaction | It is rejected as stale and cannot recreate a permit or release a reused allocation |
| RES-MAT-25 | GS-NFR-005/008; GS-PRS-001…009 | Terminal-result compaction at root close | Compaction occurs only after all producers/workers/children are fenced and terminal outcomes are consumed |
| RES-MAT-26 | GS-NFR-005/008; GS-SMG-001…021; GS-PRS-001…009 | Materialized allocation outlives its root transaction | Allocation record and physical bytes transfer to the persistent owner and remain charged until disposal |
| RES-MAT-27 | GS-NFR-001/005/008 | Disposal-completion capacity is saturated | No untrackable disposal is dispatched; allocation remains charged and render never waits |

These are design fixtures only. They are not formal acceptance IDs, executed tests, benchmark authorization or implementation evidence.

## 11. Disposition and non-claims

The permit lifecycle is now connected to a symbolic record-capacity model. This closes the documentation gap between single-use permits and the finite storage needed to represent their asynchronous outcomes, but it does not establish numeric maxima or implementation correctness.

Before implementation readiness, every OPEN row in §9 needs an evidence-backed maximum and a named enforcement point. The replay/compaction rule is a prerequisite for a finite idempotency table. The persistent allocation-record bound must be reconciled with Q-T07/Q-T15/Q-T16 and the global resource ledger. Shared completion-pool reductions require an explicit no-coexistence/record-transfer proof.

DEC-025, DEC-042 and DEC-043 remain unchanged. AC-AUD-028 and multiple-open-document policy remain owner-gated. The 7/66 documentary readiness snapshot and 124/124 R1 acceptance/release-gate traceability are unchanged. No readiness gate is closed.

No code, DSP, Plugin Shell, UI, AU/VST3 host research or implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution or PR merge was performed.


## 12. Capacity evidence and enforcement matrix — 2026-11-29

The cross-domain source/evidence/enforcement mapping is maintained in [PHASE3_CAPACITY_EVIDENCE_AND_ENFORCEMENT_MATRIX.md](PHASE3_CAPACITY_EVIDENCE_AND_ENFORCEMENT_MATRIX.md). It maps each Standalone domain's symbolic maxima to the evidence class, pre-boundary enforcement point, fail-closed behavior and planned fixture.

**Symbol reconciliation:** this proof now uses A_d, matching the Standalone Admission Concurrency Envelope. The former T_d label described the same maximum number of simultaneously admitted root transactions; it was not a separate capacity dimension and must not be counted or multiplied again. PM_d remains distinct from P_d (permit records versus publication-result records).


## 13. Replay compaction and generation-fencing protocol — 2026-11-29

The detailed contract is in [PHASE3_REPLAY_COMPACTION_AND_GENERATION_FENCING_AUDIT.md](PHASE3_REPLAY_COMPACTION_AND_GENERATION_FENCING_AUDIT.md). It refines §5 without selecting a concrete token ABI or implementation:

- Each side-effecting operation is keyed by domain, owner namespace, root ID/generation, bounded producer slot/epoch, monotonic non-wrapping sequence and operation kind; a canonical payload digest distinguishes an identical retry from conflicting identity reuse.
- For each domain, `I_d >= I_control_d + Σ B_{d,k}`, where `K_d` is the bounded number of replay namespaces and `B_{d,k}` is each namespace's retained sequence window. The existing global IdempotencySlots inequality and `I_persist_max` remain unchanged.
- Compaction advances only over a contiguous prefix whose outcomes are terminal and consumed, whose producer has acknowledged no further retries or whose epoch is retired, and whose completion writers are definitively unable to touch reused storage.
- An unresolved/unknown outcome, unconsumed result, lower sequence gap or unfenced writer blocks the watermark. TTL alone is not a reclamation condition.
- A compacted sequence/retired epoch is rejected as stale before ledger mutation. Sequence wrap and identity reuse are forbidden.
- Live allocations transfer their later disposal identity to the persistent owner namespace before root replay state is reclaimed.

Added RES-REPLAY-01…09 as planned fixtures only. `K_d`, `B_{d,k}`, acknowledgement semantics, worker-fence evidence and persistent-owner maxima remain OPEN. No numeric window, timeout, worker model, queue, synchronization primitive or token ABI is selected; no readiness gate is closed.

## 14. Record coexistence and permit/allocation slot transfer — 2026-11-30

The [Completion Record Lifetime Coexistence and Shared-Pool Transfer Proof](PHASE3_COMPLETION_RECORD_LIFETIME_COEXISTENCE_AND_SHARED_POOL_TRANSFER_PROOF.md) defines the conditions under which the permit, attempt, materialization outcome, allocation record, replay tombstone and disposal destination may share storage.

- A claimed permit remains charged while the allocator may still act or its outcome is unknown. The attempt's execution capacity X_d is not replaced by a metadata-slot alias.
- A permit envelope may include a pre-reserved materialization-result field, but the result remains immutable and retained until its consumer/reconciliation obligations complete.
- Permit-to-allocation in-place transfer is conditional on definitive allocator outcome, exact writer fencing, result consumption/reconciliation, a complete ResourceID/actual-extent/disposal representation and separately retained replay identity.
- If the permit payload and allocation record must coexist, both slots are reserved. A future transfer does not remove the Prepare/Validate overlap.
- Cw_d, typed materialization/extension/cancellation outcomes, I_d/I_persist_max and D_d remain separate capacity dimensions unless a concrete composite/in-place proof establishes their exact lifetime relation.

RES-COEX-01/04/05/14/15 are planned cross-checks only. No token ABI, record layout, numeric maximum or implementation is selected.
