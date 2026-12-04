# Sample and State Lifecycle Specification

**Version:** 0.5 — host render-capacity and scratch admission added  
**Status:** Proposed; requires architecture and owner approval. No implementation is authorized.  
**Authority:** DEC-025/028/040, GS-SMG-001…021, GS-PRS-005/006, Q-T04/Q-T05/Q-T15/Q-T16.

## 1. Product policy (fixed by Phase 2)

- Unsaved recording buffers are embedded in plugin state (DEC-025).
- Existing library samples are external references; the product supports relink and collect.
- Granular sample duration target is at least six minutes stereo per layer at 48 kHz, subject to measured feasibility and safe memory use (DEC-028).
- Mono live input is centered and made available to both sides of stereo layer processing; explicit LL/RR duplication is not the default (DEC-040).
- R1 imports WAV, AIFF and FLAC, mono or stereo; R1 export is WAV.
- No file decoding, sample-rate conversion, file I/O or dynamic allocation occurs in the audio callback.

## 2. Asset model

Distinguish three concepts:
- **Library asset:** user-managed file in the searchable library; referenced by stable asset identity, content hash and source URI/path.
- **Prepared sample:** immutable decoded runtime representation for DSP, with native sample rate, channel count, frame count, audio payload and optional analysis products.
- **Recording buffer:** mutable capture resource owned by the active layer/master recorder; once stopped/committed it becomes a recorded asset and may be embedded in plugin state until exported/collected.

A patch refers to an asset identity, not a raw pointer or transient filesystem path. Runtime handles are rebuilt when state is restored.

## 3. Load and replacement lifecycle

1. Resolve the asset reference and verify existence/readability.
2. Reserve the expected memory admission for decode output, guard regions, metadata and any required conversion before committing to the load. Reservation is accounting, not an allocation on the audio thread; if reservation fails, reject before disturbing the active asset.
3. Decode and validate off-thread; reject unsupported/malformed input without changing the active sample.
4. Convert to the internal sample representation and prepare guard regions and required metadata.
5. Build waveform overview progressively; optional analyses (onsets, centroid, zero crossings) are separate cancellable jobs and must not hold the audio publication slot.
6. Assign a monotonically increasing request generation per asset slot. A newer request may supersede an older prepared-but-not-published request; a stale completion must not replace a newer accepted request.
7. Publish the completed immutable prepared sample to the audio thread using the bounded structural-command protocol. Ownership transfers only after successful publication; if publication fails, the producer retains responsibility for the prepared object and its reservation.
8. Swap at a documented safe point. The active handle changes atomically; any existing voice, grain or sampler head that still reads the old asset must retain its own valid lifetime handle until it has stopped referencing it.
9. Retire the old runtime handle off-thread only after all audio readers have relinquished it. Retirement-queue saturation must retain ownership in a preallocated bounded fallback and must never drop, destroy or block on the audio thread; the required fallback capacity and saturation proof remain engineering gates.
10. Release unused reservation and prepared resources on the non-RT owner path after cancellation, stale-generation rejection or failed publication.

Missing library files do not crash the host. User can relink by content hash or explicit file selection. A failed replacement leaves the currently active sample intact. The system must report whether a request was rejected, superseded, prepared, published or activated; “load complete” must not be reported merely because decoding finished.

## 4. Sample-rate policy

Q-T04 remains open. Candidate A (retain source-rate data and include sourceRate/hostRate in playback increments) is preferred for memory efficiency but requires measured interpolation/aliasing quality. Any SRC, if selected, runs off-thread.

Required validation matrix:
- Host rates: proposed 44.1, 48, 88.2, 96, 176.4 and 192 kHz.
- Source rates both matching and mismatching host rate.
- Forward/reverse, high/low pitch, loop boundary and fractional playback increments.
- Granular and Sampler paths independently.
- No clicks, unstable pitch, out-of-bounds reads or uncontrolled aliasing.

The final supported matrix must be explicit; proposed rates are not considered approved until verified.

## 5. Memory and resource admission

The six-minute stereo 48 kHz float32 target is 138.24 MB decimal per layer (raw audio payload), approximately 553 MB for four layers. This excludes analysis, guard frames, recording buffers, temporary copies, allocator overhead, voices, grains, effects and UI waveform data.

If all four six-minute sources are each copied into a distinct full-length Freeze snapshot, source plus snapshot audio alone can reach approximately 1.106 GB decimal (1,105,920,000 bytes, about 1.03 GiB). This is a capacity-planning scenario, not an approved memory budget; it excludes active recording headroom and all other runtime/state overhead. Immutable library samples should not incur a redundant copy.

The runtime must maintain separate accounting for:
- prepared library samples;
- active and pending sample replacements;
- live recording buffers;
- committed but not exported recording buffers;
- Freeze snapshots and the source-retention/rotation headroom needed while snapshots are prepared;
- analysis products;
- serialization staging buffers;
- engine/voice/grain/FX memory.

When a new sample or recording would exceed a safe measured budget:
- reject or stop the new operation before memory corruption or process instability;
- preserve the last valid active sample and valid captured audio;
- present a clear user-visible status;
- never silently truncate a saved recording or evict an in-use sample;
- do not attempt disk streaming in R1 unless separately approved and specified.

The actual budget, warning threshold and admission policy require reference-machine measurement in Phase 3/5. The arithmetic above is not a process-memory budget.

### 5.1 Admission and reservation transaction

Memory admission must account for peak coexistence, not only the steady-state size of the final asset. A replacement can temporarily require the active old asset, decoded/prepared new asset, guard/analysis data, voices or grains still reading the old asset, and retirement backlog at the same time.

Use a non-RT reservation lifecycle:
1. Estimate and reserve the operation's bounded worst-case payload categories before decode/copy begins; label estimates as estimates until exact sizes are known.
2. Reconcile the reservation against actual decoded frame/channel/format sizes before publication. If the actual requirement exceeds the reservation or safe budget, reject the prepared result and preserve the active asset.
3. Keep the reservation charged while the payload is pending publication, active, referenced by voices/grains, or awaiting retirement. Do not release accounting at pointer swap if readers still retain the old asset.
4. On cancellation, supersession, decode failure or publication rejection, release the reservation only after the corresponding non-RT owner has disposed of the prepared payload.
5. Never evict an asset that is active, referenced by a voice/grain, retained by Freeze, or required by an unsaved recording/state snapshot.
6. If retirement backlog prevents safe admission, reject/defer the new operation with visible status; do not reuse memory whose lifetime has not ended.

The reservation ledger must distinguish committed bytes from reserved-but-not-yet-materialized bytes and must avoid double-counting shared immutable library assets referenced by multiple layers. It must also distinguish logical ownership from physical copies: a shared handle is not a second sample payload, while a Freeze copy or serialization staging buffer is.

No numeric headroom, warning threshold, maximum concurrent replacement count or fallback-slot count is set here. These require measured workload evidence and a bounded concurrency model before implementation.

### 5.2 Render-time block capacity and transient scratch admission

Render-time scratch is a separate ledger category from resident samples and recordings. It is sized once per prepared host/device configuration from the negotiated maximum block, not from the actual callback length.

- AU capacity is `maximumFramesToRender`, established before render-resource allocation.
- VST3 capacity is `ProcessSetup::maxSamplesPerBlock`, established while inactive.
- Standalone capacity is the configured device callback maximum.
- Let `B` be prepared capacity and `N` the actual callback frame count. Require `N <= B`; no render callback may grow, shrink, allocate or free scratch.
- A call above `B` is a bounded adapter/configuration failure. Do not index beyond prepared storage or attempt an in-callback resize; exact host error/status mapping remains adapter-specific.
- VST3 zero-bus parameter flush is not an audio render and must not access render scratch or advance audio/transport.

For float32 scratch, the payload estimate is `B × 4 × C` bytes, where `C` is the number of channels actually materialized in engine-owned scratch. If all five stereo output buses (master + four layer stems) were copied to scratch, that component would be `40 × B` bytes. One additional stereo input staging copy would add `8 × B` bytes. These are conditional arithmetic examples, not a requirement to copy host buffers.

Host input/output buffers are borrowed for the callback and are not engine-owned scratch. Count only actual internal working planes, staging copies, alignment/guard space and algorithm-specific workspaces. A read-only live-input view may be shared/fanned out to multiple layer processors without duplicating its audio payload. Physical input bus count/channel layout is negotiated by the adapter; the one-stereo-input host test configuration is not a product-level cap (DEC-020).

Use checked wide byte arithmetic (candidate `uint64_t`) and validate that each allocation size fits `size_t` before allocation. `float32` sample width and a 32-bit `FrameCount` do not imply a 32-bit process. The current macOS architecture investigation concerns x86_64/arm64; Q-T03 remains open and no 32-bit macOS target is approved or implied. Long recording/frame totals and serialized byte lengths remain 64-bit.

All scratch is prepared/reserved off the render thread and belongs to a lifecycle generation keyed by sample rate, maximum frames, input/output bus arrangement and any format that changes buffer shape. Reconfiguration follows the AU/VST3/Standalone lifecycle in the Plugin Component and Bus Specification. Publish only a complete prepared generation; retain the old generation until no callback can reference it, then retire it off-thread.

See `PHASE3_MEMORY_ADMISSION_AND_RENDER_CAPACITY_AUDIT.md` for equations, conditional examples and planned validation cases. Numeric headroom, block-size range, maximum input channels and memory budgets remain open; no benchmark or runtime measurement was performed.

## 6. Recording lifecycle

States:
- `Idle`
- `Armed`
- `Recording`
- `Stopping`
- `CapturedUnsaved`
- `CommittedAsset`
- `Exporting`
- `Error/CapacityReached`

Per-layer recorders and the stereo master recorder are separate assets. Recording is written into preallocated buffers/rings; disk writing and WAV export happen off-thread. A buffer-full or resource-exhaustion condition stops capture safely, preserves valid frames and informs the user.

Recommended architecture defaults (proposal pending owner review and host validation): per-layer capture is post-FX and pre-layer-fader, independent of layer fader/mute/solo; a muted or solo-isolated layer continues recording its own stem when armed. Master capture is the final stereo master mix after layer faders/mute/solo and before host output, including both the wet layer-routed live input and the required parallel dry live-input path. The parallel dry live-input path to the master is required by GS-ARC-007; the master recording tap must include it. These tap positions are engineering recommendations, not new approved product requirements. Exact start modes, stop semantics and loop/scroll behavior remain to be specified and tested.

## 7. Plugin state and persistence — DEC-025 implementation

### 7.1 Required policy

- Unsaved recording buffers are embedded in plugin state.
- Existing library samples are referenced externally and support relink/collect.
- Do not convert this to “embed opt-in” or “reference-only” without a new owner decision.

### 7.2 Proposed state structure

Use a versioned manifest plus binary audio payload chunks:
- manifest: schema version, product version, patch/layer state, asset references, hashes, recording metadata, sample format/rate/channel/frame metadata;
- embedded chunks: unsaved recording PCM payload, with length and checksum;
- external references: stable asset ID, content hash, original path/URI and relink metadata;
- migration metadata: source schema version and explicit migration steps.

The Standalone project-file candidate is a single self-contained container with a versioned header, UTF-8 manifest, binary chunks and a completion footer. JSON is one candidate manifest encoding, not an approved format. The exact byte layout, codec, extension and limits remain open under Q-T15; AU/VST3 host transport is deferred under DEC-043. Avoid base64-encoding large audio payloads into JSON.

### 7.3 Save/restore behavior

**Capture and save**
- State save operates on an immutable, internally consistent snapshot; it never reads mutable audio-writer memory directly and never blocks the audio thread.
- The capture descriptor records a state generation and the committed-frame/source-generation tuple for each unsaved recording and Freeze snapshot. A snapshot must not combine metadata from one recording generation with audio from another.
- Recording capture uses the same bounded retention/lease principle as Freeze: committed frames are not automatically immutable while a rolling ring continues to write. The capture coordinator reserves retention or copies into a pre-reserved immutable staging region off-thread; if it cannot guarantee a stable read, capture fails before returning a snapshot. The audio writer never waits for serialization.
- All unsaved recording payloads required by DEC-025 are part of one save manifest transaction. The serializer must not mark the state complete if any required recording or Freeze chunk is absent, truncated or checksum-invalid.
- Host state callbacks may impose synchronous API constraints. The adapter must follow the specific host callback contract; it may use a previously prepared immutable snapshot or a bounded capture/copy path, but must not wait for disk I/O, an audio-thread acknowledgement or global audio quiescence. If the required bounded snapshot is not ready within the host's permitted contract, return a documented save failure rather than omit audio.
- Serialize large audio payloads as binary chunks; do not base64-encode them into JSON. Chunk order, lengths, format, sample rate, channel count, frame range, source generation and checksum are recorded in the manifest.
- For a plug-in-owned standalone preset/project file, write and verify a temporary candidate before platform-supported atomic replacement; the previous valid file remains authoritative until replacement succeeds. For a host-owned AU/VST3 state stream, the plug-in does not control rename, fsync, rollback or the host's project transaction. Emit a self-validating envelope with a completion marker, return stream failures, and reject incomplete state on restore; do not claim the host preserves its previous project unless that host behavior is documented and tested.
- If embedded recordings exceed the defined size/time budget or the host cannot accept the payload, do not silently omit them. Return a documented failure or use a verified host-supported chunking strategy; notify the user and preserve the in-memory recording.

**Restore**
- Inspect container bounds, manifest schema/version, chunk lengths and checksums before allocating large payloads. Reject impossible lengths, overflow, unsupported formats and malformed manifests safely.
- Migrate metadata and prepare embedded recordings, Freeze snapshots and external sample references off-thread. Apply memory admission before allocating/decoding the full restore payload.
- Missing external library files do not invalidate unrelated patch/sequencer state; restore the rest with an explicit relink-required status and stable unresolved asset identity.
- Corrupt or unsupported embedded audio is never silently replaced by silence or omitted. Mark the affected recording/Freeze asset unavailable with explicit recovery status while preserving unrelated valid patch state where safe.
- Prepare the complete candidate runtime graph off-thread. Do not mutate the active project incrementally while decoding. Publish a validated restore transaction at one documented safe point; if preparation/publication fails, keep the previous active runtime intact.
- After successful publication, retire the previous runtime and release restore staging resources through the non-RT ownership path.

The maximum embedded state size, compression policy, chunking strategy, capture deadline, host-specific synchronous callback handling and recovery UI remain unresolved until host prototypes and reference tests are complete.


### 7.4 Container framing and host transport

The canonical state payload is framework-independent. The active Standalone target stores it in the application-owned project container; future AU/VST3 adapters may transport the same logical state through host APIs after DEC-043 is reopened. Neither host API defines the product's internal container format.

- AU exposes persistable dictionary snapshots through fullState (user-preset context) and fullStateForDocument (document context). The adapter must not persist transient stream formats. A property-list-compatible binary payload representation and the maximum payload size must be verified in each target host; the dictionary API does not prove arbitrary-size streaming.
- VST3 component state carries the engine/document payload. Controller state is separate and should contain only controller/UI-specific state not already represented in component state. Restore ordering remains component setState, controller setComponentState, then controller setState.
- VST3 IBStream uses int32 byte counts for read/write and int64 positions for seek/tell. Transfer large payloads in bounded slices, check actual bytes transferred, and handle short transfer, end-of-stream and zero progress. Do not require seeking for the core container.
- IStreamAttributes is optional context metadata. Use it only as a hint for Project/Default/TrackPreset context; parsing must succeed or fail from the container itself.

The proposed envelope is a fixed versioned header, a UTF-8 manifest, binary chunks and a completion footer. The manifest declares schema/minimum-reader versions, state scope, required features, stable parameter/layer state, external references, and a complete chunk directory. Each chunk declares identity, semantic type, required/optional status, stored/decoded lengths, encoding, integrity algorithm/digest and audio metadata where relevant. Exact byte layout, endianness, field widths and digest algorithm remain open under Q-T15.

### 7.5 Schema migration

Container-envelope version and product-state schema version are separate. Migrations are deterministic, ordered, metadata-first and off-thread. Validate framing and bounds before migration; reserve memory before decoding large payloads; retain the original state until the migrated candidate is fully validated and successfully committed. Unknown optional fields may be ignored under an explicit compatibility rule; unknown required features, unsupported future schemas and failed migrations must reject safely. Audio conversion is a separate off-thread operation with its own admission reservation. No automatic downgrade or destructive best-effort migration is permitted.

### 7.6 Stream completion and failure semantics

A host-owned state stream is not a plug-in-owned file. The plug-in cannot guarantee host-level atomic replacement or rollback. The container must therefore be self-validating and incomplete until its final completion marker is present. A short write, stream error or missing marker is a failed save, never a reduced successful state. For a standalone file owned by the application, temporary-file replacement may provide an atomic publication boundary, subject to the platform's actual same-volume replacement semantics.

A restore validates header, manifest, required feature set, all chunk extents/lengths and integrity metadata before publishing anything. The active runtime is unchanged until one complete candidate graph is committed. On any pre-commit failure, retain the prior runtime and expose an explicit error/relink status.

### 7.7 Scope and unresolved compatibility limits

DEC-025 requires unsaved recordings in DAW document state; DEC-042 requires Freeze snapshots to persist with that state. Whether a user preset also embeds those payloads is not explicitly settled and must not be inferred from the AU API's user-preset property. Maximum embedded size, compression, chunk size, AU Data representation, host callback deadline and migration retention remain open. See PHASE3_STATE_CONTAINER_AND_MIGRATION_AUDIT.md.

## 8. Collect and relink

- Collect copies referenced library assets into a user-selected project/package location and updates references only after successful copy and verification.
- Relink supports exact content-hash match first, then explicit user-selected replacement.
- Replacements with mismatched content hashes require explicit confirmation; do not silently substitute a different recording.
- Collect/relink must not mutate the original library source by default.
- Plugin state must remain portable when all referenced assets have been collected to a known package location.

## 9. Freeze integration (approved product behavior — DEC-042)

- Freeze creates an immutable snapshot of the layer's current valid source region, respecting active crop/loop bounds and excluding uncommitted frames.
- For a rolling source, committed frames may still be overwritten when the ring wraps. Before off-thread copying, the system must reserve a bounded retention lease (for example, pinned preallocated pages or segment rotation) that prevents the selected region from being overwritten. The exact mechanism and spare-capacity requirement remain engineering work.
- Recording remains independently armed and continues into a separate writable region while the lease is held. The audio thread must never wait, copy a large region or write into leased pages. If retention cannot be guaranteed, Freeze fails before switching sources; the previous source and recorder state remain unchanged and the failure is visible.
- The source snapshot is prepared off-thread and published through the bounded structural-command path; the audio callback only switches to a ready snapshot.
- Existing grains/voices, new notes, sequencer, MIDI, modulation, envelopes, shared transport and layer FX continue normally.
- Independent recording continues at its defined tap. Freeze does not start/stop the recorder or mutate the frozen snapshot.
- Thaw crossfades back to the prior live/rolling source. Static library samples report already static or disable redundant capture.
- Global Freeze is prepared and published as one bounded transaction with four per-layer outcomes, not four independent queue commands. All ready layers switch at the same logical boundary; failed layers remain on their previous source, and partial failure is visible. Failure to publish the transaction leaves all layers unchanged. **Owner-review item:** the proposed partial-preparation behavior lets ready layers switch together while failed layers remain unchanged; confirm this interpretation versus an all-or-nothing global operation before implementation.
- Freeze state and snapshot audio persist in plugin state; the snapshot is treated as an unsaved recording buffer and embedded under DEC-025.
- Memory exhaustion or source loss must fail safely, preserve the prior valid source and report status. All Sound Off does not thaw.

Numeric capture duration, memory budget, copy strategy, crossfade duration and snapshot buffer admission remain engineering decisions for Phase 3/5.

## 10. Open technical decisions

| Question | Status |
|---|---|
| Source-rate playback vs SRC | Q-T04 — proposal A preferred; measurement required |
| R1 resident memory/admission budget | Open — Phase 3/5 measurement; include simultaneous source, snapshot, recording and retention headroom |
| Rolling-source snapshot retention | Proposed bounded lease/segment rotation; exact mechanism and spare capacity require architecture review and Phase 5 stress validation |
| Decoder and malformed-file policy | Q-T16 — validate AudioToolbox coverage |
| State container format and migration | Q-T15 — single-file versioned header + UTF-8 manifest + binary chunks + completion footer proposed; JSON manifest encoding remains a candidate |
| Maximum embedded recording size | Open — host API prototype and test |
| Host state callback threading/size constraints | Open — AU/VST3 prototype |
| Exact per-layer/master record tap | Proposed: post-FX/pre-layer-fader for stems; final master pre-host-output for master capture — owner/host validation pending |
| Recording buffer capacity and overflow | Open — measured and bounded |
| Freeze interaction with recording | **Answered — DEC-042**; recorder continues independently at the proposed recording tap, while the frozen source snapshot remains immutable. Validate implementation tap equivalence in host/Standalone tests |

**Status:** Proposed engineering specification aligned with approved product policies DEC-025 and DEC-042. It does not approve a memory ceiling or a serialization container.


## 6.1 Recommended recording tap contract

| Recorder | Tap | Includes | Excludes |
|---|---|---|---|
| Layer 1–4 | Post-layer FX, pre-layer fader | Engine output, live input routed through the layer, layer FX tails | Layer fader, mute and solo state |
| Stereo master | Post-layer mix, pre-host output | Four layer contributions after fader/mute/solo, including their routed live input | Host-side processing after plugin output |

The tap is fixed for a recording take and stored in recording metadata. The UI must label the source clearly (Layer Stem or Master Mix). A muted layer remains recordable as a stem; the master naturally reflects the mute/solo mix. Recording continues independently during Freeze per DEC-042.

Validation must inject distinct test signals into each layer, toggle fader/mute/solo during capture, and compare captured stems/master against the corresponding graph nodes. No tap may read an uncommitted recording region.

## 11. MPE identity, reset and restore lifecycle — 2026-11-28

See PHASE3_MPE_RESET_STATE_RESTORE_AND_HOST_LIFECYCLE_AUDIT.md.

- Persist under DEC-025/DEC-042: patch/layer state, external references, required unsaved recording buffers and Freeze snapshot audio.
- Do not persist SourceNoteIdentity, NoteInstanceId, AU active channel leases, VST3 event-bus/noteId lookup, host event pointers, active voice handles, transport snapshots, stream formats or render scratch.
- Save does not clear live MPE identities. Restore prepares the complete candidate off RT, reserves old-plus-new peak memory and publishes one transaction at a safe render boundary.
- Failed validation, memory admission or publication preserves prior active state. Successful restore advances RuntimeStateEpoch and rejects old internal queued events.
- AU fullState/fullStateForDocument and VST3 component/controller state have distinct persistence semantics; host callback limits remain prototype gates.

AR-06 remains open: owner must choose whether voices already sounding at state-restore commit terminate or finish as non-addressable tails under the old immutable runtime generation.


## 12. Cross-host persistence evidence — 2026-11-28

See [PHASE3_CROSS_HOST_STATE_RESTORE_AND_RESET_EVIDENCE_MATRIX.md](PHASE3_CROSS_HOST_STATE_RESTORE_AND_RESET_EVIDENCE_MATRIX.md) for the Logic Pro, Ableton Live, Bitwig Studio and REAPER evidence map.

The host manuals support different levels of general project/preset persistence, but none of the reviewed material proves the complete DEC-025 custom embedded-recording payload plus DEC-042 Freeze-snapshot round-trip, atomic failure behavior, callback timing or bus activation persistence for GRANULAR SYNTH. Keep these as host-prototype gates. Do not reduce the product's required embedded payload to fit a host assumption; if a host cannot meet DEC-025 within its permitted state contract, report a compatibility blocker rather than silently omit audio.

The matrix also distinguishes host UI reset, plug-in process reload, AU/VST3 processing lifecycle and project-state restore. AR-06 remains open; no old-voice audible policy is selected.

## 13. State-save capture watermark and I/O scheduling — 2026-11-28

- A save snapshot is defined by a state generation plus a per-recording source generation and latest fully committed frame watermark. The in-flight partial block is excluded; metadata and audio must describe the same generation/range.
- A committed-frame watermark alone does not make rolling-ring memory immutable. Every off-thread read requires a generation-checked retention lease or a pre-reserved immutable copy.
- Required DEC-025 recording chunks and DEC-042 Freeze chunks form one document-state transaction. If any required chunk cannot be retained or validated, the state is not marked complete and no reduced-success payload is returned.
- The host adapter may consume a prepared immutable snapshot. It must not wait for the render thread or return a stale descriptor as a successful document save. Callback-time capture is permitted only when the host callback contract allows bounded work.
- AU fullState/fullStateForDocument must account for any complete Data materialization; VST3 IBStream must use bounded transfers and check short progress. Host callback context and payload limits remain Q-P09/Q-T15 evidence gates.
- A save lease remains active until all serializer/copy readers stop. Cancellation, stream failure and admission failure release resources off-render and leave the recording active and intact.
- Standalone file saves use a non-render I/O worker. Host-owned AU/VST3 state callbacks follow the actual host contract and cannot inherit standalone asynchronous-file assumptions.

See `PHASE3_STATE_IO_SCHEDULING_AND_PEAK_MEMORY_ADMISSION_AUDIT.md`. This addendum does not decide user-preset payload scope, a numeric capture lag/deadline, host callback strategy or maximum state size.


## 14. AU document-state failure and restore fallback — 2026-11-28

- AUv3 **fullStateForDocument** is an optional dictionary property with no separate getter error result; its nil-to-AUv2 bridge mapping and host save behavior are not documented.
- AUv2 **AudioUnitGetProperty** returns OSStatus, but host save rollback on a non-success result remains unverified.
- Apple's documented ClassInfoFromDocument-to-ClassInfo fallback applies when restoring a document. It does not establish save-time fallback, nor does a preset-only ClassInfo dictionary satisfy DEC-025 when required recording/Freeze chunks are absent.
- The AU adapter must not report a complete document save/restore from a stale, partial or preset-only payload. If the host path cannot preserve required chunks, record a compatibility blocker rather than weakening DEC-025.
- AUv2 returned CF state objects have an owned reference that must be released; nested Data backing and actual materialization are accounted separately.

See **PHASE3_AU_STATE_FAILURE_SIGNALLING_AND_DEC025_COMPATIBILITY_AUDIT.md**. User-preset payload scope, AUv3 nil mapping, host save outcome and exact host versions remain open.


## 15. Standalone project persistence authority — DEC-043

For active macOS Standalone execution, use [PHASE3_STANDALONE_PROJECT_PERSISTENCE_AND_RECOVERY_AUDIT.md](PHASE3_STANDALONE_PROJECT_PERSISTENCE_AND_RECOVERY_AUDIT.md) as the focused project-file/save/recovery design companion to this generic sample/state lifecycle specification.

- The Standalone project file is the active persistence boundary. The project container recommendation, generation-aware save commit, autosave/recovery discovery, migration and external-asset behavior are specified in that audit.
- The existing §7–§14 host callback, AU dictionary, VST3 stream, host dirty-state and host-specific persistence material remains retained reference for future format work. Under DEC-043 it is not an active Standalone blocker and must not be used to import plugin-host constraints into the standalone file-save path.
- DEC-025 and DEC-042 remain unchanged: required unsaved recording and Freeze snapshot payloads must be present and verified as one coherent document transaction.
- No exact byte-level container, codec, maximum project size, autosave cadence, filesystem durability guarantee or implementation is approved by this cross-reference.



## 12. Standalone audio-rate and decoder refinement

The active Standalone technical contract is detailed in [PHASE3_STANDALONE_AUDIO_RATE_DECODE_AND_RESOURCE_ADMISSION_AUDIT.md](PHASE3_STANDALONE_AUDIO_RATE_DECODE_AND_RESOURCE_ADMISSION_AUDIT.md).

- Keep immutable decoded sample assets at native source rate; compensate the playback phase increment using sourceRate / actual negotiated renderRate × pitch/scan ratio.
- Do not resample whole imported assets unconditionally. Any optional import/export SRC is off-thread; no SRC or file decoding is allowed in the callback.
- AudioToolbox random-access / Extended Audio File Services is the primary macOS WAV/AIFF/FLAC decoder candidate. Required format and bit-depth support must be proven by fixtures on the approved macOS/CPU matrix; a portable fallback is added only for a demonstrated required-format gap.
- The proposed 44.1/48/88.2/96/176.4/192 kHz rates and 16–4096-frame capacities are validation targets, not a promise that all devices support every combination.
- Six-minute stereo 48 kHz float32 raw payload is 138.24 MB decimal per layer. This arithmetic does not establish the process memory budget.
- Numeric grain-slot count, per-layer floor and deterministic reject/steal policy remain open under Q-T07 pending authorized reference-machine evidence.

Q-T04/Q-T16/Q-T17 remain conditional until the relevant tests pass. This section does not approve a decoder bit-depth promise, device compatibility claim or memory cap.

## 16. Cross-domain admission coordination — 2026-11-29

The Resource Coordinator contract is maintained in [PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md](PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md). This section binds the existing sample/recording/Freeze/state lifecycle to the shared ledger without changing DEC-025 or DEC-042.

- Sample replacement reserves decoded payload, guards/metadata, separately materialized analysis/conversion workspaces and any candidate-generation overlap before large allocation. The old sample and its reader-held generations remain charged until retirement.
- Recording and rolling-source capture reserve both physical pool bytes and the separate retention/writable capacity needed while immutable readers hold pages. A lease on existing pages is not a second physical allocation; a copied snapshot is.
- Freeze reserves its source-retention lease or actual copy pages plus separately allocated snapshot/workspace. The recorder continues in distinct writable capacity. Global Freeze's mixed-preparation publication policy remains blocked by AC-AUD-028.
- Save reserves coherent snapshot leases and actual serializer staging; restore reserves old runtime + complete candidate runtime + decode/migration/transport staging. Required DEC-025 recordings and DEC-042 snapshots are never silently omitted to fit a reservation.
- A failed reservation or preparation leaves the prior active sample/project/recording authoritative. Candidate allocations are disposed off RT before their reservation is released.
- Standalone file replacement, host-owned state-stream completion and runtime safe-point publication remain three distinct commit boundaries.

- Each retained source range is represented by generation-checked lease tokens that bind an exact source generation, page/segment generation and frame range. A lease is not a copy or a second physical allocation.
- When several serializers/copy readers need the same page, each independent reader has a bounded lease record; the distinct page's physical bytes and pinned-page capacity are counted once. A page becomes writable/reusable only after its final valid lease is released.
- Capture admission covers both the complete pinned-page/lease-record set and separately reserved writable pages for the recorder. Partial multi-range acquisition rolls back off-render and publishes no snapshot descriptor.
- Cancellation does not release a lease while a reader can still access it. The source generation remains charged/protected through reader quiescence; stale or duplicate release tokens cannot affect a later page incarnation.
- A structural replacement also requires a retirement credit for the displaced generation before publication. The prior active source remains authoritative if that credit or its bounded destination is unavailable.

No numeric memory envelope, page count, lease-record capacity, writable-page reserve, retirement-credit count, codec or implementation is selected by this refinement.

## 17. Reader multiplicity and retirement-ticket accounting — 2026-11-29

The shared bounded-capacity proof is in [PHASE3_BOUNDED_RETIREMENT_AND_COMPLETION_CAPACITY_PROOF.md](PHASE3_BOUNDED_RETIREMENT_AND_COMPLETION_CAPACITY_PROOF.md).

- Sample replacement and state restore count distinct displaced sample/runtime generations, not references or layer aliases. Active voices, grains and Sampler heads are reader claims that delay one generation's release; they do not multiply its retirement-ticket count.
- Freeze and recording capture readers hold generation-bound page/source leases. Each independent serializer, export or copy reader retains its own lease until it is quiescent and its staging is disposed. The recorder writer is a producer and uses separately admitted writable capacity; it is not counted as a reader.
- A full restore or four-layer Freeze transaction must reserve for every distinct old generation it can displace before publication. Shared backing payloads are deduplicated by physical allocation identity, while independently retireable handles remain separately inventoried.
- If a reader maximum, lease-record maximum or per-transaction displacement maximum is not finite and enforced, no finite retirement-capacity claim can be made. Admission must reject/defer before publication rather than infer a cap.

No page algorithm, reader-count primitive, transaction concurrency cap or Global Freeze mixed-preparation policy is selected. AC-AUD-028 remains OPEN.

## 18. Standalone concurrency-envelope integration — 2026-11-29

The required overlap scenarios and root/child transaction rules are maintained in [PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md](PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md).

- DEC-042 requires independent recording to continue during Freeze. The memory envelope therefore includes the recorder writer, retained source/page leases, snapshot staging and any old source generation that remains reader-held.
- DEC-025/042 persistence requires save readers to retain the exact recording/Freeze generations they serialize. Each independent reader owns its own lease record; backing page/sample bytes are still counted once by physical identity.
- Sample replacement must include old voices/grains/Sampler heads as readers while the candidate sample is prepared and published.
- A restore is a root transaction; sample decode and render preparation performed for that restore are child operations unless they create separately owned allocations.
- Four layers and five recording targets do not define simultaneous recording sessions, reader counts or worker counts. Multiple-open-document behavior remains unresolved.
- No page algorithm, worker cap, transaction maximum, reader maximum or mixed Global Freeze policy is selected. AC-AUD-028 remains OPEN.


## 19. Pre-materialization admission for sample and state payloads — 2026-11-29

The [Reservation-Enforced Materialization Audit](PHASE3_RESERVATION_ENFORCED_MATERIALIZATION_AUDIT.md) refines §§5, 7 and 15 without changing DEC-025 or DEC-042.

- The loader/restore owner obtains the root reservation before decode, copy, migration or candidate construction.
- Each project-owned decoded sample, Freeze copy, recording copy, state chunk, conversion buffer and staging allocation is covered by a permit before materialization.
- Variable-size output is bounded by a validated maximum or materialized in bounded chunks, each permitted before allocation. A denied extension aborts the candidate; it does not borrow free headroom from another domain.
- A moving buffer growth counts old + new + workspace until the old allocation is disposed. Shared immutable sample aliases remain one physical allocation; actual copies remain separate.
- Unknown decoder-private workspace is not silently counted as zero. Q-T16 remains open until the required backend workspace is bounded or separately characterized.
- Restore validates declared and expanded chunk sizes before allocating. If required DEC-025/042 payloads cannot fit the admitted envelope, reject the candidate and preserve the current project; never silently omit them.
- All allocation, growth, disposal and ledger operations remain off the render callback.

RES-MAT-01…07 are planned fixtures only. No container format, codec, allocator, numeric budget, process-memory measurement or implementation is approved.


## 20. Loader, analysis and copy-reader fence boundaries — 2026-11-29

See [PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md](PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md).

- Sample decode/materialization, optional waveform/onset/centroid analysis, recording/Freeze copy, restore decode and retirement disposal are separate attempt/reader classes whenever their lifetimes can overlap. They inherit the root reservation and use separate pre-reserved completion destinations.
- Optional analysis reads immutable sample generations under a source lease; cancellation or supersession cannot release the asset while analysis can still read it. Analysis completion does not occupy or delay the sample's audio publication slot.
- A loader result is not “load complete” until the candidate has been reconciled and either published/activated or disposed after stale/rejected publication. Existing active sample state remains valid on failure.
- Decoder/file-handle closure and project-owned output disposal must be evidenced separately from the selected decoder's private workspace guarantees; Q-T16 remains open until those guarantees are known.
- Recording/Freeze/export readers release leases only after reader quiescence and staging disposal. The recorder writer remains an independent producer with separately admitted writable capacity.

RES-FENCE-02…04/07/10 are planned only. No decoder, executor, allocator, lease primitive or numeric capacity is selected.

## 21. Per-domain sample, recording and Freeze ownership transfer — 2026-11-29

Normative cross-domain matrix: [Per-Domain Ownership Transfer and Persistent Resource Lifecycle Matrix](PHASE3_PER_DOMAIN_OWNERSHIP_TRANSFER_AND_PERSISTENT_RESOURCE_LIFECYCLE_MATRIX.md).

- A sample-load root owns candidate permits and child attempts until validated publication. The target Layer Sample Runtime becomes owner at publication; the displaced generation becomes Retiring and remains charged until all grain/voice/render/analysis readers are quiescent and non-RT disposal completes.
- Decoder and optional-analysis workers own execution scopes, not the long-lived sample payload. Decoder-private workspace remains a separate Q-T16 evidence item. A file path is a locator, not the sample ResourceID.
- A recording session owns mutable writable pages and its writer generation. It becomes a kept immutable recording asset only after writer closure and a stable final committed-frame watermark. Explicit Discard is an exact-generation branch; timeout/cancellation is not Discard.
- Save/export/Freeze readers each hold independent leases against the exact source generation/range. A watermark does not by itself prevent ring overwrite; writable-page capacity remains separate from retained-reader capacity.
- Freeze publishes an immutable Source Snapshot under DEC-042 while the live/rolling source remains independently owned for thaw crossfade and recording continues. Global Freeze is one root with four participants at one logical boundary; AC-AUD-028 remains unresolved for mixed preparation results.
- A published sample, recording asset or Freeze snapshot does not release source readers, copy readers, serializer leases or old render generations. Each release predicate remains independent.
- RES-DOMOWN-01…06 are planned only. No copy algorithm, numeric duration, memory budget, allocator or implementation is selected.
