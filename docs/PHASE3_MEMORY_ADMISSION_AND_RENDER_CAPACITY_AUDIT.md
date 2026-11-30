# Phase 3 Memory Admission and Render Capacity Audit

**Version:** 0.5 — materialization permit lifecycle and idempotent accounting  
**Status:** Proposed engineering contract; no numeric process-memory budget, host topology, framework, or implementation is approved.  
**Baseline:** DEC-017/020/025/026/028/040; GS-ARC-006/007; AU/VST3 adapter contract; Q-T03/Q-T05/Q-T07/Q-T17.  
**Scope:** Documentation-only audit. No code, host prototype, benchmark, or runtime measurement was performed.

## 1. Executive findings

The architecture already requires reservation-based admission for sample assets, Freeze, recording, and state restore. This audit closes a separate accounting gap: the render-time working set must be sized from the host's negotiated maximum block and bus arrangement, not from the current callback's frame count.

The normalized render capacity is:

- **AU:** host-provided `maximumFramesToRender`, established before render resources are allocated.
- **VST3:** `ProcessSetup::maxSamplesPerBlock`, established while the component is inactive.
- **Standalone:** the audio-device callback's configured maximum block size.

For each prepared configuration, define `B` as the maximum frame capacity and `N` as the actual frame count for a render call. The invariant is `0 <= N <= B`. The audio callback never grows or reallocates scratch storage. A host call exceeding the prepared capacity is a bounded configuration/protocol failure; the adapter must not write out of bounds or attempt an in-callback resize.

The current product/host documents also need a clear distinction between **physical host input buses** and **logical per-layer source views**. The R1 product specification does not impose a fixed product-level cap on live-input channels/sources. A single optional stereo input bus is therefore a minimum host-validation configuration, not a product-wide maximum. A host input view may be fanned out read-only to several layers without allocating four duplicate copies.

## 2. Product and host constraints preserved

- R1 has exactly four independent layers (DEC-017).
- The product requires one stereo master output and four independent stereo layer outputs (GS-ARC-006); layer outputs may be optional/deactivated where a host cannot expose them, but the internal layer contribution to master remains.
- Every layer can use live external audio as a source (DEC-020).
- Product policy does not set a fixed maximum number of live-input channels/sources; actual availability is constrained by device, host routing and measured resources.
- Mono input is centered for stereo layer processing (DEC-040).
- The six-minute stereo 48 kHz float32 source duration remains a target subject to measured feasibility and safe memory (DEC-028).
- Unsaved recordings and Freeze snapshots remain embedded in plugin state (DEC-025).
- No disk streaming, silent truncation, in-use asset eviction, or product-scope change is introduced.

## 3. Render-capacity model

### 3.1 Host maximum versus actual frames

| Runtime | Capacity source | Reconfiguration rule |
|---|---|---|
| AU | `maximumFramesToRender` | Set before `allocateRenderResources`; a changed maximum requires the AU resource lifecycle to be deallocated/reconfigured/reallocated. |
| VST3 | `ProcessSetup::maxSamplesPerBlock` | Change only while inactive: stop/deactivate, run `setupProcessing`, then reactivate/restart under a new lifecycle generation. |
| Standalone | Device callback's configured maximum | Prepare a new device/render configuration off the callback and publish only after the device lifecycle makes the old configuration quiescent. |

For every audio-render call:

1. Read the actual frame count `N` supplied by the host/device.
2. Validate `N <= B` before any scratch-buffer indexing.
3. Process only the actual `N` frames; unused capacity is not rendered.
4. Never resize, allocate, free, or change buffer capacity in the callback.
5. If `N > B`, enter a bounded adapter error path, record the fault outside the RT path, and produce the format-defined safe failure/output behavior without touching memory beyond `B`. Exact SDK status mapping is adapter-specific and must be validated; it is not guessed here.

A VST3 parameter-flush call with `numInputs == 0` and `numOutputs == 0` is not an audio render. It must not access audio scratch buffers, consume a fabricated frame count, or advance audio/transport. AU parameter scheduling may arrive from multiple thread contexts; it is an event-ingress concern, not permission to resize render resources.

### 3.2 Byte-accounting formula

For float32 audio, let:

- `S = sizeof(float) = 4 bytes`;
- `B` = prepared maximum frames per block;
- `C_in` = channels actually copied into engine-owned input staging;
- `C_out` = channels actually copied into engine-owned output/working staging.

Then:

`M_transient = B × S × (C_in + C_out)`

This is the payload size only. Add separately accounted alignment, guard regions, metadata and any other algorithm-specific workspaces. The formula must use checked multiplication before allocation.

For the product's five stereo output buses (master + four layer stems), if an implementation chooses to stage a full copy of every output bus, `C_out = 10`, giving `40 × B` bytes. If it also stages one stereo live-input bus, `C_in = 2`, giving `48 × B` bytes total.

| Illustrative prepared capacity B | Five stereo output copies | Plus one stereo input copy | Combined payload |
|---:|---:|---:|---:|
| 1,024 frames | 40 KiB | 8 KiB | 48 KiB |
| 4,096 frames | 160 KiB | 32 KiB | 192 KiB |

These are arithmetic examples, not an approved block-size range or a required allocation topology. Q-T17 remains open.

### 3.3 Borrowed host buses versus owned scratch

The five host output bus buffers and negotiated input buffers are normally borrowed views valid only for the callback. Their payload must **not** be counted as engine-owned scratch merely because the engine writes/reads them. The engine's transient memory ledger counts only buffers it actually owns or stages.

The implementation may render directly into valid host output buffers where signal flow and bus activation permit. It may also require internal per-layer working planes for FX, stem taps, master summing or crossfades. Those planes must be explicitly enumerated in the implementation's memory ledger; the architecture must not assume either zero scratch or five unconditional full-bus copies.

For input routing, the host adapter owns a negotiated collection of physical input buses/channels and normalizes it into mono/stereo channel-pair views while preserving source bus/channel identity; a wider physical bus may therefore produce multiple normalized views. It constructs logical per-layer source views for the four layers. A logical view may alias the same read-only host input samples used by another layer. Fan-out is not four extra copies. A copy is charged only if an explicit staging/format-conversion operation materializes one.

If the selected host exposes only one stereo input bus, all four layers may be routed from that source subject to the product's per-layer source controls. Additional independent physical inputs are available only where the host/device exposes and validates them. The one-stereo-input prototype configuration is not a fixed R1 product cap.

## 4. 32-bit sample data versus process architecture width

These are distinct concepts:

- **float32** describes the audio sample representation and is four bytes per sample in the calculations above.
- `FrameCount`/sample offsets may use a 32-bit unsigned integer without implying a 32-bit process.
- The existing macOS architecture investigation targets x86_64 and arm64, both 64-bit process architectures; Q-T03 (minimum macOS/architecture support) remains formally open. No 32-bit macOS build target is approved or implied by the use of `uint32_t`.

Memory accounting must use a wide unsigned byte-count type (candidate: `uint64_t`) with checked multiplication/addition. Before allocating, validate that the result fits the platform's `size_t` and the admission ledger's remaining capacity. Reject overflow or unrepresentable sizes before allocation. Do not cast a byte count to `size_t` first and then attempt to detect overflow.

Long-lived frame totals, recording lengths and serialized chunk lengths must remain 64-bit. A per-callback `FrameCount` is bounded by the negotiated host/device capacity. This distinction applies on both x86_64 and arm64.

## 5. Render-resource preparation and lifecycle

A prepared render-resource generation is keyed by at least:

- sample rate;
- maximum frames per block `B`;
- negotiated input channel/bus arrangement;
- negotiated output bus/channel arrangement;
- internal sample format and processing mode assumptions that affect buffer shape.

Preparation occurs off the render thread and reserves/allocates all fixed scratch and DSP workspaces needed by that generation. Publication is permitted only through the host/device lifecycle and safe-point rules already defined in the Threading and Plugin Bus specifications.

On reconfiguration:

1. Stop/deactivate or otherwise quiesce the old host/device configuration according to its API contract.
2. Build and admit the complete new resource generation off-thread.
3. If admission or preparation fails, preserve the prior valid configuration where the host lifecycle allows it; otherwise remain in a defined inactive/error state. Do not publish a partial resource set.
4. Advance the lifecycle generation and publish the complete new configuration.
5. Retire old resources only after no callback can still reference them; final destruction remains non-RT.

A smaller actual callback block does not justify shrinking buffers during processing. A changed maximum or bus arrangement is a lifecycle event, not a per-block allocation opportunity.

## 6. Admission ledger separation

Keep separate ledger categories for:

1. Persistent/resident decoded library sample payloads.
2. Active, pending, reader-held and retiring sample generations.
3. Recording rings and committed unsaved recordings.
4. Freeze snapshots and retention/rotation headroom.
5. State serialization/restore staging and embedded audio chunks.
6. Analysis/waveform data.
7. Fixed render scratch and per-layer working planes.
8. FX delay/state memory, voice/grain pools and modulation/sequencer runtime.
9. Adapter staging or format-conversion buffers, if any.

Do not double-count borrowed host buffers or shared immutable sample handles. Do count physical copies, retained generations and simultaneously live staging payloads. Admission for a state restore or Freeze must include the peak coexistence of old active state, new prepared state, readers, staging and retirement—not only the final steady-state payload.

The existing raw-audio estimate remains: one six-minute stereo 48 kHz float32 source is 138.24 MB decimal; four sources are 552.96 MB decimal. Four additional full-length Freeze copies would bring source-plus-snapshot audio payload to 1,105,920,000 bytes (about 1.03 GiB). This excludes all render scratch, active recording headroom and other runtime overhead. It is not a process-memory budget.

## 7. Required validation evidence (not yet run)

- AU: verify actual render frame counts never exceed the prepared `maximumFramesToRender`; verify changed maximum follows the AU resource lifecycle.
- VST3: verify actual `numSamples` stays within `maxSamplesPerBlock`; verify deactivate/setup/reactivate ordering; verify zero-bus parameter flush touches no audio scratch and advances no transport.
- Standalone: verify device maximum and sample-rate/channel reconfiguration generations.
- Boundary cases: `N = 0` where permitted, `N = 1`, `N = B`, and a deliberately invalid `N > B` adapter fixture.
- Bus permutations: master only; master plus any subset of four layer outputs; optional input absent; mono input; stereo input; multiple negotiated input channels/buses where the host supports them.
- Verify one stereo input may be fanned out to four layer source views without four implicit copies; verify any actual staging copy is accounted.
- Checked arithmetic: multiplication/addition overflow, `uint64_t` to `size_t` conversion, and admission-ledger exhaustion.
- Reconfiguration stress: repeated sample-rate, maximum-block and bus-layout changes with allocation guards proving no render-thread allocation/free.
- Confirm inactive layer outputs do not remove layer contribution from master and do not cause duplicate summing.
- Confirm AU failed input pull is treated as unavailable input for that call; no stale buffer is read.

These are planned validation obligations, not test results. Numeric memory headroom, warning thresholds, maximum input channels, maximum block size, maximum simultaneous recordings and global grain budget remain open pending approved host matrix and authorized measurement.

## 8. Open gates

- Q-T03: minimum macOS and supported architecture baseline.
- Q-T05: resident sample policy and long-sample strategy.
- Q-T07: measured global grain/CPU budget.
- Q-T17: supported sample-rate, block-size and latency matrix.
- Q-P06/Q-P09: final AU component and host-specific bus exposure/activation.
- AR-01/AR-02: event precedence and deterministic overload/reclamation policy.
- DEC-042 owner review: successful-subset versus all-or-nothing behavior for mixed Global Freeze preparation outcomes.

No owner decision is inferred by this audit. No framework, AU component type, plugin bus maximum, numeric memory budget or implementation is selected.



## 9. State serialization and migration working-set admission

State save/restore has a separate peak working set from steady-state audio rendering. Admission must account for the maximum simultaneously live physical payloads, not only the final state-file size.

Candidate accounting:

M_state_peak = M_old_active + M_snapshot_payloads + M_candidate_payloads + M_manifest_directory + M_transport_staging + M_codec_workspace + M_digest_workspace + M_retirement

Interpretation:

- M_old_active includes the active graph and any sample/recording/Freeze assets retained until the restore commit and reader retirement.
- M_snapshot_payloads includes immutable recording and Freeze regions retained while save is in progress. A shared immutable asset is counted once; a physical copy is counted separately.
- M_candidate_payloads includes decoded/prepared embedded recordings, Freeze snapshots and any sample conversion needed by the restored candidate.
- M_manifest_directory includes the manifest, chunk table, validation metadata and migration representation.
- M_transport_staging includes only buffers actually owned/materialized by the adapter. Borrowed host stream memory is not charged as engine-owned.
- M_codec_workspace and M_digest_workspace are included only if compression or digest calculation uses additional workspace. Both remain non-RT and require admission.
- M_retirement includes old generations awaiting safe non-RT destruction.

Host-specific distinction:

- AU fullState/fullStateForDocument are dictionary-shaped. If a target host/API path materializes the embedded payload as one or more complete Data values, count the complete materialized bytes plus any immutable source snapshot. Do not assume an incremental streaming path.
- VST3 IBStream permits incremental read/write calls, but the adapter still needs a bounded transfer buffer and the host may internally buffer its own stream. Do not count unknown host-owned memory as engine memory, and do not claim that the host streams to disk without evidence.
- Standalone file serialization can stream bounded slices from immutable snapshots; the application-owned I/O worker and any OS cache are distinct from render scratch.

Required invariants:

1. Use checked 64-bit arithmetic for total/container/chunk lengths and verify conversion to size_t and host API argument widths before allocation or transfer.
2. Reserve memory for old active state + candidate state + snapshots + transfer/decode staging + pending retirement before restore publication.
3. Do not double-count a shared immutable library asset; do count Freeze copies, AU Data materialization, decode output and staging copies.
4. Release reservations only after the corresponding non-RT owner has disposed of the payload or the old runtime is no longer readable.
5. If admission fails, preserve the previous active state and all valid in-memory recordings; never silently omit DEC-025/DEC-042 payloads.
6. No compression, digest, allocation, file I/O or host-stream transfer is performed by the audio callback.

No maximum embedded-state size, AU materialization limit, VST3 transfer-slice size, codec workspace, compression ratio, warning threshold or process-memory budget is set. Q-T15/Q-T07 and host prototypes remain gates. This section contains accounting requirements only; no benchmark or memory measurement was performed.

## 10. State I/O scheduling and unified peak admission — 2026-11-28

State-save admission must distinguish physical bytes from retention-capacity reservations:

- A pinned page that aliases the live recording pool is counted once as physical memory; its pinned-page occupancy still consumes retention capacity.
- A copied snapshot/staging page is an additional allocation and is counted separately.
- Shared immutable library assets are counted once. AU Data materialization is an additional allocation only when it creates an additional owned copy.
- VST3 transfer staging is counted at its actual allocated capacity. Unknown host-owned stream buffering remains an evidence limitation, not an invented multiplier.
- Spare writable recording pages are included in the recording pool's physical allocation once; their availability is tracked separately from pinned-page occupancy.
- A retired generation is not counted twice if it is already included in the old-runtime allocation set.

Planning models:

`M_save_peak = M_live_runtime_and_recording_pool + M_snapshot_copy + M_manifest_directory + M_AU_materialization + M_VST3_or_file_transfer + M_codec_workspace + M_digest_workspace + M_other_retired_allocations`

`M_restore_peak = M_old_runtime + M_candidate_runtime + M_decode_or_conversion_staging + M_manifest_and_migration + M_transport_staging + M_codec_workspace + M_other_retired_allocations`

If save, restore, Freeze, recording retention or sample replacement overlap, admission uses their union of simultaneously live physical allocations and capacity reservations. Independent per-feature budgets are not sufficient.

The capture watermark is the latest fully committed recording block/page included in the immutable descriptor. Stale descriptors cannot be reported as successful DEC-025 document saves. Retention leases protect the exact source-generation/frame range until the last reader completes; the writer continues only into separately reserved writable capacity and never waits.

Reservation rollback and lease release occur off-render after readers quiesce. All totals/offsets use checked wide arithmetic before conversion to size/host API widths. No numeric budget, concurrency count, page capacity, AU payload limit, VST3 transfer slice or callback deadline is selected. See `PHASE3_STATE_IO_SCHEDULING_AND_PEAK_MEMORY_ADMISSION_AUDIT.md`.


## 11. State callback materialization and host-process accounting — 2026-11-28

The callback evidence matrix adds two memory-accounting constraints:

- AU state is dictionary-shaped. Count the plug-in-owned manifest, Data objects, materialized payloads and any confirmed bridging/copy allocations separately. The number of Foundation/host copies is unknown; do not apply an assumed multiplier.
- VST3 plug-in-owned transfer buffers are counted at their actual allocated capacity. Host-owned IBStream buffering is unknown and is not a plug-in allocation unless a prototype demonstrates an owned copy.
- Bitwig's documented hosting modes can place plug-ins in the audio-engine process or in separate shared/individual processes. Any future authorized memory prototype must record the selected mode, per-process memory and aggregate process memory. Process isolation changes accounting boundaries; it does not remove the payload's physical-memory cost.
- A state callback that overlaps render may retain immutable snapshot pages while the recorder continues. Count those pages once as physical memory and separately reserve the required retention/writable capacity.
- State save/restore admission continues to include old runtime, snapshot retention/copy, AU materialization or VST3 staging, decode/codec workspace and pending retirement. Unknown host-owned buffers remain an evidence gap, not an invented byte estimate.

No memory measurement, process-memory budget, copy count, payload limit or benchmark was produced. See the callback/freshness evidence matrix and Q-T15/Q-P09 gates.


## VST3 state-stream staging and failure accounting — 2026-11-28

The VST3 failure protocol requires memory accounting to distinguish:

- Immutable component snapshot and retained recording/Freeze ranges.
- Prebuilt container/manifest and any bounded transfer staging owned by the plug-in.
- Host-owned IBStream buffering or process/IPC copies, which remain unknown until an authorized prototype.
- Restore candidate, decoded chunks, integrity workspace and old-runtime retirement.
- Separate controller-state staging, which must not duplicate the component audio payload.

A short write does not release source retention: the serializer retains its immutable snapshot/leases until the complete required component stream has been emitted or the operation has failed and all readers are quiescent. A failed partial write is not a completed save. A short read or corrupt required chunk cannot be admitted as a restore candidate.

The aggregate admission model remains M_peak = M_old + M_snapshot + M_candidate + M_host_or_stream_staging + M_decode_or_codec + M_retirement. No host copy multiplier, maximum payload, transfer slice or numeric budget is assigned. See PHASE3_VST3_STATE_FAILURE_PROPAGATION_EVIDENCE_PROTOCOL.md.


## 13. VST3 dirty-notification metadata — 2026-11-28

The VST3 dirty-state path transports generation metadata, not audio payload:

- Count any bounded mailbox/queue slots and fixed-size generation records in the non-RT control-memory ledger.
- Do not count the same scalar record twice when ownership transfers between producer mailbox and controller drain; count any actual copy separately.
- No audio-buffer copy, container staging or codec workspace is implied by `IComponentHandler2::setDirty`.
- The interface/queue remains optional and host-dependent. Capacity, primitive, dispatcher and retry policy remain open; no numeric memory budget is inferred.
- Audio Thread publication must use pre-existing bounded storage and cannot allocate or wait.

See **PHASE3_VST3_DIRTY_STATE_NOTIFICATION_AND_SAVE_TRIGGER_AUDIT.md**. This section does not alter the state-I/O peak payload model.


## 10. DEC-043 Standalone execution refinement

For the active Standalone target, the device callback's configured maximum is the prepared capacity source; actual negotiated sample rate, channel layout and device generation are part of the render-resource key. The AU/VST3-specific capacity rows above remain historical reference and are not active Phase 3 execution blockers until the Standalone readiness gate.

The dedicated [PHASE3_STANDALONE_AUDIO_RATE_DECODE_AND_RESOURCE_ADMISSION_AUDIT.md](PHASE3_STANDALONE_AUDIO_RATE_DECODE_AND_RESOURCE_ADMISSION_AUDIT.md) adds:
- native source-rate asset retention and compensated playback increments;
- AudioToolbox-first random-access WAV/AIFF/FLAC decoding and required fixture coverage;
- the Standalone 44.1–192 kHz / 16–4096-frame validation envelope, without claiming all devices support every combination;
- deterministic preallocated global grain-pool admission and explicit overload behavior;
- exact six-minute stereo float32 payload arithmetic and the 26-fixture Standalone validation plan.

The raw sample payload is 138.24 MB decimal per six-minute stereo 48 kHz float32 layer and 552.96 MB decimal for four independent layers. This is not a memory ceiling. The numeric global grain cap, per-layer reservation floors, voice maximum, process-memory budget, device compatibility matrix and overload policy remain open pending authorized reference-machine/device evidence. No test or benchmark has been run.

## 14. Standalone MIDI ingress queue storage and lifecycle admission — 2026-11-29

This section extends the existing physical-memory ledger to the active DEC-043 Standalone MIDI ingress. It is a symbolic admission contract only: no endpoint-count limit, queue capacity, event-record ABI, platform API, numeric memory budget or implementation is approved.

### 14.1 Count producer streams, not device labels

The queue unit is the **producer stream** defined in `THREADING_AND_OWNERSHIP_SPECIFICATION.md` §3.1.1: one callback execution context proven to be serialized with respect to itself. An endpoint is not automatically one producer. Independent callback streams require independent SPSC storage; same-endpoint concurrent callbacks require a separately reviewed bounded MPSC or a proven non-blocking serialization boundary.

Let:

- `P` = number of simultaneously admitted producer streams in one active configuration;
- `K_p` = fixed number of event slots reserved for producer stream `p`;
- `S_p` = aligned byte stride of the largest normalized event slot for that stream, including the complete inline event envelope;
- `Q_p` = queue-control metadata owned for that stream (indices/sequences, generation state and fixed overflow counters);
- `R` = any separately allocated reserved Panic/All Sound Off storage;
- `C` = any separately allocated bounded coalescing-mailbox storage for continuous controls;
- `A` = endpoint-scoped parser state actually allocated (for incomplete CC/NRPN and other parser state).

The queue-set payload and owned metadata are:

`M_queue_set = Σ(p=1…P) [K_p × S_p + Q_p]`

The additional ingress state is:

`M_ingress = M_queue_set + R + C + A`

These are symbolic byte-accounting equations. If the reserved Panic slot is carved out of `K_p`, it is already counted in `M_queue_set` and must not be added again as `R`. If coalescing storage or a parser is embedded in an already counted fixed record/control block, count it once only. MPE source-note identity tables are accounted in the existing voice/runtime category, not duplicated here.

### 14.2 Event-slot size and bounded payload

`S_p` must be derived from the eventual concrete normalized record layout, including event kind/payload, endpoint identity, connection generation, channel/note or MPE identity where applicable, timestamp, source-local sequence, block-relative offset, origin and alignment/padding. This document does not invent a C++ struct size.

- Platform packet pointers and callback-owned variable-length memory are never retained.
- A variable-length payload cannot make a queue slot unbounded. If a future accepted event class requires variable payload, it needs a separately bounded preallocated payload pool with its own capacity/stride ledger and ownership/retirement rules.
- A bounded MPSC implementation may require algorithm-specific sequence/control metadata beyond the SPSC expression; that metadata must be measured from the selected primitive and included explicitly. No MPSC algorithm is selected here.
- Queue capacities are fixed for a prepared configuration. Dynamic growth, resize or allocation from a MIDI/device or render callback is prohibited.

### 14.3 Admission and generation transition

The non-RT resource coordinator must reserve the complete queue set and its parser/control storage before enabling the corresponding producer callbacks. Endpoint activation is not permitted to publish a partially allocated queue topology.

1. Resolve the candidate producer-stream topology from the selected API's documented callback-concurrency guarantees.
2. Compute all byte counts using checked wide arithmetic; validate `uint64_t` totals against `size_t` and the global ledger before allocation.
3. Reserve and prepare the complete candidate queue set off callback, with its connection/ingress generation and overflow counters initialized.
4. Only after successful preparation may the device service enable the new producer stream(s).
5. If admission fails, keep the candidate endpoint/stream unavailable and report the failure; do not silently substitute another endpoint or corrupt an already active queue set.
6. On disconnect/reconnect or topology replacement, invalidate the old generation. Old queued records are rejected by generation before routing.
7. Retain old queue storage until producer callbacks are quiescent and the audio consumer has finished reading/draining or rejecting the old-generation records. Destroy it off RT only after those conditions hold.

During a transition, count every physically distinct live queue set:

`M_MIDI_transition_peak = M_active_queue_set + M_candidate_queue_set + M_retiring_queue_set + M_other_concurrent_reservations`

Omit a term only when the corresponding allocation is demonstrably reused rather than simultaneously retained. Do not count the same queue storage twice merely because ownership changes. Do count distinct old/new allocations that coexist while callbacks or the consumer can still reference them.

### 14.4 Global-ledger integration

Add MIDI ingress as a distinct sub-ledger under the existing global physical-memory admission model. It covers fixed producer queues, queue metadata, reserved recovery storage, bounded continuous-control mailboxes and parser state. It does not represent audio payload, borrowed platform packet memory or host/device buffers.

Admission for a new endpoint or producer stream must be atomic with respect to the global ledger: either the entire required queue set is reserved, or none of its allocations become active. The ledger must include overlap with sample loading/replacement, recording retention, Freeze, state save/restore, render scratch and pending retirement whenever those allocations are simultaneously live. Independent per-feature budgets cannot each spend the same remaining physical-memory headroom.

No numeric `P_max`, `K_p`, `S_p`, MPSC overhead, queue burst threshold, process-memory budget or endpoint merge policy is selected. Until endpoint policy and API producer guarantees provide a finite maximum active stream count, the total queue-set bound cannot be numerically closed. This is an explicit SG-06/SG-05 evidence gate, not a reason to guess a cap.

### 14.5 Planned validation fixtures — not executed

| Fixture | Scenario | Required assertion |
|---|---|---|
| MIDI-MEM-01 | Reconcile a prepared multi-producer queue set against the memory ledger | Sum of every fixed slot, queue-control block, parser state, optional mailbox and separate recovery slot matches the reservation; embedded/reused storage is not double-counted |
| MIDI-MEM-02 | Admit a new endpoint/producer stream when the global ledger has insufficient headroom | Candidate queue set is rejected before callback activation; existing active streams and their generations remain valid; failure is visible |
| MIDI-MEM-03 | Disconnect/reconnect while old and new generation queue sets overlap | Peak reservation includes distinct active/candidate/retiring storage; old storage is not released until callbacks are quiescent and consumer access has ended |
| MIDI-MEM-04 | Overflow and narrowing boundaries in queue-set admission arithmetic | Checked multiplication/addition and `uint64_t`→`size_t` validation reject overflow/unrepresentable totals before allocation; no callback-time growth occurs |

These fixtures extend the 27 existing Standalone MIDI/device/transport fixtures to 31 planned fixtures. They are design obligations only; no tests, hardware runs or measurements were executed.

## 15. Cross-domain Resource Coordinator transaction — 2026-11-29

The shared ledger now has a proposed cross-domain admission contract in [PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md](PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md). The coordinator is a serialized non-RT admission authority, not an audio service or payload owner.

- Sample/decode, render-generation, MIDI-topology, recording, Freeze and state-I/O requests must reserve against one aggregate ledger; independent feature budgets cannot spend the same headroom.
- A multi-category request is admitted completely or rejected without partial reservations. Physical bytes and non-byte retention/capacity reservations remain distinct.
- Reserved-but-not-materialized bytes remain charged. Actual-size reconciliation cannot exceed the reservation; an oversized candidate is rejected before publication and may be resubmitted only as a new admission request.
- Publication changes the lifecycle state of the same allocation identity; it does not create a second physical charge. Old generations remain charged through reader quiescence and non-RT destruction.
- Save/file/host-stream completion is distinct from runtime graph publication. Existing standalone atomic-file and host-owned stream limitations remain unchanged.
- AC-AUD-028 remains open; no mixed Global Freeze publication policy is selected.

The resource vector now explicitly distinguishes physical bytes, distinct pinned-page generations, per-reader lease records, recorder writable-page slots, structural-command slots, retirement credits and bounded worker/completion records. A page lease does not add physical bytes; a copied snapshot does. Multiple readers of one page add lease-record capacity but do not multiply the page's pinned-page or byte charge.

Before any publication that can displace a live generation, the owner must reserve a retirement credit tied to the expected old generation. Retirement queue/fallback saturation rejects or defers the replacement before swap. The credit and old allocation remain charged until all readers quiesce and non-RT destruction/reuse completes. These are capacity obligations, not numeric limits.

RES-ADM-01…18 are planned fixtures only. No numeric budget, coordinator implementation, lock-free primitive or measurement is introduced.

## 16. Bounded retirement and completion storage accounting — 2026-11-29

The symbolic proof and Standalone reader/producer inventory are in [PHASE3_BOUNDED_RETIREMENT_AND_COMPLETION_CAPACITY_PROOF.md](PHASE3_BOUNDED_RETIREMENT_AND_COMPLETION_CAPACITY_PROOF.md).

Let R_max be the maximum cardinality of distinct outstanding retirement identities (bounded conservatively by Σ(A_d × U_d) when identities have one canonical owner), S_max the maximum outstanding structural-command records, P_max the maximum publication results, J_max the maximum preparation-job records and L_max the maximum reader/lease records. Execution-attempt slots X_d and worker-completion destinations Cw_d are separate capacities and must be included in the control-memory ledger whenever their storage is distinct or their lifetimes coexist. The ledger must include the actual ticket, handoff, collector, command, job, attempt, lease and completion storage required by the chosen topology.

- Separate channels require capacity at least equal to their own simultaneous outstanding maximum. A shared completion pool must cover all independently outstanding record classes that can coexist.
- One ticket record transferred in place is charged once; separate queue slots/status cells are separate physical allocations and are charged separately. No assumed coalescing or host-owned memory multiplier is allowed.
- Capacity is admitted before publication. If any required ticket, command, reader or completion capacity is unavailable, reject/defer before swap. A stalled reader/collector keeps the ticket and its bytes charged; backpressure is safe, early release is not.
- Numeric sizes require the concrete record layouts and finite enforced A_d, U_d, S_d, P_d, J_d, X_d, Cw_d, N_r and L_r. These maxima remain open, so no numeric control-memory or process-memory budget is claimed.

## 17. Scenario-based Standalone concurrency envelope — 2026-11-29

The product-cardinality/overlap/concurrency distinction and domain register are maintained in [PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md](PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md).

For each required overlap scenario s, the byte peak is the sum of distinct physical allocation identities that coexist (active, candidate, retiring, staging and separately allocated control storage), plus still-committed unmaterialized reservations. Shared immutable payloads are counted once; copies are separate allocations.

Non-byte capacity is calculated independently for each dimension: voice/grain/queue slots, pinned pages, writable pages, reader leases, retirement credits, structural commands, preparation jobs and completion records. A page lease does not duplicate page bytes; each independent reader still consumes lease metadata.

The required peak is the maximum across scenarios after combining scenarios that the approved workflow permits to overlap. In particular, the envelope must include recording with per-layer Freeze, recording with project save, Freeze snapshot reads during save, old sample readers during replacement, old render callbacks during device reconfiguration and old MIDI producers/consumer during reconnect.

The five recording targets (four layers plus stereo master) and four layers are product cardinalities only. They do not set simultaneous recording, worker, callback, voice or grain maxima. Q-T07, callback/producer counts, reader multiplicities and all A_d/U_d values remain OPEN. No process-memory budget or numeric capacity is claimed.


## 18. Reservation-enforced materialization — 2026-11-29

The Resource Coordinator reservation is a ceiling only if every project-owned allocation is constrained before it occurs. The [Reservation-Enforced Materialization Audit](PHASE3_RESERVATION_ENFORCED_MATERIALIZATION_AUDIT.md) adds this missing enforcement boundary.

- Every sample, recording, Freeze, state, render and control-storage allocation consumes a bounded materialization permit derived from an already admitted root transaction.
- A permit is a sub-allocation of the root reservation, not a second ledger charge. Reserved bytes transition to materialized allocation identities without double-counting.
- Variable-size decoder/serializer output must be chunk-bounded or otherwise have a reliable maximum. Any reservation extension is admitted before the next allocation; denial aborts the unpublished candidate.
- Moving buffer growth includes old + new + workspace in the transient peak. An in-place realloc guarantee is not assumed.
- Known alignment/guard/allocator overhead is included. Opaque platform/library-owned workspace remains an explicit evidence gap; no complete process-RSS bound is claimed while it is unknown.
- For corrupt or compressed project chunks, declared and expanded sizes are checked before allocation. Required DEC-025 recording and DEC-042 Freeze payloads are never silently omitted to fit a candidate.
- All permit, allocation, growth, disposal and reconciliation work remains non-RT. No callback allocates, resizes, frees or waits.

RES-MAT-01…08 are planned fixtures only. This refinement adds no numeric memory budget, decoder choice, allocator API, benchmark, test execution or SG-gate closure. Q-T07/Q-T15/Q-T16 remain open.


## 19. Materialization permit conservation and replay-safe accounting — 2026-11-29

The [Materialization Permit Lifecycle and Idempotent Accounting Audit](PHASE3_MATERIALIZATION_PERMIT_LIFECYCLE_AND_IDEMPOTENT_ACCOUNTING_AUDIT.md) makes the byte-ledger transitions explicit:

- A permit maximum is moved from the root's unissued remainder into one in-flight permit term; issuing/claiming it does not add a second charge.
- On successful materialization, the permit maximum is replaced by the actual live allocation bytes and the unused difference returns to the root remainder once. A definitive no-allocation failure or unclaimed revocation returns the maximum once.
- An ambiguous claimed allocation remains fully charged as OutcomeUnknown. A reported overshoot is recorded at actual observed size as a contract violation, never clamped to the permit.
- Allocation bytes remain charged after permit completion and through Candidate/Active/Retiring/DisposalPending until confirmed non-RT disposal/reuse. Reader leases and retirement/completion capacities remain separate ledger dimensions.
- Permit, allocation and completion record slots are bounded capacity claims and must be admitted before the worker can claim/allocate.
- Duplicate issue/claim/materialization/failure/extension/cancel/release messages are replay-safe by operation identity; stale generations and conflicting payloads cannot decrement or expand the ledger twice.

The compliant-path identity is: Committed = UnissuedRootRemainder + InFlightPermitMaximum + LiveMaterializedAllocationBytes + OtherCommittedReservations. This is a symbolic accounting identity, not a numeric process-memory budget. RES-MAT-09…17 are planned only; Q-T07/Q-T15/Q-T16 and finite capacities remain open.



## 17. Permit and completion metadata memory — 2026-11-29

Permit, idempotency, attempt, allocation-accounting and completion records consume physical metadata storage as well as non-byte capacity slots. Their backing pools/tables/queues must be reserved and charged once by physical allocation identity in the global byte ledger. The capacity proof is in [PHASE3_BOUNDED_PERMIT_AND_COMPLETION_RECORD_CAPACITY_PROOF.md](PHASE3_BOUNDED_PERMIT_AND_COMPLETION_RECORD_CAPACITY_PROOF.md).

The symbolic metadata-byte envelope is the checked sum of each admitted record capacity multiplied by its implementation-derived stride, alignment and allocator/bookkeeping allowance. No stride or byte total is assumed. If a record is embedded in a preallocated owner object or transferred in place, its storage is counted once; separate simultaneously live records are counted separately. Capacity slots and bytes are not double-charged, but both constraints must pass admission before work starts.

No metadata allocation may be deferred until after permit claim or worker dispatch. The byte reservation for record storage is itself part of coordinator initialization/admission; if that storage cannot be materialized within the admitted envelope, the associated operation is rejected before crossing its asynchronous boundary.


## 18. Capacity evidence and enforcement crosswalk — 2026-11-29

The [Capacity Evidence and Enforcement Matrix](PHASE3_CAPACITY_EVIDENCE_AND_ENFORCEMENT_MATRIX.md) connects each Standalone domain's byte and non-byte capacity terms to its evidence source and exact enforcement point.

The global byte ledger counts distinct physical allocation identities, including record-pool backing storage, staging, old/new generations and known workspace. Non-byte limits (queue slots, reader/lease records, pinned/writable pages, permit/attempt/completion slots, retirement credits and pool slots) remain separate dimensions. Shared immutable payload bytes are deduplicated by allocation identity; independent reader leases are not. Every domain's candidate/child work must fit the same root/global envelope before materialization or publication.

Q-T07 measurements remain separately authorized; Q-T16 opaque decoder-private workspace is not treated as zero; Q-T15 container/migration peak remains open; Q-T17 device/callback bounds remain dependent on selected API evidence. This crosswalk assigns no numeric budget and closes no gate.


## 19. Shutdown close-scope bytes and non-byte reservations — 2026-11-29

The [Close-Scope Capacity Inventory and Pre-Reservation Proof](PHASE3_CLOSE_SCOPE_CAPACITY_INVENTORY_AND_PRE_RESERVATION_PROOF.md) applies the global admission model to shutdown without creating a second budget.

- Physical bytes remain counted by distinct allocation identity plus committed-but-unmaterialized reservation bytes. Shared immutable assets are deduplicated; reader leases, queue slots, retirement tickets, completion records and quarantine identities remain separate non-byte dimensions.
- Save/Freeze/recording staging is covered by the already admitted root reservation where possible. Any shutdown-started staging or copy must reserve its peak envelope before the operation starts and, when selected as part of quit, before the ordinary-admission seal.
- Close-only job, completion, reader, quarantine and disposal capacities are incremental only when an existing root/registration/lease/publication record does not already cover the same identity.
- Moving growth remains old + new + workspace until old disposal. Q-T16 opaque decoder/library workspace is not treated as zero; no total process-memory bound is claimed.
- Saturation is rejected before materialization, reader exposure, callback activation, publication or disposal dispatch. No RT fallback allocation or post-hoc accounting is permitted.

RES-CLOSE-01…12 are planned only. No numeric byte budget or non-byte maximum is assigned; Q-T07/Q-T15/Q-T16 remain open.

## 20. Completion metadata coexistence and memory accounting — 2026-11-30

The [Completion Record Lifetime Coexistence and Shared-Pool Transfer Proof](PHASE3_COMPLETION_RECORD_LIFETIME_COEXISTENCE_AND_SHARED_POOL_TRANSFER_PROOF.md) separates slot-count reduction from byte-accounting reduction.

- A composite record's backing bytes are counted at their full bounded schema size, including all simultaneously live fields, alignment and generation metadata. Counting one slot does not imply counting only one logical obligation.
- Physical sample/recording/Freeze/render/queue allocations remain charged once by ResourceID/generation. Permit, attempt, result, replay, reader, callback, retirement and disposal metadata remain separate non-byte dimensions unless a proven slot mapping applies.
- A future in-place transfer does not remove the old/new metadata coexistence during Prepare/Validate. Source and destination slots remain charged until the serialized commit and old-role release predicates hold.
- Peak memory includes old + candidate + staging/workspace and all composite-record backing storage. Q-T16 opaque decoder workspace remains unknown rather than zero.
- No metadata-pool reduction is permitted from per-class maxima alone; the feasible simultaneous overlap set must be evaluated after exact composite/transfer proofs.

RES-COEX-01…18 are planned only. No numeric byte budget, record layout or process-memory claim is added; Q-T07/Q-T15/Q-T16 remain open.

## 21. Feasible-state global byte and non-byte peak vector — 2026-11-30

The [Feasible-State Capacity Enumeration and Global Reservation Vector Proof](PHASE3_FEASIBLE_STATE_CAPACITY_ENUMERATION_AND_GLOBAL_RESERVATION_VECTOR_PROOF.md) consolidates the memory and non-byte capacity envelope across the Standalone domains.

- Known bytes are the sum of distinct materialized ResourceID/allocation-generation extents, committed-but-unmaterialized reservations and separately allocated known workspace. A reservation-to-allocation transition preserves one charge; aliases do not duplicate immutable payload bytes.
- Moving growth remains old + new + separate workspace until old disposal. Record-pool backing bytes are included; slot counts remain a separate non-byte dimension.
- (B_{opaque}) for decoder/library-private workspace remains unknown under Q-T16 and is not zero. No complete process-memory bound is claimed.
- Pinned recording pages, writable-page headroom, reader/lease records, producer/callback/queue obligations, render-pool slots, permit/attempt/replay/completion records, retirement/disposal and lifecycle/quarantine remain independent dimensions.
- Required peak is evaluated over feasible simultaneous states, including Recording + Freeze + Save and the old/new generation overlaps. A combination is excluded only by an approved, pre-boundary enforced admission rule.
- The coordinator reserves the full incremental vector atomically; any unknown/unbounded or exhausted dimension rejects before materialization/reader exposure/activation/publication. Child work inherits its root reservation.

RES-GVEC-01…18 are planned fixtures only. Q-T07/Q-T15/Q-T16/Q-T17 and all numeric byte/non-byte maxima remain open; no benchmark, process-memory measurement or readiness gate closure is claimed.


## 22. Pre-boundary enforcement and reservation continuity — 2026-11-30

Normative crosswalk: [Pre-Boundary Enforcement Contract Audit](PHASE3_PRE_BOUNDARY_ENFORCEMENT_CONTRACT_AUDIT.md).

- Physical-byte reservation continuity begins before each project-owned allocation/chunk/growth and remains charged through active use, readers, retirement and non-RT disposal.
- Non-byte capacity continuity begins before the corresponding obligation: reader lease before exposure; queue/anchor before producer activation; worker/attempt/completion/replay before dispatch; command/publication/retirement before enqueue/swap; disposal result/persistent identity before disposal dispatch.
- Old + candidate + staging/workspace coexistence is included until the old storage is actually disposed. A moving growth path is not charged as only its final size.
- Fixed render/voice/grain pools are prepared and accounted by generation; render-time admission is a bounded local slot check, never a global-ledger operation or pool growth.
- Unknown decoder-private workspace remains unknown and blocks a complete process-memory-bound claim. The audit does not convert it to zero or select a fallback decoder.
- RES-PRE-01…14 are planned boundary oracles only; no allocation guard, process-memory measurement, benchmark or runtime test was performed.

No numeric budget or capacity is closed.

 
## 23. Failure-cut recovery occupancy and byte-provenance closure — 2026-11-30

The [Failure-Cut Evidence Provenance and Recovery-Capacity Matrix](PHASE3_FAILURE_CUT_EVIDENCE_PROVENANCE_AND_RECOVERY_CAPACITY_MATRIX.md) adds a cut-indexed view of the existing byte/non-byte envelope.

- Known byte occupancy includes distinct live ResourceID/allocation-generation extents, committed unmaterialized reservations, old + candidate + staging/workspace coexistence and bounded metadata backing allocations.
- Reservation-to-allocation transfer preserves one physical-byte charge. Retry, OutcomeUnknown, quarantine and ownership transfer do not double-charge the same ResourceID; distinct source/destination metadata slots coexist when lifetimes overlap.
- Recovery capacity is not an emergency heap. Incremental recovery, compensation, disposal, terminal-result or quarantine obligations must be covered by the original vector or a separately admitted operation before its side effect.
- Leases, callback/producer registrations, attempts, completion/replay records, retirement/disposal slots and manifest control remain independent non-byte dimensions.
- Decoder/library-private workspace remains unknown under Q-T16; no complete process-memory bound or Q-T07 measurement is claimed.

RES-FCE-01…16 are planned only. No benchmark, process-memory measurement or Phase 5 execution was performed.


## 24. Feasible-state × failure-cut memory occupancy — 2026-11-30

Companion: [Feasible-State × Failure-Cut Cross-Product Coverage Audit](PHASE3_FEASIBLE_STATE_FAILURE_CUT_CROSS_PRODUCT_COVERAGE_AUDIT.md).

- For each feasible-state/cut pair, physical memory is the identity union of distinct ResourceID/allocation-generation extents across active, candidate, staging, reserved, retiring, quarantined and persistent ownership.
- Shared immutable sample/Freeze payload bytes are counted once. Copy, conversion, serializer staging and moving-reallocation buffers are distinct allocations. Reserved-to-materialized transition preserves the same charge.
- The cross-product retains non-byte capacity independently: reader leases, pinned pages, writable pages, writer attempts/fences, callback anchors/in-flight callbacks, MIDI producer anchors/epochs, queue slots/backlog, worker attempts, terminal/reconciliation, retirement, disposal and manifest records.
- A byte-feasible state may still fail admission because a non-byte dimension is saturated. Whole-bundle rejection occurs before side effects; child work inherits root-covered headroom and extensions are separately admitted before the next allocation.
- Quarantine retains the affected allocation and its ownership/capacity; it is not free headroom. Persistent disposal identities survive root close and replay compaction until exact ownership transfer/reconciliation.
- Opaque decoder/private platform workspace remains unknown under Q-T16/Q-T03. No complete process-memory bound is claimed.

RES-FSC-01…18 are planned only. No numeric capacity, benchmark, process-memory measurement, Phase 5 execution or gate closure is claimed.


## 21. Canonical asynchronous-record dimensions — 2026-11-30

For control-memory accounting, `J_d` is preparation-job storage, `X_d` is executing-attempt storage, and `Cw_d` is the retained worker-completion destination. They are separate dimensions; a shared physical pool may back more than one only under an explicit coexistence/in-place-transfer proof. `B_opaque` for decoder/library-private workspace remains outside the project-owned `B_known` ledger and blocks a complete process-memory bound while Q-T16 is open.


## 22. Complete byte/non-byte vector and backing-storage reconciliation — 2026-11-30

Normative audit: [Global Vector Component Completeness and No-Double-Count Audit](PHASE3_GLOBAL_VECTOR_COMPONENT_COMPLETENESS_AND_NO_DOUBLE_COUNT_AUDIT.md).

- B_known includes distinct project-owned payload, reservation extents and separately allocated workspace, including the backing bytes of bounded records, queues, callback anchors, page metadata and shutdown manifests. Each backing allocation is charged once by ResourceID/allocation generation.
- B_opaque remains a separate Q-T16 decoder/library-private workspace evidence dimension. It is not a ResourceID charge and is never silently treated as zero; B_total remains unknown until a finite authoritative bound exists.
- Non-byte dimensions remain independent of backing bytes: A/U, S/P/J, N/L, PM/I/W/G, typed outcomes, execution/completion, retirement, status/lifecycle, page counts, producer/callback/queue, render, close-scope/quarantine and persistent obligations.
- Slot counts, lease counts, producer counts and page counts are not added to byte totals; their physical backing storage is. Aggregate maxima and logical Cap_* classes are derived/mapped, not additive pools.
- RES-GVEC-19…26 are planned completeness fixtures only. No measurement, benchmark, process-memory bound or Q-T07 closure is claimed.
