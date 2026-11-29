# Phase 3 — Completion Record Lifetime Coexistence and Shared-Pool Transfer Proof

**Version:** 0.1 — Standalone record-lifetime and slot-allocation proof (2026-11-30)  
**Status:** Conditional architecture proof; concrete layouts, pool capacities, executor/API guarantees and implementation remain OPEN.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 host completion and state channels remain deferred until the Standalone readiness gate.  
**Authority:** DEC-017/020/025/028/039/040/042/043; Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17; GS-ARC-006/007; GS-MID-001…008; GS-PRS-001…009; GS-SMG-001…021; GS-NFR-001/005/008; IF-01/03/05/06/07/09/11/12.  
**Related contracts:** Per-Domain Completion Producer/Consumer and Capacity Reconciliation Matrix; Bounded Completion Channels; Bounded Permit and Completion Record Capacity Proof; Resource Coordinator Admission Transaction Audit; Reservation-to-Ledger Reconciliation and Ownership Transfer Proof; Threading and Ownership Specification.

## 1. Finding and proof boundary

The existing documents identify the logical record classes and their producers, consumers, fences and capacity symbols. They intentionally do not assume that every logical class needs an independent physical pool. The remaining gap is the reverse: a shared pool must not be justified merely because two records have similar fields, share an operation ID, or are usually short-lived.

This document supplies a record-lifetime coexistence model and a conditional proof for reducing physical slot counts through either:

1. **Composite co-residence:** two or more logical facts occupy disjoint, independently valid fields in one preallocated record envelope while their lifetimes overlap; or
2. **Sequential in-place transfer:** one physical slot changes role only after the previous role's consumer, writer and retry obligations have ended at a defined linearization point.

These mechanisms are different. A composite record represents simultaneous facts. An in-place transfer represents non-overlapping storage roles. Neither permits overwriting an unresolved result, releasing an identity on timeout, or assuming that two independent lifetimes cannot overlap.

The proof is conditional. It does not establish finite numeric maxima, a concrete record ABI, lock-free/memory-order correctness, executor liveness, or a platform callback fence. It closes no readiness gate.

## 2. Three levels of identity and accounting

The capacity model must keep three levels separate.

| Level | Identity | What is counted | What must not be inferred |
|---|---|---|---|
| Logical obligation | Domain + root ID/generation + operation/attempt identity + producer epoch + record kind | Every independently required fact, such as terminal outcome, writer fence, reconciliation, reader release or disposal outcome | Similar payload shape does not make two obligations identical |
| Physical record slot | Pool identity + slot index + non-reused slot generation | Actual bounded storage occupied by one ordinary or composite record | A reused address or slot index is not a stable record identity |
| Backing allocation | ResourceID + allocation generation + byte extent | Physical memory bytes, charged once across ownership transfers | A metadata slot, lease or completion is not another charge for the same physical payload bytes |

A composite record may reduce the number of physical slots, but it does not erase the logical obligations represented by its fields. Physical sample, recording, Freeze, queue and render allocations remain in the byte ledger by ResourceID; record-pool backing storage is separately included in known process memory.

**Canonical rule:** capacity accounting counts every live logical obligation and every physical slot/byte exactly once. Any many-to-one mapping from logical obligations to a physical slot requires an explicit composite-layout proof.

## 3. Reuse predicates

### 3.1 Generic record-slot reuse

A slot is reusable only when all predicates applicable to its current role hold:

- the exact logical result has been consumed by its authoritative first consumer;
- the Resource Coordinator transition has been committed and acknowledged/reconciled where the record participates in ledger state;
- every writer that could still modify the slot is definitively fenced;
- producer retry/replay closure is established, or the required replay tombstone has been transferred to its bounded owner;
- no reader, callback, audio consumer, domain owner or lifecycle aggregate still relies on the current representation;
- the slot generation is advanced without aliasing a stale producer/consumer;
- any destination role and its failure-retention capacity were reserved before the transfer boundary.

For a worker completion destination, result consumption and writer fencing may occur in either order, but both are mandatory. A terminal outcome is not a fence, and a fence is not a terminal outcome.

### 3.2 Composite-record eligibility

Two live logical obligations may share one physical envelope only when all of the following are proved:

1. The obligations have a compatible immutable owner/root generation and a stable relationship that is represented in the schema.
2. Their fields are disjoint; one producer cannot overwrite another obligation's state.
3. The envelope has bounded storage for the worst-case simultaneous payload, alignment and metadata.
4. Every producer/consumer has an explicit field-level ownership and publication protocol.
5. The record cannot be reclaimed until every embedded obligation's own release predicate is satisfied.
6. Partial failure, duplicate delivery, OutcomeUnknown and stale-generation handling preserve every unresolved field.
7. The envelope is reserved before the earliest boundary that can create any embedded obligation.

If any one condition is unproved, the obligations require separate reserved slots. No synchronization primitive or memory-order scheme is selected here.

### 3.3 In-place transfer eligibility

A physical slot may change role only when:

- the old role has reached its terminal handoff state;
- no old consumer needs the old payload/fields;
- all old writers are fenced;
- no retry can recreate or mutate the old role, except through a separately retained replay identity;
- the new role is reserved and its maximum storage is covered;
- the transition is atomic with respect to all participants;
- an interrupted/unknown transition retains the old and destination accounting conservatively.

A transfer changes the record role/owner, not the identity of an underlying physical allocation. If source and destination metadata must coexist during Prepare/Validate, both are charged until Commit; a future in-place state is not permission to omit the preparation overlap.

## 4. Logical lifetime states

The following states describe obligations, not a mandatory implementation enum:

| State | Meaning | Slot disposition |
|---|---|---|
| Reserved | Capacity is committed before the boundary | Unavailable to unrelated work |
| Published/Claimed | The exact operation or owner can act on the record | Retained |
| OutcomePending | Side effect is active or its result is not definitive | Retained |
| TerminalPublished | Immutable result is available | Retained; not yet reusable |
| Fenced | Exact writer/producer can no longer modify the destination | Retained if result/reconciliation is still outstanding |
| Consumed | Authoritative domain consumer has accepted the exact result | Retained if ledger/replay/fence obligations remain |
| Reconciled | Exact-once ledger transition is committed and observable | Retained if writer/retry/reader obligations remain |
| Transferred | A separately reserved owner has accepted the continuing obligation | Source may be reclaimed only after transfer acknowledgement/reconciliation |
| Reusable | Every role-specific predicate is satisfied | Slot may be assigned a new SlotGeneration |

The order of TerminalPublished, Fenced and Consumed is not fixed. Reuse is the conjunction of their applicable predicates, not a particular arrival order.

## 5. Pairwise coexistence and sharing matrix

Legend:

- **Separate by default:** obligations can coexist and need independent reserved capacity unless a composite envelope is explicitly proved.
- **Composite possible:** simultaneous facts may be represented in one envelope with disjoint fields; this is not permission to overwrite or coalesce them.
- **Transfer possible:** one slot may change role after the stated handoff predicates.
- **Never cross-share:** distinct real-time/control-plane ownership or different identity domains prohibit treating the records as one pool.

| Logical obligations | Can they coexist? | Permitted sharing model | Required proof / default |
|---|---|---|---|
| Permit record + claimed-attempt record | Yes, from claim through definitive allocator outcome | Composite possible for one permit/attempt identity; otherwise separate | The permit extent remains charged while the allocator may run. Attempt execution capacity X_d is distinct from the metadata slot. Duplicate claim cannot create a second attempt. |
| Permit record + materialization terminal outcome | Yes, until the outcome is consumed/reconciled | Composite possible if the permit envelope has a reserved immutable outcome field; otherwise separate | A claimed permit cannot be discarded when the worker returns. OutcomeUnknown retains the full permit and destination. |
| Permit record + live allocation record | Briefly, and potentially longer if replay/ledger reconciliation is unresolved | Transfer possible only after actual extent is known and a replay tombstone is retained separately | The allocation record must represent ResourceID/generation, actual bytes, owner and disposal identity. If the permit result still needs its own payload, both records coexist. |
| Worker job record + executing-attempt record | A queued job and another running attempt can coexist; one dequeued job transitions to one attempt | Transfer possible for the same job identity at an atomic dequeue/claim boundary; otherwise separate | J_d queue capacity and X_d execution capacity are distinct dimensions. Releasing a queue entry does not release the execution or completion destination. |
| Executing attempt + worker terminal result | Yes, during result publication/return | Composite possible in one attempt envelope; otherwise Cw_d is separately reserved | The result destination remains held until exact writer fencing and result consumption/reconciliation. X_d can be released only on execution-termination evidence. |
| Terminal result + writer-fence evidence | Yes; either may arrive first | Composite possible in a single Cw record with independent fields; otherwise separate | A result writer cannot prove its own future-write closure merely by publishing the result. Fence evidence must come from the exact executor/owner boundary. |
| Terminal result + coordinator reconciliation receipt | Yes, if the result remains needed while the coordinator commits or acknowledges | Transfer possible after the domain consumer has consumed the payload and replay identity/digest is preserved; otherwise separate | Lost acknowledgement must replay the same operation identity without a second ledger mutation. A compact receipt must retain enough evidence for idempotent reconciliation. |
| Terminal result + replay/idempotency tombstone | Yes, until safe compaction | Separate logical obligations; composite possible only with disjoint result and replay fields | I_d/I_persist_max is not a substitute for Cw_d. A tombstone may outlive the result; an unconsumed result cannot be compacted. |
| Domain status snapshot + terminal result | Yes | Separate logical fields; composite envelope only if neither field can overwrite the other | Status may coalesce only for the same immutable entity and a newer revision. Terminal outcomes are immutable and non-coalescible. |
| Domain status + lifecycle/quarantine record | Yes | Composite possible for a single domain identity if the quarantine facts remain non-coalescible; aggregate lifecycle state remains separately owned | A latest status snapshot cannot erase the exact quarantined ResourceID/operation/epoch or its retained charges. |
| Structural command + publication result | Yes during consume/acknowledgement overlap | Transfer possible after the real-time consumer has copied/consumed every command field and returns a result into a pre-reserved result field | S_max and P_max remain distinct unless the same command slot is explicitly the result destination. No RT allocation, wait, coordinator access or slot reuse before consumer/fence evidence. |
| Reader lease + release receipt | Yes while release is being reported/reconciled | Transfer possible as an in-place lease-state transition if the lease record itself carries the exact release evidence; otherwise separate | The source reader must be quiescent. A release request or coordinator notification alone does not release the lease. |
| Retirement ticket + disposal completion | Yes; the ticket remains live through collector work | Composite possible when the retirement ticket is the pre-reserved collector completion destination; otherwise separate | The collector writes only to the exact ticket generation. Disposal completion, writer fence and coordinator reconciliation must all be represented before slot reuse. |
| Callback dispatch anchor + external fence evidence | Yes | Composite possible if the stable anchor has a pre-reserved fence field; otherwise a separate fence receipt is required | Anchor storage remains until exact ExternalNoFutureEntry and every admitted invocation has returned. A zero count observed before entry is sealed is not stable. |
| Callback anchor + reclaimable payload context | Yes by design | Never treat as one reclaim unit when the protocol separates them | Payload may be reclaimed after sealed payload admission and all payload users drain; anchor requires the stronger external no-future-entry and in-flight-return proof. If separation is not safe, retain the combined object. |
| Global Freeze participant outcomes + root aggregate outcome | Yes; all participant outcomes may coexist before root decision | Composite possible only as one fixed root envelope with four independently represented participant cells plus aggregate state; otherwise reserve four participant destinations and one root destination | Four layers/four participants are product cardinalities, not a concurrency maximum. AC-AUD-028 still controls mixed-result publication policy. One participant slot cannot be recycled while the root still needs its result. |
| Serializer worker outcome + durable file-commit outcome | Yes if file commit begins before serializer result storage is released | Transfer possible only after serializer writer is fenced and its outcome is consumed; otherwise separate | Serializer completion is not durable commit. The persistence transaction must retain commit/rollback and generation evidence. |
| Root-local replay identity + persistent disposal identity | Yes across root close unless explicitly transferred | Transfer possible to a separately reserved persistent namespace; otherwise separate | The allocation's later disposal identity must survive root replay compaction. Root-local records cannot be reclaimed before the persistent owner accepts the same identity. |
| Diagnostic telemetry + any authoritative result/status/reconciliation record | Yes | Never share correctness-critical capacity by overwrite or lossy coalescing | Diagnostics may be dropped/coalesced independently. Their congestion cannot consume or block terminal, fence, reconciliation or quarantine capacity. |
| MIDI/device input event slots + worker completion slots | Yes, but they are different traffic classes and execution contexts | Never cross-share | Receive callbacks publish bounded input events only. They do not allocate, wait for, or consume worker terminal-result slots. |

The matrix describes logical coexistence. It does not require one queue or one pool per row. It requires a concrete slot map that preserves every live obligation.

## 6. Admissible in-place transfer proofs

### 6.1 Permit to allocation record

A permit slot may become the long-lived allocation record only if:

1. the allocator has returned a definitive actual extent or definitive no-allocation result;
2. the exact attempt's side-effect scope and completion writer are fenced;
3. the permit terminal result has been consumed and reconciled;
4. the allocation identity, actual extent, current owner and later disposal identity fit the destination schema;
5. any replay retry can be answered by a separately reserved tombstone/digest;
6. the persistent-owner destination is reserved before root-local ownership is released.

If the result remains OutcomeUnknown, or if the permit payload is still required for retry/reconciliation, the permit slot remains occupied and the allocation destination must be separately reserved before any transfer attempt.

### 6.2 Worker attempt to terminal result

An attempt envelope may store its terminal result in place when the worker has exclusive write ownership of a pre-reserved result field and no other consumer needs the attempt payload after the handoff. The execution slot X_d and completion slot Cw_d remain separate capacity dimensions even if their metadata shares one envelope: the worker execution resource is released only on termination evidence, while the envelope remains retained until writer fence and result reconciliation.

### 6.3 Terminal result to reconciliation receipt

A terminal-result slot may become a compact reconciliation receipt only after the authoritative domain consumer has consumed the full result and the coordinator has committed the exact ledger transition. The receipt must retain operation identity, payload/result digest, ledger revision and exact-once outcome sufficient for retry. The replay tombstone remains independently bounded if its lifetime exceeds the receipt. A lost acknowledgement or unresolved consumer keeps the original result representation.

### 6.4 Structural command to publication result

A command slot may be reused as its publication-result destination only if the real-time consumer has finished reading every command field, the result storage was reserved before command publication, and the consumer writes a bounded result into a disjoint field/state. The slot remains unavailable until the consumer's exact generation has completed the handoff. This does not authorize a callback to allocate, wait, log, acquire the coordinator or destroy objects.

### 6.5 Retirement ticket to disposal completion

A retirement ticket may also be its disposal-completion destination if it was sized and reserved for both phases before publication displaced the old generation. The collector must own the exact ticket generation, write the terminal disposal outcome once, and leave the record retained until writer fencing and coordinator reconciliation. If a queue entry, collector job and completion result coexist in separate storage, their slots remain separately charged.

### 6.6 Reader lease to release state

The lease record itself may transition to ReleasedPendingReconcile only after the exact reader reports quiescence and can no longer access the generation. The record remains charged until the coordinator commits the release. If the lease owner and coordinator need independent receipts concurrently, reserve both. A release request is not the release event.

### 6.7 Same-identity status coalescing

A status slot may be replaced by a newer revision only when entity ID, root generation and status-owner epoch are identical, the newer snapshot is authoritative, and all required status facets are reconstructible. This is snapshot coalescing, not terminal-record reuse. Status cannot overwrite a terminal result, writer fence, replay tombstone, reconciliation receipt or quarantine identity.

## 7. Composite record and pool-capacity proof

Let:

- F be the set of feasible simultaneous lifecycle/admission states derived from the Standalone concurrency envelope and shutdown dependency graph;
- O(s) be the set of live logical record obligations in state s;
- P be the set of concrete preallocated physical record slots;
- compatible(o,p) mean that slot p's schema, owner, generation, field capacity and writer protocol can represent obligation o without overwriting another live fact;
- μ_s map each live obligation in O(s) to a physical slot or to a disjoint field within an explicitly composite slot.

For every feasible state s, a valid mapping must exist such that:

1. every live obligation is represented exactly once;
2. two obligations may map to one physical slot only when they occupy disjoint, independently stateful fields of a proven composite schema;
3. every write is authorized for the exact slot generation and field;
4. no slot is reused while any mapped obligation remains live;
5. every required slot was reserved before the earliest boundary that creates its obligation.

The physical slot bound for pool p is therefore:

\[
C_p \geq \max_{s \in F} |\{p \in P : p \text{ is occupied in } \mu_s\}|
\]

The backing-storage bound is separately:

\[
B_p \geq \max_{s \in F} \sum_{p \text{ occupied in } \mu_s} \operatorname{sizeof}(\operatorname{schema}(p))
\]

The global memory ledger still counts each physical backing allocation by its allocation identity exactly once. Slot count, metadata bytes, payload bytes and non-byte leases are distinct dimensions.

**Two invalid shortcuts are explicitly rejected:**

- Summing every per-class maximum may overstate capacity when phases are mutually exclusive and a proved transfer exists.
- Taking only the largest per-class maximum may understate capacity when distinct classes coexist.

The correct bound is the maximum simultaneous occupancy over the feasible state set, after only the sharing/transfer proofs above have been applied. CompletionMax remains an aggregate over feasible overlap states; it is not an additional pool to add on top of Cw_d, typed outcomes, P_max, RetireDoneSlots, L_max and replay identities.

## 8. Mandatory non-sharing boundaries

The following remain distinct even if a future implementation stores related fields in one envelope:

- physical allocation bytes versus metadata/record slots;
- execution capacity X_d versus completion destination Cw_d;
- worker completion versus callback-producer quiescence;
- callback anchor versus reclaimable payload when their release predicates differ;
- source-reader lease versus audio-consumer drain;
- structural command versus its result until the consumer has consumed the command;
- terminal outcome versus replay tombstone when their lifetimes differ;
- domain status versus exact quarantine identity;
- serializer completion versus durable file commit;
- four Global Freeze participant outcomes versus the root aggregate decision;
- MIDI/device input-event queues versus non-real-time worker completion channels;
- AU/VST3 host callback/state records versus active Standalone pools under DEC-043.

A shared envelope may contain multiple independent fields, but it may not collapse their ownership, release evidence or correctness requirements.

## 9. Failure, rollback and saturation rules

| Condition | Required disposition |
|---|---|
| Composite schema or field ownership is not fully proved | Reserve separate slots before crossing the boundary |
| Destination slot is unavailable | Reject/defer before dispatch, callback registration, materialization or publication |
| OutcomeUnknown during transfer | Keep source and destination reservations conservatively; reconcile using the same identity |
| Writer fence arrives late | Retain the exact completion/anchor slot; do not reuse on timeout |
| Result consumer or coordinator acknowledgement is delayed | Retain result/reconciliation capacity; no overwrite or cross-domain borrowing |
| Stale SlotGeneration or producer epoch arrives | Reject before mutation of the current slot occupant |
| Partial composite update | Preserve every committed field and mark unresolved fields explicitly; do not publish aggregate success |
| Quarantine storage is exhausted after an accepted boundary | Treat as an invariant violation; retain already-reserved identity and fail closed, with no emergency allocation |
| Root closes while an allocation survives | Transfer the allocation/disposal identity to a pre-reserved persistent owner before reclaiming root-local replay state |
| Diagnostic/status flood occurs | Isolate it from terminal, writer-fence, reconciliation and quarantine reservations |

Cancellation, timeout, queue emptiness, process exit, an observed zero count before sealing, or a successful worker return are not slot-reuse evidence.

## 10. Planned validation fixtures — not executed

These fixtures validate the sharing proof, not a particular pool implementation. They are not formal acceptance IDs and have not been executed.

| Fixture | Requirement / decision family | Stimulus | Required observable/assertion |
|---|---|---|---|
| RES-COEX-01 | GS-NFR-001/005/008; IF-03/11 | Permit, claimed attempt, materialization outcome and allocation identity overlap | Every live fact is represented; no permit/attempt/result is dropped; physical bytes are charged once |
| RES-COEX-02 | GS-NFR-001/005/008; IF-01/03/11 | Queued job is dequeued while another attempt remains active | J_d and X_d are independently enforced; same-identity in-place transition cannot erase another queued job |
| RES-COEX-03 | GS-NFR-001/005/008; IF-03/11 | Worker function returns while completion writer/result consumer is outstanding | X_d may release only on execution evidence; Cw destination remains reserved |
| RES-COEX-04 | GS-NFR-001/005/008; IF-03/11 | Terminal result and writer fence arrive in both orders | One composite slot is retained until both predicates and result reconciliation hold; separate fence storage is used if composite writing is not proved |
| RES-COEX-05 | GS-NFR-005/008; IF-01/11 | Coordinator receipt is delayed or acknowledgement is lost after terminal consumption | Original result or sufficient replay receipt remains; same identity causes one ledger mutation |
| RES-COEX-06 | GS-NFR-005/008; IF-05/06/07/11 | New status revision arrives while terminal result and quarantine are live | Status coalescing cannot overwrite terminal or exact quarantine identity |
| RES-COEX-07 | GS-ARC-006/007; GS-NFR-001/005/008 | Structural command is consumed while publication result is written | In-place transfer occurs only after command payload consumption and into pre-reserved result fields |
| RES-COEX-08 | GS-ARC-006/007; GS-SMG-001…021; IF-05/06/07 | Reader release request races actual reader quiescence and coordinator acknowledgement | Lease remains charged until exact reader quiescence and ledger reconciliation |
| RES-COEX-09 | GS-ARC-006/007; GS-NFR-001/005/008 | Retirement ticket is used as disposal result destination | Ticket is retained through collector writer fence and reconciliation; no duplicate completion slot is assumed without proof |
| RES-COEX-10 | GS-ARC-006/007; Q-T17; IF-05/06/07 | Callback anchor receives ExternalNoFutureEntry while an invocation remains in flight | Anchor is not reused until the final admitted invocation returns; payload may follow its own earlier predicate |
| RES-COEX-11 | GS-ARC-006/007; Q-T17; IF-05/07/09 | Callback anchor and payload have different lifetimes | Payload reclamation cannot free/reuse the still externally reachable anchor |
| RES-COEX-12 | DEC-020/042; AC-AUD-028; GS-SMG-021; IF-07 | Four Global Freeze participant results overlap root aggregation | Four independent outcomes remain represented; root envelope covers all participant fields; mixed-result policy remains owner-gated |
| RES-COEX-13 | DEC-025; Q-T15; GS-PRS-001…009; IF-12 | Serializer completion overlaps file commit/verification | Worker result is not mistaken for durable commit; transfer requires serializer fence and result consumption |
| RES-COEX-14 | DEC-025/042; GS-NFR-005/008; IF-01/11/12 | Live allocation survives root close and replay compaction | Persistent disposal identity is reserved/transferred before root-local identity reclamation |
| RES-COEX-15 | GS-NFR-005/008; IF-01/03/11 | OutcomeUnknown interrupts a composite/in-place transfer | Both required accounting roles remain retained; no timeout release or replacement identity |
| RES-COEX-16 | GS-NFR-001/005/008; IF-01/03/11 | Shared pool reaches maximum simultaneous occupancy | Next operation rejects before its boundary; no post-boundary allocation, overwrite or cross-domain pool theft |
| RES-COEX-17 | GS-NFR-001/005/008; IF-01/11 | Two individually bounded classes coexist in one feasible overlap state | Capacity covers their simultaneous occupancy rather than max(per-class maxima) |
| RES-COEX-18 | GS-NFR-001/005/008; IF-01/11/12 | Diagnostic/status flood overlaps accepted terminal and shutdown work | Diagnostics remain isolated; accepted terminal/reconciliation/quarantine obligations retain their reserved slots |

**Shared oracle:** logical obligation identity; slot identity and generation; composite schema/field ownership; producer and consumer identities; writer-fence source/scope; result digest; status revision; reader/consumer identity; reservation provenance; ledger revision; exact-once transition count; physical ResourceID/bytes; feasible overlap state; and aggregate lifecycle status.

## 11. Integration and traceability

The proof is integrated with:

- [Per-Domain Completion Producer/Consumer and Capacity Reconciliation Matrix](PHASE3_PER_DOMAIN_COMPLETION_PRODUCER_CONSUMER_AND_CAPACITY_RECONCILIATION_MATRIX.md)
- [Bounded Permit and Completion Record Capacity Proof](PHASE3_BOUNDED_PERMIT_AND_COMPLETION_RECORD_CAPACITY_PROOF.md)
- [Bounded Completion Channels, Status Propagation and Starvation Analysis](PHASE3_BOUNDED_COMPLETION_CHANNELS_STATUS_PROPAGATION_AND_STARVATION_ANALYSIS.md)
- [Resource Coordinator Admission Transaction Audit](PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md)
- [Bounded Retirement and Completion Capacity Proof](PHASE3_BOUNDED_RETIREMENT_AND_COMPLETION_CAPACITY_PROOF.md)
- [Capacity Evidence and Enforcement Matrix](PHASE3_CAPACITY_EVIDENCE_AND_ENFORCEMENT_MATRIX.md)
- [Threading and Ownership Specification](THREADING_AND_OWNERSHIP_SPECIFICATION.md)
- [Phase 3 Interface Contracts](PHASE3_INTERFACE_CONTRACTS.md)
- [Phase 3 Architecture Traceability](PHASE3_ARCHITECTURE_TRACEABILITY.md)
- [Phase 5 Test Design Backlog](PHASE5_TEST_DESIGN_BACKLOG.md)

RES-COEX-01…18 are planned design fixtures only. They do not add formal AC IDs, executed tests, benchmark authorization or implementation evidence.

## 12. Open evidence and non-claims

The following remain OPEN:

- exact record layouts, field-level ownership and atomic publication protocol;
- finite A_d/J_d/X_d/Cw_d, permit, allocation, replay, status, quarantine, reader, callback, retirement and disposal maxima;
- executor termination and completion-writer fence evidence;
- Core Audio/Core MIDI callback entry/return and consumer-drain evidence;
- opaque AudioToolbox/decoder-private workspace (Q-T16);
- project container, crash consistency and durability (Q-T15);
- CPU/memory/grain capacity evidence (Q-T07);
- framework/licensing and supported macOS target (Q-T01/Q-T03);
- device/callback API and negotiated buffer evidence (Q-T17);
- coordinator service/fairness proof;
- AC-AUD-028 Global Freeze mixed-result owner decision;
- multiple-open-document and process-exit policy.

DEC-025/028/039/040/042/043 remain unchanged. DEC-043 keeps active engineering work Standalone-only; this document does not start AU/VST3 host work or change approved R1 format scope. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124. No SG criterion is closed.

No source code, DSP, Plugin Shell, UI, AU/VST3 host research/implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or PR merge was performed.
