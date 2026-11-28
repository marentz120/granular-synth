# R1 Descriptor Disposition Matrix — Granular, Sampler and Shared Voice

**Version:** 0.1 — row-level documentation reconciliation (2026-11-28)  
**Status:** Candidate dispositions for Phase 5 review. Not a canonical registry, Q-T12 approval, host exposure manifest, DSP contract or implementation authorization.  
**Parent:** `R1_PARAMETER_CONTRACT_RECONCILIATION.md`  
**Authority:** R1 candidate inventory; GS-GRN-001…020, GS-SMP-001…004, GS-VOI-001…010, GS-MOD-005, GS-MID-003/008; DEC-030, DEC-035, DEC-037, DEC-038, DEC-043…055.

## 1. How to read the dispositions

This matrix gives each candidate a provisional semantic disposition. It deliberately does not fabricate missing values.

- **Modulation:** `Candidate` means a continuous destination is plausible under GS-MOD-005, subject to final scope/lifecycle review; `Exclude` means it is not a continuous destination by default; `Hold` means semantics or type are unresolved.
- **MIDI Learn:** GS-MID-003 says Learn applies to automatable parameters. Therefore `Conditional` means eligible only if Q-T12 explicitly marks the descriptor automatable and its mapping semantics are defined. `Not a parameter target` means the item is a command, input event, derived display or structural operation rather than an ordinary parameter.
- **Host automation:** every row remains `Q-T12 open`. No row in this matrix is approved for host exposure.
- **Scope:** value ownership, evaluation scope and persistence are separate concepts. A stated candidate scope is not an engineering decision.
- **TBD is intentional:** do not replace it with an assumed default, range, curve, smoothing class or update boundary.

## 2. Granular engine

| Candidate descriptor / family | Class | Scope / ownership disposition | Modulation | MIDI Learn | Host automation | Remaining reconciliation / authority |
|---|---|---|---|---|---|---|
| Grain Rate | Continuous | Per voice per GS-GRN-001; persistence owner TBD | Candidate | Conditional | Q-T12 open | Default, update class, normalized mapping |
| Grain Size | Continuous | Per voice per GS-GRN-002; persistence owner TBD | Candidate | Conditional | Q-T12 open | Default and active-grain update lifecycle |
| Grain Density display | Derived/read-only | Derived per voice: Rate × Size | Exclude | Not a parameter target | Exclude by default | Display precision/recompute policy; GS-GRN-003 |
| Position | Continuous | Sample-relative; owner/evaluation scope TBD | Candidate | Conditional | Q-T12 open | Unit, legal interval, resolution mapping and relationship to Scan |
| Spray Amount | Continuous | Grain/source-position distribution; exact owner TBD | Candidate | Conditional | Q-T12 open | Mapping from 0 to full sample; scope and spawn lifecycle |
| Spray Polarity | Enum | Granular engine control; scope TBD | Exclude | Conditional only if Q-T12 makes this enum automatable | Q-T12 open | Bipolar / +Unipolar / −Unipolar; enum mapping behavior |
| Base Pan | Continuous | Base pan owner/scope not established by DEC-053 | Candidate | Conditional | Q-T12 open | Confirm layer vs voice ownership and canonical domain; do not infer solely from pan-spray interval |
| Pan Spray Amount | Continuous | Grain-spawn sampled; each grain retains pan for lifetime (DEC-053) | Candidate; Spawn-class behavior review required | Conditional | Q-T12 open | Default, mapping, modulation evaluation timing |
| Pan Spray Distribution | Enum | Uniform / Centre Weighted; sampled at grain spawn (DEC-053) | Exclude | Conditional enum mapping only | Q-T12 open | Default and whether Sampler has identical semantics |
| Mid-Side Width | Continuous | Per layer (GS-GRN-007) | Candidate | Conditional | Q-T12 open | Unit, range, default and update behavior |
| Direction Probability | Continuous | Granular-specific; scope TBD | Candidate | Conditional | Q-T12 open | Numeric mapping and direction sign/center semantics |
| Scan | Continuous | Granular scan multiplier; scope TBD | Candidate | Conditional | Q-T12 open | −2×…+2×; near-zero retention per DEC-043; epsilon technical |
| Scan Mode | Enum | Per layer; Bounce / Wrap / Kill (DEC-045/047) | Exclude | Conditional enum mapping only | Q-T12 open | Default and mode transition timing |
| One-Shot | Boolean | Per layer; stop spawning after one complete scan cycle; existing grains finish (DEC-044) | Exclude | Conditional boolean mapping only | Q-T12 open | Default and re-arm/reset conditions |
| Scan Fine / Snap | Enum | Granular scan interaction; exact owner TBD | Exclude | Conditional enum mapping only | Q-T12 open | Fine / ±0.25 snap semantics and mapping source |
| Pitch | Continuous/stepped composite | Grain/voice applicability unresolved | Hold | Conditional after decomposition | Q-T12 open | Coarse ±1 octave and fine ±1 semitone; decide whether one or separate descriptors |
| Pitch Spray Amount | Continuous | Per-grain/per-voice scope unresolved | Candidate | Conditional | Q-T12 open | Range, unit, scope and sampling/update lifecycle |
| Pitch Spray Polarity | Enum | Granular-specific | Exclude | Conditional enum mapping only | Q-T12 open | Approved enum values must be recovered from source; currently TBD |
| Pitch Snap / Quantization | Enum/state | Granular pitch quantization; scale/chord interaction | Exclude | Conditional only with explicit discrete mapping semantics | Q-T12 open | Semitone/chord/scale modes and scope |
| Ratio Mode | Enum | Granular scheduler/ratio behavior | Exclude | Conditional enum mapping only | Q-T12 open | Six modes listed in GS-GRN-011; transition behavior technical |
| Ratio continuous inputs | Continuous, mode-dependent | Granular; exact value owner and active-mode applicability TBD | Hold until per-mode semantics are enumerated | Conditional | Q-T12 open | Define each mode's input descriptors, units, ranges and inactive-mode behavior without inventing equations |
| PowAR Sides | Continuous/stepped unresolved | Grain-window control; exact type and update scope TBD | Hold | Conditional after type is resolved | Q-T12 open | GS-GRN-012/013; preserve click-free updates for already-playing grains |
| PowAR Tilt | Continuous candidate | Grain-window control | Candidate | Conditional | Q-T12 open | Range, default, curve and update class |
| PowAR Curve | Continuous candidate | Grain-window control | Candidate | Conditional | Q-T12 open | Range, default, curve and update class |
| Raised-Cosine Tilt | Continuous candidate | Grain-window control | Candidate | Conditional | Q-T12 open | Range, default, curve and update class |
| Raised-Cosine Curve | Continuous candidate | Grain-window control | Candidate | Conditional | Q-T12 open | Range, default, curve and update class |
| Raised-Cosine AM | Continuous candidate | Grain-window control | Candidate | Conditional | Q-T12 open | Range, default, curve and update class |
| Window Family | Enum | PowAR / Raised Cosine selection | Exclude | Conditional enum mapping only | Q-T12 open | Separate family selector from continuous shape descriptors |
| Grain Key Trigger | Enum | Per layer; Off / On / Legato (DEC-048) | Exclude | Conditional enum mapping only | Q-T12 open | Default; retain distinction from independent grain clock and Note Off |
| Grain Clock Division | Enum/stepped | Per layer; straight/triplet/dotted, 1/64…64/1 | Exclude by default | Conditional discrete mapping | Q-T12 open | Scheduler/transport arbitration and default are technical/product TBD |
| Voice Sync | Boolean | Per layer; changes at valid scheduler boundary (DEC-050/055) | Exclude | Conditional boolean mapping | Q-T12 open | Default and persistence/reset semantics |
| Spawn Mode | Enum | Per layer; Gradual / Direct / Direct Reset / Recycle (DEC-049) | Exclude | Conditional enum mapping | Q-T12 open | Default and transition/retrigger behavior |
| Local Pitch | Boolean | Per layer/voice applicability unresolved | Exclude | Conditional boolean mapping | Q-T12 open | Default and transition behavior; grain retains birth pitch when enabled |
| Grain Stealing Threshold | Continuous/stepped unresolved | Grain resource policy; owner/scope TBD | Hold | Conditional after type is resolved | Q-T12 open | 0=off; maximum and response mapping unresolved |
| Grain-Count Normalization | Boolean | Granular; count domain technical (DEC-046) | Exclude | Conditional boolean mapping | Q-T12 open | Default; preserve 1/√N product behavior; count/smoothing technical |
| Granular Interpolation Quality | Enum | Per layer; Linear plus higher-quality option, cubic Hermite minimum | Exclude | Conditional enum mapping | Q-T12 open | Q-T14 owns mode set/default/transition/CPU feasibility |

## 3. Sampler engine

| Candidate descriptor / family | Class | Scope / ownership disposition | Modulation | MIDI Learn | Host automation | Remaining reconciliation / authority |
|---|---|---|---|---|---|---|
| Playback Pitch / Speed | Continuous | Per voice/playhead; pitch changes playback speed, not time-stretch | Candidate only after range/scope confirmation | Conditional | Q-T12 open | Units (semitones or ratio), range, default and active-voice update behavior |
| Scan / Spawn Position | Continuous | Per voice/playhead; new note uses selected position | Candidate | Conditional | Q-T12 open | Sampler spec says scan offset math needs DSP refinement; distinguish start position from scan trajectory |
| Spray Amount | Continuous | Per note/playhead; start-position randomization described | Candidate | Conditional | Q-T12 open | Range/mapping, sampling moment and whether semantics match Granular Spray |
| Base Pan | Continuous | Per voice/layer unresolved | Candidate | Conditional | Q-T12 open | Scope, range and equivalence to Granular base Pan |
| Pan Spray Amount | Continuous | Per note/playhead candidate; lifecycle not confirmed | Hold pending lifecycle | Conditional | Q-T12 open | Confirm when sampled, whether held for voice lifetime, range/mapping |
| Pan Spray Distribution | Enum | Uniform / Centre Weighted appears in candidate inventory | Exclude | Conditional enum mapping | Q-T12 open | Confirm Sampler support and identical probability semantics before shared identity |
| Direction | Enum/boolean | Per voice/playhead; Forward / Reverse | Exclude | Conditional discrete mapping | Q-T12 open | Confirm whether Ping-pong is a playback mode only and whether additional values exist |
| Playback Mode | Enum | Per voice/playhead; One-shot / Loop / Ping-pong | Exclude | Conditional enum mapping | Q-T12 open | Default and boundary behavior; keep distinct from Loop Release |
| Loop Release | Boolean | Voice/layer policy unresolved; DEC-030 semantics approved | Exclude | Conditional boolean mapping | Q-T12 open | Default and precise owner; ON loops through release, OFF exits at next valid loop boundary |
| Sample Start / Stop | Structural sample-region boundary candidate | Shared sample/layer region; exact asset-vs-parameter ownership unresolved | Exclude by default | Not a continuous target; discrete mapping only if a separate safe contract is approved | Q-T12 open | Q-T12 / sample-state lifecycle must decide descriptor vs asset metadata; next-note boundary behavior preserved |
| Loop Start / Loop End | Structural sample-region boundary candidate | Shared sample/layer region; exact ownership unresolved | Exclude by default | Not a continuous target; discrete mapping only if justified | Q-T12 open | Next-note boundary behavior; valid-region and persistence rules |
| Env Pile-up | Boolean | Per layer; default OFF (DEC-037) | Exclude | Conditional boolean mapping | Q-T12 open | Same-note retrigger lifecycle and default preservation |
| Sampler Interpolation Quality | Enum | Per layer; high-quality polyphase/windowed-sinc option required | Exclude | Conditional enum mapping | Q-T12 open | Exact modes/default/filter length/transition are technical Phase 3/5 gates |

## 4. Shared Voice

Shared Voice denotes common product behavior, not automatic descriptor identity. A single canonical descriptor across both engines is allowed only when applicability, value domain, ownership, evaluation scope, persistence and lifecycle all match.

| Candidate descriptor / family | Class | Scope / ownership disposition | Modulation | MIDI Learn | Host automation | Remaining reconciliation / authority |
|---|---|---|---|---|---|---|
| Voice Allocation / Stealing Policy | Structural behavior / policy, not a new control by default | Voice subsystem | Exclude | Not a parameter target unless an explicit user control is later approved | Q-T12 open; no candidate exposure | Do not invent user-selectable policy; GS-VOI-001 defines preference and fade behavior |
| Sustain / Hold CC64 | MIDI input event/state | MIDI/voice input | Exclude | Not a duplicate Learn target for incoming CC64 | Not a host parameter by default | Preserve input-event semantics; GS-VOI-002 |
| Glide Time | Continuous | Voice/layer scope unresolved | Candidate | Conditional | Q-T12 open | 0–2000 ms; default and owner |
| Always Glide | Boolean | Voice/layer scope unresolved | Exclude | Conditional boolean mapping | Q-T12 open | Default and transition semantics |
| Velocity Sensitivity | Continuous | Voice/layer scope unresolved | Candidate | Conditional | Q-T12 open | 0–100%; response mapping and default |
| Velocity Curve | Enum/continuous unresolved | Voice response model | Hold | Conditional after type resolved | Q-T12 open | Curve set and whether user-editable continuous curve or enum |
| Pitch Bend Range | Continuous/stepped unresolved | Layer/MPE-zone applicability unresolved | Hold | Conditional | Q-T12 open | GS-VOI-005 0–48 st; preserve DEC-038 fixed 48-semitone MPE per-note range; distinguish configurable range from MPE behavior |
| Transpose Semitones | Stepped candidate | Voice/layer unresolved | Hold; stepped destination needs explicit semantics | Conditional | Q-T12 open | Range/default and owner |
| Transpose Cents | Continuous candidate | Voice/layer unresolved | Candidate after scope confirmation | Conditional | Q-T12 open | Range/default and independence from semitone component |
| Pitch Envelope Attack / Decay / Release | Continuous | Per voice; Pitch envelope identity required | Candidate | Conditional | Q-T12 open | Each stage 0.1 ms–45 s (DEC-051); default and update lifecycle |
| Pitch Envelope Sustain | Continuous level | Per voice; Pitch envelope identity required | Candidate | Conditional | Q-T12 open | Level range/default; not a time value |
| Filter Envelope Attack / Decay / Release | Continuous | Per voice; Filter envelope identity required | Candidate | Conditional | Q-T12 open | Each stage 0.1 ms–45 s (DEC-051); default and update lifecycle |
| Filter Envelope Sustain | Continuous level | Per voice; Filter envelope identity required | Candidate | Conditional | Q-T12 open | Level range/default |
| Amp Envelope Attack / Decay / Release | Continuous | Per voice; Amp envelope identity required | Candidate | Conditional | Q-T12 open | Each stage 0.1 ms–45 s (DEC-051); default and update lifecycle |
| Amp Envelope Sustain | Continuous level | Per voice; Amp envelope identity required | Candidate | Conditional | Q-T12 open | Level range/default |
| Aux Envelope Attack / Decay / Release | Continuous | Per voice; Aux envelope identity required | Candidate | Conditional | Q-T12 open | Each stage 0.1 ms–45 s (DEC-051); default and update lifecycle |
| Aux Envelope Sustain | Continuous level | Per voice; Aux envelope identity required | Candidate | Conditional | Q-T12 open | Level range/default |
| ADSR Stage Curves (each envelope/stage) | Continuous or enum unresolved | Per voice; envelope and stage must be part of semantic identity | Hold | Conditional after type resolved | Q-T12 open | Define curve set/type and click-safe transition contract |
| ADSR Amount (each envelope) | Continuous bipolar | Per voice; envelope identity required | Candidate | Conditional | Q-T12 open | Range/default and envelope-specific applicability |
| ADSR Invert (each envelope) | Boolean | Per voice; envelope identity required | Exclude | Conditional boolean mapping | Q-T12 open | Default and interaction with amount |
| LPF Cutoff | Continuous | Per voice; filter identity explicit | Candidate | Conditional | Q-T12 open | 0–20 kHz requirement; default/taper/smoothing technical |
| LPF Resonance | Continuous | Per voice; LPF-specific | Candidate | Conditional | Q-T12 open | Numeric range/curve/default |
| HPF Cutoff | Continuous | Per voice; filter identity explicit | Candidate | Conditional | Q-T12 open | 0–20 kHz requirement; default/taper/smoothing technical |
| HPF Resonance | Continuous | Per voice; HPF-specific | Candidate | Conditional | Q-T12 open | Numeric range/curve/default |
| LPF Slope | Enum | Per voice / LPF; 6/12/18/24 dB/oct (DEC-052) | Exclude | Conditional enum mapping | Q-T12 open | Default and update boundary |
| HPF Slope | Enum | Per voice / HPF; 6/12/18/24 dB/oct (DEC-052) | Exclude | Conditional enum mapping | Q-T12 open | Default and update boundary |
| Filter Routing | Enum | Per voice; LPF only / LPF+HPF / HPF only (DEC-052) | Exclude | Conditional enum mapping | Q-T12 open | Default and topology transition |
| Filter Bypass | Boolean | Per voice; settings preserved while bypassed (DEC-052) | Exclude | Conditional boolean mapping | Q-T12 open | Default and transition behavior |
| Filter Key Tracking | Continuous | Per voice; LPF/HPF applicability TBD | Candidate | Conditional | Q-T12 open | Range/default and filter applicability |
| Sub-Oscillator Frequency | Enum | Per voice; fixed sine, −1 or −2 octaves (DEC-054) | Exclude | Conditional enum mapping | Q-T12 open | Default and note tracking behavior |
| Sub-Oscillator Level | Continuous | Per voice | Candidate | Conditional | Q-T12 open | Unit, range, default and level response |
| Sub-Oscillator Poly Balance | Continuous | Per voice | Candidate | Conditional | Q-T12 open | Definition, range and default |
| Sub-Oscillator Quantize | Boolean/enum unresolved | Per voice | Exclude until semantics/type resolved | Conditional after type resolved | Q-T12 open | Requirement says option exists; allowed values and behavior must be specified |

## 5. Cross-surface disposition rules

| Surface / capability | Rule for every row | Closure evidence |
|---|---|---|
| Touch UI | A parameter descriptor must have a named control or an explicit reason it is not directly editable; display aliases are not identities | Phase 4 UI map; unresolved Granular “Spread” alias must not create a new descriptor |
| Encoder A–H | Only assigned controls are A–H targets; contextual controls need explicit page/focus mapping | Phase 4 encoder proposal and per-engine mapping |
| MIDI Learn | Only registered automatable parameters are Learn candidates under GS-MID-003; command/action targets are a separate catalogue | Q-T12 flags + controller target catalogue reconciliation |
| Controller-only performance | Applies to essential live-performance operations under GS-MID-008, not every sound-design parameter | Live performance acceptance criteria |
| Modulation | Every eligible continuous descriptor must be explicitly marked; excluded rows need a reason | MTX-05 descriptor-level matrix after registry |
| Host automation | No exposure inferred from UI, MIDI Learn or modulation; host flag and stable host mapping require Q-T12 | Approved exposure manifest and AU/VST3 validation plan |
| Preset/state | Each descriptor needs a clear persistence owner and migration semantics | Parameter/state lifecycle contract |
| FX | Excluded from this matrix; add seven R1 effects at M14 under DEC-056 | FX descriptor contract before M14 |

## 6. Blocking ambiguity register

| ID | Ambiguity | Current safe disposition | Required next authority |
|---|---|---|---|
| PC-A01 | Granular UI label “Spread” does not map unambiguously to a canonical control | Treat as unresolved display alias; do not create descriptor/ID | Owner/product clarification against Phase 4 UI |
| PC-A02 | Granular Pitch composite versus coarse/fine descriptor split | Preserve as composite candidate; do not assign IDs | Product semantics + Q-T12 descriptor design |
| PC-A03 | Ratio mode inputs and per-mode equations/ranges | Keep mode selector and continuous inputs separate; values TBD | GS-GRN-011 source refinement / Phase 3 technical contract |
| PC-A04 | Window PowAR Sides type and shape controls | Keep unresolved type where source is ambiguous | Requirements/spec refinement; engineering lifecycle for click-free updates |
| PC-A05 | Sampler Scan / Spawn Position meaning | Keep one candidate row but do not equate with Granular Scan | Sampler product-spec refinement |
| PC-A06 | Sampler Pan Spray lifecycle | Do not share Granular Pan Spray identity yet | Sampler behavior clarification |
| PC-A07 | Sample/loop boundaries as descriptor or sample-asset state | Structural state candidate; not continuous modulation | Phase 3 sample/state lifecycle and Q-T12 |
| PC-A08 | Shared Voice ownership (voice vs layer vs MPE zone) | Family-level shared behavior only; descriptor scopes unresolved | Phase 3 parameter/voice ownership contract |
| PC-A09 | ADSR curves and sub-oscillator quantize type | Hold continuous-vs-enum classification | Product-level control semantics |
| PC-A10 | Missing defaults/ranges/normalized mappings | Keep TBD; no guessed values | Requirement-backed product decision or engineering contract |
| PC-A11 | Update class, smoothing, active-instance behavior | Keep technical TBD unless a DEC fixes behavior | Phase 3 real-time/parameter lifecycle contract |
| PC-A12 | Q-T12 canonical IDs and host exposure | No IDs or host exposure approved | Explicit owner approval |
| PC-A13 | MTX-05 exact eligible destination set | Candidate-only | Q-T12 registry + row-level modulation review |
| PC-A14 | Exact MIDI Learn parameter list | Conditional only | Q-T12 automatable flags + GS-MID-003 |
| PC-A15 | FX descriptors | Excluded from current work | M14 under DEC-056 |

## 7. Completion status

- [x] Every candidate family from the current Granular, Sampler and Shared Voice inventory has a disposition row.
- [x] Modulation, MIDI Learn and host automation are treated independently.
- [x] Known product decisions and engineering-only unknowns are distinguished.
- [x] Cross-surface closure rules and blocking ambiguities are recorded.
- [ ] Owner review of the product-level ambiguity register.
- [ ] Close PC-A01, PC-A02, PC-A05, PC-A06 and PC-A09 where user-facing semantics need product decisions.
- [ ] Obtain Q-T12 owner/technical disposition before creating a canonical registry or assigning IDs.
- [ ] Generate and validate the canonical registry only after Q-T12.
- [ ] Complete MTX-05 and MIDI/host/UI/state cross-surface reconciliation against that registry.
- [ ] Add FX rows at M14, not earlier.

**Boundary:** documentation only. This matrix does not authorize parameter-ID publication, DSP/code changes, host prototypes, test execution, benchmarks, PR merge or release.
