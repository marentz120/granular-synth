# R1 Acceptance Criteria — Product-level coverage complete; execution pending

**Status:** Product-level acceptance criteria are documented for all 124 R1 requirements (121 direct AC-table rows + three cross-domain release-gate-only NFRs). This closes documentation link coverage only; test harness, numeric thresholds, implementation fixtures and execution remain Phase 3/5/7 work.
**Authority:** GRANULAR_SYNTH_REQUIREMENTS.md, R1_PRODUCT_SPECIFICATION.md, domain specifications in this branch.
**Important:** A criterion for a proposed feature does not make that feature approved R1 scope.

## 1. Modulation

| Test ID | Requirement | Pass condition | Trace |
|---|---|---|---|
| AC-MOD-001 | Four LFOs per layer | Each of four layers exposes four independently configurable LFOs; changing one layer does not alter another | GS-MOD-001 |
| AC-MOD-002 | LFO functions | Supported rate modes, waveforms, phase, amplitude quantization, polarity and key-sync modes produce defined repeatable output; Poly/Mono is selectable per LFO and defaults to Mono | GS-MOD-001, GS-MOD-002; DEC-024 |
| AC-MOD-003 | Matrix capacity | At least 50 rows can be created, enabled/disabled, edited, copied, pasted and deleted | GS-MOD-003, GS-MOD-007 |
| AC-MOD-004 | Source/destination coverage | All specified R1 sources and eligible continuous R1 destinations can be selected; unsupported structural parameters cannot | GS-MOD-004, GS-MOD-005 |
| AC-MOD-005 | Quick assignment | User can assign a destination using the documented quick-assignment gesture | GS-MOD-006 |
| AC-MOD-006 | Macro behavior | Exactly ten R1 macros per patch support multiple destinations, ranges, curve and invert; macro values can be modulated | GS-MOD-008; DEC-036 |
| AC-MOD-007 | Modulation display | Controls show summed modulation and recent-destination monitor reflects active destinations | GS-MOD-009 |
| AC-MOD-008 | Random determinism | Random 1–4 are independent per note/layer and reproducible under fixed test seeds | GS-MOD-004 |
| AC-MOD-009 | Envelope follower | Follower responds to selected input/layer source and attack/release/gain settings | GS-MOD-004 |
| AC-MOD-010 | XY pad | X and Y operate as independent normalized 0.0–1.0 sources; new patch defaults to (0.5, 0.5) and saved patch recalls its stored position | GS-MOD-004; DEC-032 |

## 2. Effects

| Test ID | Requirement | Pass condition | Trace |
|---|---|---|---|
| AC-FX-001 | Four-slot chain | Every layer has four independent serial slots | GS-FX-001 |
| AC-FX-002 | Reorder | Reordering moves the complete effect state and does not reset parameters | GS-FX-001 |
| AC-FX-003 | Slot mix and sends | Each slot's dry/wet and layer synth/audio-input sends operate independently | GS-FX-001 |
| AC-FX-004 | Effect inventory | Delay, Ping-pong Delay, Reverb, Chorus, EQ3, Saturator and Compressor are available and produce their documented behavior | GS-FX-002; DEC-023 |
| AC-FX-005 | Modulation/automation | Every eligible continuous parameter responds to modulation and automation within its legal range | GS-FX-004 |
| AC-FX-006 | Tail behavior | Preset switch follows selected Linger or Cut mode | GS-FX-006 |
| AC-FX-007 | Safe transitions | Bypass, replacement and preset recall do not crash or produce uncontrolled discontinuities | GS-FX-006; GS-NFR-003 |

## 3. Sampler

| Test ID | Requirement | Pass condition | Trace |
|---|---|---|---|
| AC-SMP-001 | Engine selection | Each layer can independently select Sampler | DEC-017/018; GS-ARC-005 |
| AC-SMP-002 | Pitch/playback | Pitch changes playback speed and duration as specified; no time-stretch is implied | GS-SMP-001 |
| AC-SMP-003 | Playback modes | One-shot, loop and ping-pong respect valid playback/loop boundaries | GS-SMP-002 |
| AC-SMP-004 | Scan and spray | Scan, spray, pan spray and direction affect new note starts/playback as specified | GS-SMP-001 |
| AC-SMP-005 | Interpolation | High-quality interpolation option operates without out-of-bounds reads or unstable output | GS-SMP-003 |
| AC-SMP-006 | Env pile-up | Toggle changes same-note retrigger behavior as documented; Sampler default is OFF | GS-SMP-004; DEC-037 |
| AC-SMP-007 | Loop release | ON continues looping through voice release; OFF exits at the next valid loop boundary and continues toward Stop | GS-SMP-002; DEC-030 |
| AC-SMP-008 | Missing source | Empty/missing sample produces safe silence/status and never crashes | GS-NFR-012 |

## 4. Presets, projects and library

| Test ID | Requirement | Pass condition | Trace |
|---|---|---|---|
| AC-PRS-001 | Browser | User can browse by bank, tag, search and favourite state | GS-PRS-002 |
| AC-PRS-002 | Data boundaries | Patch, Multi, Pattern, Performance Set, Template and Project save/recall preserve their respective state | GS-PRS-001, GS-PRS-003 |
| AC-PRS-003 | Pattern independence | Recalling a Preset does not replace the active Pattern | R1_PRODUCT_SPECIFICATION.md §4.4 |
| AC-PRS-004 | Template application | Applying a sample-free template does not overwrite sample-specific state unless explicitly requested | GS-PRS-003 |
| AC-PRS-005 | Portable assets | Collect/export includes all referenced samples; relative paths and hashes resolve correctly | GS-PRS-005 |
| AC-PRS-006 | Relink | Missing or changed samples are detected and can be relinked; filename alone does not silently substitute content | GS-PRS-005 |
| AC-PRS-007 | Plugin state | DAW state restores full patch state and recorded unsaved buffers under the approved persistence policy | GS-PRS-006; Q-P08 |
| AC-PRS-008 | Version migration | Supported older preset schema migrates without unintended parameter/sound change | GS-PRS-004 |
| AC-PRS-009 | Undo/copy | Undo/Redo and copy/paste preserve complete relevant state | GS-PRS-007, GS-PRS-008 |
| AC-PRS-010 | Corrupt data | Corrupt preset or missing asset never crashes host and produces actionable status | GS-NFR-012 |

## 5. MIDI

| Test ID | Requirement | Pass condition | Trace |
|---|---|---|---|
| AC-MID-001 | Layer channels | Four layers independently receive on configured MIDI channels; if multiple layers share a channel, all matching layers receive the event | GS-MID-001; DEC-034 |
| AC-MID-002 | MPE | Per-note pitch (48-semitone range), pressure and timbre remain associated with the correct note/voice | GS-MID-002; DEC-038 |
| AC-MID-003 | High-resolution control | 14-bit CC/NRPN input updates mapped parameter correctly; malformed/incomplete messages are ignored safely | GS-MID-003 |
| AC-MID-004 | Soft takeover | Mapped control does not jump before physical value crosses/picks up current software value | GS-MID-003 |
| AC-MID-005 | Program Change | Program Change recalls the explicitly assigned item in the active performance bank; unmapped values are ignored | GS-MID-005; DEC-033 |
| AC-MID-006 | Channel-mode | All Notes Off, All Sound Off and Reset Controllers have distinct documented effects | GS-MID-006 |
| AC-MID-007 | MIDI Clock | Start resets, Continue resumes and Stop halts; loss of pulses for two expected beat intervals stops clock-dependent progression at the current position; SPP is ignored in R1 | GS-MID-007; GS-SEQ-005; DEC-039 |
| AC-MID-008 | Controller-only | Every essential live operation in LIVE_PERFORMANCE_SPECIFICATION.md §1 is reachable without keyboard/mouse | GS-MID-008 |
| AC-MID-009 | Feedback exclusion | R1 acceptance does not require MIDI feedback or named-controller templates | DEC-021 |

## 6. Audio, I/O and recording

| Test ID | Requirement | Pass condition | Trace |
|---|---|---|---|
| AC-AUD-001 | Device setup | Standalone can select input/output devices and map available channels | GS-PLT-001; audio spec §2 |
| AC-AUD-002 | Device loss | Device removal/change leads to safe silent/stopped state, user notification and recoverable reconnect | audio spec §2 |
| AC-AUD-003 | Layer input | Live input can be assigned independently to each of four layers | DEC-020; GS-SMG-012 |
| AC-AUD-004 | Input controls | Each layer's input level and wet/dry controls operate independently | GS-SMG-012 |
| AC-AUD-005 | Freeze controls | Per-layer and global Source Snapshot Freeze controls exist and are controller-reachable; global action targets all four layers at one logical boundary | GS-SMG-021; DEC-042 |
| AC-AUD-015 | Freeze capture | Freeze captures a stable copy of the current valid source region, respecting active sample/crop/loop bounds; rolling buffers use only committed valid frames | DEC-042 |
| AC-AUD-016 | Frozen playback | Existing grains/voices continue; new MIDI notes and sequencer events use the frozen snapshot | DEC-042 |
| AC-AUD-017 | Engine continuity | Transport, envelopes, LFOs, modulation, MIDI and sequencer continue normally while frozen | DEC-042 |
| AC-AUD-018 | FX continuity | Layer effects and effect tails continue processing while frozen | DEC-042 |
| AC-AUD-019 | Recording independence | Independent recording continues at its defined tap; Freeze does not implicitly start/stop recording and does not create a read/write race | DEC-042 |
| AC-AUD-020 | Thaw | Thaw restores the prior live/rolling source using a click-safe crossfade | DEC-042 |
| AC-AUD-021 | Global Freeze | All four layers transition at the same logical boundary; partial failure is reported accurately and never presented as full success | DEC-042 |
| AC-AUD-022 | Static sample | An already immutable library sample reports “already static” or disables redundant Freeze capture without allocating a duplicate full copy | DEC-042 |
| AC-AUD-023 | Failure handling | Missing/disconnected source or memory exhaustion leaves the prior valid source intact, reports failure and remains recoverable | DEC-042 |
| AC-AUD-024 | Persistence | Freeze state and frozen snapshot restore with plugin state; snapshot audio is embedded under DEC-025 policy | DEC-025; DEC-042 |
| AC-AUD-025 | Panic behavior | All Sound Off silences voices/effect tails but does not silently thaw the frozen source | DEC-042 |
| AC-AUD-026 | RT safety | Freeze/thaw audio-thread transition performs no allocation, blocking, file I/O or unbounded work; snapshot preparation and retirement occur off-thread | DEC-042; GS-NFR-001 |
| AC-AUD-027 | Rolling-source retention | During ongoing recording and forced ring-wrap pressure, Freeze copies exactly the committed source region under a retention lease; the recorder continues in a separate writable region; if retention cannot be reserved, Freeze fails before source switch and preserves valid source/capture without a data race | DEC-042; GS-NFR-001, GS-NFR-008 |
| AC-AUD-028 | Global Freeze transaction | **Proposed pending owner review:** with mixed per-layer preparation success/failure, all ready layers switch at the same logical boundary, failed layers remain unchanged, transaction publication failure changes none, and per-layer/partial status is accurate; confirm successful-subset behavior versus all-or-nothing before implementation | DEC-042 |
| AC-AUD-006 | Layer recording | Each layer can be recorded independently and saved/exported as reusable audio | GS-SMG-020 |
| AC-AUD-007 | Master recording | Stereo master mix can be recorded and exported | GS-SMG-020 |
| AC-AUD-008 | Record modes | One-shot, loop, scrolling record, AUTO/fixed buffer and mono/stereo initialization operate as specified | GS-SMG-008, GS-SMG-009, GS-SMG-010, GS-SMG-011 |
| AC-AUD-009 | Monitor while recording | Granular and Sampler can play/process the recording buffer while capture continues | GS-SMG-009 |
| AC-AUD-010 | Keep/discard/export | User can retain, discard and export valid recorded audio; discarded buffers do not remain hidden dependencies | GS-SMG-017, GS-SMG-020 |
| AC-AUD-011 | Resource exhaustion | Full buffer/resource exhaustion stops safely, preserves valid capture and informs user | GS-NFR-008 |
| AC-AUD-012 | File formats | WAV, AIFF and FLAC load; WAV export is valid | GS-SMG-001, GS-SMG-017 |
| AC-AUD-013 | RT safety | Audio callback performs no allocation, lock, file/network I/O, logging or blocking wait | GS-NFR-001 |
| AC-AUD-014 | Sample-rate behavior | Musical behavior remains consistent across the sample-rate matrix validated and approved in Phase 3/5 | GS-NFR-010; Q-T17 |

## 7. Cross-domain release gates

- Host-visible parameter IDs must be stable once publicly released (GS-NFR-006); parameter exposure and ID scheme are Phase 3 decisions.
- Plugin/Standalone shared DSP/state behavior must be consistent for identical input/state (GS-PLT-004).
- No audio-thread allocation, lock, I/O or unbounded wait (GS-NFR-001).
- No clicks from parameter changes, sample swaps, preset changes, voice/grain stealing and window changes (GS-NFR-003).
- No-dropout reference load and exact CPU/RAM/latency thresholds are defined only after Phase 3 profiling and Phase 5 test planning (GS-NFR-002/008).
- AU validation and pluginval/host compatibility tests follow GS-NFR-007 and Q-P09.

## 8. Phase 5 items still required

- Reference machine and exact OS/host versions.
- Numeric CPU, RAM, latency and load-time thresholds.
- Test fixture samples, deterministic seeds and golden reference renders.
- Stress profiles for four layers, voice/grain load, FX chains, recording and modulation.
- Host-specific plugin state and live-input test matrix.
- Freeze semantic tests follow the approved contract in `FREEZE_BEHAVIOR_SPECIFICATION.md` v1.0 (DEC-042), including rolling-ring wrap/retention and global transaction failure injection; numeric snapshot/resource thresholds remain Phase 5 validation.


## 9. R1 acceptance coverage completion — previously unlinked requirements

This section adds one product-level acceptance criterion for every R1 requirement that lacked an explicit AC-table row in the 2026-11-28 traceability reconciliation. It closes the **document-link coverage gap** only. These criteria are not implementation tests, test executions or pass evidence. Where a requirement depends on an unresolved technical decision, the criterion is conditional on that decision being approved; no missing numeric threshold is invented.

### 9.1 Platform and architecture

| Test ID | Requirement | Pass condition | Trace |
|---|---|---|---|
| AC-PLT-002 | Universal 2 delivery | Release artifacts contain native arm64 and x86_64 slices for the approved macOS deployment target; architecture and minimum-OS metadata are verified from the built artifact | GS-PLT-002; Q-T03 |
| AC-PLT-003 | Audio-rate and block support | On each declared supported target, the engine accepts the approved sample-rate and buffer-capacity matrix, handles actual variable callback frame counts within prepared capacity, and never assumes a fixed block size; unsupported device combinations are reported rather than promised | GS-PLT-003; Q-T17 |
| AC-ARC-001 | Four independent layers | Four layers retain independent patch/sample, voice, modulation, FX and MIDI-channel state; editing or replacing one layer does not mutate another except through explicitly global operations | GS-ARC-001; DEC-017 |
| AC-ARC-002 | Per-layer polyphony | Each layer accepts its configured integer polyphony from 1 through 20; voice allocation remains within that layer's configured limit and reports/reclaims voices according to the approved stealing policy | GS-ARC-002 |
| AC-ARC-003 | Per-voice grain capacity | A voice can schedule up to 128 simultaneous grains when the approved global resource admission policy permits; pool exhaustion follows the deterministic overload contract and never allocates unboundedly | GS-ARC-003/004; Q-T07 |
| AC-ARC-004 | Global grain budget | A configured global budget is shared across all four layers; over-budget demand follows the approved deterministic admission/steal/reject policy and transitions without clicks or nondeterministic layer starvation | GS-ARC-004; Q-T07 |
| AC-ARC-006 | Multi-output routing | Standalone exposes stereo master plus four stereo layer output routes where the selected device provides channels; unavailable channels are reported and never silently mapped to an unintended destination | GS-ARC-006 |
| AC-ARC-007 | Signal-flow and routing | Rendered signal follows the approved per-voice engine/sub-oscillator → LPF → HPF path, per-layer four-slot FX → M/S → patch volume → layer mix path, and the parallel dry live-input path summed before master; recording taps are separately verified against the documented tap contract | GS-ARC-007; GS-SMG-012; DEC-040 |
| AC-ARC-008 | Default headroom | With four layers at default patch settings and the approved dense-load reference stimulus, the combined output does not clip; the gain/normalization policy is deterministic and does not rely on an unapproved master limiter | GS-ARC-008 |

### 9.2 Granular engine

| Test ID | Requirement | Pass condition | Trace |
|---|---|---|---|
| AC-GRN-001 | Grain rate | Each voice accepts the specified 0.1–1000 grains/s range; measured spawn cadence follows the selected rate within the approved timing tolerance and remains deterministic for a fixed seed | GS-GRN-001 |
| AC-GRN-002 | Grain size | Grain duration accepts 0.1–5000 ms and each new grain uses the active size value according to the documented update/snapshot rule | GS-GRN-002; DEC-035 |
| AC-GRN-003 | Density display | Displayed density equals grain rate × grain size using the documented unit conversion; display updates when either source value changes and does not become an independently editable value | GS-GRN-003 |
| AC-GRN-004 | Position precision | Position control preserves at least 14-bit effective resolution across the valid source region; internal representation and conversion do not introduce discontinuities beyond the approved precision tolerance | GS-GRN-004 |
| AC-GRN-005 | Spray polarity | Spray spans the documented source region and each of bipolar, positive-unipolar and negative-unipolar modes applies its documented distribution without out-of-range reads | GS-GRN-005 |
| AC-GRN-006 | Pan and pan spray | Pan, pan-spray amount and at least uniform and centre-weighted distributions produce the specified stereo placement and remain within valid output bounds | GS-GRN-006 |
| AC-GRN-007 | Mid-side width | Width is independently adjustable per layer; changing one layer's width does not affect another and the documented M/S conversion preserves stable output at its neutral setting | GS-GRN-007 |
| AC-GRN-008 | Direction probability | Probability endpoints produce all-reverse and all-forward behavior; the midpoint produces the documented balanced direction distribution under deterministic seeded tests | GS-GRN-008 |
| AC-GRN-009 | Scan range and modes | Scan supports −2×…+2×, fine and ±0.25 snap modes; stop/loop flags are respected at forward/reverse boundaries and no invalid sample access occurs | GS-GRN-009 |
| AC-GRN-010 | Pitch and pitch spray | Coarse pitch spans ±1 octave, fine pitch spans ±1 semitone, pitch spray polarity is applied as specified, and semitone/chord snapping resolves to valid targets | GS-GRN-010 |
| AC-GRN-011 | Ratio modes | Free, DensitySize, DensityRate, ScanRate, ScanOverlap and TimeStretch each follow their documented equations; scan=0 behavior is defined and produces no divide-by-zero, NaN or stale invalid rate | GS-GRN-011 |
| AC-GRN-012 | Window families | PowAR and Raised Cosine families expose their required sides/tilt/curve/AM controls; each selected shape is valid, bounded and stable for the lifetime of grains that reference it | GS-GRN-012 |
| AC-GRN-013 | Window transition safety | Changing or rapidly modulating the window never retroactively changes the window snapshot of already-playing grains in a way that creates a discontinuity; transition behavior is click-safe | GS-GRN-013; GS-NFR-003 |
| AC-GRN-014 | Grain triggers and clock sync | Off/On/Legato trigger modes, straight/triplet/dotted divisions from 1/64 through 64/1, and voice clock sync follow the documented transport and note lifecycle | GS-GRN-014 |
| AC-GRN-015 | Spawn modes | Gradual, Direct, Direct reset and Recycle each produce their documented scheduler behavior under note retrigger and dense-load conditions | GS-GRN-015 |
| AC-GRN-016 | Local pitch | With Local Pitch ON, existing grains retain their birth pitch after subsequent note/pitch changes; with it OFF, behavior follows the documented live-pitch rule | GS-GRN-016 |
| AC-GRN-017 | Grain stealing threshold | Threshold OFF disables threshold-driven stealing; enabled values apply the approved threshold policy and steal transitions remain click-free and bounded | GS-GRN-017 |
| AC-GRN-018 | Grain-count normalization | ON applies the approved normalization law and OFF bypasses it; switching modes does not create an uncontrolled gain discontinuity | GS-GRN-018 |
| AC-GRN-019 | Sub-sample onset | Scheduled grain onset is placed at the requested sample offset within a render block; block partitioning does not shift event timing beyond the approved tolerance | GS-GRN-019 |
| AC-GRN-020 | Interpolation quality | Linear and at least cubic-Hermite-quality modes are selectable per layer; both remain bounded at full approved polyphony and produce no invalid reads; reference-machine CPU feasibility is separately measured | GS-GRN-020; Q-T14 |

### 9.3 Chord, arpeggiator and scale

| Test ID | Requirement | Pass condition | Trace |
|---|---|---|---|
| AC-CHD-001 | Chord slots | Chord mode is available in both R1 engines with 12 slots, fine-tune data and duplicate notes allowed; the lowest chord note follows the played-note rule | GS-CHD-001 |
| AC-CHD-002 | Engine-specific chord distribution | Granular distributes chord notes across grains at constant level; Sampler stacks chord voices according to the documented voice behavior | GS-CHD-002 |
| AC-CHD-003 | Arpeggiator modes | All ten specified arp modes produce the documented note ordering; random mode is seedable and repeatable in deterministic tests | GS-CHD-003 |
| AC-CHD-004 | Chord recording | Played notes can be captured into chord state; note order, duplicates and capture boundaries follow the approved chord-recording behavior | GS-CHD-004 |
| AC-CHD-005 | Scale quantization | Preset and user scales quantize pitch in per-voice and per-grain modes; sub-oscillator quantization follows the selected scale and root without affecting unrelated layers | GS-CHD-005 |

### 9.4 Voice, envelopes, filters and sub-oscillator

| Test ID | Requirement | Pass condition | Trace |
|---|---|---|---|
| AC-VOI-001 | Voice stealing | When polyphony is exceeded, released voices are preferred, then non-sustained and oldest voices according to the approved ordering; a fast fade prevents abrupt discontinuity | GS-VOI-001; GS-NFR-003 |
| AC-VOI-002 | Sustain/hold | CC64 sustain holds and releases the correct notes; pedal transitions and channel isolation do not leave stuck voices | GS-VOI-002 |
| AC-VOI-003 | Glide | Glide supports 0–2000 ms and Always mode; transitions between legato/non-legato notes follow the documented mode without pitch discontinuity beyond approved tolerance | GS-VOI-003 |
| AC-VOI-004 | Velocity response | Velocity sensitivity spans 0–100%; each supported velocity curve maps input velocity deterministically to the documented response | GS-VOI-004 |
| AC-VOI-005 | Pitch bend and transpose | Pitch bend spans 0–48 semitones; semitone and cent transpose compose according to the documented pitch model and do not leak across unrelated voices | GS-VOI-005; DEC-038 |
| AC-VOI-006 | Four envelopes | Pitch, filter, amp and aux ADSR envelopes expose 0.1 ms–45 s stages, per-stage curves, bipolar amount and invert; each envelope affects only its documented destination | GS-VOI-006 |
| AC-VOI-008 | Filter topology and controls | Per-voice LPF/HPF support 0–20 kHz, resonance, 6/12/18/24 dB/oct slopes, LP/LP+HP/HP routing and bypass; invalid cutoff values are clamped/handled according to the approved Nyquist policy | GS-VOI-008 |
| AC-VOI-009 | Filter key tracking | Key tracking follows note pitch using the approved tracking amount and does not alter unrelated voices or layers | GS-VOI-009 |
| AC-VOI-010 | Sub-oscillator | Per-voice sub-oscillator supports −1/−2 octave, level, poly balance and optional scale quantization; disable/zero-level state does not add unintended output | GS-VOI-010 |

### 9.5 Sample management and recording

| Test ID | Requirement | Pass condition | Trace |
|---|---|---|---|
| AC-SMG-002 | Sample import workflows | WAV/AIFF/FLAC assets can be imported by drag-and-drop from Finder and the supported DAW handoff path; in-app browser can audition a candidate without replacing the active sample | GS-SMG-002 |
| AC-SMG-003 | Non-blocking sample load | While a replacement sample is being inspected/decoded/prepared, the prior immutable sample continues to render; publication occurs only when the replacement is ready and never blocks the audio callback | GS-SMG-003; GS-NFR-001 |
| AC-SMG-004 | Normalize on import | Normalize is optional; OFF preserves source amplitude, ON applies the documented normalization target, and the source asset is not destructively modified | GS-SMG-004 |
| AC-SMG-005 | Waveform/editor display | Waveform supports zoom/scroll and displays voice/grain positions, flags and record head; spectrogram capability is explicitly deferred from R1 and is not a release pass condition | GS-SMG-005 |
| AC-SMG-006 | Sample flags and scan modes | Start/stop/loop-start/loop-end flags, one-shot/loop/bounce, Off/On/Legato/Poly scan trigger, scan sync, loop clock sync and loop release follow their specified boundaries | GS-SMG-006; DEC-030 |
| AC-SMG-007 | Non-destructive crop/edit | Crop-to-view/recorded/flags, soft-cut crossfade and normalize are undoable; source audio remains recoverable until explicit commit and undo restores prior state | GS-SMG-007 |
| AC-SMG-019 | Granular sample duration | Each layer can load and process at least six minutes of stereo 48 kHz granular source audio on the approved reference configuration; memory/CPU envelope is measured and failure is explicit rather than silently truncating | GS-SMG-019; DEC-028 |

### 9.6 Sequencer and performance

| Test ID | Requirement | Pass condition | Trace |
|---|---|---|---|
| AC-SEQ-001 | Central sequencer structure | One central sequencer controls all four layers; variable pattern length and step/edit resolution are supported; up to eight simultaneous events per step can target any combination of layers | GS-SEQ-001; DEC-019 |
| AC-SEQ-002 | Modulation lanes and parameter locks | Sequencer modulation lanes and event-level parameter overrides apply to their intended event/layer and follow the documented live-edit and precedence rules | GS-SEQ-002 |
| AC-SEQ-003 | Timing tools | Straight grids, triplets, per-pattern quantization, microtiming, Swing and Humanize produce the selected timing transform without changing the shared transport authority | GS-SEQ-003 |
| AC-SEQ-004 | Pattern management | Multiple patterns can be saved/recalled/chained; switching during playback occurs at bar end; ordered Performance Sets preserve their sequence without a product-level fixed count cap | GS-SEQ-004 |
| AC-SEQ-008 | Play/drone and panic | Each layer can enter/exit its latched play/drone mode; panic clears the required active notes/sounds and is reachable during performance | GS-SEQ-008; GS-MID-006 |
| AC-SEQ-009 | Layer mix and position performance controls | Layer mix and per-layer position controls are independently addressable during performance and affect only the intended layer | GS-SEQ-009 |
| AC-SEQ-011 | Fill and mute | Fill latches across active layers with continuous intensity control; layer and step/event mute take effect immediately according to the approved product semantics | GS-SEQ-011; DEC-019 |
| AC-SEQ-012 | Live pattern editing and history | Edits made during playback apply at bar end; unsaved edits remain a temporary draft on pattern switch; explicit save, Undo and Redo restore the correct pattern state and only the latest saved version persists | GS-SEQ-012; DEC-019 |

### 9.7 Preset, UI and non-functional requirements

| Test ID | Requirement | Pass condition | Trace |
|---|---|---|---|
| AC-PRS-011 | Patch comments | A comment can be added, edited, saved and restored with its patch; comments do not mutate audio parameters or become hidden sample dependencies | GS-PRS-009 |
| AC-UI-001 | Waveform-centred main view | Main view presents the sample waveform as its central editing context with live grain visualization tied to the active layer/source | GS-UI-001 |
| AC-UI-002 | Eight-knob engine section | Eight engine controls remap by selected Granular/Sampler engine; each control's semantic mapping is stable and exposed to the MIDI mapping workflow | GS-UI-002 |
| AC-UI-003 | Window and density display | Window-shape visualization reflects the selected window controls and displays the density equation/value derived from active rate and size | GS-UI-003; GS-GRN-003 |
| AC-UI-004 | Resizable accessible UI | UI resizes and renders at supported HiDPI scales; keyboard navigation reaches interactive controls; tooltips and hover value readouts expose the documented control information | GS-UI-004 |
| AC-UI-005 | CPU meter | UI reports CPU by voices, FX and housekeeping categories; categories are clearly identified and measurements do not block render | GS-UI-005 |
| AC-UI-006 | Shared UI component | Standalone and plugin targets use the same UI component and equivalent interaction/state semantics; format-specific window/container adapters do not fork feature behavior | GS-UI-006; GS-PLT-004 |
| AC-UI-007 | MIDI mapping UI | Global and per-preset mapping sets support Learn/manual assignment, conflict detection and recovery; R1 does not require MIDI feedback or named-controller templates | GS-UI-007; DEC-016/021 |
| AC-NFR-004 | Zero added algorithmic latency | Granular and Sampler processing add no algorithmic look-ahead/block latency; physical device/driver I/O latency is reported separately and is not misrepresented as zero | GS-NFR-004 |
| AC-NFR-005 | Seeded determinism | Every random process uses a seedable per-instance RNG; offline render with identical state/input/seed is bit-reproducible on the declared deterministic build/target | GS-NFR-005 |
| AC-NFR-009 | Progressive sample load | A five-minute stereo sample completes decode/analysis without freezing the UI; waveform becomes visible progressively while preparation continues off the render thread | GS-NFR-009 |
| AC-NFR-011 | DSP component test coverage | Every implemented DSP component has automated unit/property/regression coverage appropriate to its contract; unimplemented components are explicitly marked not yet testable, not counted as passed | GS-NFR-011 |
| AC-NFR-013 | macOS deployment and signing | Release artifact targets the owner-approved minimum macOS version, is hardened-runtime signed and notarized; no minimum version is assumed before Q-T03 approval | GS-NFR-013; Q-T03 |

**Coverage result:** this section adds 71 acceptance criteria for the previously unlinked requirement families. Together with the pre-existing criteria, 121 of 124 R1 requirements now have direct AC-table references. The remaining three (GS-NFR-002, GS-NFR-006 and GS-NFR-007) are covered by explicit cross-domain release-gate criteria in §7. Therefore all 124 R1 requirements have at least one explicit acceptance/release-gate link; none remains unlinked.

**Status boundary:** the 71 new criteria are product-level acceptance definitions. Their architecture details, numeric tolerances where unspecified, fixture implementation, reference environment, execution and pass evidence remain Phase 3/5/7 work. Plugin-only checks remain deferred under DEC-043 until the Standalone readiness gate; DEC-004/DEC-026 product format scope is unchanged.
