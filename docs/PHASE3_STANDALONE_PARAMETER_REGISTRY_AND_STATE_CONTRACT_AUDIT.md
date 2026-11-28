# Phase 3 Standalone Parameter Registry and State Contract Audit

**Version:** 0.1 — DEC-043-scoped parameter-domain refinement (2026-11-28)  
**Status:** Proposed contract for owner review; no parameter ID grammar, value range, UI design, MIDI mapping table or plugin host ID is approved.  
**Scope:** macOS Standalone R1 parameter domain. AU/VST3 host automation exposure and numeric host-ID allocation are deferred until the Standalone readiness gate.  
**Authority:** GS-PLT-004, GS-MOD-001…009, GS-MID-003/008, GS-PRS-001…009, DEC-021/031/036/043, Q-T12, IF-02/03/04/08/09.

## 1. Executive recommendation

Adopt one immutable, framework-independent **canonical string-ID registry** as the semantic source of truth for all Standalone parameter consumers: UI, DSP, modulation, MIDI Learn/manual mapping, presets/projects, undo/redo and deterministic tests.

Retain the proposed grammar from PARAMETER_ID_SPECIFICATION.md as the leading candidate:

`gs.<scope>.<index>.<domain>.<parameter>`

Examples:
- `gs.global.0.transport.tempo`
- `gs.layer.1.grain.size`
- `gs.layer.4.filter.lpf.cutoff`
- `gs.layer.2.mod.lfo.1.rate`
- `gs.performance.0.fill.amount`

The registry must be immutable after startup. Runtime values are separate mutable state with explicit writer/ownership rules. Display names, UI order, object addresses, array indices, localized strings and registration order must never define identity.

**Standalone-first consequence:** canonical string IDs are needed now for internal consistency and persistence. Numeric AU/VST3 host IDs, host parameter trees, automation gestures and host exposure policy are not active work under DEC-043. Do not allocate or publish numeric host IDs as a side effect of the Standalone registry work. Preserve the historical proposal in PARAMETER_ID_SPECIFICATION.md for later review.

## 2. Identity rules

1. IDs are ASCII lowercase, dot-separated and invariant.
2. Scope and indices are explicit; layer and LFO indices are one-based, singleton/global scopes use index zero.
3. An ID names a semantic parameter, not its current display label or implementation class.
4. A display-name rename does not change identity.
5. A semantic change that changes the meaning or units of a stored value requires a new ID plus an explicit migration.
6. Removed IDs are tombstoned and never reused.
7. No generated hash is an identity. If a compact runtime key is needed, derive it at registry-build time but retain and validate the canonical string.
8. Registry order is not identity. Sorting or inserting descriptors must not change any existing ID.
9. Structural actions (load sample, change engine, freeze, save, reset, device selection) are commands, not continuous parameters; they must not be smuggled into the numeric parameter namespace.

The exact grammar and final parameter inventory remain Q-T12 owner-review items.

## 3. Descriptor contract

Every parameter descriptor should contain:

| Field | Contract |
|---|---|
| canonicalId | Stable semantic string ID |
| scope | Global, layer, voice, performance or sequencer |
| type | Continuous, boolean, enum or trigger only where a trigger is genuinely a value; structural commands are excluded |
| unit | Explicit unit or dimensionless |
| plainRange / enumValues | Valid domain; finite and non-empty |
| defaultValue | Valid plain-unit default within the domain |
| normalizedMapping | Total, deterministic normalized↔plain conversion where applicable |
| responseCurve | Linear/log/custom mapping identifier and version |
| smoothingClass | Audio, Control, Spawn, Stepped or Structural; Structural parameters are not ordinary continuous value events |
| modulatable | Whether the modulation matrix may target this parameter |
| midiMappable | Whether MIDI Learn/manual mapping may target this parameter |
| performanceCritical | Metadata for live-performance discoverability, not a new identity namespace |
| semanticVersion | Version of the parameter's meaning/range/conversion |
| deprecated | Tombstone state; never reuse the ID |

Descriptor metadata must be immutable. Current parameter values, automation ramps and modulation outputs live in runtime storage and must not mutate registry descriptors.

## 4. Runtime update and real-time ownership

- UI, MIDI input, sequencer, state restore and background preparation produce typed parameter/structural commands through bounded queues.
- Commands carry canonical ID or a registry-resolved compact key, value, source, generation and sample offset where applicable.
- Resolve/validate IDs before publication where possible; unknown IDs are rejected or ignored with a compatibility diagnostic off the render thread.
- Audio thread owns the render-time parameter state for each DSP destination. Other threads do not mutate it directly.
- Audio-rate and control-rate destinations use the declared smoothing/interpolation class. A control-rate event must not accidentally become a block-rate UI update.
- Same-offset event ordering must be deterministic across MIDI, sequencer, UI and automation sources; the precedence contract remains linked to the transport/event-order gate.
- No string allocation, map lookup with unbounded behavior, descriptor mutation, lock, logging or UI callback occurs in the audio callback. Resolve canonical strings to compact immutable registry indices during non-RT setup.
- Structural changes (sample replacement, engine switch, project restore) use IF-03 prepared immutable payloads and safe-point publication, not direct parameter writes.

## 5. MIDI Learn and mapping behavior

- MIDI mapping records reference canonical string IDs, not numeric host IDs or display labels.
- Only descriptors with `midiMappable=true` may be selected by MIDI Learn/manual assignment.
- A mapping record includes input kind (CC/Note/NRPN as supported by the MIDI specification), channel policy, source identity/scope and target canonical ID.
- Mapping resolution is performed before the audio event is enqueued; the render thread receives a compact target key and normalized/plain value.
- Invalid, deprecated or missing target IDs are retained as a recoverable mapping error or explicitly disabled; never silently retarget to another parameter.
- MIDI mappings remain distinct from parameter identity and may be user/project scoped according to the approved persistence policy.
- DEC-021 controller-only operation remains a requirement: no UI-only parameter is presumed accessible merely because it has a widget.
- Structural commands and native protocol actions are not parameter descriptors. The operation-to-target classification, action-key rules and planned controller fixtures are maintained separately in [PHASE3_STANDALONE_CONTROLLER_ACTION_MAPPING_AUDIT.md](PHASE3_STANDALONE_CONTROLLER_ACTION_MAPPING_AUDIT.md); this does not approve physical MIDI assignments or a command wire schema.

## 6. Preset, project, undo and migration contract

- Persist canonical IDs with plain values (or a versioned compact form that losslessly maps to canonical IDs).
- Preset/project loading resolves IDs against the immutable registry before publishing a candidate state.
- Unknown IDs do not corrupt known values; emit a compatibility report outside the audio callback.
- Missing values receive the documented default for the source schema version, then pass through explicit migration.
- A range/unit/semantic change must not reinterpret an old value silently.
- Undo/redo records semantic parameter identity and prior/new values; it must not depend on a widget address or descriptor array position.
- Project snapshots and preset snapshots use the same parameter semantics, while project-only state (transport position, recordings, Freeze, device preferences) remains in its own declared domain.
- A failed restore or memory-admission rejection preserves the last valid active runtime.

## 7. Registry validation suite (planned)

| ID | Fixture | Required assertion |
|---|---|---|
| PAR-01 | Full R1 descriptor inventory load | Every required parameter has exactly one canonical ID and valid descriptor |
| PAR-02 | Duplicate string ID | Registry build fails before app activation |
| PAR-03 | ID grammar/index validation | Invalid case, scope, index or separator is rejected |
| PAR-04 | Reorder/insert descriptor rows | All existing IDs and persisted mappings remain unchanged |
| PAR-05 | Display-name localization/rename | Canonical IDs and stored values remain unchanged |
| PAR-06 | Unit/range/default validation | Defaults and enum values are in range; conversions are finite and total |
| PAR-07 | Normalized/plain round-trip | Boundary and representative values round-trip within declared tolerance |
| PAR-08 | NaN/Inf/out-of-range/unknown enum | Deterministic reject/clamp policy; no invalid DSP value |
| PAR-09 | State save/reopen | All known parameter values and semantic versions round-trip |
| PAR-10 | Unknown/deprecated ID migration | Known values survive; unknown IDs produce a compatibility report; no retargeting |
| PAR-11 | MIDI Learn mapping | Only eligible parameters selectable; mapping resolves to canonical ID |
| PAR-12 | Parameter update under load | Bounded queue behavior and deterministic same-offset event ordering |
| PAR-13 | Audio-thread instrumentation | No string allocation, blocking lookup, lock, logging or descriptor mutation in render |
| PAR-14 | Undo/redo | Restores semantic values by canonical ID after descriptor reordering |
| PAR-15 | Structural command separation | Engine/sample/device actions are not exposed as continuous parameter values |

These fixtures are design only; they are not executed tests or formal AC pass records.

## 8. Decision boundary and open gates

The R1 source-family reconciliation is maintained in [PHASE3_R1_PARAMETER_FAMILY_INVENTORY_AND_QT12_COMPLETENESS_AUDIT.md](PHASE3_R1_PARAMETER_FAMILY_INVENTORY_AND_QT12_COMPLETENESS_AUDIT.md). A reviewable candidate inventory exists in [PHASE3_R1_PARAMETER_DESCRIPTOR_MANIFEST_CANDIDATE.md](PHASE3_R1_PARAMETER_DESCRIPTOR_MANIFEST_CANDIDATE.md): 219 numbered entries comprising 218 parameter-descriptor candidates plus one controller alias. Candidate-row classifications are 97 modulation YES / 101 NO / 20 OPEN / 1 N/A alias and 20 MIDI YES / 1 NO / 198 OPEN; these are not final unique/expanded/destination/MIDI-target counts. Sampler/cross-engine aliases are reconciled in `PHASE3_QT12_SAMPLER_AND_CROSS_ENGINE_ALIAS_RECONCILIATION.md`; Position/Pan scope is refined in `PHASE3_QT12_PERFORMANCE_POSITION_AND_SPATIAL_SCOPE_AUDIT.md`. PREG-01…15 remain design fixtures indexed in `PHASE5_TEST_DESIGN_BACKLOG.md` §22.

| Topic | Recommendation | Current status |
|---|---|---|
| Canonical string IDs | Use proposed stable grammar for the Standalone domain | Owner review required under Q-T12 |
| Immutable descriptor schema | Adopt §3 as the shared registry contract | Proposed; no implementation audit |
| Runtime parameter ownership | Audio owns render state; non-RT commands publish bounded updates | Consistent with IF-02/03; requires implementation proof |
| MIDI mapping identity | Canonical string IDs; never display labels or host numeric IDs | Proposed, consistent with DEC-021 |
| Preset/project persistence | Persist semantic IDs and plain values with versioned migration | Proposed; align with state-container decision |
| Numeric host IDs | Do not allocate in the active Standalone-only phase | Deferred under DEC-043; review when AU/VST3 resumes |
| Host automation exposure | Do not make host-exposure choices now | Deferred under DEC-043 and owner Q-T12 review |

## 9. Explicit non-claims

This audit does not approve the final ID grammar, enumerate the complete R1 parameter set, allocate numeric host IDs, decide the exact parameter count, finalize every value range/curve/smoothing constant, implement the registry, authorize AU/VST3 work or claim test completion.

**Recommended disposition:** approve the Standalone canonical-ID/domain boundary as the working architecture direction; keep the irreversible public host-ID and host-exposure decisions deferred until the plugin phase resumes and the owner reviews the complete generated inventory.
