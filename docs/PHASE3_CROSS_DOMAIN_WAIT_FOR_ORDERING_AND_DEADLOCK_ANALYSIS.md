# Phase 3 — Cross-Domain Wait-For Ordering and Deadlock Analysis

**Version:** 0.1 — Standalone cross-domain progress/deadlock contract (2026-11-29)  
**Status:** Conditional architecture proposal; requires architecture review. No executor, lock, queue, scheduler, numeric capacity or implementation is selected.  
**Scope:** macOS Standalone under DEC-043. AU/VST3 host callbacks, host lifecycle and plugin-specific waits remain deferred.  
**Authority:** DEC-020/025/028/040/042/043; GS-ARC-006/007; GS-MID-001…008; GS-PRS-001…009; GS-SMG-001…021; GS-NFR-001/005/008; IF-01/03/05/06/07/09/11/12; AC-AUD-028.  
**Related contracts:** Resource Coordinator Admission Transaction Audit; Standalone Admission Concurrency Envelope Audit; Worker Boundary Inventory and Fence Evidence Matrix; Replay Namespace Capacity and Worker Termination Proof; Callback Context Reclamation Protocol; Standalone Shutdown Dependency Graph; Reservation-to-Ledger Reconciliation and Ownership Transfer Proof; Per-Domain Ownership Transfer Matrix.

## 1. Purpose and proof boundary

The current Phase 3 documents define local ownership, reservation, callback-fence, reader-lease, worker-completion, publication and shutdown contracts. The remaining gap is their composition: individually safe domains can still deadlock or starve one another if an implementation holds a finite resource while synchronously waiting for another domain that needs the same resource or a completion path.

This analysis supplies:
- a precise distinction between prerequisite dependencies and actual synchronous wait-for edges;
- a cross-domain partial order for admission, preparation, publication, evidence, retirement and release;
- explicit cycle hazards and prevention rules for the required Standalone overlap scenarios;
- planned deterministic fixtures for cycle detection, capacity deadlock and progress propagation.

This is a **structural contract**, not a proof of runtime liveness. It does not choose locks, atomics, executors, queue topology, scheduler policy, worker counts, timeouts or numeric capacity. A deadlock-free implementation claim still requires the selected platform/executor contracts, finite enforced maxima and implementation evidence. Multiple-open-document concurrency remains owner-gated and is not inferred here.

## 2. Graph vocabulary

Model a review snapshot with four different edge classes. Do not combine them into one generic “dependency” graph.

| Edge | Notation | Meaning | Deadlock significance |
|---|---|---|---|
| Prerequisite | `A ⇒ B` | B cannot reach its next state until A publishes evidence | Not a deadlock by itself; both may progress asynchronously |
| Synchronous wait-for | `A ⇢ B [holds R]` | A blocks waiting for B while retaining resource R | Candidate deadlock edge |
| Ownership/retention | `A —owns/leases→ R` | A retains a resource or capacity record | Becomes relevant when B needs R to make A's wait complete |
| Completion delivery | `A —publishes→ C → B` | A publishes into a pre-reserved bounded destination C for B to consume | Safe only if publication does not synchronously wait for B |

A **wait-for cycle** exists when actors form a directed cycle of synchronous wait edges and each actor retains a resource needed by its successor. A cycle in the prerequisite graph alone is not sufficient evidence of deadlock: asynchronous state machines can have cyclic-looking product relationships while no actor blocks and no resource is held across the dependency.

A **capacity deadlock** is the bounded-pool equivalent: all units of a required pool are held by actors that cannot finish until another unit from that same pool becomes available. Examples include parent workers occupying every worker slot while synchronously waiting for child jobs, or completion writers unable to publish because all completion destinations are retained by results that the blocked coordinator has not consumed.

Every claimed cycle must therefore name:
1. the actor and execution context at each node;
2. the exact held resource/slot/lease at each wait edge;
3. the resource required by the next actor;
4. the only event that can release it;
5. whether that event has an independent, schedulable path.

If one of these facts is unknown, record a **possible cycle / liveness gap**, not a proven deadlock or a proven-safe path.

## 3. Global ordering contract

The following is a phase order, not a universal mutex order. It deliberately avoids prescribing a synchronization primitive.

1. **Admit the root and reserve the complete feasible envelope.** The Resource Coordinator validates the whole request bundle, including materialization permits, reader/lease records, callback/producer anchors, worker attempts, completion destinations, retirement/disposal and failure-retention capacity. Partial admission is not published.
2. **Reserve child and completion paths before dispatch or activation.** A worker, callback producer, reader or candidate publication must not begin with an unrepresented terminal-result or reclamation obligation.
3. **Acquire source leases and prepare immutable candidates.** Domain owners retain the exact source generation while a reader uses it. Preparation runs off the real-time callback and does not mutate the active generation.
4. **Execute asynchronously without holding coordinator serialization.** The coordinator's serialized ledger authority is released before any worker execution, file operation, platform stop/unregister/dispose, callback fence, reader drain or external completion is awaited.
5. **Publish domain evidence to pre-reserved destinations.** Worker termination, side-effect closure, writer fencing, callback no-future-entry/return, consumer drain, reader quiescence and persistence commit remain separate facts.
6. **Perform short serialized commits only after their evidence is available.** Ownership transfer and publication state changes are linearized by the relevant owner/coordinator; the commit path must not wait for a domain operation while retaining the ledger's exclusive serialization.
7. **Retire and dispose after independent release predicates.** Readers, callbacks, consumers, workers and persistent owners release their own obligations. One domain's completion cannot stand in for another's.
8. **Close the root only after reconciliation.** Every child, result, permit, lease, callback, retirement, disposal and surviving persistent allocation is reconciled or transferred. Unknown outcomes remain charged/quarantined.

### 3.1 Mandatory no-hold-and-wait rules

- Never hold the Resource Coordinator's serialized ledger authority across a worker join/drain, callback fence, reader wait, queue drain, file I/O, platform API call, disposal, or domain-owner acknowledgement.
- Never block the audio/render callback, MIDI receive callback, device callback or any real-time consumer waiting for the coordinator, a worker, another callback, a reader or a queue slot.
- A callback producer may publish only into its already-reserved bounded destination. It must not wait for the consumer to make room.
- A worker must not occupy a bounded worker/executor slot while synchronously waiting for a child that needs a slot from the same exhausted pool. Use an asynchronous continuation or a separately pre-reserved execution path; no executor choice is implied.
- A worker may not discover an unreserved allocation requirement after dispatch and then hold a resource needed by the coordinator while waiting for an extension. Required permits are reserved before the corresponding materialization. Any permitted pre-seal extension is a bounded non-RT admission transaction that does not retain coordinator serialization while the caller waits. After the ordinary-admission seal, only pre-reserved close-scope obligations may proceed; an unreserved extension fails closed.
- A reader may retain a lease only for the exact source generation/range it is reading. It must not wait for the source writer/owner to stop if the product contract permits an immutable snapshot/read to proceed concurrently. It releases its lease through its own bounded completion path.
- Do not hold a reader lease, queue slot, worker slot, callback anchor, retirement ticket or completion destination while waiting for an operation whose only progress path requires that same resource to be released.
- A domain owner reports state; it does not synchronously call back into the coordinator while the coordinator is waiting for that owner. Completion delivery is one-way and bounded.
- Timeouts, cancellation, queue emptiness, zero-count snapshots and shutdown intent do not break a wait cycle and do not authorize resource release. They transition the relevant identity to unresolved/quarantined status until valid evidence arrives.

## 4. Cross-domain scenario analysis

| Scenario | Required asynchronous ordering | Forbidden wait/hold pattern | Safe saturation/failure result |
|---|---|---|---|
| Save while recording advances | Capture a stable committed-frame watermark and immutable generation N; recording may continue into N+1 independently. Save owns its snapshot/reader/staging/serializer envelope. | Save waits for recording to stop while retaining the recorder's writable/page capacity; recorder waits for Save to release it. | Reject/defer Save before partial reader/staging acquisition if its complete envelope is unavailable. Preserve recording and exact dirty generation. |
| Freeze while recording continues | Reserve snapshot/copy or retention leases before publication; recording continues independently with writable capacity not covered by the Freeze lease. | Freeze waits for recorder shutdown/finalization while holding pages or queue capacity needed by the recorder. | Fail Freeze before source switch if the full lease/copy envelope cannot be reserved; recording remains active. |
| Save, Freeze and export share one source | Each operation receives its own generation-bound reader lease; physical bytes for the shared immutable source are counted once, lease records independently. | One reader waits for another reader to release a lease while retaining a resource needed by that reader; partial multi-page lease acquisition is retained indefinitely. | Reject the new reader before publishing a partial descriptor; existing readers complete and release independently. |
| Sample replacement overlaps render and analysis | Decode/prepare a candidate under its root reservation; publish at the approved safe point; old generation remains charged until every render/analysis reader is quiescent. | Loader or coordinator holds ledger serialization while waiting for the render callback or analysis worker to release the old generation. | Candidate is rejected before publication if candidate + old + retirement envelope cannot fit; old sample remains authoritative. |
| Device reconfiguration overlaps an old callback | Prepare the full candidate device/render generation while old resources remain valid; use exact platform fence and in-flight return evidence before old reclamation. | Reconfiguration holds a coordinator lock or callback-owned resource while waiting for IOProc stop/destroy or callback return. | Keep old anchor/payload charged or quarantined; do not claim clean reconfiguration or free by timeout. |
| MIDI reconnect overlaps old producer and consumer | Prepare/reserve candidate queue set; old producer no-future-entry/return and audio-consumer drain are separate; stale generations are rejected. | Receive callback waits for audio consumer; consumer waits for producer callback; old queue storage is reused after unregister alone. | Keep old queue/anchor charged until both producer and consumer predicates hold; reject/defer candidate if overlap capacity is unavailable. |
| Restore overlaps current runtime | Parse/decode/migrate a candidate under one root while current runtime remains authoritative; publish only a complete validated candidate. | Restore stops or locks the current runtime while waiting for candidate decode, or a candidate worker waits for a resource held by the current runtime's readers. | Dispose the failed candidate after its own children/readers close; preserve prior runtime and project. No multiple-open-document policy is inferred. |
| Global Freeze across four participants | One root transaction, four participant outcomes and one logical boundary; preparation and evidence collection are asynchronous. | A participant holds a shared coordinator/ledger lock while waiting for another participant; four participants each reserve/hold resources needed by the next in a cycle. | AC-AUD-028 remains blocking for mixed-result commit semantics. No successful-subset or all-or-nothing outcome is inferred; transaction-publication failure switches none. |
| Shutdown overlaps all domains | Validate and seal the accepted set atomically; run only pre-reserved close-scope work; collect owner status asynchronously; retire/dispose after fences and readers. | Shutdown holds ledger serialization while waiting for a callback/worker/save; a child waits for new ordinary admission after the seal; callback waits for close-scope coordinator work. | Preserve exact unresolved charges/quarantine. Aggregate status is not clean while any required obligation is pending. Process-exit policy remains open. |
| Persistent-owner transfer races root close | Destination records/capacity are prepared; transfer and root-close validation serialize; same TransferID reconciles an unknown acknowledgement. | Source owner holds an exclusive resource while waiting for root close, while root close waits for the source's transfer acknowledgement under the same lock. | Either transfer commits before root-close validation or root close remains blocked. Never release the only confirmed owner. |
| One domain quarantines while others finish | Quarantine retains only its exact identity/charges; unrelated domains may progress if their resource/capacity dependencies are disjoint. | Global “all domains stopped” lock prevents unrelated cleanup, or a quarantined domain monopolizes a shared completion pool required by every other domain. | Continue independent cleanup where capacity permits; aggregate shutdown remains non-clean and reports the exact unresolved domain. |

The table describes dependency ordering only. It does not add product behavior, change recording/Freeze semantics, approve a Save/Discard/Cancel choice, or resolve any owner-gated policy.

## 5. Resource-specific cycle hazards

### 5.1 Coordinator and completion destinations

The coordinator must not synchronously wait for a worker while retaining the only path by which that worker can publish its result. Each attempt receives a pre-reserved completion destination before dispatch. The worker publishes one immutable terminal outcome and separately relinquishes its writer capability; the coordinator consumes/reconciles it later. Result consumption and writer fencing remain distinct.

### 5.2 Worker slots and nested work

A bounded executor can deadlock even without a mutex: if every occupied worker blocks waiting for child work queued to the same pool, no slot remains to run the children. The architecture therefore forbids blocking parent-to-child waits on a shared bounded pool unless a separate child execution capacity is already reserved and independently schedulable. The chosen executor must later prove this property.

### 5.3 Reader leases and writable pages

A reader lease protects a specific generation/range; it must not be treated as a global lock on the recorder. Recording/Freeze contracts reserve writable-page headroom separately. If a complete lease set cannot be obtained, the operation fails before descriptor publication rather than holding a partial set while waiting for the recorder or another reader.

### 5.4 Callback producer and consumer

Producer quiescence and consumer drain are independent. A producer callback cannot wait for the audio consumer, and the audio consumer cannot join or drain a producer callback. Stop/unregister/disconnect is not substituted for in-flight return or consumer drain. Queue/anchor storage remains charged until all applicable predicates hold.

### 5.5 Retirement and disposal

Publication reserves the complete retirement and disposal-completion path before the safe-point handoff. The audio callback does not wait for retirement capacity or disposal. The retirement collector does not hold coordinator serialization while waiting for a reader or callback fence. Disposal completion is consumed after the disposer has relinquished the relevant resource.

## 6. Static review procedure

For each required overlap scenario:

1. Enumerate actors and execution contexts; distinguish callback producers, audio consumer, non-RT workers, readers, domain owners and coordinator.
2. Enumerate finite resources held by each actor: worker slot, root/child reservation, permit, completion destination, reader lease, queue slot, callback anchor, retirement/disposal record and any selected implementation lock.
3. Mark prerequisite, synchronous wait-for, ownership/retention and completion-delivery edges separately.
4. Compute strongly connected components of the synchronous wait-for graph. For each non-trivial component, verify whether every edge has a resource-hold dependency and whether any actor has an independent progress path.
5. Inspect capacity deadlock separately: determine whether all units of a pool can be held by actors waiting for work that needs the same pool.
6. Verify that every required completion/failure path was reserved before dispatch/registration/publication and that no callback must wait to report it.
7. Verify the failure path: timeout/unknown evidence retains the same generation and charges; it does not pretend the cycle has been broken.
8. Record unresolved scheduler/API assumptions as open evidence, not as passed liveness claims.

A prerequisite cycle with asynchronous event delivery is a design smell that needs a progress argument, but it is not automatically a deadlock. Conversely, a capacity deadlock can exist without a conventional lock cycle.

## 7. Conditional safety and liveness claims

The proposed architecture may claim the following only when the implementation supplies the corresponding evidence:

- **NoRTWait:** audio/render, MIDI receive and device callback contexts never wait for cross-domain work or coordinator capacity.
- **NoCoordinatorHoldAcrossWait:** serialized ledger mutation is never retained across external work or domain evidence waits.
- **NoPartialAdmission:** all required byte and non-byte capacity is reserved before materialization, registration, activation or publication.
- **NoNestedPoolWait:** a bounded worker never blocks a slot while waiting for child work that needs the same exhausted pool.
- **NoLeaseWaitCycle:** a reader's completion does not require an owner action that is waiting for that reader's lease to release.
- **NoProducerConsumerCycle:** producer callback return and consumer drain are independently observable and neither waits on the other.
- **NoUnreservedCompletion:** every accepted attempt has a pre-reserved terminal/failure destination and writer-fence lifecycle.
- **NoPrematureRootClose:** root close is blocked until all children, transfers, readers, callbacks, workers, retirement and disposal are reconciled.
- **NoFalseCleanStatus:** quarantine, OutcomeUnknown, missing fence evidence or incomplete disposal prevents a clean aggregate status.

These rules constrain the architecture but do not prove scheduler fairness, platform callback liveness, bounded completion time or finite numeric capacity. Those remain evidence gates.

## 8. Planned deterministic fixtures

The following are design fixtures for a future authorized validation phase. They are not formal acceptance IDs and are not executed tests.

| Fixture | Stimulus | Required oracle |
|---|---|---|
| RES-WFG-01 | Save captures generation N while recording advances to N+1 | Save completes or fails independently; recorder does not wait for Save; exact watermark and dirty generation remain correct |
| RES-WFG-02 | Freeze preparation overlaps active recording and page wrap | No recorder-stop wait; full lease/writable envelope is reserved before publication or Freeze fails before switch |
| RES-WFG-03 | Save, Freeze and export read one immutable source concurrently | One physical-byte charge, independent leases; no partial lease hold-and-wait |
| RES-WFG-04 | Sample replacement overlaps render and analysis readers | Candidate preparation does not hold coordinator serialization; old generation releases only after all readers quiesce |
| RES-WFG-05 | Device reconfiguration overlaps an in-flight old IOProc callback | No coordinator/callback wait cycle; old anchor/payload remains charged until exact fence and return evidence |
| RES-WFG-06 | MIDI reconnect overlaps old producer callback and audio-consumer backlog | Producer return and consumer drain remain separate; neither side waits on the other; old queue is not reused early |
| RES-WFG-07 | Restore candidate preparation fails while current runtime is active | Current runtime remains authoritative; candidate children/readers/disposal finish without blocking current runtime |
| RES-WFG-08 | Four Global Freeze participants complete in different orders | One root/one boundary; AC-AUD-028 remains unresolved; no participant holds a shared lock while waiting for another |
| RES-WFG-09 | Shutdown begins with Save, Recording, Freeze, MIDI and device obligations pending | Pre-seal manifest covers all obligations; post-seal work uses reserved close-scope capacity; no callback/worker waits for coordinator |
| RES-WFG-10 | Persistent-owner transfer acknowledgement is lost while root close starts | Same TransferID reconciles; transfer commit or root close wins serialized ordering; no owner/charge is lost |
| RES-WFG-11 | Every bounded worker slot is occupied by parent tasks with queued child work | Static oracle detects capacity deadlock; implementation must use nonblocking continuation or separately reserved child capacity |
| RES-WFG-12 | Coordinator receives worker completion while a ledger operation is pending | Completion publication does not wait on coordinator lock; coordinator does not hold serialization while awaiting worker |
| RES-WFG-13 | Completion-destination pool reaches its enforced maximum | New work is rejected before dispatch/activation; existing producers never block to publish; no unbounded fallback allocation |
| RES-WFG-14 | One domain enters Quarantine while unrelated domains finish | Independent domains progress where resources are disjoint; quarantined charges remain; aggregate status is not clean |
| RES-WFG-15 | Timeout occurs on a wait edge with a reader/callback still active | Timeout does not release the held resource or mark the cycle safe; same identity remains unresolved/quarantined |
| RES-WFG-16 | Inject a synthetic multi-domain wait-for cycle and a prerequisite-only cycle | True hold-and-wait SCC is detected; asynchronous prerequisite cycle is not mislabeled as a proven deadlock; evidence gaps remain explicit |

**Shared oracle:** immutable actor/operation/root/resource identities and generations; held-resource set per wait edge; edge class; reserved capacity provenance; completion destination; reader/producer/worker evidence; exact release predicate; and aggregate status. Assert no RT wait, no coordinator hold across external wait, no unreserved completion, no partial admission, no stale-generation mutation, no timeout release, no implicit product-policy change and no CleanShutdownEligible while a required obligation remains unresolved.

## 9. Decision and scope consistency

- **DEC-025:** recording/persistence identity and unsaved-recording behavior remain authoritative. Save captures a coherent committed range; this analysis does not require recording to stop.
- **DEC-042:** Freeze remains an immutable Source Snapshot; independent recording continues. No new Freeze behavior is introduced.
- **AC-AUD-028:** mixed-result Global Freeze commit policy remains OPEN. The four-participant transaction is preserved; neither successful-subset nor all-or-nothing is selected here.
- **DEC-043:** active architecture work remains Standalone-only. AU/VST3 host waits, callback contracts, adapter work and host research are not added.
- **Multiple-open-document policy:** remains owner-gated. The analysis does not infer simultaneous independent document roots.
- **DECISIONS_LOG:** no decision is added, changed or superseded by this proposal.

## 10. Open evidence and non-claims

The following remain open: Q-T01/Q-T03 framework and macOS target; Q-T07 measured CPU/memory/concurrency maxima; Q-T15 persistence durability/migration; Q-T16 decoder-private workspace; Q-T17 device/callback API fences; executor topology and scheduling fairness; finite worker/reader/producer/callback/completion maxima; concrete record capacities; process-exit behavior with unresolved callback anchors; AC-AUD-028; and multiple-open-document policy.

No lock order can be finalized before the synchronization design is selected. No numeric pool bound or deadlock-free/liveness claim is made. This document closes no readiness gate and authorizes no implementation, DSP, Plugin Shell, AU/VST3 host work, benchmark, hardware test or Phase 5 execution.
