# Phase 3 Bounded Retirement and Completion Capacity Proof

**Version:** 0.1 — symbolic capacity dependency proof (2026-11-29)  
**Status:** Conditional architecture proof; finite numeric capacities and implementation remain OPEN.  
**Scope:** macOS Standalone R1 only under DEC-043. AU/VST3 callback and host-reader inventories remain deferred until the Standalone readiness gate.  
**Authority:** DEC-017/020/025/028/042/043; GS-ARC-006/007; GS-MID-001…006; GS-SMG-001…021; GS-PRS-001…009; GS-NFR-001/005/008; IF-01/03/05/06/07/09/11.  
**Related contracts:** Resource Coordinator Admission Transaction Audit; Threading and Ownership; Sample and State Lifecycle; State I/O Scheduling; Memory Admission and Render Capacity.

## 1. Finding and proof boundary

The current architecture requires a retirement credit before a structural swap, generation-bound reader leases, a bounded non-RT collector and boundary-specific completion ownership. The remaining gap is that the documents do not yet connect the concrete Standalone producer/reader classes to a finite number of simultaneously outstanding retirement tickets and completion records.

This document supplies that missing **symbolic dependency model**. It proves the safety invariant conditionally:

> If every credit-bearing operation has finite enforced admission and displacement bounds, and the complete retirement/reader/completion capacity bundle is reserved before publication, then no successful publication can create an old generation without a reserved reclaim destination. Capacity exhaustion rejects a later publication before its swap.

It does **not** prove a finite numeric bound today. Several maxima are not specified or evidenced (see §7). It also does not prove liveness: a reader may remain active indefinitely. In that case its ticket remains occupied and later structural work is backpressured; the system preserves safety rather than reclaiming early.

## 2. Terms that must not be conflated

- **Retirement unit:** one distinct displaced object/allocation generation that requires deferred destruction or safe reuse. Count by generation/ownership identity, not by aliases or readers.
- **Reader claim:** one bounded owner that may still access a generation. Multiple reader claims can delay one retirement unit; they do not create multiple retirement units.
- **Retirement credit:** a pre-publication reservation bound to the exact expected old generation and its reclaim destination.
- **Completion record:** a bounded, durable observation of one asynchronous boundary (preparation, publication, reader release, retirement or persistence). It cannot be dropped or overwritten while its owner still relies on it.
- **Producer stream:** one callback execution context proven serialized with respect to itself, as already defined for MIDI ingress. A device label alone is not a producer-count proof.

A rolling-recording page lease remains a retention-capacity claim, not automatically a structural retirement unit. The page's physical bytes are counted once; each independent reader consumes its own lease metadata; the page becomes writable only after its final valid lease is released.

## 3. Standalone producer and retirement-unit inventory

The inventory below is the set of producer classes evidenced by the current architecture documents. “One generation” means one distinct old object-generation, not one pointer alias. The per-operation maximum remains a variable until the implementation boundary and admission policy establish it.

| Domain / operation | Non-RT request owner and publication producer | Retirement unit to count | Readers or quiescence conditions |
|---|---|---|---|
| Sample load/replacement | Loader/analysis owner prepares; loader publishes a structural command | Each distinct old sample asset generation displaced by the accepted slot/graph change | Active voices, grains and Sampler playback heads retaining the old asset; any documented analysis/copy worker retaining a published handle |
| Runtime graph / FX / patch replacement | Message/UI request is marshalled to the structural-update owner; prepared graph producer publishes | Each distinct old graph or independently owned FX/patch allocation generation actually displaced | Audio render; voices/grains or effect tails only where they retain that object; any explicit non-RT reader |
| Device / render reconfiguration | Device-configuration owner prepares a complete render generation | Old render configuration, scratch/workspace and rate-dependent allocation generations that are distinct physical objects | Any in-flight callback or render worker that can still reference the old generation; initial R1 optional RT workers are disabled |
| MIDI topology / reconnect | MIDI-device service prepares a complete producer-queue set and publishes topology | Each distinct old queue-set generation retained across disconnect/reconnect | Old endpoint producer callbacks must be quiescent and the audio consumer must have finished reading, draining or rejecting old-generation records |
| State restore | State-I/O/restore owner prepares a complete candidate graph and publishes one safe-point transaction | Every distinct old runtime/sample/recording/Freeze object generation actually displaced by the restore; shared allocations are deduplicated by identity | Audio render, voices/grains/Sampler heads, any callback still using the old render generation, and any serializer/copy reader holding a separate lease |
| Freeze source switch | Freeze capture coordinator prepares immutable snapshots and publishes one bounded transaction | Each distinct old per-layer source/snapshot object generation displaced; a four-layer transaction must count every distinct displaced generation, while shared physical payloads remain deduplicated | Voices/grains using the prior source, capture/copy readers and state serializers holding source leases; AC-AUD-028 still controls mixed-preparation behavior |
| Recording pool / page-generation rotation | Recorder owns the writer and capture-generation transition | Page/segment generations are primarily retention/writable-capacity units; count a retirement ticket only when a distinct backing object is actually displaced | Freeze, export, save and copy readers holding generation-bound leases; the recorder writer is a producer, not a reader |
| Grain/voice/render-pool replacement | Render/device preparation owner publishes a prepared pool generation | Each distinct old fixed pool/table/workspace generation displaced | Audio render and any voice/grain reference that can outlive the swap; numeric pool cardinalities remain Q-T07 evidence gates |

The active Standalone thread inventory also identifies Message/UI, Loader/analysis, Housekeeping/state-I/O, MIDI/device callbacks and Audio render. Those names do not by themselves establish concurrency maxima. The actual admission limits must be enforced at the operation/worker boundary, not inferred from a thread label.

## 4. Reader-class inventory

| Reader class | Protected object classes | Release evidence required | Current bound |
|---|---|---|---|
| Active voices, grains and Sampler heads | Sample assets, runtime graph nodes, Freeze/source generations, grain/voice pools | Voice/grain/head lifecycle completion observed by the owning render generation | OPEN: maximum voices/grains and simultaneous asset references depend on Q-T07 and runtime pool design |
| Audio render callback(s) | Active graph, render generation, scratch and runtime pools | Callback has relinquished the old generation; callback overlap semantics must be evidenced for the selected Standalone API | OPEN: maximum overlapping callbacks/in-flight readers not documented |
| MIDI producer callbacks | Old MIDI queue-set generation | Every callback using the old queue set is quiescent | OPEN: finite producer-stream count and API callback-concurrency guarantee |
| Audio MIDI consumer | Old queue-set records and queue storage | Old-generation records have been consumed or rejected and no further read is possible | Bounded drain is specified; maximum queue-set/transition cardinality is OPEN |
| Freeze/capture/copy readers | Rolling recording pages, source ranges and immutable snapshot staging | Reader is quiescent, owned staging disposed and exact generation-bound lease released | OPEN: concurrent capture/copy count and page/lease capacities |
| State serializer / export / state-copy workers | Recording/Freeze pages, immutable assets and state staging | Every independent reader token released after transfer/copy and staging disposal | OPEN: concurrent job count and maximum lease records per job |
| Loader/analysis worker retaining an already published asset | Source asset generation | Worker releases its immutable handle | Conditional: candidate-owned preparation is not an old-generation reader; only retained published handles count |
| Optional RT worker | Any graph/sample/render object it reads | Worker has joined/relinquished the generation | Disabled for initial R1; enabling later adds a reader class and a finite worker bound |

UI presentation is not a runtime reader under the current contract: UI must not retain raw pointers into voices, grains or FX internals. Any future feature that introduces such a pointer/handle must add a reader class before implementation. AU/VST3 host callbacks are not included in this active Standalone inventory under DEC-043; a later host-specific inventory must add their callback and state-stream readers before host work resumes.

## 5. Symbolic capacity model

Let the set of credit-bearing structural domains be:

D = {sample, graph/FX, render/device, MIDI topology, state restore, Freeze, recording-generation replacement, grain/voice pool}.

For each domain d:

- A_d = maximum number of simultaneously outstanding admitted **root transactions** in domain d, consistent with the Standalone Admission Concurrency Envelope and Capacity Evidence Matrix. Count Preparing, Prepared, PublishPending, Active and not-yet-Retired roots; A_d is not a child-operation count or worker count.
- U_d = maximum number of distinct old retirement units one root transaction can displace after allocation-identity deduplication, including all child operations owned by that root.
- S_d = maximum structural-command records one root transaction can leave outstanding.
- P_d = maximum publication-result records one root transaction can leave outstanding.
- J_d = maximum preparation-job records one root transaction can leave outstanding.

Then the global maxima required by the current model are:

R_max = |union of distinct retirement identities reserved across D|, with R_max <= Σ(d in D) (A_d × U_d) when every root transaction has at most U_d distinct displaced generations and each generation has one canonical retirement owner.

S_max = Σ(d in D) (A_d × S_d) — outstanding structural-command records.

P_max = Σ(d in D) (A_d × P_d) — outstanding publication-result records.

J_max = Σ(d in D) (A_d × J_d) — outstanding preparation-job records.

For each reader class r:

- N_r = maximum concurrently registered reader instances in that class.
- L_r = maximum independent lease/release records one such reader instance can hold at once.

L_max = Σ(r) (N_r × L_r) — maximum simultaneous reader/lease records, where a reader can span multiple pages or source generations.

These equations are finite only when every contributing maximum is finite and enforced. R_max is the cardinality of the union of distinct reserved retirement identities; the sum is a conservative upper bound only after each old generation has one canonical retirement owner. A shared asset referenced by four layers contributes one physical allocation and one retirement unit for that allocation generation, but may have several reader claims. Conversely, one restore transaction may displace several distinct generations and must reserve one ticket per distinct retirement unit.

## 6. Required reservation inequalities and transaction invariant

Before a structural publication is allowed to displace an old generation, its non-RT owner must reserve the complete bundle for every unit in U_d:

1. **Retirement ticket capacity:** TicketSlots >= R_max.
2. **Audio-to-collector handoff capacity:** at least one reserved destination per outstanding retirement unit (HandoffSlots >= R_max), unless the exact ticket record itself is the reserved destination and ownership is transferred in place.
3. **Collector ownership capacity:** enough durable records for all tickets the collector may own or be processing (CollectorSlots >= R_max), unless the same ticket storage is transferred without duplication.
4. **Retirement completion capacity:** one durable terminal completion destination per outstanding retirement unit (RetireDoneSlots >= R_max), or an equivalent per-ticket status cell that cannot be overwritten before the coordinator observes terminal disposal/reuse.
5. **Structural command capacity:** StructuralCommandSlots >= S_max for the commands that can be simultaneously outstanding.
6. **Publication completion capacity:** PublishDoneSlots >= P_max; a rejected/stale/full-queue command must return ownership to its producer without losing the result.
7. **Preparation-job capacity:** preparation-job slots must cover J_max. Each dispatched attempt separately consumes X_d execution capacity and a pre-reserved Cw_d worker-completion destination; a candidate cannot be dispatched unless all required job, execution and completion capacities are reserved.
8. **Reader release capacity:** explicit lease/release records must cover L_max, or the selected per-generation counter/token design must provide equivalent bounded storage and stale/duplicate-release protection.

If channels are separate, each channel must meet its own inequality. If one shared asynchronous-record pool stores structural commands, preparation, publication, reader-release and retirement records and all can coexist, its capacity must cover at least S_max + J_max + P_max + R_max + L_max. A narrower shared completion pool that excludes command/lease records must cover the corresponding subset. A term may be omitted only when the same record identity is demonstrably transferred/reused and the two states cannot coexist; this is a no-double-count proof, not an assumed optimization. Every separately allocated ticket, queue slot, status cell and metadata block is charged by physical allocation identity in the global byte ledger.

**Pre-publication invariant:** no safe-point swap is enqueued unless the transaction owns its structural command slot, all required retirement tickets/destinations, publication completion path and reader-release tracking. A missing slot or stale ticket rejects/defer the operation while the old generation remains authoritative.

**Post-publication invariant:** the audio thread performs only the bounded transfer into the already reserved destination. The ticket remains occupied through reader quiescence, non-RT destruction/safe reuse and terminal completion observation. The collector never overwrites an outstanding record; the coordinator never releases the accounting merely because a handoff was enqueued.

If one ticket record is transferred through states rather than copied between queues, it is counted once physically and its ownership state is advanced. If separate handoff, collector and completion queues are selected, each needs its own reserved slot. The architecture does not choose which topology or primitive is implemented.

## 7. Conditional safety proof and unresolved maxima

Given finite enforced A_d, U_d, S_d, P_d, J_d, N_r and L_r, and capacities satisfying §6:

1. Every admitted operation reserves its full displacement count before publication.
2. Therefore the number of live retirement units cannot exceed R_max.
3. Every displaced generation has a unique reserved ticket and reclaim destination before the swap.
4. A reader can delay ticket release but cannot create a second retirement unit for the same allocation generation.
5. If a reader or collector stalls, its ticket remains occupied. The admission cap then prevents another operation from consuming that ticket; later replacements are rejected/deferred before publication.
6. Since each asynchronous boundary has a reserved completion destination, completion saturation cannot force render to block, overwrite an outstanding record or lose ownership status.

This establishes bounded **safety**, conditional on the maxima and reservation implementation. It does not establish a maximum retirement latency or guaranteed forward progress. A non-quiescent reader may hold a credit indefinitely; the safe response is backpressure, not early destruction.

The current documents do not yet provide the following maxima/evidence:

- A_d: maximum simultaneously outstanding root transactions per credit-bearing domain (including prepared, published and not-yet-retired roots); child operations inherit the root envelope unless they create a separately owned capacity claim.
- U_d: maximum distinct old generations displaced by one root transaction after allocation-identity deduplication, especially a full state restore and the four-participant Global Freeze transaction.
- N_r/L_r: maximum voices/grains/Sampler heads, overlapping audio callbacks, MIDI producer streams, capture/export readers and concurrent serializers/copy workers.
- S_d/P_d/J_d: maximum structural-command, publication-result and preparation-job records per admitted root; X_d and Cw_d separately bound executing attempts and worker-completion destinations.
- Finite MIDI producer-stream maximum and selected API callback-concurrency guarantees.
- Finite recorder page/segment, lease-record and writable-page capacities.
- Collector scheduling/worker bound and the concrete handoff/completion storage layout.
- Q-T07 measured grain/voice capacity and minimum-target resource evidence.
- AC-AUD-028 owner decision for mixed Global Freeze preparation. This affects the approved transaction outcome and cannot be inferred here.

No numeric cap, worker count, endpoint maximum, queue primitive, allocator, synchronization primitive or memory budget is invented. Until the missing maxima are evidenced and enforced, a finite numeric retirement/completion-capacity proof remains OPEN.

## 8. Planned validation fixtures — not executed

| Fixture | Scenario | Required assertion |
|---|---|---|
| RES-ADM-19 | Audit every Standalone publication producer and reader class against the inventory | No retirement-capable producer or reader is omitted; every class has an owner, release event and explicit finite-bound status |
| RES-ADM-20 | Admit root transactions at each declared A_d and U_d maximum | Observed outstanding retirement units never exceed R_max; child operations inherit the root envelope without duplicate charging; the next root/child request is rejected/deferred before publication |
| RES-ADM-21 | Exhaust one retirement/handoff/collector/completion destination before a structural swap | No swap occurs; prior active generation remains authoritative; no callback blocks or overwrites a ticket |
| RES-ADM-22 | One shared allocation has multiple aliases/readers while a transaction displaces several distinct allocations | Retirement tickets follow distinct allocation generations; reader records follow independent readers; byte accounting has no double count |
| RES-ADM-23 | Saturate preparation, publication, reader-release and retirement completion channels independently and together | Every admitted operation retains a durable owner/status record; no completion is lost; no release/reuse occurs before terminal acknowledgement |
| RES-ADM-24 | Hold a reader or collector beyond the normal operation window while new replacements arrive | Ticket remains charged; subsequent admission is backpressured before swap; no premature destruction, queue overwrite or render wait |
| RES-ADM-25 | State restore and four-layer Freeze overlap sample, MIDI and render-generation retirement | Aggregate peak uses the union of distinct generations and capacity records; AC-AUD-028 outcome is not inferred |

These fixtures are design obligations only. No code, software test, benchmark, hardware run or Phase 5 execution was performed.

## 9. Disposition

The architecture now has a conditional bounded-safety proof and a concrete inventory to close. The next implementation-readiness task is to obtain/define enforceable maxima for each admission domain and reader/worker class, then instantiate the inequalities without assuming callback serialization, job concurrency or numeric capacity.

DEC-025, DEC-042 and DEC-043 remain unchanged. AC-AUD-028 remains OPEN. SG-05/06/07/10 remain open; this proof closes no readiness gate. No DSP, Plugin Shell, AU/VST3 implementation, benchmark, hardware test, Phase 5 execution or PR merge is authorized.

## 10. Admission concurrency envelope — 2026-11-29

The symbolic maxima in §§5–7 are now operationalized by [PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md](PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md).

- The new audit separates approved product cardinality, required simultaneous lifecycle overlap and finite enforced concurrency maxima.
- It defines root transactions versus child operations so document restore does not double-reserve sample decode/render preparation already covered by its root envelope.
- It records eight required Standalone overlap scenarios: recording/Freeze, recording/save, Freeze/save, sample replacement/old readers, device reconfiguration/old callback, MIDI reconnect/old producer-consumer, restore/current runtime and global Freeze's four layer participants.
- A global Freeze is one root transaction with four layer participants at one logical boundary. AC-AUD-028 still controls the mixed-preparation outcome.
- RES-ADM-26…35 extend the planned backlog with overlap, child-reservation, restore rollback and superseded-candidate cases.

No A_d, U_d, reader/worker maximum or numeric capacity is assigned. The audit closes no SG gate and does not change the conditional nature of this proof.


## 11. Permit-record capacity integration — 2026-11-29

The permit lifecycle adds record classes that are distinct from retirement tickets and reader leases: permit records, idempotency/replay results, claimed-attempt records, pre-reserved allocation records, materialization/extension/cancellation outcomes and disposal completions. Their symbolic maxima and inequalities are defined in [PHASE3_BOUNDED_PERMIT_AND_COMPLETION_RECORD_CAPACITY_PROOF.md](PHASE3_BOUNDED_PERMIT_AND_COMPLETION_RECORD_CAPACITY_PROOF.md).

The existing R_max/S_max/P_max/J_max/L_max proof remains in force. The new record capacities are added to the shared completion envelope only where their records can coexist; a smaller shared pool requires a demonstrated record-transfer/no-coexistence proof. RES-MAT-18…27 are planned only. No numeric maxima or queue topology is selected, and this extension closes no readiness gate.


## 12. Shutdown close-scope integration — 2026-11-29

The [Close-Scope Capacity Inventory and Pre-Reservation Proof](PHASE3_CLOSE_SCOPE_CAPACITY_INVENTORY_AND_PRE_RESERVATION_PROOF.md) maps the existing retirement/completion envelope to shutdown nodes SD-00…SD-16.

- R_max, handoff/collector capacity and retirement completion remain reserved before the publication that displaces each generation; shutdown does not create retirement tickets after the swap.
- D_d and disposal completion remain reserved before collector dispatch. Retirement eligibility and disposal completion are separate states.
- Existing J_d/X_d/Cw_d, replay and reader-release records continue to cover accepted work and readers; close-only work is incremental only when not covered by those existing reservations.
- Quarantine may reuse a ticket/lifecycle record only when identity and storage lifetime safely span both states; otherwise a distinct quarantine slot is required before the failure boundary.
- Feasible overlap sets determine the required pool size. Mutually exclusive shutdown phases are not summed, while genuinely concurrent producer/consumer/collector/coordinator records are not collapsed.

RES-CLOSE-01…12 are planned only. This extension adds no numeric maximum and does not change the conditional safety proof or close any SG gate.

## 13. Retirement ticket and disposal-result coexistence — 2026-11-30

The [Completion Record Lifetime Coexistence and Shared-Pool Transfer Proof](PHASE3_COMPLETION_RECORD_LIFETIME_COEXISTENCE_AND_SHARED_POOL_TRANSFER_PROOF.md) distinguishes the retirement identity from the storage that reports disposal completion.

- One pre-reserved retirement ticket may also be the disposal-completion destination only when its schema and capacity cover both phases, the exact collector owns the same slot generation, and the result remains retained through writer fencing and coordinator reconciliation.
- If a collector queue entry, retirement ticket and terminal disposal result coexist in separate storage, each consumes its own bounded slot. A planned future handoff does not eliminate this overlap.
- Reader leases remain separate from retirement-unit count: several readers may delay one displaced generation, and each reader lease has its own quiescence/release predicate.
- Callback anchor/payload lifetimes remain separate where their release predicates differ. No disposal result, queue-empty observation or timeout substitutes for reader/consumer quiescence.
- D_d/RetireDoneSlots and R_max may be reconciled only through the explicit same-ticket proof; otherwise their coexistence is included in the feasible-state maximum.

RES-COEX-08…11/16 are planned only. No collector topology, record layout, numeric maximum or readiness-gate closure is selected.


## 11. J_d / X_d / Cw_d semantic reconciliation — 2026-11-30

`J_d` and `J_max` count preparation-job records only. `X_d` counts simultaneously executing attempts. `Cw_d` counts the exact pre-reserved completion destination for an accepted attempt until writer fencing and result consumption/reconciliation are both complete. A queued job, an executing attempt and its retained completion destination are not interchangeable; where their lifetimes coexist, each capacity is reserved independently. This clarification aligns the bounded-retirement equations with the Resource Coordinator, replay/worker and per-domain completion contracts. No topology or numeric maximum is selected.
