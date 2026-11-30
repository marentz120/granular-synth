# Phase 3 AU Non-Parameter Dirty-State Notification Feasibility Audit

> **DEC-043 execution-scope notice (2026-11-30):** This document is retained as historical/future-format reference only. AU/VST3 host-specific research, prototypes, implementation, tests and certification are deferred until the owner approves the Standalone readiness gate. Do not treat the planned host fixtures or open host-evidence rows here as active Standalone Phase 3 work. DEC-004/DEC-026 product-format scope remains approved and unchanged.

**Version:** 0.1 — AU non-parameter persistence-change notification, 2026-11-28  
**Status:** Documentation and future host-test design only. No AU host is certified; no AU subtype/generation, notification mechanism, callback dispatcher, parameter workaround, host minimum version, implementation or host prototype is approved. No benchmark or Phase 5 test execution was performed.  
**Authority:** DEC-025, DEC-042, DEC-026, GS-SMG-019…021, GS-NFR-001/008, Q-T15, Q-P09; companion AU failure protocol, VST3 dirty-state audit and Threading/Ownership specification.  
**R1 AU hosts:** Logic Pro, Ableton Live and REAPER. Bitwig is VST3-only for this matrix.

## 1. Question and conclusion

Can an AU instrument/effect notify its DAW that **non-parameter persistent document state** changed (for example, committed recording audio or a Freeze Source Snapshot), independently of ordinary AU parameter changes?

**Documentary conclusion:** The reviewed public AUAudioUnit/Audio Unit documentation exposes state serialization (fullState, fullStateForDocument), parameter-value/parameter-tree mechanisms, render callbacks and host musical/transport context. It does not document a general AU equivalent to VST3 IComponentHandler2::setDirty(bool) for arbitrary non-parameter document mutations.

This is a bounded research conclusion, not proof that no host-specific/private mechanism exists. It also does not prove that a particular DAW will fail to save the AU state: hosts may save state as part of normal project workflows, poll state, or apply undocumented policies. Those behaviors require pinned-build observation.

**Do not claim an AU equivalent of setDirty based on parameter observers, KVO, render observers, or the existence of fullStateForDocument.** Those APIs have different documented purposes.

## 2. Evidence classes

- **Apple API fact:** explicitly described by public Apple documentation.
- **Host documentation:** explicitly described by a DAW vendor.
- **Observed-host result:** only available after an owner-authorized prototype on a pinned host build.
- **Proposal:** engineering behavior that preserves approved product requirements but remains unvalidated.

No observed-host result is included here.

## 3. What the AU APIs actually provide

### 3.1 State serialization is not a dirty notification

- AUAudioUnit.fullState is a persistable snapshot suitable for a user preset and is bridged to AUv2 kAudioUnitProperty_ClassInfo.
- AUAudioUnit.fullStateForDocument is a persistable snapshot suitable for a user document and is bridged to AUv2 kAudioUnitProperty_ClassInfoFromDocument.
- If a subclass does not implement fullStateForDocument, Apple documents that it interfaces with fullState instead.
- These properties describe state retrieval/restoration. The reviewed contract does not provide a host-facing “document became dirty” method, nor an acknowledgement that a project save has committed.

Consequences:
- Implementing a fresh fullStateForDocument getter does not itself establish when the host will call it.
- Updating internal recording/Freeze state does not, on the documented contract alone, guarantee the DAW marks the project dirty.
- Returning a newer dictionary when queried is necessary for correct persistence but is not sufficient evidence that the host will query it after every non-parameter mutation.

### 3.2 Parameter observers are not a general state-dirty channel

Apple documents AUParameterNode.token(byAddingParameterObserver:) as an observer called after a parameter value changes. Its callback may occur in an arbitrary thread context and must be thread-safe; it is intended for parameter observation, not arbitrary document-state notification.

The parameter tree is KVO-compliant. KVO on parameterTree is for notifying the host of changes to the available parameter-tree structure or static parameter information. It is not documented as a notification that unrelated recording/Freeze payload changed.

The implementorValueObserver is an implementation callback for parameter-value changes. It is not a host project-dirty callback.

Therefore:
- Do not mutate a dummy/hidden parameter merely to force host save behavior.
- Do not emit fake parameter gestures for recording/Freeze mutations.
- Do not treat a parameter observer callback as proof that the host marked its document dirty.
- Parameter automation and host automation recording must retain their real product semantics.

### 3.3 Render observers and scheduling blocks are not persistence notifications

- AURenderObserver runs at render-cycle boundaries and Apple says it should not make blocking calls.
- scheduleParameterBlock schedules parameter changes and is safe to call from any thread context, including real-time render threads.
- Neither API is documented as a generic host-document dirty notification.

They must not be repurposed to invoke UI, project-save, disk, or undocumented host operations from the Audio Thread.

### 3.4 AUv2 and AUv3 boundary

AUv3 state properties are bridged to their AUv2 ClassInfo properties. The existence of this bridge does not establish an extra dirty-notification channel. AUv2 property APIs can report OSStatus for property access; that reports the result of the property operation, not whether the DAW has marked or committed its project.

The current research did not identify a public AUv2 property or AUv3 callback whose documented meaning is “non-parameter persistent state changed; mark the containing document dirty.” Keep this as a documentary gap pending host evidence.

## 4. Product-state changes that must be persisted

Candidate persisted mutations include:
- First committed recording frame and each later committed recording boundary that changes the required unsaved-recording payload.
- Freeze Source Snapshot commit/replacement, including the original source generation, range and audio bytes required by DEC-042.
- Recording deletion, clear, trim, rename/metadata edit or source-selection changes that alter persisted document content.
- Relink/embedded-asset metadata changes and structural pattern edits not represented by host parameters.

Do not mark transient runtime observations as document mutations:
- meters, playheads, transport progression, active voices, grain counters, live MIDI input, modulation samples or temporary previews.
- parameter changes already represented by actual AU parameters.

A recording operation with no committed audio frame is not yet proof of a changed persisted audio payload.

## 5. Proposed cross-format contract

Maintain an internal monotonic PersistedStateGeneration independently of host notification capability.

| Field | Meaning |
|---|---|
| PersistedStateGeneration | Latest committed non-parameter document-state generation |
| StateSnapshotGeneration | Generation represented by a specific immutable state snapshot |
| PendingPersistenceGeneration | Latest generation not yet known to be captured in a successfully committed host document |
| HostSaveObservation | Evidence record from an authorized host test; not inferred from getter invocation |

Proposed behavior:
1. Committed recording/Freeze/structural mutations advance the internal generation.
2. Audio/render producers publish only bounded generation metadata; they never call UI or host APIs.
3. AU state getters return a coherent immutable snapshot when the host requests it.
4. A snapshot records its exact generation and capture boundary.
5. If the runtime advances from generation N to N+1 while N is being serialized, N+1 remains pending; the implementation must not treat N as current/clean.
6. Do not invent a host notification or parameter mutation to force a save.
7. Clear local pending state only under a separately proven host-save acknowledgement or a known clean-baseline comparison. A successful getter return is not a project-save commit acknowledgement.

This contract preserves DEC-025/042 without pretending that AU supplies a documented dirty callback.

## 6. Host evidence matrix

| Host | AU state persistence documented | Non-parameter dirty notification documented by host/API | Observed result |
|---|---|---|---|
| Logic Pro | Plug-in settings are saved with projects in general host documentation; exact arbitrary binary recording/Freeze payload is not established | Not established in reviewed public documentation | Not tested |
| Ableton Live | AU/VST plug-in state handling and per-instance state workflows are documented; arbitrary AU payload + mutation-trigger behavior is not established | Not established in reviewed public documentation | Not tested |
| REAPER | General FX/project state workflows are documented; exact AU non-parameter dirty trigger is not established | Not established in reviewed public documentation | Not tested |
| Bitwig Studio | Not an R1 AU target in the current host matrix; evaluate VST3 | N/A | N/A |

“Not established” means the reviewed public documentation does not document the behavior. It does not mean the host lacks it. No host is certified.

## 7. DEC-025/DEC-042 risk and acceptance oracle

A host/format cell cannot pass solely because the AU state getter returns a dictionary.

For a future owner-authorized host prototype, record separately:
- the exact non-parameter mutation and generation;
- whether the host visibly marks the project dirty;
- whether Save/Autosave/Quit causes the state getter to run;
- the generation and capture boundary returned by the getter;
- whether the host project file changes;
- whether close/reopen restores every required recording chunk and Freeze payload with matching identity, range and bytes;
- whether a mutation racing the save remains pending and is eventually persisted;
- whether no fake parameter gesture/automation event was generated.

A host-visible successful save with missing, stale or truncated DEC-025 recording chunks or DEC-042 Freeze data is a compatibility blocker. Do not weaken DEC-025/042 to accommodate host behavior.

## 8. Prohibited workarounds

Until host evidence and owner review:
- No hidden/dummy AU parameter as a dirty bit.
- No artificial parameter automation/gesture for recording or Freeze.
- No direct UI/host calls from render callbacks or arbitrary parameter-observer threads.
- No undocumented selector, private API or host-specific hack.
- No assumption that KVO on parameterTree marks the project dirty.
- No claim that fullStateForDocument itself schedules or triggers a save.

## 9. Planned Phase 5 fixture families

These are future fixtures, not formal AC IDs and not executed tests.

| Fixture | Stimulus | Required observation |
|---|---|---|
| AU-DS-01 | Commit first recording frame with no parameter change | Internal persisted generation advances; host dirty/save behavior recorded independently |
| AU-DS-02 | Extend recording over multiple render blocks | Generation coalescing; no host/UI call from render |
| AU-DS-03 | Commit Freeze Source Snapshot | DEC-042 identity/range/audio appears in the next captured document state |
| AU-DS-04 | Parameter-only edit | Normal AU parameter path only; no fake non-parameter signal |
| AU-DS-05 | Recording commits while editor is closed | Determine whether host still saves/polls document state |
| AU-DS-06 | Save, Autosave, Save As, Quit and Reopen | Record getter invocation, project dirty indication, file change and byte-exact restore separately |
| AU-DS-07 | Mutation N+1 races snapshot generation N | N+1 remains pending; no false clean state |
| AU-DS-08 | Observe parameterTree KVO after a structural parameter-tree change | Confirm it is not treated as arbitrary recording/Freeze dirty notification |
| AU-DS-09 | Observe AUParameter observer callback | Confirm only actual parameter changes are represented |
| AU-DS-10 | Host does not visibly mark project dirty | Record as unresolved host capability; required payload round-trip remains the pass/fail oracle |

## 10. Product consistency and open gates

Unchanged:
- DEC-025: unsaved recording buffers required by the DAW document are embedded in document state.
- DEC-042: Freeze persists the original Source Snapshot identity/range and audio.
- DEC-026: AU and VST3 remain R1 formats.
- 124 approved R1 requirements remain unchanged.
- The acceptance/release-gate traceability baseline remains 53/124; no new AC IDs are assigned here.
- Q-T15 and Q-P09 remain open.
- AR-06 remains an owner decision; this audit does not answer it.

This audit does not select AUv2/AUv3, aumu/aufm, a host minimum version, a private/host-specific notification mechanism, a dummy parameter, a retry policy or a numeric state limit.

## 11. Official Apple source register

Checked 2026-11-28:
- [AUAudioUnit.fullState](https://developer.apple.com/documentation/audiotoolbox/auaudiounit/fullstate) — persistable snapshot for user presets; bridged to AUv2 ClassInfo.
- [AUAudioUnit.fullStateForDocument](https://developer.apple.com/documentation/audiotoolbox/auaudiounit/fullstatefordocument) — persistable snapshot for user documents; bridges to ClassInfoFromDocument; falls back to fullState when not implemented.
- [AUParameterNode.token(byAddingParameterObserver:)](https://developer.apple.com/documentation/audiotoolbox/auparameternode/token%28byaddingparameterobserver%3A%29) — observer after a parameter value changes; arbitrary-thread callback and thread-safety requirements.
- [AUParameterTree](https://developer.apple.com/documentation/audiotoolbox/auparametertree) — KVO-compliant parameter tree; KVO informs hosts about parameter-tree changes.
- [AUAudioUnit.scheduleParameterBlock](https://developer.apple.com/documentation/audiotoolbox/auaudiounit/scheduleparameterblock) — schedules parameter changes and is safe from any thread context, including realtime render threads.
- [AUAudioUnit.token(byAddingRenderObserver:)](https://developer.apple.com/documentation/audiotoolbox/auaudiounit/token%28byaddingrenderobserver%3A%29) — render-cycle observer; should not make blocking calls.
- [AUAudioUnit overview](https://developer.apple.com/documentation/audiotoolbox/auaudiounit) — public AU host-facing surface reviewed for state, parameter, MIDI and render callbacks.

No host prototype, observed host result, implementation or benchmark was performed.
