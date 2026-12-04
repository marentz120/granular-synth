# Phase 3 — Bounded Completion Channels, Status Propagation and Starvation Analysis

**Version:** 0.1 — Standalone completion/status channel contract (2026-11-29)  
**Status:** Conditional architecture proposal; no queue, executor, scheduler, synchronization primitive, numeric capacity or implementation is approved.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 host callbacks, host status delivery and plugin-specific completion behavior remain deferred.  
**Authority:** DEC-020/025/028/039/040/042/043; GS-ARC-006/007; GS-MID-001…008; GS-PRS-001…009; GS-SMG-001…021; GS-NFR-001/005/008; IF-01/03/05/06/07/09/11/12.  
**Related contracts:** Bounded Permit and Completion-Record Capacity Proof; Replay Compaction and Generation Fencing Audit; Replay Namespace Capacity and Worker Termination Proof; Worker Boundary Inventory and Fence Evidence Matrix; Executor and Callback Quiescence Evidence Gate; Callback Context Reclamation Protocol; Shutdown Dependency Graph; Cross-Domain Wait-For Ordering and Deadlock Analysis.

## 1. Finding and proof boundary

The existing Standalone documents require a pre-reserved terminal destination for every accepted asynchronous attempt, generation-bound replay identity, writer fencing, result consumption, exact-once ledger reconciliation and an owner-reported shutdown status vector. They do not yet provide one consolidated contract for the different information carried through those paths.

The critical distinction is:

1. **Terminal outcome** answers what happened to one accepted operation. It is immutable, identity-bound and exact-once.
2. **Domain status** describes the latest known state of an operation or subsystem. It is revisioned and may be coalesced only within the same identity.
3. **Coordinator reconciliation** records whether the terminal evidence has been consumed and its corresponding ledger transition committed.
4. **Diagnostics/telemetry** are observational only. They may be sampled or dropped and never prove completion, ownership transfer, resource release or clean shutdown.

These are separate facts and separate lifetimes. A visible status update is not a terminal result; a terminal result is not a writer fence; a writer fence is not result consumption; result consumption is not automatically ledger commit; and a UI display is not domain evidence.

This document is a conditional structural contract. It does not prove a concrete scheduler's fairness, finite numeric capacity, runtime liveness, callback API semantics or implementation correctness. Those require selected implementation/API evidence and later authorized verification.

## 2. Channel and record taxonomy

| Record/channel class | Authoritative producer | Consumer | Coalescing / loss rule | Reuse predicate |
|---|---|---|---|---|
| Terminal outcome record | Exact worker/domain attempt owner | Non-RT domain owner and/or Resource Coordinator | Never coalesce distinct operation identities; duplicate same-identity delivery is idempotent | Result consumed/reconciled **and** every required writer/producer fence is established |
| Writer-fence evidence | Executor or domain owner that can prove the exact writer scope ended | Owning domain / coordinator | Never infer from terminal status, timeout, cancellation or queue emptiness | Exact producer epoch and destination can no longer be written |
| Domain status snapshot | Domain owner | Application lifecycle coordinator; optional UI observer | Latest revision may replace an older snapshot for the same immutable identity | Same-identity snapshot slot can be safely advanced; no terminal/replay record is overwritten |
| Coordinator reconciliation receipt | Resource Coordinator after serialized ledger transition | Domain owner / lifecycle coordinator | Exact-once; duplicate acknowledgement is idempotent | Owning operation/transfer identity is fully reconciled and no retry can mutate the old destination |
| Lifecycle aggregate status | Application/document lifecycle coordinator, derived from owner evidence | UI, shutdown controller and diagnostics | Snapshot may be refreshed/coalesced by generation and revision | Older generation is fenced and no consumer can mistake it for the current one |
| Diagnostic/telemetry record | Any approved non-RT observer | Logging/diagnostic consumer | May be sampled or dropped | Does not participate in correctness or capacity-release decisions |

A channel is a logical ownership/delivery contract, not a mandate to use a FIFO queue. The implementation may use slots, mailboxes, bounded queues or another mechanism only after its concurrency, capacity, ordering and reclamation semantics are evidenced. No primitive is selected here.

## 3. Terminal outcome protocol

Every accepted asynchronous attempt is identified by the existing immutable operation identity: domain, root ID/generation, producer slot/epoch, non-wrapping sequence, operation kind and canonical payload identity as defined by the replay contract. A reusable address, queue index or slot number is not identity.

Before dispatch or activation, admission must reserve:

- the attempt/execution identity and its bounded side-effect scope;
- one terminal-result destination for that exact attempt;
- the required completion-writer/replay retention;
- the applicable domain-status/lifecycle identity;
- the coordinator reconciliation capacity;
- the failure/quarantine retention needed if any outcome or fence becomes unknown.

The terminal record carries the exact operation identity, terminal classification, domain-owned evidence references, result payload/digest where applicable, and the predecessor/revision needed for idempotent reconciliation. It does not claim writer termination or release a resource merely because a result was published.

Publication and consumption may occur in either order relative to a valid writer fence. The destination remains unavailable for reuse until both required facts exist:

- the terminal result has been consumed/reconciled; and
- the exact writer/producer epoch is fenced from any later write.

If a result arrives before the fence, it may be recorded and reconciled, but its destination remains retained. If the fence arrives first, the destination remains retained until the result is consumed or the attempt is explicitly reconciled as an evidenced no-result terminal case. A missing result is not silently converted to success.

A duplicate with the same full identity and same payload digest returns the already-authoritative outcome and cannot perform a second ledger transition. A conflicting payload under the same identity is rejected before ledger mutation and quarantined as an identity-integrity failure. Stale generations are rejected before touching a current slot.

## 4. Status propagation is a separate, monotonic projection

A domain status snapshot is a projection of domain-owned facts, not a replacement for the evidence records above. Each snapshot is scoped by immutable domain/entity/root generation and a monotonic revision. Wall-clock time, arrival order and UI polling frequency are not correctness predicates.

The snapshot should expose independent facets rather than one misleading linear state:

| Facet | Example values | Authority |
|---|---|---|
| Execution | NotStarted / Running / Terminated / OutcomeUnknown | Executor/domain owner |
| Side effects | Open / Closed / Unknown | Domain owner with exact scope evidence |
| Terminal result | NotPublished / Published / Consumed / Unknown | Attempt owner and consumer |
| Writer fence | Unfenced / Fenced / Unknown | Exact writer-capability owner |
| Readers/consumers | Outstanding / Drained / Unknown | Each reader or consumer owner |
| Persistence | NotRequested / Staging / Committed / Failed / Unknown | Persistence owner |
| Ledger | Pending / Committed / ReconcileUnknown | Resource Coordinator |
| Retention | Active / Retiring / Quarantined / Released | Resource owner plus coordinator accounting |

The application lifecycle coordinator derives aggregate states such as Pending, Succeeded, Failed, OutcomeUnknown, Quarantined and CleanShutdownEligible from these facets. It may not manufacture missing evidence or treat an absent status message as success.

A status consumer that observes a revision gap, stale generation or invalid transition must request an authoritative non-RT snapshot from the owning domain. It must not infer the missing transitions. An older revision cannot overwrite a newer one. A newer status snapshot cannot overwrite a distinct terminal result, replay record, fence or reconciliation receipt.

The UI is an observer only. Correctness and shutdown eligibility cannot depend on UI polling, UI thread progress or delivery of a cosmetic progress notification.

## 5. Bounded delivery and capacity accounting

Terminal, status, reconciliation and diagnostic records have different loss and retention rules. They must not be collapsed into one undifferentiated completion pool unless a proof shows that their lifetimes cannot coexist and that one physical record can safely transfer between those states without a gap.

For each domain (d), define symbolic capacities:

- (Cap_{term,d}): terminal-result destinations;
- (Cap_{status,d}): generation-bound status identities/snapshots;
- (Cap_{recon,d}): coordinator reconciliation receipts or equivalent reserved ledger outcomes;
- (Cap_{life,d}): lifecycle/quarantine/control records required to preserve unresolved state.

For every record class (x) and every feasible simultaneous obligation set (F):

[
Cap_{x,d} geq max_{F in \mathcal{F}_d}
\sum_{o \in F} need(o,x)
]

The global pool must cover the maximum feasible overlap across domains. A shared pool is acceptable only with an explicit no-coexistence or safe in-place record-transfer proof. Per-domain partitioning must not hide shared control, close-scope, persistent-owner or quarantine obligations.

Accounting rules:

- Physical allocation bytes remain separate from all non-byte records.
- A terminal result, writer-fence destination, status snapshot, replay identity, reconciliation receipt, reader lease, callback anchor, retirement ticket, disposal completion and quarantine identity are separate classes unless a safe lifetime-transfer proof says otherwise.
- A status snapshot may reuse its own same-identity slot as the revision advances; it may not consume or overwrite a terminal/replay destination.
- A terminal destination is reserved before dispatch, not when the worker finishes.
- Reconciliation capacity is reserved before the operation crosses its admission boundary; the coordinator cannot assume that it can allocate a receipt after a terminal event.
- Quarantine capacity is reserved before callback registration, worker dispatch, activation or publication as already required by the failure-retention contracts.
- Any shared-pool reduction must account for simultaneous producer publication, coordinator consumption, writer-fence arrival, status refresh and shutdown aggregation.

No numeric maximum is assigned. Existing (J_d), (X_d), (Cw_d), replay, permit, reader, retirement and close-scope maxima remain authoritative where already defined; the new symbolic classes must be reconciled with them, not multiplied or double-charged without checking record lifetime.

## 6. Saturation, backpressure and failure handling

**Before admission/dispatch:** if any required terminal, replay, status, reconciliation or failure-retention destination is unavailable, reject or defer the new operation before dispatch, registration, activation, materialization or publication. Do not partially reserve and then wait for another domain to free capacity.

**After acceptance:** the reserved destination must already exist. If publication nevertheless reports an unknown outcome, the exact attempt, writer destination and all related charges remain retained/quarantined. A capacity overrun after acceptance is an invariant violation, not permission to overwrite an older result, allocate fallback storage or drop the terminal outcome.

**Coordinator unavailable or delayed:** producers publish only to their already-reserved non-RT-safe destination and return. They do not wait for coordinator serialization. The coordinator later consumes/reconciles by identity. No producer retains a coordinator lock or waits while holding a finite resource required by the coordinator.

**Status channel full:** coalesce only a newer snapshot for the same immutable identity when the storage lifetime and revision rules permit it. If a new identity has no reserved status destination, reject it before admission. Do not discard an unresolved operation's only lifecycle record.

**UI/diagnostic consumer stopped:** operation correctness, terminal delivery, resource retention and shutdown reconciliation continue independently. Diagnostic loss does not alter owner state.

**Timeout/cancellation:** neither creates a terminal result nor proves writer/reader/callback closure. OutcomeUnknown retains all unresolved records and bytes until same-identity evidence resolves the state.

## 7. Starvation and service-progress contract

Capacity reservation prevents untrackable accepted work; it does not by itself prove that a consumer will run. Liveness requires a separate service-progress argument for the selected non-RT executor/coordinator and every bounded consumer.

The implementation design must identify:

1. which producer classes can publish into each destination;
2. which consumer owns each destination and its maximum service batch;
3. whether one busy domain can monopolize a shared consumer or control lane;
4. whether a high-priority stream can indefinitely postpone lower-priority Save, recording, Freeze, MIDI/device or retirement reconciliation;
5. how shutdown/close-scope control work progresses without permanently starving ordinary accepted results that must be reconciled first;
6. what bounded backlog/arrival assumptions make a service guarantee possible.

Required structural properties:

- A producer never blocks waiting for completion capacity after it has been admitted.
- A consumer never waits synchronously for a producer that needs the consumer's own slot, lock or queue capacity to publish.
- One domain's unbounded or repeated status refresh cannot consume terminal-result or reconciliation capacity.
- A domain with a finite admitted terminal result cannot be starved indefinitely by another domain's status traffic.
- Close-scope/control traffic has reserved capacity, but its service priority must not erase already accepted terminal/reconciliation obligations.
- A quarantined domain retains its own unresolved capacity; unrelated domains may progress only when their resources and service paths are disjoint.
- Any claimed fairness/bounded-wait property must be proved against the selected executor, scheduling policy, finite workload envelope and queue/slot topology. Without that evidence, the design must state that liveness is unproven.

No round-robin, weighted-fair, priority, executor or scheduler policy is selected by this document. A future design must specify one and show that it cannot create priority inversion or capacity deadlock.

## 8. Real-time boundary

Audio/render, MIDI receive and device callbacks must not:

- allocate/deallocate or construct dynamic status/completion objects;
- wait, block, join, drain or retry;
- acquire coordinator serialization or mutate the Resource Coordinator ledger;
- perform file/log/UI work;
- create an unreserved completion destination or overwrite a live record.

A callback may contribute only the bounded, pre-reserved, non-blocking evidence explicitly permitted by its domain contract and selected API. The concrete handoff primitive and memory-order proof remain open. Callback return, external no-future-entry, audio-consumer drain, MIDI producer quiescence and terminal-result reconciliation remain distinct facts.

## 9. Cross-domain status ownership

| Domain | Evidence owner | Status consumer | Must not be inferred from |
|---|---|---|---|
| Sample load/replacement and analysis | Loader/analysis and sample lifecycle owners | Project lifecycle coordinator | Worker completion alone; old reader count sampled before seal |
| Recording | Recording writer/finalizer | Recording/project lifecycle owner | Stop request, last observed block or UI progress |
| Per-layer/Global Freeze | Freeze participant and snapshot owners | Freeze/project lifecycle owner | One participant's result; AC-AUD-028 remains owner-gated |
| Save/Restore/migration/export | Persistence transaction owner | Project lifecycle coordinator | Serializer return without exact commit/rollback evidence |
| Audio/device generation | Device and render-generation owners | Device/application lifecycle coordinator | Device stop/destroy or builder completion without callback/consumer fences |
| MIDI endpoint/queue | MIDI producer and audio consumer owners | MIDI/application lifecycle coordinator | Disconnect, empty queue snapshot or producer control-plane completion alone |
| Retirement/disposal | Resource owner and disposal collector | Resource Coordinator | Retirement request, worker exit or elapsed timeout |
| Application shutdown | Application lifecycle coordinator derives aggregate | Shutdown controller/UI | Empty task queue, missing status event or one domain's success |

No status layer supersedes the domain owner's authority. The Resource Coordinator owns serialized accounting and reconciliation, not the truth of platform callback or persistence completion.

## 10. Planned validation fixtures — not executed

The following are Phase 5 design fixtures only. They are not formal R1 acceptance IDs and are not authorized or executed by this document.

| Fixture | Stimulus | Required oracle |
|---|---|---|
| RES-COMP-01 | Accepted attempt reaches dispatch without a terminal destination | Admission/dispatch is rejected before the boundary |
| RES-COMP-02 | Same terminal result is delivered twice with identical identity/digest | One authoritative outcome and one ledger transition |
| RES-COMP-03 | Terminal result is consumed before the exact writer fence | Result may reconcile; destination remains charged and cannot be reused |
| RES-COMP-04 | Writer fence arrives before terminal-result consumption | Destination remains charged until result consumption/reconciliation |
| RES-COMP-05 | Coordinator is delayed while a worker publishes a reserved result | Producer does not block or access coordinator serialization |
| RES-COMP-06 | Terminal/reconciliation capacity is full before a new operation | New operation is rejected/deferred before dispatch; no partial reservation |
| RES-COMP-07 | Accepted producer reports destination unavailable or OutcomeUnknown | Exact attempt is quarantined; no overwrite, fallback allocation or timeout release |
| RES-COMP-08 | Many status revisions arrive for one immutable identity | Same-identity snapshot advances monotonically; terminal/replay records remain untouched |
| RES-COMP-09 | Older status revision arrives after a newer revision | Older revision is rejected without state regression |
| RES-COMP-10 | Status consumer misses revisions or restarts | It requests an authoritative snapshot; it does not infer success from a gap |
| RES-COMP-11 | UI/diagnostic consumer is stalled or disconnected | Terminal result, ledger reconciliation and resource retention continue |
| RES-COMP-12 | One domain floods status updates while another has a terminal result | Status traffic cannot consume the other domain's terminal/reconciliation reservation |
| RES-COMP-13 | One domain continuously publishes while a second domain has finite accepted work | Selected service policy gives the second domain its documented service opportunity |
| RES-COMP-14 | Close-scope control traffic overlaps accepted Save/Recording/Freeze completions | Reserved control capacity progresses without starving required accepted-result reconciliation |
| RES-COMP-15 | One domain is quarantined while disjoint domains publish and reconcile | Disjoint domains progress; aggregate shutdown remains non-clean |
| RES-COMP-16 | Reconciliation acknowledgement is lost after ledger commit | Same identity is reconciled idempotently; no second mutation or premature slot reuse |

Shared oracle: immutable operation/root/domain/producer identities and generations; terminal digest; status revision; writer-fence evidence; consumer identity; reservation provenance; capacity class; ledger revision; exact-once transition count; held-resource set; and aggregate lifecycle status.

## 11. Evidence still required

| Evidence | Required source | State |
|---|---|---|
| Per-domain terminal/status/reconciliation producer-consumer inventory | Proposed Standalone boundary map in [Per-Domain Completion Producer/Consumer and Capacity Reconciliation Matrix](PHASE3_PER_DOMAIN_COMPLETION_PRODUCER_CONSUMER_AND_CAPACITY_RECONCILIATION_MATRIX.md); implementation/API approval remains OPEN | DOCUMENTED / EVIDENCE OPEN |
| Per-domain terminal/status/reconciliation maxima | Approved concurrency envelope plus bounded operation and overlap maxima | OPEN |
| Shared-pool/no-coexistence proof | Record lifetime and ownership-transfer analysis | OPEN |
| Selected completion/status handoff mechanism | Approved executor/channel design with memory-order and reclamation evidence | OPEN |
| Coordinator service policy and starvation bound | Selected scheduler/executor plus finite workload assumptions | OPEN |
| Callback evidence handoff | Exact Core Audio/Core MIDI API and callback-context proof | OPEN |
| Status snapshot freshness/recovery | Domain owner revision and snapshot protocol | OPEN |
| Quarantine and shutdown aggregate propagation | Lifecycle owner evidence and process-exit policy | OPEN |
| UI/diagnostic decoupling | Architecture review confirming no correctness dependency | OPEN |

This task does not require a new product-owner decision. It leaves implementation-dependent evidence open rather than selecting a queue, scheduler, fairness policy or numeric capacity by assumption.

## 12. Disposition and non-claims

This contract closes a documentation gap between pre-reserved completion destinations, owner-reported lifecycle status and exact-once coordinator reconciliation. It makes terminal results non-coalescible, allows only same-identity status-snapshot coalescing, and separates capacity safety from service fairness/liveness.

It does **not** prove a finite numeric bound, scheduler fairness, bounded completion latency, callback quiescence, persistence durability, process-exit safety or implementation correctness. It closes no Standalone readiness gate.

DECISIONS_LOG remains unchanged. DEC-025/028/039/040/042/043 and the DEC-043 Standalone-only execution boundary remain unchanged. AC-AUD-028 and multiple-open-document policy remain owner-gated. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124 unless separately re-audited and approved.

No source code, DSP, Plugin Shell, UI, AU/VST3 host research/implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution or PR merge was performed.

## 13. Per-domain producer/consumer and capacity reconciliation — 2026-11-30

The [Per-Domain Completion Producer/Consumer and Capacity Reconciliation Matrix](PHASE3_PER_DOMAIN_COMPLETION_PRODUCER_CONSUMER_AND_CAPACITY_RECONCILIATION_MATRIX.md) now maps each Standalone accepted boundary to its terminal producer, first domain consumer, Resource Coordinator consumer, status owner, independent fence/release evidence and existing capacity symbols.

The matrix reconciles Cap_term,d, Cap_recon,d, Cap_status,d and Cap_life,d against A_d, J_d, X_d, Cw_d, typed materialization/extension/cancellation/disposal outcomes, S_max/P_max, R_max/RetireDoneSlots, L_max and replay/persistent-owner records. These are logical capacity classes, not additive pools by default. A shared physical record is counted once only after an explicit in-place lifetime-transfer proof; otherwise coexisting identities require separate capacity.

The documentation inventory is now mapped. Executor/API guarantees, numeric maxima, status/lifecycle backing storage, coordinator service fairness and all implementation evidence remain OPEN. No readiness gate is closed and no Phase 5 fixture is executed.

## 14. Completion record coexistence and slot reuse — 2026-11-30

The [Completion Record Lifetime Coexistence and Shared-Pool Transfer Proof](PHASE3_COMPLETION_RECORD_LIFETIME_COEXISTENCE_AND_SHARED_POOL_TRANSFER_PROOF.md) supplies the missing slot-level proof behind the logical channel taxonomy.

- Terminal outcome, writer-fence evidence and coordinator reconciliation may coexist. One Cw envelope can represent them only with disjoint reserved fields and independently valid producer/consumer ownership; otherwise separate destinations are required.
- Result consumption and writer fencing remain independent. Cw storage is reusable only after both applicable facts, exact reconciliation and retry/replay closure.
- A terminal result may transition to a compact reconciliation receipt only after the domain consumer no longer needs the result payload; the replay tombstone remains separately retained when its lifetime extends beyond the receipt.
- Status snapshots may coalesce only for the same immutable identity and newer revision. They cannot overwrite terminal results, replay identities or quarantine records.
- Diagnostics remain outside correctness-critical terminal, fence, reconciliation and quarantine capacity.

RES-COEX-03…06/15/18 are planned fixtures only. No queue primitive, composite ABI, numeric capacity or scheduler policy is selected.
