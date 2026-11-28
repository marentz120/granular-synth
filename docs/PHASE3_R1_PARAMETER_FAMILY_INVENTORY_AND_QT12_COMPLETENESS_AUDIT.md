# R1 Parameter Family Inventory and Q-T12 Completeness Audit

**Version:** 0.2 — Sampler and cross-engine alias reconciliation (2026-11-28)  
**Status:** Working inventory for architecture review; not an approved parameter registry.  
**Scope:** R1 macOS Standalone parameter domain only. AU/VST3 numeric host IDs, host automation trees and host gestures remain deferred under DEC-043.  
**Authority:** `GRANULAR_SYNTH_REQUIREMENTS.md` v1.0, domain specifications, DEC-021/024/031/036/038/039/040/042/043, Q-T12.

## 1. Purpose and disposition

This document reconciles parameter-like controls explicitly named by the approved R1 requirements and current domain specifications. It is the source review checklist for generating the final canonical string-ID registry; it is not itself that registry.

The inventory deliberately separates:
- **Stored parameters:** user-editable values that belong in patch, layer, voice, pattern or project state.
- **Derived/observational values:** displayed or measured values that should not become writable parameter identities by default.
- **Structural commands:** operations that change assets, devices, engines or project structure and must not be represented as continuous parameters.
- **Protocol state:** MIDI/transport events or device state that may affect rendering but are not ordinary patch parameters.

No canonical IDs are minted in this audit. The proposed grammar in the Standalone Parameter Registry Audit remains under Q-T12 review. No range, default, unit, curve, smoothing class or eligibility flag is inferred where the source documents do not specify it.

## 2. Inventory rules

1. Every stored R1 parameter must have one semantic identity independent of UI order, localized label, object address or descriptor-array position.
2. Scope is explicit: global, layer, voice, performance, sequencer, pattern or project. Scope vocabulary still needs reconciliation with the candidate five-scope descriptor schema.
3. Repeated instances are expanded by cardinality only when the source specifies it (four layers, four LFOs per layer, four envelopes per voice, ten macros per patch, four FX slots per layer).
4. Derived values (for example grain density = rate × size) are not separately writable unless an approved workflow requires an override.
5. Structural actions (load sample, select device, change engine, Freeze, save, crop/commit, reset) are commands with prepared payloads or explicit state transitions.
6. R1 and deferred features are separated. L2/L3/OPT parameters must not leak into the R1 registry.
7. Every descriptor field not present in the source is marked **OPEN**; this is a gap, not permission to invent a value.

## 3. R1 parameter-family inventory

The tables list parameter families and source authority. “Known” records only what the source actually commits to. “Open metadata” identifies the remaining descriptor work: exact range, default, unit, mapping, update class, smoothing, modulatable and MIDI-mappable flags.

### 3.1 Instance, layer and voice architecture

| Family | Candidate stored controls / state | Scope / multiplicity | Source | Known metadata | Open metadata / notes |
|---|---|---|---|---|---|
| Layer engine | Engine selection: Granular / Sampler | Layer ×4 | GS-ARC-001/005; DEC-017/018 | Two R1 choices | Structural command vs persisted enum; transition semantics |
| Layer MIDI routing | MIDI channel assignment | Layer ×4 | GS-ARC-001; GS-MID-001 | Per-layer channel | Channel domain, omni/disabled semantics |
| Layer mix | Layer output level; mute; solo | Layer ×4 | GS-ARC-007; GS-SEQ-009; API signal-flow proposal | Mix/mute/solo behavior exists | Exact level range/unit/default and solo interaction |
| Layer spatial | Pan where exposed by engine/performance controls; M/S width | Layer ×4 | GS-GRN-006/007; GS-SEQ-009 | M/S width is per-layer | Pan domain/default and exact width law |
| Voice allocation | Polyphony | Layer ×4 | GS-ARC-002 | Integer 1–20 voices per layer | Default and allocation transition |
| Voice behavior | Glide time; glide Always mode | Layer/voice | GS-VOI-003 | 0–2000 ms plus Always mode | Default, curve and mode interaction |
| Velocity response | Velocity sensitivity; velocity curve | Layer/voice | GS-VOI-004 | Sensitivity 0–100% | Curve family, default, velocity source precedence |
| Pitch | Pitch-bend range; transpose semitones; transpose cents | Layer/voice | GS-VOI-005; DEC-038 for MPE per-note PB | PB 0–48 st; transpose has semitone + cents components | Defaults, cents bounds, host/device vs patch scope |
| Voice sustain | Sustain/hold response | MIDI/voice runtime | GS-VOI-002 | CC64 support | Runtime protocol state, not ordinary patch parameter unless separately user-editable |

### 3.2 Granular engine

| Family | Candidate stored controls / state | Scope / multiplicity | Source | Known metadata | Open metadata / notes |
|---|---|---|---|---|---|
| Grain scheduling | Grain rate | Layer/voice | GS-GRN-001 | 0.1–1000 grains/s per voice | Default, normalized curve, spawn smoothing |
| Grain scheduling | Grain size | Layer/voice | GS-GRN-002 | 0.1–5000 ms | Default, curve and update class |
| Grain display | Density = rate × size | Derived display | GS-GRN-003 | Formula specified | Derived/observational; do not create writable ID without explicit override requirement |
| Source position | Position | Layer/voice/grain context | GS-GRN-004 | At least 14-bit resolution; internal double proposed | Domain mapping and scope of stored base vs per-grain snapshot |
| Position randomization | Spray amount; spray polarity (bipolar / +unipolar / −unipolar) | Layer/voice | GS-GRN-005 | 0 → full sample; three polarity modes | Default and distribution equation |
| Spatialization | Pan; pan spray; pan-spray distribution | Layer/voice | GS-GRN-006 | At least uniform and centre-weighted distributions | Exact domain, shape equations and defaults |
| Spatialization | Mid-side width | Layer | GS-GRN-007 | Per-layer | Range, center point and gain law |
| Direction | Direction probability | Layer/voice/grain | GS-GRN-008 | All reverse ↔ 50/50 ↔ all forward | Numeric encoding and random sampling policy |
| Scan | Scan rate/position control; fine/snap mode | Layer/voice | GS-GRN-009 | −2×…+2×; fine and ±0.25 snap modes | Unit/meaning split, defaults and stop/loop edge behavior |
| Pitch | Coarse pitch; fine pitch; pitch spray; spray polarity; semitone/chord snap | Layer/voice/grain | GS-GRN-010 | Coarse ±1 octave; fine ±1 semitone | Whether coarse/fine are separate parameters; spray range/default; snap enum |
| Ratio | Ratio mode | Layer | GS-GRN-011 | Free, DensitySize, DensityRate, ScanRate, ScanOverlap, TimeStretch | Enum semantics, scan=0 behavior documented separately |
| Window | Window family | Layer/grain snapshot | GS-GRN-012 | PowAR and Raised Cosine | Enum and transition/snapshot policy |
| Window | PowAR sides, tilt, curve | Layer/grain snapshot | GS-GRN-012 | Named controls | Exact domains/defaults/curves |
| Window | Raised Cosine tilt, curve, AM | Layer/grain snapshot | GS-GRN-012 | Named controls | Exact domains/defaults/curves |
| Trigger/sync | Grain key trigger; grain clock division; voice clock sync | Layer/voice | GS-GRN-014 | Off/On/Legato; straight/triplet/dotted 1/64…64/1 | Enum representation and phase/reset semantics |
| Spawn | Spawn mode | Layer/voice | GS-GRN-015 | Gradual, Direct, Direct reset, Recycle | Transition semantics/default |
| Pitch lifecycle | Local pitch (birth pitch retained) | Layer/voice | GS-GRN-016 | ON/OFF | Default and exact meaning under live pitch change |
| Reclamation | Grain stealing threshold | Layer/global policy | GS-GRN-017 | 0 (off)…max | “max” not numerically specified; interaction with global budget unresolved |
| Normalization | Grain-count normalization/compression | Layer | GS-GRN-018 | ON/OFF | Default and gain law |
| Quality | Granular interpolation quality | Layer | GS-GRN-020 | Linear and at least cubic-Hermite-quality mode | Final modes/default and quality/CPU validation |

**Explicitly deferred:** per-grain spawn probability and granular spectral filter (L2, GS-GRN-021/022); anti-aliased upward transposition via mipmaps/band-limited source (L2, GS-GRN-023). Do not include these in the R1 registry.

### 3.3 Sampler engine and sample editing

| Family | Candidate stored controls / state | Scope / multiplicity | Source | Known metadata | Open metadata / notes |
|---|---|---|---|---|---|
| Playback | Playback speed/pitch | Layer/voice | GS-SMP-001 | Pitch = speed | Domain/default/curve |
| Playback | Sampler spray; Sampler pan spray; direction; scan; playback speed/pitch | Layer/voice | GS-SMP-001; SMP-04/05; ARCH-02 | Spray and pan spray apply per note/playback head; Direction is stated to behave as in Granular; Scan keeps cross-engine meaning but offsets Sampler spawn centre; pitch = playback speed | Sampler spray/pan spray are separate from per-grain Granular controls; Direction/Scan are shared semantic candidates; exact ranges/defaults and scope remain OPEN |
| Loop region | Start; stop; loop start; loop end | Layer/sample asset | GS-SMG-006 | Four named flags | Normalized vs frame/time storage; boundary validation |
| Loop mode | One-shot / loop / ping-pong | Layer/voice | GS-SMG-006 | Three modes | Default and transition behavior |
| Scan trigger | Off / On / Legato / Poly | Layer/voice | GS-SMG-006 | Four modes | Enum/default and note lifecycle |
| Scan/loop sync | Scan sync; loop clock sync | Layer/voice | GS-SMG-006 | Sync controls named | Division domain and phase semantics |
| Release | Looped release | Layer/voice | GS-SMP-002; DEC-030 | ON continues loop through release; OFF exits at next valid loop boundary toward Stop | Default and voice transition acceptance |
| Interpolation | Sampler interpolation quality | Layer | GS-SMP-003 | High-quality polyphase/windowed-sinc option | Mode set/default, quality and CPU criteria |
| Sampler voice | Env pile-up | Layer | GS-SMP-004; DEC-037 | Default OFF; user may enable | Exact voice behavior and range is boolean |
| Sample edit | Crop mode/target; soft-cut crossfade; normalize | Sample asset/editor | GS-SMG-004/007 | Crop to view/recorded/flags; normalize on import/edit; non-destructive undo | Separate command vs stored setting; exact crossfade metadata |
| Sample edit | Zoom/scroll and display positions | UI/view state | GS-SMG-005 | Waveform required in R1 | View state is not automatically a DSP parameter |
| Sample import | Normalize-on-import | Import operation | GS-SMG-004 | Optional normalize | Command/options vs persistent patch parameter requires UX decision |

**Structural commands, not continuous parameters:** import/replace/relink sample, crop commit, export WAV, select audio device, switch engine, Freeze/thaw, record start/stop, save/restore. The sample region flags are persisted asset/patch state; the edit operation itself is a command.

### 3.4 Chord, scale and arpeggiator

| Family | Candidate stored controls / state | Scope / multiplicity | Source | Known metadata | Open metadata / notes |
|---|---|---|---|---|---|
| Chord | Chord mode; up to 12 chord slots; per-slot fine tune | Layer/patch | GS-CHD-001 | 12 slots; duplicates allowed; lowest note is played note | Slot data schema, fine-tune range/default |
| Chord distribution | Chord distribution mode | Engine-dependent runtime behavior | GS-CHD-002 | Granular distributes across grains at constant level; other engines stack | Product behavior, not necessarily a user parameter |
| Arpeggiator | Arp mode | Layer/voice | GS-CHD-003 | Ten modes: up, down, down-up, up-down, random, shuffle, forward, backward, fwd-bwd, bwd-fwd | Mode selection, timing source and default |
| Chord capture | Chord recording/hold action | Performance command/state | GS-CHD-004 | Capture played notes | Command and captured chord state, not continuous parameter |
| Scale | Scale selection; user scale data; quantization target mode | Layer/voice/grain | GS-CHD-005 | Preset/user scales; per-voice or per-grain; sub-osc quantize | Scale registry, root, tuning representation and defaults |

**Explicitly deferred:** microtonal n-TET >12 (L2) and Scala/MTS-ESP import (OPT), GS-CHD-006/007.

### 3.5 Voice envelopes, filters and sub-oscillator

| Family | Candidate stored controls / state | Scope / multiplicity | Source | Known metadata | Open metadata / notes |
|---|---|---|---|---|---|
| Envelopes | Pitch, filter, amp and aux ADSR: attack, decay, sustain, release | Layer/voice ×4 envelope types | GS-VOI-006 | Each stage 0.1 ms–45 s | Per-stage default, sustain domain, time curve |
| Envelopes | Per-stage curve; bipolar amount; invert | Layer/voice ×4 | GS-VOI-006 | Features explicitly required | Curve equations, amount range/default |
| Filters | LPF cutoff; HPF cutoff | Layer/voice | GS-VOI-008 | 0–20 kHz | Defaults, log mapping, Nyquist clamp policy |
| Filters | LPF/HPF resonance | Layer/voice | GS-VOI-008 | Resonance required | Range, unit, default and response curve |
| Filters | Filter slope | Layer/voice/filter | GS-VOI-008 | 6/12/18/24 dB/oct | Enum/default |
| Filters | Filter routing | Layer/voice | GS-VOI-008 | LP / LP+HP / HP | Enum/default and topology |
| Filters | Filter bypass | Layer/voice/filter | GS-VOI-008 | Bypass required | Boolean semantics/default |
| Filters | Filter key tracking | Layer/voice/filter | GS-VOI-009 | Required | Amount/range/default |
| Sub-oscillator | Octave; level; poly balance; quantize | Layer/voice | GS-VOI-010 | −1/−2 octave choices | Level and balance ranges/defaults; quantize enum |
| Voice control | Pitch bend and transpose | Voice/layer | GS-VOI-005; DEC-038 | PB range 0–48 st | Separate MIDI protocol input vs stored range preference |

**Explicitly deferred:** envelope loop modes (L2, GS-VOI-007).

### 3.6 Live input, recording and Freeze

| Family | Candidate stored controls / state | Scope / multiplicity | Source | Known metadata | Open metadata / notes |
|---|---|---|---|---|---|
| Live input | Input level/gain | Layer/input route | GS-SMG-008/012 | Recording input gain ±12 dB; live input level control named | Determine whether these are one shared semantic value or distinct gain stages |
| Live input | Wet; dry | Layer/input route | GS-SMG-012; GS-ARC-007 | Both controls required; dry path also has required parallel routing | Range/default/gain law and monitoring semantics |
| Recording | Buffer size mode AUTO/fixed; fixed seconds or bars | Layer/record buffer | GS-SMG-011 | AUTO or fixed; seconds/bars | Max capacity governed by resource admission, not invented here |
| Recording | Initial buffer channel mode mono/stereo | Layer/record buffer | GS-SMG-011 | Mono/stereo | Enum/default; physical input availability |
| Recording | Record start mode; one-shot/loop mode | Layer/record buffer | GS-SMG-008 | One-shot or loop; record start modes | Exact mode enumeration in recording spec; distinguish trigger command from saved preference |
| Recording | Scrolling record; head distance | Layer/record buffer | GS-SMG-010 | Playhead locked adjustable distance behind record head | Distance unit/range/default |
| Recording | Mono duplication LL/RR | Layer/record buffer | GS-SMG-008 | LL/RR behavior named | Whether enum or channel-routing command; default |
| Freeze | Per-layer Freeze; global Freeze | Layer ×4 and global command | GS-SMG-021; DEC-042 | Source Snapshot Freeze; source region frozen; voices/transport/modulation/FX and independent recording continue; thaw crossfades | Freeze is a stateful command/transition, not a continuous parameter; snapshot generation/range in project state |

**Explicitly deferred:** input-threshold trigger (L2, GS-SMG-013), bar-length recording (L2, GS-SMG-014), resampling instrument output (L2, GS-SMG-015), synth-to-buffer feedback level (L2, GS-SMG-016).

### 3.7 Modulation, LFOs, matrix and macros

| Family | Candidate stored controls / state | Scope / multiplicity | Source | Known metadata | Open metadata / notes |
|---|---|---|---|---|---|
| LFO | Rate; free/sync mode; sync division | Layer ×4 LFOs | GS-MOD-001 | 0–50 Hz free or tempo-synced | Sync division set, default, phase continuity |
| LFO | Waveform | Layer ×4 | GS-MOD-001 | Sine, triangle, rising/falling saw, square, random/S&H | Enum/default |
| LFO | Phase; amplitude quantization; polarity | Layer ×4 | GS-MOD-001 | Phase, amplitude quantization and four polarity modes | Domains/curve/default |
| LFO | Key sync; Poly/Mono phase mode | Layer ×4 | GS-MOD-001/002; DEC-024 | Off/On/Legato; Mono default shared per layer; Poly per-voice phase | Exact reset semantics |
| Modulation matrix | Row enable; source; curve; amount; polarity; destination | Layer/patch; at least 50 rows | GS-MOD-003 | Six fields and ≥50 rows | Curve equations, amount range, row capacity semantics and precedence |
| Modulation routing | Direct LFO destination and amount | Layer ×4 LFOs | GS-MOD-006 | Direct route exists independent of matrix rows | Exact interaction/precedence with matrix rows |
| Modulation sources | Mod wheel, key track, velocity, pitch bend, channel/poly aftertouch, MPE timbre, release velocity, aux envelope, Random1–4, XY axes, sequencer lanes, input/layer envelope follower | Layer/voice/performance | GS-MOD-004; DEC-032 | Source families enumerated; XY normalized 0–1, recalled center 0.5 | Source-specific scope, normalization and smoothing |
| Envelope follower | Attack; release; gain | Layer/input source | GS-MOD-004; MODULATION_SPECIFICATION.md | Controls named | Ranges/defaults/curve |
| Macros | Macro value; destination assignments; start/end range; curve; invert | Patch ×10 macros | GS-MOD-008; DEC-036 | Exactly 10 macros per patch; multi-destination; modulatable | Macro value/range, destination conflict/precedence, defaults |
| Modulation monitor | Summed modulation and recent-destination monitor | UI observational | GS-MOD-009 | Display behavior required | Not a stored DSP parameter |

**Destination rule:** GS-MOD-005 requires every continuous parameter belonging to R1 engines, envelopes, filters, LFOs, effects and macros to be a possible destination; benchmark parity target is at least 149 only where corresponding R1 parameters exist. This is a capability requirement, not proof that the current inventory contains 149 unique destinations. Destination eligibility must be generated from descriptor flags after the complete inventory is reconciled.

**Explicitly deferred:** Draw X/Y, CV-in and patch randomizer features according to GS-MOD-010…012 tiers.

### 3.8 Sequencer, performance and timing

| Family | Candidate stored controls / state | Scope / multiplicity | Source | Known metadata | Open metadata / notes |
|---|---|---|---|---|---|
| Transport | Internal BPM | Global transport | GS-SEQ-005; R1 Product Specification | BPM is a control | Numeric range/default and tempo-change smoothing |
| Timing | Swing; Humanize; quantization; microtiming | Global/pattern | GS-SEQ-003; R1 Product Specification | Changes take effect immediately; selectable grids/triplets/per-pattern quantization | Exact units/ranges/defaults and timing transform |
| Pattern | Pattern length; step/edit resolution | Pattern | GS-SEQ-001 | Variable; no fixed product-level cap | Technical capacity and valid representation |
| Events | Event pitch; event-level granular/layer parameter data; parameter locks | Pattern/event | GS-SEQ-001/002 | Up to 8 simultaneous events per step; event controls can override parameter base | Event payload schema, target eligibility, precedence and persistence |
| Sequencer lanes | Modulation lane data | Pattern/lane | GS-SEQ-002 | Required in R1 | Lane count, value domains, interpolation and scope |
| Pattern navigation | Pattern select/chain/Performance Set order | Performance/pattern | GS-SEQ-004 | End-of-bar switching; ordered sets; no product cap | Commands vs state; resource limit |
| Performance | Fill enable; Fill intensity | Global/performance | GS-SEQ-011; DEC-019 | Latched automatic Fill; continuous intensity; affects all active layers | Intensity domain/default and exact transform |
| Performance | Layer/event mute; layer play/drone | Layer/event | GS-SEQ-008/011 | Immediate mute; play/drone per layer | Boolean/command distinction and persistence |
| Performance | Layer mix and position controls | Layer/performance | GS-SEQ-009 | Required | Exact mapping to engine position and layer output |
| Pattern editing | Draft/save/undo/redo | Pattern command/state | GS-SEQ-012 | Draft until explicit save; bar-end edit activation; full undo/redo | Commands and transaction state, not continuous parameters |

### 3.9 Effects

Four serial FX slots are available per layer; the R1 effect-type inventory contains seven types. Slot count and effect-type count must not be conflated.

| Effect type | Candidate controls | Scope / multiplicity | Source | Known metadata | Open metadata / notes |
|---|---|---|---|---|---|
| Delay | Time/length; feedback; dry; wet | Layer ×4 slots | EFFECTS_SPECIFICATION.md §3 | Four controls named | Time units/range/sync/default; other ranges/defaults |
| Ping-pong Delay | Time/length; feedback; dry; wet | Layer ×4 slots | EFFECTS_SPECIFICATION.md §3 | Four controls named | Time units/range/sync/default; other ranges/defaults |
| Reverb | Room size; damping; width; dry; wet | Layer ×4 slots | EFFECTS_SPECIFICATION.md §3 | Five controls named | Ranges/defaults and algorithm behavior |
| Chorus | Rate; feedback; centre; bandwidth; dry; wet | Layer ×4 slots | EFFECTS_SPECIFICATION.md §3 | Six controls named | Units/ranges/defaults |
| EQ3 | Low/mid/high gains; low-mid and mid-high crossover; dry/wet | Layer ×4 slots | EFFECTS_SPECIFICATION.md §3 | Three gains, two crossovers, mix controls | Gain/frequency ranges, crossover ordering and defaults |
| Saturator | Drive; post gain; dry; wet | Layer ×4 slots | EFFECTS_SPECIFICATION.md §3 | Four controls named | Ranges/defaults and clipping behavior |
| Compressor | Threshold; knee; ratio; attack; release; dry; wet | Layer ×4 slots | EFFECTS_SPECIFICATION.md §3 | Seven controls named | Units/ranges/defaults, detector and meter scope |
| FX chain | Slot order; enable/bypass; type selection | Layer ×4 slots | GS-ARC-007; Effects Specification | Four serial slots, reorder supported | Structural command/state vs parameter boundary; tail policy |

No master-bus FX are in R1. Duplicate same-type instances are not an R1 commitment unless confirmed by the chain contract.

## 4. Derived, protocol and structural items excluded from ordinary parameter count

| Category | Examples | Representation |
|---|---|---|
| Derived/observational | Grain density display; summed modulation display; recent destinations; meters; waveform/grain positions | Read-only snapshots or derived values |
| MIDI protocol inputs | Notes, CC, 14-bit CC, NRPN, pitch bend, pressure, timbre, Program Change, MIDI Clock | Timestamped protocol events and mapping records |
| Transport/device state | Playing/stopped, clock authority, selected endpoint, device generation, sample rate, buffer capacity | Runtime/device state; selected preferences persisted separately |
| Structural commands | Load/replace sample, switch engine, crop/commit, Freeze/thaw, record start/stop, export, save/restore, device selection | Typed command and prepared immutable payload |
| UI-only state | Zoom, scroll, panel visibility, selection, editor focus | UI/view state; not DSP parameter registry |

## 5. Cardinality and count reconciliation

The source establishes some exact multiplicities but does not yet provide a complete per-parameter list:

- Four layers per instance (DEC-017).
- Four LFOs per layer (GS-MOD-001): 16 LFO instances per instrument.
- Four ADSR envelopes per voice (GS-VOI-006); actual voice multiplicity is bounded by the 1–20 per-layer polyphony and engine behavior.
- Ten macros per patch (DEC-036): 40 macro instances across four layer patches if each layer patch owns its own macro bank.
- Four serial FX slots per layer, with seven available effect types (DEC-023): 16 slot instances across the instrument.
- At least 50 modulation matrix rows (GS-MOD-003); this is a row-capability minimum, not a parameter count.
- At least 149 modulation destinations only where the corresponding R1 continuous parameters exist (GS-MOD-005); the source does not establish 149 unique R1 parameters by name.

**Do not infer a final count from the above.** The complete unique-parameter count, expanded instance count, modulatable destination count and MIDI-mappable count are separate metrics and must be reported separately.

## 6. Descriptor metadata completeness

Every registry entry must ultimately resolve the following fields from approved source or an explicit decision:

| Descriptor field | Current audit result |
|---|---|
| Canonical string ID and grammar | Proposed only; Q-T12 owner review |
| Scope and instance expansion | Partly specified; reconcile global/layer/voice/performance/sequencer/pattern/project |
| Type (continuous / boolean / enum / action) | Inferable for some controls; each row needs explicit classification |
| Unit | Partly specified; many controls lack explicit unit |
| Plain range / enum values | Only selected ranges and enums are specified; do not fill gaps by assumption |
| Default value | Mostly open outside explicit decisions such as LFO Mono and Sampler Env Pile-up OFF |
| Normalized mapping / response curve | Open for most parameters |
| Smoothing / update class | Must be assigned from real-time semantics; no arbitrary universal class |
| Modulatable | Generate from R1 destination policy, with explicit exclusions for structural/derived values |
| MIDI-mappable | Required for essential performance controls and MIDI Learn eligibility, but not every parameter is automatically eligible |
| Persistence scope / semantic version | Align with Patch/Multi/Pattern/Project model and DEC-025/042 |
| Deprecated / migration behavior | Contract proposed; no shipped registry exists |

## 7. Q-T12 decisions and blockers

| Item | Recommended handling | Status |
|---|---|---|
| Canonical string-ID grammar | Keep `gs.<scope>.<index>.<domain>.<parameter>` as the working candidate; reconcile scope vocabulary before approval | PROPOSED |
| R1 inventory | Family checklist reconciled into `PHASE3_R1_PARAMETER_DESCRIPTOR_MANIFEST_CANDIDATE.md` with 219 candidate semantic rows; resolve aliases and scope before final uniqueness/expansion | IN PROGRESS — candidate manifest v0.1 |
| Ranges/defaults | Import only values explicitly supported by requirement/specification; leave unknowns OPEN and route to product/engineering owner | OPEN |
| Modulation eligibility | Build destination set from explicit descriptor flags; demonstrate GS-MOD-005 coverage without counting derived/structural/deferred items | OPEN |
| MIDI Learn eligibility | Build explicit eligibility map from DEC-021/GS-MID-003/008 and controller-only performance operations | OPEN |
| Structural operations | Keep as typed commands and state transitions, not continuous parameter descriptors | RECOMMENDED |
| Numeric AU/VST3 IDs and host automation | Defer entirely until plugin scope resumes after Standalone readiness gate | DEFERRED — DEC-043 |

### Exit criteria for the parameter-inventory workstream

- [ ] Every unique R1 stored parameter appears exactly once in the canonical inventory.
- [ ] Every repeated parameter family has deterministic scope/index expansion.
- [ ] Every descriptor has type, scope, unit, range/enum, default or explicit OPEN marker.
- [ ] Every parameter has an explicit modulatable and midiMappable decision.
- [ ] Every descriptor maps to one or more R1 requirement IDs and acceptance fixtures.
- [ ] Derived values, protocol events, UI view state and structural commands are excluded from the ordinary parameter count.
- [ ] Unique parameter count, expanded instance count, modulation destination count and MIDI-mappable count reconcile independently.
- [ ] Owner approves the final grammar and inventory before implementation.

## 8. Candidate manifest generation result — 2026-11-28

A reviewable candidate descriptor inventory was generated in `PHASE3_R1_PARAMETER_DESCRIPTOR_MANIFEST_CANDIDATE.md`. It contains 217 candidate semantic rows and keeps candidate keys separate from canonical IDs. The current classification is 97 explicit modulation-eligible candidates, 101 explicit non-destination candidates and 21 unresolved; MIDI classification is 21 explicit YES, 1 explicit NO and 197 OPEN. These are reproducible candidate-row counts only, not approved final metrics.

The manifest records deterministic expansion templates for 16 LFO instances, 4–80 active voices, 10 macros per patch, at least 50 matrix rows (matrix count unresolved), and 16 FX slot containers with type-dependent active controls. It does not claim a single expanded-instance total.

The source-based alias pass is recorded in [PHASE3_QT12_SAMPLER_AND_CROSS_ENGINE_ALIAS_RECONCILIATION.md](PHASE3_QT12_SAMPLER_AND_CROSS_ENGINE_ALIAS_RECONCILIATION.md). It adds separate Sampler per-note Spray and Pan Spray candidates, treats Direction and Scan as shared cross-engine semantic candidates where the source supports that relationship, and preserves unresolved Layer Pan/Performance Position and Live Input Level/Recording Input Gain pairs. Remaining blockers: composite layer/voice/envelope-stage scope does not fit the current single-scope candidate ID grammar; Source Position/Scan Position composition remains OPEN; pitch ownership and metadata/persistence ownership remain incomplete. No owner decision is inferred and Q-T12 remains PROPOSED.

### 8.1 Sampler and cross-engine alias reconciliation

The candidate manifest now has 219 rows. Two Sampler per-note controls were added rather than aliased to the Granular per-grain Spray and Pan Spray controls. Direction is represented once as a shared probability candidate because the Sampler specification says it behaves as in Granular. Scan is represented once as a shared control family under ARCH-02, while its Sampler spawn-centre behavior remains engine-specific. Source Position vs Scan Position, Layer Pan vs Performance Position, and Live Input Level vs Recording Input Gain remain unresolved and unmerged. See [PHASE3_QT12_SAMPLER_AND_CROSS_ENGINE_ALIAS_RECONCILIATION.md](PHASE3_QT12_SAMPLER_AND_CROSS_ENGINE_ALIAS_RECONCILIATION.md).

## 9. Planned validation fixtures

These extend the existing PAR-01…15 design; they are plans only and have not been executed.

| Fixture | Assertion | Gate |
|---|---|---|
| PREG-01 | Every R1 parameter requirement is represented or has a documented non-parameter disposition | Q-T12 |
| PREG-02 | Unique semantic IDs are distinct from expanded per-layer/per-voice instances | Q-T12 |
| PREG-03 | Four-layer, 16-LFO, 40-macro and 16-FX-slot expansion is deterministic | DEC-017/024/036/023 |
| PREG-04 | R1 registry excludes L2/L3/OPT controls and deferred host-only fields | DEC-043 / R1 matrix |
| PREG-05 | Every descriptor has a type, scope, unit, range/enum, default or explicit OPEN status | Q-T12 |
| PREG-06 | Derived grain density is read-only and recomputed from rate × size | GS-GRN-003 |
| PREG-07 | Structural commands and protocol events cannot be registered as continuous DSP parameters | IF-03 / GS-NFR-001 |
| PREG-08 | Modulation destination set reconciles with GS-MOD-005 without counting deferred, structural or derived items | GS-MOD-005 |
| PREG-09 | MIDI-mappable set reconciles with essential controller-only performance operations | DEC-016/021 |
| PREG-10 | Every parameter maps to source requirement IDs and planned acceptance fixtures | Traceability |
| PREG-11 | Defaults/ranges imported from sources remain unchanged through inventory generation | Q-T12 |
| PREG-12 | Repeated-instance expansion does not mint distinct semantic IDs where the parameter meaning is shared | Q-T12 |
| PREG-13 | Project/Patch/Multi/Pattern persistence scope is explicit for every stored value | DEC-022/025 |
| PREG-14 | Unknown, deprecated and out-of-range values are reported without silent retargeting | PAR-08/10 |
| PREG-15 | Parameter inventory generation is deterministic and produces a reviewable diff | Q-T12 |

## 9. Explicit non-claims

This audit does not claim:
- a final or exact R1 parameter count;
- that the 149-destination benchmark target has been met;
- that every parameter's range, default, curve or smoothing class is known;
- that the proposed canonical grammar is approved;
- that any parameter registry is implemented or tested;
- that MIDI Learn or controller mappings are implemented; the operation-to-target proposal is documented separately in [PHASE3_STANDALONE_CONTROLLER_ACTION_MAPPING_AUDIT.md](PHASE3_STANDALONE_CONTROLLER_ACTION_MAPPING_AUDIT.md);
- that AU/VST3 host IDs or automation are active.

**Recommended disposition:** accept this as the working R1 parameter-family reconciliation baseline, then complete one descriptor row per unique semantic parameter before Q-T12 approval. Keep implementation and plugin-host exposure gated.
