# Phase 3 Resource Coordinator Admission Transaction Audit

**Version:** 0.1 — cross-domain reservation and publication contract (2026-11-29)  
**Status:** Proposed architecture contract; requires review. No implementation, numeric process-memory budget, allocator, queue primitive or product behavior is approved.  
**Execution scope:** macOS Standalone only under DEC-043. AU/VST3 implementation and host research remain deferred.  
**Authority:** DEC-017/020/025/028/040/042/043; IF-01/03/05/06/07/09/11; GS-ARC-006/007; GS-MID-001…006; GS-SMG-001…021; GS-PRS-001…009; GS-NFR-001/005/008.  
**Related documents:** Memory Admission and Render Capacity Audit; Sample and State Lifecycle Specification; State I/O Scheduling and Peak Memory Admission Audit; Threading and Ownership Specification; Standalone Audio Rate, Decode and Resource Admission Audit.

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

An estimate is a reservation ceiling, not permission to exceed the ledger:
- actual use at or below the reservation is reconciled to the exact physical allocation/capacity while preserving the same transaction identity;
- unused reserved headroom may be released only after the worker confirms it was never materialized and no dependent operation relies on it;
- actual use above the reservation is rejected before publication. The candidate is disposed through its non-RT owner, then a larger request may be submitted as a new admission transaction if the operation remains valid;
- no worker may silently allocate beyond its reservation or borrow untracked global headroom.

Where exact size is knowable before allocation, reserve the exact size rather than an estimate.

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

These are design fixtures only. No software test, benchmark, hardware test, reference-machine measurement or Phase 5 execution was performed.

## 9. Open evidence and non-claims

Still open:
- numeric process-memory budget, warning threshold and concurrency envelope;
- finite producer-stream count, concrete MIDI event layout and queue capacities;
- exact recording page/segment strategy and retention capacity;
- global grain/voice pool sizes and deterministic numeric overload limits;
- allocator/ledger implementation, synchronization primitive and bounded request/completion capacities;
- platform size_t/process constraints on the approved minimum macOS target;
- AC-AUD-028 owner decision and all other technical gates in the Standalone closure dossier.

This audit does not select a framework, thread, mutex, lock-free algorithm, allocator, endpoint count, queue capacity, byte budget, sample limit, state codec, AU/VST3 host behavior or Freeze policy. It does not authorize code, DSP, Plugin Shell, benchmarks, hardware tests, Phase 5 execution or AU/VST3 implementation.
