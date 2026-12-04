# Phase 3 — Q-T17 Device Transition to Callback/Reader Release Evidence Crosswalk

**Date:** 2026-12-03  
**Status:** documentation-only evidence crosswalk; no API, device support promise, implementation, hardware test or readiness gate approved  
**Authority:** DEC-043; supporting product decisions DEC-020/025/028/039/040/042. AU/VST3 host lifecycle remains deferred.

## 1. Purpose and source boundary

This crosswalk follows the next action recorded in `PHASE3_CURRENT_IMPLEMENTATION_LINEAGE_AND_EVIDENCE_RECONCILIATION.md`. It joins four existing Phase 3 documents:

| Source | Blob SHA | Role |
|---|---|---|
| `PHASE3_STANDALONE_DEVICE_AND_APP_LIFECYCLE_AUDIT.md` | `ec1d404771c27c4a205da2beea0ee71b560b8591` | Requested/negotiated device state and generation lifecycle |
| `PHASE3_PER_DOMAIN_CALLBACK_ADMISSION_AND_SEAL_BOUNDARY_MATRIX.md` | `748683a95fe593cf8cc950c54c299cc667ad892f` | Per-source callback entry, seal and drain distinctions |
| `PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md` | `7777a26be7a1104a05927247adcec2d5e711049a` | Public API evidence sufficiency classes |
| `PHASE3_STANDALONE_AUDIO_RATE_DECODE_AND_RESOURCE_ADMISSION_AUDIT.md` | `57c0dcd05f0780909db843bea72855939fb69bc3` | Negotiated render rate, buffer envelope and resource admission dependencies |

This is a source-scoped documentary synthesis. Blob identities pin the fetched source files individually; they do not claim that the four files were fetched from one atomic commit.

## 2. Device transition evidence chain

A device transition must be represented as distinct claims, not one `deviceReady` boolean:

1. **Requested configuration** — user intent: device identity, input/output channel selection and desired rate/buffer preferences.
2. **Negotiated configuration** — values actually accepted by the selected device/API. A requested rate or buffer size is not evidence of a negotiated value.
3. **Prepared successor generation** — immutable render configuration and all required buffers/scratch are prepared off the callback; resource admission must succeed before publication.
4. **Publication boundary** — successor becomes active at the specified safe boundary; the predecessor remains owned while any callback/consumer/reader can still reference it.
5. **Old callback-source closure** — exact API evidence prevents future entry into the retiring callback anchor.
6. **In-flight callback drain** — every invocation that could already have entered has returned.
7. **Audio-consumer drain** — downstream render consumer no longer owns old-generation queue/configuration references.
8. **Source-reader quiescence** — each independent source reader releases its own generation-bound lease.
9. **Retirement completion** — non-RT disposal completes and the corresponding completion is reconciled exactly once.

No step is inferred from a later step's success; evidence is identity- and generation-specific.

## 3. Per-domain device/callback crosswalk

| Domain / transition | Requested vs negotiated | Prepared generation / admission | Entry closure and callback drain | Consumer / reader release | Current disposition |
|---|---|---|---|---|---|
| Core Audio IOProc device stop/reconfigure | Requested device/rate/buffer must be distinguished from actual accepted stream configuration | Candidate buffers, scratch and immutable config must be admitted before swap | Reviewed evidence: stop is E-B; destroy/ownership is E-C; reviewed sources do not establish in-flight return (E-0) | Audio consumer and each sample/config reader require separate drain/lease evidence | OPEN; no callback-context reclamation proof |
| Core Audio property-listener reconfiguration | Requested property change is intent; callback reports observed device/property state | New config must be prepared from validated observed values, not listener-thread mutation | Removal is E-B; queued/in-flight listener block drain is E-0 in reviewed references | Listener queue work and readers of device/config state must be reconciled independently | OPEN; unregister is not queue drain |
| Core MIDI endpoint change associated with device transition | Requested endpoint identity differs from connected endpoint and active producer generation | New ingress queue/producer generation requires bounded admission before activation | Disconnect is E-B; dispose is E-C; receive-block serialization/drain is E-0 | Audio consumer must independently drain/reject old-generation records | OPEN; endpoint generation invalidation is not callback quiescence |
| AudioConverter decode used during asset preparation | Requested decode format differs from actual converter output format; validate actual stream description | Output chunks and decoder workspace need bounded reservation/permit before materialization | Converter dispose is E-C; active conversion/input-proc closure is E-0 absent exact active-call return evidence | Input buffers/readers and converter-owned workspace remain retained until active call and readers close | OPEN; no total memory bound while opaque workspace is unknown |

## 4. Required claim predicates

A future evidence packet may claim **NegotiatedConfigurationKnown** only when it records the actual device/API-returned rate, channel layout and buffer constraints for the exact device generation.

It may claim **SuccessorPrepared** only when every required allocation/materialization has a pre-side-effect reservation/permit, exact extent and owner identity, and preparation failure leaves the active generation intact.

It may claim **CallbackEntryClosed** only when the selected API contract or a separately verified adapter fence proves no future invocation can enter the exact retiring anchor.

It may claim **CallbackQuiescent** only after entry closure plus return of every invocation that could have entered before closure. A stop/unregister/dispose return, timeout, generation increment, empty queue or pre-seal zero counter is insufficient unless exact API evidence explicitly supplies the stronger guarantee.

It may claim **GenerationReleased** only after callback drain, audio-consumer drain, independent source-reader lease release, completion-writer fencing and non-RT retirement completion have all been reconciled for the same generation.

## 5. Q-T17 and Q-T07 non-transitivity

- A CI runner label such as `macos-15` does not establish a minimum macOS deployment target or supported physical-device matrix.
- A list of proposed sample rates/buffer sizes is a validation envelope, not a device support promise.
- A negotiated device rate does not prove resource capacity, CPU headroom, callback quiescence or device support across other hardware.
- Local RenderCapacity frame-count validation does not prove byte reservation, backing allocation extent, callback fencing or global resource admission.
- No benchmark or hardware test is authorized by this crosswalk.

## 6. Decision and implementation boundaries

DEC-043 remains controlling: macOS Standalone is the active engineering scope. DEC-004/026 continue to preserve AU/VST3 as approved R1 product formats, but host lifecycle work is deferred. No Core Audio/Core MIDI/AudioToolbox API, framework, executor, queue, synchronization primitive, fallback policy, numeric device support promise, memory cap or callback algorithm is selected here.

Q-T03, Q-T07, Q-T16 and Q-T17 remain OPEN. The competing A0 versus Milestone A/B build-foundation disposition remains owner-gated; this crosswalk does not authorize branch synchronization or implementation work.

## 7. Next evidence action

After the owner-approved build-line disposition and target/API selection, acquire exact official API contract evidence for the chosen device callback registration, stop/destroy, listener removal, MIDI receive and converter active-call lifecycle. Record the exact OS/API version and scope. Until then, retain old callback anchors, payloads, readers and completion destinations rather than treating stop/unregister as release evidence.

**Not performed:** code, DSP, Plugin Shell, AU/VST3 host work, benchmark, hardware test, process-memory measurement, branch synchronization, merge or readiness-gate closure.
