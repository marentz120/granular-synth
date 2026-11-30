# Phase 3 — Callback Context Reclamation Protocol and Test Oracle

**Date:** 2026-11-29  
**Status:** Standalone architecture proposal and planned test oracle only. No callback implementation, executor/API selection, synchronization primitive, product behavior or test execution is approved here.  
**Scope:** DEC-043 macOS Standalone only. AU/VST3 host-specific callback work remains deferred until the owner-approved Standalone readiness gate.

## 1. Purpose and safety claim

The executor/callback evidence gate distinguishes callback-entry closure, in-flight callback return, audio-consumer drain and source-reader quiescence. This protocol turns those obligations into a reclaimability contract without assuming that Core Audio stop/destroy, Core MIDI disconnect/dispose, listener removal, converter disposal, cancellation or a generation increment is itself a drain.

The target safety property is:

> No callback invocation may dereference a reclaimable payload context. A payload is reclaimable only after every invocation that successfully acquired permission to use it has released that permission, and every independent consumer/reader/side-effect obligation has closed. The externally registered dispatch anchor is reclaimable only after the callback source can no longer invoke it and every invocation that could already have reached it has returned.

This is a conditional safety protocol, not a liveness or bounded-reclamation-latency proof. If any required fence is missing, failed or OutcomeUnknown, the affected object and its capacity charge remain retained/quarantined.

## 2. Two lifetimes must not be conflated

The architecture distinguishes two conceptual objects. They may be represented by separate allocations, a stable platform-owned callback closure plus an engine payload, or another reviewed arrangement; this document does not select a memory layout.

| Object | Purpose | Minimum lifetime |
|---|---|---|
| **Dispatch Anchor** | Stable callback entry identity, generation, admission state and the minimum data needed to reject a late invocation safely | Until the external callback source is fenced against future entry and all invocations that could have reached the anchor have returned |
| **Payload Context** | Render/MIDI/listener/decoder state that an admitted callback is allowed to dereference | Until admission is sealed, all admitted callback-use leases are released, and all applicable consumer, source-reader and side-effect obligations are quiescent |

A late callback after payload admission is sealed may still need to enter a stable anchor in order to reject itself. It must not load or dereference the payload pointer before successfully acquiring a generation-matched payload-use permit.

If the selected API or callback registration stores a raw pointer directly to a combined anchor-and-payload object, and no separately retained anchor can safely reject late entry, the combined object remains quarantined until the full external dispatch fence is proven. The architecture must not claim early payload reclamation in that arrangement.

## 3. Independent evidence dimensions

The following facts are separate and must have distinct owner/status records. They must not be inferred from one counter or one API return value.

1. **SourceStopRequested** — a non-RT owner requested stop, disconnect, unregister or disposal.
2. **ExternalNoFutureEntry** — selected API evidence proves no new invocation can begin for this exact registration generation.
3. **AnchorInvocationDrain** — every invocation that could have reached the anchor has returned; the anchor's in-flight accounting is stable at zero after ExternalNoFutureEntry.
4. **PayloadAdmissionSealed** — no new invocation can successfully acquire payload-use permission for this generation.
5. **AdmittedPayloadUseDrain** — all callbacks that acquired payload-use permission have released it after their final payload access.
6. **AudioConsumerDrain** — the audio/render consumer no longer owns records or references from the retiring generation.
7. **SourceReaderQuiescence** — every independent voice, grain, sampler, serializer, copy, capture or other source reader has released its generation-bound lease.
8. **DeferredSideEffectClosure** — callback-created asynchronous work has either terminated and reconciled or received a separately reserved child identity, payload lease and completion destination.
9. **Retirement/DisposalCompletion** — non-RT disposal completed and the coordinator consumed its completion exactly once.

SourceStopRequested is an intent, not a fence. ExternalNoFutureEntry does not by itself prove that earlier invocations returned. AdmittedPayloadUseDrain does not drain the audio consumer or independent source readers. AnchorInvocationDrain does not imply payload readers are gone.

## 4. Abstract callback-entry contract

The selected implementation must provide the following semantics. No atomic layout, lock-free algorithm, hazard-pointer scheme, epoch primitive, callback API or executor is chosen here.

### 4.1 Entry ordering

For each invocation:

1. The callback reaches a still-live Dispatch Anchor associated with one immutable, non-reused registration generation.
2. The invocation obtains anchor-in-flight protection before it can touch any anchor state that may be reclaimed. The selected external registration/fence contract must make this first access safe.
3. It attempts one **linearizable payload-use admission** against the generation's Open/Sealed state.
4. Only a successful admission may load/dereference the Payload Context or acquire generation-owned payload references.
5. A denied or stale-generation invocation follows only a domain-approved bounded fallback path and must not inspect the payload. The fallback behavior is not invented here.
6. The invocation releases payload-use protection after its final payload access. It releases anchor-in-flight protection only after its final anchor access and before returning.
7. Any work that outlives the callback must transfer ownership to a separately reserved child operation/reader before callback return. It may not capture an unprotected raw payload pointer.

The acquire-versus-seal operation must have one unambiguous linearization order:

- If admission wins first, the invocation is counted as an admitted payload user and the payload remains alive until it releases its permit.
- If sealing wins first, admission fails and the invocation must not dereference the payload.

There must be no third outcome in which the callback reads the payload but is absent from the admitted-use accounting.

### 4.2 Real-time restrictions

Callback entry, rejection and release must satisfy the existing RT contract:

- bounded, non-blocking work; no wait, join, drain, mutex wait or coordinator call;
- no heap allocation, resize, free, logging with unbounded behavior, file I/O or fallback-record allocation;
- no callback-side destruction or reclamation;
- no retry loop with unbounded execution. Any contention/failure behavior must be bounded and use a pre-reviewed domain-safe fallback;
- no mutation of the global memory ledger or replay/compaction tables.

If the selected synchronization primitive cannot provide bounded callback behavior and the acquire/seal linearization proof, it is not acceptable merely because it is thread-safe.

## 5. Reclamation state machine

The lifecycle is modeled as two related state machines rather than one Retired Boolean.

### 5.1 Payload Context

| State | Entry/use rule | Exit evidence |
|---|---|---|
| Prepared | Not callback-visible | Context initialized; all required capacity and retirement/completion records reserved |
| PublishedOpen | Matching callbacks may acquire payload-use permits | Explicit lifecycle decision to retire this generation |
| Sealing | Acquire-versus-seal linearization is in progress | One authoritative seal result; no ambiguous duplicate transition |
| Sealed | New payload-use permits are denied; late invocations may still reach the anchor | AdmittedPayloadUseDrain and applicable side-effect closure |
| Consumer/ReaderDrainPending | No new payload use; old records/readers may remain | AudioConsumerDrain and SourceReaderQuiescence |
| RetirementEligible | All payload access and ownership obligations are closed | Non-RT disposal admitted and completed |
| DisposalPending | Payload remains charged while disposal runs | Disposal completion is fenced, consumed and reconciled |
| Reclaimed | Payload bytes may be released exactly once | Terminal state; stale callbacks/results cannot recreate ownership |

The order between requesting the external source stop and sealing payload admission is domain-specific. If callbacks must continue normal work until the platform stop takes effect, admission remains open until the exact source lifecycle permits sealing. If admission is sealed earlier, every late invocation must have an already-approved bounded fallback. This proposal does not choose audio silence, MIDI drop policy, listener behavior or decoder error behavior.

### 5.2 Dispatch Anchor

| State | Entry rule | Exit evidence |
|---|---|---|
| Registered | External source may invoke the anchor | Stop/unregister/dispose requested |
| Retiring | Anchor remains valid; payload admission may be Open or Sealed as allowed by the domain | ExternalNoFutureEntry |
| ExternalFencePending | No assumption about future invocation is made; anchor remains charged | Exact API/adapter fence evidence |
| InvocationDrainPending | No future entry is possible, but prior invocations may still be executing | AnchorInvocationDrain |
| Reclaimable | No future invocation and no invocation can still touch the anchor | Non-RT anchor disposal and ledger reconciliation |
| Reclaimed | Anchor storage may be reused only with a new non-reused generation identity | Terminal state |

If ExternalNoFutureEntry cannot be proven, the anchor is not reclaimable even when payload admission is sealed and the payload has otherwise become eligible for release. If the anchor and payload are inseparable, both remain retained.

## 6. Required teardown protocol

The coordinator/owner executes teardown off RT and pre-reserves all retirement, completion and persistent-disposal records before crossing an externally visible boundary.

1. **Identify and reserve.** Bind the retiring registration, anchor, payload, queue generation, completion destination and retirement ticket to immutable identities. Confirm capacity for every unresolved obligation.
2. **Choose the domain stop boundary.** Record whether the domain permits early payload-admission sealing with a bounded fallback, or requires normal payload access until source stop is established. This is an API/product behavior gate, not an implicit default.
3. **Request source stop/unregister.** Execute only on the authorized non-RT owner. Record the exact API result; do not treat request acceptance or success status as a universal callback drain.
4. **Seal payload admission at the approved boundary.** The acquire-versus-seal transition must be linearizable. Late invocations can reach only the retained anchor and must be denied before payload dereference.
5. **Establish external dispatch fencing.** Obtain exact evidence that no future invocation can reach the anchor. If the API cannot establish this, retain/quarantine the anchor and its capacity charge.
6. **Drain admitted payload users.** After sealing prevents new successful admissions, wait/drain off RT until all previously admitted payload-use permits are released. A zero observation made before sealing is not sufficient.
7. **Drain independent consumers/readers.** Establish audio-consumer drain, source-reader lease release and queue-generation retirement separately. Producer callback return alone does not drain records already published to the audio consumer.
8. **Close deferred side effects.** Any callback-created continuation must be joined/fenced/reconciled as a child obligation or transferred to a separately bounded owner. Callback return alone does not close it.
9. **Dispose payload.** Only after all payload-specific obligations are closed may the non-RT owner dispose the Payload Context and reconcile its bytes exactly once.
10. **Drain and dispose anchor.** After ExternalNoFutureEntry and AnchorInvocationDrain, dispose/reconcile the Dispatch Anchor. This may occur after payload disposal only if the anchor is independently safe and late entry cannot dereference the payload.
11. **Publish terminal status.** Report payload and anchor reclamation as distinct facts. Root close/compaction waits for all non-transferred obligations and consumed completion records.

No callback performs any step that waits for another callback, a worker, the coordinator or a platform drain.

## 7. Failure, unknown outcome and capacity behavior

- Stop/unregister/dispose failure or OutcomeUnknown retains the anchor and all obligations that cannot yet be proved closed.
- If payload admission can be sealed safely, payload-use leases and independent readers/consumers may drain while the anchor remains quarantined. Otherwise retain the combined object.
- A timeout is diagnostic/backpressure input only; it never proves quiescence or authorizes release.
- If admitted-use, anchor-in-flight, reader, consumer or retirement capacity is exhausted, reject/defer the new registration/replacement before publication. Never overwrite a live record or allocate a fallback record from RT.
- A stale generation is rejected before payload dereference and before ledger mutation. Generation values are not reused while any old anchor, callback, result or reader can still reference them.
- Duplicate terminal notifications are idempotent. Disposal bytes and completion records are released only after the exact completion is consumed/reconciled.
- If a required fence cannot be obtained, safety takes precedence over reclamation latency: quarantine and backpressure. This document does not claim eventual reclamation.

## 8. Capacity and ownership accounting

The callback protocol adds distinct symbolic capacities; it does not fold them into worker or reader counts.

| Symbol | Meaning | Release condition |
|---|---|---|
| **A_anchor_d** | Registered/retiring Dispatch Anchors in domain d | ExternalNoFutureEntry + AnchorInvocationDrain + disposal reconciliation |
| **I_anchor_d** | Anchor invocations that may still touch an anchor | Invocation return, after the external fence makes zero stable |
| **I_payload_d** | Admitted callback payload-use permits | Final payload access and permit release |
| **R_callback_d** | Callback registration/fence records | Exact registration retirement and completion reconciliation |
| **Q_consumer_d** | Retiring callback-produced queue generations/consumer obligations | Producer quiescence plus independent audio-consumer drain |
| **L_reader_d** | Existing independent source-reader leases | Each exact reader releases its own generation-bound lease |

These dimensions are separate from J_d, X_d, Cw_d, R_max, L_max, P_max and physical byte budgets. A selected implementation may prove safe record sharing only if the records cannot coexist across every transition and failure path.

For each domain, the eventual finite bound must include the maximum of active, candidate and retiring generations, callbacks that can overlap, queued/deferred dispatch, late rejected invocations, readers, consumers and unresolved fences. No numeric maximum is inferred from four product layers, four Global Freeze participants or five recording targets.

## 9. Test oracle and deterministic observation model

The planned oracle records generation-tagged events at the abstract protocol boundaries: AnchorEntered, PayloadAdmissionGranted/Denied, PayloadLastAccess, PayloadPermitReleased, AdmissionSealed, SourceStopRequested, ExternalNoFutureEntry, ConsumerDrained, ReaderReleased, SideEffectClosed, AnchorInvocationReturned, DisposalCompleted and CompletionConsumed.

For every schedule, the oracle must assert:

- **No unleased dereference:** every payload access is bracketed by one successful permit for the same generation.
- **Seal linearization:** no successful permit is granted after the seal linearization point.
- **Stable zero:** payload-use zero is accepted only after sealing; anchor-in-flight zero is accepted only after ExternalNoFutureEntry.
- **Independent drains:** payload reclamation waits for all applicable consumer, reader and side-effect obligations; anchor reclamation additionally waits for external fencing and all anchor invocations to return.
- **No early accounting release:** bytes, registration records, queue records and completion destinations remain charged until their own release condition.
- **Exactly once:** duplicate/stale release or completion cannot decrement a reused generation or ledger record.
- **RT boundary:** callback traces contain no wait/join/drain, allocation/free, ledger/coordinator access or unbounded retry.
- **Fail closed:** missing, failed or unknown evidence leaves the corresponding object quarantined and admission bounded.

Use deterministic scheduler/barrier injection at each named transition, generation-tagged canaries and a post-reclamation poison/use detector in the eventual test harness. A canary/poison check is a test oracle, not a substitute for the lifetime proof. No test is run by this document.

## 10. Planned fixtures

These are design fixtures only, not new R1 acceptance IDs and not authorization to execute Phase 5.

| Fixture | Scenario | Required observable/assertion | Requirement linkage |
|---|---|---|---|
| RES-CTX-01 | Callback entry races PayloadAdmissionSealed | Exactly one linearized outcome: admitted-before-seal and counted, or denied-after-seal with no payload read | GS-NFR-001/008; GS-ARC-006/007 |
| RES-CTX-02 | Callback acquired payload permit before sealing | Payload remains valid until the admitted invocation releases after its final access | GS-NFR-001/008 |
| RES-CTX-03 | Late callback reaches anchor after payload seal | Invocation is counted at anchor, denied before payload dereference, and returns safely | GS-ARC-006/007; GS-MID-001…008 |
| RES-CTX-04 | In-flight count reaches zero while admission remains open | Zero is not accepted as stable; later admission remains possible and payload is retained | GS-NFR-001/008 |
| RES-CTX-05 | External source fence is missing or OutcomeUnknown | Anchor remains charged/quarantined; payload may retire only if the separately retained anchor can reject late entry safely | GS-NFR-001/005/008 |
| RES-CTX-06 | External fence is established while an anchor invocation remains active | Anchor remains alive until that invocation returns; payload release follows its own independent conditions | GS-NFR-001/008 |
| RES-CTX-07 | Anchor count is zero before ExternalNoFutureEntry | Anchor is not reclaimed; a future platform invocation remains possible | GS-ARC-006/007; GS-MID-001…008 |
| RES-CTX-08 | MIDI producer is quiescent but audio consumer retains old queue records | Queue generation remains charged until consumer drain and reader release | GS-MID-001…008; GS-NFR-001/005 |
| RES-CTX-09 | Audio consumer drains while producer callback remains possible | Queue/anchor storage remains charged until producer/external fence and applicable callback drain | GS-MID-001…008; GS-NFR-001/008 |
| RES-CTX-10 | Callback schedules deferred child work then returns | Child has its own pre-reserved identity, completion destination and payload/reader ownership; parent return does not release child resources | GS-PRS-001…009; GS-NFR-005/008 |
| RES-CTX-11 | Stale callback from a retired generation arrives after replacement | Reject before payload access, current-generation mutation or ledger decrement | GS-NFR-005/008 |
| RES-CTX-12 | Stop/unregister/drain returns failure or unknown result | No early release or false close; all unresolved anchor/payload/queue obligations remain charged | GS-PRS-001…009; GS-NFR-001/005/008 |
| RES-CTX-13 | Callback admission/anchor capacity is saturated | New registration/replacement is rejected before activation; callback performs no fallback allocation or wait | GS-NFR-001/005/008 |
| RES-CTX-14 | Duplicate return/release/completion notification races generation reuse | One exact identity is reconciled once; stale/duplicate notification cannot affect the new generation | GS-NFR-005/008 |

No fixture was executed. No callback implementation, test harness, benchmark, hardware test or process-memory measurement was performed.

## 11. Integration and open evidence

This protocol refines the following existing documents:

- [Standalone Executor and Callback Quiescence Evidence Gate](PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md) — API-specific fence evidence remains authoritative.
- [Worker Boundary Inventory and Fence Evidence Matrix](PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md) — domain owners and source/consumer boundaries.
- [Threading and Ownership Specification](THREADING_AND_OWNERSHIP_SPECIFICATION.md) — RT restrictions and lifetime rules.
- [Resource Coordinator Admission Transaction Audit](PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md) — reservation, retirement and completion capacity.
- [Interface Contracts](PHASE3_INTERFACE_CONTRACTS.md) — proposed Standalone callback/retirement contract.

Still OPEN: exact Core Audio/Core MIDI/listener/AudioToolbox fence guarantees for the selected target; callback dispatch/anchor representation; callback serialization/concurrency; callback and anchor maxima; bounded entry-admission primitive; safe per-domain fallback after sealing; queue-consumer drain evidence; and all numeric capacity/byte budgets under Q-T16/Q-T17 and the framework/macOS target gates.

DEC-025/028/039/040/042/043 and approved R1 behavior are preserved. DEC-043 keeps Standalone as the only active workstream; AU/VST3 host research/implementation remains deferred. AC-AUD-028 and multiple-open-document policy remain owner-gated. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124. This proposal closes no readiness gate.

No source code, DSP, Plugin Shell, UI, AU/VST3 host work, benchmark, hardware test, process-memory measurement, Phase 5 execution or PR merge is included or authorized.

## 12. Per-registration rollover and anchor/payload reuse gate — 2026-11-30
The [Per-Namespace Rollover Linearization and Reuse-Gate Matrix](PHASE3_PER_NAMESPACE_ROLLOVER_LINEARIZATION_AND_REUSE_GATE_MATRIX.md) clarifies that local callback authority and external callback quiescence are different events.

- Registration activation is a local, generation-checked admission-gate transition only after the stable anchor, payload and bounded use/failure records are prepared. External registration success is not treated as a no-future-entry fence.
- Teardown first seals the exact RegistrationID/Generation against new payload admission. A callback admitted before the seal remains bound to the old anchor/payload until its use returns.
- Anchor/payload reuse requires exact platform no-future-entry evidence, return of all admitted callbacks, applicable audio-consumer/source-reader drain, result reconciliation and non-RT disposal.
- If any platform fence or in-flight-return fact is unknown, the old context remains charged/quarantined. A timeout, unregister return, generation increment or empty diagnostic queue is not a substitute.

RES-RLG-12/13/18 complement the existing RES-QUIESCE, RES-DOMAIN, RES-QUAR and RES-CBCTX fixtures. No callback API, admission primitive or process-exit policy is selected.
