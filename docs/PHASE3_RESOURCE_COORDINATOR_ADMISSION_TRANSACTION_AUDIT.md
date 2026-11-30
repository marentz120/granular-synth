# Phase 3 Resource Coordinator Admission Transaction Audit

**Version:** 0.3 — materialization permit lifecycle and idempotent accounting (2026-11-29)  
**Status:** Proposed architecture contract; requires review. No implementation, numeric process-memory budget, allocator, queue primitive or product behavior is approved.  
**Execution scope:** macOS Standalone only under DEC-043. AU/VST3 implementation and host research remain deferred.  
**Authority:** DEC-017/020/025/028/040/042/043; IF-01/03/05/06/07/09/11; GS-ARC-006/007; GS-MID-001…006; GS-SMG-001…021; GS-PRS-001…009; GS-NFR-001/005/008.  
**Related documents:** Materialization Permit Lifecycle and Idempotent Accounting Audit; Reservation-Enforced Materialization Audit; Memory Admission and Render Capacity Audit; Sample and State Lifecycle Specification; State I/O Scheduling and Peak Memory Admission Audit; Threading and Ownership Specification; Standalone Audio Rate, Decode and Resource Admission Audit.

## 1. Finding and objective

The current documents define sound local reservation rules for decoded samples, render generations, recording retention, Freeze, state save/restore and MIDI producer queues. They also require one global physical-memory ledger. The remaining architectural gap is the cross-domain transaction contract: how independent non-real-time workers obtain reservations against the same remaining headroom, how a multi-category request is admitted without partial charges, and how a reservation survives preparation, publication, reader use and retirement without being released too early or counted twice.

This audit defines a framework-independent **Resource Coordinator** as the single serialized admission authority for the shared ledger. It coordinates reservations and lifecycle accounting; it does not own DSP payloads, perform audio work, choose product behavior, or replace domain-specific lifecycle owners.

The purpose is to prevent:
- two independent subsystems spending the same unreserved headroom;
- a partially admitted resource bundle becoming active;
- releasing accounting while a candidate or retired allocation is still physically live;
- double-counting shared immutable payloads or counting aliases as copies;
- treating a logical lease, a physical allocation and a capacity reservation as the same resource;
- a render/MIDI callback acquiring a ledger lock, waiting for admission, allocating or freeing memory.

## 2. Coordinator boundary and accounting model

### 2.1 Serialized non-real-time authority

All admission mutations are linearized by one non-real-time ledger authority. This may be a dedicated coordinator context or a serialized non-RT service; this document does not select a thread, framework, mutex or queue implementation.

Loader, state-I/O, recording, Freeze, MIDI-device and device-configuration owners submit bounded admission requests from non-RT contexts. The coordinator:
1. validates the request identity and current ledger generation;
2. calculates the aggregate incremental requirement with checked arithmetic;
3. atomically reserves the complete request bundle or rejects it without leaving partial reservations;
4. issues a reservation token and records its category, owner, generation and accounting identity;
5. accepts prepare/reconcile/commit/retire/release transitions from the responsible non-RT owner.

The audio render thread and MIDI/device callback contexts never call the coordinator synchronously, acquire its ledger lock, wait for a token, mutate its ledger, allocate, resize or free. Their only interaction is through already prepared bounded commands, immutable payloads, generation tokens and bounded completion/observation channels.

### 2.2 Two resource dimensions

The ledger must distinguish at least:

**Physical allocation accounting**
- owned bytes that are already allocated;
- reserved-but-not-yet-materialized byte envelopes;
- distinct candidate, active and retiring generations that physically coexist;
- separately allocated queue/control/workspace/copy payloads.

**Capacity and retention accounting**
- pinned recording pages or protected frame ranges;
- reserved writable pages needed while readers retain older pages;
- fixed queue slots, grain/voice slots and other bounded capacities;
- any non-byte capacity whose exhaustion can invalidate an operation.

A lease on a page already in the recording pool does not add the page's bytes again, but it consumes retention capacity. A copied snapshot is a new physical allocation. A shared immutable sample referenced by several layers is counted once by physical allocation identity. A read-only alias, borrowed host/device buffer or pointer view is not a copy. Any materialized staging/conversion copy is charged separately.

Physical bytes and capacity reservations must not be collapsed into one scalar. A request can fit the byte budget but fail because retention or a fixed-capacity pool is unavailable.

### 2.3 Reservation request record

A request bundle records, at minimum:
- operation/request ID and caller-owned lifecycle generation;
- resource category and domain owner;
- upper-bound byte requirement and each non-byte capacity requirement;
- physical allocation identity or explicit shared-asset key where deduplication is valid;
- whether the amount is estimated, exact, reserved, materialized, active or retiring;
- cancellation/supersession generation and the completion state required before release.

No public ABI or concrete record layout is selected. Request records and ledger bookkeeping are non-RT data. Their own memory must be bounded and accounted by the coordinator implementation.

## 3. Transaction lifecycle

| State | Reservation/accounting rule | Permitted next state |
|---|---|---|
| Draft | No capacity is held | Reserved or Rejected |
| Reserved | Entire bundle is charged against shared headroom before materialization | Preparing or Rejected/Aborting |
| Preparing | Reservation remains charged while workers allocate/decode/copy off RT | Prepared or Aborting |
| Prepared | Actual sizes and required capacities have been reconciled; reservation remains charged | PublishPending or Aborting |
| PublishPending | Complete immutable payload and generation token are ready; reservation remains charged | Active or Aborting if publication is rejected before handoff |
| Active | The same accounting identity is now a live runtime allocation; no second charge is added at pointer publication | Retiring |
| Retiring | Bytes/capacity remain charged while readers, callbacks or serializers may still reference them | Released |
| Aborting | Candidate is unpublished or publication was rejected; reservation remains charged during disposal | Released after disposal/quiescence |
| Rejected | No partial reservation or active side effect was retained | Terminal |
| Released | Physical payload disposed or no longer owned, and all associated leases/capacity released | Terminal |

The coordinator must not equate **prepared**, **published**, **active**, **reader-free** and **destroyed**. These are separate lifecycle facts.

### 3.1 Atomic admission

A multi-category request is admitted as one ledger operation. The coordinator first computes the full incremental peak across all requested categories and all already-live/reserved transactions. If any required dimension cannot be admitted, it rejects the bundle and retains no partial charge. Independent per-feature budgets are prohibited because they can each spend the same apparent free headroom.

Checked wide multiplication/addition is performed before allocation. The final byte count must fit both the ledger's supported count type and platform size_t. Integer overflow, narrowing failure, unknown/unbounded request size or capacity exhaustion rejects before materialization.

### 3.2 Estimate-to-actual reconciliation

An estimate is a reservation ceiling, not permission to allocate beyond it. Reconciliation is safe only when materialization is already constrained by that ceiling:

- All project-owned allocations and capacity increases require a pre-materialization permit derived from the root transaction reservation. A post-allocation size check is not an admission mechanism.
- Actual use at or below the reservation is reconciled to exact physical allocations/capacities while preserving the same transaction identity. Reserved bytes become materialized bytes; they are not charged a second time.
- Unused reserved headroom may be released only after the owner confirms it was never materialized and no dependent operation relies on it.
- If a worker needs more than the remaining permit, it must request a reservation extension from the non-RT coordinator before the next allocation/growth. If denied, it aborts the unpublished candidate.
- Actual use above the reservation is expected to be prevented before materialization. If a backend has already allocated beyond the permit, that is an admission-contract violation: do not publish, record the overshoot, dispose off RT and retain accounting until disposal completes.
- No worker may silently allocate beyond its reservation, borrow untracked global headroom or rely on a future reconciliation to make an over-budget allocation safe.
- Where exact size is knowable before allocation, reserve the exact size rather than an estimate.

See [Reservation-Enforced Materialization Audit](PHASE3_RESERVATION_ENFORCED_MATERIALIZATION_AUDIT.md) for per-allocation permits, chunked output, moving-growth peak and opaque decoder-workspace rules.

### 3.2.1 Materialization-permit invariants

- A permit is a bounded sub-allocation of an already admitted root reservation; it does not create a second spendable budget or a second physical-byte charge.
- Each permit is tied to the parent transaction, resource category, generation and intended allocation identity/maximum extent. The concrete token layout remains an implementation choice.
- For variable-size output, every chunk/growth step is covered before materialization. An unbounded append-until-EOF path is not admissible.
- Moving reallocation is charged as old + new + any separate workspace until the old block is disposed; in-place growth is not assumed without target-specific evidence.
- Known alignment, guard and allocator overhead is included in the permit. Unknown platform/library-owned workspace remains explicit and prevents a complete process-memory-bound claim until characterized.
- Permit acquisition, extension, allocation and disposal remain non-RT. Render and MIDI/device callbacks never consult the coordinator or materialize storage.

### 3.2.2 Permit lifecycle, replay safety and record reservation

The detailed state machine is maintained in [PHASE3_MATERIALIZATION_PERMIT_LIFECYCLE_AND_IDEMPOTENT_ACCOUNTING_AUDIT.md](PHASE3_MATERIALIZATION_PERMIT_LIFECYCLE_AND_IDEMPOTENT_ACCOUNTING_AUDIT.md). The coordinator contract is:

- A permit is a single-use sub-allocation for one physical allocation identity or bounded chunk, tied to root transaction ID/generation, owner, category and maximum extent. It is not a reusable worker budget.
- Permit issuance reserves the permit record, allocation record and terminal completion capacity needed to represent the result. If that bounded record capacity is unavailable, no claim/allocation may begin.
- Permit states are Draft → Issued → Claimed → Materialized, FailedNoAllocation or OutcomeUnknown; Issued may instead become Revoked only before claim. An observed overrun is recorded as OvershootObserved and cannot be published. OutcomeUnknown retains the full maximum charge.
- Claim is single-attempt. A retry with the same attempt ID returns the existing outcome; a different attempt cannot claim the permit. The permit maximum is immutable after claim.
- Identical Issue/Claim/Materialize/Fail/Revoke/Extend/Cancel/Release operations are idempotent by stable request identity. A replay with conflicting fields or a stale generation is rejected/quarantined without a second ledger mutation.
- A definitive no-allocation result returns the unused permit extent to the root once. Successful materialization replaces the permit maximum with the actual allocation extent under the same accounting identity; unused difference returns to the root once. The allocation remains charged through its independent Candidate/Prepared/PublishPending/Active/Retiring/Aborting/DisposalPending/Released lifecycle.
- Cancellation cannot revoke a Claimed permit or release a possibly materialized block. A claimed worker must return a definitive outcome; an unpublished materialized candidate is disposed off RT, while a published allocation follows normal retirement/quiescence.
- A duplicate/stale release cannot decrement bytes, leases or capacity twice or affect a new allocation that reuses an address/slot. Conflicting completion data retains the conservative charge pending non-RT reconciliation.

For each root/category, Committed = UnissuedRootRemainder + InFlightPermitMaximum + LiveMaterializedAllocationBytes + OtherCommittedReservations. Permit transitions move charge between terms; they do not create or erase it. The unused root remainder may be returned only after materialization is sealed and no child can issue/extend work. Allocation bytes and leases remain charged independently until their own terminal lifecycle completes.

No concrete token ABI, allocator, synchronization primitive, queue, retry timeout, record size or numeric capacity is selected. All coordinator mutations remain non-RT.

### 3.3 Publication and accounting continuity

Before publication, the domain owner must have:
- a complete immutable candidate payload;
- validated bounds, metadata and generation;
- all required queue/slot/retention resources;
- a bounded publication path with known capacity;
- a retirement path that can accept the old generation, or a pre-publication backpressure/rejection result.

The coordinator's reservation remains charged across the safe-point publication. Publication changes the ownership/lifecycle state of the same allocation identity; it does not create a second physical-memory charge. The audio thread performs only the already specified bounded swap/activation. A bounded completion record lets the non-RT coordinator observe whether publication was accepted/applied; it is not an audio-thread callback into the ledger.

A publication rejection, stale generation or full structural-command queue leaves the prior active runtime authoritative. The candidate remains owned by the preparer until disposed off RT; only then may its reservation be released.

After successful publication, the previous generation remains charged as retiring until every relevant reader/callback/serializer has relinquished it and non-RT destruction or reuse is complete. A pointer swap alone is not a release event.

### 3.4 Cancellation, supersession and rollback ordering

For an unpublished candidate:
1. mark the request cancelled/superseded in the non-RT coordinator;
2. prevent further preparation/publication for that generation;
3. cancel or join non-RT preparation according to its bounded worker contract;
4. dispose every materialized candidate allocation and release any leases after readers are quiescent;
5. release the reservation and record the terminal reason.

For a candidate already published, cancellation cannot simply release its reservation or reclaim its memory. It requires a later generation-safe structural transition and the ordinary retirement/quiescence path.

Rollback is not performed by the audio thread. No destructor, allocator, blocking wait, file operation or ledger mutation is moved into render to make rollback appear immediate.

## 4. Domain integration matrix

| Domain operation | Reservation bundle includes | Activation/commit boundary | Release condition |
|---|---|---|---|
| Sample load/replacement | decoded payload, guard/metadata, optional analysis, conversion workspace, shared-asset identity | complete immutable sample accepted at the engine safe point | candidate disposed on failure; old sample only after all voices/grains release it |
| Device/render generation | maximum-block scratch, working planes, rate-dependent prepared state, bus-layout storage | device lifecycle has quiesced old generation and new complete generation is accepted | old callbacks/readers quiescent and old generation destroyed off RT |
| MIDI topology/reconnect | every producer queue slot, aligned event stride, control/parser/recovery storage and generation overlap | all candidate queues prepared before producer callbacks are enabled | old producers quiescent and audio consumer has relinquished old records |
| Recording | ring/pool bytes, writable headroom and bounded metadata | recorder generation is prepared before activation | recording committed/exported or disposed; leases released only after readers finish |
| Freeze | source-retention lease or copy pages, immutable snapshot, crossfade/workspace if separately allocated | one prepared bounded transaction at an audio safe point | snapshot no longer referenced/persisted and source leases/readers are released |
| State save | coherent snapshot handles, retention leases, manifest/chunk staging, actual serializer/codec/digest workspaces | persistence-specific completion, not an audio-runtime pointer swap | serializer/reader finished or failed; leases and staging disposed |
| State restore | old runtime + candidate runtime + decode/conversion/migration staging + required embedded payloads | one complete validated candidate graph at the documented safe point | candidate disposal on pre-commit failure; old runtime after all readers release it |
| Grain/voice runtime pools | fixed pool slots, tables and generation-specific working storage | complete render generation prepared before activation | generation retirement after no voice/grain/callback can reference it |

This matrix does not add a product feature or change a domain's source-of-truth lifecycle. Domain specifications remain authoritative for payload semantics; this document defines only their shared admission and accounting boundary.

## 4.1 Retention-lease identity, capacity and release

The coordinator must account for the existing rolling-recording lease protocol without replacing the domain's page/segment ownership mechanism. A reservation, a page lease and a physical allocation are different records:

| Identity | Meaning | Accounting consequence |
|---|---|---|
| Physical allocation ID | One backing pool/page allocation or immutable payload | Physical bytes are charged once while that allocation exists |
| Source/page generation | The exact recording or source generation and page/segment incarnation | Prevents a reused ring slot from satisfying a stale lease |
| Lease token | One reader's bounded claim on an exact source-generation/page-generation/frame range | Consumes one lease-record slot; does not create another physical copy |
| Retention-capacity unit | One distinct page/segment generation protected from overwrite | Counted once per distinct pinned page generation, even if several readers lease it |
| Writable-capacity unit | A separately reserved page/segment into which the recorder can continue writing | Counted independently from pinned-page occupancy |
| Snapshot/copy allocation ID | A materialized immutable copy or staging page | Adds physical bytes and its own lifecycle |

Required rules:

1. A lease token is generation-checked and immutable in scope: source ID/generation, exact page/segment IDs and generations, frame range, committed watermark, reader owner and parent operation ID are fixed when granted. Extending the range requires a new admission/lease request.
2. Multiple readers may lease the same page generation. Charge its physical allocation once and its pinned-page capacity once; charge one bounded lease-record slot per reader token. Do not release the pinned-page unit until the final valid lease token for that page generation has been released.
3. A multi-page or multi-source capture reserves the complete lease-record, distinct pinned-page and writable-page capacity before it publishes a snapshot descriptor. If any required page cannot be protected, roll back any partial lease acquisition off-render and publish no descriptor.
4. The domain's bounded capture protocol binds the granted capacity to the exact page generations at the capture boundary. An off-thread reader must not start until that binding and the committed-frame watermark are validated. The audio writer never calls the coordinator, waits for a lease, copies a large range or writes into a leased page.
5. While pages are retained, the recorder writes only into separately reserved writable pages/segments. If the request cannot guarantee both retention and writable headroom, reject the new capture before snapshot/source publication; preserve the active source and recording. Do not invent a fallback that overwrites a leased page or silently stops an existing recording.
6. Each independent copy/serializer reader holds its own lease token, or an explicitly documented shared-reader token whose lifetime covers every reader. Cancelling one reader does not release another reader's claim.
7. Cancellation moves a lease to CancelPending; it is not released until the reader has stopped accessing the range and any owned copy/staging has been disposed. A stale, duplicate or wrong-generation release must not decrement capacity twice or free a reused page.
8. Lease release changes retention capacity, not physical-byte accounting for a page that remains in the recording pool. Physical bytes are released only when the backing allocation itself is disposed or no longer owned.

The exact pinning, segment-rotation, atomic page-state and lease-table primitives remain implementation choices. This contract does not select a lock-free algorithm or require the coordinator to run on the render thread.

## 4.2 Retirement credit and generation-safe reclamation

Retirement is a bounded capacity dimension, not merely a later cleanup task.

- Before a structural publication can displace an active generation, its non-RT owner reserves a retirement credit for the distinct old object/generation that the audio thread may have to hand to the collector. The credit covers the bounded retirement queue or preallocated fallback slot and the metadata/completion capacity needed to track it.
- The credit is bound to the expected old allocation identity and generation. The publication command carries the immutable credit/token; it cannot borrow a generic “free slot” after the swap.
- At the safe point, the audio thread performs only a bounded ownership transfer into the already reserved retirement destination. It does not destroy, decrement a final reference, allocate, wait or overwrite an older retirement entry.
- If no valid credit exists, the retirement destination is stale/full, or its bounded completion path cannot accept the handoff, the replacement is rejected/deferred before the pointer swap. The prior active generation remains authoritative.
- After a successful swap, the credit becomes Retiring and remains occupied until all relevant readers have relinquished the generation (including voices/grains, callbacks, serializers/copy workers and any other documented owner) and the non-RT collector has completed destruction or safe reuse. “Enqueued”, “reader-free”, “destroyed” and “released” are separate observations.
- One shared physical allocation is not charged once per layer alias. Retirement is associated with the distinct retireable allocation/object generation; the implementation must prove which owner performs the final retirement transfer.
- A never-published candidate remains owned and disposed by its non-RT preparer; it does not enter the audio retirement queue. A published generation cannot be reclaimed by cancellation alone: it requires a later safe-point transition and the ordinary retirement path.
- Queue/fallback slots, retirement credits, reader-lease records and physical bytes are separate ledger dimensions. Saturation is an admission failure, never permission to block render or overwrite an outstanding entry.

No queue topology, fallback count, maximum outstanding generation count, collector scheduling policy or synchronization primitive is selected here. A finite proof is still required before implementation.

## 4.3 Capacity vector and status ownership

A request is admitted against a resource vector, not one scalar “memory available” value. At minimum, the implementation must inventory the applicable dimensions below and record the unit and owner for each:

| Capacity dimension | Unit / identity | Typical owner | Admission/release boundary |
|---|---|---|---|
| Physical bytes | Bytes by allocation ID | Resource coordinator ledger; payload remains domain-owned | Reserve before materialization; release after disposal/final ownership ends |
| Recording retention | Distinct pinned page/segment generations | Recording/Freeze capture owner | Reserve before descriptor/reader publication; release after final lease |
| Recording writable headroom | Writable page/segment slots | Recorder | Reserve while retained pages prevent reuse; release when no longer needed |
| Lease metadata | Bounded lease-token records | Capture/serializer/copy owner | Reserve per independent reader; release after reader quiescence |
| Retirement capacity | Queue/fallback tickets per distinct retireable generation | Runtime owner and non-RT collector | Reserve before replacement publication; release after destruction/reuse |
| Structural-command capacity | Bounded command slots | Domain producer / audio consumer | Reserve before publication; release after consume/reject completion |
| Producer/event capacity | Queue slots and bounded recovery/mailbox records | MIDI/device owner | Reserve before producer activation; release after producer and consumer quiescence |
| Worker/serializer capacity | Bounded job and completion records | Loader/state-I/O/housekeeping owner | Reserve before work starts; release after job and readers terminate |

A dimension is counted only where it is a distinct bounded resource. If its backing storage is separately allocated, its bytes are also charged by allocation ID; this is not double counting because the vector records a capacity constraint while the byte ledger records physical storage.

Status has one authoritative owner per boundary:

| Result | Authority | Meaning / required behavior |
|---|---|---|
| AdmissionRejected | Resource coordinator | No partial reservation; return a bounded reason (byte envelope, capacity vector, arithmetic/size conversion, stale generation or retirement credit unavailable) |
| PreparationFailed | Domain preparer | Candidate/leases remain owned until safely disposed/released; prior active state remains authoritative |
| PublicationRejected | Runtime/consumer completion path | No swap; candidate remains producer-owned and is disposed off RT |
| RetirementPending / Retired | Non-RT retirement collector | Pending is not success or failure; Retired is reported only after readers quiesce and disposal/reuse completes |
| PersistenceFailed / PersistenceComplete | State-I/O owner | Independent of memory admission and runtime publication; required payloads are never silently omitted |
| User-visible operation status | Owning domain/service | Maps the authoritative result to one visible operation status; never exposes raw runtime pointers or treats admission success alone as operation success |

The coordinator owns ledger facts and admission outcomes, not UI copy or product-level failure policy. A domain must not overwrite a more specific preparation, publication, retirement or persistence result with a generic “memory available” status.

## 5. Save/restore transaction is not the same as runtime publication

The coordinator's memory reservation transaction must not be confused with a persistence commit:
- A Standalone project save reserves snapshot/retention and serializer resources; it writes and verifies a temporary candidate and replaces the prior file only under the platform-supported file transaction described in the lifecycle specification.
- A host-owned AU/VST3 stream is not a plug-in-owned file transaction. A completion marker detects incomplete serialization; the plug-in cannot promise host-level rollback or project durability.
- State restore reserves old + candidate + staging peak, validates every required chunk and prepares the complete graph before one safe-point runtime publication.
- A successful memory admission does not mean save/restore succeeded. A successful stream write does not mean runtime restore was published. These results are reported independently.

DEC-025 remains authoritative for unsaved recording payloads; DEC-042 remains authoritative for Freeze snapshot persistence.

## 6. Freeze owner gate preserved

AC-AUD-028 remains OPEN. The Resource Coordinator does not choose whether a Global Freeze with mixed preparation outcomes publishes the successful subset or aborts all four layers.

The coordinator can reserve and account the requested preparation resources, and it can report per-layer preparation outcomes. The policy that converts those outcomes into a global publication payload remains blocked until the owner decision is recorded. Transactional admission and the product-level mixed-preparation outcome are distinct questions; this audit does not resolve either option.

Transaction-publication failure continues to mean no layer switches, consistent with the existing IF-07 contract. No new Freeze failure policy is introduced.

## 7. Failure matrix

| Failure | Required behavior |
|---|---|
| Concurrent admission requests compete for the same headroom | Serialized ledger authority admits at most the set that fits; no double spend |
| One category in a bundle cannot be reserved | Reject the whole bundle; retain no partial reservation |
| Checked arithmetic or size_t conversion fails | Reject before allocation |
| Actual prepared payload exceeds reservation | Do not publish; dispose candidate off RT; re-admit only as a new request |
| Preparation fails or request is superseded | Keep old active state; dispose candidate; release only after disposal/quiescence |
| Publication queue is full or generation is stale | Keep old active state; producer retains candidate ownership; dispose off RT |
| Old generation still has readers | Keep old bytes and capacity charged; do not reuse/free |
| Retirement capacity is exhausted | Backpressure/reject new structural replacement before a swap would create an unretirable object |
| Save stream or file commit fails | Report persistence failure independently; preserve in-memory recording and valid prior state |
| Global Freeze has mixed preparation results | Remain blocked by AC-AUD-028; do not infer a subset/all-or-nothing policy |
| Required recording/Freeze page lease cannot be acquired for the complete range set | Roll back partial lease records off-render; publish no descriptor; preserve recording and active source |
| Pinned-page capacity exists but writable-page headroom does not | Reject the new capture before publication; never make the recorder wait or overwrite a leased page |
| A stale/duplicate lease release arrives after page-slot reuse | Reject/ignore the stale token; do not underflow capacity or release a newer page generation |
| No retirement credit or bounded destination is available before replacement | Reject/defer before safe-point swap; prior active generation remains authoritative |
| Retirement collector still has readers or has not disposed the object | Keep bytes and retirement credit charged; report RetirementPending, not Retired |
| Bounded completion/status capacity is exhausted | Do not block render; preserve the pending ownership record in pre-reserved capacity or reject the new admission before publication |

## 8. Planned validation fixtures — not executed

| Fixture | Scenario | Required oracle |
|---|---|---|
| RES-ADM-01 | Concurrent non-RT callers request overlapping capacity | Admission is linearizable; aggregate reservations never exceed the declared ledger envelope |
| RES-ADM-02 | One multi-category bundle cannot fit | Whole bundle rejected; no partial reservation or domain activation remains |
| RES-ADM-03 | Shared immutable sample is referenced by multiple layers while a copy is requested | Shared payload counted once; copy counted separately; aliases are not copies |
| RES-ADM-04 | Prepared actual size is below its estimate | Exact usage reconciles; unused reservation is released only when safe |
| RES-ADM-05 | Prepared actual size exceeds its reservation | Candidate is rejected before publication; active generation remains unchanged |
| RES-ADM-06 | Cancel/supersede a sample or state candidate during preparation | Candidate is disposed before its reservation is released; stale completion cannot publish |
| RES-ADM-07 | Structural publication is rejected by stale generation or bounded-queue saturation | Old runtime remains authoritative; candidate ownership/reservation survive until disposal |
| RES-ADM-08 | Safe-point publication succeeds while old readers remain | Same allocation identity becomes active; old generation remains charged until retirement |
| RES-ADM-09 | Sample replacement overlaps recording, Freeze, state I/O, MIDI reconnect and render reconfiguration | Aggregate peak is admitted against the union of simultaneous physical allocations and capacity leases |
| RES-ADM-10 | Retirement queue/fallback capacity is saturated | New replacement is rejected/deferred before it can create an unretirable old generation |
| RES-ADM-11 | Standalone file save and host-owned stream failure paths are compared | Reservation release follows serializer disposal; persistence completion remains distinct from runtime publication |
| RES-ADM-12 | Global Freeze mixed-preparation case is reached before AC-AUD-028 approval | No publication-policy result is assumed; fixture remains blocked pending owner decision |
| RES-ADM-13 | Two or more readers lease overlapping pages from one recording generation | Physical bytes and pinned-page capacity are charged once per distinct page generation; one lease-record slot is charged per independent reader; pinned capacity releases only after the final valid lease |
| RES-ADM-14 | A multi-page/multi-source capture cannot acquire one required lease | Partial lease records roll back off-render; no snapshot descriptor/reader is published; prior recording/source remains valid |
| RES-ADM-15 | Rolling writer reaches a page held by one or more readers | Writer uses separately reserved writable capacity and never waits/writes into leased pages; if that capacity was not admitted, the new capture was rejected before publication |
| RES-ADM-16 | Structural replacement is requested when retirement queue/fallback credits are exhausted | Admission rejects/defer before swap; old generation remains active; no retirement entry is overwritten |
| RES-ADM-17 | Retired generation still has a reader, then receives stale/duplicate completion | Bytes and retirement credit remain charged until all valid readers quiesce and collector disposal completes; duplicate/stale completion cannot release twice |
| RES-ADM-18 | Admission, preparation, publication, retirement and persistence fail at different boundaries | Each boundary reports through its authoritative owner; admission success is not operation success; prior valid state is preserved and no RT wait occurs |

These are design fixtures only. No software test, benchmark, hardware test, reference-machine measurement or Phase 5 execution was performed.

## 9. Open evidence and non-claims

Still open:
- numeric process-memory budget, warning threshold and concurrency envelope;
- finite producer-stream count, concrete MIDI event layout and queue capacities;
- exact recording page/segment strategy, lease-record capacity, distinct pinned-page capacity and writable-page reserve;
- finite retirement-credit/fallback capacity, maximum outstanding generations and proof that every publication has a reclaim destination;
- reader-class inventory and bounded quiescence/completion reporting for voice/grain, callback, serializer and copy readers;
- global grain/voice pool sizes and deterministic numeric overload limits;
- allocator/ledger implementation, synchronization primitive and bounded request/completion capacities;
- platform size_t/process constraints on the approved minimum macOS target;
- AC-AUD-028 owner decision and all other technical gates in the Standalone closure dossier.

This audit does not select a framework, thread, mutex, lock-free algorithm, allocator, endpoint count, queue capacity, byte budget, sample limit, state codec, AU/VST3 host behavior or Freeze policy. It does not authorize code, DSP, Plugin Shell, benchmarks, hardware tests, Phase 5 execution or AU/VST3 implementation.

## 10. Bounded retirement and completion capacity proof — 2026-11-29

The concrete Standalone producer/reader inventory and conditional capacity proof are maintained in [PHASE3_BOUNDED_RETIREMENT_AND_COMPLETION_CAPACITY_PROOF.md](PHASE3_BOUNDED_RETIREMENT_AND_COMPLETION_CAPACITY_PROOF.md).

- Count one retirement unit per distinct displaced object/allocation generation, not per layer alias or reader. Reader multiplicity is accounted separately through bounded lease/release metadata.
- For each domain, define A_d as the maximum simultaneously outstanding credit-bearing operations and U_d as the maximum distinct old generations displaced by one operation. The unique retirement-identity bound is R_max; Σ(A_d × U_d) is its conservative upper bound when each old generation has one canonical retirement owner. Also define S_max for structural-command records, P_max for publication results, J_max for preparation jobs and L_max for reader/lease records.
- Before publication, reserve one complete ticket/reclaim destination and durable terminal completion path for every unit in U_d, plus structural-command capacity S_max and publication-result capacity P_max. A ticket remains occupied through reader quiescence, collector disposal/reuse and terminal completion observation.
- Preparation jobs, publication results, reader-release records and retirement completions each require a finite enforced capacity. A shared pool must cover the sum of independently outstanding records; storage may be counted once only where one record is transferred in place and states cannot coexist.
- A stalled reader/collector holds its credit indefinitely. This preserves safety but may stop later structural updates; no maximum reclamation latency or liveness guarantee is claimed.

The proof is conditional, not numeric. A_d, U_d, callback/producer maxima, worker/job maxima and reader/lease maxima remain open. RES-ADM-19…25 are planned fixtures only. SG-05/06/07/10 remain open; no implementation or product decision is approved.

## 11. Admission concurrency envelope and root/child ownership — 2026-11-29

The domain and reader maxima are organized in [PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md](PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md).

- The coordinator admits root transactions. Child decode, analysis, render preparation and serialization work inherits the root reservation unless it creates a separately owned physical allocation or independent capacity claim.
- Each root transaction declares A_d, U_d, S_d, P_d, J_d and its reader/lease envelope before preparation. These remain symbolic until their owner and enforcement point are evidenced.
- Required overlap scenarios are explicit; no per-feature sub-ledger may spend the same headroom independently.
- Product cardinality is not concurrency: four layers, four global-Freeze participants and five recording targets do not establish worker, reader or simultaneous-session maxima.
- A global Freeze remains one four-participant root transaction. Reservation admission can be complete without choosing the product-level mixed-preparation outcome; AC-AUD-028 remains open.
- Superseded candidates retain their reservation until candidate disposal and reader quiescence. Cancellation invalidates publication but is not a release event.

No framework, thread, queue, allocator, endpoint cap, worker count or numeric envelope is selected. RES-ADM-26…35 are planned only.


## 12. Materialization permit lifecycle and idempotent accounting — 2026-11-29

The single-use permit state machine, operation identities, OutcomeUnknown handling, cancellation races, root-envelope conservation and allocation/permit lifecycle separation are detailed in [PHASE3_MATERIALIZATION_PERMIT_LIFECYCLE_AND_IDEMPOTENT_ACCOUNTING_AUDIT.md](PHASE3_MATERIALIZATION_PERMIT_LIFECYCLE_AND_IDEMPOTENT_ACCOUNTING_AUDIT.md). RES-MAT-09…17 are planned fixtures only. This refinement closes no readiness gate and changes no product decision.



## 13. Bounded permit and completion-record capacity — 2026-11-29

The permit state machine is supplemented by [PHASE3_BOUNDED_PERMIT_AND_COMPLETION_RECORD_CAPACITY_PROOF.md](PHASE3_BOUNDED_PERMIT_AND_COMPLETION_RECORD_CAPACITY_PROOF.md). The coordinator must admit not only bytes and domain capacities but also root, permit, replay/idempotency, attempt, allocation-record and terminal-outcome slots.

Before claim, the coordinator reserves the attempt, allocation-record and materialization-outcome destinations. Extension, cancellation and disposal reserve their own result destinations before crossing an asynchronous boundary. OutcomeUnknown retains all associated capacity; a duplicate/stale result cannot create a new record or mutate a newer generation.

Terminal idempotency records cannot be evicted by wall-clock TTL alone. A finite table requires bounded per-root operation identities or safe compaction after all producers/workers are fenced and terminal outcomes consumed. Materialized allocation records transfer to the long-lived resource owner and remain until confirmed disposal.

RES-MAT-18…27 are planned only. No concrete record pool, replay algorithm, numeric capacity or synchronization primitive is selected.


## 14. Capacity evidence and enforcement crosswalk — 2026-11-29

The [Capacity Evidence and Enforcement Matrix](PHASE3_CAPACITY_EVIDENCE_AND_ENFORCEMENT_MATRIX.md) maps each Standalone root domain to its evidence source, coordinator enforcement point, saturation behavior and planned validation oracle. It is subordinate to the canonical product decisions and existing lifecycle contracts; it does not create a second per-domain ledger.

The coordinator remains the single serialized non-RT admission authority. Root/child requests reserve the aggregate byte and non-byte vector atomically; local owners enforce their declared limits before dispatch, permit claim, reader registration, callback/producer activation, publication or disposal dispatch. A child inherits its root reservation unless it introduces a distinct physical allocation/capacity claim. No domain may spend headroom already committed by another domain.

The matrix uses A_d as the canonical admitted-root maximum, matching the concurrency envelope. Capacity exhaustion rejects/defer work before the relevant boundary and preserves the prior valid generation. No numeric maxima or implementation choices are added.


## 15. Replay namespace admission and safe compaction — 2026-11-29

The [Replay Compaction and Generation Fencing Audit](PHASE3_REPLAY_COMPACTION_AND_GENERATION_FENCING_AUDIT.md) defines the coordinator-owned replay protocol.

- Root admission includes bounded replay-namespace slots and each namespace's retained operation window in the same aggregate non-byte envelope.
- The coordinator reserves an idempotency record before accepting a side effect; a full window rejects/defer work before dispatch, claim or publication.
- Identical retries return the recorded result; conflicting payload/kind/generation reuse is rejected without ledger mutation.
- Watermarks advance only over a contiguous prefix after outcomes are consumed, retry closure/epoch retirement is established and old completion writers are fenced from reused storage.
- Stale compacted sequences and retired epochs are rejected before any current-generation state is touched.
- Root close transfers surviving allocation/disposal identities to the persistent owner namespace; `I_persist_max` remains charged until disposal completion is consumed.

The coordinator owns compaction off RT. It never relies on TTL, cancellation alone, or process restart to release an unresolved record. `K_d`, `B_{d,k}`, acknowledgement and worker-fence evidence remain OPEN.


## 16. Worker execution and completion-writer capacity — 2026-11-29

The [Replay Namespace Capacity and Worker Termination Proof](PHASE3_REPLAY_NAMESPACE_CAPACITY_AND_WORKER_TERMINATION_PROOF.md) makes the worker-side asynchronous obligations independently bounded.

- Before dispatch, reserve the job/attempt record, execution slot where applicable, immutable attempt identity, permit/allocation accounting, replay record and generation-bound completion destination.
- J_d counts admitted queued/dispatched job records through safe job closure; X_d counts simultaneously executing attempts; Cw_d counts completion destinations until both writer fencing and result consumption/reconciliation. These are not aliases for one another or for publication-result P_max.
- A terminal result is authoritative only after its side-effect scope is closed. Result publication alone does not prove that the worker can no longer write the destination.
- Cancellation, timeout, producer silence, result consumption or epoch increment alone cannot release a worker/completion record. If no valid writer fence is available, quarantine the destination and retain its charge.
- Root close drains all child worker obligations unless a separately bounded persistent-worker owner is explicitly designed; no persistent-worker policy is selected.
- Render, MIDI and device callbacks never join, drain, cancel, fence, wait for or reconcile workers. Saturation rejects/defer before dispatch on the non-RT owner.

J_d, X_d, Cw_d, Cw_persist_max and the selected termination/fence evidence remain OPEN. RES-WORK-01…10 are planned only.


## 17. Worker-domain inventory and callback/reader fence integration — 2026-11-29

The [Worker Boundary Inventory and Fence Evidence Matrix](PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md) maps each Standalone preparation, analysis, restore, persistence, Freeze/export, device-configuration, MIDI control-plane and disposal boundary to its owner and required closure evidence.

- The coordinator reserves root-inherited job/attempt, permit/allocation, replay and completion capacity before each worker dispatch. Child operations do not create a second independently spendable root budget.
- Reader leases, MIDI producer queue sets, audio callback generations and retirement tickets are separate capacity/lifetime obligations; they are not inferred from J_d, X_d or Cw_d.
- Worker termination does not establish callback-producer or audio-consumer quiescence. Those require selected platform/API evidence and are enforced before queue/configuration storage can be reclaimed.
- A stalled or unfenced attempt retains its destination and accounting. A stalled reader retains its lease. Admission rejects/defer new work off RT; no callback waits or creates fallback records.

RES-FENCE-01…13 are planned only. No executor, callback API, worker maximum or numeric capacity is selected.


## 18. Executor close/drain and callback-quiescence evidence — 2026-11-29

The [Standalone Executor and Callback Quiescence Evidence Gate](PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md) supplies the API-evidence layer for the worker/callback inventory.

- Admission is sealed before drain; accepted tasks, nested work, completion blocks and callback registrations remain separately accounted.
- Operation cancellation is cooperative. A drain/wait is non-RT and must cover the exact accepted-task set; it does not automatically include detached work.
- Core Audio stop/destroy, Core MIDI disconnect/dispose and property-listener removal are not treated as in-flight callback drains unless the selected API's exact contract proves that guarantee.
- AudioConverter disposal follows active fill/input-callback closure; a decoder task result alone is not a converter-call fence.
- Callback-producer quiescence and audio-consumer drain remain separate before old queue/configuration storage can be reclaimed.

RES-QUIESCE-01…15 are planned only. J_d/X_d/Cw_d, callback-registration/in-flight maxima and all API-specific fence guarantees remain OPEN. No executor or platform API is selected.
## 19. Callback anchor/payload reclamation capacity — 2026-11-29

The [Callback Context Reclamation Protocol and Test Oracle](PHASE3_CALLBACK_CONTEXT_RECLAMATION_PROTOCOL_AND_TEST_ORACLE.md) separates callback-registration lifetime from payload and consumer lifetime.

- Before callback registration/activation or a replacement crosses its external boundary, reserve the generation-bound anchor/fence record, payload-use accounting, applicable queue/reader records, retirement ticket and terminal completion destination.
- Keep Dispatch Anchor capacity distinct from Payload Context bytes, worker slots, reader leases and audio-consumer queue generations. The symbolic dimensions A_anchor_d, I_anchor_d, I_payload_d, R_callback_d and Q_consumer_d are not aliases for J_d, X_d, Cw_d, L_max or R_max.
- A payload-use count reaches an authoritative zero only after admission is sealed against new successful acquisitions. A zero observed while admission remains open cannot authorize reclamation.
- ExternalNoFutureEntry and AnchorInvocationDrain are both required before an anchor record can be disposed/reused. If API evidence is missing or OutcomeUnknown, keep the anchor charged; if anchor/payload cannot be safely separated, keep both.
- Payload disposal additionally waits for independent audio-consumer drain, source-reader lease release and deferred side-effect closure. Each completion is consumed/reconciled exactly once on a non-RT owner.
- Callback registration saturation rejects/defer before activation/publication. No callback waits for capacity or mutates the ledger.

All callback, registration, in-flight and queue maxima remain OPEN pending selected API/executor evidence. RES-CTX-01…14 are planned only; no gate is closed.


## 20. Per-domain callback/fence capacity enforcement — 2026-11-29

See [Per-Domain Callback Admission and Seal Boundary Matrix](PHASE3_PER_DOMAIN_CALLBACK_ADMISSION_AND_SEAL_BOUNDARY_MATRIX.md).

- Core Audio IOProc registration reserves a generation-bound anchor/fence record, render payload bytes, applicable queue/scratch capacity, retirement credit and completion destination before activation/reconfiguration.
- Property listeners reserve registration/anchor and queued-work accounting separately from referenced device/application payload and reader leases. Queue drain is not inferred from unregister.
- Core MIDI reserves endpoint, producer-stream, in-flight callback, queue-set, consumer and reader dimensions separately. Endpoint count is not a callback concurrency bound.
- AudioConverter reserves the conversion attempt, converter/input-buffer bytes, callback context, source-reader and completion records through active-call closure and non-RT disposal.
- The symbolic dimensions A_anchor_d, I_anchor_d, I_payload_d, R_callback_d and Q_consumer_d remain distinct from J_d, X_d, Cw_d, L_max and physical byte budgets unless a coexistence proof permits safe record sharing.
- Any missing/failed/unknown external fence or active-call closure keeps the corresponding records and bytes charged. Admission rejects/defer before activation/publication; no callback allocates fallback records or mutates the ledger.

All maxima and exact enforcement values remain OPEN. RES-DOMAIN-01…12 are planned only; no gate is closed.


## 21. Callback failure, timeout and quarantine recovery — 2026-11-29

The [Callback Failure, Timeout and Quarantine Recovery State Machine](PHASE3_CALLBACK_FAILURE_TIMEOUT_AND_QUARANTINE_RECOVERY_STATE_MACHINE.md) defines fail-closed handling after stop/fence/drain/disposal failures or ambiguous outcomes.

- Quarantine is a generation-bound ownership state, not retirement success. It preserves the last confirmed evidence, unresolved obligation set, owner, exact byte/non-byte charges and completion identity.
- Deadline expiry is diagnostic/backpressure input only. It cannot establish no-future-entry, callback return, worker termination, consumer/reader drain, active-call closure or disposal.
- A failed/unknown stop, fence, callback drain, consumer drain, active conversion call, child writer or disposal retains the corresponding anchor, payload, queue, worker, allocation, retirement and completion records.
- Late evidence may advance only the same immutable identity. Conflicting/stale/duplicate completions cannot decrement a newer generation or release twice. Automatic retries are not implied; retry requires exact API/operation idempotency evidence and a bounded non-RT owner policy.
- Quarantine retention capacity is reserved before callback registration, worker dispatch, device/MIDI activation, publication or disposal dispatch. If unavailable, reject/defer before crossing the boundary. A state transition may reuse the existing lifecycle record only when its lifetime already covers quarantine; no RT fallback allocation is allowed.
- The proposed statuses StopRequested, RetirementPending, RetirementQuarantined, RecoveryPending, Retired and AdmissionRejected preserve boundary ownership; the coordinator reports accounting, while domain owners and the collector report their own facts.
- Shutdown timeout retains unresolved externally reachable anchors/contexts. Process-exit policy remains open under Q-T01/Q-T17; no forced free or clean-retirement claim is authorized.

RES-QUAR-01…12 are planned fixtures only. Q_anchor_d/Q_payload_d/Q_queue_d/Q_worker_d/Q_disposal_d, all retry/timeout policy and numeric capacities remain OPEN. No gate is closed.


## 22. Shutdown close-scope admission and root-close proof — 2026-11-29

Normative cross-domain graph: [Standalone Shutdown Dependency Graph and Status Propagation](PHASE3_STANDALONE_SHUTDOWN_DEPENDENCY_GRAPH_AND_STATUS_PROPAGATION.md).

- The shutdown seal closes ordinary user-originated root/child admission for the exact generation; it does not erase accepted reservations, permits, workers, completion destinations, leases or disposal obligations.
- Required teardown work (recording finalization, requested save, callback/source closure, reader release and retirement/disposal) may continue only within a bounded close-scope lane covered by pre-reserved control/completion/retirement/quarantine capacity or an existing live root reservation.
- The close-scope lane is not a general admission bypass. Every operation has an immutable shutdown/root/child identity and bounded payload/capacity envelope. No RT fallback allocation, live-record overwrite, arbitrary child spawn or unbounded retry is permitted.
- The accepted ordinary task set is frozen at the seal. Each accepted task must reach terminal execution, side-effect closure, final-writer fencing and exact-once result consumption; nested work must already have a reserved child identity or be a permitted close-scope operation.
- A root cannot close while any child, writer, permit, replay result, reader lease, allocation, retirement credit or completion destination remains unresolved. A live allocation may outlive its root only after an explicit persistent-owner/disposal-identity transfer with its own bounded capacity.
- `CleanShutdownEligible` requires exact reconciliation of all applicable byte and non-byte charges, not merely an empty task queue or zero active-worker snapshot.
- If close-scope capacity is missing/full, reject/defer the relevant transition and retain the existing owner/resource; never invent a late record or release an unresolved resource to make shutdown progress.

No numeric close-scope capacity, process-exit policy, executor, queue or synchronization primitive is selected. Q-T01/Q-T03/Q-T15/Q-T16/Q-T17 and all maxima remain OPEN.


## 23. Close-scope capacity inventory and pre-reservation proof — 2026-11-29

The normative inventory and conditional proof are in [PHASE3_CLOSE_SCOPE_CAPACITY_INVENTORY_AND_PRE_RESERVATION_PROOF.md](PHASE3_CLOSE_SCOPE_CAPACITY_INVENTORY_AND_PRE_RESERVATION_PROOF.md).

- Close-scope capacity is a reserved subset of the existing global pools, not a second budget. Existing root/job/replay/permit/reader/anchor/retirement/disposal reservations continue to cover their original identities through shutdown.
- SD-00…SD-16 are mapped to control/status, accepted work, callback/source, consumer, recording/Freeze, persistence, reader, worker, retirement, disposal, quarantine and persistent-owner obligations.
- A shutdown-triggered Save must own its staging, serializer, source-reader and terminal-result envelope before SD-02. Recording finalization metadata is reserved before recording starts; callback/quarantine records before registration/activation; retirement before publication; disposal completion before dispatch.
- For every feasible simultaneously-live obligation set F and capacity dimension k, pre-reserved units must cover demand: Σ p(o,k) >= Σ q(o,k). Global pool capacity must cover the maximum feasible overlap set after only proven in-place record transfers/deduplication.
- N_close_roots remains OPEN; no single-document assumption is made while multiple-open-document policy is owner-gated. No numeric close-scope maximum or process-exit policy is selected.

RES-CLOSE-01…12 are planned fixtures only. This section adds no acceptance ID, implementation or gate closure. DEC-025/028/039/040/042/043 and AC-AUD-028 remain unchanged.


## 24. Shutdown reservation manifest and atomic pre-seal gate — 2026-11-29

Normative proposal: [Shutdown Reservation Manifest and Pre-Seal Gate Contract](PHASE3_SHUTDOWN_RESERVATION_MANIFEST_AND_PRE_SEAL_GATE_CONTRACT.md).

- The manifest is a generation-bound, read-only projection of the accepted root/child set, externally exposed registrations/readers, reachable teardown paths and canonical reservation identities. It is not a second ledger or capacity pool.
- Manifest storage is covered by the existing root/control reservation before activation; it is not first allocated after SD-02. One manifest is scoped to the exact shutdown/root/root-generation identity; duplicate intent is idempotent.
- Every obligation references its existing reservation provenance or a genuinely incremental close-only reservation. Distinct coexisting producer/consumer/collector records remain distinct; only proven in-place identity transfer avoids double charging.
- Resource Coordinator must validate accepted-set revision, ledger revision, all obligation entries, failure-retention paths and feasible-overlap inequalities in one serialized validate-and-seal transition. Separate check then seal is prohibited because it creates a TOCTOU window.
- A stale revision, missing/duplicate identity, unknown maximum, capacity deficit or unresolved owner gate blocks SD-02; no late reservation, fallback record or post-seal repair is allowed.
- After seal, the inventory is immutable; only same-identity evidence/state may advance. Unexpected work remains charged on its owning lifecycle record and blocks clean reconciliation.

RES-MAN-01…12 are planned fixtures only. No schema ABI, digest algorithm, primitive, numeric capacity or product policy is selected; AC-AUD-028 and N_close_roots remain open.

## 25. Reservation-to-ledger reconciliation and ownership transfer — 2026-11-29

Normative cross-lifecycle proof: [Reservation-to-Ledger Reconciliation and Ownership Transfer Proof](PHASE3_RESERVATION_TO_LEDGER_RECONCILIATION_AND_OWNERSHIP_TRANSFER_PROOF.md).

- The proof distinguishes physical `ResourceID`/generation, reservation, permit, attempt, reader lease, completion destination and transfer identities. Addresses and reusable slots are not identities.
- Physical bytes remain charged exactly once across Candidate → Active → Retiring → DisposalPending → Released and across root-local → persistent-owner handoff. A handoff changes owner, not physical allocation extent.
- Non-byte record capacities remain separate. If source and destination records coexist, both slots are charged unless a safe in-place lifetime/ownership proof applies. Reader leases, callback anchors, worker attempts, completion destinations, retirement tickets and disposal completions are never silently folded into allocation bytes.
- Transfer uses Prepare → Validate → serialized Commit → same-TransferID Acknowledge/Reconcile. Destination disposal/completion capacity is reserved before commit. Unknown commit acknowledgement retains conservative source/destination metadata capacity and the single physical-byte charge; timeout is not abort evidence.
- Permit-to-allocation conversion, publication, reader release, worker-result consumption, callback reclamation, quarantine and persistent-owner transfer retain their distinct predicates. No one event substitutes for another.
- Root close requires all children/permits/results reconciled and every surviving allocation transferred to a bounded persistent owner before root-local capacity is released. Clean shutdown additionally requires domain-owner terminal evidence.

RES-XFER-01…14 are planned fixtures only. No numeric maximum, token ABI, ledger revision encoding, synchronization primitive, persistence/crash-recovery semantics or implementation is selected. Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17, AC-AUD-028 and multiple-open-document policy remain open; no gate is closed.

## 26. Per-domain ownership-transfer admission and persistent lifecycle — 2026-11-29

Normative matrix: [Per-Domain Ownership Transfer and Persistent Resource Lifecycle Matrix](PHASE3_PER_DOMAIN_OWNERSHIP_TRANSFER_AND_PERSISTENT_RESOURCE_LIFECYCLE_MATRIX.md).

- Every domain transfer must name ResourceID/generation, root generation, TransferID, source/destination owner, reservation provenance and ledger revision. Address, path and reusable slot are not identity.
- Destination metadata, reader, retirement, disposal and failure-retention capacity is reserved before Prepare/activation/publication. Source remains authoritative through Prepare and Validate.
- A serialized Commit changes the owner exactly once. Physical bytes remain charged once per allocation identity; coexisting source/destination metadata records and independent leases/anchors/attempts/completion records remain charged by their own capacity class.
- Sample publication, recording finalization, Freeze snapshot publication, Save file commit, Restore runtime publication, device/render generation swap, MIDI endpoint replacement and persistent asset collect are separate transfer kinds with separate domain evidence.
- Reader release, callback no-future-entry/return, queue consumer drain, worker side-effect closure, file commit, retirement eligibility and disposal completion are never substituted for one another.
- OutcomeUnknown is reconciled with the same TransferID. No timeout release, duplicate transfer, stale-generation mutation or RT ledger operation is permitted.
- Root close requires every surviving recording/Freeze/document/library resource to have a committed persistent owner and every runtime resource to have completed its own retirement/disposal path.
- RES-DOMOWN-01…16 are planned only. No domain maximum, record ABI, numeric capacity, transfer primitive, file durability or process-exit policy is selected.

## 27. Cross-domain wait-for ordering and deadlock guard — 2026-11-29

Normative analysis: [Cross-Domain Wait-For Ordering and Deadlock Analysis](PHASE3_CROSS_DOMAIN_WAIT_FOR_ORDERING_AND_DEADLOCK_ANALYSIS.md).

- The coordinator's serialized ledger authority is never retained across worker execution/join, callback fence, reader/consumer drain, file I/O, platform stop/unregister/dispose or domain-owner acknowledgement.
- Every accepted attempt has a pre-reserved terminal/failure destination. Domain owners publish immutable evidence asynchronously; the coordinator consumes/reconciles it later. Result consumption, writer fencing and execution termination remain distinct.
- Root/child admission reserves the complete feasible overlap envelope before dispatch, materialization, callback registration, queue activation or publication. No partial reservation is held while waiting for another domain to release capacity.
- Bounded workers must not block an occupied slot waiting for child work that needs the same exhausted pool. No callback waits for a consumer or coordinator; no consumer joins a producer callback.
- Save/recording, Freeze/recording, multi-reader Save/Freeze/export, sample replacement, device reconfiguration, MIDI reconnect, Restore, Global Freeze, shutdown and persistent-owner transfer now have explicit asynchronous ordering and failure dispositions.
- Prerequisite edges are distinguished from synchronous wait-for edges. Capacity deadlock is reviewed separately from lock cycles. Timeout/cancellation never releases an unresolved identity.
- RES-WFG-01…16 are planned fixtures only. This is a conditional structural contract, not an executor/scheduler liveness proof; no lock, queue, worker maximum, numeric capacity or implementation is selected. AC-AUD-028 and multiple-open-document policy remain owner-gated.

## 28. Bounded completion channels and status reconciliation — 2026-11-29

Normative contract: [Bounded Completion Channels, Status Propagation and Starvation Analysis](PHASE3_BOUNDED_COMPLETION_CHANNELS_STATUS_PROPAGATION_AND_STARVATION_ANALYSIS.md).

- Terminal outcome, writer-fence evidence, domain status snapshot, coordinator reconciliation receipt, lifecycle aggregate and diagnostic telemetry are distinct record classes with distinct producers, consumers and reuse predicates.
- Every accepted attempt reserves its terminal/replay/writer, status/lifecycle, reconciliation and failure-retention destinations before dispatch. This reservation is reconciled with existing J_d/X_d/Cw_d, replay, permit, reader, retirement and close-scope accounting; no duplicate charge is introduced for one record whose lifetime is safely transferred in place.
- Terminal outcomes are immutable and never coalesced. Same-identity status snapshots may advance monotonically; status cannot overwrite terminal/replay/fence/reconciliation records.
- Result consumption and writer fencing may occur in either order. Reuse requires both exact result reconciliation and the applicable writer fence; an observed zero, queue emptiness, timeout or UI status is not a substitute.
- Capacity shortage rejects before admission/dispatch. Unexpected post-acceptance failure retains/quarantines the exact identity and all charges; no fallback allocation or overwrite is allowed.
- Resource Coordinator consumes and commits evidence on its serialized non-RT owner; producers do not wait for it. Application lifecycle status is derived from domain-owner evidence and does not manufacture completion facts.
- Per-domain service fairness/starvation remains an implementation evidence requirement separate from finite-capacity safety. No scheduler policy or numeric capacity is selected.

RES-COMP-01…16 are planned only; no new formal AC IDs, test results or readiness-gate closure are created.

## 29. Per-domain completion producer/consumer and capacity reconciliation — 2026-11-30

The [Per-Domain Completion Producer/Consumer and Capacity Reconciliation Matrix](PHASE3_PER_DOMAIN_COMPLETION_PRODUCER_CONSUMER_AND_CAPACITY_RECONCILIATION_MATRIX.md) is the consolidated Standalone boundary map for terminal outcomes, writer fences, status snapshots, coordinator reconciliation and lifecycle/quarantine propagation.

- Domain owners remain authoritative for their terminal semantics; the Resource Coordinator consumes only the evidence needed for exact-once ledger transitions.
- A worker completion destination is not a reader lease, callback anchor, structural command, publication result, replay tombstone or status snapshot.
- Cw_d/Cw_max count worker destinations through both writer fencing and result reconciliation. Typed Cmat_d/Cext_d/Ccancel_d/D_d records share that capacity only with a proven in-place lifetime transition; otherwise simultaneous records remain separately reserved.
- S_max/P_max, R_max/RetireDoneSlots, L_max, I_d/I_persist_max and persistent Cw capacity retain their existing meanings. Cap_term,d is a logical mapping over applicable result destinations; Cap_recon,d, Cap_status,d and Cap_life,d remain separately reserved when their identities/lifetimes coexist.
- CompletionMax is an aggregate over feasible simultaneous outstanding records, not an extra pool to add to the component maxima.
- The global physical-byte ledger charges each backing allocation once; capacity slots and byte accounting remain distinct dimensions.

The matrix adds no product behavior or new capacity value. Numeric maxima, exact executor/API fences, record storage layout, service fairness and implementation enforcement remain OPEN. RES-PCC-01…12 are planned only.

## 30. Completion record slot coexistence and exact-once transfer — 2026-11-30

Normative slot/lifetime proof: [Completion Record Lifetime Coexistence and Shared-Pool Transfer Proof](PHASE3_COMPLETION_RECORD_LIFETIME_COEXISTENCE_AND_SHARED_POOL_TRANSFER_PROOF.md).

- ResourceID, logical obligation identity and physical SlotID/SlotGeneration are separate. Address or reusable slot index is not an operation/resource identity.
- A composite slot may represent multiple simultaneous obligations only through disjoint fields, bounded worst-case storage, exact producer/consumer ownership and a release predicate that covers every field.
- In-place transfer is a sequential role change, not a capacity assumption. The old role must be consumed, all old writers fenced, retries closed or represented by a replay tombstone, and destination storage reserved before commit.
- Permit→allocation, worker-attempt→terminal result, terminal→reconciliation receipt, command→publication result, lease→release state and retirement-ticket→disposal result are conditional transfers. Separate capacity remains the default where the obligations coexist.
- Physical bytes remain charged once by ResourceID. Metadata slots, execution capacity, reader leases, callback anchors, replay identities and terminal/reconciliation records remain their own dimensions.
- CompletionMax is the maximum simultaneous occupancy over feasible lifecycle states after only proved composite/in-place sharing. It is not an additional pool and cannot be reduced by comparing field names alone.

RES-COEX-01…18 are planned only. No record ABI, slot allocator, atomic primitive, numeric maximum or implementation is selected; no gate is closed.

## 31. Feasible-state global reservation vector — 2026-11-30

Normative cross-domain envelope: [Feasible-State Capacity Enumeration and Global Reservation Vector Proof](PHASE3_FEASIBLE_STATE_CAPACITY_ENUMERATION_AND_GLOBAL_RESERVATION_VECTOR_PROOF.md).

- The coordinator evaluates a feasible-state set, not an assumed Cartesian product of every isolated maximum. A combination may be excluded only by an approved rule enforced before it can create a root, child, allocation, reader, callback/producer activation or publication.
- The reservation vector keeps known physical bytes, committed-unmaterialized extents, pinned/writable pages, readers/leases, queue/producer/callback, render-pool, worker/attempt/completion/replay, retirement/disposal and lifecycle/quarantine dimensions independent.
- Per-domain A_d/U_d/S_d/P_d/J_d, N_r/L_r, PM_d/I_d/W_d/G_d, typed outcomes, X_d/Cw_d/D_d and the established aggregate views are reconciled by identity. S_max/P_max/J_max/L_max/R_max/CompletionMax are derived views, not extra pools.
- The coordinator computes the union of distinct ResourceID/allocation-generation bytes and applies only proved composite/in-place slot mappings. Unknown layouts use separate slots; independent leases and callback/producer obligations are not deduplicated by payload identity.
- Admission reserves the complete incremental vector atomically or rejects without partial charges. Child operations inherit the root envelope unless they introduce a distinct allocation/capacity claim.
- Q-T16 opaque decoder workspace is not zero. No complete process-memory bound is claimed while it remains unknown; no numeric maximum or implementation primitive is selected.

RES-GVEC-01…18 are planned fixtures only. Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17, AC-AUD-028, multiple-open-document policy and process-exit behavior remain open. No readiness gate is closed.


## 32. Capacity dimension ownership and source closure — 2026-11-30

The [Capacity Dimension Ownership and Source Closure Register](PHASE3_CAPACITY_DIMENSION_OWNERSHIP_AND_SOURCE_CLOSURE_REGISTER.md) is the cross-domain authority map for the capacity dimensions administered here.

- The Resource Coordinator is the sole shared admission and ledger-reconciliation authority; it is not the semantic owner of sample, recording, Freeze, project, device, MIDI or render behavior.
- Each capacity dimension has one primary domain contract owner and a separate enforcement boundary. Domain owners must request/consume reservations through this coordinator rather than maintaining independent spendable budgets.
- Evidence authority is classified as product constraint (P), platform/API guarantee (A), bounded configuration (C), authorized measurement (M) or owner policy (O). A domain owner cannot manufacture A/M/O evidence from a proposed architecture.
- Unknown, unbounded or owner-gated dimensions remain unavailable for admission; they are not treated as zero. Saturation rejects before the relevant allocation, registration, dispatch, publication or ownership-transfer boundary.
- Every closure record must include source commit SHA, target/API/configuration, unit/lifetime, exact ledger identity, release evidence and a planned fixture that becomes verified only after authorized execution.

RES-CAPOWN-01…12 are planned only. The register closes no numeric maximum, no coordinator implementation and no SG gate. DECISIONS_LOG remains unchanged; 7/66 readiness and 124/124 R1 traceability remain unchanged.


## 33. Pre-boundary enforcement ordering and domain-side claim — 2026-11-30

Normative crosswalk: [Pre-Boundary Enforcement Contract Audit](PHASE3_PRE_BOUNDARY_ENFORCEMENT_CONTRACT_AUDIT.md).

- The coordinator validates and atomically reserves the complete incremental global vector before a domain can create the corresponding resource-bearing obligation.
- The domain owner must then enforce its local bounded claim immediately before the actual side-effect boundary: allocation/growth, reader exposure, writer/session activation, worker dispatch, callback/producer enable, command publication, render-slot admission, disposal dispatch or shutdown seal.
- Reservation identity/revision is carried with the root/generation and the relevant permit, lease, queue, attempt, command, retirement, disposal and terminal/failure destinations. A child inherits its root envelope unless it creates a distinct claim.
- Coordinator success is not operation success and is not a substitute for domain validation, writer fencing, callback quiescence, reader/consumer drain, file commit or disposal completion.
- Any missing/unknown dimension rejects before the boundary. Post-acceptance loss of a reserved destination is an invariant violation: retain the exact identity and charge, quarantine it, and do not allocate fallback metadata or overwrite another record.
- RT callbacks perform only pre-admitted bounded local operations; they never call the coordinator, allocate fallback storage, block or release memory.

RES-PRE-01…14 are planned only. No coordinator implementation, method signature, numeric maximum or gate closure is selected.

## 34. Cross-domain reservation identity propagation — DEC-043 Standalone

Normative crosswalk: [Cross-Domain Reservation Identity Propagation Audit](PHASE3_CROSS_DOMAIN_RESERVATION_IDENTITY_PROPAGATION_AUDIT.md).

- Every side-effecting coordinator request resolves to one immutable canonical operation tuple (domain, owner namespace, root ID/generation, producer slot/epoch, sequence, operation kind and payload digest). An optional RequestID is only a stable lookup/correlation handle; it is not a second replay key.
- Root, reservation, permit, attempt, completion destination, writer capability, terminal outcome, allocation, reader lease, producer/queue, callback/anchor, retirement/disposal, transfer and shutdown-manifest identities remain distinct classes with explicit parent links.
- ReservationID/Generation persists through permit conversion, materialization, publication, retirement and reconciliation; LedgerRevision validates the observed ledger state and is not a resource identity.
- CompletionDestinationID/DestinationGeneration identifies writable storage. AttemptID/WriterGeneration identifies the writer capability. Destination reuse requires both WriterFenced and ResultConsumed/reconciled.
- ResourceID/ResourceGeneration is the byte-deduplication key. A lease, alias, pointer or reused slot does not create or identify a new allocation.
- Stale generation, conflicting payload digest, duplicate release, ambiguous transfer and OutcomeUnknown are rejected/quarantined before current-generation ledger mutation. Exact original identities are retained for reconciliation.
- The shutdown manifest references these identities and their owner evidence; it does not mint replacement identities or duplicate ledger charges.

The identity crosswalk and 14 PRE-BND mappings are documentary proposals. No token ABI, sequence width, numeric capacity, executor, platform fence or implementation is selected; all existing owner/evidence gates remain open.


## 35. Generation rollover and stale-operation admission — 2026-11-30

Normative companion: [Generation Rollover and Stale-Message Rejection Proof](PHASE3_GENERATION_ROLLOVER_AND_STALE_MESSAGE_REJECTION_PROOF.md).

- The coordinator validates the canonical operation tuple/digest, exact owner namespace, RootID/RootGeneration, applicable producer/attempt/destination/resource/lease/queue/registration generation, expected current domain generation and reservation/ledger revision before any state-changing ledger mutation.
- A successor identity is reserved and prepared before activation. One namespace-specific commit validates the expected predecessor and exact ledger/domain revision. Failed validation leaves the predecessor authoritative and the candidate owned for abort/disposal.
- Rollover closes admission for new work in the predecessor namespace; it does not erase accepted old operations. A late terminal report may reconcile only against its original pre-reserved destination and writer capability. It cannot be redirected to a successor slot or alter successor domain state.
- Stale release/fence/disposal messages may close only the exact old identity they name. Duplicate release is idempotent; mismatched generation is rejected without decrementing successor bytes, leases or capacities.
- Old storage remains charged until its own producer/writer/reader/callback/consumer/reconciliation/disposal predicates hold. Root close and generation increment are never generic release operations.
- Generation/sequence wrap and identity reuse are prohibited. Concrete token width/encoding and exhaustion handling remain open; admission must fail closed before an identity collision can occur.

RES-GEN-01…16 are planned only. No API, token layout, executor, fence mechanism, numeric maximum or implementation is selected.

## 36. Namespace-specific rollover and reuse-gate accounting — 2026-11-30
Normative crosswalk: [Per-Namespace Rollover Linearization and Reuse-Gate Matrix](PHASE3_PER_NAMESPACE_ROLLOVER_LINEARIZATION_AND_REUSE_GATE_MATRIX.md).

- The coordinator validates and accounts reservation/ledger identities and exact revisions; it does not replace the semantic authority owner for root, producer, worker, render, callback, MIDI or persistence transitions.
- Each namespace's successor is prepared with its own predecessor identity and old-generation retention capacity. The coordinator must not infer that a generation change in one namespace closes another namespace's obligations.
- Completion destination, writer capability and replay record remain distinct: destination reuse requires WriterFenced plus ResultConsumed/Reconciled; replay compaction separately requires producer retry closure and a contiguous safe watermark.
- Old/new coexistence is admitted as a feasible-state reservation vector before the successor becomes visible. If the old retention term is missing or unknown, admission fails closed.
- Device/MIDI callback seals and safe-point render publication are domain-owned linearization points. Coordinator success is reservation evidence, not platform callback fencing or operation success.
- Persistent disposal ownership crosses root close only through the exact pre-reserved TransferID and validated destination; OutcomeUnknown retains the same identity and charge.

RES-RLG-01…18 are planned only. No new pool, capacity, API or implementation is selected; 7/66 readiness and 124/124 R1 traceability are unchanged.


## 37. Cross-namespace transaction admission and partial-activation recovery — 2026-11-30

Normative companion: [Cross-Namespace Transaction Commit, Partial Activation & Recovery Proof](PHASE3_CROSS_NAMESPACE_TRANSACTION_COMMIT_AND_PARTIAL_ACTIVATION_RECOVERY_PROOF.md).

- The Resource Coordinator remains the serialized non-real-time authority for shared byte/non-byte reservations and exact ledger revisions. It is not the semantic commit owner for document, render, device, MIDI, persistence or callback namespaces.
- Each admitted cross-domain transaction fixes an immutable participant set, transaction class/policy revision, canonical parent operation, exact namespace generations/domain revisions, ReservationIDs and recovery destinations. Retries preserve the same transaction/participant identities.
- Prepare is non-authoritative. The full candidate, predecessor coexistence, completion/reconciliation, abort/disposal and policy-required recovery capacity must be reserved before the first participant crosses an externally visible boundary.
- Class A/B transactions publish at one owning logical boundary; Class C transactions use declared dependency-ordered owner commits and expose a participant state vector rather than claiming one global atomic point; Class D durable/external commits reconcile the same operation identity after ambiguous acknowledgement.
- A participant commit with stale generation/domain/ledger revision is rejected before mutation. Duplicate commit is idempotent. OutcomeUnknown retains exact candidates, predecessor resources and reservations until queried/reconciled.
- After partial Class C activation, already committed participants remain authoritative. The coordinator does not invent rollback; only a separately reserved/proven compensation or forward-recovery path may proceed, otherwise the affected dependency closure is quarantined.
- Global Freeze remains Class B under DEC-042. AC-AUD-028 still blocks selection of mixed-result policy; no successful-subset or all-or-nothing behavior is inferred here.
- Shutdown manifest references the exact transaction and participant identities; partial or OutcomeUnknown transactions remain in the accepted set and prevent CleanShutdownEligible where applicable.

RES-XACT-01…18 are planned only. No global transaction manager, compensation policy, API, numeric capacity or implementation is selected. Readiness remains 7/66 and R1 traceability remains 124/124.

## 38. Cross-domain transaction dependency and failure-cut admission — 2026-11-30

Normative companion: [Cross-Domain Transaction Dependency Graph and Failure-Cut Analysis](PHASE3_CROSS_DOMAIN_TRANSACTION_DEPENDENCY_GRAPH_AND_FAILURE_CUT_ANALYSIS.md).

- Admission freezes the transaction class, participant/dependency set, namespace generations, expected domain revisions, reservation provenance and declared recovery disposition. The coordinator validates shared ledger capacity/revision; it does not become semantic commit owner for participants.
- The graph distinguishes prerequisite DAG edges from synchronous wait-for edges, ownership retention and completion delivery. It must not infer deadlock from a prerequisite dependency alone.
- Before the first irreversible/visible participant effect, reserve the feasible union of candidate/predecessor coexistence, terminal/reconciliation, abort/disposal, quarantine and any declared forward-recovery/compensation path.
- A participant failure blocks its declared dependent closure. Independent work may proceed only if the admitted graph and ownership map establish disjoint resource and authority dependencies.
- Class C partial activation retains committed participant authority; the coordinator does not synthesize rollback. Same-identity OutcomeUnknown is reconciled without issuing a second logical operation.
- If failure-retention/quarantine capacity is unavailable, reject before side effects. Existing quarantined obligations cannot be overwritten, borrowed or released by timeout.
- Exact participant/transaction states remain in the shutdown accepted set and manifest; unresolved cuts prevent clean status where applicable.

RES-CUT-01…18 are planned only. No DAG executor, compensation algorithm, numeric capacity, timeout, scheduler or implementation is selected.

 
## 39. Failure-cut evidence provenance and recovery-capacity reservation — 2026-11-30

Normative companion: [Failure-Cut Evidence Provenance and Recovery-Capacity Matrix](PHASE3_FAILURE_CUT_EVIDENCE_PROVENANCE_AND_RECOVERY_CAPACITY_MATRIX.md).

- The immutable admission envelope records source class/reference/revision, unit/lifetime, local enforcement owner/boundary, ReservationID/Generation, expected LedgerRevision/domain revision, terminal destination and declared post-cut disposition.
- For every feasible state and reachable FC-0…FC-6 cut, admission proves the union of live and incremental post-cut obligations fits the existing byte/non-byte vector. This derived view does not create a second ledger or add Cap_term/Cap_recon/Cap_status/Cap_life as separate pools.
- Recovery/compensation may start only when its exact job, destination, terminal, reconciliation and disposal/quarantine capacity was reserved before the original irreversible boundary; otherwise retain/quarantine without a recovery side effect.
- Stale revisions reject before mutation. OutcomeUnknown reconciles the original TransactionID/ParticipantID/ReservationID/external identity without a second charge.
- Shutdown manifest references canonical reservations; validate-and-seal rechecks the exact accepted set and LedgerRevision.

RES-FCE-01…16 are planned only. No finite maximum, scheduler, recovery algorithm, timeout, API or implementation is selected.

## 40. Per-operation failure-cut reachability and incremental recovery-vector admission — 2026-11-30

Normative companion: [Per-Operation Failure-Cut Reachability and Incremental Recovery-Vector Audit](PHASE3_PER_OPERATION_FAILURE_CUT_REACHABILITY_AND_INCREMENTAL_RECOVERY_VECTOR_AUDIT.md).

- Restore, Save, device/render, MIDI, recording, Global Freeze, shutdown and persistent transfer now have an operation-indexed FC-0…FC-6 reachability classification and symbolic incremental-vector crosswalk.
- The vector is computed as the identity-aware difference between required post-cut obligations and identities already covered by live/root reservations. It is not aggregate-counter subtraction and does not create a recovery pool.
- Physical bytes are charged once by ResourceID/allocation generation. Independent job/attempt, terminal, reconciliation/status, lease, writer, callback/producer, queue, retirement, disposal and manifest capacities remain distinct.
- Child operations inherit root-covered headroom. A child extension is a separate atomic admission before further materialization; no partial ledger charge is permitted.
- Every terminal, reconciliation, abort/disposal, quarantine and declared recovery/compensation destination is reserved before its irreversible boundary. If it is absent, no post-cut recovery side effect begins; the affected closure remains retained/quarantined.
- FC-6 manifests reference canonical reservations and add only incremental close-scope records. They do not duplicate existing operation charges.
- Q-T16 decoder-private workspace and unknown platform buffers remain unknown, not zero. No finite process-memory claim is made.

RES-OPFC-01…18 are planned only. No numeric maximum, API, executor, recovery algorithm, timeout, benchmark or implementation is selected.


## 41. Feasible-state × failure-cut atomic admission and occupancy — 2026-11-30

Normative companion: [Feasible-State × Failure-Cut Cross-Product Coverage Audit](PHASE3_FEASIBLE_STATE_FAILURE_CUT_CROSS_PRODUCT_COVERAGE_AUDIT.md).

- The coordinator's admission calculation must evaluate the complete feasible state and applicable cut, not only the requesting domain's isolated peak.
- The candidate request is merged by canonical identity with all live, reserved, materialized, retiring, quarantined and persistent obligations. Shared ResourceID/allocation-generation bytes are charged once; independent non-byte obligations remain distinct.
- A cross-domain bundle is admitted atomically across byte, pinned/writable-page, lease, callback, producer, queue, job, terminal, reconciliation, retirement, disposal and lifecycle dimensions. If any required dimension is unavailable, reject the whole bundle before side effects and retain no partial charge.
- Child operations inherit root-covered headroom. They cannot create a second root reservation for the same extent; distinct child allocations/records still consume their own identities. Any extension is a separate atomic admission before the next materialization.
- Failure-cut recovery, quarantine and close-scope records are not allocated after the cut. Their destinations must already be covered by the root/bundle reservation or by a separately admitted operation before its irreversible boundary.
- RES-FSC-01…18 are planned only. They add state/cut combinations, not numeric maxima or a new pool.

Q-T07/Q-T16 and all platform/owner gates remain open. No executor, allocator, API, recovery algorithm, capacity number, benchmark or liveness guarantee is selected.

## 42. Conditional-cell prerequisites and evidence-gated admission — 2026-11-30

The [Conditional Cell Prerequisite and Evidence-Gate Matrix](PHASE3_CONDITIONAL_CELL_PREREQUISITE_AND_EVIDENCE_GATE_MATRIX.md) maps every conditional state/cut to the exact admission/ledger condition required to instantiate it.

- FC-0/FC-1 saturation scenarios require the retained quarantine/reader/page/queue/terminal dimensions to be present before the new request; a missing capacity maximum remains Q-T07, not an assumed zero.
- FC-2 scenarios inject a stale captured ledger/domain revision and must reject before mutation.
- FC-3 scenarios require an immutable multi-participant set with a known committed subset and an explicit failing dependent participant.
- FC-4 scenarios inject an ambiguous outcome against the original operation/destination identity; participant-specific Q-T15/Q-T16/Q-T17 evidence remains separate.
- FC-6 scenarios bind shutdown to the exact accepted set and ledger revision; unresolved capacity, callback, reader, writer, persistence or disposal obligations remain charged.
- No new pool, numeric cap, transaction policy or second root is introduced. AC-AUD-028 remains owner-gated.


## 43. Conditional claim-owner and release-predicate reconciliation — 2026-11-30

Normative crosswalk: [Conditional Claim Oracle Ownership and Release-Predicate Crosswalk](PHASE3_CONDITIONAL_CLAIM_ORACLE_OWNERSHIP_AND_RELEASE_PREDICATE_CROSSWALK.md).

- The coordinator validates and reconciles exact ReservationID/Generation, ResourceID/Generation and LedgerRevision facts; it does not own semantic participant completion or external fence evidence.
- Each conditional claim references the primary domain owner and local enforcement boundary from the Capacity Dimension Ownership and Source Closure Register. The coordinator's ledger receipt is necessary for accounting but insufficient for domain release.
- Independent release predicates are retained for candidate materialization, readers, writers, callback anchors/payloads, producer queues, workers/completion destinations, durable destinations, quarantine and persistent disposal.
- Physical bytes are released only for the exact allocation identity after disposal/ownership closure; releasing a lease or pinned-page unit does not imply physical deallocation.
- No new pool, local sub-ledger, finite maximum, API or implementation is introduced. Q-T07 and all external/owner evidence gates remain open.


## 44. Complete-vector admission and component-wise reconciliation — 2026-11-30

Normative schema: [Global Vector Component Completeness and No-Double-Count Audit](PHASE3_GLOBAL_VECTOR_COMPONENT_COMPLETENESS_AND_NO_DOUBLE_COUNT_AUDIT.md).

- Every root bundle is evaluated against the complete grouped V(s) schema, not only a scalar byte estimate or a coarse completion/retirement total.
- The coordinator validates exact root/child, ReservationID/Generation, ResourceID/Generation, permit, attempt, lease, producer, callback, queue, completion, retirement, disposal and ledger-revision identities. Domain owners still provide semantic receipts and external fence evidence.
- Atomic admission covers all applicable dimensions before the earliest side effect. If any applicable dimension is unknown/unbounded or saturated, reject/defer the whole bundle before the boundary; do not partially reserve or borrow from another domain.
- Aggregate views (RootMax, ReplayMax, S_max, P_max, J_max, L_max, R_max, CompletionMax) are derived after identity/slot mapping and are never charged again as additive pools.
- Backing bytes for record/queue/anchor/manifest storage are included once in B_known. B_opaque remains outside the project-owned ledger and blocks a complete process-memory claim while Q-T16 is open.

No implementation, pool, numeric maximum, allocator, executor or synchronization primitive is selected. No callback-side coordinator access, allocation, waiting or reclamation is introduced.
