# Phase 3 — Callback Failure, Timeout and Quarantine Recovery State Machine

**Date:** 2026-11-29  
**Status:** DEC-043 Standalone architecture proposal and planned test design only. No callback API, executor, synchronization primitive, retry policy, fallback behavior, numeric capacity, host error mapping or implementation is approved. No fixture has been executed.  
**Scope:** macOS Standalone. AU/VST3 host-specific callback and error-propagation work remains deferred under DEC-043; existing AU/VST3 state-failure protocols remain reference material, not active host implementation work.  
**Authority:** DEC-020/025/028/039/040/042/043; GS-ARC-006/007; GS-MID-001…008; GS-SMG-001…021; GS-PRS-001…009; GS-NFR-001/005/008; IF-03/05/06/07/09/11; callback reclamation and per-domain seal contracts.

## 1. Purpose and safety invariant

The [Per-Domain Callback Admission and Seal Boundary Matrix](PHASE3_PER_DOMAIN_CALLBACK_ADMISSION_AND_SEAL_BOUNDARY_MATRIX.md) defines the successful closure evidence for Core Audio IOProc, Core Audio property listeners, Core MIDI receive blocks and AudioConverter input callbacks. This document defines what happens when any stop, fence, callback return, consumer drain, worker completion or disposal step fails, stalls, times out or returns an ambiguous result.

**Safety invariant:** uncertainty never releases ownership. A timeout is an observation that a deadline elapsed; it is not proof of stop, no-future-entry, callback return, worker termination, reader release, consumer drain or disposal. An unresolved obligation remains attached to its exact generation, remains charged in the resource ledger and cannot be reused.

Quarantine is a fail-closed ownership state, not a successful retirement state, a retry loop or a product-level recovery policy. This is a conditional safety protocol. It does not claim bounded reclamation latency or eventual recovery when the selected platform API cannot provide the required evidence.

## 2. Failure classes and evidence ownership

| Failure / uncertainty | Evidence that is missing | Owner of the next authoritative fact | Required disposition |
|---|---|---|---|
| Stop / unregister / disconnect returns failure | Source transition may not have occurred | Device, MIDI or callback-registration owner | Retain registration and anchor; mark stop outcome failed |
| Stop / unregister returns ambiguous result | Whether source can still enter is unknown | Exact API adapter / registration owner | Quarantine anchor and its fence record |
| Deadline expires while callback is in flight | Callback return and final payload access | Callback-domain owner | Retain anchor/payload; do not force a zero or free |
| External no-future-entry cannot be proven | Whether a new invocation may still begin | Platform registration owner | Keep anchor charged; payload may retire only if a separate live anchor can safely reject late entry and all payload obligations close |
| Audio-consumer or reader drain stalls | Old records/pages remain reachable | Consumer or source-reader owner | Retain queue generation, reader lease and bytes |
| Worker exits but child side effect remains | Final writer / side-effect closure | Worker executor and child-operation owner | Retain attempt and completion destination |
| AudioConverter active call does not close | Converter may still invoke input proc or access supplied buffers | Decoder/converter lifecycle owner | Retain converter, callback context and input buffers |
| Disposal or allocator release fails | Physical storage may remain live | Non-RT retirement collector | Keep allocation identity and retirement credit charged |
| Completion publication/consumption is missing or conflicting | Ledger reconciliation is not definitive | Completion writer, then coordinator | Retain result and all associated reservations; reject conflicting replay |
| Required capacity is unavailable before activation | No bounded recovery/retirement destination exists | Non-RT admission coordinator | Reject/defer before registration, dispatch or publication |

The coordinator owns accounting and admission outcomes; it does not invent a domain failure cause. The domain owner reports stop, decode, restore, save, callback, consumer or disposal facts. The retirement collector reports physical disposal. A generic admission success must never overwrite a more specific operation failure.

## 3. Per-obligation state machine

Each independently reclaimable identity has its own lifecycle. Do not collapse anchor, payload, queue, reader, worker, active conversion call and completion destination into one boolean or one shared state.

| State | Meaning | Permitted next transition |
|---|---|---|
| `OwnedActive` | Current generation is valid and may be used | `RetirementRequested` |
| `RetirementRequested` | Owner has decided to retire this exact identity; no resource is released | `SourceStopPending` or directly to a domain-specific drain if no external source exists |
| `SourceStopPending` | Stop/unregister/disconnect/close has been issued on its authorized non-RT owner | `FencePending`, `DrainPending`, or `Quarantined` |
| `FencePending` | Exact no-future-entry / no-future-writer evidence is not yet established | `DrainPending` or `Quarantined` |
| `DrainPending` | Prior invocations, active calls, consumers, readers or child work remain | `ReclaimEligible` or `Quarantined` |
| `ReclaimEligible` | Every applicable ownership and fence predicate is proven for this identity | `DisposalPending` |
| `DisposalPending` | Non-RT disposal/reuse is executing; bytes and completion record remain charged | `Released` or `Quarantined` |
| `Quarantined` | A required fact failed, timed out or is OutcomeUnknown; exact identity and all unresolved charges are retained | `RecoveryPending` only when new valid evidence or an approved idempotent recovery action exists |
| `RecoveryPending` | Owner is reconciling the same identity; no new generation or record reuse is allowed | Return to the exact unresolved `FencePending`/`DrainPending`/`DisposalPending`, or remain `Quarantined` |
| `Released` | Exact disposal/reuse completed and its completion was consumed once | Terminal; identity cannot be reopened or reused |

### 3.1 Quarantine record

A quarantine record preserves, at minimum:

- Immutable resource/allocation/registration identity and generation.
- Root transaction and operation identity, where applicable.
- Domain and owner responsible for the next evidence.
- Last confirmed state and timestamp/sequence of that evidence.
- Failure class, raw API result where available, and whether the result is definite or OutcomeUnknown.
- Outstanding obligations: anchor invocation, payload use, producer, consumer, reader lease, active call, child writer, disposal or completion.
- Exact byte and non-byte capacity charges that remain held.
- Whether payload is independently reclaimable while the anchor remains quarantined.
- Whether a later completion is expected, and the exact destination that must remain valid for it.

A diagnostic timeout may be recorded, but it does not alter the safety predicate. Quarantine state is generation-bound and idempotent. Duplicate notifications do not create extra records or decrement the ledger twice.

## 4. Timeout semantics and recovery rules

1. **Deadline expiry is not completion.** It may transition a pending obligation to `Quarantined` with reason `DeadlineExpired`; it cannot transition it to `ReclaimEligible` or `Released`.
2. **No automatic retry is implied.** Repeating stop, unregister, dispose, cancellation or a worker operation is allowed only if the exact selected API/operation contract establishes that repetition is safe and idempotent. Otherwise retain the obligation and await evidence or owner policy.
3. **Late evidence is accepted only for the same identity.** A late callback return, worker completion or platform fence may advance the quarantined identity after validation. It cannot mutate a replacement generation or a reused completion slot.
4. **Conflicting evidence fails closed.** If success and failure results conflict, the operation identity/payload digest differs, or a completion arrives after its record should have been retired, retain the conservative charge and require non-RT reconciliation.
5. **Recovery never reactivates a retired generation.** A quarantined old generation may become eligible for disposal; it is not made current again. A replacement must be separately admitted and published.
6. **No unbounded polling or retry.** Recovery scheduling, diagnostics and any bounded retry budget belong to a non-RT owner. No retry count, interval or timeout value is selected here.
7. **No callback performs recovery.** Audio, MIDI and device callbacks never wait, join, drain, retry, log unboundedly, allocate quarantine metadata, mutate the ledger or free the affected object.

### 4.1 Exact release predicates

- **Dispatch Anchor:** exact ExternalNoFutureEntry evidence **and** return of every invocation that could have reached that anchor; then non-RT disposal and exact completion reconciliation.
- **Payload Context:** payload admission sealed; all admitted uses returned; applicable consumer drain, source-reader leases and deferred side effects closed; then non-RT disposal and reconciliation. If anchor/payload cannot be separated safely, both remain.
- **MIDI queue generation:** producer callback quiescence **and** audio-consumer drain/rejection **and** independent readers released.
- **AudioConverter and supplied buffers:** enclosing conversion/fill call closed; no further input callback can occur for that attempt; callback and source-buffer readers released; then non-RT disposal.
- **Worker completion destination:** exact final writer and child side-effect scope fenced; result consumed/reconciled once; producer retry closure is additionally required before replay compaction.
- **Retired allocation:** every applicable reader/voice/grain/callback reference released; disposal/reuse actually completed; completion consumed once.

A zero counter is authoritative only after the admission/source gate that prevents new users is closed. A timeout, empty queue, process restart, generation increment or cancellation request is not a substitute.

## 5. Domain-specific quarantine behavior

| Domain | Failure/timeout example | Objects that remain charged | Recovery evidence required |
|---|---|---|---|
| Core Audio IOProc | Stop/Destroy returns error or callback remains in flight | Dispatch Anchor, applicable render payload, queue/scratch, retirement and completion records | Exact no-future-entry fence, anchor invocation return, payload-use drain, audio-consumer drain and source-reader release |
| Core Audio property listener | Removal is ambiguous or queued blocks do not drain | Listener anchor, registration/fence record, queued-work destination and referenced payload/readers | No-later-enqueue proof for exact registration, exact queue drain and independent reader closure |
| Core MIDI receive | Disconnect/dispose fails, callback remains active or queue consumer stalls | Receive anchor/refCon, producer-stream/in-flight records, old queue generation, consumer and reader records | Producer no-future-entry and callback return, then independent consumer drain and reader release |
| AudioConverter | Worker reports failure/timeout while fill call or input callback remains active | Converter, callback context, supplied input buffers, source-reader and completion records | Exact active-call return, no further input callback for attempt, buffer-reader release and non-RT disposal |
| Worker / deferred child | Cancellation/timeout/result publication occurs but writer or side effect remains | Attempt identity, permit/allocation charge, child job, completion destination and replay record | Exact writer fence, side-effect closure, terminal outcome consumption and retry closure |
| Retirement collector | Disposal fails or completion is lost | Allocation bytes, allocation identity, retirement ticket and completion destination | Confirmed disposal/reuse and one exact completion reconciliation |

A quarantined payload may be reclaimed while its anchor remains quarantined only when the anchor is independently live, late entry can be rejected without touching payload, and all payload-specific consumer/reader/side-effect obligations are closed. If that separation cannot be proven, retain the combined object.

## 6. Capacity and admission rules

Quarantine does not create permission to allocate emergency metadata after failure. The record and storage needed to retain an unresolved obligation must be reserved before callback registration, worker dispatch, device/MIDI activation, safe-point publication or disposal dispatch.

Use distinct symbolic dimensions where their lifetimes can coexist:

- `Q_anchor_d`: unresolved callback-anchor/fence obligations.
- `Q_payload_d`: unresolved payload/reader/consumer obligations.
- `Q_queue_d`: producer/consumer queue generations retained in quarantine.
- `Q_worker_d`: unresolved worker, child-side-effect and completion-writer obligations.
- `Q_disposal_d`: allocations awaiting confirmed disposal/reconciliation.

These are capacity labels, not approved numeric limits or necessarily separate physical pools. A quarantine state transition may reuse the already-reserved lifecycle record only when that record remains valid for the full quarantine lifetime; otherwise a separate record must have been reserved before the boundary. Do not double-count one physical record, but do not alias records whose lifetimes can overlap.

If the required normal or quarantine retention capacity is unavailable, reject/defer before crossing the external boundary. If a runtime failure occurs after admission, retain the already-reserved capacity and apply backpressure to new work. Never overwrite a live quarantine record, recycle its generation, or borrow the same headroom for a second domain.

No numeric `Q_*`, callback/worker maximum, byte budget, retry interval or maximum quarantine age is selected. Quarantine is a safety bound on reuse, not a liveness guarantee.

## 7. Shutdown and replacement behavior

- Shutdown first seals new root/child admission on a non-RT lifecycle owner, then closes each source/worker boundary and reconciles its obligations independently.
- A timeout during shutdown produces `ShutdownQuarantined` for the affected identity; it does not authorize forced free, callback-context destruction or claiming that the resource was retired.
- Independent domains may continue their own safe drain/disposal. One unresolved domain must not cause another domain's valid completion to be discarded or misattributed.
- Callback code and any externally reachable anchor must not be unloaded/freed while future entry remains possible. Process-level exit behavior when a platform fence is unavailable remains a Q-T01/Q-T17 lifecycle decision; this document does not choose a UI block, forced process exit or platform-specific workaround.
- A failed candidate preparation or admission leaves the prior runtime authoritative. A candidate that was published cannot be freed by cancellation; it follows the normal later safe-point retirement and quarantine path.
- DEC-025 save failure must not be reported as a complete successful document save. A failed/partial restore must preserve the prior runtime. DEC-042 Freeze failure remains safe and visible; this state machine does not choose the mixed-result global Freeze policy, and AC-AUD-028 remains owner-gated.

## 8. Status propagation contract

Keep cause and owner explicit; do not reduce every condition to a generic failure or success.

| Status | Meaning | Owner |
|---|---|---|
| `StopRequested` | Teardown requested; no closure claim | Source/domain owner |
| `RetirementPending` | Required fence/drain/disposal evidence is still outstanding | Domain owner / collector |
| `RetirementQuarantined` | Failure, timeout or OutcomeUnknown prevents safe progress; resources remain charged | Domain owner reports; coordinator retains accounting |
| `RecoveryPending` | Same identity is being reconciled using new evidence or an approved safe action | Domain owner |
| `Retired` | Exact disposal/reuse completed and completion consumed once | Retirement collector |
| `AdmissionRejected` | Required normal/quarantine capacity was unavailable before activation/publication | Resource coordinator |

These are proposed internal lifecycle statuses, not UI text, AU/VST3 return codes or approved public API values.

## 9. Planned deterministic fixtures

Design only; no new R1 acceptance IDs and no authorization to execute Phase 5.

| Fixture | Scenario | Required oracle | Requirement linkage |
|---|---|---|---|
| RES-QUAR-01 | Core Audio stop/unregister returns failure | Anchor and payload remain charged; no false fence or release | GS-ARC-006/007; GS-NFR-001/008 |
| RES-QUAR-02 | Stop returns OutcomeUnknown, then a late exact-generation result arrives | Timeout does not free; late evidence advances only the same identity | GS-ARC-006/007; GS-NFR-005/008 |
| RES-QUAR-03 | Callback remains in flight beyond deadline | Anchor remains live; payload follows only its independent safe predicate | GS-NFR-001/008 |
| RES-QUAR-04 | Property-listener queue drain times out after removal | Registration/anchor and queued-work records remain until no-later-enqueue plus exact queue drain | GS-ARC-006/007; GS-NFR-001/008 |
| RES-QUAR-05 | MIDI producer is fenced but audio consumer does not drain | Old queue generation, consumer records and bytes remain charged | GS-MID-001…008; GS-NFR-001/005 |
| RES-QUAR-06 | Decoder worker exits while AudioConverter fill/input callback remains active | Converter and supplied buffers are not disposed/freed | GS-SMG-001…006; GS-NFR-001/008 |
| RES-QUAR-07 | Worker publishes failure but a deferred child writer remains possible | Completion destination and child identity remain quarantined | GS-PRS-001…009; GS-NFR-005/008 |
| RES-QUAR-08 | Retirement disposal fails after all readers quiesce | Allocation bytes and retirement credit remain charged until confirmed disposal | GS-ARC-006/007; GS-NFR-001/008 |
| RES-QUAR-09 | Duplicate or contradictory late completion arrives after quarantine | Exact identity is reconciled once; stale/conflicting result cannot decrement a new generation | GS-NFR-005/008 |
| RES-QUAR-10 | Quarantine/retirement capacity is full before new registration or replacement | New activation/publication is rejected/deferred; old valid generation remains authoritative | GS-NFR-001/005/008 |
| RES-QUAR-11 | Exact fence and drain evidence arrives after timeout | Same quarantined identity may progress to disposal; no automatic reactivation or record reuse | GS-ARC-006/007; GS-MID-001…008; GS-NFR-005/008 |
| RES-QUAR-12 | Shutdown reaches deadline with one unresolved callback source and other domains drained | Unresolved anchor/context remains retained; no clean-retirement claim or unsafe unload | GS-PRS-001…009; GS-NFR-001/005/008 |

Shared oracle: record immutable identity, generation, owner, last confirmed evidence, outstanding obligation set and byte/non-byte charge at every transition. Assert no release on timeout/failure/unknown result; exact-generation late evidence only; no duplicate reconciliation; no capacity overwrite; independent anchor/payload/producer/consumer/reader/active-call/worker/disposal predicates; and no RT wait, join, drain, allocation, free, coordinator access or unbounded retry.

## 10. Traceability and decision effect

| Existing contract | Refinement | Planned evidence |
|---|---|---|
| IF-05 / GS-SMG-001…006 | Active conversion-call and supplied-buffer failure remain quarantined until exact closure | RES-QUAR-06 |
| IF-07 / GS-ARC-006/007 | Stop/fence/callback timeout cannot release IOProc anchor or render payload | RES-QUAR-01…03 |
| IF-09 / GS-MID-001…008 | Producer fence does not imply consumer drain; MIDI queue remains charged | RES-QUAR-05 |
| IF-03/06/11 / GS-PRS-001…009 | Worker/child/completion uncertainty retains exact attempt and destination | RES-QUAR-07/09 |
| Resource Coordinator / GS-NFR-001/005/008 | Quarantine retention is reserved and bounded; saturation rejects before activation | RES-QUAR-08…10 |
| Shutdown / DEC-025/042 | No false save/restore/Freeze success or forced release on shutdown timeout | RES-QUAR-11/12 |

RES-QUAR-01…12 are planned design fixtures only. They add no formal acceptance IDs, executed tests or readiness-gate closure. The 124/124 R1 acceptance/release-gate traceability baseline is unchanged.

**Decision consistency:** DEC-025 and DEC-042 remain authoritative. DEC-043 keeps Standalone as the only active workstream; no AU/VST3 host callback, error-code or persistence behavior is selected. AC-AUD-028 remains owner-gated. Q-T01/Q-T03/Q-T16/Q-T17 and all relevant worker/callback/reader/quarantine maxima remain OPEN. Documentary readiness remains 7/66. This proposal closes no readiness gate.

## 11. Explicit non-decisions and scope guardrails

No API, executor, thread pool, synchronization primitive, callback-entry algorithm, queue topology, retry strategy, timeout, quarantine-age policy, UI behavior, process-exit policy, numeric capacity, allocator, memory budget, AU/VST3 host error mapping or product behavior is selected.

No source code, DSP, Plugin Shell, UI, AU/VST3 host implementation/prototype, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or merge is authorized or performed by this document.


## 12. Aggregate shutdown disposition and status-vector propagation — 2026-11-29

The application-level dependency graph is [PHASE3_STANDALONE_SHUTDOWN_DEPENDENCY_GRAPH_AND_STATUS_PROPAGATION.md](PHASE3_STANDALONE_SHUTDOWN_DEPENDENCY_GRAPH_AND_STATUS_PROPAGATION.md). This state machine remains authoritative for each quarantined identity; the graph only aggregates those obligations.

- A shutdown attempt has its own immutable identity and references exact document/runtime/device/MIDI/root generations. A late result advances only the same identity.
- Overall shutdown disposition is derived from a vector of owner-reported states. One quarantined domain prevents clean shutdown, but it does not roll back or double-reconcile independent domains that have safely completed.
- Ordinary admission may be sealed while already-reserved close-scope work continues. Such work is limited to required finalization/save/retirement and cannot create arbitrary new user work or unbounded child operations.
- A final recording watermark, pending Freeze outcome, persistence result, callback/worker fences, reader leases, disposal and coordinator root-close eligibility remain separate predicates.
- Save failure or OutcomeUnknown remains a persistence failure/pending condition; callback/worker quarantine does not authorize implicit Discard. AC-AUD-028 remains unresolved for mixed global-Freeze preparation.
- `CleanShutdownEligible` is never emitted while any applicable external-entry, in-flight-use, worker-writer, consumer, reader, persistence, disposal or ledger obligation remains pending/quarantined.
- If an external anchor may still be entered, preserve it and its charge. This document does not select process termination, code unload, UI blocking or a forced-free workaround.

No new retry, timeout, process-exit, UI or product policy is selected. RES-SHUT-01…18 are planned only in the Phase 5 backlog.
