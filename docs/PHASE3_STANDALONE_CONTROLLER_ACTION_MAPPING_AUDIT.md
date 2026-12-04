# Phase 3 Standalone Controller Action Mapping Audit

**Version:** 0.1 — DEC-016/021 operation-to-control reconciliation (2026-11-28)  
**Status:** Proposed architecture/traceability contract; no physical CC/Note/NRPN assignments, mapping-count limit, wire format or UI workflow is approved.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 host MIDI, host automation and format-specific controller routing remain deferred.  
**Authority:** DEC-016/019/020/021/033/034/039/042/043; GS-MID-001…008; GS-SEQ-001…012; GS-CHD-004; GS-SMG-021; `LIVE_PERFORMANCE_SPECIFICATION.md`; `MIDI_SPECIFICATION.md`; Q-T12; IF-02/03/04/08/09.

## 1. Purpose and governing boundary

The approved product requirement is operation-level: every essential live-performance operation, including all sequencer functions and editing, must be reachable from a generic class-compliant MIDI controller without a computer keyboard or mouse (DEC-016/019/021; GS-MID-008).

This audit supplies the missing traceability layer between that operation set and the parameter/action domains. It does **not** assign physical controller numbers or decide the final mapping UI.

Three target classes must remain distinct:

1. **Parameter target** — a stored, typed value addressed by a candidate semantic parameter identity. MIDI Learn/manual mapping may target it only when the final registry marks it `midiMappable`.
2. **Command/action target** — an operation such as Freeze, pattern navigation, chord capture or undo. It is not a continuous parameter and must not be inserted into the parameter descriptor count merely to make it controller-reachable.
3. **Native MIDI/protocol target** — note/expression, Program Change, channel-mode and clock messages interpreted by the MIDI/transport subsystem. These retain their protocol semantics and are not ordinary parameter descriptors.

The action keys below are review identifiers only. They are not canonical parameter IDs, MIDI message numbers, persisted IDs or public API symbols.

## 2. Input and mapping constraints inherited from approved product scope

- Baseline controller support is generic class-compliant MIDI; no named-controller template or R1 MIDI feedback is required (DEC-021).
- MIDI Learn/manual assignment supports CC, channel and Note mapping. Incoming 7-bit CC, paired 14-bit CC and NRPN are supported by the MIDI specification; exact pairing, timeout, scaling and precedence remain protocol details.
- Program Change recalls only an explicitly assigned item in the active performance bank; an unmapped program value is ignored (DEC-033). Preset recall must not replace or stop the active Pattern.
- Mapping records target semantic parameter IDs, not display labels or UI positions. The exact record wire format and maximum simultaneous mapping count remain open.
- Global and preset-specific mapping scopes are described in `LIVE_PERFORMANCE_SPECIFICATION.md` §4. Their override/recall workflow is a Phase 4/5 design direction, not an approved persistence schema.
- Soft takeover applies to value mappings where physical and software values can disagree. It is not meaningful for edge-triggered commands.
- No physical CC, Note, NRPN or channel number is assigned in this document.

## 3. Operation-to-target matrix

| Review key | Essential operation | Target class | Candidate target / requirement | Mapping and behavior boundary |
|---|---|---|---|---|
| CAM-P01 | Preset/patch recall | Native protocol | Program Change; GS-PRS-002, GS-MID-005; DEC-033 | Resolve through the active performance-bank slot map. Ignore unassigned program values. Preserve the currently active Pattern. |
| CAM-P02 | Layer mix level | Parameter | `layer.mix.output_level`; GS-SEQ-009 | Four independently addressable layer targets. Exact range, units and value curve remain OPEN. |
| CAM-P03 | Per-layer position/performance controls | Parameter | `layer.spatial.pan`, `grain.source_position`, `grain.scan.rate`, `grain.scan.position`; GS-GRN-004/009, GS-SEQ-009 | Candidate keys only. Do not merge layer pan, grain pan, source position and scan position without semantic-equivalence evidence. |
| CAM-P04 | Play/drone mode per layer | Parameter candidate | `performance.layer.play_drone`; GS-SEQ-008/011 | Four layer targets. Exact enum/state encoding remains OPEN; do not create a second command identity for the same stored state. |
| CAM-P05 | Panic | Command + native channel-mode | GS-MID-006; `MIDI_SPECIFICATION.md` §8 | Must be reachable in one controller gesture. All Notes Off (normal release) and All Sound Off (immediate silence) remain distinct protocol operations. The exact Panic composition/order is not selected here. |
| CAM-P06 | Macro control (up to ten per layer patch) | Parameter | `macro.value`; GS-MOD-008; DEC-031/036 | Ten semantic macro positions per patch. Base value is shared per layer patch; per-voice modulation contributions remain separate. Mapping destinations/assignments are mapping state, not additional macro-value descriptors. |
| CAM-P07 | Core eight-knob engine section per layer | Parameter group | GS-UI-002 | Eight controls per active layer/engine are required by the product workflow. Exact eight semantic controls and their Granular/Sampler differences must be sourced from the approved UI/product specification; this audit does not invent them. |
| CAM-P08 | Scan and pitch performance controls | Parameter | `grain.scan.rate`, `grain.scan.position`, `grain.pitch.coarse`, `grain.pitch.fine`, `sampler.playback_speed_pitch`; GS-GRN-009/010, GS-SMP-001 | Candidate targets only. Granular/Sampler equivalence and layer/voice addressing remain to be reconciled. |
| CAM-A01 | Chord hold/record | Command + structured state | `chord.capture`; GS-CHD-004 | Capture/hold operation and captured chord-note payload are not continuous parameter values. Press/release and cancellation semantics remain to be specified. |
| CAM-A02 | Sequencer transport | Command / native transport | GS-SEQ-001…012; DEC-019/039 | Start, Continue and Stop retain DEC-039 semantics. The sequencer has one shared transport; no per-layer transport action is introduced. |
| CAM-A03 | Pattern selection and chain/navigation | Command + structured pattern state | `sequencer.navigation`; GS-SEQ-004 | Pattern selection/chain order are commands and ordered state, not a continuous parameter. Exact navigation gestures remain Phase 4/5. |
| CAM-A04 | Step/event editing and event/layer assignment | Command + structured event state | `sequencer.edit_commands`, `sequencer.event_data`; GS-SEQ-001…012 | The full approved sequencer editing surface must be reachable. Event pitch, locks, modulation lanes and layer assignment remain event/pattern data, not ordinary descriptors by default. |
| CAM-P09 | Fill toggle and intensity | Parameter | `performance.fill.enabled`, `performance.fill.intensity`; GS-SEQ-011 | Fill enabled is latched; intensity is continuous. Exact intensity range/transform remains OPEN. |
| CAM-P10 | Layer mute | Parameter candidate | `layer.mix.mute`; GS-SEQ-008/011 | Immediate layer mute is distinct from event mute. Resolve descriptor-versus-command representation once; never register both as duplicate semantic targets. |
| CAM-A05 | Event mute | Command / event state | GS-SEQ-011 | Targets the selected event/step context, not the layer mute value. Exact selection and persistence semantics remain tied to the sequencer editing contract. |
| CAM-A06 | Per-layer Freeze and thaw | Stateful command | `freeze.commands`; GS-SMG-021; DEC-042 | Four independent layer actions. Freeze is Source Snapshot; thaw crossfades back to the prior live/rolling source. No numeric capture/crossfade limit is inferred. |
| CAM-A07 | Global Freeze and thaw | Stateful command | `freeze.commands`; GS-SMG-021; DEC-020/042 | One user action addresses all four layers. Mixed preparation-failure behavior remains owner-gated by AC-AUD-028; this mapping does not choose successful-subset or all-or-nothing. |
| CAM-A08 | Pattern draft/save/undo/redo | Command / transaction | `sequencer.edit_commands`; GS-SEQ-012 | Draft, save, undo and redo are explicit editing transactions. They must not be represented as writable numeric parameters. |
| CAM-A09 | MIDI Learn entry/exit and confirmation | Command / mapping mode | GS-MID-003; GS-UI-007; DEC-016/021 | Learn-mode entry/exit and confirmation must not force keyboard/mouse use during a set where the operation is needed. Creating/editing the mapping list may remain a setup-time UI workflow as stated in Live Performance §8. |
| CAM-A10 | Recall saved mapping set | Command / mapping state | GS-MID-008; MIDI Specification §4; Live Performance §8 | A mapping set needed mid-performance must be recallable from a controller. Mapping scope/override behavior remains proposed, not a persisted schema decision. |

### 3.1 Additional parameter candidates do not automatically become performance mappings

The 217-row candidate descriptor manifest contains many other controls. Their presence in the registry candidate does not itself make them essential live-performance mappings. In particular, the unresolved MIDI eligibility set must not be promoted wholesale. Only product-required performance controls and descriptors explicitly approved as mappable should be exposed to Learn/manual assignment.

The `layer.mix.mute` and `performance.layer.play_drone` rows are currently candidate parameter descriptors. The action matrix points to their semantic endpoints but does not authorize duplicate action IDs or settle their final descriptor representation.

## 4. Dispatch, ownership and real-time boundary

The following is a proposed implementation contract consistent with IF-02/03/04/08/09 and the Standalone parameter-registry audit:

1. **Message/UI and MIDI-configuration context:** create/edit mappings, resolve canonical string IDs, validate target eligibility, detect conflicts, apply soft-takeover state and prepare immutable mapping snapshots.
2. **MIDI ingress context:** parse bounded MIDI messages and protocol state (including paired 14-bit CC/NRPN and MPE identity); reject incomplete/stale protocol sequences according to the MIDI lifecycle contract.
3. **Pre-render dispatch:** resolve a mapping against the active immutable mapping generation. Convert a parameter mapping to a compact registry key plus value/sample offset; convert an action mapping to a bounded typed action code plus bounded payload/sample offset.
4. **Audio/render thread:** consume bounded, already-validated events. It must not parse strings, search mutable maps, allocate, lock, log, call UI/host callbacks or perform persistence. Structural actions that need preparation use an immutable prepared payload and safe-point publication rather than direct object mutation.
5. **Generation changes:** mapping snapshots and prepared action payloads must be associated with the state generation that created them. A stale mapping/action must not be applied to a newer restored/reconfigured state. Exact generation handoff follows the existing lifecycle contracts; this document adds no new queue topology or capacity.
6. **Overload:** no unbounded retry or blocking back-pressure is permitted on the render thread. Per-action drop/coalesce/reject behavior and queue capacities remain explicit technical decisions; do not assume that parameter coalescing is valid for commands such as Panic, Freeze or undo/redo.

No new thread, queue capacity, callback API, event ordering priority or allocation budget is selected here.

## 5. Planned validation fixtures

These are design fixtures only; they do not add AC identifiers or claim test execution.

| Fixture | Scenario | Required assertion |
|---|---|---|
| CAM-T01 | Complete essential-operation inventory | Every operation in Live Performance §1 has one explicit parameter, command or protocol target and source requirement. |
| CAM-T02 | Parameter/action separation | No structural command or event payload is counted as an ordinary parameter descriptor. |
| CAM-T03 | Parameter eligibility | Learn/manual mapping rejects descriptors not explicitly marked MIDI-mappable. |
| CAM-T04 | Layer addressing | Four-layer targets resolve independently; same-channel MIDI delivery still follows DEC-034 to all matching layers. |
| CAM-T05 | Macro context | Ten macro values per layer patch remain distinct from mapping assignments and per-voice modulation contributions. |
| CAM-T06 | Program Change | Explicit active-bank assignment recalls the intended preset; unassigned values are ignored; active Pattern is preserved. |
| CAM-T07 | Panic | One controller gesture reaches the approved panic behavior; All Notes Off and All Sound Off are not conflated. |
| CAM-T08 | Sequencer editing | Transport, navigation, event/layer assignment, draft/save/undo/redo remain controller-reachable and preserve event/pattern state semantics. |
| CAM-T09 | Fill and mute | Fill remains latched/continuous as specified; layer mute and event mute address distinct targets. |
| CAM-T10 | Freeze | Per-layer and global commands preserve DEC-042; AC-AUD-028 failure behavior is tested only after owner resolution. |
| CAM-T11 | Learn and mapping recall | Learn entry/exit/confirmation and saved mapping-set recall can be performed without a keyboard/mouse when required mid-set. |
| CAM-T12 | Mapping conflict and recovery | Conflicting mappings are surfaced and recovered without silent retargeting; soft takeover applies only to value mappings. |
| CAM-T13 | Stale mapping generation | A mapping/action prepared for an old project/runtime generation is rejected after generation change. |
| CAM-T14 | Render-thread instrumentation | Dispatch causes no allocation, blocking lookup, lock, logging, persistence or UI callback in the render callback. |
| CAM-T15 | Bounded overload | Queue saturation has deterministic, action-class-specific behavior; commands are not silently coalesced as if they were scalar parameter values. |

## 6. Unresolved items retained (no owner decision inferred)

- Exact physical CC/Note/NRPN assignments and maximum simultaneous mappings.
- Exact mapping-record wire schema and conflict precedence.
- Final parameter eligibility after Q-T12 alias/scope reconciliation.
- Whether layer mute is represented as a boolean descriptor or a dedicated command endpoint (one semantic target only).
- Exact eight controls in the GS-UI-002 engine section.
- Chord capture/hold press-release/cancel semantics.
- Panic composition and ordering across All Notes Off, All Sound Off and Reset Controllers.
- Sequencer action taxonomy and controller navigation gestures.
- Mapping-set global/preset override and recall persistence behavior.
- Queue capacities and overload policy for non-coalescible commands.
- AC-AUD-028 mixed Global Freeze preparation failure policy.
- AU/VST3 host MIDI and automation exposure: deferred under DEC-043; no host IDs or format-specific controller contract is created.

## 7. Traceability and disposition

- Product operation baseline: `LIVE_PERFORMANCE_SPECIFICATION.md` §1/§8.
- MIDI input/mapping/protocol baseline: `MIDI_SPECIFICATION.md` §§1–9.
- Descriptor eligibility and real-time ownership: `PHASE3_STANDALONE_PARAMETER_REGISTRY_AND_STATE_CONTRACT_AUDIT.md` §§3–5.
- Candidate parameter rows and excluded command/state items: `PHASE3_R1_PARAMETER_DESCRIPTOR_MANIFEST_CANDIDATE.md` §§2–4.
- Readiness gate: SG-09 (controller-only performance), SG-08 (parameter registry), SG-06 (MIDI lifecycle).
- Acceptance linkage: GS-MID-008, GS-SEQ-001…012, GS-CHD-004, GS-SMG-021 and their existing R1 acceptance rows.

**Disposition:** This closes a documentation-level operation-to-target mapping gap only. It does not close SG-08/SG-09, approve Q-T12, define the final parameter count, authorize MIDI implementation, change DEC-016/021, or authorize AU/VST3 work. Phase 5 fixtures remain planned, not executed.
