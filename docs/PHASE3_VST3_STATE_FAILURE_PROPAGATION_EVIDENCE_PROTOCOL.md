# Phase 3 VST3 State Failure Propagation Evidence Protocol

> **DEC-043 execution-scope notice (2026-11-30):** This document is retained as historical/future-format reference only. AU/VST3 host-specific research, prototypes, implementation, tests and certification are deferred until the owner approves the Standalone readiness gate. Do not treat the planned host fixtures or open host-evidence rows here as active Standalone Phase 3 work. DEC-004/DEC-026 product-format scope remains approved and unchanged.

**Version:** 0.2 — component/controller, IBStream and dirty-state evidence, 2026-11-28  
**Status:** Documentation and future test design only. No VST3 host is certified; no error-code mapping, payload limit, stream-slice size, callback deadline, container ABI or recovery UX is approved. No host prototype, implementation, benchmark or Phase 5 test execution was performed.  
**Authority:** DEC-025, DEC-042, DEC-026, Q-T15, Q-P09, GS-NFR-001/008; companion AU failure protocol and state-container/callback audits.  
**Applicable R1 hosts:** Ableton Live, Bitwig Studio and REAPER for VST3. Logic Pro is not a VST3 target in the reviewed R1 host scope.

## 1. Purpose and evidence classes

This protocol converts the documented VST3 component/controller persistence sequence and IBStream contract into reproducible failure observations. It separates:

- **API fact:** explicitly documented by Steinberg.
- **Host documentation:** an official host guide describes a general state/preset workflow.
- **Observed-host result:** a result captured from an owner-authorized prototype on a pinned host build. No observed-host result is included in this document.
- **Product oracle:** the minimum result required to preserve DEC-025/DEC-042; it is not evidence that a host currently satisfies it.

A project save, a preset save, a successful component-state callback, a successful controller-state callback and a complete document-state round-trip are separate facts. Never infer one from another.

## 2. Documented VST3 API facts

### 2.1 Two persistence surfaces

Steinberg documents two independently serialized states:

- **Component state:** IComponent::getState / IComponent::setState. This is the authoritative plug-in processing/product state.
- **Controller state:** IEditController::getState / IEditController::setState. IEditController::setComponentState receives the component state so the controller can synchronize with the processor.

The documented save sequence is:

1. Component getState writes component state.
2. Controller getState writes controller state.

The documented load sequence is:

1. Component setState receives component state.
2. Controller setComponentState receives the component state.
3. Controller setState receives controller state.

The controller must not echo values received from component state back to the host as new parameter edits. Steinberg's IEditController documentation explicitly says setParamNormalized must update controller/UI state without passing that value change back through IComponentHandler.

Sources: [Steinberg VST3 Persistence](https://steinbergmedia.github.io/vst3_dev_portal/pages/FAQ/Persistence.html), [IComponent](https://steinbergmedia.github.io/vst3_doc/vstinterfaces/classSteinberg_1_1Vst_1_1IComponent.html), [IEditController](https://steinbergmedia.github.io/vst3_doc/vstinterfaces/classSteinberg_1_1Vst_1_1IEditController.html).

### 2.2 IBStream transfer contract

IBStream exposes read/write with an int32 requested byte count and an optional int32 actual-transfer count; seek/tell use int64 positions. The API does not define a total state-size ceiling or promise that a host's backing store is incrementally streamed.

Source: [Steinberg IBStream](https://steinbergmedia.github.io/vst3_doc/base/classSteinberg_1_1IBStream.html).

Required adapter observations:

- Always request the actual read/write count.
- Validate that the reported count is within [0, requestedBytes].
- Split a logical chunk into bounded calls no larger than the representable positive int32 request.
- Advance offsets using checked int64 arithmetic.
- Check every read, write, seek and tell result.
- Do not treat one short positive transfer as a complete logical chunk.
- Do not loop forever on zero progress.
- Do not infer host rollback from a stream or component error.

The precise meaning of each tresult must be interpreted in the context of the called method. Record the raw symbolic/numeric result. Do not collapse kResultFalse, kResultOk and error results into one Boolean before evidence is captured, and do not invent a universal host-facing error mapping.

### 2.3 Thread and lifecycle facts

Steinberg annotates IComponent getState/setState as UI-thread calls that are permitted in lifecycle states including Processing. This does not mean processing has stopped or that render-owned objects may be mutated directly. IEditController state methods are annotated UI-thread and Connected.

Steinberg developer guidance further clarifies that in offline processing, component getState/setState may execute on the same thread as process. Treat this as supplemental guidance, not a guarantee for every host or mode.

Sources: [IComponent](https://steinbergmedia.github.io/vst3_doc/vstinterfaces/classSteinberg_1_1Vst_1_1IComponent.html), [IEditController](https://steinbergmedia.github.io/vst3_doc/vstinterfaces/classSteinberg_1_1Vst_1_1IEditController.html), [Steinberg developer-thread clarification](https://forums.steinberg.net/t/is-icomponent-getstate-setstate-thread-safe/201734/2).

## 3. State ownership proposal

The component stream is the authoritative source for the complete processing/product state needed to recreate the engine, including parameters, four-layer patch state, sequencer state, required embedded unsaved recordings and persisted DEC-042 Freeze payloads.

The controller stream is limited to controller/editor-specific state that is not required to reconstruct audio processing (for example, editor presentation metadata if later approved). It must not be the only location for required recording or Freeze data.

This split is a proposed internal ownership rule, not a final binary ABI or a decision to expand user-preset scope. DEC-025 applies to DAW document state. User-preset inclusion of unsaved recordings/Freeze remains open under Q-T15.

The controller's setComponentState projection must be derived from the same component-state generation. It must not create duplicate host parameter edits or become a second authority for engine parameters.

## 4. Save failure protocol

Record each stage independently:

| Stage | Required observation | Do not infer |
|---|---|---|
| Component getState entry/exit | Raw tresult, callback context, stream identity, bytes requested/written, final logical container length and completion marker | That the host accepted or persisted the bytes |
| Controller getState entry/exit | Raw tresult, bytes written, controller-state generation | That a controller failure rolls back component state |
| IBStream write | Per-call tresult, requested count, actual count, stream position before/after | That a short write is complete or that the host stream is transactional |
| Host save workflow | UI/host-visible result, dirty state, project file timestamp/hash, reopen outcome | That callback success equals durable project save |
| Reopened component state | Document kind, schema, required-chunk inventory, exact hashes and source identities | That a parameter-only state is a complete DEC-025 document |

If component getState fails after writing a prefix, the plug-in must not return kResultOk for an incomplete required container. The host may already have received partial bytes; the VST3 API does not establish host rollback or atomic project-save behavior. A completion footer/manifest makes a partial container detectable on restore, but cannot make the host's project-file write atomic.

If component getState succeeds but controller getState fails, record both results and the host's overall save outcome. The component payload must remain self-contained for product/audio reconstruction; do not assume the host either persists or discards the component portion.

## 5. Restore failure protocol

### 5.1 Component restore

IComponent::setState must:

1. Read and validate the container header and declared bounds.
2. Validate schema support, manifest structure, required chunk IDs, lengths and integrity metadata.
3. Confirm every required DEC-025 recording chunk and DEC-042 Freeze payload is present and internally consistent.
4. Resolve external library references without discarding unrelated valid state.
5. Prepare a complete immutable candidate and pass aggregate memory admission.
6. Publish only through the existing safe-point transaction.
7. Preserve the previous active runtime if parsing, stream I/O, integrity validation, migration or memory admission fails.

A failed/truncated required chunk is a failed document restore, not a partial success. No stale snapshot, missing audio, empty replacement or preset-only fallback may be reported as a complete DEC-025 restore.

### 5.2 Controller synchronization

After component state, the host supplies that component state to IEditController::setComponentState and then supplies controller state to IEditController::setState.

Record the three outcomes independently. The API sequence does not document a cross-interface rollback transaction. Therefore:

- The component may publish only a fully validated component candidate.
- Controller synchronization must mirror the same component generation and must not send duplicate parameter edits to the host.
- A controller failure must not mutate or corrupt the authoritative component state.
- A controller synchronization failure is not a fully synchronized restore success; its host-visible handling and recovery remain unverified.
- A controller-only state failure must never be used to excuse missing required component audio data.

This is an engineering boundary proposal; host behavior and the exact UI recovery presentation remain Q-P09 evidence gates.

## 6. Exact IBStream progress rules for the future adapter

For every read/write call, capture requested bytes, actual bytes, tresult and before/after position.

**Read**
- Positive short reads are progress, not completion. Continue only while the method result is accepted and the returned count is valid.
- Zero bytes while required declared bytes remain is no-progress/truncation; stop rather than spin.
- A stream result indicating EOF or failure before the declared payload is complete rejects the candidate.
- Bytes beyond the declared chunk/container extent are not consumed as part of that object unless the container format explicitly defines them.

**Write**
- Positive short writes are progress. Continue with the unwritten suffix while the operation remains valid.
- Zero bytes before all required bytes are written is a no-progress failure.
- A failing result after partial output makes the overall component-state write incomplete; do not report success.
- The host may retain a partial stream despite the callback failure. Reopen validation must detect an absent/invalid completion marker.

**Seek/tell**
- Check the tresult and the returned position where supplied.
- Reject negative or overflowing logical offsets and any position inconsistent with the container directory.
- Do not assume that a successful seek means the requested bytes were subsequently read or written.

These are proposed adapter invariants derived from the documented method signatures. The exact host stream implementation, short-transfer patterns and result mapping must be observed in each target host.

## 7. Threading, boundedness and memory

- Never read mutable render-owned state directly from getState.
- Use one coherent capture-boundary token and a generation-consistent immutable snapshot; reject stale descriptors.
- No render-thread lock, wait for a worker, file I/O, compression, whole-payload digest or allocation is allowed.
- Because getState/setState are synchronous host callbacks, a worker cannot finish writing to the host stream after the callback returns. Any prebuilt snapshot/container must already be complete and fresh before the callback; the callback's stream transfer remains synchronous.
- Use bounded transfer slices and fixed/pre-admitted staging. Do not allocate one contiguous buffer equal to the complete embedded-audio payload merely because IBStream is seekable.
- The host may internally buffer/copy the stream; the host/process staging term remains unknown until an authorized prototype.
- If a host invokes state handling on a process thread in offline mode, no unbounded work or wait is allowed. If even the required stream transfer cannot be performed within the host's safe execution contract, record a compatibility blocker; do not weaken DEC-025.
- Restore admission includes old runtime + candidate runtime + decode/staging + retained recording/Freeze payloads + retirement. Failed admission preserves the old runtime.

No transfer-slice size, queue capacity, callback deadline, maximum state size, codec, checksum algorithm or numeric memory budget is selected.

## 8. Host evidence matrix

| Host / format | Publicly documented state evidence | Failure propagation / large payload result |
|---|---|---|
| Logic Pro / VST3 | Not an R1 VST3 target in the reviewed host-format scope; Logic is evaluated under AU | N/A for this VST3 protocol |
| Ableton Live / VST3 | Ableton documents an opaque binary plug-in state block in the Live Set for VST/AU plug-ins | tresult failure, partial stream handling, rollback, large DEC-025 payload and exact reopen hashes remain U |
| Bitwig Studio / VST3 | Project-associated plugin-states storage and multiple hosting modes are documented | Host reaction to component/controller/IBStream failure and large required payload round-trip remain U |
| REAPER / VST3 | VST3 and project/FX state workflows are documented; optional VST compatibility controls are not generic error semantics | Host reaction to tresult/partial transfer, rollback and large required payload round-trip remain U |

Documentary state support is not observed failure behavior. Record Bitwig hosting mode (in-process or isolated) in any future memory/persistence observation. No host is certified.

## 9. Deterministic fixture and evidence record

Use the same logical component-state fixture in each host:

- Four layers with distinct parameter sentinels.
- Required unsaved recording chunks for selected layers.
- Persisted DEC-042 Freeze payloads with original source generation/range identity.
- One external library sample reference to test relink without losing unrelated state.
- No active MIDI identities, Note IDs, channel leases or transport snapshots in persistent state.
- A controller-state sentinel that is deliberately different from all component parameters.

Record at minimum:

- Host name/version/build, OS, architecture, plug-in build/class ID and VST3 SDK version.
- Bitwig hosting mode where applicable.
- Realtime/offline process mode, callback name, observed thread identity/class and whether process continued concurrently.
- Exact callback order across component and controller.
- Per-stream operation sequence: method, requested count, actual count, raw tresult, seek/tell positions and injected fault.
- Container schema, declared total length, chunk inventory, completion marker and per-chunk hashes.
- Component candidate generation, memory-admission result, publication/rollback result and prior-runtime identity.
- Controller mirror generation and parameter echo count.
- Host-visible save/restore outcome, project dirty/on-disk evidence, reopen result and exact required-payload hashes.

## 10. Acceptance oracles

A future host observation passes the product-state oracle only when:

1. Every required DEC-025 recording chunk is present after document reopen and matches its expected bytes/hash.
2. Every persisted DEC-042 Freeze payload retains the original immutable Source Snapshot identity, range and bytes.
3. A failed/truncated component stream never becomes a reported successful complete document state.
4. Corrupt or unsupported required state never partially replaces the active runtime.
5. The previous runtime remains authoritative after component parse, stream, integrity or memory-admission failure.
6. Controller state mirrors the component generation without duplicate host parameter writes.
7. Component and controller failures are reported as separate observations; host-level rollback is claimed only if directly observed.
8. No callback blocks the render thread or performs unbounded render work.
9. A save callback returning success is not by itself considered a pass; reopen and required-chunk verification are mandatory.

A host failure to preserve required DEC-025 data is a compatibility blocker. This protocol does not authorize changing DEC-025, dropping required audio, externalizing unsaved recordings or treating a preset as a complete document.

## 11. Planned Phase 5 fixture families (not executed)

| Fixture | Stimulus | Required assertion | Gate |
|---|---|---|---|
| VST3-SR-01 | Component getState success | Complete component container and required chunks emitted | DEC-025/042 |
| VST3-SR-02 | Component getState stream write returns error after a prefix | Non-success callback result; no false complete container | Q-T15 |
| VST3-SR-03 | Controller getState fails after component state succeeds | Record both results and host save outcome independently | Q-P09 |
| VST3-SR-04 | Component setState receives truncated header/manifest/chunk | Candidate rejected; previous runtime preserved | DEC-025 |
| VST3-SR-05 | Repeated positive short reads | Exact declared bytes reconstructed without duplication or omission | Q-T15 |
| VST3-SR-06 | Zero-progress read before declared end | Bounded termination; no spin; restore rejected | Q-T15 |
| VST3-SR-07 | Repeated positive short writes | Exact component bytes emitted across bounded calls | Q-T15 |
| VST3-SR-08 | Zero-progress write / failing write | Non-success; partial output not reported complete | Q-T15 |
| VST3-SR-09 | Seek/tell failure, wrong returned position or int64 overflow | Operation rejected without offset alias | Q-T15 |
| VST3-SR-10 | Component state succeeds; controller setComponentState or setState fails | Separate component/controller outcomes; no duplicate parameter echo | Q-P09 |
| VST3-SR-11 | Component/controller state generation mismatch | Controller cannot silently mirror a different component generation | Q-T15 |
| VST3-SR-12 | Offline state callback shares process thread | No lock/wait/unbounded work; host context recorded | GS-NFR-001 |
| VST3-SR-13 | Memory admission rejects candidate with old runtime live | Old runtime and required payloads remain authoritative | GS-NFR-001 |
| VST3-SR-14 | Save/reopen in Live, Bitwig and REAPER | Host result plus exact required-payload round-trip captured | Q-P09 |

These are planning fixtures only. They are not AC IDs, executed tests, host pass results or benchmark authorization.

## 12. Product consistency and open gates

Unchanged:

- DEC-025: unsaved recording buffers required by the DAW document are embedded in document state; library files remain external references with relink/collect support.
- DEC-042: Source Snapshot Freeze audio and metadata persist; reset/reload does not silently thaw or delete them.
- DEC-026: AU and VST3 remain the R1 plug-in formats.
- The 124-row R1 requirement inventory and 53/124 acceptance/release-gate link baseline remain unchanged.
- AR-06 remains an owner decision about audible treatment of voices already active at restore commit.
- Q-T15 and Q-P09 remain open.

No error constant, tresult mapping, maximum state size, checksum, codec, transfer-slice size, user-preset payload expansion, host certification or compatibility promise is selected.

## 13. Official and supplemental source register

Checked 2026-11-28.

### Steinberg VST3 API
- [VST3 Persistence](https://steinbergmedia.github.io/vst3_dev_portal/pages/FAQ/Persistence.html)
- [IBStream](https://steinbergmedia.github.io/vst3_doc/base/classSteinberg_1_1IBStream.html)
- [IComponent](https://steinbergmedia.github.io/vst3_doc/vstinterfaces/classSteinberg_1_1Vst_1_1IComponent.html)
- [IEditController](https://steinbergmedia.github.io/vst3_doc/vstinterfaces/classSteinberg_1_1Vst_1_1IEditController.html)
- [FUnknown result enumeration](https://steinbergmedia.github.io/vst3_doc/base/funknown_8h.html)

### Supplemental Steinberg developer guidance
- [Offline getState/setState may run on the process thread](https://forums.steinberg.net/t/is-icomponent-getstate-setstate-thread-safe/201734/2)
- [Process continues while component state changes](https://forums.steinberg.net/t/clarification-about-icomponent-setstate-and-icomponent-getstate/201878/2)

### Host documentation
- [Ableton — VST/AU plug-in state binary block](https://help.ableton.com/hc/en-us/articles/115001443850-VST-AU-plug-ins-reset-to-default-preset)
- [Bitwig User Guide — Plug-in handling and options](https://www.bitwig.com/userguide/latest/vst_plug-in_handling_and_options/)
- [REAPER User Guide](https://dlx.reaper.fm/userguide/html/)

No host prototype or runtime observation was performed in this update.


## 14. Non-parameter dirty-state notification

Component-state serialization alone does not prove that a host knows its project has changed. The optional `IComponentHandler2::setDirty` path and its UI-thread/Connected constraints are specified in **PHASE3_VST3_DIRTY_STATE_NOTIFICATION_AND_SAVE_TRIGGER_AUDIT.md**.

- Treat setDirty as a non-parameter dirty-state notification, not an immediate Save command.
- Preserve recording/Freeze generation changes that occur after the component snapshot boundary; a successful getState callback is not a project commit acknowledgement.
- Record optional-interface presence, raw tresult, project dirty state, host save invocation and exact payload reopen independently.
- Do not call setDirty from render or offline process-thread callbacks.
