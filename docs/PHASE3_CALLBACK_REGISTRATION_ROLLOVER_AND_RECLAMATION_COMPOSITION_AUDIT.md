# Phase 3 — Callback Registration Rollover and Reclamation Composition Audit

**Version:** 0.1 — Standalone lifecycle composition audit (2026-12-01)  
**Status:** Documentation-only composition of existing conditional contracts. No callback API, executor, synchronization primitive, token ABI, capacity, timeout, fallback behavior or implementation is approved.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 host callback and host-state lifecycles remain deferred.  
**Authority:** DEC-020/025/028/039/040/042/043; IF-03/05/06/07/09/11/12; GS-ARC-006/007; GS-MID-001…008; GS-NFR-001/005/008; GS-PRS-001…009; GS-SMG-001…021.

## 1. Purpose

The current architecture contains separate, increasingly precise contracts for namespace rollover, per-domain callback sealing, callback-context reclamation, completion reconciliation and resource capacity. This audit composes them into one reviewable lifecycle without collapsing their distinct authority or evidence requirements.

The key finding is that **registration replacement is not one atomic “swap-and-free” event**. It comprises at least four independently governed transitions:

1. successor preparation and reservation;
2. authority rollover for future admissions;
3. closure/reconciliation of predecessor obligations;
4. physical reuse of predecessor records, anchor, payload and queue storage.

A successor may become authoritative for new work while predecessor storage remains charged and quarantined. This is safe only if both generations remain independently identifiable and all late predecessor messages are rejected before they can mutate successor state.

## 2. Composed lifecycle

| Stage | Registration authority | Callback / consumer state | Coordinator obligation | Permitted disposition |
|---|---|---|---|---|
| PREPARE | Predecessor remains authoritative | Successor anchor, payload and queue candidate are not externally active | Reserve successor envelope, callback/anchor records, queue capacity, completion/replay and retirement capacity before materialization | Reject preparation before side effects if any required reservation is unavailable |
| ACTIVATE | Successor becomes authoritative at its namespace-specific admission linearization point | External source registration may now produce successor callbacks | Record exact RegistrationID, generation, source identity and owner; retain predecessor identities unchanged | New work may bind only to successor generation |
| SEAL-OLD | Successor remains authoritative | Predecessor payload admission is sealed; late invocations may still reach its stable anchor | Preserve old callback-use and anchor-in-flight obligations | No predecessor payload dereference after denied admission; no anchor reclamation yet |
| DRAIN-OLD | Successor remains authoritative | Prove external no-future-entry, anchor invocation return, admitted payload-use drain, audio-consumer drain and independent reader quiescence as applicable | Reconcile terminal outcomes, retries, deferred child work and status projections exactly once | Keep any dimension with missing/unknown evidence charged or quarantined |
| RETIRE | Successor remains authoritative | Predecessor callback and reader obligations are closed | Non-RT disposal completion is consumed by the exact owner; ledger charge transitions once | Dispose only objects whose own release predicate is satisfied |
| REUSE | Successor remains authoritative | Old slot/storage is no longer reachable by any predecessor actor | Validate old identity/generation and all record-specific reuse predicates | Reuse only the exact released capacity class; never infer that all records sharing a registration slot have the same lifetime |

The stages describe ordering constraints, not a required thread topology or a single global state machine. Independent obligations may close in different orders.

## 3. Identity separation requirements

The composed proof must retain separate identities for:

- **RegistrationID + RegistrationGeneration:** external callback registration and its lifecycle authority.
- **DispatchAnchorID + AnchorGeneration:** stable callback entry identity.
- **PayloadID + PayloadGeneration:** reclaimable callback-visible state.
- **QueueSetID + QueueSetGeneration:** producer/consumer storage and event ownership.
- **AttemptID + WriterGeneration:** exact worker attempt's authority to publish its terminal outcome.
- **CompletionDestinationID + DestinationGeneration:** reserved result storage; not the writer capability.
- **RootID + RootGeneration:** transaction/document scope and inherited reservation.
- **OperationID / producer epoch / sequence:** replay and stale-message rejection namespace.
- **ResourceID + ResourceGeneration:** physical allocation identity and exact-once accounting.

A shared numeric generation value across two namespaces is not a cross-namespace fence. Slot or address reuse does not authorize identity reuse. Every stale message must be rejected before ledger mutation, result overwrite, payload access or successor-state mutation.

## 4. Independent closure predicates

For a predecessor registration, the following predicates remain distinct:

| Predicate | Minimum evidence | Insufficient substitute |
|---|---|---|
| AdmissionSealed | Exact predecessor registration generation rejects new payload-use admission | UI disconnect state; successor activation |
| ExternalNoFutureEntry | Selected API/adapter evidence proves no later invocation can begin against the old anchor | Stop/disconnect/unregister request or return unless exact semantics prove it |
| AnchorInvocationDrain | ExternalNoFutureEntry is established and every invocation that could have reached the anchor has returned | In-flight count observed at zero before source fence |
| AdmittedPayloadUseDrain | Every pre-seal admitted callback released its payload-use permit after final access | Anchor drain alone |
| AudioConsumerDrain | Audio consumer no longer owns predecessor queue records/references | MIDI producer quiescence |
| SourceReaderQuiescence | Every independent reader lease for the exact resource generation is released | Worker result visible; serializer/decode completion alone |
| DeferredSideEffectClosure | Child work has its own pre-reserved identity, lease and completion destination and is terminal/reconciled | Parent callback or worker returned |
| WriterFenced + ResultConsumed | No old writer can touch the destination and its immutable outcome has been reconciled exactly once | Result visibility or consumption alone |
| ProducerRetryClosed | No producer can replay the retired operation/sequence against reclaimed storage | Completion consumption alone |
| DisposalCompletion | Non-RT disposal completed and exact owner consumed its completion | Retirement request or timeout |

No single “quiescent” flag may stand in for this predicate set unless a selected implementation proves the combined guarantee and records the evidence scope.

## 5. Capacity conservation across rollover

The Resource Coordinator remains the sole authority for global reservation accounting. This composition creates no parallel callback or lifecycle pool.

Before successor activation, the root reservation must cover the maximum simultaneous coexistence of:

- predecessor and successor Dispatch Anchors;
- predecessor and successor Payload Contexts;
- predecessor and successor queue sets where both can be live;
- admitted callback-use records and anchor in-flight records;
- old audio-consumer records and independent reader leases;
- old/new completion destinations, writer capabilities and reconciliation records;
- retirement/disposal tickets and persistent obligations if the predecessor outlives its root.

The proof must distinguish physical bytes from non-byte records and logical obligations. A record may share physical storage with another obligation only after a documented in-place transfer linearization point proves the old consumer, writer, retry and owner obligations have ended. Otherwise capacities coexist and are separately reserved.

No numeric maximum follows from “one old + one new” unless registration replacement concurrency, callback multiplicity, queue depth, reader multiplicity and retry/worker topology are themselves bounded and enforced. Q-T07/Q-T16/Q-T17 remain open.

## 6. Failure and ambiguous-outcome rules

- If successor preparation fails before activation, the predecessor remains authoritative; all partially materialized successor resources remain charged until disposed.
- If external registration succeeds but its outcome is ambiguous to the owner, do not retry by reusing the same anchor/slot. Reconcile the exact registration identity or retain it as OutcomeUnknown.
- If predecessor source fencing fails or is unknown, retain the stable anchor and its charge. Payload retirement is permitted only if the retained anchor can safely reject late entry and all payload-use/consumer/reader obligations have independently closed.
- If callback-use drain succeeds but audio-consumer drain does not, retain queue and referenced payload resources.
- If consumer drain succeeds but source no-future-entry is not proven, retain the callback anchor and any payload the late callback could still access.
- If disposal completion is lost, do not decrement the physical allocation charge based on a timeout. Reconcile the exact disposal identity or keep it quarantined.
- If a stale predecessor completion arrives after successor activation, reject it before changing successor status or the global ledger; preserve the predecessor destination until its writer fence and reconciliation predicates are satisfied.

These are conservative safety dispositions, not product-level user-visible fallback decisions.

## 7. Deterministic test-oracle additions

The following are proposed fixtures only. They are not formal acceptance IDs and have not been executed.

| Fixture | Adversarial schedule | Required oracle |
|---|---|---|
| RES-REG-01 | Successor activation races predecessor callback entry | Every callback binds to exactly one registration generation; no callback reads successor payload through predecessor identity |
| RES-REG-02 | Predecessor callback observes seal concurrently with admission | Exactly one linearized result: admitted and counted before seal, or denied before payload dereference |
| RES-REG-03 | Anchor count reaches zero before external no-future-entry evidence | Anchor remains charged; a later callback cannot reach reclaimed storage |
| RES-REG-04 | External no-future-entry is proven while one anchor invocation remains active | Anchor remains live until that invocation returns |
| RES-REG-05 | Payload-use drain completes while audio consumer retains old queue records | Payload/queue resources remain charged until consumer drain and reader release |
| RES-REG-06 | Audio consumer drains while external callback entry remains possible | Anchor and any callback-reachable payload remain retained |
| RES-REG-07 | Old worker result arrives after successor registration activation | Stale result is rejected before successor or ledger mutation; old destination remains until writer fence and reconciliation |
| RES-REG-08 | Old and new registrations coexist at capacity saturation | Successor is rejected before external activation; no fallback allocation, overwrite or RT wait |
| RES-REG-09 | Disposal completion is duplicated or arrives after slot reuse | Exact old identity is reconciled once; duplicate cannot decrement successor charge |
| RES-REG-10 | Process shutdown begins with unresolved external anchor | No claim of safe reclamation/process-exit policy without exact platform fence and owner-approved disposition |

## 8. Evidence and owner gates

| Gate | Missing evidence / authority | Current disposition |
|---|---|---|
| Q-T01/Q-T03 | Selected framework/executor, supported macOS and SDK target | OPEN |
| Q-T07 | Enforced registration, callback, reader, queue, completion and coexistence maxima; measured CPU/memory capacity | OPEN; no benchmark authorized |
| Q-T16 | Complete decoder/private workspace and payload residency evidence | OPEN |
| Q-T17 | Exact external no-future-entry and in-flight callback-return evidence for selected target/API | OPEN |
| AC-AUD-028 | Mixed-result Global Freeze preparation policy | Owner decision remains open |
| Multiple-open-document | Whether predecessor/successor document roots may coexist beyond replacement/recovery requirements | Owner decision remains open |
| Process exit with unresolved anchor | Platform guarantee and owner-approved shutdown disposition | OPEN; no policy inferred |

No decision is inferred from a proposed matrix, mutable API documentation, a stop/unregister return, or the fact that a successor has become authoritative.

## 9. Cross-document integration

This audit composes, without superseding, the following canonical contracts:

- [Per-Namespace Rollover Linearization and Reuse-Gate Matrix](PHASE3_PER_NAMESPACE_ROLLOVER_LINEARIZATION_AND_REUSE_GATE_MATRIX.md) — authority rollover versus old-obligation closure versus physical reuse.
- [Per-Domain Callback Admission and Seal Boundary Matrix](PHASE3_PER_DOMAIN_CALLBACK_ADMISSION_AND_SEAL_BOUNDARY_MATRIX.md) — callback-specific seal and admission boundaries.
- [Callback Context Reclamation Protocol and Test Oracle](PHASE3_CALLBACK_CONTEXT_RECLAMATION_PROTOCOL_AND_TEST_ORACLE.md) — stable anchor/payload lifetimes and linearizable admission.
- [Standalone Executor and Callback Quiescence Evidence Gate](PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md) — platform/executor evidence sufficiency.
- [Worker Boundary Inventory and Fence Evidence Matrix](PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md) — domain ownership, readers, consumers and child work.
- [Per-Domain Completion Producer/Consumer and Capacity Reconciliation Matrix](PHASE3_PER_DOMAIN_COMPLETION_PRODUCER_CONSUMER_AND_CAPACITY_RECONCILIATION_MATRIX.md) — terminal outcome, reconciliation, status and capacity.
- [Resource Coordinator Admission Transaction Audit](PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md) — single global reservation authority and exact-once accounting.
- [Evidence Artifact Source, Authority & Revision Crosswalk](PHASE3_EVIDENCE_ARTIFACT_SOURCE_AUTHORITY_AND_REVISION_CROSSWALK.md) — provenance and source revision discipline.

This document adds no product behavior, formal acceptance ID, implementation symbol, API/ABI, numeric maximum or readiness completion. DECISIONS_LOG is not modified. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124.

No source code, DSP, Plugin Shell, UI, AU/VST3 host research/implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or PR merge is authorized or performed.
