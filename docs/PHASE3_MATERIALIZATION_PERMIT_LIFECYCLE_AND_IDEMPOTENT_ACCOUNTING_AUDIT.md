# Phase 3 Materialization Permit Lifecycle and Idempotent Accounting Audit

**Version:** 0.2 — bounded record-capacity integration (2026-11-29)  
**Status:** Proposed architecture contract; no allocator API, token ABI, synchronization primitive, queue, numeric capacity or implementation is approved.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 host engineering and research remain deferred.  
**Authority:** DEC-025/028/042/043; GS-NFR-001/005/008; GS-SMG-001…021; GS-PRS-001…009; IF-03/05/06/07/11.  
**Related contracts:** Reservation-Enforced Materialization Audit; Resource Coordinator Admission Transaction Audit; Memory Admission and Render Capacity Audit; Threading and Ownership; Interface Contracts.

## 1. Finding and objective

The pre-allocation contract establishes that every project-owned allocation must consume a permit derived from an admitted root reservation. It does not yet define the permit's complete lifecycle or the behavior of retried, duplicated, delayed, cancelled or stale transition messages.

Without those rules, a retry after a lost acknowledgement could consume the same permit twice; a duplicate release could decrement the ledger twice; and cancellation racing an allocator call could return capacity while a physical block still exists. The permit therefore needs a single-use state machine, stable operation identities, reserved accounting/completion records and an explicit separation between permit completion and allocation lifetime.

This audit defines those rules without selecting a concrete token representation, allocator, synchronization algorithm or thread.

## 2. Identity and accounting scope

A permit is a one-time authorization for **one project-owned physical allocation identity** (or one independently bounded output chunk). It is not a reusable byte budget and does not authorize an arbitrary number of allocations.

The logical identity set is:

- **Root transaction ID + root generation:** identifies the admitted envelope and rejects stale child work.
- **Permit ID:** identifies one single-use allocation authorization.
- **Issue request ID:** makes permit issuance replay-safe.
- **Attempt ID:** identifies the one worker attempt allowed to claim the permit.
- **Allocation ID:** identifies the resulting physical allocation independently of its pointer/address; address reuse must not alias an older allocation.
- **Extension request ID:** makes a root-reservation extension or replacement-permit request replay-safe.
- **Disposal operation ID:** identifies completion of disposal for one allocation generation.

These are logical identities, not approved public types or ABI. Their record storage, generation validation and completion capacity are bounded non-RT resources.

Before a permit can be claimed, the coordinator must already have capacity for its permit record, one allocation/accounting record and one terminal outcome/completion record. If those records cannot be reserved, the permit is not claimable and no allocation may begin. This avoids allocating a block that cannot subsequently be represented in the ledger.

For chunked decode/copy, each independently materialized chunk receives its own permit and allocation identity. A partially completed multi-chunk operation is represented by the successful chunk allocations plus the remaining permits; it is never reported as “no allocation” merely because the overall job failed.

## 3. Permit state machine

| Permit state | Meaning and accounting | Allowed transition |
|---|---|---|
| Draft | No byte or record capacity is held | Issued or Rejected |
| Issued | A maximum extent is carved out of the root's unmaterialized reservation; record/completion capacity is held | Claimed or Revoked |
| Claimed | One attempt ID owns the right to perform the allocation; the full maximum remains charged while the allocator call may be in flight | Materialized, FailedNoAllocation, OutcomeUnknown or OvershootObserved |
| Materialized | Allocation success and actual extent are bound to the preassigned allocation identity; the permit is terminal and the separate allocation lifecycle begins | Terminal for permit |
| FailedNoAllocation | The owner has definitive evidence that this attempt created no block; its unused permit extent returns to the root exactly once | Terminal for permit |
| Revoked | An Issued permit was revoked before any claim; no worker can still allocate from it; its unused extent returns to the root exactly once | Terminal for permit |
| OutcomeUnknown | The attempt may have materialized a block but no definitive result is available; full maximum and record capacity remain charged and unavailable for reuse | Reconciliation to Materialized, FailedNoAllocation or OvershootObserved |
| OvershootObserved | A backend reports an extent above the permit; actual observed bytes are recorded as a contract violation, publication is forbidden and disposal is required | Terminal for permit; allocation disposal continues separately |

Required transition rules:

1. **Issue:** only against a live root generation with sufficient unmaterialized reservation and record capacity. The maximum extent is immutable after claim.
2. **Claim:** only once. The same attempt ID may retry the claim request and receive the recorded result; a different attempt ID is rejected.
3. **Materialize:** the successful result must match the permit's root generation, owner, category and preassigned allocation identity. The actual extent must not exceed the permit maximum.
4. **Fail:** FailedNoAllocation is valid only when the allocator definitively created no block. Partial output must be reported as one or more materialized allocations, not as a clean allocation failure.
5. **Unknown outcome:** a lost worker/acknowledgement or ambiguous allocator result does not imply failure. Keep the full permit charged and reconcile with its owner; do not issue a replacement attempt against the same permit.
6. **Overshoot:** never clamp the observed extent to the permit maximum or pretend the invariant held. Record actual physical bytes, mark the admission violation, prohibit publication and dispose off RT.
7. **Revoke:** only an unclaimed Issued permit can be revoked directly. A Claimed permit requires cancellation coordination and a definitive worker outcome.

A Materialized permit does not mean the resulting allocation is active or releasable. Permit state and allocation lifetime are separate state machines.

## 4. Allocation lifecycle after materialization

The allocation record continues under the Resource Coordinator lifecycle:

| Allocation state | Required rule |
|---|---|
| Candidate | Physical bytes are charged; owner is the non-RT preparer; publication is not yet allowed |
| Prepared | Contents and metadata are valid and reconciled; bytes remain charged |
| PublishPending | Bounded publication and retirement destinations are reserved; bytes remain charged |
| Active | The same allocation identity is runtime-owned; publication adds no second charge |
| Retiring | Old generation remains charged while any reader/callback/serializer may retain it |
| Aborting | Unpublished candidate cannot publish; its owner must dispose it |
| DisposalPending | Readers are quiescent and non-RT disposal/reuse is in progress; bytes remain charged until completion |
| Released | Disposal/reuse is confirmed and the physical-byte charge is removed exactly once |

A published Active allocation cannot be freed by cancellation. It must pass through a later generation-safe replacement/retirement path. An unpublished candidate follows Aborting → DisposalPending → Released.

## 5. Replay-safe and idempotent ledger operations

The coordinator is the single non-RT linearization authority. Replaying an identical operation must return its recorded outcome without repeating a charge or release. Reusing an identity with different payload is a conflict, not a new operation.

| Operation | Idempotency identity | Required replay behavior |
|---|---|---|
| Issue permit | Root ID/generation + issue request ID | Same request and fields return the same permit; changed fields are rejected |
| Claim permit | Permit ID + attempt ID | Same attempt returns its existing claim/result; another attempt cannot claim it |
| Materialization result | Permit ID + attempt ID + allocation ID | Identical result is acknowledged once; conflicting extent/identity is quarantined for reconciliation and never double-counted |
| Failed-no-allocation result | Permit ID + attempt ID | Same definitive result returns the existing terminal outcome; capacity is returned once |
| Revoke | Permit ID + revoke operation ID | Repeated revoke returns the same terminal state; a Claimed permit is not silently revoked |
| Reservation extension | Root generation + extension request ID | Identical retry returns the same admission decision; changed amount/category is rejected; no allocation occurs before acceptance |
| Disposal/release | Allocation ID + allocation generation + disposal operation ID | Repeated completion reports AlreadyReleased; it never decrements bytes or capacity again |
| Cancellation | Root/child generation + cancellation operation ID | Repeated cancellation preserves the same outcome; it does not release in-flight or materialized resources early |

A duplicate with a stale generation must be rejected or reported as already terminal without mutating the current generation. A stale release must never affect a new allocation that happens to reuse the same address or storage slot.

If a duplicate completion has conflicting contents, the coordinator must not choose whichever value arrived last. It retains the conservative charge, marks the record for non-RT reconciliation and prevents publication/release until the discrepancy is resolved.

## 6. Cancellation and race ordering

| Race point | Required behavior |
|---|---|
| Issued, not claimed | Revoke the permit; return its unused extent once; a later claim is rejected |
| Claimed, allocator call may be running | Mark cancellation requested, but keep the full permit charged; wait for a bounded owner outcome |
| Claimed, outcome cannot be proven | Enter/remain OutcomeUnknown; no reuse, release or replacement attempt against that permit |
| Materialized unpublished candidate | Invalidate publication, dispose the allocation off RT, wait for relevant readers/quiescence, then release |
| PublishPending | Consume the reserved publication result; if accepted, use normal Active/Retiring lifecycle; if rejected, abort/dispose the candidate |
| Active or Retiring | Cancellation alone cannot free it; use the normal generation-safe retirement and quiescence protocol |

Cancellation invalidates future work/publication; it is not evidence that an allocator call stopped or that memory was freed. Render and MIDI/device callbacks never perform cancellation cleanup, wait for an acknowledgement or mutate the ledger.

## 7. Root-envelope conservation and close conditions

For each root transaction and resource category, the compliant-path byte ledger is:

Committed = UnissuedRootRemainder + Σ(InFlightPermitMaximum) + Σ(LiveMaterializedAllocationBytes) + OtherCommittedReservations

- Issuing a permit moves its maximum from the unissued root remainder into the in-flight permit term; it does not increase total committed bytes.
- Materialization replaces the permit maximum with the actual live allocation extent. Any unused difference returns to the root remainder exactly once while the root remains open.
- A definitive no-allocation failure or unclaimed revoke returns the permit maximum to the root remainder exactly once.
- Disposal removes actual allocation bytes only after disposal/reuse is confirmed.
- A reported overshoot is recorded at its actual observed extent as an admission-contract violation; it is never hidden by clamping the accounting value.

The root's unused unmaterialized remainder may be released only after its materialization phase is sealed, no child can issue/extend work, and all Issued/Claimed/OutcomeUnknown permits have terminal outcomes. Materialized allocations, reader leases, retirement credits and completion records retain their own charges after the unused remainder is released. The root transaction itself is not Released while any owned allocation, lease, job or retirement/completion obligation remains live.

All byte arithmetic and count conversions use checked wide operations. Permit records, allocation records, lease records and completion slots remain separate bounded capacity dimensions; their capacity must be admitted before the asynchronous boundary that needs them.

## 8. Traceability and planned validation fixtures — not executed

| Fixture | Requirement linkage | Scenario | Required oracle |
|---|---|---|---|
| RES-MAT-09 | GS-NFR-005/008 | Duplicate Issue/Claim retry | Identical request/attempt returns one permit/claim; conflicting payload or second attempt cannot spend the same extent |
| RES-MAT-10 | GS-NFR-001/005/008 | Concurrent child workers under one root | Disjoint permits cannot exceed the root envelope; record/completion capacity is reserved before claim |
| RES-MAT-11 | GS-NFR-005/008; GS-SMG-001…006 | Allocator failure with definitive no-block result | Permit extent returns to the root once; duplicate failure acknowledgement causes no second ledger decrement |
| RES-MAT-12 | GS-NFR-001/005/008; GS-PRS-001…009 | Cancellation races a claimed allocation / worker outcome is unknown | Full extent remains charged until definitive reconciliation; no premature retry, release or publication |
| RES-MAT-13 | GS-NFR-005/008; GS-SMG-001…021; GS-PRS-001…009 | Duplicate/conflicting materialization completion | Identical replay is idempotent; conflicting extent/identity is quarantined and cannot double-count or publish |
| RES-MAT-14 | GS-NFR-005/008; GS-SMG-001…021 | Duplicate or stale allocation release | One allocation generation is released once; stale token/address reuse cannot release a newer allocation |
| RES-MAT-15 | GS-NFR-001/005/008; GS-SMG-001…021; GS-PRS-001…009 | Partial chunked decode/copy failure | Each successful chunk remains charged under its own identity until disposal; failed chunk does not erase earlier allocations |
| RES-MAT-16 | GS-NFR-005/008; GS-ARC-006/007; GS-PRS-001…009 | Root close with outstanding permit, lease, job or retirement/completion record | Close/release is rejected or deferred until all child obligations are terminal; unused remainder is released once |
| RES-MAT-17 | GS-NFR-005/008; GS-SMG-001…006; GS-PRS-001…009 | Duplicate extension request and stale-generation replay | Same extension ID returns one decision; conflicting replay/stale generation cannot expand or spend the envelope |

These are design fixtures only. They are not formal AC IDs, executed tests, benchmark authorization or proof of a concrete implementation.

## 9. Disposition and open evidence

This contract strengthens the existing pre-allocation permit, Resource Coordinator, Threading/Ownership and memory-ledger proposals. It selects no token ABI, allocator, worker model, lock/atomic primitive, queue topology, record capacity, numeric memory budget or retry timeout. A concrete implementation must still prove that every state record and completion path is pre-reserved and that OutcomeUnknown cannot be silently treated as failure.

DEC-025/042 payload obligations, DEC-043 Standalone-first scope and AC-AUD-028's separate Global Freeze owner gate remain unchanged. Q-T07/Q-T15/Q-T16, finite concurrency maxima, opaque decoder workspace and all readiness gates remain open. No gate is closed by this document.

No code, DSP, Plugin Shell, UI, AU/VST3 host research or implementation, benchmark, hardware test, Phase 5 execution, process-memory measurement or PR merge was performed or authorized.


## 10. Bounded permit and completion-record capacity — 2026-11-29

The symbolic capacity proof is in [PHASE3_BOUNDED_PERMIT_AND_COMPLETION_RECORD_CAPACITY_PROOF.md](PHASE3_BOUNDED_PERMIT_AND_COMPLETION_RECORD_CAPACITY_PROOF.md).

It adds separate maxima for root records, permit records, idempotency/replay records, claimed attempts, pre-reserved allocation records, materialization/extension/cancellation outcomes, live allocation records and disposal completions. It also identifies a finite replay-retention/compaction rule as a prerequisite: stable IDs alone do not bound terminal-result storage.

RES-MAT-18…27 are planned fixtures only. No numeric capacity, replay TTL, compaction algorithm, worker model or record layout is selected. OutcomeUnknown remains fully charged; root closure and record reclamation require generation fencing and terminal-observation evidence.


## 9. Replay compaction and epoch retirement — 2026-11-29

The replay-retention contract is detailed in [PHASE3_REPLAY_COMPACTION_AND_GENERATION_FENCING_AUDIT.md](PHASE3_REPLAY_COMPACTION_AND_GENERATION_FENCING_AUDIT.md).

- Operation identity includes root generation, producer slot/epoch, monotonic sequence, operation kind and payload digest; retries preserve the original identity.
- The coordinator advances a per-epoch contiguous watermark only after authoritative outcome reconciliation, result consumption, retry closure/epoch retirement and proof that no old writer can touch a completion destination being reused.
- Out-of-order completion cannot skip a lower gap. OutcomeUnknown, cancellation races, unconsumed results and live worker writers retain their records.
- After compaction, requests at/below the committed floor or from a retired epoch are rejected as stale; they never recreate permits or affect a reused allocation.
- Root close transfers live allocation disposal identity to the persistent owner namespace before root-local replay records are reclaimed.

RES-REPLAY-01…09 are planned only. No TTL, retry timeout, sequence width, worker fence mechanism or numeric replay window is selected.

## Identity propagation cross-reference — 2026-11-30

Use the [Cross-Domain Reservation Identity Propagation Audit](PHASE3_CROSS_DOMAIN_RESERVATION_IDENTITY_PROPAGATION_AUDIT.md) as the cross-domain parent/generation map for this permit state machine.

A PermitID remains bound to one RootID/RootGeneration, ReservationID/Generation, owner/category, preassigned ResourceID/Generation and one AttemptID. The canonical operation tuple and payload digest govern idempotent request replay; a local RequestID, if present, is only a stable handle. The completion destination and writer capability are separate identities. Permit terminalization does not release the materialized ResourceID, and duplicate/stale release cannot affect a newer ResourceGeneration.

This is terminology/traceability alignment only. It selects no token ABI, allocator, sequence width, retry timeout, executor, record layout or numeric capacity.
