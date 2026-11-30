# Phase 3 VST3 Dirty-State Notification and Save-Trigger Audit

> **DEC-043 execution-scope notice (2026-11-30):** This document is retained as historical/future-format reference only. AU/VST3 host-specific research, prototypes, implementation, tests and certification are deferred until the owner approves the Standalone readiness gate. Do not treat the planned host fixtures or open host-evidence rows here as active Standalone Phase 3 work. DEC-004/DEC-026 product-format scope remains approved and unchanged.

**Version:** 0.1 — non-parameter dirty-state signalling and host save-trigger evidence, 2026-11-28  
**Status:** Documentation and future test design only. No VST3 host is certified; no framework, dispatcher, callback deadline, retry policy, dirty-state clearing policy or implementation is approved. No host prototype, benchmark or Phase 5 test execution was performed.  
**Authority:** DEC-025, DEC-042, DEC-026, GS-NFR-001/008, Q-T15, Q-P09; companion VST3 state-failure protocol and Threading/Ownership specification.  
**Applicable R1 hosts:** Ableton Live, Bitwig Studio and REAPER for VST3. Logic Pro is evaluated under AU, not VST3.

## 1. Purpose and evidence classes

This audit closes a persistence gap that is distinct from component serialization: a DAW may only know that non-parameter plug-in state changed if the plug-in reports that change through the VST3 host callback.

Evidence is classified as:

- **API fact:** explicitly documented by Steinberg.
- **Host documentation:** behavior explicitly described by a host vendor.
- **Observed-host result:** a result that can only be recorded after an owner-authorized host prototype on a pinned host build.
- **Proposal:** a product-neutral engineering contract awaiting review and host evidence.

No observed-host result is included in this document.

## 2. Documented VST3 API facts

### 2.1 IComponentHandler2 is optional

Steinberg documents `IComponentHandler2` as an optional extension of `IComponentHandler`, released with VST 3.1.0. The extension is supplied to the edit controller through the component-handler relationship. The controller may query/cast the supplied handler for the optional interface; the SDK `EditController::setDirty` helper forwards to `IComponentHandler2::setDirty` only when the host supports it.

Consequences:

- Do not assume every VST3 host implements `IComponentHandler2`.
- Do not infer host support from the VST3 plug-in format alone.
- Record whether the optional interface is present for each host/build.
- VST 3.1.0 is the interface's release level, not a selected minimum host version or certification promise.

### 2.2 setDirty semantics and execution context

`IComponentHandler2::setDirty(TBool state)` tells the host whether plug-in state is dirty because something **besides parameters** changed since the last save. Steinberg says that when `state=true`, the host should apply a save before quitting.

The API reference annotates `setDirty` as **UI-thread & Connected** and returns `tresult`.

This means:

- It is a dirty-state notification, not a documented immediate “Save Now” command.
- “The host should save before quitting” is not evidence of a particular autosave deadline, project-dirty indicator, save callback timing, or successful on-disk commit.
- A successful `tresult` is an API-call result, not proof that the host actually persisted the required payload.
- The call must not be made from the Audio Thread or an offline process callback that shares the process thread.
- The optional-interface absence and non-success return must be recorded separately.

### 2.3 Parameter changes are a different channel

Parameter changes use the normal VST3 parameter-edit/automation path. `setDirty` exists for internal state changes beyond parameters; it must not replace `beginEdit/performEdit/endEdit`, parameter flushing, or component-state serialization.

The plug-in's component state remains authoritative for DEC-025 audio/product data. Controller state remains a separate UI/controller projection under the existing IF-11 contract.

## 3. Persistent changes that require dirty notification

The following are candidate non-parameter persistent mutations. They require a host-dirty notification when they change the saved document state and are not already represented by host parameters:

- First committed audio frame and subsequent committed recording content that extends the document's required unsaved-recording payload.
- Freeze commit or replacement of a persisted Source Snapshot, including its original generation/range identity and audio payload under DEC-042.
- Recording deletion, clear, trim, rename/metadata edit or source selection when those operations alter persisted document content outside the parameter model.
- Sample/library relink metadata or embedded asset-reference changes that alter the saved project state.
- Sequencer/event-pattern or other structural content edits not represented by exposed host parameters.

Do **not** use this channel for transient or non-persistent runtime observations:

- Meter values, playheads, transport progression, live MIDI events, active voices, grain counters, modulation samples or temporary preview state.
- Parameter changes already communicated through the host parameter/automation mechanism.

A product-state mutation must first become committed/persistable under the existing state-lifecycle contract. Merely beginning a recording operation without any committed frame does not by itself prove that document audio content changed.

## 4. Proposed generation and coalescing contract

Use generation metadata to avoid one host callback per audio block while preserving changes that race a save:

| Candidate field | Meaning |
|---|---|
| `PersistedStateGeneration` | Monotonic generation of committed non-parameter document-state changes |
| `DirtyNotifiedGeneration` | Highest generation for which a dirty notification was successfully issued to the available host handler |
| `StateSnapshotGeneration` | Generation captured by a particular immutable component-state snapshot |
| `PendingDirtyGeneration` | Newest generation still requiring host notification |

Proposed behavior:

1. A persistent non-parameter mutation advances the persisted-state generation.
2. Producers publish only a bounded scalar/generation notification to the controller-facing mailbox; they do not call host interfaces.
3. The controller coalesces multiple mutations and calls `setDirty(true)` from a known UI-thread, connected context.
4. A sustained recording may advance the generation repeatedly, but notification calls are coalesced rather than issued once per audio block.
5. `getState` records the generation represented by the serialized snapshot. It is not a host project-commit acknowledgement.
6. If the live generation advances beyond the snapshot generation during or after `getState`, the newer generation remains pending and a post-callback UI-thread notification is required. Do not allow a save of an older capture boundary to erase knowledge of newer recording frames.
7. Record the raw `tresult` and the host's later project-dirty/save/reopen outcome independently.

### 4.1 Clearing dirty state

Do not call `setDirty(false)` merely because `getState` returned success:

- The callback may have been used for preset, undo, duplication or another host workflow rather than a committed project save.
- Successful stream writes do not prove that the host committed its project file.
- The reviewed API does not expose a separate project-save-commit acknowledgement to the plug-in.

A future implementation may clear dirty state only when it can prove that the non-parameter state equals a known clean baseline or when a host-specific, documented acknowledgement is validated. Neither condition is established by the current Phase 3 evidence. Host behavior after its own successful save must be observed; do not assume it automatically clears the dirty indicator.

## 5. Threading, lifetime and boundedness

- The Audio Thread may publish a generation or fixed-size dirty record only. It must not query `IComponentHandler2`, call `setDirty`, allocate, log, wait for UI, or invoke a host callback.
- The edit controller owns the host-handler reference and its connected/disconnected lifecycle. The optional extension must not be used after the handler is disconnected or released.
- A controller/UI-thread drain consumes the pending generation and performs the optional host call only while connected.
- The mailbox/dispatcher must be bounded. No queue capacity, atomic primitive, polling rate, retry count or framework is selected here.
- If a host state callback is executed on the process thread in an offline mode, it must not call `setDirty` there. Any later notification requires a separately validated UI-thread dispatch path.
- A failed or unavailable notification leaves the plug-in's local persisted-state generation intact. Do not spin, retry without bound, or silently mark the state clean.
- The fixed-size generation metadata is small compared with audio payloads, but its mailbox storage and any queued records still belong in the bounded non-RT memory ledger. No dynamic allocation is allowed in render.

## 6. Save-race and failure cases

| Case | Required behavior |
|---|---|
| Recording commits while no editor is visible | Preserve pending generation; test whether the controller remains connected and can notify the host without an open view |
| Freeze commits | Advance persisted generation and notify through the controller path |
| `IComponentHandler2` absent | Record unsupported capability; do not invent a substitute or claim host dirty state |
| `setDirty(true)` returns non-success | Record raw result; retain local pending generation; no unbounded retry |
| `getState` captures generation N while recording advances to N+1 | N+1 remains pending and is reasserted after the callback through the UI-thread path |
| `getState` succeeds but host later fails to commit the project | Record separately; no false host-save success inferred from callback success |
| Controller disconnects during pending notification | Stop host calls; retain generation for a later valid connected lifecycle |
| Offline processing shares the process thread | Never call `setDirty` from that process callback; host-specific dispatch feasibility remains a gate |
| Parameter-only edit | Use the parameter-edit path; do not rely on `setDirty` as an automation substitute |
| State is explicitly reverted to a proven clean baseline | A false notification may be considered only after its semantics and host behavior are validated; no policy is selected here |

## 7. Host evidence matrix

| Host | General VST3 state evidence | IComponentHandler2 / setDirty support | Observed result |
|---|---|---|---|
| Ableton Live | Opaque per-instance VST/AU state block documented | Not established by the reviewed Ableton documentation | Not tested |
| Bitwig Studio | Project-associated plug-in state and hosting modes documented | Not established by the reviewed Bitwig documentation | Not tested |
| REAPER | General VST3 project/FX persistence documented | Not established by the reviewed REAPER documentation | Not tested |
| Logic Pro | Not an R1 VST3 target; evaluate under AU | N/A for this VST3 matrix | N/A |

“Not established” means the reviewed public host documentation does not document this interface behavior; it does **not** mean the host lacks support. Each VST3 host/build requires an authorized observation.

## 8. Planned fixture families

These are future Phase 5 fixtures, not formal AC IDs and not executed tests:

| Fixture | Stimulus | Required observation |
|---|---|---|
| VST3-DS-01 | Commit first recording frame | Persisted generation advances; dirty notification is issued on UI thread if supported |
| VST3-DS-02 | Sustained recording across many blocks | Notifications coalesce; no host call occurs from render |
| VST3-DS-03 | Commit Freeze Source Snapshot | Generation and original DEC-042 identity/range are represented in component state and host dirty notification |
| VST3-DS-04 | Parameter-only automation/edit | Normal parameter path is used; no duplicate dirty notification requirement |
| VST3-DS-05 | Optional IComponentHandler2 absent | Capability recorded as unsupported; local generation remains pending |
| VST3-DS-06 | setDirty returns non-success | Raw result captured; no false clean transition or unbounded retry |
| VST3-DS-07 | getState captures N while recording advances to N+1 | N+1 is not lost; post-callback dirty reassertion is observed |
| VST3-DS-08 | Controller disconnected/reconnected | No call while disconnected; pending generation survives lifecycle transition |
| VST3-DS-09 | Offline process-thread state callback | No setDirty call from process context; UI-thread dispatch feasibility recorded |
| VST3-DS-10 | Host save, Save As, autosave and quit/reopen | Project dirty indicator, getState invocation, save outcome and exact required-chunk round-trip recorded separately |
| VST3-DS-11 | State reverted to a known baseline | Any setDirty(false) use and host clearing behavior recorded; no assumed save acknowledgement |

## 9. Acceptance oracles for a future authorized host prototype

A host/format cell can pass only when all applicable evidence is captured on a pinned build:

- Interface presence/absence and controller connected lifecycle are recorded.
- `setDirty` calls occur only on UI thread while connected; raw `tresult` is retained.
- A non-parameter persisted mutation marks the host project dirty where the host supports the extension.
- Parameter automation remains on the normal parameter channel.
- Recording/Freeze generation changes racing a state snapshot are not lost.
- Host dirty indication, host save invocation, callback success, on-disk project result and reopened payload are distinct observations.
- Every required DEC-025 recording chunk and DEC-042 Freeze payload round-trips with matching identity and bytes.
- No render-thread host callback, lock, wait, allocation, or unbounded retry occurs.

A successful API call alone is not a host pass. No host certification is implied.

## 10. Product consistency and open gates

Unchanged:

- DEC-025: unsaved recording buffers required by the DAW document are embedded in document state.
- DEC-042: persisted Source Snapshot Freeze audio and identity/range remain part of document state.
- DEC-026: AU and VST3 remain the R1 plug-in formats.
- The 124-row R1 requirement inventory and 53/124 acceptance/release-gate link baseline remain unchanged.
- AR-06 remains an owner decision about voices already active at restore commit.
- Q-T15 and Q-P09 remain open.

No product behavior, host minimum version, error mapping, retry policy, dispatcher, queue capacity, numeric memory budget, AC ID or host certification is selected.

## 11. Official and supplemental source register

Checked 2026-11-28.

### Steinberg VST3 API
- [VST 3.1.0 Developer Portal — IComponentHandler2 optional extension and Dirty State Support](https://steinbergmedia.github.io/vst3_dev_portal/pages/Technical%2BDocumentation/Change%2BHistory/3.1.0/IComponentHandler2.html)
- [IComponentHandler2 API — setDirty result and UI-thread/Connected annotation](https://steinbergmedia.github.io/vst3_doc/vstinterfaces/classSteinberg_1_1Vst_1_1IComponentHandler2.html)
- [EditController API — setComponentHandler and optional setDirty helper](https://steinbergmedia.github.io/vst3_doc/vstsdk/classSteinberg_1_1Vst_1_1EditController.html)
- [VST3 Persistence — component/controller state sequence](https://steinbergmedia.github.io/vst3_dev_portal/pages/FAQ/Persistence.html)

### Host documentation
- [Ableton — VST/AU state stored in a reserved binary block in a Live Set](https://help.ableton.com/hc/en-us/articles/115001443850-VST-AU-plug-ins-reset-to-default-preset)
- [Bitwig User Guide — VST plug-in handling](https://www.bitwig.com/userguide/latest/vst_plug-in_handling_and_options/)
- [REAPER User Guide](https://dlx.reaper.fm/userguide/html/)

The host sources above do not establish IComponentHandler2::setDirty support or behavior for a pinned build. No host prototype or runtime observation was performed.
