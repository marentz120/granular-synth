# Phase 3 Standalone macOS Application and Audio-Device Lifecycle Audit

**Version:** 0.1 — Standalone-first lifecycle architecture, 2026-11-28  
**Status:** Architecture proposal and validation design only. No framework, macOS minimum version, device API, implementation, benchmark or test execution is approved.  
**Authority:** DEC-015/016/020/025/039/040/042/043; GS-PLT-001…004/006, GS-SMG-001…021, GS-MID-005…008, GS-NFR-001…013; companion Audio I/O, Sample/State Lifecycle, Threading/Ownership and Interface Contracts specifications.

## 1. Scope and conclusion

DEC-043 makes macOS Standalone the only active delivery and engineering target until an owner-approved Standalone readiness gate. This audit defines the missing application/device lifecycle boundary that should be closed before implementation planning advances.

The key architectural separation is:

1. **Application lifecycle:** process launch, document open/close, foreground/background, sleep/wake and orderly shutdown.
2. **Audio-device lifecycle:** device selection, stream configuration, start/stop, device loss/reappearance and reconfiguration.
3. **Project/document lifecycle:** load, dirty generations, save, autosave/recovery, close and restore.
4. **Engine lifecycle:** prepared render configuration, active runtime generation, safe-point publication and off-RT retirement.

These lifecycles interact, but must not be represented by one boolean such as `audioRunning` or one global reset. Device interruption must not silently discard the open project, unsaved recordings, Freeze snapshots, sequencer state or library references.

This document does not choose Core Audio, JUCE, AppKit/SwiftUI, a framework, a minimum macOS version, device aggregation behavior or numeric latency/resource limits.

## 2. Ownership boundaries

| Domain | Owns | Must not own |
|---|---|---|
| Application coordinator | Process/document lifecycle, user-visible status, orderly shutdown orchestration | Audio callback memory or mutable DSP state |
| Device coordinator | Selected input/output device identities, channel maps, negotiated rate/block configuration, device availability | Project musical content or sample payload |
| Render-configuration builder | Complete preallocated buffers/scratch and immutable device/render configuration generation | Active callback-owned objects before publication |
| Audio engine | Active generation, transport/render state, recorder/Freeze runtime and bounded observations | Device discovery, filesystem access or UI calls |
| Project/document service | Versioned project data, dirty/save generations, asset manifest, recovery metadata | Direct access to mutable audio-writer memory |
| Asset service | External library resolution, decode, relink/collect and immutable prepared samples | Device selection or audio callback work |
| UI/controller layer | User intent and status; controller mappings and performance operations | Direct mutation of audio-thread-owned structures |

The device coordinator and document service communicate through explicit state transitions and generation-tagged commands; neither blocks the render thread.

## 3. Application lifecycle state model

Proposed application-level states:

- `Launching`: load preferences and validate application resources; do not start audio until a complete configuration is prepared.
- `ReadyNoDocument`: application is usable; no project is open.
- `OpeningDocument`: validate manifest, resolve assets and prepare a candidate runtime off-thread.
- `DocumentReady`: project is open; audio may be stopped or running.
- `ClosingDocument`: resolve save/discard/cancel intent, stop document-owned background work and release document state safely.
- `ShuttingDown`: stop new work, settle/cancel bounded operations, stop audio and retire resources off-thread.
- `RecoveryRequired`: last project save/recovery journal indicates an incomplete or interrupted operation; user receives explicit recovery choices.

The application state is not a proxy for device state. For example, `DocumentReady + DeviceUnavailable` is a valid state: the project remains open and editable, but audio output is unavailable.

### 3.1 Document open transaction

1. Read and validate the project container header/manifest and declared lengths before large allocation.
2. Check schema compatibility and migrate metadata off-thread into a candidate document.
3. Resolve external library assets by stable identity/content hash; unresolved assets become explicit relink-required entries rather than silently substituted samples.
4. Validate embedded unsaved recordings and Freeze snapshot chunks, including completeness/integrity metadata required by DEC-025/042.
5. Run memory admission for the complete candidate, including peak coexistence with the currently open document if replacement is supported.
6. Prepare immutable sample assets, engine state and required render resources off-thread.
7. Publish the candidate document/runtime as one generation-checked transaction at a safe point.
8. Only after successful publication mark the new document active; preserve the prior document if preparation or publication fails.

The exact product policy for multiple simultaneously open documents/tabs is not decided here. Until approved, implementation must not assume multi-document concurrency.

### 3.2 Document close and application shutdown

- Closing a document with unsaved changes must present Save / Discard / Cancel semantics; no implicit discard.
- A save must complete and verify before the document is considered clean or safely closed.
- If save fails, keep the document open and preserve in-memory state; do not report a successful close.
- Stop accepting new document-scoped background operations, cancel stale work by generation, and wait only on non-RT coordinator paths.
- Audio stop is requested through a bounded lifecycle transition; the UI thread must not destroy active render resources.
- Final resource destruction occurs off the audio callback after the callback can no longer reference the retired generation.
- Application termination must not equate process exit with a successful project save. Incomplete save/recovery evidence must be surfaced on next launch.

## 4. Audio-device lifecycle state model

Proposed device states:

- `NoDeviceSelected`
- `DeviceSelected`
- `PreparingConfiguration`
- `ReadyStopped`
- `Running`
- `DeviceUnavailable`
- `ReconfigurationFailed`
- `Stopping`

Transitions are explicit and generation-tagged. The UI may display a pending configuration, but it must not claim that a device is active until the new configuration has been prepared and successfully started.

### 4.1 Configuration transaction

A configuration generation includes, at minimum:

- selected input and output device identities (stable system identifiers where available);
- selected input/output channel maps and channel counts;
- negotiated sample rate and actual/prepared maximum callback frame capacity;
- input/output stream availability and format;
- engine-owned scratch, staging and device-facing buffers required by the chosen implementation;
- a monotonically increasing configuration generation.

Preparation occurs off the render thread. Validate supported channel maps, sample rate, block capacity, byte arithmetic and memory admission before publication. Publish the complete immutable configuration at a safe point; never publish half an input/output pair or resize render buffers from inside the callback.

The active configuration remains authoritative until the replacement is ready. If the platform requires stopping the device before changing a property, represent that interval as an explicit stopped/reconfiguring state; do not pretend uninterrupted audio is guaranteed.

### 4.2 Device loss and recovery behavior

**Output device lost/unavailable**
- Transition to a safe stopped/silent render state; do not write to stale device buffers.
- Preserve the open document, patch, transport position, patterns, unsaved recordings and Freeze snapshots.
- Surface a clear status and an explicit recovery action.
- Reappearance of the same device may be offered as a candidate, but restart only after the device/configuration is revalidated and the user-visible state is clear.

**Input device lost/unavailable while output remains available**
- Keep output and internal synthesis running if the active output configuration remains valid.
- Mark external input unavailable; feed defined silence/invalid-input status into live-input routes without dereferencing stale input buffers.
- Stop or safely finalize input-dependent recording according to the recorder's committed-frame boundary; preserve all valid captured frames and report that capture was interrupted.
- Do not silently substitute another microphone/input device or start recording from it. User must explicitly select/confirm a new input source.

**Input and output share one device and the device is lost**
- Treat the configuration as unavailable as a whole; do not assume output can continue through an invalidated shared device handle.
- Preserve project/runtime document state and recover through a complete new configuration transaction.

**Sleep/wake or device format change**
- Invalidate the old device/configuration generation.
- Re-query device availability and negotiated formats outside the callback.
- Prepare a new render generation and publish only when complete.
- Stale callbacks/completions from older generations must be ignored safely.
- No sample-rate conversion, buffer resizing, file I/O or memory allocation occurs in the render callback.

The exact policy for automatic restart after sleep/wake is deliberately left open pending UX/product approval. The privacy rule against silent input substitution remains mandatory.

### 4.3 Device identity and persistence

Separate user preferences from project content:

- **Application preferences:** preferred input/output device identities, channel maps, last-used device selection and UI preferences.
- **Project content:** logical layer input routing, recording/Freeze content, musical state, asset references and any explicitly project-scoped audio configuration.
- A saved device identity is a preference, not a guarantee that the device exists on another Mac or after reconnect.
- If a preferred device is missing, keep the project open in a device-unavailable state and ask the user to select a device. Never rewrite the project to a different device automatically.
- Do not serialize ephemeral device handles, callback pointers or OS object references into the project file.

The exact cross-machine policy for device preferences and project-specific channel maps remains an explicit product/UX question.

## 5. Project persistence boundary — DEC-025 and DEC-042

The Standalone project/document is the authoritative persistence container for the current workstream; plugin-host state assumptions are not the design basis.

Required content:
- patch/layer/engine and parameter state;
- sequencer patterns, chains, performance sets and relevant transport/recall state as defined by product specification;
- all unsaved recording buffers required by DEC-025;
- all Freeze source snapshots and state required by DEC-042;
- external library asset identities, content hashes and relink metadata;
- schema/version and complete payload manifest with lengths/integrity data.

Application preferences such as a machine's selected physical audio device are stored separately unless a later owner decision explicitly makes a subset project-scoped.

### 5.1 Save transaction and dirty generations

Use distinct monotonic generations for document mutations and committed persistence:

- `DocumentGeneration`: increments when persistent project content changes.
- `SnapshotGeneration`: immutable snapshot captured for a save attempt.
- `CommittedSaveGeneration`: last generation whose complete container was written, verified and atomically committed.
- `PendingSaveGeneration`: newest document generation not yet committed.

A save of generation N must not mark generation N+1 clean if the document changes during the write. If the user edits/records/freezes while N is being saved, N may commit successfully while N+1 remains dirty and pending.

Proposed file transaction:
1. Capture a coherent immutable snapshot with recording committed-frame watermarks and Freeze snapshot generations.
2. Write a temporary candidate file in the target volume/directory using a documented container layout.
3. Flush and close using the selected platform-supported durability semantics.
4. Re-open/validate header, manifest, chunk bounds and integrity metadata.
5. Atomically replace the previous project file using a platform-supported operation.
6. Only then advance `CommittedSaveGeneration`; retain the previous valid file or recovery journal until the commit outcome is known.

Exact fsync/durability guarantees, journal layout, backup retention and filesystem-specific atomicity are engineering decisions to verify for the selected macOS implementation. Do not claim crash-proof durability without evidence.

### 5.2 Autosave and recovery

Autosave is not a substitute for explicit Save. Its cadence, retention count and storage policy are not fixed here.

Design requirements:
- Autosave snapshots are versioned, generation-consistent and written through the same validation/commit protocol.
- A crash/interruption must not overwrite the last known-good project with a partial candidate.
- Recovery discovery distinguishes the last explicit save, valid autosave candidates and incomplete/corrupt temporary files.
- Present recovery candidates with timestamps and integrity status; do not silently replace the user's last explicit save.
- Recovery restore uses the same preflight validation, memory admission and atomic runtime publication as ordinary document open.
- External asset loss is reported separately from corruption of embedded recording/Freeze payloads.

## 6. Cross-lifecycle invariants

1. Device loss is not document close, project reset, transport reset or recording deletion.
2. Device reconfiguration is a complete generation transaction; no partially configured render state is visible to the callback.
3. Old device/configuration resources are not freed until no callback can reference them; retirement is off-thread.
4. Input loss never causes silent input-device substitution or unintended recording.
5. Output loss never causes writes through stale output buffers.
6. Project save is independent of device availability; a project can be saved while audio is stopped/unavailable.
7. Save success means the complete required DEC-025/042 payload was committed and verified, not merely that a snapshot was assembled.
8. A save race cannot mark newer edits/recording/Freeze state clean.
9. Document open/restore failure preserves the currently active document/runtime.
10. Shutdown never relies on the audio callback to perform disk I/O, wait for workers or destroy large objects.

## 7. Standalone acceptance and Phase 5 fixture design

Design only; no tests executed and no thresholds invented.

| Fixture | Setup / fault injection | Required observable result |
|---|---|---|
| DEV-01 | Launch with no preferred device available | App opens; project remains accessible; no silent fallback device |
| DEV-02 | Remove output device during playback | Safe silence/stop; no stale-buffer access; document and persistent state preserved |
| DEV-03 | Remove input while output remains active | Synthesis/output continues; live input marked unavailable; recording boundary preserved; no alternate input selected |
| DEV-04 | Remove a shared input/output device | Entire invalid configuration stops safely; document remains open |
| DEV-05 | Reconnect device with changed sample rate/channel map | New generation prepared and validated before restart; stale generation rejected |
| DEV-06 | Sleep/wake with device unavailable on wake | Explicit unavailable state; no crash or automatic input substitution |
| DEV-07 | Device reconfiguration while voices/grains are active | Safe-point transition; no use-after-free; defined voice/transport behavior recorded as an open acceptance detail |
| DOC-01 | Open project with missing external library sample | Unrelated patch/sequencer state restores; missing asset has explicit relink state |
| DOC-02 | Open project with corrupt embedded recording/Freeze chunk | Corruption is explicit; no silent replacement with silence; unrelated valid state preserved where safe |
| DOC-03 | Fail project write before atomic replacement | Previous valid project remains authoritative; document remains dirty |
| DOC-04 | Crash/interruption while writing temporary candidate | Next launch offers only validated recovery candidates; partial file not treated as committed |
| DOC-05 | Mutate recording/Freeze/document while save generation N is in progress | N may commit; newer generation remains dirty and is saved later |
| DOC-06 | Open/restore candidate exceeds memory admission | Candidate rejected before publication; prior active document remains intact |
| DOC-07 | Close document with dirty state and choose Cancel | Document remains open and unchanged |
| DOC-08 | Close document after save failure | Close is blocked; in-memory state remains available |
| DOC-09 | Save project while audio device is unavailable | Save completes if persistence resources are available; device state does not block document save |
| DOC-10 | Restore DEC-025 recordings and DEC-042 Freeze snapshots | Required payloads, generations, frame ranges and metadata round-trip completely |

No numeric device timeout, buffer-size support, autosave interval, memory cap, file-size cap or crash-durability claim is approved by these fixtures.

## 8. Open decisions and deferred details

Remain open and must not be guessed:
- Q-T01/Q-T03 framework, macOS minimum and architecture support.
- Q-T04/Q-T16 decoder and sample-rate conversion implementation.
- Q-T17 supported sample-rate/block-size/latency envelope.
- Numeric memory admission and maximum recording/Freeze capacity.
- Exact device API, aggregate-device support, channel-map UI and automatic sleep/wake restart policy.
- Project container byte layout, compression, durability semantics, autosave cadence/retention and backup policy.
- Whether multiple project documents may be open concurrently.
- Exact transport/voice behavior while output is unavailable and on successful restart.
- Whether device preferences or selected channel maps are project-scoped.

These questions do not justify reopening approved DEC-025, DEC-039, DEC-040 or DEC-042 product behavior. Plugin-specific host work remains deferred under DEC-043.

## 9. Phase 3 exit contribution

For the Standalone-first path, this audit supplies a proposed ownership/state boundary and validation inventory for application lifecycle, device lifecycle and project persistence. It does **not** close Phase 3 by itself. Exit still requires the relevant owner/technical decisions, requirement-level traceability, approved architecture choices and explicit resource evidence gates. No production implementation, benchmark or Phase 5 execution is authorized here.

## 10. Document/device concurrency envelope — 2026-11-29

The required overlap and root-transaction register is maintained in [PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md](PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md).

- A candidate document/runtime restore must coexist with the current valid runtime until validation and safe-point publication succeed; failure disposes the candidate before releasing its reservation.
- The restore's sample decode, asset resolution, graph preparation and render preparation are child operations of one root document transaction unless a separately owned allocation/capacity claim is created.
- Multiple simultaneously open documents/tabs remain explicitly undecided. No multi-document feature or concurrency maximum is inferred.
- Device reconfiguration includes candidate configuration/scratch while the active configuration and any in-flight old callback remain valid; old resources retire only after callback quiescence.
- Recording/save/Freeze generation overlap follows DEC-025/042 and the state-I/O contract. AC-AUD-028 remains open.


## 11. Worker versus callback quiescence for device and application lifecycle — 2026-11-29

See [PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md](PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md).

- Render-configuration building is a non-RT preparation attempt. Its completion proves only that the candidate was prepared and its result reconciled; it does not prove that an old device/audio callback has stopped referencing the active generation.
- Reconfiguration/stop must separately establish audio-consumer quiescence under the selected Standalone API before old scratch, queue or device-facing storage is disposed. Callback silence or a device-selection UI change is not sufficient evidence by itself.
- Application close seals new document-scoped dispatch, requests cancellation and coordinates child-result reconciliation, audio stop, callback quiescence, reader release and non-RT disposal. It does not treat process exit or UI cancellation as successful save/termination.
- Exact stop/reconfigure/unregister callback guarantees remain OPEN until the device API and macOS target are selected and verified. No automatic sleep/wake restart or multiple-open-document policy is inferred.

RES-FENCE-08/11 are planned only. Q-T01/Q-T03/Q-T17 and owner policy remain open.

## 12. API evidence for device stop and callback quiescence — 2026-11-29

See [PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md](PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md).

- The reviewed Core Audio public references describe AudioDeviceStop as stopping the selected IOProc and AudioDeviceDestroyIOProcID as destroying its registration; they do not state that either call returns only after every already-entered IOProc invocation has returned.
- The AudioDeviceCreateIOProcIDWithBlock reference describes synchronous dispatch and retained queue/block ownership until matching destruction; it is not treated as a destroy-time callback drain.
- Device reconfiguration must retain the old callback context, render configuration, scratch and queue storage until callback-entry closure, all in-flight returns and audio-consumer retirement are independently proven.
- A successful stop/destroy status, silent output or candidate-generation publication is not sufficient evidence to free the old generation.

RES-QUIESCE-08/09 are planned only. Q-T01/Q-T03/Q-T17 and exact API/macOS-target evidence remain open. No Core Audio API or framework is selected.

## 13. Per-domain IOProc and property-listener seal boundary — 2026-11-29

Normative matrix: [Per-Domain Callback Admission and Seal Boundary Matrix](PHASE3_PER_DOMAIN_CALLBACK_ADMISSION_AND_SEAL_BOUNDARY_MATRIX.md).

- IOProc stop and registration destruction remain distinct from proof that no new callback can enter and all prior callbacks returned. Old render/configuration/scratch/queue storage stays charged until callback anchor/payload barriers, audio-consumer drain and applicable readers close.
- Property-listener removal is not treated as a drain of blocks already queued or executing. A queue barrier is only a candidate after no-later-enqueue is established for the exact listener generation and the barrier covers its dispatch queue.
- The order of payload-admission seal relative to source stop remains OPEN. Early seal requires an approved bounded fallback; no silence/drop behavior is inferred.
- RES-DOMAIN-01…06 are planned only. Q-T01/Q-T03/Q-T17, exact API/macOS-target guarantees and callback/queue maxima remain open. No Core Audio API or framework is selected.


## 14. Aggregate shutdown dependency graph and clean-shutdown eligibility — 2026-11-29

The aggregate dependency contract is [PHASE3_STANDALONE_SHUTDOWN_DEPENDENCY_GRAPH_AND_STATUS_PROPAGATION.md](PHASE3_STANDALONE_SHUTDOWN_DEPENDENCY_GRAPH_AND_STATUS_PROPAGATION.md).

- Shutdown is a partial order of independently owned obligations, not one `audioRunning` flag or one timeout. The application coordinator aggregates owner-reported evidence; it does not claim callback return, worker termination, save commit or disposal on another owner's behalf.
- Ordinary user-originated admission is sealed for the exact closing generation. Already accepted roots/children remain accounted and must complete or be cooperatively cancelled, have side effects/final writers closed, and have terminal outcomes reconciled.
- Teardown-only recording finalization, persistence, callback unregister, reader release and retirement may use only bounded close-scope capacity already reserved by the corresponding resource/root. This is not an unbounded admission bypass; numeric capacity and implementation remain OPEN.
- Audio/MIDI/device stop, external no-future-entry, in-flight callback return, audio/queue consumer drain, source-reader release, worker/child completion and non-RT disposal remain independent predecessors to retirement.
- A final save requires a stable recording committed-frame watermark, a terminal Freeze outcome under the approved policy, coherent DEC-025/042 payloads, serializer/copy reader release and exact verified commit. Explicit Discard is distinct from timeout or cancellation; no implicit data loss is inferred.
- Save failure, OutcomeUnknown or any unresolved external callback/worker/reader/disposal obligation prevents `CleanShutdownEligible`. Independent domains may continue safe drain/disposal while the affected identity remains quarantined.
- Process-exit/unload behavior with an externally reachable unresolved anchor remains open under Q-T01/Q-T17. No forced free, unload or clean-shutdown claim is authorized.

This refinement adds no product behavior or readiness closure. AC-AUD-028 remains owner-gated; Q-T01/Q-T03/Q-T15/Q-T16/Q-T17 and all close-scope/domain maxima remain OPEN.

## 15. Device and render-generation ownership transfer — 2026-11-29

Normative cross-domain matrix: [Per-Domain Ownership Transfer and Persistent Resource Lifecycle Matrix](PHASE3_PER_DOMAIN_OWNERSHIP_TRANSFER_AND_PERSISTENT_RESOURCE_LIFECYCLE_MATRIX.md).

- A device-configuration root owns its prepared candidate and all reservations until the device-generation activation boundary. Completion of candidate construction does not transfer ownership of the old device or render generation.
- The active Device Runtime and Active Render Runtime are distinct domain owners even when one reconfiguration transaction prepares both. A single candidate publication must not erase either domain's callback, reader or disposal obligations.
- The displaced IOProc/Render generation remains charged through external no-future-entry, in-flight callback return, audio-consumer drain and source-reader quiescence. Device Stop/Destroy alone is not a release predicate.
- A device-loss path does not silently choose another input or output device. User-visible device selection/recovery remains governed by the existing lifecycle audit.
- RES-DOMOWN-09/10 are planned fixtures only. Q-T17, Q-T01/Q-T03, callback maxima and device API evidence remain OPEN; no API or numeric capacity is selected.


## 16. Device/render and MIDI partial-activation recovery boundary — 2026-11-30

Normative companion: [Cross-Namespace Transaction Commit, Partial Activation & Recovery Proof](PHASE3_CROSS_NAMESPACE_TRANSACTION_COMMIT_AND_PARTIAL_ACTIVATION_RECOVERY_PROOF.md).

- Device configuration, IOProc registration/anchor, render generation and source readers are separate participants even when prepared by one reconfiguration request. Their authority points and external callback fences are not collapsed into one transaction-success flag.
- A dependent render candidate is not published until its declared device prerequisites have valid commit evidence. If device state commits but callback/render activation is OutcomeUnknown or rejected, preserve the old callback/render resources and quarantine the unresolved dependency closure; do not infer a fallback device or forced stop behavior.
- MIDI endpoint, producer epoch, queue-set generation and routing consumer remain separate. New events are not routed through a successor queue until the successor ingress/routing gate commits; old events retain the old producer/queue identity until independently drained/reconciled.
- Partial activation is represented as an owner-reported participant state vector. Independent safe drains may continue; a dependent participant cannot be marked active from another participant's success.

No device fallback, MIDI reconnect UX, callback API guarantee, compensation algorithm or numeric capacity is selected. Q-T01/Q-T03/Q-T17 and producer/callback maxima remain open.

## 17. Operation-indexed device and shutdown failure-cut obligations — 2026-11-30

Normative companion: [Per-Operation Failure-Cut Reachability and Incremental Recovery-Vector Audit](PHASE3_PER_OPERATION_FAILURE_CUT_REACHABILITY_AND_INCREMENTAL_RECOVERY_VECTOR_AUDIT.md).

- Device reconfiguration is admitted as one root envelope covering candidate device/render bytes, callback anchor/payload, completion and retirement capacity. Device commit does not by itself activate a dependent render generation.
- A partial Class C result preserves the committed device participant and blocks dependent render activation. Only declared, pre-reserved forward recovery or quarantine is permitted.
- Old IOProc/anchor/payload and render resources remain charged until platform no-future-entry, in-flight callback return, audio-consumer drain, source-reader quiescence and non-RT disposal are independently evidenced.
- If shutdown overlaps device reconfiguration, the manifest references the existing operation/participant reservations; unresolved callback or retirement obligations prevent clean status. No duplicate byte charge or timeout-based release is allowed.

RES-OPFC-05…07/13/14 are planned only. Q-T01/Q-T03/Q-T17 and callback/reconfiguration maxima remain OPEN. No Core Audio API, device fallback or process-exit policy is selected.
