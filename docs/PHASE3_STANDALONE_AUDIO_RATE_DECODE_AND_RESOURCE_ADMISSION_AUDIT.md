# Phase 3 Standalone Audio Rate, Decode and Resource Admission Audit

**Version:** 0.1 — DEC-043-aligned technical audit (2026-11-28)  
**Status:** Engineering recommendations and acceptance design; no DSP implementation, numeric grain cap, process-memory budget, supported-device promise or test pass is approved.  
**Scope:** macOS Standalone R1 only. AU/VST3 host and adapter validation is deferred until the owner-approved Standalone readiness gate.  
**Baselines:** DEC-017/018/020/025/028/040/042/043; GS-GRN-001…020; GS-SMP-001…004; GS-SMG-001…021; GS-ARC-006…008; GS-NFR-001…013; Q-T04/Q-T07/Q-T16/Q-T17; IF-01/03/05/06/07.

## 1. Executive findings

This audit converts the current proposals for sample-rate handling, file decoding, Standalone device rates/buffers and grain/memory admission into a coherent Standalone engineering contract.

Recommended direction:

1. Keep imported sample assets in their **native source sample rate** and immutable decoded representation. Use a rate-compensated playback phase increment against the **actual negotiated Standalone device/render rate**. Do not resample every imported asset on load by default.
2. Use **AudioToolbox Extended Audio File Services / Audio File Services as the primary macOS decoder path** for the R1 WAV, AIFF and FLAC import scope. Do not add a portable decoder dependency unless the required format/bit-depth fixture matrix demonstrates a real gap on the supported macOS target.
3. Retain 44.1, 48, 88.2, 96, 176.4 and 192 kHz as the proposed validation rate set and 16–4096 frames as the proposed buffer-capacity test envelope. Treat these as validation targets, not a promise that every physical device supports every rate or buffer size.
4. Treat **zero added algorithmic latency** (GS-NFR-004) separately from physical device/driver input-to-output latency. Granular and Sampler must not introduce a look-ahead or block accumulation delay; the selected audio device still has its own I/O and safety-buffer latency.
5. Use a deterministic, preallocated global grain-slot pool with per-layer admission accounting and a bounded, explicit overload policy. Keep the numeric global cap open until the M1 reference-machine stress matrix is authorized and measured.
6. Make every sample load, Freeze, recording, project restore and render scratch allocation participate in one checked reservation ledger. Reject an operation before disturbing the currently active asset/state when its peak coexistence cannot be admitted.

No benchmark, hardware test, DSP test, build or implementation was performed.

## 2. Q-T04 — source-rate preservation and playback-rate contract

### 2.1 Recommendation

Retain each imported sample's native sample rate and decoded frame sequence. Store the source rate as immutable asset metadata. The Standalone engine's render rate is the actual device rate accepted for the current audio-device generation.

For a source read position, the base source-frame increment per output frame is:

`baseIncrement = sourceSampleRate / renderSampleRate`

The final signed increment also includes the playback ratio from pitch, scan and direction:

`sourceIncrement = baseIncrement × playbackRatio`

Reverse playback changes the sign; it does not change the rate metadata. All ratios and phase accumulators must use sufficient precision to avoid drift and must be checked for finite/range-valid values before they reach the render path.

**Why this is preferred:** it avoids an extra full-size converted copy for every imported asset, preserves the source material, and avoids tying project assets to one device rate. It also makes the actual device/render rate explicit in the playback math.

### 2.2 Resampling boundaries

- **Import:** decode to the canonical runtime sample representation while preserving the source sample rate. No unconditional whole-file SRC.
- **Playback:** perform interpolation in the engine. The existing Granular cubic-Hermite candidate and Sampler polyphase/windowed-sinc candidate remain subject to Q-T14 quality/CPU validation. Large source-to-render ratios and high transposition require explicit aliasing tests; interpolation alone must not be assumed to provide adequate anti-aliasing.
- **Live input:** it already arrives at the negotiated device/render rate. Do not run a redundant SRC stage merely to normalize it to 48 kHz.
- **Recording:** record with the actual active render/device rate and persist that rate in the recording asset metadata.
- **Export:** render/export WAV at an explicit export rate. If it differs from the source/render rate, perform conversion off the audio callback and record the resulting rate in the exported asset metadata.
- **Device-rate change:** prepare a new render configuration generation off the callback. Recompute rate-dependent increments and DSP coefficients, then publish at a safe boundary. Do not mutate shared coefficients while the old generation is rendering.

### 2.3 Required invariants

- A one-second source region plays for one second at unity pitch/scan, regardless of source and device rates.
- Pitch and scan ratios remain independent of source-rate compensation.
- Loop, crop, reverse and fractional phase positions remain within validated source bounds.
- Changing the device rate does not change project sample data or silently rewrite source metadata.
- No file decode, SRC, file I/O or dynamic allocation occurs in the audio callback.
- The same project/parameter/seed rendered at the same declared render rate remains deterministic (GS-NFR-005).

### 2.4 Q-T04 disposition

**Recommend retaining candidate A** (native source-rate assets + compensated playback increment). Do not mark Q-T04 fully closed until the offline DSP acceptance matrix demonstrates duration, pitch, reverse, loop, aliasing and device-rate transition behavior for both Granular and Sampler.

## 3. Q-T16 — macOS audio decoding strategy

### 3.1 Recommendation

Use AudioToolbox as the primary native macOS decoding backend, initially through random-access file APIs / Extended Audio File Services. The project already targets macOS Standalone and requires WAV, AIFF and FLAC import with mono/stereo assets. Avoid adding libsndfile/dr_libs to the first implementation by default; introduce a fallback only if a required fixture is unsupported or inconsistent on the approved macOS target.

Apple's AudioToolbox documentation describes Extended Audio File Services as a unified interface for compressed and linear PCM file reads/writes, and its Audio File Types reference includes WAVE, AIFF and FLAC type identifiers. This is evidence that the platform exposes relevant format entry points, **not proof that every bit depth, variant, malformed-file case or OS release behaves identically**. The selected implementation must probe and test actual decoder behavior on the minimum supported macOS and both target CPU architectures.

Use random-access file services for imported sample assets. Do not infer FLAC support from the Audio File Stream Services list: Apple's documented stream-parser list names AIFF/AIFC/WAVE/CAF and several compressed formats but does not list FLAC. The R1 import path is file-backed random access, not network/streaming playback.

### 3.2 Canonical prepared-sample representation

The decoder produces a project-owned immutable asset with at least:

- stable asset identity and content hash;
- source URI/path and source format identifier;
- source sample rate;
- channel count and explicit channel layout (R1 mono or stereo);
- 64-bit frame count;
- canonical float32 sample payload and documented channel-plane layout;
- decode/validation result and source metadata needed for relink/export;
- optional analysis products held separately from the audio payload.

The decoder must not expose AudioToolbox types, file handles or mutable decoder buffers to the engine/DSP public API. Decoder output becomes immutable before publication through IF-05. Final destruction remains non-RT.

### 3.3 Decode acceptance matrix (planned)

| Dimension | Required cases |
|---|---|
| Containers | WAV/WAVE, AIFF, FLAC |
| Channels | Mono, stereo; reject or clearly report unsupported multichannel input rather than silently downmixing |
| PCM integer | 16-bit, 24-bit, 32-bit where the source/container and OS decoder support it |
| PCM float | 32-bit and 64-bit WAV/AIFF variants where supported |
| Rate metadata | 44.1/48/88.2/96/176.4/192 kHz source metadata; unusual/invalid rate rejected safely |
| File integrity | Truncated header, truncated data, corrupt chunk length, invalid frame count, empty file, unsupported codec, inconsistent metadata |
| Numeric data | NaN/Inf and invalid decoder output handled by an explicit validation policy; no silent memory corruption |
| Large files | 6-minute stereo 48 kHz float32 target; 64-bit frame/byte arithmetic; large-container boundary and export-size behavior |
| Runtime | Same fixtures on minimum supported macOS and Apple Silicon + Intel; decode cancellation and concurrent load replacement |

Do not claim all listed PCM variants are supported merely because they appear in the test matrix. The supported subset is the set that passes on the approved platform matrix.

### 3.4 Fallback trigger

A portable decoder is justified only if one or more **required** R1 fixtures cannot be decoded correctly by the native path on the approved target, or if platform parity testing exposes unacceptable OS-version variance. If triggered, compare licence, security maintenance, architecture support, malformed-file behavior, FLAC coverage and packaging cost before choosing a dependency. Optional formats do not justify adding a second decoder in R1.

## 4. Q-T17 — Standalone device sample rates and buffer sizes

### 4.1 Candidate validation matrix

Retain the following as the proposed engine/device validation set:

- Sample rates: 44.1, 48, 88.2, 96, 176.4 and 192 kHz.
- Nominal buffer capacities: 16, 32, 64, 128, 256, 512, 1024, 2048 and 4096 frames.
- Variable callback frame counts, including non-power-of-two and changing actual frame counts below the prepared maximum.
- Mono and stereo input, stereo master output and four stereo layer-stem render paths, subject to actual device channel availability.
- Device sample-rate, buffer-size and channel-layout changes while audio is running, including device disconnect, sleep/wake and reconnect.

These are target test points, not a promise that every physical device/driver exposes every combination. The application must query device capabilities, request a supported configuration, record the actual negotiated sample rate/channel layout/buffer capacity, and report unsupported selections without entering a partially configured state.

### 4.2 Prepared-capacity contract

Let `B` be the prepared maximum callback frame capacity and `N` the actual callback frame count. Require `0 <= N <= B` for every callback. Prepare all scratch and rate-dependent state off the audio thread. Never allocate, resize, free or wait in the callback. An over-capacity callback is a bounded configuration fault; do not write outside prepared storage.

The render configuration generation includes at least device identity, device generation, actual sample rate, prepared maximum frames, input/output channel layout and all rate-dependent prepared DSP state. A callback from an obsolete generation must not publish observations or mutate the active engine after reconfiguration.

### 4.3 Latency contract

- **Algorithmic latency:** Granular and Sampler add zero intentional look-ahead/block-accumulation latency in R1.
- **Device latency:** input/output hardware, driver, safety offsets and device buffering remain real and measurable; the product must not describe the complete physical round trip as zero latency.
- **Measurement:** record device-reported input/output latency and independently measure end-to-end loopback latency on reference hardware when authorized. Do not subtract or conflate these with engine algorithmic latency.
- **Spectral:** out of R1; Q-T10 remains deferred with the Spectral L3 engine.

### 4.4 Q-T17 disposition

Keep the proposed matrix as the Phase 5/7 validation target, but do not declare the device compatibility range complete until actual device enumeration and reconfiguration tests pass on the minimum Intel and Apple Silicon configurations. The Standalone app should use actual negotiated device values, not force a universal 48 kHz internal engine.

## 5. Q-T07 — deterministic global grain admission and overload

### 5.1 Bounded architecture recommendation

Use a preallocated, fixed-capacity global grain-slot pool for R1. Grain creation, scheduling and retirement must never allocate or free memory on the audio thread. The pool capacity is prepared outside the callback and remains fixed for a render generation.

Use per-layer accounting across the four independent layers, with deterministic arbitration for shared capacity. One layer must not be able to consume every slot in a way that makes the other three layers' behavior depend on callback timing or thread scheduling. A per-layer guaranteed floor plus a shared remainder is the preferred allocation shape to evaluate, but its numeric floor, global slot count and sharing policy remain open until measurement.

The R1 initial engine remains a single audio render thread (Q-T08). Do not add adaptive CPU-feedback scheduling or render workers as a substitute for a bounded deterministic budget. CPU load can be monitored for diagnostics, but the scheduler's acceptance behavior must not depend on nondeterministic instantaneous CPU feedback.

### 5.2 Worst-case demand is not yet bounded by a single number

The R1 requirement range permits up to 1,000 grains/second per voice and grain sizes up to 5,000 ms. Their simultaneous combination implies a theoretical demand of up to 5,000 overlapping grains per voice before multiplying by polyphony and four layers. The maximum active voice count, valid parameter-combination policy, per-layer concurrency and required overlap under transitions must be reconciled before a global slot count can be chosen.

Do not multiply by an invented voice cap or claim that the theoretical maximum must be admitted in full. Instead:
1. Identify the product-valid combinations of grain rate, grain duration, polyphony, four-layer activity and modulation.
2. Define the reference stress patches and a declared quality/overload policy.
3. Measure worst-case CPU and memory on the agreed reference machine.
4. Select a fixed global pool size with documented per-layer floors and deterministic sharing.
5. Verify overload behavior and click-free transitions at the exact pool boundary.

### 5.3 Deterministic overload contract

When a layer requests a grain and no admissible slot is available:
- do not allocate, block, spin, or silently exceed the pool;
- apply one explicitly selected, deterministic policy (for example, reject the new spawn or perform a defined bounded steal/crossfade);
- preserve stable tie-breaking based on engine state, not wall-clock scheduling;
- publish an overload counter/status to the UI through a bounded observation snapshot;
- keep other layers' guaranteed admission unaffected by a single layer's burst;
- ensure retired grain/sample/window references are reclaimed only off the audio thread.

The exact reject/steal policy is an architecture gate because GS-NFR-003 requires click-free behavior under grain stealing. It must be specified and tested before implementation; this audit does not silently choose a perceptually consequential policy.

### 5.4 Memory admission ledger

The ledger must separately account for:
- immutable decoded source payloads (deduplicated by shared asset identity);
- active and pending replacement generations;
- active voices/grains retaining old sample handles;
- Freeze snapshots and rolling-buffer retention leases;
- recording buffers and committed recording pages;
- project save/restore serialization staging and recovery copies;
- waveform/analysis payloads;
- global grain/voice pools and window tables;
- prepared render scratch and per-layer working planes;
- deferred-retirement backlog and bounded queue/fallback capacity.

Every reservation uses checked wide multiplication/addition and validates conversion to platform `size_t`. A failed reservation must preserve the current active sample/project. Do not evict active, voice-referenced, Freeze-retained or unsaved recording data. Shared immutable samples count once physically; copied Freeze/state payloads count as real additional memory.

### 5.5 Exact sample-memory arithmetic (not a budget)

For one six-minute stereo 48 kHz float32 source:

`360 s × 48,000 frames/s × 2 channels × 4 bytes = 138,240,000 bytes`

That is **138.24 MB decimal (about 131.84 MiB) per layer**. Four independent full-length source payloads are **552.96 MB decimal (about 527.34 MiB)** before Freeze copies, recordings, analysis, voices/grains, effects, scratch, allocator overhead or temporary replacement generations.

Four additional full-length copies would add another 552.96 MB decimal, taking just those eight audio payloads to about 1.03 GiB. This is a coexistence scenario, not a claim that four Freeze copies are always required or that 1.03 GiB is the full process peak. It demonstrates why a process-memory cap cannot be inferred from source payload size alone.

## 6. Cross-contract lifecycle sequence

1. User selects an asset; loader resolves path/hash and inspects file metadata off-thread.
2. Admission ledger reserves the estimated peak decode/preparation cost before large allocations.
3. AudioToolbox decodes into canonical immutable float32 data; actual byte/frame counts reconcile against the reservation.
4. Optional waveform/analysis jobs run separately and may be cancelled without blocking sample publication.
5. The new immutable sample is published through a bounded structural command with a generation token.
6. Audio activates it at a safe point; existing grains/voices retain their old sample generation until no longer referenced.
7. Old payload and its reservation retire on a non-RT owner thread after all readers release it.
8. A device-rate change creates a new prepared render generation and recomputes rate-dependent runtime values without rewriting sample assets.
9. Project save, Freeze or recording commit reserves its peak coexistence separately; failure preserves the last valid active state and reports a visible reason.

## 7. Standalone acceptance fixture design (not executed)

| ID | Fixture | Required observable |
|---|---|---|
| SA-AUD-01 | 44.1 kHz source at 48 kHz render, unity playback | One-second source plays in one second; pitch stable |
| SA-AUD-02 | 96/192 kHz source at 44.1 kHz render | Correct duration/pitch; bounded aliasing under declared playback modes |
| SA-AUD-03 | 44.1 kHz source at 96/192 kHz render | Correct duration/pitch; no phase drift |
| SA-AUD-04 | Reverse, scan and extreme pitch at mismatched rates | Correct sign/range, no out-of-bounds reads or discontinuity |
| SA-AUD-05 | Loop/crop boundary across source/render rate mismatch | Stable loop period and click-free boundary |
| SA-AUD-06 | Device sample-rate change while project is playing | New generation prepared/published safely; no stale callback mutates current state |
| SA-AUD-07 | Device buffer change with variable/non-power-of-two actual blocks | Every callback stays within prepared capacity; no RT resize |
| SA-AUD-08 | Unsupported device rate/channel request | Clear failure; no partially active device configuration |
| SA-AUD-09 | AudioToolbox WAV/AIFF/FLAC required-format matrix | Exact metadata/frame count and valid decoded PCM |
| SA-AUD-10 | Truncated/corrupt/unsupported audio files | Rejected without replacing active sample or crashing |
| SA-AUD-11 | FLAC fixture on minimum macOS, Intel and Apple Silicon | Actual decode parity; fallback decision based on evidence |
| SA-AUD-12 | 6-minute stereo 48 kHz float32 sample per layer | Exact expected decoded frame/byte count; progressive UI; memory ledger reconciliation |
| SA-AUD-13 | Four full-length sources plus concurrent replacement | Peak coexistence admitted or safely rejected; active generations preserved |
| SA-AUD-14 | Freeze/record/save while samples are retained by grains | Retention leases protect payload; no premature reuse/free |
| SA-AUD-15 | Physical input-to-output loopback latency on reference device | Report device/driver round-trip separately from engine algorithmic latency |
| SA-AUD-16 | Device negotiation with unsupported rate/channel/buffer combinations | Actual negotiated configuration is recorded; unsupported requests fail without partial activation |
| SA-GRN-01 | 1,000 grains/s × 5,000 ms single voice | Demand estimate matches 5,000 overlapping grains before polyphony |
| SA-GRN-02 | Four layers request maximum-valid stress simultaneously | Global pool remains bounded; per-layer fairness/floor verified |
| SA-GRN-03 | Global pool exactly full, then one additional spawn | Declared overload policy occurs deterministically |
| SA-GRN-04 | Repeat overload render with same seed/events | Same admitted/stolen/rejected grain sequence |
| SA-GRN-05 | Grain/window/sample generation replacement while grains are active | Old references remain valid and retire off RT |
| SA-GRN-06 | Repeated load/cancel/supersede under memory pressure | Reservation ledger balances; current active sample remains valid |
| SA-GRN-07 | Render callback allocation/lock/blocking instrumentation | No prohibited RT operation in tested paths |
| SA-GRN-08 | Retirement queue reaches configured bound | Bounded safe fallback or explicit non-RT rejection; no audio-thread wait/destruction |
| SA-GRN-09 | Same timestamped events rendered with different callback partitions | Deterministic grain admission/order independent of callback partition where contract requires it |
| SA-GRN-10 | One layer bursts while three layers sustain baseline demand | Per-layer admission floor remains available; shared-capacity arbitration is deterministic |

The table contains 26 planned fixtures in total (SA-AUD-01…16 and SA-GRN-01…10). All fixture IDs above are planning identifiers, not formal acceptance-criteria IDs or test results. Phase 5/7 execution remains gated by the roadmap and explicit owner authorization.

## 8. Decisions and gates after this audit

| Question | Recommended disposition | Remains open until |
|---|---|---|
| Q-T04 | Retain source-rate assets + compensated playback increment | Granular/Sampler DSP quality and rate-transition tests pass |
| Q-T16 | AudioToolbox native decode primary; no portable fallback by default | Required WAV/AIFF/FLAC fixture matrix passes on approved macOS/CPU matrix |
| Q-T17 | Keep 44.1–192 kHz / 16–4096 frames as validation targets | Standalone device capability and reconfiguration tests pass |
| Q-T07 | Fixed preallocated global grain pool; deterministic per-layer admission | Voice/polyphony demand is reconciled and authorized M1 stress/CPU/RAM evidence exists |
| GS-NFR-008 | Publish documented memory arithmetic and a complete peak ledger | Peak memory measured for four-layer, Freeze, record, save/restore and replacement workloads |

## 9. Sources and evidence boundaries

- Apple, [Extended Audio File Services](https://developer.apple.com/documentation/audiotoolbox/extended-audio-file-services): compressed and linear PCM file access, including read/write APIs.
- Apple, [Audio File Types](https://developer.apple.com/documentation/audiotoolbox/1576497-audio-file-types): public file type identifiers include WAVE, AIFF and FLAC.
- Apple, [Audio File Stream Services](https://developer.apple.com/documentation/audiotoolbox/audio-file-stream-services): documented streaming parser format list; FLAC is not listed there, which is why this design uses random-access file services and requires a FLAC fixture.
- Apple, [AVAudioFile](https://developer.apple.com/documentation/avfaudio/avaudiofile): sequential file read/write with PCM processing buffers and frame-position seeking.

These public API references establish available platform interfaces, not a tested claim that every required audio file variant works on every supported macOS version.

## 10. Explicit non-claims

This audit does not approve a numeric grain count, maximum voice count, RAM/process budget, exact SRC filter, interpolation change, file-format bit-depth promise, minimum device buffer, universal device-rate support, project container bytes, or framework. It does not authorize benchmarks, hardware tests, Phase 5 execution, production code or AU/VST3 work.

**Recommended disposition:** accept the logical Standalone contracts and fixture design as Phase 3 working recommendations; retain Q-T04/Q-T07/Q-T16/Q-T17 as conditional gates until the stated evidence exists.

## 11. Cross-domain admission boundary — 2026-11-29

The sample/render/grain reservations in this audit participate in the shared non-RT Resource Coordinator defined in [PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md](PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md).

- Decode/replacement, device/render-generation, fixed grain/voice-pool and scratch requests are admitted against the same aggregate ledger as MIDI queues, recording retention, Freeze and state-I/O staging.
- The coordinator reserves the whole request bundle before large allocations. It does not permit an independent sample or render budget to spend headroom already reserved by another domain.
- Prepared actual payload sizes reconcile against the reservation before publication. An oversized candidate is rejected; the active sample/render generation remains valid.
- New render generations are fully prepared off callback. The old generation and its memory remain charged until device callbacks/readers are quiescent and non-RT retirement completes.
- No callback performs ledger access, allocation, resize, free or admission wait.

The coordinator adds no numeric grain/voice cap, device matrix, sample limit or process-memory budget. Q-T07/Q-T17 remain evidence gates; no benchmark or hardware test was performed.

## 12. Render/device participation in the admission concurrency envelope — 2026-11-29

See [PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md](PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md).

- Device/render reconfiguration is admitted as a complete root generation. The active generation remains authoritative while candidate buffers/scratch are prepared; old callback readers keep the retiring generation charged until quiescence.
- The four-layer global grain pool remains one bounded pool with per-layer admission/fairness requirements. Four layers do not determine voice/grain slots, and the theoretical 5,000-overlapping-grains-per-voice case does not establish a product-valid polyphony maximum.
- Q-T08's initial single-render-thread planning boundary does not prove platform callback serialization or a maximum number of in-flight callbacks.
- Q-T07 voice/grain maxima, device callback overlap, candidate reconfiguration count and render-generation displacement count remain OPEN. No benchmark or hardware test is authorized or performed.


## 13. Decoder materialization and workspace admission — 2026-11-29

Q-T16's AudioToolbox recommendation is subject to the [Reservation-Enforced Materialization Audit](PHASE3_RESERVATION_ENFORCED_MATERIALIZATION_AUDIT.md).

- The project-owned canonical float32 output, conversion buffers, validation metadata and any copied staging must be covered by permits before allocation.
- File metadata and checked output-size arithmetic are preflighted off-thread. Variable output must use a bounded output ceiling or chunked materialization with a permit before each chunk.
- The reservation includes known alignment, guard and decoder/convert workspace. The audit does not assume that AudioToolbox's private internal allocations are zero or fully visible to the project.
- If a required decoder path cannot provide a reliable output bound and its internal workspace remains unknown, Q-T16 and any complete process-memory-bound claim remain open. This does not by itself authorize a fallback decoder.
- A permit/extension failure aborts the candidate off RT; the previous active sample remains valid. A backend that has already exceeded its admitted envelope is recorded as a contract violation, never published.
- RES-MAT-01…06 cover sample/decode materialization. RES-MAT-07 covers bounded state-chunk expansion; RES-MAT-08 covers callback allocation guards.

No decoder prototype, benchmark, hardware test or Phase 5 execution was performed. The approved six-minute source target in DEC-028 is unchanged; no total process-memory budget is inferred from raw sample arithmetic.

## 14. Operation-indexed render, decode and recording recovery vectors — 2026-11-30

Normative companion: [Per-Operation Failure-Cut Reachability and Incremental Recovery-Vector Audit](PHASE3_PER_OPERATION_FAILURE_CUT_REACHABILITY_AND_INCREMENTAL_RECOVERY_VECTOR_AUDIT.md).

- Restore/decode admission covers old runtime plus candidate and known conversion/migration staging; opaque decoder-private workspace remains Q-T16 unknown, not zero.
- Device/render reconfiguration retains old and candidate render generations, callback anchors, consumers, readers and retirement records through the exact independent fences.
- Recording finalization keeps writer attempt/fence, committed watermark, page publication, pinned-page and writable-page capacity, reader leases and disposal records distinct.
- Physical allocations are identity-deduplicated; non-byte leases, attempts, terminal destinations and retirement records are not collapsed into a byte estimate.
- RES-OPFC-01/02/05…07/10/11/17/18 are planned only. Q-T07/Q-T16/Q-T17 and all finite concurrency/capacity evidence remain OPEN.

No grain/voice limit, decoder, process-memory budget, benchmark or hardware test is selected or performed.
