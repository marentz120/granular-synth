# Audio, I/O and Recording Specification

**Status:** Phase 2 product behavior specification; Standalone device/application architecture is refined by `PHASE3_STANDALONE_DEVICE_AND_APP_LIFECYCLE_AUDIT.md` and `PHASE3_STANDALONE_AUDIO_RATE_DECODE_AND_RESOURCE_ADMISSION_AUDIT.md`. Freeze semantics are approved by DEC-042. Plugin-specific work is deferred under DEC-043.
**Authority:** DEC-020 and DEC-040; R1_PRODUCT_SPECIFICATION.md §3; GS-SMG-001…021; GS-PLT-003/006; GS-NFR-001…013; GR_MEGA_FEATURE_MAP.md §1.2 and §9.

## 1. Product behavior and scope

- Standalone owns audio-device selection and device I/O.
- Plugin builds remain part of the approved product-format scope, but AU/VST3 implementation and host work are deferred until the Standalone readiness gate (DEC-043).
- Live input is available independently to each of the four layers in Standalone and plugin contexts (DEC-020).
- R1 supports recording each layer independently and recording the stereo master mix.
- Each layer has an independently switchable Freeze and there is a global Freeze control. Source Snapshot semantics are approved by DEC-042 and specified in `FREEZE_BEHAVIOR_SPECIFICATION.md`; this document records I/O integration, not an alternative Freeze model.
- Main stereo output and four stereo layer outputs are in the product requirements; exact host buses/device routing are Phase 3.
- Audio processing is real-time safe: no blocking I/O, heap allocation, locks, logging or unbounded waits in the audio callback.

## 2. Standalone device I/O

Product-level requirements:
- User can select input and output audio devices.
- User can configure available input/output channel mapping.
- Input and output device sample rates and buffer sizes are displayed.
- Device removal, sleep/wake or sample-rate change must not crash the application.
- On device loss, audio processing transitions to a safe stopped/silent state and informs the user; reconnect allows explicit recovery.
- The application must not silently switch to an unintended input device and record private/unwanted audio.

Exact device API, aggregate-device support, hot-swap behavior and macOS minimum version remain open. Standalone lifecycle states, generation-safe reconfiguration, device-loss behavior and recovery obligations are specified as proposals in `PHASE3_STANDALONE_DEVICE_AND_APP_LIFECYCLE_AUDIT.md`.

## 3. Live input routing and monitoring

- Live input can be assigned to each layer independently.
- Each layer has input level plus wet/dry controls for live-input processing (GS-SMG-012).
- Live input feeds the layer engine/FX path and also follows the parallel dry path summed before the master required by GS-ARC-007. Per-layer wet/dry controls and gain staging must preserve this approved routing.
- Input monitoring behavior must be explicit: monitor through the selected layer processing path; no hidden direct-monitor loopback is assumed.
- Input channel mapping supports mono and stereo sources where available.
- Mono live input is centered and available to both sides of stereo layer processing; explicit LL/RR duplication is not the default (DEC-040).
- Feedback prevention and gain staging must prevent accidental unbounded routing loops. Synth-to-record-buffer feedback remains L2 (GS-SMG-016).

## 4. Recording model

R1 recording:
- Per-layer recording.
- Stereo master-mix recording.
- One-shot recording and continuous loop recording.
- Recording buffers can be retained and exported as reusable samples.
- Granular and Sampler engines can play/process the layer buffer while recording (GS-SMG-009).
- Buffer sizing can be AUTO or fixed (seconds or bars) and can be initialized as mono/stereo (GS-SMG-011).
- Scrolling record is R1 (GS-SMG-010): playhead follows record head at an adjustable distance, with a defined buffer relationship. Exact latency range is not specified by the source.
- Record start modes represented in the benchmark: current position/resume, Wiper position, Start at zero, Off/protect. R1 UI and exact semantics must be validated before final acceptance.
- Input gain reference ±12 dB (REC-04).
- Recording must not cause unbounded memory growth; AUTO buffer has a finite safe cap established by Phase 3/5 profiling, not invented here.

Not R1 by current tiering:
- Input-threshold or transport-start arm/trigger (GS-SMG-013 L2).
- Clocked bar-length recording (GS-SMG-014 L2).
- Resampling instrument output to a new file (GS-SMG-015 L2).
- Synth-to-record-buffer feedback (GS-SMG-016 L2).

## 5. Record lifecycle

- User can initialize a recording buffer, arm/start, stop, and choose whether to keep/export or discard the capture.
- A kept capture becomes a sample asset available to the current layer and library.
- A discarded capture must not remain as a hidden dependency in a saved patch.
- A recording in progress must be represented distinctly from a committed sample asset.
- If a buffer is full or a resource limit is reached, recording stops safely, preserves valid captured audio, and informs the user.
- Save/export to WAV is R1 (GS-SMG-017).
- Per-layer recordings and stereo master recordings are distinct assets with their own identity and metadata.

## 6. Sample format and sample-rate behavior

- R1 input formats: WAV, AIFF and FLAC; mono or stereo; sample rates supported by the application/host are handled by the shared sample subsystem (GS-SMG-001).
- WAV save/export is supported.
- The proposed validation set is 44.1/48/88.2/96/176.4/192 kHz and 16–4096-frame capacities with variable actual callback sizes (GS-PLT-003); these are test targets, not a promise that every device supports every combination. The engine uses the actual negotiated device rate and prepared maximum.
- Musical behavior should remain consistent across sample rates (GS-NFR-010).
- No sample-rate conversion or decoding may occur on the audio callback.
- Q-T04 recommends preserving immutable source-rate assets with compensated playback increments; Q-T16 recommends AudioToolbox random-access decoding first. Both remain conditional on the Standalone fixture matrix. See `PHASE3_STANDALONE_AUDIO_RATE_DECODE_AND_RESOURCE_ADMISSION_AUDIT.md`.

## 7. Outputs and routing

- Product output model includes stereo master and four stereo layer outputs.
- In Standalone, user can route these outputs to available device channels where supported.
- In plugin builds, exact output bus exposure and host compatibility are Phase 3 decisions.
- Recording the stereo master mix captures the post-layer-mix stereo output at the defined master tap point, including the parallel dry live-input path required by GS-ARC-007; host/Standalone tap equivalence is a Phase 3 validation item.
- Per-layer capture records that layer's signal at a consistent documented tap point, independent of other layers' mix level unless the product spec explicitly says otherwise.
- No master-bus EQ/FX is R1; GS-FX-008 remains L3.

## 8. Freeze boundary

- R1 requires four independently switchable layer Freeze controls and one global Freeze control.
- Global Freeze applies to all four layers as a single user action.
- Controller reachability is mandatory under GS-MID-008.
- Freeze behavior is approved by DEC-042: Source Snapshot semantics; voices/notes/sequencer/MIDI/modulation/transport/FX continue; independent recording continues; thaw crossfades to the prior live/rolling source; global Freeze applies to all four layers; static library samples report already static; state persists under DEC-025. See `FREEZE_BEHAVIOR_SPECIFICATION.md`.

## 9. Real-time, overload and recovery

- No disk/file I/O, memory allocation, mutex locks, logging or blocking waits on the audio callback.
- Sample loading/decoding, recording-file writes and export are performed outside the real-time callback with bounded handoff.
- Parameter/sample changes must avoid clicks and zipper noise.
- Resource exhaustion must degrade deterministically and safely; no invented maximum voice/grain/record duration is specified here.
- Audio-device loss, missing input, malformed sample file, full recording buffer and unavailable output channel must each have an explicit safe state and user-visible status.
- Exact CPU, RAM, latency and maximum recording limits remain Phase 3/5 measurements.

## 10. Acceptance coverage

- Standalone device selection, channel mapping and device-loss recovery.
- Live input can be routed independently to each layer.
- Input level and wet/dry controls function per layer.
- Per-layer and global Source Snapshot Freeze controls exist and are controller-reachable; acceptance follows DEC-042 and AC-AUD-005/015…027. Mixed global-preparation failure policy remains the separate owner gate AC-AUD-028.
- Per-layer capture and stereo master capture work independently.
- One-shot, loop and scrolling recording work; AUTO/fixed buffer and mono/stereo initialization work.
- Recording can be played/processed while active and safely retained/exported/discarded.
- Buffer-full/resource-exhaustion behavior preserves valid audio and informs user.
- WAV/AIFF/FLAC load and WAV export are covered.
- Audio callback remains free of allocation, locks, I/O and blocking operations.
- No unbounded memory growth or host crash under malformed/missing input/device state.

## 11. Open items

- Q-P06 format-specific AU/VST3 live-input behavior and bus layout — deferred under DEC-043 until the Standalone readiness gate.
- Q-T04/Q-T16 sample-rate conversion and decoder choices — Phase 3.
- Q-T17 sample-rate/buffer support values and latency — proposed, require technical validation.
- DEC-025 unsaved recording persistence is required in the Standalone project/document; container encoding, size and durability policy remain Phase 3/5.
- Exact recording start modes and scrolling-record distance controls.
- Mono input behavior is set by DEC-040; exact channel mapping implementation remains Phase 3.
- Exact signal tap points for per-layer and master recording.
- Freeze semantics are approved by DEC-042; numeric resource limits, mixed global-preparation failure policy (AC-AUD-028) and implementation remain Phase 3/5.
- Numeric resource limits and overload thresholds — Phase 3/5.


## 12. Standalone technical clarification — algorithmic versus device latency

For R1 Granular and Sampler, zero added algorithmic latency means no intentional look-ahead or block-accumulation delay is introduced by the engine. It does not mean zero physical input/output latency: device, driver, safety offsets and hardware buffering remain. Report and measure these separately. The Standalone audio-rate audit defines the device-rate/buffer validation matrix and the required loopback evidence; no measured latency claim is currently available.
