# Phase 3 — Per-Domain Callback Admission and Seal Boundary Matrix

**Date:** 2026-11-29  
**Status:** Standalone architecture/evidence proposal and planned test design only. No API, callback primitive, queue, executor, fallback behavior, numeric capacity or implementation is approved. No test has been executed.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 host callbacks and host-specific lifecycle work remain deferred until the owner-approved Standalone readiness gate.  
**Authority:** DEC-020/025/028/039/040/042/043; GS-ARC-006/007; GS-MID-001…008; GS-SMG-001…021; GS-PRS-001…009; GS-NFR-001/005/008; IF-03/05/06/07/09/11.

## 1. Purpose

The generic Callback Context Reclamation Protocol defines the lifetime proof for a Dispatch Anchor and Payload Context. The Executor and Callback Quiescence Evidence Gate classifies the currently reviewed public API statements. This matrix applies those contracts separately to four Standalone callback boundaries whose source, queue, active-call and consumer semantics differ:

1. Core Audio device IOProc / render callback.
2. Core Audio property-listener block.
3. Core MIDI receive block.
4. AudioToolbox AudioConverter input callback within an active conversion call.

A stop, unregister, disconnect or dispose result is recorded only for the fact the public API documents. It is not promoted to an in-flight drain, an external no-future-entry fence, a reader release or an audio-consumer drain unless the exact selected API contract proves that stronger fact.

## 2. Normative terms

| Term | Required meaning |
|---|---|
| **SourceStopRequested** | Non-RT owner requested stop, disconnect, unregister or disposal. Intent only. |
| **ExternalNoFutureEntry** | Exact source/registration contract proves no new invocation can begin against the retiring Dispatch Anchor. |
| **AnchorInvocationDrain** | Every invocation that could already have reached the anchor has returned; zero is stable only after ExternalNoFutureEntry. |
| **PayloadAdmissionSealed** | No new callback can successfully obtain a generation-bound permit to dereference the Payload Context. |
| **AdmittedPayloadUseDrain** | Every invocation admitted before the seal has completed its final payload access and released its permit. |
| **ConsumerDrain** | Independent downstream consumer no longer owns queue records or generation references produced by the callback. |
| **ReaderQuiescence** | Every independent reader of source buffers/pages/context has released its own generation-bound lease. |
| **ActiveCallClosure** | The enclosing platform/library call that may invoke a callback has returned and cannot re-enter that callback for that attempt. |
| **RetirementCompletion** | Non-RT disposal completed and the exact completion was consumed/reconciled once. |

These are independent evidence dimensions. A stop request, disconnected flag, generation increment, empty queue, timeout or pre-seal zero counter cannot substitute for them.

## 3. Domain evidence matrix

Evidence classes are defined in PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md: E-A explicit synchronous drain; E-B stop/unregister; E-C destruction/ownership; E-D cooperative executor/cancellation; E-0 no sufficient public evidence located.

| Domain | Callback entry / owner | Documented stop or unregister fact | Current evidence class | Missing proof before payload reclamation | Additional proof before anchor reclamation |
|---|---|---|---|---|---|
| Core Audio IOProc | Device IOProc invokes render callback; device coordinator owns registration lifecycle; audio engine owns render payload | AudioDeviceStop stops IO for the specified IOProc. AudioDeviceDestroyIOProcID destroys the registration. The reviewed block API documents dispatch and retained queue/block ownership until matching destruction. | Stop: E-B. Destroy/ownership: E-C. Return-time in-flight drain: E-0 in reviewed references. | Linearizable payload-admission seal; all admitted callback uses returned; old render/audio consumer drained; source readers and deferred work closed. | Exact no-future-entry guarantee for that IOProc generation plus return of every invocation that could already have reached the anchor. Stop/destroy status alone is not enough. |
| Core Audio property listener | Property notification invokes a block on the registered dispatch queue; device/application coordinator owns listener registration | AudioObjectRemovePropertyListenerBlock unregisters the listener for the specified object/property/queue. The reviewed reference does not establish a drain of blocks already queued or executing. | Unregister: E-B. Queued/in-flight block drain: E-0. | Listener payload admission sealed; every admitted block returned; referenced device/application state readers released; queued notification work reconciled. | Proof that removal prevents later enqueue for the exact registration, followed by a queue-scoped drain covering every previously enqueued/in-flight block; absent either fact, retain anchor. |
| Core MIDI receive block | Core MIDI invokes receive block on its documented high-priority thread; MIDI device service owns endpoint generation; ingress adapter owns producer queue generation | MIDIPortDisconnectSource closes the source-to-input connection. MIDIPortDispose disposes the port. The reviewed references do not establish receive-block drain or callback serialization. | Disconnect: E-B. Port disposal: E-C. Callback serialization/in-flight drain: E-0. | Callback admission sealed; every in-flight producer callback returned; producer-side event publication closed; then audio consumer independently drains/rejects old-generation queue records and readers release. | Exact no-future-entry evidence for the old receive-block registration plus return of all invocations that could reach its anchor. Endpoint generation invalidation alone is insufficient. |
| AudioConverter input callback | AudioConverter may invoke its input data proc during an active conversion/fill call; decoder attempt owns converter, input callback context and supplied buffers | AudioConverterDispose disposes the converter. The input-proc contract describes repeated callback use and supplied-buffer lifetime; the reviewed dispose reference does not promise to join an active conversion/fill call. | Dispose/ownership: E-C. Active-call/input-callback drain: E-0. | Serialize conversion and disposal under one lifecycle owner; establish active conversion call return, no further input callback for that attempt, callback-use drain and source-buffer reader release before disposal/free. | If callback context is externally retained or independently registered, prove no future invocation and all prior invocations returned. Otherwise keep context inseparable from converter/input-buffer lifetime until ActiveCallClosure. |

### 3.1 Core Audio IOProc boundary

- Treat AudioDeviceStop as a stop request/result for the specified IOProc, not as proof that a callback already executing has returned.
- Treat AudioDeviceDestroyIOProcID as registration destruction/ownership transition, not as an assumed join.
- The supplied dispatch queue/block retention statement is a lifetime fact; it does not establish that destruction waits for every invocation.
- Reserve candidate generation, old-generation retirement ticket, anchor/fence record, queue/scratch storage and completion destination before publication/reconfiguration.
- The old render payload remains charged until payload-use drain, audio-consumer drain and applicable source-reader releases. The anchor remains charged until exact external no-future-entry plus anchor invocation drain.
- The exact point at which payload admission may be sealed relative to Stop is OPEN. Early sealing is allowed only if a bounded, approved callback fallback exists; otherwise preserve normal callback access until the selected API's stop boundary permits sealing.

### 3.2 Core Audio property-listener boundary

- Listener removal and dispatch-queue drain are two distinct operations in the evidence model.
- A queue barrier/drain is a candidate only if the selected API contract proves that no new callback can be enqueued after removal returns and the barrier covers the exact queue and registration generation.
- Do not infer this chain from the existence of a dispatch queue, successful removal status or queue emptiness sampled before removal.
- If listener callbacks can be delivered on a concurrent queue, the eventual adapter must prove that its drain covers all already-enqueued invocations; no serial-queue assumption is made here.
- Listener callback payload may reference device IDs, stream formats or application state. Those references need their own generation/reader ownership and cannot be freed merely because the listener block returned.

### 3.3 Core MIDI receive boundary

- Endpoint disconnect, port disposal, callback-entry closure and producer callback return are separate facts.
- The documented high-priority callback thread does not prove one callback at a time per endpoint, nor one callback producer across multiple endpoints.
- Until an API/version or reviewed adapter proves serialization, preserve a separately bounded in-flight callback maximum distinct from endpoint count and producer-stream count.
- The receive-block context/refCon and producer queue generation remain charged through producer callback quiescence. The audio consumer then independently drains or rejects all old-generation records before queue storage is reclaimed.
- The callback may not join a consumer, allocate a replacement queue, mutate the global ledger or perform queue-set retirement.

### 3.4 AudioConverter input-callback boundary

- An input data proc is nested within a conversion/fill attempt; its lifetime is not equivalent to the decoder worker's outer task identity.
- Supplied input buffers remain valid until the converter's documented next callback/use boundary; the adapter must model the exact buffer ownership/consumption protocol and must not free or mutate storage early.
- Converter use and disposal require one explicit lifecycle authority. Disposal is non-RT and cannot race an active fill/conversion call or callback.
- Minimum closure chain: stop admitting new decode attempts → close/cancel the exact attempt → establish that the active conversion call returned → establish no further input callback can occur for that attempt → drain callback/source-buffer readers → dispose converter and buffers on the non-RT owner → consume completion.
- A worker result alone is insufficient if conversion work was detached or if the worker can return while a library call/callback still owns the buffers. Detached work must be a separately bounded child obligation.

## 4. Per-domain seal policy

All fields remain OPEN until the API/framework/macOS target is selected and reviewed.

| Domain | Seal-before-stop allowed only if… | Otherwise seal boundary | Post-seal callback behavior | External fence evidence required |
|---|---|---|---|---|
| IOProc | A bounded RT-safe fallback is approved and the anchor remains valid for late entry | After the selected stop/registration transition at the first point normal payload access is no longer required | Domain-approved bounded rejection/silence behavior; not selected here | API-proven no future IOProc entry, then anchor invocation drain |
| Property listener | Late notification can be rejected through a live anchor without reading retired device/app payload | After listener-removal semantics and queue-delivery ordering are established | Bounded stale-notification rejection; not selected here | No later enqueue for this registration plus exact queue drain |
| MIDI receive | A bounded event-drop/reject policy is approved and consistent with DEC-016/021/034/039 | After disconnect/registration transition establishes the allowed stop point | Bounded stale-event rejection without queue allocation or consumer wait; detailed policy OPEN | No future receive-block entry plus all in-flight receive blocks returned |
| AudioConverter input proc | Conversion API can safely return a bounded terminal input result without touching freed buffers | Only after the enclosing active conversion/fill call has closed the callback opportunity | Converter/API-specific terminal result; not selected here | Active-call closure and exact callback-use completion; disposal follows |

This table does not approve silence, event dropping, retry, converter error codes, queue policy or any user-visible behavior.

## 5. Reclamation and accounting rules

1. Reserve anchor/fence records, payload-use records, queue/reader records, retirement tickets and terminal completion capacity before callback registration, device/MIDI activation or replacement publication.
2. Keep A_anchor_d, I_anchor_d, I_payload_d, R_callback_d, Q_consumer_d, source-reader leases and physical payload bytes as distinct accounting dimensions unless a proof shows their lifetimes cannot overlap.
3. For Core Audio IOProc and MIDI, producer callback quiescence never substitutes for audio-consumer drain.
4. For property listeners, queue drain never substitutes for independent readers of the referenced device/application generation.
5. For AudioConverter, outer worker termination never substitutes for active conversion-call closure or input-buffer reader release.
6. A failed/unknown stop, unregister, disconnect, active-call return or fence leaves the corresponding object and capacity charge retained/quarantined.
7. A timeout, generation increment, empty queue or observed zero before the relevant seal/fence does not authorize release.
8. All join/drain/barrier/disposal and ledger reconciliation work is non-RT. Callback entry, rejection and release remain bounded and non-blocking, with no allocation/free, unbounded logging, coordinator call, wait or retry loop.
9. No stale callback/result may mutate the current generation or decrement a reused ledger identity.
10. Safety is fail-closed; this matrix does not claim bounded reclamation latency or liveness if a platform fence cannot be established.

## 6. Planned deterministic test fixtures

Design fixtures only; not new R1 acceptance IDs and not authorization for Phase 5 execution.

| Fixture | Domain / race | Required oracle | Requirement linkage |
|---|---|---|---|
| RES-DOMAIN-01 | IOProc Stop returns while callback is held in flight | Old anchor/payload remain valid; no early byte or record release | GS-ARC-006/007; GS-NFR-001/008 |
| RES-DOMAIN-02 | IOProc DestroyIOProcID occurs after Stop with a prior invocation outstanding | Destroy status alone does not satisfy AnchorInvocationDrain | GS-ARC-006/007; GS-NFR-001/008 |
| RES-DOMAIN-03 | IOProc entry races payload seal | Exactly one linearized result: admitted and counted, or denied before payload dereference | GS-NFR-001/008 |
| RES-DOMAIN-04 | Property-listener removal races a block already enqueued | Listener anchor/payload stay valid until exact queue-generation drain | GS-ARC-006/007; GS-NFR-001/008 |
| RES-DOMAIN-05 | Property-listener removal races a potential later enqueue | Queue barrier is accepted only after no-later-enqueue evidence for that registration | GS-ARC-006/007; GS-NFR-001/008 |
| RES-DOMAIN-06 | Property listener uses a concurrent dispatch queue | All already-enqueued callbacks are accounted; no serial-queue assumption | GS-NFR-001/005/008 |
| RES-DOMAIN-07 | MIDI disconnect races a receive block held in flight | Old refCon/anchor remains valid until producer fence and callback return | GS-MID-001…008; GS-NFR-001/008 |
| RES-DOMAIN-08 | Two callbacks for one MIDI endpoint overlap | Capacity and queue topology do not assume undocumented per-endpoint serialization | GS-MID-001…008; GS-NFR-001/005 |
| RES-DOMAIN-09 | MIDI port disposal follows disconnect while callback remains active | Port disposal is not accepted as in-flight drain without exact evidence | GS-MID-001…008; GS-NFR-001/008 |
| RES-DOMAIN-10 | MIDI producer is quiescent but audio consumer retains old events | Queue generation remains charged until consumer drain/rejection | GS-MID-001…008; GS-NFR-001/005 |
| RES-DOMAIN-11 | AudioConverterDispose races an active fill/conversion call | Disposal and input-buffer free are deferred until ActiveCallClosure | GS-SMG-001…006; GS-NFR-001/008 |
| RES-DOMAIN-12 | Input callback is invoked repeatedly with supplied buffers | Buffer lifetime follows documented converter callback contract; no premature mutation/free | GS-SMG-001…006; GS-NFR-001/008 |

### 6.1 Shared oracle event model

Record generation-tagged events at abstract boundaries:

RegistrationPublished, SourceStopRequested, PayloadAdmissionGranted, PayloadAdmissionDenied, PayloadAdmissionSealed, CallbackEntered, CallbackLastPayloadAccess, CallbackReturned, ExternalNoFutureEntry, QueueDrainCompleted, AudioConsumerDrained, ReaderReleased, ActiveCallEntered, ActiveCallReturned, SideEffectClosed, DisposalCompleted, CompletionConsumed.

For every fixture assert:

- Every payload dereference has a successful same-generation permit.
- No permit is granted after the seal linearization point.
- Anchor zero is accepted only after ExternalNoFutureEntry; payload zero only after PayloadAdmissionSealed.
- IOProc/MIDI producer drain and downstream audio-consumer drain are observed separately.
- Property-listener queue drain covers the exact registration generation and follows a proven no-later-enqueue boundary.
- AudioConverter disposal/free occurs only after active call and callback/buffer ownership are closed.
- Every ledger/record release is exact-once and non-RT.
- Missing/unknown fence evidence retains the affected object and charge.
- Callback traces contain no wait/join/drain, allocation/free, coordinator/ledger access or unbounded retry.

No fixture, benchmark, hardware test, process-memory measurement or Phase 5 run is performed by this document.

## 7. Traceability and readiness effect

| Existing gate/interface | Refinement | Effect |
|---|---|---|
| SG-01 application shutdown | Listener/worker/device teardown and unknown-fence quarantine | Strengthens evidence; does not close |
| SG-02 audio device lifecycle | IOProc stop/destroy separated from callback-entry closure and return | Strengthens evidence; does not close |
| SG-04 decoder lifecycle | AudioConverter active-call and input-buffer closure | Strengthens evidence; does not close |
| SG-05 resource admission/retirement | Separate anchor, payload, queue, reader and completion capacities | Strengthens evidence; does not close |
| SG-06 MIDI lifecycle | Disconnect/dispose, producer drain and audio-consumer drain separated | Strengthens evidence; does not close |
| SG-10 integration | IF-05/07/09 ownership and status boundaries | Cross-link only |
| SG-11 testability | RES-DOMAIN-01…12 deterministic oracle fixtures | Planned only |
| IF-05 / IF-07 / IF-09 / IF-11 | Converter, IOProc, MIDI and completion lifetime rules | Contract refinement only |

All 12 fixtures are planned only. They do not change the 124/124 R1 acceptance/release-gate link count and do not add readiness points.

## 8. Open evidence and explicit non-decisions

- Q-T01/Q-T03: framework, executor and supported macOS target.
- Q-T16: AudioToolbox decoder formats, workspace bounds and active-call lifecycle evidence.
- Q-T17: exact Core Audio device API and IOProc stop/reconfiguration fence.
- Core Audio property-listener no-later-enqueue and queued-block drain semantics for the selected API/queue.
- Core MIDI receive callback serialization, disconnect/dispose fence and maximum concurrent callbacks.
- AudioConverter active-call closure and nested/deferred callback behavior for the selected conversion API.
- Numeric maxima for callback registrations, in-flight invocations, queue generations, readers, completion records and persistent disposal.
- Domain-specific post-seal fallback behavior, which must be reviewed against approved product behavior.
- AC-AUD-028 Global Freeze mixed-result publication remains owner-gated; this matrix does not choose successful-subset or all-or-nothing.
- Multiple-open-document policy remains owner-gated.

No new owner decision is inferred or requested by this evidence matrix. Where selected API or owner policy is required, the relevant gate remains OPEN.

## 9. Decision and scope consistency

- DEC-025 state persistence and DEC-042 Source Snapshot Freeze semantics remain unchanged.
- DEC-028/039/040 approved lifecycle and routing behavior remains unchanged.
- DEC-043 keeps macOS Standalone as the only active engineering target. AU/VST3 host callbacks and host-specific callback work remain deferred.
- No framework, executor, Core Audio/Core MIDI/AudioToolbox API, queue, synchronization primitive, timeout, callback fallback, numeric capacity or memory budget is selected.
- No DSP, Plugin Shell, UI, host adapter, benchmark, hardware test, process-memory measurement, Phase 5 execution or PR merge is authorized or performed.

## 10. Reference register

The API evidence summarized here is cross-referenced to the official Apple pages already recorded in the executor evidence gate:

- [AudioDeviceStop](https://developer.apple.com/documentation/coreaudio/audiodevicestop(_:_:))
- [AudioDeviceDestroyIOProcID](https://developer.apple.com/documentation/coreaudio/audiodevicedestroyioprocid(_:_:))
- [AudioDeviceCreateIOProcIDWithBlock](https://developer.apple.com/documentation/coreaudio/audiodevicecreateioprocidwithblock(_:_:_:_:))
- [AudioObjectRemovePropertyListenerBlock](https://developer.apple.com/documentation/coreaudio/audioobjectremovepropertylistenerblock(_:_:_:_:))
- [MIDIInputPortCreateWithProtocol](https://developer.apple.com/documentation/coremidi/midiinputportcreatewithprotocol(_:_:_:_:_:))
- [MIDIPortDisconnectSource](https://developer.apple.com/documentation/coremidi/midiportdisconnectsource(_:_:))
- [MIDIPortDispose](https://developer.apple.com/documentation/coremidi/midiportdispose(_:))
- [AudioConverterDispose](https://developer.apple.com/documentation/audiotoolbox/audioconverterdispose(_:))
- [AudioConverterComplexInputDataProc](https://developer.apple.com/documentation/audiotoolbox/audioconvertercomplexinputdataproc)

The references are not a claim that the selected target macOS version has been verified. The exact deployment target and SDK remain open under Q-T01/Q-T03.
