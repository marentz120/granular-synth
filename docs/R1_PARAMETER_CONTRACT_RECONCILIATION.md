# R1 Parameter Contract Reconciliation — Granular, Sampler and Shared Voice

**Version:** 0.1 — documentation reconciliation proposal (2026-11-28)  
**Status:** Semantic reconciliation baseline; not a canonical parameter registry, Q-T12 approval, host-exposure approval, DSP contract or implementation authorization.  
**Branch:** `docs/r1-parameter-contract-reconciliation`  
**Authority:** `R1_ENGINE_PARAMETER_CANDIDATE_INVENTORY.md`, `R1_ENGINE_PARAMETER_COVERAGE_AUDIT.md`, `PARAMETER_ID_SPECIFICATION.md`, `GRANULAR_SYNTH_REQUIREMENTS.md`, `SAMPLER_SPECIFICATION.md`, `MODULATION_SPECIFICATION.md`, Phase 4 reachability and controller-target documents, DEC-017…056.

## 1. Purpose and disposition

This document reconciles the *meaning* and product-level classification of R1 controls across the Granular engine, Sampler engine and shared voice model. It establishes which concepts are engine-specific, which are candidates for a genuinely shared semantic descriptor, and which are not ordinary parameters.

It does **not** assign canonical string IDs, numeric host IDs, final ranges/defaults, smoothing constants, DSP update rates, host exposure or implementation data structures. Those remain gated by Q-T12 and the relevant engineering decisions.

### Reconciliation result

1. **One semantic identity only when behavior is truly identical.** Matching labels are insufficient. Meaning, unit, legal value domain, scope, persistence owner and update/lifecycle semantics must all match.
2. **Engine-specific controls remain separate.** In particular, Granular Pitch is not Sampler Playback Pitch; Granular Direction Probability is not Sampler Forward/Reverse; Granular Spray is not automatically Sampler Spray.
3. **Shared Voice is a common control family, not a promise of one descriptor for every row.** The same voice-level control may use one semantic identity across both engines only when its scope and behavior are identical.
4. **Derived values, structural state and actions are not ordinary writable continuous parameters.** Density is derived; sample/loop region boundaries are structural sample state pending the Phase 3 model; file operations and recording/Freeze actions are commands/state transitions.
5. **Modulation, MIDI Learn and host automation are separate capabilities.** None is inferred merely from a control being visible or continuous.

## 2. Canonical classification model

Every candidate must be assigned exactly one primary semantic class before a registry entry is considered:

| Class | Meaning | Examples | Default policy |
|---|---|---|---|
| Continuous value | A value over a defined numeric domain | Grain Rate, LPF Cutoff | Candidate for modulation; MIDI/host eligibility still explicit |
| Stepped value | Numeric value with discrete steps | Semitone transpose, clock division | Modulation only if a continuous interpretation is explicitly defined |
| Enum / mode | One of a finite set of named modes | Spawn Mode, Filter Routing | Exclude from continuous modulation by default |
| Boolean | On/off state | Voice Sync, Loop Release | Exclude from continuous modulation by default |
| Derived / read-only | Calculated from other state | Density = Rate × Size | Display only; no independent writable target |
| Structural state | Changes the identity or boundaries of an asset/region or prepared resource | Sample Start/Stop, Loop Start/End pending final ownership | Not a continuous modulation destination; host exposure requires explicit structural contract |
| Action / command | Requests an operation rather than setting a persistent value | Load Sample, Record Start/Stop, Freeze/Thaw, Panic | Not a parameter descriptor |

A control may have a UI affordance without being a parameter. A command may have MIDI/controller reachability without being MIDI Learn-mappable as a parameter.

## 3. Cross-engine identity rules

### 3.1 Shared semantic descriptor eligibility

A single descriptor may be shared by Granular and Sampler only when all of the following are true:

- Same user-visible meaning and effect on sound.
- Same value type, unit, legal range and normalization.
- Same ownership and scope (for example, per voice versus per layer).
- Same update boundary and lifecycle behavior for active and newly created voices.
- Same persistence and preset-recall semantics.
- Same modulation and automation meaning, if those capabilities are enabled.

If any condition differs or is not evidenced, retain separate engine-specific descriptors. A shared UI component or common implementation helper does not imply shared parameter identity.

### 3.2 Reconciled family matrix

| Family / concept | Granular disposition | Sampler disposition | Shared Voice disposition |
|---|---|---|---|
| Pitch | Engine-specific grain pitch; coarse/fine and pitch-spray semantics belong to Granular | Engine-specific playback pitch/speed; pitch changes playback rate and is not time-stretch | Shared transpose may be considered separately; do not alias either engine Pitch control to it |
| Position / Scan | Keep Position and Scan distinct: source/grain position versus scan multiplier/trajectory | Keep Sampler Scan/Spawn Position distinct until the Sampler contract fixes whether the control selects a start point, scan trajectory or both | Not a Shared Voice control |
| Spray | Granular Spray Amount and Polarity are engine-specific | Sampler Spray controls remain engine-specific until range, randomization point and lifecycle are shown identical | Not a Shared Voice control |
| Direction | Direction Probability is a Granular continuous candidate; do not reduce it to a Forward/Reverse toggle | Forward/Reverse is a Sampler playback mode candidate; distinct from Granular probability | Not a Shared Voice control |
| Pan (base) | Candidate shared voice/layer concept only if its scope and mapping match Sampler | Candidate shared voice/layer concept only if its scope and mapping match Granular | Keep one base-pan identity only after exact scope and ownership are confirmed |
| Pan Spray | DEC-053 defines Uniform/Centre Weighted distribution and per-grain spawn sampling for the approved behavior; Sampler lifecycle still requires explicit confirmation | Keep Sampler Pan Spray as an engine-specific candidate until the same per-playback-voice/per-grain sampling semantics are confirmed | Do not fold Pan Spray into base Pan |
| Mid-Side Width | Granular/layer spatial control | No Sampler control is established by current R1 evidence | Not shared |
| Grain Rate / Size / Density | Rate and Size are independent Granular controls; Density is derived/read-only (Rate × Size) | Not applicable | Not shared |
| Grain windows, trigger, clock, Voice Sync, Spawn Mode, Local Pitch, grain stealing, normalization | Granular-only controls, governed by GS-GRN requirements and DEC-044…055 | Not applicable | Not shared |
| Interpolation Quality | Granular interpolation selector; Q-T14 governs technical default/mode details | Sampler interpolation selector; high-quality polyphase/windowed-sinc option is required by GS-SMP-003 | Separate engine-specific quality contracts |
| Glide / Always Glide | Shared Voice candidate | Shared Voice candidate | One descriptor only if both engines use the same voice-level glide behavior and scope |
| Velocity Sensitivity / Curve | Shared Voice candidate | Shared Voice candidate | Same semantic control family; mapping and scope remain to be confirmed |
| Pitch Bend Range | Shared Voice/MIDI behavior candidate; preserve DEC-038 MPE per-note range of 48 semitones | Same candidate | Host/MIDI representation remains technical; do not conflate MPE per-note range with a user-editable global range |
| Transpose | Shared Voice candidate only for voice-level transpose | Shared Voice candidate only for voice-level transpose | Keep semitone and cents components distinct if their resolutions/domains differ |
| Four ADSR envelopes | Shared Voice family: Pitch, Filter, Amp, Aux | Same Shared Voice family | One semantic envelope/stage identity across engines only if voice scope and behavior are identical; envelope identity is part of the semantic key |
| LPF / HPF, routing, slope, resonance, bypass, key tracking | Shared Voice family | Shared Voice family | Same filter semantics may share identity; LPF and HPF, and their individual attributes, must never collapse into one descriptor |
| Sub-Oscillator | Shared Voice candidate | Shared Voice candidate | DEC-054 fixed sine and −1/−2 octave options; level/balance domains remain open |

### 3.3 Explicit non-aliases

The following pairs must not be merged merely because the UI or benchmark uses similar labels:

- Granular Pitch ↔ Sampler Playback Pitch.
- Granular Direction Probability ↔ Sampler Forward/Reverse.
- Granular Spray Amount ↔ Sampler Spray Amount before semantic equivalence is evidenced.
- Granular Position ↔ Granular Scan.
- Base Pan ↔ Pan Spray Amount.
- Grain Density display ↔ writable Rate or Size.
- Sample/Loop boundaries ↔ ordinary continuous modulation controls.
- MIDI CC input events (for example Sustain CC64) ↔ user-editable parameter descriptors.

## 4. Shared Voice contract boundaries

The following families belong to the common voice domain in the product model. Their detailed descriptors remain separate rows for each independently controllable attribute:

- Glide Time and Always Glide.
- Velocity Sensitivity and Velocity Curve.
- Pitch Bend Range and Transpose (semitone and cents components where applicable).
- Four envelopes: Pitch, Filter, Amp and Aux; each has Attack, Decay, Sustain and Release, plus its own applicable curve/amount/invert controls.
- LPF and HPF, each with Cutoff, Resonance and Slope; plus Filter Routing, Filter Bypass and Filter Key Tracking.
- Sub-Oscillator Frequency, Level, Poly Balance and Quantize.

Product facts already fixed remain authoritative:
- ADSR Attack/Decay/Release time domain: 0.1 ms–45 s (DEC-051); Sustain is a level, not a time.
- Filter chain/routing and slope choices: DEC-052.
- Sub-oscillator: fixed sine; selectable −1 or −2 octaves; no waveform selector (DEC-054).
- MPE per-note pitch-bend range: 48 semitones (DEC-038).

Do not infer defaults, taper, resonance range, smoothing, filter algorithm, voice-versus-layer storage, host representation or active-voice update timing from these product facts.

## 5. Parameter lifecycle and ownership contract

For every future descriptor, distinguish these axes rather than compressing them into a single “scope” field:

| Axis | Required question | Allowed disposition at this stage |
|---|---|---|
| Engine applicability | Granular, Sampler, both, or neither? | Explicit set; “both” requires semantic proof |
| Value owner | Voice, layer patch, sample asset/region, performance state, global state? | Product-level owner where known; otherwise TBD |
| Evaluation scope | Per voice, per grain, per layer, per sample, global? | Must not be inferred from UI selection |
| Persistence | Saved in patch, sample asset, performance set, transient state, or not persisted? | Source-backed or TBD |
| Activation/update | Immediate, next note, next grain spawn, next scheduler boundary, prepared-state swap, or command boundary? | Record only approved behavior; otherwise engineering gate |
| Lifetime | Existing voices/grains, future voices/grains, or both? | Explicit where a decision exists; otherwise TBD |
| Reset/recovery | What happens on preset recall, engine switch, sample replacement, panic and state restore? | Must be specified before implementation if behavior is observable |

Known lifecycle constraints that must be preserved:
- Grain Pan Spray samples per grain at spawn and retains pan for that grain lifetime (DEC-053).
- One-Shot stops new grain spawning after one scan cycle; existing grains finish their envelopes (DEC-044).
- Voice Sync mode changes apply at a valid scheduler boundary without restarting/truncating existing grains (DEC-055).
- Sampler sample/loop boundary updates that are specified as next-note changes must not be silently changed to live modulation.
- Freeze/recording/sample loading are state/command workflows, not parameter-value changes.

## 6. Capability eligibility rules

The final registry must carry independent decisions for `modulatable`, `automatable` and `midiMappable`. These flags are not interchangeable.

### 6.1 Modulation

- Continuous numeric descriptors are candidates, not automatically approved destinations.
- Enum, boolean, structural-state and action rows are excluded from continuous modulation by default.
- Derived/read-only values such as Density are not independent destinations.
- A descriptor enters MTX-05 only after its identity, scope, range and behavior are reconciled.
- FX descriptors are excluded from this task and remain staged for M14 under DEC-056.

### 6.2 MIDI Learn / manual mapping

- MIDI Learn targets a named, eligible parameter descriptor or a separately defined controller action; it does not target arbitrary UI labels.
- Existing controller-only performance requirements remain separate from the general MIDI Learn target list.
- A target's explicit layer/voice scope must not depend on current UI focus.
- Incoming MIDI messages such as Sustain CC64 are input behavior, not duplicate user parameter targets.
- Enum/boolean mapping may be supported only when its target behavior and mapping class are explicitly specified.

### 6.3 Host automation

- No host exposure is approved by this reconciliation.
- Q-T12 remains the gate for stable canonical IDs, numeric host IDs, exposure policy and migration rules.
- UI visibility, continuous type, MIDI Learn eligibility or modulation eligibility does not by itself imply host automation.
- Any future exposed descriptor must preserve semantic parity across Standalone, AU and VST3 and have explicit persistence/migration behavior.

## 7. Required descriptor information before registry generation

The semantic contract should be complete before the Q-T12 registry is generated. At minimum, each candidate row needs:

1. Semantic name and concise definition.
2. Primary class (continuous, stepped, enum, boolean, derived, structural or action).
3. Unit and source-backed legal domain/enum values.
4. Default value with an authoritative source, or explicit TBD.
5. Engine applicability.
6. Value owner and evaluation scope as separate fields.
7. Persistence owner.
8. Update boundary and lifetime behavior, or explicit engineering TBD.
9. Independent modulation, host-automation and MIDI-mapping dispositions (eligible / excluded with reason / unresolved).
10. UI and controller target references.
11. Requirement and decision traceability.
12. Unresolved questions and the authority required to close each one.

The existing proposed schema in `PARAMETER_ID_SPECIFICATION.md` is a useful Phase 3 proposal, but it must not be treated as approved. Its proposed ID grammar and numeric host-ID ranges remain unapproved.

## 8. Reconciliation backlog and closure gates

| ID | Work item | Current disposition | Closure evidence / gate |
|---|---|---|---|
| PC-01 | Granular/Sampler semantic non-aliases | Reconciled in this document | Confirm against source requirements during owner review |
| PC-02 | Shared Voice family boundaries | Reconciled at family level | Resolve per-attribute scope, applicability and lifecycle in Phase 3 |
| PC-03 | Base Pan vs Pan Spray identity | Kept separate | Confirm base-pan scope/ownership; Sampler Pan Spray lifecycle remains open |
| PC-04 | Position vs Scan semantics | Kept distinct for Granular; Sampler Scan/Spawn Position remains unresolved | Sampler specification refinement |
| PC-05 | Sample/loop boundary ownership | Structural sample-region state candidate, not continuous parameter | Q-T12 / Phase 3 sample-and-state lifecycle contract |
| PC-06 | Density and command exclusions | Reconciled | Preserve derived/read-only and action/state classification |
| PC-07 | Modulation eligibility | Rules reconciled; rows not approved | Descriptor-by-descriptor MTX-05 matrix after Q-T12 |
| PC-08 | MIDI Learn target eligibility | Rules reconciled; final target list not approved | Registry-to-controller catalogue reconciliation |
| PC-09 | Host automation | Remains open | Owner disposition of Q-T12 and host capability evidence |
| PC-10 | Ranges, defaults, normalized mappings and response curves | Not resolved where source evidence is absent | Source-backed product decision or engineering contract; no invented values |
| PC-11 | Update class, smoothing and active-instance behavior | Not resolved unless an existing DEC specifies behavior | Phase 3 technical contract |
| PC-12 | FX parameter contract | Excluded from this task | M14, after core parameter model; DEC-056 |

### Exit criteria for this reconciliation task

- [x] Engine-specific versus Shared Voice families classified at semantic level.
- [x] Known non-aliases explicitly recorded.
- [x] Derived, structural and action/state concepts separated from ordinary parameters.
- [x] Modulation, MIDI Learn and host automation eligibility separated.
- [x] Technical and source-evidence unknowns retained as explicit gates.
- [ ] Owner review of the semantic classification.
- [ ] Follow-up reconciliation of Sampler Scan/Spawn Position, Sampler Pan Spray lifecycle and sample/loop boundary ownership.
- [ ] Q-T12 disposition before canonical IDs or host numeric IDs are assigned.
- [ ] Descriptor-level MTX-05 and cross-surface coverage after the registry exists.

## 9. Non-goals and safety boundary

This document does not:
- Approve Q-T12, canonical ID grammar, numeric host IDs or public automation exposure.
- Invent numeric ranges, defaults, normalized curves, smoothing constants or control-rate behavior.
- Change any approved R1 feature scope or previously approved DEC.
- Authorize DSP, production code, UI implementation, host prototypes, benchmarks, test execution, PR merge or release.
- Close MTX-05 or claim 100% parameter coverage.
- Include FX; DEC-056 assigns FX contract closure to M14.

**Recommended next task:** use this semantic baseline to prepare a row-level descriptor disposition table for the unresolved Granular/Sampler/Shared Voice candidates, then submit the remaining product-level ambiguities for owner review. Keep Q-T12 and all engineering-only fields gated.


## Companion artifact

`R1_DESCRIPTOR_DISPOSITION_MATRIX.md` provides the row-level disposition for each current R1 Granular, Sampler and Shared Voice candidate, including provisional type/scope, separate modulation/MIDI Learn/host-automation treatment, and explicit blockers. It is a candidate review matrix, not the Q-T12 registry or approval to expose parameters.