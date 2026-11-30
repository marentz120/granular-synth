# Phase 3 R1 Cross-Module Interface Contracts

**Version:** 0.8 — materialization permit lifecycle and idempotent IF accounting added  
**Status:** Proposed contracts for owner review. No public API, framework choice, numeric capacity, or production implementation is approved by this document.  
**Baseline:** `GRANULAR_SYNTH_REQUIREMENTS.md` v1.0; DEC-017…DEC-042; companion Phase 3 specifications.

## Current execution applicability (DEC-043, 2026-11-28)

The active target is macOS Standalone. Shared-engine and domain-level contracts below remain useful where they directly support Standalone. AU/VST3 adapter-specific implementation, SDK semantics, host callbacks, host capability evidence and plugin-host validation are deferred until the Standalone readiness gate; references to those formats describe future adapter boundaries only and are not current work items. Do not let plugin-specific open questions block Standalone architecture closure.

## 1. Purpose and contract rules

This document takes the domain-level 124/124 R1 mapping in `PHASE3_ARCHITECTURE_TRACEABILITY.md` one level deeper: it defines the information, ownership, timing, failure and validation obligations at the boundaries between architecture domains. It is not a class diagram and does not prescribe final C++ signatures.

Normative terms:
- **Must**: required to preserve an approved product requirement or real-time safety invariant.
- **Proposed**: recommended engineering contract requiring review and validation.
- **Open**: cannot be fixed without host evidence, measurement, or an owner decision.

Every interface must define its producer, consumer, data ownership, execution context, boundedness, ordering, failure behavior and observable validation. A pointer crossing a thread boundary is not an ownership contract by itself.

## 2. Canonical interface inventory

| Interface ID | Producer → consumer | Data contract | Ownership / lifetime | Timing and failure contract | Requirement coverage |
|---|---|---|---|---|---|
| IF-01 Host process → Engine render | AU/VST3/Standalone adapter → shared engine | Negotiated physical input-bus views, logical per-layer source routes, master/four optional layer output views, sample rate, actual frame count and prepared maximum capacity, transport context, timestamped MIDI/parameter events, active-bus map | Host owns callback buffers; engine borrows them only for the current call | No retention after callback; support negotiated variable block sizes; inactive/unconnected buses handled explicitly; invalid context produces safe silence/status rather than out-of-bounds access | GS-PLT-001…004, GS-ARC-006, GS-MID-001…008, GS-SMG-020 |
| IF-02 Parameter registry → runtime/host/UI/state | Immutable registry → all domains | Canonical string ID, host ID if exposed, type, units, plain/normalized mapping, default, curve, smoothing class, scope and capability flags | Registry immutable after initialization; runtime values have one declared writer or atomic publication rule | Unknown IDs ignored with compatibility status; duplicate IDs or invalid metadata fail registry validation; host IDs never renumber or recycle | GS-PLT-004, GS-MOD-003…009, GS-MID-003, GS-PRS-001…009 |
| IF-03 UI/loader/state → audio structural command | Non-RT producer → audio consumer | Bounded command kind + fully prepared immutable payload + generation/version + completion token | Producer owns until successful publication; audio owns active payload after safe-point swap; replaced payload retired off RT | Fixed queue capacity; no allocation/build/destruction in callback; overflow rejects/coalesces by command class with visible status; commands applied in deterministic order at defined safe point | GS-SMG-003/004/020/021, GS-FX-001/002/004/006, GS-PRS-001…009 |
| IF-04 Audio → UI observation | Audio runtime → UI | Fixed-size versioned snapshot: meters, playheads, record positions, freeze/record state and counters | Audio publishes; UI reads a copy/snapshot; UI never receives mutable runtime pointers | Latest-value semantics; UI may skip stale frames; no wait or lock in audio callback | GS-UI-001…007, GS-SMG-005/020/021, GS-NFR-001/005 |
| IF-05 Loader → Sample Store → engine | Loader/decoder → immutable sample asset → layer/voice/grain | Channel layout, sample rate, frame count, decoded audio, crop/loop metadata, content hash, analysis references | Loader constructs; immutable after publish; engine holds explicit handle; final release/destruction off RT | Previous valid sample remains active until replacement is ready; malformed/missing asset rejected; no partial publication; memory admission checked before activation | GS-SMG-001…006, GS-SMP-001…004, GS-GRN-001…020 |
| IF-06 Input/engine → recorder → state/export | Host/device input or defined engine tap → recorder → persistence/export | Preallocated capture buffer/ring, committed-frame boundary, channel/rate metadata, overflow and tap metadata | One writer per recording buffer; readers receive a stable committed range protected for the full read by an immutable snapshot or bounded retention lease; export/state copy off-thread | No RT allocation, disk I/O or wait; committed frames are not assumed immutable if a ring can wrap; leased pages cannot be overwritten; if retention cannot be guaranteed, reject the snapshot safely and preserve valid capture | GS-SMG-007…021, GS-ARC-007, GS-NFR-001…003 |
| IF-07 Source/recorder → Freeze snapshot → layer engine | Source owner → snapshot preparation → audio safe-point switch | Immutable valid source region, crop/loop bounds, committed-frame count, source generation, retention-lease token and per-layer preparation status | Snapshot prepared off RT under a bounded source-retention lease; one global transaction payload carries four layer outcomes; snapshots are immutable and retired off RT | Rolling pages cannot be overwritten during copy; recorder continues in a separate writable region; no lease means safe pre-switch failure. One transaction is published at one safe point. **AC-AUD-028 owner gate:** mixed-preparation outcome is unresolved. If successful-subset is approved, all ready layers switch together and failed layers stay on their prior source; if all-or-nothing is approved, no layer switches unless all four are ready. Transaction-publication failure always switches none; thaw crossfades. | GS-SMG-021, GS-SMG-003/019/020; DEC-042 |
| IF-08 Host/device/MIDI/Link → shared transport | Host adapter, MIDI clock adapter or Standalone clock → transport authority → sequencer | Tempo, PPQ/beat position, play/stop/continue/seek state, clock source and timestamped pulses | One active authority per runtime; adapters translate but do not independently advance sequencer | Deterministic arbitration; MIDI Clock Start/Continue/Stop semantics per DEC-039; timeout stops clock-dependent progression at current position; SPP ignored in R1 | GS-SEQ-001…012, GS-MID-005…008, DEC-019/039 |
| IF-09 MIDI input → MIDI router → voice/layer/sequencer | Standalone device adapter → router (host ingress remains deferred under DEC-043) | MIDI 1.0/MPE event, endpoint identity + connection generation, channel/note/member-zone identity, validated block-relative sample offset, source-local sequence and stable source-order key | Copy into a preallocated bounded queue for each proven single-producer callback stream; independent concurrent streams never share an SPSC queue; same-endpoint concurrency requires a reviewed bounded MPSC or proven non-blocking serialization; no host/platform callback memory escapes | Offsets are in `[0, frameCount)`; preserve source-local order; reject stale generations; bounded per-queue drain and per-source overflow accounting; cross-source merge is independent of callback race/pointer identity while musical same-offset precedence remains open; sample-accurate classes render at exact offsets; channel-sharing sends to all matching layers; panic has reserved bounded path | GS-MID-001…008, GS-VOI-001…010, GS-SEQ-001…012, GS-NFR-001/005 |
| IF-10 Layer engine → FX chain → layer/master mixer | Voice/engine and live-input wet path → per-layer FX → layer output/master; parallel dry live input → master per GS-ARC-007 | Stereo signal blocks, fixed channel layout, per-layer gain/mute/solo and FX state, plus a parallel dry-input feed | Audio-thread-owned runtime; no dynamic graph mutation during process | R1 FX order and tap positions fixed per signal-flow diagram; tail behavior explicit; four layer outputs and master routing remain deterministic | GS-ARC-001/006/007/008, GS-FX-001/002/004/006 |
| IF-11 Plugin host ↔ state serializer | Host state callback → snapshot serializer → host state blob; inverse on restore | Versioned manifest, patch/layer/sequencer state, embedded unsaved recordings, external asset refs/hashes and migration version | Snapshot assembled off RT; serialized bytes owned by host after callback; restore assets prepared off RT before publish | No disk I/O or blocking on audio thread; corrupt chunk isolated; missing external sample yields relink state; oversized state must fail explicitly or use validated chunking, never silently omit audio | GS-PRS-001…009, GS-SMG-019…021, DEC-025/042 |
| IF-12 DSP/engine → deterministic render/test harness | Headless harness → shared engine → rendered audio + metrics | Complete initial state, input buffers, ordered MIDI/automation/transport events, RNG seed, sample rate and render mode | Harness owns inputs and outputs; engine owns runtime during render | Same declared inputs/state/mode must produce deterministic output; equivalence excludes device I/O and explicitly declared host-specific differences | GS-PLT-004, GS-NFR-001…013, REQ-AUD-004/005, QA-002/005 |

## 3. Cross-interface invariants

### 3.1 Real-time boundary
- Audio callback must not allocate/deallocate, block, acquire contended locks, perform file I/O, log, call UI code or execute unbounded work.
- Every cross-thread queue has one documented producer/consumer topology, fixed capacity, overflow policy and counter. Multiple independent producers must not be routed into an SPSC queue.
- Audio-thread retirement must never perform final destruction. A bounded non-RT reclamation path and saturation fallback are required.
- A committed frame count proves validity, not lifetime: rolling-source readers require a retention lease or equivalent protection against overwrite for the full read.
- Global Freeze is one bounded transaction; four independent layer commands must not be allowed to land on different render boundaries. The current successful-subset behavior for mixed preparation results is proposed, not approved; owner review must resolve it against an all-or-nothing alternative before implementation.
- Host callback buffers and MIDI event memory are borrowed only for the callback unless copied into owned bounded storage.

### 3.4 Host adapter normalization
- The host adapter is the only layer permitted to interpret AU/VST3/Standalone SDK lifecycle, bus and process-context objects. The shared core receives normalized frame count, sample rate, process mode, per-call bus map, transport snapshot and bounded engine-owned events.
- Bus identity and activation are distinct. A declared bus may be inactive or have no valid buffer for a callback; the engine must receive an explicit inactive/unavailable state rather than infer one from pointer presence.
- Primary master output remains active independently of optional layer outputs. An inactive layer output never removes that layer from the internal master mix; an unavailable layer bus is not compensated by summing the layer twice.
- Live-input unavailability is explicit and safe. The engine must not dereference absent input buffers, and the instrument path remains valid when external input is unavailable.
- Host transport is the sole plugin-context authority while valid. Plugin MIDI Clock cannot silently become a concurrent second master. Standalone selects exactly one authority among internal clock, MIDI Clock and Link.
- Lifecycle reconfiguration (bus map, sample rate, device, state restore, suspend/resume) is prepared off-thread and activated by a generation-checked safe-point command. Stale prepared configurations are rejected.
- Shutdown retains ownership of pending commands/recordings and performs final reclamation off the audio thread; no callback blocks waiting for worker completion.



### 3.2 Ordering and determinism
- Host transport/process context is sampled once per block.
- Host automation and timestamped MIDI events are merged with internal sequencer events using sample offsets and a documented deterministic tie-break.
- Structural changes occur only at declared safe points and cannot invalidate objects still in use.
- Parameter smoothing/modulation order is defined per parameter class; sample-accurate requirements cannot be implemented by block-end-only updates.
- RNG streams are seeded/splittable by stable runtime identity; offline tests provide explicit seeds.

### 3.3 Failure and overload
- Failure to load/prepare a replacement leaves the previous valid runtime active.
- Queue or event overflow is counted; note/event overflow recovery is explicit and panic/All Sound Off cannot be starved by ordinary work.
- Memory admission rejects new work before process instability; it does not evict in-use assets or silently truncate committed recordings.
- Missing external assets do not invalidate unrelated patch state.
- Global Freeze reports per-layer success/failure and never reports success if one layer failed.

## 4. Signal-flow proposal and validation gate

`PHASE3_API_AND_SIGNAL_FLOW_SPECIFICATION.md` §6–8 now defines the recommended R1 engineering defaults, pending owner review and host/UX validation:
1. Live input feeds each layer before its FX chain; mono input is centered across the stereo layer path under DEC-040.
2. A parallel dry live-input path is summed before the master as required by GS-ARC-007; master capture includes it.
3. Approved voice-chain order is engine + sub-oscillator → LPF → HPF; amp-envelope/pan placement remains a validation detail.
4. Per-layer recording and layer output taps: post-FX, pre-layer-fader; stems ignore fader/mute/solo.
5. Master recording/output: final stereo master after layer fader/mute/solo, immediately before host/device output.
6. Freeze snapshots the source region defined by DEC-042; this source tap is distinct from the post-FX recording tap. Recording continues independently.
7. Panic and FX-tail behavior follow DEC-042 and the DSP/acceptance specifications.

These are engineering proposals, not new approved product decisions. The remaining gate is to review and validate the proposed semantics in Standalone and target AU/VST3 hosts; it must not reopen approved DEC-040 or DEC-042 behavior.

## 5. Validation obligations by interface

| Interface | Minimum validation evidence |
|---|---|
| IF-01 | Host callback matrix: variable/zero-length blocks where permitted, sample-rate changes, inactive buses, null buffers, channel layouts, offline process |
| IF-02 | Registry uniqueness, range/curve round-trip, host-ID stability, descriptor migration and unknown-ID handling |
| IF-03 | Queue saturation, producer concurrency, ordering, safe-point swap, no RT allocation/destruction, replacement failure |
| IF-04 | Race/stress test, stale snapshot tolerance, no mutable runtime access from UI |
| IF-05 | Decoder format/bit-depth matrix, malformed files, large sample admission, replacement continuity, hash/relink |
| IF-06 | Recording soak, buffer-full behavior, committed-frame consistency, forced ring wrap during export/state/Freeze reads, retention-lease saturation and safe rejection, tap correctness |
| IF-07 | Per-layer/global Freeze timing, one-boundary transaction with mixed layer outcomes, transaction queue saturation, snapshot immutability, concurrent recording, thaw discontinuity, memory/source failure and state round-trip |
| IF-08 | Host transport, MIDI Clock, Link and internal-clock arbitration; DEC-039 start/continue/stop/timeout |
| IF-09 | MIDI ordering, shared-channel fan-out, MPE isolation, Program Change mapping, panic and bounded overflow |
| IF-10 | Four-layer isolation, FX routing/tails, master/layer output equality and recording tap tests |
| IF-11 | Host save/restore, embedded recordings, external relink/collect, interrupted save, corrupt chunks and oversized state behavior |
| IF-12 | Golden render reproducibility, host/standalone equivalence boundary, seeded RNG and metric capture |

These are validation obligations, not passing test results. Numeric capacities, CPU/RAM ceilings, latency thresholds and supported host versions remain assigned to Phase 3/5/7 evidence gates.

## 6. Requirements traceability refinement

The existing 124-row traceability table remains the authoritative inventory reconciliation. This document refines its interface column as follows:

- Platform and host lifecycle: IF-01, IF-11, IF-12.
- Layer/voice/grain/DSP: IF-01, IF-02, IF-03, IF-09, IF-10, IF-12.
- Sample management, recording and Freeze: IF-05, IF-06, IF-07, IF-11.
- Modulation and parameters: IF-02, IF-03, IF-04, IF-09.
- Sequencer and MIDI: IF-08, IF-09, IF-03.
- Effects and routing: IF-03, IF-10.
- Presets/library/state: IF-02, IF-05, IF-11.
- UI and controller workflows: IF-02, IF-04, IF-09.
- Non-functional requirements: all interfaces, especially IF-01/03/04/06/07/11/12.

**Audit status:** 12 cross-domain interfaces are defined at contract level. Candidate C++ API/class signatures and the proposed signal-flow/tap semantics are documented in `PHASE3_API_AND_SIGNAL_FLOW_SPECIFICATION.md`; they still require owner review and host/UX validation. Queue capacities, state container encoding, final host bus exposure and numeric resource budgets remain open. No implementation-readiness claim is made.

### 3.5 AU/VST3 process and bus normalization — format-specific refinement

The generic rules in §3.4 are refined by the official format contracts:

- **AU:** maximumFramesToRender is host-set before render-resource allocation and cannot change while resources are allocated. The normalized context carries both actual frame count and allocated maximum. A failed input-pull result is represented as invalid/unavailable input for that call. AU parameter scheduling may enter from any thread; adapter ingress must have an explicit bounded producer topology.
- **VST3:** ProcessData provides per-call numInputs/numOutputs, numSamples, process mode, parameter changes, events and optional process context. A parameter-flush process call may have no audio buses (numInputs = numOutputs = 0); it is not an audio render. Sample rate and maximum block size are not reconfigured while the component is active.
- **VST3 bus arrays:** the adapter checks current input/output counts before indexing. An inactive bus entry may have null sample pointers; trailing inactive buses may be omitted from the arrays. For every entry that is present, channel count must match the negotiated arrangement. Declared, active, present and buffer-valid are separate facts.
- **VST3 default activation:** a default-active bus flag is a request only. The host may activate fewer buses; the primary master output must remain usable when optional layer stems are not activated.
- **VST3 process context:** request required fields with IProcessContextRequirements where supported, then validate the per-call context flags. Missing tempo/PPQ/transport fields remain unavailable, never synthesized by the adapter.
- **VST3 state callbacks:** offline getState/setState may run on the same thread as process; the state contract must not assume UI-thread-only invocation.

These details refine the normalized bus/process representation and validation obligations; they do not change DEC-020/026 or select Q-P06/Q-P09. See PLUGIN_COMPONENT_AND_BUS_SPECIFICATION.md §10 and PHASE3_PLATFORM_AND_PLUGIN_RESEARCH.md §8.

### 3.6 Render-capacity and transient-memory contract — IF-01 / IF-10

- Every active render-resource generation has a prepared maximum frame capacity `B`. AU derives it from `maximumFramesToRender`, VST3 from `ProcessSetup::maxSamplesPerBlock`, and Standalone from the configured device maximum.
- Each actual audio render supplies `N`; validate `N <= B` before any workspace access. No allocation, deallocation, resize or capacity mutation is allowed in the render callback. An over-capacity call is a bounded adapter/configuration failure, not a request to grow memory.
- Physical host input buses are represented separately from the four logical per-layer source routes. A route may alias a read-only physical input view, including a view shared by multiple layers. This does not imply four physical buses or four input copies.
- Master and layer output buffers are borrowed host views. The five stereo output buses represent ten channels when all are exposed, but they are not automatically engine-owned scratch. The memory ledger charges only actual internal working planes and staging copies.
- For float32 staging, `M = B × 4 × (C_in_staged + C_out_staged)`. Five stereo output copies conditionally cost `40 × B` bytes; one stereo input copy adds `8 × B`. This is an accounting example, not a required copy topology.
- Byte arithmetic uses checked wide values and validates conversion to `size_t` before allocation. Float32 sample width and 32-bit frame-count types do not imply a 32-bit process. Q-T03 remains open.
- VST3 zero-bus parameter flush is not an audio render and does not access scratch or advance audio/transport.
- Reconfiguration prepares a complete next capacity/bus generation off-thread, publishes only under the format/device lifecycle contract, and retires the previous generation after no callback can reference it.

Detailed equations, assumptions, conditional examples and planned tests are in `PHASE3_MEMORY_ADMISSION_AND_RENDER_CAPACITY_AUDIT.md`. No numeric memory budget, maximum block size or input-channel maximum is approved.



### 3.7 Cross-format event, automation and transport parity — IF-08 / IF-09 / IF-02

The format adapters preserve host semantics and normalize only the representation:

- AU absolute sample-time events and VST3 block-relative event offsets become validated discrete events in the shared block domain.
- AU parameter ramps and VST3 per-parameter automation queues become parameter curves, not flattened step events. AUValue uses the AU parameter's declared range/unit; VST3 ParamValue is normalized [0,1]. Resolve each host ID to the canonical parameter ID and convert through the immutable parameter descriptor. The VST3 previous-block anchor at relative position -1 remains signed continuity metadata.
- AU MPE and host-delivered MIDI 1.0 MPE in VST3 are channelized paths: normalize cable/event-bus, negotiated zone, member channel and note lifecycle into a source identity. Ableton Live's documented VST3 MPE mode uses this path; do not assume it supplies a VST3 `noteId`.
- VST3 Note Expression is a separate path keyed by event-bus index plus valid `noteId`. A VST3 host may supply Note Expression, channelized MIDI 1.0 MPE, or a host/mode-specific combination; the adapter contract must record which path is observed. Missing/ambiguous identity is explicit and never downgraded silently to channel-wide pitch bend.
- AU musical-context and transport-state callbacks have independent success/field validity. VST3 ProcessContext is optional and per-field state flags are authoritative. The normalized transport snapshot carries validity rather than guessed zero/default values.
- One transport snapshot is shared by the four layers and central sequencer. Valid host transport is the plugin authority; Standalone selects one authority. MIDI Clock is not a second plugin master.
- A VST3 no-audio-bus parameter flush is a control-only call and does not advance audio, transport or sequencer time.
- Cross-source events at one sample offset form a timestamp batch. Source-local order is retained, but writer precedence remains AR-01 and is not selected by this contract.
- Cycle/loop jumps inside a host block remain host-dependent; no intra-block musical continuity is claimed unless host evidence proves it.

See `PHASE3_CROSS_FORMAT_EVENT_TRANSPORT_PARITY_AUDIT.md` for API evidence, candidate normalized types and the Phase 5 validation families. This refinement does not change the 124-row product requirement inventory, the 53/124 acceptance-link baseline, or any approved product decision.


### 3.8 MPE source-note identity and layer fan-out — IF-09 / IF-03

- IF-09 carries a SourceNoteIdentity separate from the layer-local NoteInstanceId. One input note may fan out to multiple matching layers under DEC-034; each layer voice keeps the same source identity and its own voice identity.
- AU MPE identity is cable + known zone + member channel + note lifecycle. A member channel is an expression scope, not necessarily a unique note. If notes share a member channel, the same member-channel expression applies to all active notes in that group.
- A VST3 plug-in may receive MIDI 1.0 MPE channel/member-channel events on its event bus; normalize this through a VST3 MPE-channel adapter and preserve the same shared-channel semantics.
- VST3 Note Expression identity is event-bus index plus valid noteId. A missing ID (-1), duplicate live key or stale Note Expression is explicit; it must not be aliased to another note. This path is independent of channelized MPE and may be absent in a given host/mode.
- A released AU voice must not receive expression from a later member-channel lease. Snapshot its last expression and detach it at the approved lifecycle boundary; exact Note Off matching, sustain and zone-reconfiguration rules remain AR-03.
- VST3 Note Expression identity may remain valid through the voice release. Retire the mapping only when the associated voice lifecycle is complete.
- Per-note pitch, pressure and timbre remain separate semantic dimensions. VST3 Pressure/Timbre type IDs and public range metadata remain AR-04/AR-05.
- Identity maps, channel groups and fan-out lists are fixed-capacity, generation-checked and audio-thread-owned. Overflow is counted and explicit; no render-time allocation, lock or silent channel-wide fallback is permitted.

See PHASE3_MPE_NOTE_IDENTITY_AND_LIFECYCLE_AUDIT.md for format evidence and the Phase 5 test design. These are candidate engineering contracts; they do not alter GS-MID-002 or DEC-038.

### 3.9 MPE normalization fixture contract — IF-09 / IF-03

- Channelized MPE identity includes an ingress namespace: AU virtual cable, VST3 event-bus index, or Standalone input-port/device identity. Combine it with negotiated zone, member channel and channel-lease generation; a numeric MIDI channel alone is not a key.
- Explicit VST3 Note Expression remains keyed by event-bus index plus valid host noteId. It is not synthesized from a channelized MPE key.
- Both paths normalize to SourceNoteIdentity, then create one layer-local NoteInstanceId for each matching layer under DEC-034.
- Channel-scoped expression updates every active note in the matching member-channel group and no note in another cable, port, event bus or zone. Shared-channel identity remains explicitly qualified.
- Missing, duplicate, ambiguous and stale identities are explicit outcomes. They must not alias another note or silently downgrade to channel-wide pitch bend.
- Stable fixture assertions cover identity separation, source-local order, layer fan-out exactly once, generation safety and bounded render work. Same-pitch AU Note Off, sustain/channel reuse, VST3 Pressure/Timbre type IDs and exact ±48 host conversion remain AR-03…AR-05 gates.
- Detailed fixture notation and host evidence are in PHASE3_MPE_EVENT_NORMALIZATION_AND_LIFECYCLE_FIXTURES.md. Fixture coordinates are illustrative and establish no supported block size or timing tolerance.

This refinement does not change GS-MID-002, GS-MOD-004, DEC-034, DEC-038, the 124-row inventory or the 53/124 acceptance-link baseline.


### 3.10 AU document-state failure and fallback contract — IF-12 / DEC-025

- Treat AUv3 nullable dictionary getters and AUv2 AudioUnitGetProperty OSStatus as distinct adapter surfaces; do not claim one universal AU error channel.
- A successful document-state value must include every required DEC-025 recording payload and the persisted DEC-042 Freeze data, retaining each Freeze payload's immutable Source Snapshot generation/range within the same document-state transaction.
- Do not substitute preset-scoped fullState for fullStateForDocument as a successful document save merely because the latter is nil or failed.
- Apple's ClassInfoFromDocument-to-ClassInfo fallback is documented for document restore. A fallback result is accepted as a complete document restore only after container-kind and required-chunk validation.
- AUv2 CF objects are owned references; their release is non-render ownership. Nested payload copy/materialization is measured/observed rather than inferred.
- Host save rollback, nil bridge mapping, callback context and restore fallback remain Q-T15/Q-P09 evidence gates.

See **PHASE3_AU_STATE_FAILURE_SIGNALLING_AND_DEC025_COMPATIBILITY_AUDIT.md**. This does not alter DEC-025, DEC-042 or the 124-row R1 inventory.


### 3.11 AU host save/restore evidence contract — IF-12 / DEC-025

- Record the AU getter result (AUv3 dictionary/nil or AUv2 OSStatus) separately from the host-visible Save result, project dirty/on-disk state and reopened payload.
- A completed document round-trip requires the document-kind marker and every required unsaved recording/Freeze chunk; parameter equality alone is insufficient.
- A ClassInfoFromDocument restore fallback is accepted only after document-kind and required-chunk validation. The restore fallback rule is not a save rollback rule.
- Save, Save As, autosave/recovery, project duplication, reopen and user-preset workflows are independent evidence cases.
- Logic, Live and REAPER documentation does not establish AU getter-failure propagation. Do not infer host behavior from API return types or another host's documentation.
- A host-visible successful save with missing/stale required payload is a DEC-025 compatibility blocker; do not silently omit audio or substitute stale state.

See **PHASE3_CROSS_HOST_AU_SAVE_RESTORE_FAILURE_EVIDENCE_PROTOCOL.md**. This is an evidence contract, not a frozen ABI, host certification or authorization to run a host prototype.


### 3.12 VST3 component/controller state and failure boundary — IF-11

- The component stream is the authoritative processing/product state for parameters, layers, sequencer and required DEC-025/DEC-042 document payloads. The controller stream is a separate controller/editor projection and is not the sole owner of required audio data.
- Preserve Steinberg's sequence: save component getState then controller getState; restore component setState, controller setComponentState, then controller setState.
- Record each callback result independently. The VST3 API sequence does not document a cross-interface rollback transaction or host project-save rollback after a partial stream write.
- IBStream adapters record tresult, requested/actual byte counts and checked int64 positions for every operation. Positive short transfers require progress handling; zero progress before the declared extent terminates safely; no unbounded retry loop is allowed.
- Component setState validates a complete immutable candidate and aggregate memory admission before safe-point publication. Failed parsing, stream I/O, integrity validation, migration or admission leaves the prior runtime authoritative.
- Controller setComponentState mirrors the same component generation and must not echo parameter changes through IComponentHandler. Controller-only failure is a separate synchronization defect, not permission to omit required component payload.
- The host callback is synchronous: a worker cannot complete host-stream writes after the callback returns. Any prepared snapshot/container must be fresh before callback entry; stream transfer itself is synchronous and host buffering remains unknown.
- No callback may wait for render acknowledgement, perform file I/O, or make the Audio Thread wait. Offline same-process-thread state handling remains a host-specific evidence gate.

See [PHASE3_VST3_STATE_FAILURE_PROPAGATION_EVIDENCE_PROTOCOL.md](PHASE3_VST3_STATE_FAILURE_PROPAGATION_EVIDENCE_PROTOCOL.md). No tresult mapping, callback deadline, stream slice, payload limit or ABI is approved.



### 3.13 VST3 non-parameter dirty-state notification — IF-11

- Persisted non-parameter mutations (committed recording content, Freeze commits and structural document edits not represented by host parameters) advance a monotonic persisted-state generation.
- The controller may notify the host through optional `IComponentHandler2::setDirty(true)`; absence of the extension is a host capability gap, not a successful notification.
- `setDirty` is UI-thread & Connected. Audio/process producers publish bounded generation metadata only; a connected controller/UI context coalesces and performs the host callback.
- Parameter changes remain on the VST3 parameter-edit/automation channel. Transient meters, playheads, voices and transport progression do not mark document state dirty.
- A state snapshot records its generation. A newer generation that races `getState` remains pending and must be reasserted after callback completion through the valid UI-thread path.
- `getState` success is not a host project-save commit acknowledgement. Do not clear dirty state or call `setDirty(false)` solely on that basis.
- Missing interface, disconnected handler or non-success `tresult` retains local dirty state and is recorded as host evidence; no unbounded retry is allowed.

No callback dispatcher, queue capacity, clear policy, host minimum version or public ABI is selected. See **PHASE3_VST3_DIRTY_STATE_NOTIFICATION_AND_SAVE_TRIGGER_AUDIT.md**.


### 3.14 AU non-parameter dirty-state limitation — IF-11

- AU fullState/fullStateForDocument provide persistable state snapshots; the reviewed public AU API does not document a general host-facing dirty notification for arbitrary non-parameter document mutations.
- AUParameter observers report actual parameter-value changes; parameterTree KVO reports parameter-tree structure/static metadata changes. Neither is a substitute for a document-dirty callback for recording or Freeze payload.
- AURenderObserver and scheduleParameterBlock have render/parameter scheduling semantics and must not be repurposed as UI or host-save notifications.
- Maintain an internal PersistedStateGeneration and immutable StateSnapshotGeneration. Audio/render producers publish bounded generation metadata only; no host/UI call is made from render or arbitrary parameter-observer callbacks.
- A successful fullStateForDocument getter is not evidence that the host marked the project dirty or committed the project file. Host-visible dirty state, save invocation, project-file commit and byte-exact reopen are separate observations.
- Do not use hidden/dummy parameters, fake automation gestures, KVO misuse, private APIs or undocumented host hacks to force saves.
- If a host does not persist committed recording/Freeze mutations under DEC-025/DEC-042, record a compatibility blocker; do not weaken the approved product requirements.

See PHASE3_AU_NON_PARAMETER_DIRTY_STATE_NOTIFICATION_FEASIBILITY_AUDIT.md. No AU host is certified and no notification workaround is selected.


## 7. Standalone MIDI device and transport lifecycle — IF-08 / IF-09 refinement

Active Standalone lifecycle details are specified in [PHASE3_STANDALONE_MIDI_DEVICE_AND_TRANSPORT_LIFECYCLE_AUDIT.md](PHASE3_STANDALONE_MIDI_DEVICE_AND_TRANSPORT_LIFECYCLE_AUDIT.md).

The following refinements apply to IF-08 and IF-09 for the Standalone adapter:
- MIDI endpoint identity, selection, connection and reconnect are generation-tagged; stale packets from an old connection generation are rejected.
- Device identity is distinct from display name. A missing saved endpoint is reported unavailable; no alternate controller or clock endpoint is silently substituted.
- MIDI ingress copies platform events into bounded engine-owned storage. Endpoint callbacks do not retain platform packet pointers, block, call UI or perform file I/O.
- Parser state for 14-bit CC, NRPN and MPE is endpoint-generation scoped; incomplete parser state is cleared on disconnect.
- A lost endpoint cannot leave active notes stuck indefinitely; cleanup is bounded and visible.
- Standalone transport selects exactly one authority among Internal BPM, external MIDI Clock and Ableton Link. All four layers and the central sequencer consume one canonical transport generation.
- MIDI Clock follows DEC-039 exactly: Start resets, Continue resumes, Stop halts at current position, timeout after two expected beat intervals stops progression at current position, SPP is ignored, and pulse return alone does not restart transport.
- No automatic source fallback or phase handoff policy is inferred. Switch-while-running behavior remains an explicit UX/owner gate.
- Numeric event capacity, MIDI clock estimator/lock/jitter thresholds, tempo range and NRPN timeout remain unapproved engineering gates.

These rules are Standalone-only. AU/VST3 host MIDI event and host transport adapter details remain deferred under DEC-043.

### 7.1 IF-09 fixed-storage admission and retirement — DEC-043 Standalone

IF-09's bounded-queue requirement includes a finite physical-memory reservation, not just a logical maximum event count. For every proven producer stream, reserve `K_p` fixed slots of aligned complete-event stride `S_p`, plus its separately owned queue metadata `Q_p`. The aggregate is `Σ(K_p × S_p + Q_p)`; separate recovery slots, coalescing mailboxes and parser state are added only when they are distinct allocations. The symbolic ledger, overlap and no-double-count rules are defined in [PHASE3_MEMORY_ADMISSION_AND_RENDER_CAPACITY_AUDIT.md](PHASE3_MEMORY_ADMISSION_AND_RENDER_CAPACITY_AUDIT.md) §14.

The non-RT coordinator admits and prepares the entire candidate queue set before enabling callbacks. On failure, the candidate stream remains unavailable and the failure is visible; existing active streams are not partially replaced. During reconnect/topology replacement, distinct old, candidate and retiring queue sets remain reserved until old producers are quiescent and the audio consumer has relinquished old records. Destruction is non-RT. No queue allocation, growth, resize, lock wait or free occurs in MIDI/device or render callbacks.

The finite total remains OPEN until endpoint policy and selected API evidence bound the number of concurrently active producer streams. This contract does not choose an endpoint limit, platform API, MPSC primitive or queue capacity. MIDI-MEM-01…04 provide the planned admission and lifecycle evidence; they are not executed tests.

### 7.2 Cross-domain Resource Coordinator — IF-01/03/05/06/07/09/11

The shared admission and transaction lifecycle is defined in [PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md](PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md).

- Producers: loader/sample store, device/render configuration, MIDI device service, recorder/Freeze coordinator and state-I/O service; all submit from non-RT contexts.
- Consumer/authority: one serialized non-RT ledger authority. It admits a complete multi-category reservation bundle or rejects it without partial charges.
- Ownership: coordinator owns reservation records/accounting identity; domain preparers own unpublished payloads; the audio engine owns active payloads only after safe-point handoff; old payloads remain charged until non-RT retirement.
- Timing: all byte arithmetic, allocation, reconciliation and reservation transitions are non-RT. IF-01/03 callbacks consume only fully prepared bounded payloads; they never query or lock the ledger.
- Failure: insufficient aggregate headroom, overflow, stale generation, oversized actual payload or publication rejection preserves the prior active runtime. Candidate disposal precedes reservation release.
- Accounting: physical bytes are deduplicated by actual shared allocation identity; retention and fixed-capacity units are tracked separately. Aliases/borrowed buffers are not copies; materialized copies are.
- Retention: exact generation-bound lease tokens are tracked per independent reader; distinct pinned pages and writable recorder pages are separate capacity dimensions. Partial multi-range acquisition publishes no descriptor.
- Retirement: a credit tied to the displaced generation is reserved before a structural swap. No credit/destination means no swap; the credit remains occupied until reader quiescence and non-RT disposal.
- Status: admission, preparation, publication, retirement and persistence outcomes are reported by their respective owners through bounded completion paths; the coordinator does not claim operation success or choose UI/product failure semantics.
- AC-AUD-028 remains the explicit IF-07 owner gate. The coordinator does not choose a mixed Global Freeze outcome.

This is a proposed cross-interface contract, not an approved public API or implementation.

## 7.3 Bounded retirement and completion handoff — IF-01/03/05/06/07/09/11

The full conditional proof is maintained in [PHASE3_BOUNDED_RETIREMENT_AND_COMPLETION_CAPACITY_PROOF.md](PHASE3_BOUNDED_RETIREMENT_AND_COMPLETION_CAPACITY_PROOF.md).

Any interface that can publish a replacement generation must receive a pre-reserved retirement ticket for each distinct old generation, a bounded structural-command slot, and durable publication/retirement completion capacity. The ticket is bound to the expected allocation identity and generation. A stale/missing ticket or unavailable destination rejects the operation before the safe-point swap.

Reader claims (voice/grain/Sampler, callback, MIDI consumer, serializer/copy and capture readers) delay ticket release but do not multiply the retirement-unit count. Their own reader/lease records must be bounded and generation checked. The collector reports terminal retirement only after reader quiescence and non-RT disposal/reuse. Admission, preparation, publication, persistence and retirement status remain separate owner facts.

No queue topology, callback concurrency guarantee, numeric capacity or public API/ABI is selected. The contract remains proposed; SG-05/06/07/10 remain open.

## 7.4 Admission concurrency and root/child transaction boundary — 2026-11-29

The Standalone domain and reader maxima are organized in [PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md](PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md).

- IF-01/03/05/06/07/09/11 participants submit root transactions to one serialized non-RT coordinator; child work inherits the root reservation unless it owns a distinct allocation or capacity claim.
- The transaction envelope includes required overlap scenarios and finite enforced A_d/U_d/S_d/P_d/J_d/N_r/L_r maxima. Unknown maxima remain OPEN rather than being inferred from product cardinality.
- Publication is forbidden until command, reader, retirement, handoff and terminal-completion destinations are reserved. Saturation rejects/defer before publication; render never waits.
- Four-layer global Freeze is one root transaction with four participants. AC-AUD-028 still controls mixed-preparation outcome.
- DEC-043 keeps AU/VST3 host-specific contracts and callback inventories deferred; this section applies to Standalone only.

No public API/ABI, queue primitive, numeric capacity or implementation is selected.


## 7.5 Reservation-enforced materialization — IF-03/05/06/07/11

The [Reservation-Enforced Materialization Audit](PHASE3_RESERVATION_ENFORCED_MATERIALIZATION_AUDIT.md) adds a cross-interface invariant:

- IF-03 sample/asset preparation and IF-11 state serialization/restore may materialize project-owned bytes only under permits derived from their admitted root transaction.
- IF-05 prepared payload publication is forbidden until all materialized extents, transient peaks and required capacities reconcile within the root envelope.
- IF-06 coordinator accounting transfers reserved bytes to materialized allocation identities without double charging; any extension is admitted before allocation.
- IF-07 Freeze/recording copies and retained pages remain distinct physical-allocation, lease and writable-capacity dimensions.
- Failure before publication leaves the old runtime/source authoritative; partial candidates are disposed by non-RT owners before reservation release.
- Opaque decoder/library workspace remains an evidence gap; it cannot be treated as zero or used to claim a complete process-memory bound.
- Callback contexts never request permits or allocate.

RES-MAT-01…08 are planned fixtures only. No public API/ABI, allocator, codec, numeric capacity or implementation is selected; DEC-043 keeps AU/VST3 host work deferred.


## 7.6 Materialization permit lifecycle — IF-03/05/06/07/11

The [Materialization Permit Lifecycle and Idempotent Accounting Audit](PHASE3_MATERIALIZATION_PERMIT_LIFECYCLE_AND_IDEMPOTENT_ACCOUNTING_AUDIT.md) refines the existing §7.5 pre-allocation contract:

- IF-03/IF-11 issue one single-use permit per project-owned allocation identity or bounded output chunk, scoped to a root transaction generation and owner.
- IF-06 reserves permit, allocation-record and terminal-completion capacity before a worker may claim/allocate. Claim, materialization result, no-allocation failure, extension, cancellation and release are replay-safe by stable operation identity.
- A claimed permit remains fully charged while allocation outcome is in flight or unknown. Only definitive no-allocation evidence or successful materialization can close that permit.
- Successful materialization converts the permit maximum into the actual allocation record under the same root accounting identity; unused capacity returns to the root once. Permit completion does not release the allocation.
- IF-05 publication and IF-07 sample/recording/Freeze/state lifecycle continue through Candidate/Prepared/PublishPending/Active/Retiring/DisposalPending/Released. Disposal confirmation and reader quiescence precede byte release.
- Stale generations, duplicate releases and conflicting completion payloads cannot mutate a newer allocation or decrement the ledger twice.
- All transitions remain in the serialized non-RT coordinator/owner path; render and MIDI/device callbacks never claim, retry, cancel, allocate, dispose or wait.

RES-MAT-09…17 are planned only. No public token ABI, allocator, synchronization primitive, numeric capacity or implementation is selected; DEC-043 keeps AU/VST3 host work deferred.



## 7.7 Bounded permit, replay and completion-record capacity — IF-03/05/06/07/11

The bounded symbolic record-capacity model is defined in [PHASE3_BOUNDED_PERMIT_AND_COMPLETION_RECORD_CAPACITY_PROOF.md](PHASE3_BOUNDED_PERMIT_AND_COMPLETION_RECORD_CAPACITY_PROOF.md).

- IF-03 may expose a claimed allocation attempt only after permit, attempt, pre-reserved allocation-record and materialization-outcome capacity is owned.
- IF-06 reserves idempotency/result storage before issue, extension, cancellation, revoke and disposal operations cross asynchronous boundaries. Same-identity retries return one recorded result; conflicting payloads and fenced stale generations are rejected.
- IF-05/IF-07 transfer the pre-reserved allocation record through candidate, active, retiring and disposal states without a second charge. The record survives root closure when the physical allocation survives.
- IF-11/status observation consumes a reserved terminal result exactly once. A full completion pool rejects/defer work before claim/publication; no result is dropped or overwritten.
- Replay compaction is allowed only after a bounded sequence/watermark or equivalent generation-fencing rule proves that old operations cannot be accepted as new work.
- All record-pool storage is charged by physical allocation identity; render and MIDI/device callbacks never reserve, mutate, compact or wait for these records.

RES-MAT-18…27 are planned only. No public ABI, queue topology, token representation, replay TTL, numeric capacity or implementation is selected.


## 7.8 Capacity evidence and enforcement crosswalk — IF-01/03/05/06/07/09/11

The [Capacity Evidence and Enforcement Matrix](PHASE3_CAPACITY_EVIDENCE_AND_ENFORCEMENT_MATRIX.md) ties IF-01/03/05/06/07/09/11 to the Standalone domain maxima, evidence class, enforcement boundary and fail-closed response.

- IF-01 owns aggregate root/child admission against one shared byte and non-byte ledger; A_d is the canonical admitted-root maximum.
- IF-03/IF-06 require permit, attempt, idempotency and terminal-result capacity before claim or asynchronous dispatch.
- IF-05/IF-07 require old/candidate/retiring allocations, reader leases and complete retirement destinations to fit before publication.
- IF-09 requires the complete MIDI producer queue set to be reserved before callback activation, with SPSC only when one producer execution context is proven serialized.
- IF-11 status/completion capacity must exist before an operation can create an asynchronous obligation; callbacks never wait or allocate fallback records.

RES-CAP-01…10 are planned fixtures only. No numeric capacity, API, queue, allocator or synchronization primitive is selected.


## 7.9 Replay identity, acknowledgement and compaction contract — IF-01/03/06/07/11

The normative proposal is [PHASE3_REPLAY_COMPACTION_AND_GENERATION_FENCING_AUDIT.md](PHASE3_REPLAY_COMPACTION_AND_GENERATION_FENCING_AUDIT.md).

- IF-06 operation identity includes root generation, bounded producer slot/epoch, monotonic sequence, operation kind and payload digest; same-identity/same-payload retries return one result, while conflicting reuse is rejected.
- IF-03/IF-06 admission reserves replay storage before the operation crosses a side-effecting boundary. A full per-namespace window rejects/defer work; it never evicts a replayable result.
- IF-11 result consumption/acknowledgement is distinct from worker completion. Compaction requires a contiguous terminal-and-consumed prefix plus retry closure or retired-epoch fencing and no writer capable of touching reused completion storage.
- IF-05/IF-07 preserve persistent allocation/disposal identity across root close. Root replay compaction does not release live allocation bytes or persistent disposal records.
- Stale compacted sequences and retired epochs are rejected before ledger mutation. TTL-only retention and sequence wrap are forbidden.

RES-REPLAY-01…09 are planned only; no public ABI or implementation is selected.


## 7.10 Worker attempt, terminal outcome and writer-fence contract — IF-01/03/06/07/11

The normative proposal is [PHASE3_REPLAY_NAMESPACE_CAPACITY_AND_WORKER_TERMINATION_PROOF.md](PHASE3_REPLAY_NAMESPACE_CAPACITY_AND_WORKER_TERMINATION_PROOF.md).

- IF-03/IF-06 dispatch is permitted only after reserving the job/attempt, permit/allocation, replay and generation-bound completion destination.
- The worker's terminal outcome must follow closure of its side-effect scope. Terminal publication and WriterFenced are separate observations unless the selected executor contract proves a one-shot final-write operation.
- IF-11 consumes/reconciles the terminal result exactly once. The completion destination is not reusable until both WriterFenced and result consumption are established.
- Producer retry closure is distinct from worker termination and result consumption; all three barriers participate in safe replay compaction.
- Cancellation/timeout/queue-empty/result-visible signals alone do not authorize record release. Unknown outcomes retain their conservative charges.
- Job, execution, completion-destination and replay-record maxima are independently bounded and enforced before dispatch. No RT callback joins, waits, drains or creates fallback records.

RES-WORK-01…10 are planned only; no executor API or implementation is selected.


## 7.11 Worker, callback-producer and reader boundary contract — IF-03/05/06/07/09/11

The normative Standalone inventory is [PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md](PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md).

- IF-03/IF-05 preparation attempts receive immutable root/attempt/source generations, side-effect scope, permits and a pre-reserved completion destination before dispatch.
- IF-06 snapshot/copy/serialization readers own independent generation-bound leases through reader quiescence and staging disposal; a task result does not release a reader still accessing source pages.
- IF-07 render/device generations remain charged until the builder result is reconciled and the old audio consumer is separately quiescent.
- IF-09 MIDI callbacks are producer streams, not worker tasks. Queue storage is reclaimed only after producer callback quiescence and audio-consumer retirement.
- IF-11 consumes one authoritative result after its side-effect scope closes; completion storage is reusable only after the exact writer is fenced and the result is reconciled.
- Cancellation, timeout, unregister request, queue emptiness and executor-idle snapshots are not universal fence evidence. Exact selected API semantics remain required.

RES-FENCE-01…13 are planned only; no ABI, executor, callback API or implementation is selected.

## 7.12 Executor and callback-quiescence boundary — IF-03/05/06/07/09/11

The normative Standalone evidence gate is [PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md](PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md).

- IF-03/IF-06 seal root admission before executor drain; all accepted tasks, nested work, completion destinations and reader leases remain separately accounted.
- IF-05 decoder/converter state and supplied input buffers remain alive until active conversion and input-callback use have ended; disposal is a non-RT owner action.
- IF-07 old render/device generations remain charged until the exact Core Audio callback source is closed, all in-flight callbacks return and the audio consumer relinquishes the old generation.
- IF-09 old MIDI receive context/queue storage remains alive until Core MIDI producer callbacks are quiescent and the audio consumer has drained/rejected old-generation events.
- IF-11 completion destinations are reusable only after the exact writer is fenced and the coordinator consumes/reconciles the terminal outcome. Cancellation, stop, disconnect, unregister or dispose alone are not universal proof.
- No RT callback performs join/drain/wait, allocates fallback records or destroys a context it may still reference.

RES-QUIESCE-01…15 are planned only; no public ABI, API, executor or synchronization primitive is selected.
## 7.13 Callback-context entry and reclamation contract — IF-03/05/06/07/09/11, DEC-043 Standalone

Normative proposal: [Callback Context Reclamation Protocol and Test Oracle](PHASE3_CALLBACK_CONTEXT_RECLAMATION_PROTOCOL_AND_TEST_ORACLE.md).

- Callback registration publishes a generation-bound Dispatch Anchor only after its anchor/fence, payload, retirement and completion capacity is reserved.
- A callback may dereference the Payload Context only after successful linearizable admission for that exact generation. Admission sealing denies all later payload-use permits; denied callbacks may touch only a still-live anchor and a pre-approved bounded fallback.
- Payload-use drain is not anchor drain. Anchor reclamation requires external no-future-entry evidence plus all prior anchor invocations returned. Payload reclamation additionally requires admitted-use drain, applicable audio-consumer drain, source-reader quiescence and deferred-side-effect closure.
- IF-07 render/device payload, IF-09 MIDI queue/payload and IF-05 decoder/converter payload remain charged until their domain-specific obligations are closed. MIDI producer quiescence never substitutes for audio-consumer drain.
- Callback-created child work transfers to a separately reserved job/reader/completion identity before callback return.
- No callback waits, joins, drains, allocates, frees, accesses the coordinator/ledger or performs unbounded retry. Missing fence evidence retains/quarantines the relevant anchor/payload and backpressures replacement off RT.

RES-CTX-01…14 are planned only. No public ABI, callback API, primitive, fallback behavior or numeric capacity is selected.


## 7.14 Per-domain callback admission and reclamation contract — IF-05/07/09/11, DEC-043 Standalone

Normative evidence matrix: [Per-Domain Callback Admission and Seal Boundary Matrix](PHASE3_PER_DOMAIN_CALLBACK_ADMISSION_AND_SEAL_BOUNDARY_MATRIX.md).

- IF-07: AudioDeviceStop and IOProc registration destruction are not treated as an in-flight callback drain. The old Dispatch Anchor, render payload and queue/scratch storage remain charged until exact external no-future-entry, admitted-use return, audio-consumer drain and source-reader release are proven.
- IF-07/IF-11: Core Audio property-listener removal and queue drain are separate. A queue barrier is valid only after exact no-later-enqueue evidence for the listener generation and only if it covers the queue used by that registration.
- IF-09: Core MIDI disconnect/dispose does not prove receive-block return or per-endpoint serialization. Producer callback quiescence and audio-consumer queue drain remain separate; endpoint, producer-stream and in-flight callback maxima are distinct.
- IF-05: AudioConverter disposal cannot race an active fill/conversion call or input callback. Supplied buffers remain owned until the documented converter-use boundary and all readers close.
- Every domain reserves anchor/fence, payload, queue/reader, retirement and completion capacity before crossing its registration/activation/publication boundary. Missing/unknown evidence retains the corresponding charge and backpressures off RT.
- No RT callback performs wait/join/drain, allocation/free, coordinator/ledger access or destruction of a context it may still reference.

RES-DOMAIN-01…12 are planned only. No API, queue, synchronization primitive, fallback policy, ABI or numeric capacity is selected.


## 7.15 Callback failure, timeout and quarantine propagation — IF-03/05/06/07/09/11, DEC-043 Standalone

Normative proposal: [Callback Failure, Timeout and Quarantine Recovery State Machine](PHASE3_CALLBACK_FAILURE_TIMEOUT_AND_QUARANTINE_RECOVERY_STATE_MACHINE.md).

- IF-05: decoder/converter failure or timeout does not release AudioConverter, input callback context or supplied buffers while an active conversion/fill call or source-buffer reader may remain.
- IF-07: Core Audio stop/destroy failure, unknown fence or in-flight callback timeout retains the Dispatch Anchor and applicable render payload/queue/reader charges; timeout is not a callback fence.
- IF-09: Core MIDI disconnect/dispose failure or producer/consumer drain timeout retains the old receive anchor, producer records, queue generation and independent consumer/reader obligations.
- IF-03/06/11: worker cancellation, timeout, result publication or worker exit does not release a completion destination while a child writer/side effect may remain. Late completion is reconciled only against its immutable generation/operation identity.
- `RetirementQuarantined` and `RecoveryPending` are proposed internal statuses, not public ABI values. Domain owners report the failure cause; the coordinator retains charges; the retirement collector reports disposal only after confirmed completion.
- No automatic retry, host error mapping, UI message or process-exit behavior is defined. AU/VST3 host callback/error handling remains deferred under DEC-043.
- No RT callback waits, retries, allocates quarantine records, accesses the coordinator/ledger or frees unresolved context. Required retention capacity is reserved before crossing the external boundary.

RES-QUAR-01…12 are planned only. No API, executor, status ABI, retry policy, timeout, fallback or numeric capacity is selected.


## 7.16 Standalone shutdown dependency and status propagation — IF-03/05/06/07/09/11, DEC-043

Normative proposal: [PHASE3_STANDALONE_SHUTDOWN_DEPENDENCY_GRAPH_AND_STATUS_PROPAGATION.md](PHASE3_STANDALONE_SHUTDOWN_DEPENDENCY_GRAPH_AND_STATUS_PROPAGATION.md).

- IF-03/IF-06 freeze ordinary root/child admission by generation but preserve already accepted operations and their completion obligations. Teardown-only operations use bounded pre-reserved close-scope capacity; they cannot bypass admission limits.
- IF-05 decoder/converter active calls, input callbacks, supplied buffers and source readers close independently before converter/buffer disposal.
- IF-07 device/IOProc stop, external no-future-entry, in-flight return, render-consumer drain and source-reader release are separate predecessors to render-generation retirement.
- IF-09 MIDI producer callback quiescence does not imply audio-consumer drain. Old queue generations remain charged until consumer drain or explicit closed-generation disposition and reader release.
- IF-06 persistence requires a coherent snapshot, DEC-025/042 required-payload completeness, serializer/copy reader release and exact verified commit. Save/Discard/Cancel is an explicit branch; no timeout or callback failure implies Discard.
- IF-11 reports exact worker/side-effect/writer-fence/result-consumption evidence. Resource Coordinator accounting and retirement collector disposal remain separate owner facts.
- The application coordinator derives `CleanShutdownEligible` only when every applicable source, callback, worker, consumer, reader, persistence, disposal and ledger predicate is proven. One quarantined domain blocks clean disposition but does not undo independent completed domains.
- No RT callback waits, joins, drains, allocates/frees, accesses the coordinator/ledger or performs shutdown recovery.

RES-SHUT-01…18 are planned only. No public status ABI, executor, host behavior, process-exit policy or numeric capacity is selected.


## 7.17 Close-scope admission, pre-reservation and shutdown completion — IF-01/03/05/06/07/09/11

Normative proposal: [Close-Scope Capacity Inventory and Pre-Reservation Proof](PHASE3_CLOSE_SCOPE_CAPACITY_INVENTORY_AND_PRE_RESERVATION_PROOF.md).

- IF-01: Resource Coordinator exposes no new ordinary admission after the generation-bound seal; close-only work consumes only a pre-reserved subset of existing global pools.
- IF-03/11: accepted jobs retain their original attempt, replay, writer-fence and terminal-result destinations. A close-only job must reserve its own bounded identity/result before dispatch.
- IF-05/06: recording finalization, Freeze, Save and source-reader obligations are reserved before their respective writer/capture/persistence boundaries. DEC-025/042 payloads and explicit Save/Discard/Cancel semantics remain authoritative.
- IF-07/09: callback anchors, producer/consumer generations, in-flight and quarantine records exist before registration/activation; producer stop is not consumer drain.
- Retirement/disposal: retirement/handoff capacity is reserved before publication; disposal attempt/result before dispatch; persistent-owner identity before root transfer.
- The aggregate close status is derived from owner evidence and cannot be made clean by a coordinator timeout or by an empty queue.

RES-CLOSE-01…12 are planned only. No public ABI, host error mapping, AU/VST3 shutdown contract, executor, queue or numeric capacity is selected; DEC-043 keeps active work Standalone-only.


## 7.18 Shutdown reservation manifest and atomic pre-seal gate — IF-01/03/05/06/07/09/11

Normative proposal: [Shutdown Reservation Manifest and Pre-Seal Gate Contract](PHASE3_SHUTDOWN_RESERVATION_MANIFEST_AND_PRE_SEAL_GATE_CONTRACT.md).

- IF-01: the manifest is a read-only projection of existing reservation identities; it does not add a second ledger or admission lane.
- IF-03/11: every accepted root/child/attempt/final writer is present exactly once with its original job, replay, permit, side-effect and terminal-result provenance.
- IF-05/06: recording, Freeze and explicit Save/Discard/Cancel branches include their generation, reader, staging and terminal-outcome obligations; AC-AUD-028 is represented as unresolved, never inferred.
- IF-07/09: each exposed callback/source registration includes its anchor, in-flight, consumer, fence and failure-retention path before activation.
- Publication/retirement/disposal: each displaced generation references pre-publication retirement and pre-dispatch disposal/completion capacity.
- SD-02 is allowed only by one serialized validate-and-seal transition that checks accepted-set and ledger revisions at the same linearization point. Missing capacity, duplicate charge, stale revision or unresolved required owner gate blocks the seal.
- Post-seal manifest inventories are immutable; unexpected work remains owned/charged and prevents clean status. The coordinator derives status from domain-owner evidence.

RES-MAN-01…12 are planned only. No public ABI, serialization, primitive, executor, numeric capacity or AU/VST3 host shutdown behavior is selected; DEC-043 remains authoritative.

## 7.19 Reservation-to-ledger reconciliation and ownership transfer — IF-01/03/05/06/07/09/11

Normative proposal: [Reservation-to-Ledger Reconciliation and Ownership Transfer Proof](PHASE3_RESERVATION_TO_LEDGER_RECONCILIATION_AND_OWNERSHIP_TRANSFER_PROOF.md).

- IF-01 owns the serialized ledger commit and exact-once transition identity; IF-03 supplies root/child and permit provenance; IF-05 supplies publication/retirement evidence; IF-06 preserves allocation/lease identity; IF-07 supplies callback/consumer/retirement evidence; IF-09 supplies bounded producer/queue ownership; IF-11 supplies terminal-result consumption and reconciliation.
- Prepare requires a valid source identity and pre-reserved destination record plus future disposal/completion capacity. The source remains authoritative until Commit.
- Commit atomically transfers the same ResourceID/generation to the destination owner. Physical bytes are not charged twice. Coexisting metadata slots are charged separately unless an in-place record-lifetime proof is documented.
- Abort is allowed only before commit and releases only unused destination reservation. OutcomeUnknown is reconciled using the same TransferID; timeout, lost acknowledgement or stale evidence cannot release either owner or mutate a newer generation.
- Permit conversion, reader release, callback reclamation, worker writer fencing, retirement eligibility and disposal completion remain separate transitions. No interface may infer one from another.
- Root close is rejected/deferred until each surviving allocation has a committed persistent-owner/disposal identity and every child/result/lease/retirement/disposal obligation is reconciled.

No concrete API, ABI, token format, synchronization primitive, numeric capacity or crash-recovery behavior is selected.

## 7.20 Per-domain Standalone ownership transfer contracts — IF-01/03/05/06/07/09/11/12, DEC-043

Normative matrix: [Per-Domain Ownership Transfer and Persistent Resource Lifecycle Matrix](PHASE3_PER_DOMAIN_OWNERSHIP_TRANSFER_AND_PERSISTENT_RESOURCE_LIFECYCLE_MATRIX.md).

- IF-01 serializes the exact-once ledger Commit and same-TransferID reconciliation.
- IF-03 supplies root/child, operation and permit provenance; a child cannot outlive or disappear from its root accounting.
- IF-05 supplies candidate publication, active-generation replacement and pre-reserved retirement evidence.
- IF-06 supplies allocation, sample/recording/Freeze identity and independent reader-lease lifetimes.
- IF-07 supplies audio/device callback, render-generation, Freeze participant and retirement evidence.
- IF-09 supplies MIDI endpoint/producer-epoch/queue ownership and separately observed consumer drain.
- IF-11 supplies terminal result consumption, persistent-owner transfer reconciliation and root-close eligibility.
- IF-12 supplies Standalone document snapshot, file commit, restore/migration and external asset relink/collect evidence.
- Each domain reserves destination and failure-retention capacity before activation or publication. Source remains authoritative until the serialized Commit. OutcomeUnknown is reconciled with the same TransferID.
- A file commit does not transfer live runtime ownership; a worker completion does not release readers; callback unregister does not prove callback return; queue drain does not prove producer quiescence.
- DEC-043 remains controlling: no AU/VST3 host transfer contract is added by this Standalone matrix.

No public ABI, schema, synchronization primitive, executor, numeric capacity or crash-durability claim is selected.

## 7.21 Cross-domain wait-for and progress contract — IF-01/03/05/06/07/09/11/12, DEC-043 Standalone

Normative analysis: [Cross-Domain Wait-For Ordering and Deadlock Analysis](PHASE3_CROSS_DOMAIN_WAIT_FOR_ORDERING_AND_DEADLOCK_ANALYSIS.md).

- IF-01 serializes only bounded ledger transitions and never holds its serialized authority while waiting for external work or domain evidence.
- IF-03 carries root/child and pre-reserved completion/materialization provenance; a bounded worker cannot hold a slot while blocking on child work in the same exhausted pool.
- IF-05/06/07 preserve candidate publication, reader leases, callback fences, consumer drain and retirement as independent prerequisites; no owner waits while holding the resource needed by its predecessor.
- IF-09 keeps MIDI producer callback return independent from audio-consumer drain; callback ingress never waits for queue capacity or coordinator reconciliation.
- IF-11 receives terminal outcomes through pre-reserved destinations and reconciles execution termination, writer fencing, result consumption and retry closure separately.
- IF-12 preserves the current runtime during candidate Restore and keeps file commit separate from runtime publication. Save/recording and Freeze/recording overlap without requiring recording stop.
- Prerequisite edges are not wait-for edges. Capacity deadlock in bounded worker/completion pools is reviewed separately from lock cycles.
- RES-WFG-01…16 are planned only. No lock, executor, scheduler, queue, numeric capacity, host behavior or liveness guarantee is selected; DEC-043 remains controlling.

## 7.22 Bounded completion, status and reconciliation channels — IF-01/03/05/06/07/09/11/12, DEC-043 Standalone

Normative proposal: [Bounded Completion Channels, Status Propagation and Starvation Analysis](PHASE3_BOUNDED_COMPLETION_CHANNELS_STATUS_PROPAGATION_AND_STARVATION_ANALYSIS.md).

- IF-03/11 identify each accepted attempt and its pre-reserved terminal-result, replay/writer-fence and reconciliation destination. IF-01 consumes evidence and commits the ledger transition exactly once; it does not own domain completion truth.
- IF-05/06/07/09 domain owners publish their own immutable terminal evidence and revisioned status snapshots. Terminal results are non-coalescible; status coalescing is limited to the same immutable entity/root generation and a newer revision.
- Result consumption and writer fencing are independent and may arrive in either order. Completion storage is reusable only after both applicable predicates are satisfied.
- IF-12/application lifecycle derives aggregate status from owner facts. UI and diagnostics are observers; missed status revisions require an authoritative non-RT snapshot, not inferred success.
- Every channel has an explicit producer, consumer, capacity class, backpressure point, failure-retention path and release predicate. Capacity shortage rejects before the operation crosses its boundary; unexpected post-acceptance failure retains/quarantines the same identity.
- Callback contexts remain non-blocking and do not allocate, wait, touch the ledger or invent fallback destinations. The concrete bounded handoff and memory-order proof remain implementation evidence.
- The selected coordinator/executor must later demonstrate service fairness under a finite admitted workload. Reservation capacity alone is not a liveness proof.

RES-COMP-01…16 are planned only. No wire ABI, queue primitive, scheduler, fairness policy, numeric maximum or host-specific AU/VST3 behavior is selected. AU/VST3 remains deferred under DEC-043.

## 7.23 Completion record coexistence and shared-slot transfer — IF-01/03/05/06/07/09/11/12, DEC-043 Standalone

Normative proposal: [Completion Record Lifetime Coexistence and Shared-Pool Transfer Proof](PHASE3_COMPLETION_RECORD_LIFETIME_COEXISTENCE_AND_SHARED_POOL_TRANSFER_PROOF.md).

- IF-03/11 must reserve every logical terminal, writer-fence, replay and reconciliation obligation before dispatch; composite storage is allowed only with disjoint fields and a release predicate covering all represented facts.
- IF-01 performs exact-once ledger reconciliation and may not infer slot reuse from a producer return, timeout or missing status update.
- IF-05/06/07/09 retain independent callback, reader, audio-consumer and domain-owner lifetimes. Anchor/payload separation is allowed only when their different fences are explicit.
- Structural command/publication and retirement/disposal slots may transfer in place only after exact consumer handoff and before any new owner is admitted to the slot.
- IF-12 keeps serializer completion distinct from durable file commit and preserves persistent disposal identity across root close.
- Real-time consumers may write only to pre-reserved bounded result fields; no dynamic allocation, blocking, coordinator access or fallback record creation is permitted.

RES-COEX-01…18 are planned only. No wire ABI, synchronization primitive, numeric capacity or AU/VST3 host behavior is selected; AU/VST3 remains deferred under DEC-043.

## 7.24 Feasible-state global reservation-vector contract — IF-01/03/05/06/07/09/11/12, DEC-043 Standalone

Normative analysis: [Feasible-State Capacity Enumeration and Global Reservation Vector Proof](PHASE3_FEASIBLE_STATE_CAPACITY_ENUMERATION_AND_GLOBAL_RESERVATION_VECTOR_PROOF.md).

- **Request:** the non-RT domain owner supplies root ID/generation, exact child/attempt set, ResourceID/allocation-generation set, reserved extents, reader/lease/page claims, producer/callback/queue claims, worker/completion/replay/retirement/disposal records and the feasible overlap state(s).
- **Admission predicate:** the serialized coordinator verifies every independent vector dimension against the global ledger and the configured feasible-state policy. It deduplicates physical bytes by ResourceID, not logical ownership; it does not deduplicate independent leases, streams, callbacks or lifecycle obligations.
- **Success:** the complete vector is reserved atomically before materialization, reader exposure, callback/producer activation, recording/Freeze start, publication or disposal dispatch. Child work inherits the root reservation unless it creates a distinct allocation or capacity claim.
- **Rejection:** any exhausted, unknown or unbounded required dimension rejects the whole bundle without partial charges. The prior active generation remains authoritative.
- **Unknown outcome:** preserve exact source/destination identities and charges; reconcile idempotently. Timeout, cancellation, queue emptiness and UI status are not release evidence.
- **Real-time boundary:** Audio/MIDI/device callbacks and render consumers never compute the vector, wait for admission, allocate fallback records, acquire coordinator serialization or release memory.

RES-GVEC-01…18 are planned only. This contract selects no API, queue, executor, allocator, numeric cap or product policy; it closes no readiness gate.


## 7.25 Pre-boundary reservation and domain enforcement — IF-01/03/05/06/07/09/11/12, DEC-043 Standalone

Normative audit: [Pre-Boundary Enforcement Contract Audit](PHASE3_PRE_BOUNDARY_ENFORCEMENT_CONTRACT_AUDIT.md).

- IF-03 command publication requires the immutable payload, command slot, publication result and retirement credit before enqueue; enqueue is not safe-point activation.
- IF-05 sample/decode requires a generation-bound permit before every project-owned allocation, chunk or growth; candidate publication waits for complete validation and disposal/retirement capacity.
- IF-06 requires a reader lease before exposing a rolling-source range to serializer/export; recording writer/session and writable-page capacity are admitted before activation.
- IF-07 requires the complete required lease/participant/staging set before snapshot descriptor exposure and one safe-point transaction. AC-AUD-028 remains unresolved.
- IF-09 requires the complete per-stream queue/anchor/in-flight set before producer callback enable. Endpoint count does not prove producer concurrency.
- IF-01 render and note/grain admission use prepared generation capacity and bounded local checks only; no coordinator call, allocation, fallback or wait occurs on RT.
- IF-11 host-specific behavior remains deferred under DEC-043. Only generic persistence principles shared with Standalone are referenced; no AU/VST3 host work is activated.
- IF-12 may later observe the exact boundary/rejection/fence/release events; this contract does not authorize harness implementation or execution.

PRE-BND-01…14 and RES-PRE-01…14 are documentary identifiers. No public signature, API, queue, executor, allocator, capacity or implementation is selected.

## 7.26 Cross-domain identity propagation — IF-01/03/05/06/07/09/11/12, DEC-043 Standalone

Normative crosswalk: [Cross-Domain Reservation Identity Propagation Audit](PHASE3_CROSS_DOMAIN_RESERVATION_IDENTITY_PROPAGATION_AUDIT.md).

- Every interface crossing that can create an independently progressing obligation carries its canonical parent operation and exact generation scope; child operations have distinct operation identities while inheriting RootID/RootGeneration.
- Admission/permit interfaces preserve ReservationID/Generation and the admission LedgerRevision. LedgerRevision is validation evidence, not an identity substitute.
- Worker dispatch binds AttemptID, WorkerSlotGeneration, optional PermitID/ResourceID, CompletionDestinationID/DestinationGeneration and the attempt's WriterGeneration before submit. Workers cannot mint replacements after an ambiguous acknowledgement.
- Reader interfaces carry LeaseID/ReaderGeneration plus exact source/page generations, range, committed watermark and parent operation; a watermark alone does not protect lifetime.
- Device/MIDI interfaces distinguish endpoint, producer epoch, queue-set generation, callback registration/anchor and payload generations. Endpoint or device identity does not prove callback serialization or quiescence.
- Structural publication carries candidate and expected-old ResourceID/Generation plus command/result/retirement identities. A successful swap transfers the same allocation identity; it does not create a second byte charge.
- Transfer and shutdown interfaces preserve TransferID, source/destination ownership and the exact manifest/ledger revisions. A stale revision blocks commit/seal; it never rebinds an entry to a newer resource.
- AU/VST3 host-specific identity mappings remain deferred under DEC-043; this addendum applies to active Standalone contracts only.

No public signature or ABI is selected. RES-IDP-01…18 are planned documentary fixtures only.


## 7.27 Generation rollover and stale-message contract — IF-01/03/05/06/07/09/11/12, DEC-043 Standalone

Normative companion: [Generation Rollover and Stale-Message Rejection Proof](PHASE3_GENERATION_ROLLOVER_AND_STALE_MESSAGE_REJECTION_PROOF.md).

**Logical preconditions**
- A successor generation has a unique identity and complete byte/non-byte reservation before preparation.
- The current generation remains authoritative until a single namespace-specific commit validates the expected predecessor and exact domain/ledger revision.
- Every asynchronous operation carries its canonical parent operation and the exact generation scopes relevant to its side effect.

**Logical postconditions**
- New work for the predecessor is rejected before side effects or ledger mutation.
- Already accepted old work is reconciled only against its original destination/attempt/lease/resource identity; it is never rebound to successor storage.
- Writer, producer, callback, consumer, reader, result and disposal fences remain independent. A generation change alone releases none of them.
- A stale release or disposal completion cannot affect a successor that reuses a slot/address because ResourceID/PageID/LeaseID and generation are validated together.
- Sequence/epoch wrap and reuse are forbidden; namespace exhaustion fails closed until a proven safe replacement exists.

**Real-time boundary**
- Render and device/MIDI callbacks perform only their already bounded local generation/admission checks. They do not call the coordinator, wait, allocate, free, log or reconcile.
- Callback stale rejection occurs before payload dereference. An invocation admitted before the seal drains against its original payload/anchor generation.

No public signature, token encoding, sequence width, API guarantee or ABI is selected. RES-GEN-01…16 are planned design fixtures only; AU/VST3 host-specific mappings remain deferred under DEC-043.

## 7.28 Per-namespace rollover linearization and reuse-gate contract — IF-01/03/05/06/07/09/11/12, DEC-043 Standalone
Normative companion: [Per-Namespace Rollover Linearization and Reuse-Gate Matrix](PHASE3_PER_NAMESPACE_ROLLOVER_LINEARIZATION_AND_REUSE_GATE_MATRIX.md).

Every generation-sensitive interface must expose or preserve, conceptually, the following contract facts without committing to a public signature or ABI:

- Stable namespace/object identity, owner, predecessor generation and proposed successor generation.
- Parent Root/Operation identity, reservation provenance and exact expected ledger/domain revision.
- Prepare result that remains non-authoritative until the owning commit.
- One documented linearization point for successor authority in that namespace.
- Old-message classification: reject stale new work; reconcile accepted late reports only to the original destination; close only exact old obligations.
- Independent release predicates and a typed reuse decision for the exact storage class.
- Fail-closed behavior on stale revision, missing coexistence capacity, unknown fence or generation exhaustion.

A generic generation comparison is insufficient. Resource/page, reader lease, writer capability, completion destination, callback registration/anchor/payload, MIDI producer/queue, render, root, shutdown and persistent disposal identities remain distinct.

**Real-time boundary:** render/device/MIDI callbacks may perform only bounded local admission/generation checks against pre-published state. They do not perform rollover commits, coordinator ledger mutations, allocation, reclamation, blocking, logging or fallback-record creation.

No API method name, parameter type, token encoding, atomic primitive, memory order or host ABI is selected. AU/VST3 host-specific contracts remain deferred under DEC-043.


## 7.29 Cross-namespace transaction commit and recovery contract — IF-01/03/05/06/07/09/11/12, DEC-043 Standalone

Normative companion: [Cross-Namespace Transaction Commit, Partial Activation & Recovery Proof](PHASE3_CROSS_NAMESPACE_TRANSACTION_COMMIT_AND_PARTIAL_ACTIVATION_RECOVERY_PROOF.md).

Every operation spanning more than one semantic namespace must preserve, conceptually:

- Immutable TransactionID/generation, canonical parent operation, transaction class/policy revision and exact participant set.
- For each participant: owner, stable namespace/object identity, predecessor/successor generation, expected domain revision, reservation provenance and prepare/commit receipts.
- Non-authoritative candidate state until the participant's owning commit point; no cross-domain “prepared means active” shortcut.
- One of three explicit visibility contracts: single logical boundary, dependency-ordered independent commits, or durable/external commit. A caller cannot downgrade the class after failure.
- Exact-once, idempotent participant commit/reconciliation. Lost acknowledgement is OutcomeUnknown and reuses the same identity.
- Partial activation as a participant state vector. Already committed participants remain authoritative; dependent uncommitted participants remain hidden; compensation is a separately admitted operation or the affected closure remains quarantined.
- Pre-reserved candidate/predecessor coexistence, terminal outcome, abort/disposal, reconciliation and any declared recovery/compensation destinations.
- Exact participant and transaction revisions in shutdown accepted-set/manifest accounting.

**Real-time boundary:** audio, device and MIDI callbacks never coordinate cross-namespace commits, wait for another participant, allocate recovery records, perform compensation or call the Resource Coordinator. They use only bounded pre-published local state and their existing admission/fence checks.

**Owner-gated exception:** DEC-042 requires Global Freeze at one logical boundary across four layers. AC-AUD-028 remains unresolved for mixed preparation results; this contract deliberately authorizes neither subset activation nor an all-or-nothing policy choice.

No API method, public type, ABI, transaction manager, atomic primitive, lock, executor or numeric capacity is selected. AU/VST3 host-specific mappings remain deferred under DEC-043.

## 7.30 Cross-domain transaction dependency and failure-cut contract — IF-01/03/05/06/07/09/11/12, DEC-043 Standalone

Normative companion: [Cross-Domain Transaction Dependency Graph and Failure-Cut Analysis](PHASE3_CROSS_DOMAIN_TRANSACTION_DEPENDENCY_GRAPH_AND_FAILURE_CUT_ANALYSIS.md).

Every multi-namespace operation must preserve, conceptually:

- Separate prerequisite, commit-authority, ownership/retention, completion-delivery and recovery edges; a prerequisite DAG is not a synchronous wait-for graph.
- An immutable admitted participant/dependency set, transaction class, exact generations/revisions and reservation provenance.
- A declared failure cut for admission, prepare, commit validation, partial activation, OutcomeUnknown, fence/reclamation and shutdown seal.
- The dependent closure blocked by a failed participant, while independent work proceeds only when resource and authority independence is established.
- A participant state vector and exact owner receipts; no aggregate success/rollback inference from one participant or callback.
- Pre-reserved terminal, reconciliation, abort/disposal, quarantine and any declared recovery/compensation destinations.
- Same-identity reconciliation after ambiguous commit; separately admitted compensation; otherwise exact closure quarantine.

**Real-time boundary:** callbacks do not traverse the transaction graph, wait for participants, acquire the coordinator, allocate recovery records, reconcile or compensate. They observe only bounded pre-published state.

**Owner-gated boundary:** DEC-042's four-layer Global Freeze logical boundary is preserved. AC-AUD-028 remains unresolved; this contract authorizes neither successful-subset activation nor an all-or-nothing policy choice.

No DAG executor, transaction API/ABI, compensation algorithm, lock order, scheduler, numeric capacity or liveness guarantee is selected. AU/VST3 host-specific graphs remain deferred under DEC-043.

## 7.31 Per-operation failure-cut reachability and incremental recovery-vector contract — IF-01/03/05/06/07/09/11/12, DEC-043 Standalone

Normative companion: [Per-Operation Failure-Cut Reachability and Incremental Recovery-Vector Audit](PHASE3_PER_OPERATION_FAILURE_CUT_REACHABILITY_AND_INCREMENTAL_RECOVERY_VECTOR_AUDIT.md).

Each admitted Standalone operation must be reviewable across FC-0…FC-6 with:

- A reachability classification grounded in its current transaction class; N/A may be used only when the cut is not a distinct operation-level state under that contract.
- An identity-aware incremental vector over canonical root reservations, ResourceIDs, terminal/reconciliation destinations, leases, attempts, producer/callback anchors, queue slots, retirement and disposal records.
- Explicit distinction between already-covered live/root obligations and incremental post-cut obligations. No child operation double-reserves root-covered headroom.
- Pre-reserved terminal, reconciliation, abort/disposal, quarantine and any declared forward-recovery/compensation destination before the irreversible boundary.
- Exact owner-specific release predicates; status, timeout, queue emptiness and one generic completion flag are not substitutes.
- Same-identity reconciliation for OutcomeUnknown and no new side effect or second byte charge on retry.
- No callback-side graph traversal, admission, allocation, free, wait, reconciliation or compensation.

DEC-042's four-layer logical Global Freeze boundary remains unchanged; AC-AUD-028 remains owner-gated. DEC-043 keeps this contract Standalone-only. No numeric capacity, transaction API/ABI, executor, recovery algorithm or liveness guarantee is selected. RES-OPFC-01…18 are planned only.


## 7.32 Feasible-state × failure-cut interface consistency — IF-01/03/05/06/07/09/11/12, DEC-043 Standalone

Companion: [Feasible-State × Failure-Cut Cross-Product Coverage Audit](PHASE3_FEASIBLE_STATE_FAILURE_CUT_CROSS_PRODUCT_COVERAGE_AUDIT.md).

This section is a consistency constraint on the existing framework-independent contracts, not a new API surface.

- A caller submits one immutable cross-domain admission bundle with exact operation/participant/generation identities and the complete byte/non-byte vector; the Resource Coordinator admits all dimensions or rejects the bundle without partial ledger mutation.
- Domain-local prepare/commit/fence/release methods remain owned by their semantic domains. The coordinator does not become the commit owner for sample, render, device, MIDI, recording, persistence or shutdown.
- Child operations inherit root-covered headroom; any incremental extension is a separate atomic admission before further materialization.
- Callback and render contexts consume only pre-published bounded state. They do not traverse the cross-product, query the coordinator, wait, allocate, free, reconcile or recover.
- OutcomeUnknown retains the same identity and destination. Independent writer, producer, callback, consumer, reader and disposal predicates remain separate.
- RES-FSC-01…18 are planned only and do not define method names, public types, ABI, synchronization primitives or host-specific interfaces.

DEC-043 keeps this contract Standalone-only. AU/VST3 remain approved R1 product formats, but their host-specific engineering remains deferred. No implementation or Phase 5 execution is authorized.

## 7.33 Conditional state/cut preconditions and evidence-gate contract — DEC-043 Standalone

The [Conditional Cell Prerequisite and Evidence-Gate Matrix](PHASE3_CONDITIONAL_CELL_PREREQUISITE_AND_EVIDENCE_GATE_MATRIX.md) defines when a conditional oracle may be instantiated and which external evidence remains necessary.

- The cell key remains RES-CELL-xx/FC-y; the state/cut classification is immutable for this audit revision.
- A missing scenario prerequisite yields Not Applicable for that execution, never an implicit pass.
- Deterministic fault injection may exercise identity, revision, participant and ledger invariants without claiming external platform/durable behavior.
- Q-T07 capacity, Q-T15 persistence, Q-T16 decoder, Q-T01/Q-T03/Q-T17 platform evidence and AC-AUD-028 owner policy remain independent gates.
- No API/ABI, status code, callback primitive, numeric capacity or AU/VST3 host contract is selected. DEC-043 keeps this active workstream Standalone-only.


## 7.34 Claim evidence provenance across interface boundaries — DEC-043 Standalone

The [Claim Evidence Artifact Manifest](PHASE3_CLAIM_EVIDENCE_ARTIFACT_MANIFEST_AND_CLOSURE_CHECKLIST.md) is the artifact index for later validation of IF-01…IF-12.

- Each claim pins producer/consumer ownership, execution context, data lifetime, boundedness, failure behavior, source revision and evidence authority.
- Active Standalone IF-03/05/06/07/09/11 claims retain exact operation, generation, reservation, reader/writer, callback/queue and completion identities as applicable. A coordinator ledger receipt does not replace domain or platform evidence.
- IF-01/IF-11 host-normalization/state-stream material remains a future adapter boundary where AU/VST3-specific. DEC-004/026 product scope is preserved; DEC-043 keeps host research and implementation deferred.
- No signature, ABI, host ID, SDK, queue primitive, capacity or test authorization is created.

No interface gate is closed; no tests or host work are performed.


## 7.35 Source authority and revision pinning across interface claims — DEC-043 Standalone

Normative source map: [Evidence Artifact Source, Authority & Revision Crosswalk](PHASE3_EVIDENCE_ARTIFACT_SOURCE_AUTHORITY_AND_REVISION_CROSSWALK.md).

- Each IF claim must cite the current source commit and blob SHA, plus API/OS/SDK version where applicable; a mutable branch URL is navigation, not evidence provenance.
- Product decisions, platform semantics, enforced configuration, measurements and owner/legal receipts remain separate authority classes.
- Callback/worker interfaces must not infer quiescence from stop, unregister, dispose, cancellation, queue-empty or generation change unless the exact selected contract proves the relevant barrier.
- Resource claims preserve canonical Operation/Participant/Resource/Reservation/Generation/LedgerRevision identities and domain-specific release receipts.
- AU/VST3 adapter-specific host claims remain deferred under DEC-043; this section creates no host API/ABI, SDK selection or host test authorization.

No interface gate is closed and no test or host work is performed.
