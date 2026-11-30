# Phase 3 Standalone Executor and Callback Quiescence Evidence Gate

**Version:** 0.1 — API-evidence and lifecycle-fence audit (2026-11-29)  
**Status:** Conditional architecture/evidence contract; no executor, device/MIDI API, synchronization primitive, worker count or numeric capacity is approved.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 host callbacks, plugin workers and host-specific lifecycle research remain deferred.  
**Authority:** DEC-020/025/028/039/040/042/043; GS-ARC-006/007; GS-MID-001…008; GS-PRS-001…009; GS-SMG-001…021; GS-NFR-001/005/008; IF-01/03/05/06/07/09/11.  
**Related contracts:** Worker Boundary Inventory and Fence Evidence Matrix; Replay Namespace Capacity and Worker Termination Proof; Threading and Ownership; Resource Coordinator; Standalone Device/App Lifecycle; Standalone MIDI Lifecycle; Standalone Audio Rate/Decode/Resource Admission.

## 1. Purpose and conclusion

The existing worker and callback inventories correctly distinguish execution termination, completion-writer fencing, source-reader quiescence, callback-producer quiescence and audio-consumer quiescence. The remaining gap is evidence sufficiency: which public API statements actually prove each barrier, and which operations merely request stop, unregister a source or destroy a handle.

This audit records public API semantics as evidence, not as an API selection. It does not select Foundation OperationQueue, Core Audio HAL, Audio Queue, Core MIDI, AudioToolbox, JUCE or another framework.

**Conclusion:** the currently reviewed public references establish useful lifecycle facts but do not, by themselves, establish a universal in-flight callback drain for the Core Audio IOProc, Core MIDI receive block, Core Audio property-listener block or AudioConverter input callback. The architecture must therefore retain callback context, queue storage, converter state and generation-owned memory until an exact API guarantee or a separately reviewed adapter fence proves that no old invocation can still access it.

Cancellation, stop request, disconnect, unregister, dispose, generation invalidation, queue emptiness and a visible terminal result are not interchangeable with quiescence.

## 2. Independent barriers and evidence classes

The following barriers remain independent unless the exact selected API contract proves a stronger combined guarantee:

| Barrier | Required fact | Does not prove it |
|---|---|---|
| Admission closure | No new task, callback registration or reader lease can be admitted into the retiring generation | UI state change; generation increment alone |
| Execution termination | An accepted worker attempt can no longer execute code | Cancellation request; timeout; queue snapshot |
| Side-effect closure | The attempt can no longer mutate external state, publish a candidate or enqueue untracked child work | Worker function returning before detached work completes |
| Completion-writer fence | No old writer/continuation can touch the reserved completion destination | Result visible; result consumed; producer silence |
| Callback-entry closure | The source cannot begin another invocation against the retiring callback context | Disconnect/unregister request unless its exact semantics prove this |
| Callback quiescence | Every invocation that entered before entry closure has returned | No new events observed; endpoint marked disconnected |
| Audio-consumer quiescence | The audio/render consumer no longer reads the retiring queue/configuration/generation | Producer callback quiescence |
| Source-reader quiescence | Every independent source lease/read has ended | Serializer/decoder task result alone |
| Result reconciliation | The coordinator consumed and applied one authoritative terminal outcome | Worker termination alone |
| Retry closure | No producer can replay an operation against reclaimed replay storage | Completion consumption alone |

### 2.1 Evidence sufficiency classes

- **E-A — explicit synchronous drain:** the API contract explicitly states that the operation returns only after all relevant in-flight invocations/accepted work have completed, and defines the exact scope.
- **E-B — stop/unregister semantics:** the API documents that a source is stopped, disconnected or unregistered, but does not state that in-flight invocations have returned.
- **E-C — destruction/ownership semantics:** the API documents destruction or retention of a registration, block, queue or object, but not callback quiescence.
- **E-D — cooperative cancellation/executor semantics:** the API documents a cancellation request, operation state or queue barrier, but task code or nested work may still need to cooperate.
- **E-0 — no sufficient public evidence located:** the reviewed reference does not establish the required barrier.

Only E-A can directly support a callback-quiescence claim, and only for the exact API, object, callback scope and platform version covered by that guarantee. E-B/E-C/E-D require an additional proven fence. Even E-A still requires target-version verification and planned lifecycle tests before a readiness gate can close.

## 3. Public API evidence register

### 3.1 Foundation OperationQueue — cancellation is cooperative

Apple documents that cancelAllOperations sends cancel requests to queued and executing operations. It does not automatically stop an operation that is already executing; the operation must check cancellation and finish. Queued operations may still be attempted so they can transition to the cancelled/finished state, and completion blocks still get an opportunity to execute before removal. waitUntilAllOperationsAreFinished blocks the calling thread until queued and executing operations finish. addBarrierBlock runs after previously enqueued operations finish and prevents later operations from starting until the barrier completes.

**Evidence classification:** E-D for cancellation; an off-RT drain can be a candidate execution fence only after admission is sealed, the exact queue scope is known, all accepted operations are represented, and nested/deferred work is included. A barrier does not close admission from unrelated producers by itself. A parent operation that schedules detached work must retain a child obligation until that work is also terminal and fenced.

**Architectural consequence:** cancellation is advisory, not termination. A drain/wait may never run on audio, MIDI or device callback threads. The application lifecycle coordinator should expose asynchronous shutdown progress; a stalled or unproven operation keeps its job/completion/byte charges and prevents disposal.

### 3.2 Core Audio device IOProc — stop and destroy are not documented here as an in-flight drain

The reviewed AudioDeviceStop reference says it stops IO for the specified AudioDeviceIOProcID. AudioDeviceDestroyIOProcID says it destroys the IOProcID. The AudioDeviceCreateIOProcIDWithBlock reference says the supplied dispatch queue is retained until the matching destroy call and that IOBlocks are dispatched synchronously.

The reviewed pages do **not** state that AudioDeviceStop or AudioDeviceDestroyIOProcID returns only after every already-entered IOProc callback has returned. The “dispatched synchronously” statement describes dispatch behavior; it is not, by itself, a documented destroy-time in-flight drain.

**Evidence classification:** E-B for stop; E-C for destroy/retained block and queue ownership; E-0 for the specific return-time callback-quiescence guarantee.

**Architectural consequence:** keep the old IOProc callback context, render configuration, scratch, queue set and device-facing storage alive until a separate exact fence proves both callback-entry closure and return of every in-flight invocation. Do not infer this from a successful stop status, destroy status, silent output or a new configuration becoming active.

### 3.3 Core MIDI receive block — high-priority callback thread and connection disposal

MIDIInputPortCreateWithProtocol documents that Core MIDI invokes the receive block on a separate high-priority thread. MIDIPortDisconnectSource documents closing a previously established source-to-input connection. MIDIPortDispose documents disposing of a MIDI port.

The reviewed references do **not** state that disconnect or port disposal waits for a receive block that has already entered to return. The callback's high-priority execution context also does not prove that callbacks for an endpoint are serialized or that two independent endpoints cannot invoke concurrently.

**Evidence classification:** E-0 for callback serialization and in-flight drain; E-B for disconnect; E-C for port disposal and callback registration ownership.

**Architectural consequence:** endpoint generation invalidation rejects stale events logically, but it does not make the old callback context or queue storage safe to free. Preserve the old callback/refCon and queue-set generation until producer callback quiescence is proven and the audio consumer has drained or rejected all old-generation records. Producer-stream count and callback concurrency remain separate, open capacity dimensions.

### 3.4 Core Audio property-listener removal

AudioObjectRemovePropertyListenerBlock documents unregistering the listener from receiving notifications for the specified object/property/dispatch queue. The reviewed reference does not state that the call drains a listener block already enqueued or executing on the dispatch queue.

**Evidence classification:** E-B for unregister; E-0 for in-flight block drain.

**Architectural consequence:** retain listener context and any referenced device/application state until the selected listener API plus its queue-ordering protocol proves no callback is executing or can still begin. A queue barrier is useful only after the API proves that no later callback can be enqueued and the barrier covers the exact queue and listener generation.

### 3.5 AudioToolbox AudioConverter — disposal is not an active-call join

AudioConverterDispose documents disposal of an audio converter object. AudioConverterComplexInputDataProc documents that the converter may invoke its input callback repeatedly and that supplied input buffers must not be freed or altered until the converter invokes the callback again.

The reviewed disposal reference does not promise to wait for an active AudioConverterFillComplexBuffer call or its input callback to finish.

**Evidence classification:** E-C for object disposal; E-0 for active-call/callback drain.

**Architectural consequence:** serialize converter use and disposal under one explicit attempt/lifecycle owner. Do not dispose converter state, callback context or supplied input buffers while a fill/conversion call or callback may still access them. A decoder worker's termination and the converter's active-call closure must both be established before disposal and byte release.

## 4. Generic close-and-drain protocol

This protocol is normative as a required ordering, not as an implementation primitive:

1. **Seal admission:** atomically close the generation to new tasks, callback registrations, producer streams and reader leases. Every accepted item must already own its bounded record and destination.
2. **Stop new source activity:** request device stop, MIDI disconnect, listener removal or executor cancellation on a non-RT lifecycle path. Record the exact API result; failure leaves the generation active or quarantined.
3. **Close callback entry:** obtain an API-proven no-new-entry barrier or a reviewed adapter protocol. A generation check inside a callback is not enough if the callback must dereference a context that may already have been freed.
4. **Drain accepted execution:** allow cooperative tasks to observe cancellation and reach terminal state; include nested tasks, completion blocks and deferred continuations in the same root/child accounting.
5. **Prove in-flight quiescence:** establish that every callback/worker invocation that entered before closure has returned and can no longer touch its context, source buffers or completion destination.
6. **Drain the consumer:** independently prove the audio/render consumer no longer reads the retiring queue or generation. Producer quiescence does not imply consumer quiescence.
7. **Reconcile outcomes:** consume each authoritative terminal result exactly once; preserve OutcomeUnknown and stale-generation rejection rules.
8. **Close readers and side effects:** release source leases only after all readers stop; ensure no filesystem, converter, decoder or nested operation can still mutate or read retired state.
9. **Transfer or dispose:** transfer surviving allocation/disposal identities to a bounded persistent owner, or dispose on a non-RT owner after all required fences.
10. **Release capacity:** release job, execution, callback, queue, reader, completion and byte charges only after the corresponding proof is recorded.

A failed stop, unknown result, missing fence, active reader or un-drained consumer keeps the affected records and bytes charged. The non-RT coordinator rejects/defer new work and surfaces an error; no callback waits, joins, drains or allocates fallback storage.

### 4.1 Callback-entry race warning

A simple in-flight counter is not automatically a safe reclamation protocol. If teardown observes zero and frees the context while a new callback can still enter and increment the counter, the callback may dereference freed memory before it can validate its generation. Any counter/epoch/hazard/registration scheme must prove, as one protocol, that (a) no new invocation can enter the retiring context after the final fence, and (b) all invocations that entered earlier have exited. No specific atomic layout, lock-free algorithm or platform primitive is selected here.

## 5. Capacity and ownership consequences

The existing capacity vector remains authoritative; this audit does not collapse independent dimensions:

- **J_d:** accepted job records through safe job closure.
- **X_d:** simultaneously executing worker attempts.
- **Cw_d:** completion destinations until writer fencing and result reconciliation.
- **Producer-stream / callback-registration maxima:** independently registered callback sources.
- **In-flight callback maximum:** simultaneous invocations that may still access one callback generation.
- **Queue-set capacity:** event slots, control metadata and old/candidate/retiring generations that coexist.
- **L_d / reader records:** independent source leases and readers.
- **Audio-consumer drain state:** queued/visible records that remain readable after producer closure.
- **Persistent disposal records:** obligations that outlive the root transaction.

A worker maximum does not bound callback producers. A producer-stream maximum does not bound simultaneous callback invocations unless the API proves serialization. Callback quiescence does not prove audio-consumer drain. No numeric value is inferred from four layers, four Global Freeze participants or five recording targets.

All new maxima remain OPEN. They must be sourced from approved product limits, selected API guarantees, bounded implementation configuration and authorized measurement—not guessed from thread-pool defaults or observed typical behavior.

## 6. Domain-specific application

| Domain | Stop/close action | Required additional proof before reclaim |
|---|---|---|
| Sample decode / AudioConverter | Seal decode root; request cooperative cancellation; stop new fill calls | Worker terminal state, active converter call/callback closure, source reader release, result reconciliation, decoder workspace disposal |
| Project restore / migration | Seal root and all child dispatch; reject stale project generation | Every child terminal/fenced, candidate readers closed, candidate disposal or publication outcome reconciled |
| Save / autosave / export | Seal snapshot generation; stop new serializer/copy work | Every source lease closed, staging writer closed, file commit/result reconciled; cancellation is not save success |
| Recording / Freeze copy | Stop or snapshot writer at the defined watermark; close copy readers independently | Writer/reader quiescence, committed-frame boundary, copy completion, immutable snapshot ownership and disposal |
| Device reconfiguration | Stop old IOProc and destroy registration only under selected API protocol | No new callback entry, every old callback returned, audio consumer relinquished old generation |
| MIDI reconnect | Disconnect old source and close old port generation | No old receive callback in flight, old queue consumer drained, stale events rejected, callback context safe to reclaim |
| Device/property listeners | Remove listener registration | No listener invocation executing or queued against retired context |
| Retirement collector | Seal new retire work for the generation; drain accepted disposal jobs | Every nested cleanup represented and terminal; disposal completion consumed; no callback/reader references remain |
| Application shutdown | Seal all roots and registrations; orchestrate device/MIDI stop and worker drain | Save/recovery outcome known, callback/reader/consumer quiescence proven, all live resources disposed or transferred |

## 7. Planned validation fixtures — not executed

These fixtures are design-only. They are not formal AC IDs and do not authorize Phase 5 execution.

| Fixture | Scenario | Required observable/assertion | Requirement linkage |
|---|---|---|---|
| RES-QUIESCE-01 | Executor admission closes while submitters race | No task is accepted after the close linearization point; every accepted task has a reserved identity/destination | GS-NFR-001/005/008 |
| RES-QUIESCE-02 | Queued operation is cancelled before execution | Cancellation does not release its job/completion records until the executor reports a terminal state | GS-NFR-001/005/008 |
| RES-QUIESCE-03 | Running operation receives cancellation | Storage remains charged until cooperative execution and side effects actually terminate | GS-NFR-001/005/008 |
| RES-QUIESCE-04 | Completion block runs after cancellation | Completion destination remains valid through final callback delivery and coordinator consumption | GS-NFR-005/008 |
| RES-QUIESCE-05 | Drain barrier races a new submitter | Admission sealing prevents work from bypassing the barrier or entering the retiring epoch | GS-NFR-005/008 |
| RES-QUIESCE-06 | Parent worker schedules nested/deferred work | Parent/root cannot close until child work is represented, fenced and reconciled | GS-PRS-001…009; GS-SMG-001…021 |
| RES-QUIESCE-07 | Callback starts while generation invalidation occurs | Context remains valid until entry is closed and all pre-close invocations return; generation rejection alone is insufficient | GS-NFR-001/008 |
| RES-QUIESCE-08 | AudioDeviceStop succeeds while an IOProc is held in a controlled test harness | Old render/configuration memory is not reclaimed until exact callback-quiescence evidence is established | GS-ARC-006/007; GS-NFR-001/008 |
| RES-QUIESCE-09 | IOProc registration is destroyed with an invocation in flight | Destroy status alone cannot authorize callback-context reclamation absent a documented drain guarantee | GS-ARC-006/007; GS-NFR-001/008 |
| RES-QUIESCE-10 | MIDIPortDisconnectSource races a receive block | Old refCon and queue set remain valid until producer callback quiescence and audio-consumer drain | GS-MID-001…008; GS-NFR-001/008 |
| RES-QUIESCE-11 | MIDIPortDispose occurs after disconnect | Port disposal is not treated as proof that a previously entered receive block has returned | GS-MID-001…008 |
| RES-QUIESCE-12 | Property-listener removal races queued listener work | Listener context remains valid until the exact dispatch queue/listener generation is drained | GS-ARC-006/007; GS-NFR-001/008 |
| RES-QUIESCE-13 | AudioConverterDispose races an active fill/input callback | Disposal is rejected/deferred until active conversion and callback use have ended | GS-SMG-001…006; GS-NFR-001/008 |
| RES-QUIESCE-14 | Producer becomes quiescent while audio consumer still has old records | Queue storage remains charged until consumer retirement/drain is also proven | GS-MID-001…008; GS-NFR-001/005/008 |
| RES-QUIESCE-15 | Shutdown stop/drain returns failure or OutcomeUnknown | Old contexts and bytes remain quarantined; no false close/save success or early release | GS-PRS-001…009; GS-NFR-001/005/008 |

No fixture was executed. No callback was deliberately blocked in production code. No benchmark, hardware test, process-memory measurement or Phase 5 run was performed.

## 8. Readiness, decisions and open evidence

This audit strengthens SG-01 (application shutdown), SG-02 (device callback lifecycle), SG-04 (decoder lifecycle), SG-05 (retirement and resource admission), SG-06 (MIDI producer lifecycle) and SG-11 (testability/evidence). It closes none of them.

Still OPEN:
- Q-T01/Q-T03 framework, executor and supported macOS target.
- Q-T16 AudioToolbox format/workspace and active-call lifecycle evidence.
- Q-T17 exact device API, stop/reconfigure behavior and callback-quiescence evidence.
- Core MIDI receive callback serialization, disconnect/dispose in-flight semantics and producer/in-flight maxima.
- Property-listener callback queue/drain semantics.
- Worker executor close/drain, nested-task and completion-delivery semantics.
- J_d, X_d, Cw_d, producer-stream, callback-registration, in-flight callback, reader and queue-set maxima.
- AC-AUD-028 mixed-result Global Freeze preparation remains an owner decision; this audit does not select all-or-nothing or successful-subset publication.
- Multiple-open-document policy remains owner-gated.

DEC-025/028/039/040/042/043 and the approved R1 behavior are preserved. DEC-043 still makes Standalone the only active workstream; AU/VST3 host research/implementation remains deferred. The documentary readiness snapshot remains 7/66 and R1 acceptance/release-gate traceability remains 124/124; neither number is increased by planned fixtures or API research.

## 9. Public reference register

The following official Apple references were reviewed on 2026-11-29. The observations above are limited to the behavior stated on these pages; absence of a drain statement is recorded as an evidence gap, not as proof that the API can never provide one through another documented contract.

1. [OperationQueue.cancelAllOperations()](https://developer.apple.com/documentation/foundation/operationqueue/cancelalloperations()) — cancellation behavior and completion-block opportunity.
2. [OperationQueue.waitUntilAllOperationsAreFinished()](https://developer.apple.com/documentation/foundation/operationqueue/waituntilalloperationsarefinished()) — caller-blocking drain method.
3. [OperationQueue.addBarrierBlock(_:)](https://developer.apple.com/documentation/foundation/operationqueue/addbarrierblock(_:)) — barrier ordering for previously enqueued operations.
4. [AudioDeviceStop(_:_:)](https://developer.apple.com/documentation/coreaudio/audiodevicestop(_:_:)) — stop operation for a device IOProc.
5. [AudioDeviceDestroyIOProcID(_:_:)](https://developer.apple.com/documentation/coreaudio/audiodevicedestroyioprocid(_:_:)) — IOProc registration destruction.
6. [AudioDeviceCreateIOProcIDWithBlock(_:_:_:_:)](https://developer.apple.com/documentation/coreaudio/audiodevicecreateioprocidwithblock(_:_:_:_:)) — callback dispatch and retained queue/block ownership.
7. [MIDIInputPortCreateWithProtocol(_:_:_:_:_:)](https://developer.apple.com/documentation/coremidi/midiinputportcreatewithprotocol(_:_:_:_:_:)) — receive block runs on a separate high-priority Core MIDI thread.
8. [MIDIPortDisconnectSource(_:_:)](https://developer.apple.com/documentation/coremidi/midiportdisconnectsource(_:_:)) — closes a source-to-input connection.
9. [MIDIPortDispose(_:)](https://developer.apple.com/documentation/coremidi/midiportdispose(_:)) — disposes a MIDI port.
10. [AudioObjectRemovePropertyListenerBlock(_:_:_:_:)](https://developer.apple.com/documentation/coreaudio/audioobjectremovepropertylistenerblock(_:_:_:_:)) — unregisters a property listener.
11. [AudioConverterDispose(_:)](https://developer.apple.com/documentation/audiotoolbox/audioconverterdispose(_:)) — disposes an audio converter.
12. [AudioConverterComplexInputDataProc](https://developer.apple.com/documentation/audiotoolbox/audioconvertercomplexinputdataproc) — converter input-callback and buffer-lifetime behavior.

No framework, executor, callback API, queue primitive, synchronization algorithm, timeout, numeric maximum, implementation or product decision is selected by this document.
## 10. Callback-context reclamation protocol crosswalk — 2026-11-29

The normative lifecycle and deterministic oracle are maintained in [PHASE3_CALLBACK_CONTEXT_RECLAMATION_PROTOCOL_AND_TEST_ORACLE.md](PHASE3_CALLBACK_CONTEXT_RECLAMATION_PROTOCOL_AND_TEST_ORACLE.md).

- Separate the stable externally registered Dispatch Anchor from the Payload Context that an admitted callback may dereference. If this separation cannot be guaranteed by the eventual representation, retain the combined object until the full external dispatch fence.
- Require a linearizable acquire-versus-seal result. A callback that wins admission is counted until its final payload access; one that loses must reject before payload dereference. A pre-seal zero count is not stable.
- Anchor reclamation requires both exact ExternalNoFutureEntry evidence and return of every invocation that could have reached the anchor. Payload reclamation separately requires sealed admission, admitted-use drain, consumer drain, reader quiescence and deferred-side-effect closure.
- A platform stop/unregister return is not upgraded into a universal fence. Missing/failed/unknown external evidence retains the anchor and its charge.
- Added RES-CTX-01…14 as planned fixtures only. They cover entry/seal races, late callbacks, independent anchor/payload drains, consumer/producer skew, child work, stale generations, saturation and OutcomeUnknown.

This crosswalk selects no callback API, synchronization primitive, object layout, per-domain fallback or numeric capacity. DEC-025/028/039/040/042/043 and AC-AUD-028 remain unchanged; no readiness gate closes.


## 11. Per-domain callback seal matrix crosswalk — 2026-11-29

The [Per-Domain Callback Admission and Seal Boundary Matrix](PHASE3_PER_DOMAIN_CALLBACK_ADMISSION_AND_SEAL_BOUNDARY_MATRIX.md) refines the generic evidence classes for IOProc, property-listener, MIDI receive and AudioConverter input callbacks.

- IOProc: stop is E-B; destroy/retained ownership is E-C; the reviewed references provide no E-A in-flight return guarantee.
- Property listener: removal is E-B; queued/executing block drain is E-0 unless an exact no-later-enqueue plus queue-drain chain is separately proven.
- Core MIDI: disconnect is E-B; port disposal is E-C; callback serialization and in-flight drain remain E-0 in the reviewed references.
- AudioConverter: disposal is E-C; active fill/conversion and input-callback closure remain E-0 in the reviewed disposal reference.
- The matrix adds RES-DOMAIN-01…12 as planned fixtures and keeps source stop, external no-future-entry, in-flight return, consumer drain, reader quiescence and active-call closure distinct.

No new API guarantee is inferred. Q-T01/Q-T03/Q-T16/Q-T17, all callback and queue maxima, and domain-specific fallback policies remain open. No readiness gate closes.


## 12. External API source authority and revision limits — 2026-11-30

Normative source map: [Evidence Artifact Source, Authority & Revision Crosswalk](PHASE3_EVIDENCE_ARTIFACT_SOURCE_AUTHORITY_AND_REVISION_CROSSWALK.md) §5.

- The current Apple pages for AudioDeviceStop, AudioDeviceDestroyIOProcID, MIDIInputPortCreateWithProtocol, MIDIPortDisconnectSource, MIDIPortDispose, AudioObjectRemovePropertyListenerBlock, AudioConverterDispose and AudioConverterComplexInputDataProc were rechecked on 2026-11-30.
- Their documented semantics remain limited to stop/destroy, receive-thread description, connection close, port disposal, listener unregister, converter disposal and input-buffer lifetime respectively. No page reviewed here explicitly supplies a universal in-flight callback-return fence for the relevant Standalone callback contexts.
- OperationQueue cancellation remains cooperative. A barrier/wait covers only the selected queue's represented operations; unrelated producers and detached child work require separate admission/ownership accounting. A wait is off-real-time only.
- Apple web pages are mutable and do not pin a target SDK by themselves. Future platform closure requires the selected macOS/SDK version, exact headers/interface, archived source snapshot/hash and target-specific lifecycle evidence.

No E-A guarantee, API selection, executor, queue primitive, synchronization algorithm or numeric maximum is added. Q-T01/Q-T03/Q-T16/Q-T17 and callback/producer/worker maxima remain open. No readiness gate closes.
