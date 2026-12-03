# Phase 3 — Q-T17 Public API Contract Evidence Acquisition (2026-12-03)

**Status:** documentation-only source review. No API/framework selection, implementation, hardware test, benchmark, device support promise or readiness gate closure.
**Authority:** DEC-043 (macOS Standalone active scope); DEC-004/026 preserve AU/VST3 as R1 formats, while host engineering remains deferred.

## 1. Purpose and evidence method

This packet records what the current Apple Developer Documentation pages actually state for the lifecycle operations identified by the Q-T17 callback-release crosswalk. It distinguishes documented positive semantics from silence in the reviewed reference. Absence of a statement is not proof that an API never drains callbacks; it means the cited contract is insufficient to claim that guarantee.

Evidence classes are inherited from `PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md`: E-A explicit synchronous drain; E-B stop/unregister/disconnect; E-C destruction/ownership; E-D cooperative cancellation; E-0 no sufficient drain guarantee located in the reviewed contract.

## 2. Official reference register

| API / contract | Documented statement relevant here | Evidence classification | What must not be inferred |
|---|---|---|---|
| `AudioDeviceStop` | Stops IO for the specified AudioDeviceIOProcID. | E-B | Return is not documented on this page as waiting for every already-entered IOProc invocation to return. |
| `AudioDeviceDestroyIOProcID` | Destroys an AudioDeviceIOProcID. | E-C | Destruction wording alone does not establish in-flight callback drain. |
| `AudioDeviceCreateIOProcIDWithBlock` | The supplied dispatch queue is retained until matching destroy; IOBlocks are dispatched synchronously. | E-C for retention; E-0 for drain | “Dispatched synchronously” is not a stated destroy-time join guarantee. |
| `AudioObjectRemovePropertyListenerBlock` | Unregisters the listener from receiving notifications for the specified object/property. | E-B | The page does not state that queued or executing listener blocks have drained on return. |
| `MIDIReceiveBlock` | Core MIDI creates a high-priority receive thread and calls the receive block from that thread. | Context evidence; E-0 for serialization/drain | High priority does not establish per-endpoint serialization or disposal-time join. |
| `MIDIPortDisconnectSource` | Closes a previously established source-to-input connection. | E-B | “Closes” does not state that a receive block already executing has returned. |
| `MIDIPortDispose` | Disposes of a MIDI port. | E-C | Disposal wording alone does not establish callback quiescence. |
| `AudioConverterFillComplexBuffer` + input callback | Converter invokes the input callback repeatedly as it needs input. | Active-call/callback relationship | The callback contract describes buffer lifetime across invocations, not concurrent disposal safety. |
| `AudioConverterComplexInputDataProc` | The application must not free or alter supplied buffers until the callback is invoked again. | Buffer-lifetime constraint | Does not establish that disposal joins an active fill call. |
| `AudioConverterDispose` | Disposes of an audio converter object. | E-C | The page does not state that active FillComplexBuffer work or its callback has drained on return. |

## 3. Primary Apple references

All references below are Apple Developer Documentation, reviewed 2026-12-03.

1. [AudioDeviceStop](https://developer.apple.com/documentation/coreaudio/audiodevicestop(_:_:)) — stop semantics.
2. [AudioDeviceDestroyIOProcID](https://developer.apple.com/documentation/coreaudio/audiodevicedestroyioprocid%28_%3A_%3A%29) — IOProcID destruction.
3. [AudioDeviceCreateIOProcIDWithBlock](https://developer.apple.com/documentation/coreaudio/audiodevicecreateioprocidwithblock(_:_:_:_:)) — queue retention and synchronous dispatch wording.
4. [AudioObjectRemovePropertyListenerBlock](https://developer.apple.com/documentation/coreaudio/audioobjectremovepropertylistenerblock%28_%3A_%3A_%3A_%3A%29) — listener unregistration.
5. [MIDIReceiveBlock](https://developer.apple.com/documentation/coremidi/midireceiveblock) — high-priority receive thread and callback context.
6. [MIDIPortDisconnectSource](https://developer.apple.com/documentation/coremidi/midiportdisconnectsource%28_%3A_%3A%29) — connection closure.
7. [AudioConverterFillComplexBuffer](https://developer.apple.com/documentation/audiotoolbox/audioconverterfillcomplexbuffer%28_%3A_%3A_%3A_%3A_%3A_%3A%29) — repeated input callback invocation.
8. [AudioConverterComplexInputDataProc](https://developer.apple.com/documentation/audiotoolbox/audioconvertercomplexinputdataproc) — supplied-buffer lifetime constraint.
9. [AudioConverterDispose](https://developer.apple.com/documentation/audiotoolbox/audioconverterdispose%28_%3A%29) — converter disposal.

## 4. Engineering consequences retained

- Device stop, IOProc destruction, listener removal, MIDI disconnect/disposal and converter disposal remain distinct lifecycle events.
- Callback-entry closure and in-flight callback return remain separate proof obligations.
- MIDI receive concurrency must be treated as unknown until an exact contract or separately validated design establishes its bounds.
- AudioConverter use and disposal must be serialized by an explicit owner; converter state, input callback context and supplied buffers remain alive until the active fill attempt and callback are known to have ended.
- A queue barrier is not sufficient unless callback admission is already closed for the exact source and no later callback can be enqueued onto that queue.
- No timeout, generation increment, empty queue, successful OSStatus or visible stop state is accepted as a reclamation fence by itself.
- All drains/waits remain forbidden on realtime callback threads.

## 5. Evidence gaps and next acquisition

The reviewed pages are API reference descriptions, not complete concurrency specifications. Before an implementation decision, the selected macOS deployment target and exact API variant must be pinned, and the relevant SDK headers/Apple technical notes must be reviewed for any stronger lifecycle wording. Where Apple does not promise a drain, the architecture needs a separately specified and testable adapter fence; that is not selected here.

Open predecessors remain Q-T03 (deployment target), Q-T17 (supported device promise), Q-T07 (resource envelope), Q-T16 (decoder workspace), and the owner-gated A0 versus Milestone A/B foundation disposition. No numeric device matrix or callback/reader/worker maxima are selected.

## 6. Decision consistency and scope

DEC-043 remains controlling: macOS Standalone is the active engineering scope. DEC-004/026 preserve AU/VST3 as approved product formats; AU/VST3 host lifecycle and implementation remain deferred. This packet does not alter DECISIONS_LOG, product scope, parameter IDs, framework, API selection, synchronization primitive or build-line governance.

**Not performed:** source code, DSP, Plugin Shell, UI, AU/VST3 host work, benchmark, hardware test, process-memory measurement, branch synchronization, merge or readiness-gate closure.
