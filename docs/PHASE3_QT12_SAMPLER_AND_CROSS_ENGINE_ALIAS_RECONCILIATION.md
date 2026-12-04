# Phase 3 Q-T12 — Sampler and Cross-Engine Alias Reconciliation

**Version:** 0.2 — Performance Position and spatial-scope reconciliation (2026-11-28)  
**Status:** Proposed inventory correction; not an approved registry, canonical ID grammar or final count.  
**Scope:** R1 Standalone parameter semantics under DEC-043. No AU/VST3 host exposure is defined here.  
**Authority:** DEC-017/018/021/043; GS-GRN-004…010; GS-SMP-001; GS-SMG-006/007/008/012; GS-SEQ-008/009/011; GS-MOD-005; `R1_PRODUCT_SPECIFICATION.md`; `SAMPLER_SPECIFICATION.md`; `GRANULAR_SYNTH_REQUIREMENTS.md`; `GR_MEGA_FEATURE_MAP.md` (functional reference evidence only).

## 1. Method and decision boundary

This pass distinguishes four questions that must not be conflated:

1. **Control meaning:** what value or operation the user changes.
2. **Application granularity:** whether the value affects a grain, a Sampler playback head/note, a layer, or an asset.
3. **Engine context:** whether Granular and Sampler expose the same semantic control with different execution, or different controls that happen to have similar labels.
4. **Runtime cardinality:** how many active grains/voices/notes consume the value. Runtime multiplicity does not by itself create a new semantic parameter.

Approved product requirements and GRANULAR SYNTH domain specifications control product scope. GR-MEGA evidence can clarify the intended reference behavior, but it cannot silently add a product control or approve a canonical ID. Candidate keys remain review labels only.

## 2. Reconciliation results

| Candidate group | Source evidence | Disposition for the candidate manifest | Count treatment |
|---|---|---|---|
| Granular Spray vs Sampler Spray | GS-GRN-005 and GRN-05 describe random grain start positions; GS-SMP-001 and SMP-04 describe Sampler start-position randomization per note/playback head. | **Separate candidate descriptors.** The affected event differs (grain vs note/playback head), and the Sampler amount/range/default are not fully specified. Added `sampler.playback.spray_amount`. | +1 candidate row; do not alias. |
| Granular Pan Spray vs Sampler Pan Spray | GS-GRN-006/GRN-08 describe per-grain random pan; GS-SMP-001/SMP-04 describe random stereo placement per Sampler note. | **Separate candidate descriptors.** Similar label, different application granularity. Added `sampler.playback.pan_spray_amount`; distribution/range/default remain OPEN. | +1 candidate row; do not alias. |
| Direction probability | GS-GRN-008 defines reverse ↔ 50/50 ↔ forward probability. SMP-04 says Sampler Direction behaves as in Granular. | **Shared semantic candidate.** Retain one engine-neutral review key, `engine.direction.probability`; document that runtime application is per grain in Granular and per Sampler playback head/note. No second Sampler row is added. | No row-count change. |
| Scan rate/position | ARCH-02 says Scan keeps its meaning across engines. GS-GRN-009 defines Granular scan; SMP-05 says Sampler Scan offsets the central spawn position for new notes and respects crop/loop bounds. | **Shared control-surface family, engine-specific execution.** Keep the existing two candidate descriptors as engine-wide review keys (`engine.scan.rate`, `engine.scan.position`). The exact shared value domain, relation to base Source Position and boundary math remain OPEN. | No row-count change; no separate Sampler scan alias row. |
| Source Position vs Scan Position | GS-GRN-004 names Position; GS-GRN-009 names Scan. Sampler spec distinguishes a selected scan/spawn position from Scan offsetting the central spawn position. | **Keep distinct.** A base/source position and a scan control are not interchangeable merely because both affect spawn location. Their composition and ownership remain OPEN. | No merge. |
| Candidate Layer Pan vs Grain Pan | GS-GRN-006 / GRN-07 explicitly define per-grain Pan. R1 Product Specification §2.1 requires layer output/mix controls but does not name a separate Layer Pan control. | **Grain Pan is requirement-backed; Layer Pan is not currently evidenced as an R1 requirement.** Row 21 (`grain.pan`) owns GS-GRN-006. Retain row 6 only as an unverified candidate, not a confirmed R1 descriptor or MIDI target. | No merge; exclude Layer Pan from confirmed R1 counts pending owner/product clarification. |
| Granular Performance Position vs Source Position | GS-SEQ-009 requires per-layer Position performance controls; GS-GRN-004 and GRN-04 define Granular Position as the sample spawn centre on the position slider. | **Strongly supported controller alias:** for Granular, `performance.layer.position` targets the layer-owned `grain.source_position` value; it is not a second stored descriptor. Per-voice modulation results are derived runtime values. Keep Scan Position separate. | No new descriptor for the Granular performance alias; proposed mapping pending Q-T12 review. |
| Sampler Performance Position vs Scan | Sampler Specification §2 says a note-on starts at the selected scan/spawn position and Scan offsets the central spawn position; it does not define a separate stored base Position control. | **OPEN:** do not alias the controller operation to Scan or create a separate Sampler base-position descriptor until the owner selects the intended behavior. | No row added; owner decision required. |
| XY Performance Pad vs Source Position | GS-MOD-004 and DEC-032 define the XY pad as a modulation source with normalized axes and saved recall position; GS-MOD-004 replaces the earlier Pos X/Pos Y source terminology. | **Distinct domains.** XY axes are modulation-source state, not the per-layer audio source Position or Scan. | No alias. |
| Layer Pan vs Position | GS-SEQ-009 names Position, while GS-GRN-006 / GRN-07 names per-grain Pan. No R1 source equates them. | **Not aliases.** The Layer Pan candidate remains unverified; Granular Position maps to the source/spawn-centre parameter. | No merge; Layer Pan stays OPEN. |
| Live-input Level vs Recording Input Gain | GS-SMG-008 specifies recording input gain ±12 dB; GS-SMG-012 specifies live-input path input level. The current signal-flow sources do not fully settle whether both act at the same gain stage. | **Unresolved alias candidate.** Keep `live_input.level` and `recording.input_gain` separate until the tap/stage is explicitly reconciled. | No merge. |
| Layer Mute vs Event Mute vs Play/Drone | GS-SEQ-008/011 and R1 Product Specification §4.3 distinguish a latched layer play/drone mode, immediate layer mute and step/event mute. | **Distinct semantics and scopes.** Layer mute is a layer value/action; event mute belongs to sequencer event state; play/drone is a note-latching performance mode. Do not collapse them. | Keep the parameter/command/state boundary explicit. |
| Sampler Playback Speed/Pitch vs Granular Coarse/Fine Pitch | GS-SMP-001 defines Sampler pitch as playback speed; GS-GRN-010 defines granular coarse/fine grain pitch. | **Distinct descriptors.** Same musical concept does not imply the same stored parameter: Sampler changes playback rate, while Granular exposes grain transposition controls. | Keep Sampler playback speed/pitch separate. |

## 3. Candidate manifest corrections

The candidate manifest is updated as follows:

- Added two Sampler-specific per-note controls: `sampler.playback.spray_amount` and `sampler.playback.pan_spray_amount`.
- Renamed the non-canonical review key `grain.direction.probability` to `engine.direction.probability`, because SMP-04 explicitly says Sampler direction behaves as in Granular.
- Renamed `grain.scan.rate` and `grain.scan.position` to `engine.scan.rate` and `engine.scan.position` to reflect ARCH-02's cross-engine Scan control semantics. The names remain candidate keys, not canonical IDs.
- Kept Granular Spray/Pan Spray separate from the Sampler per-note variants.
- Kept Source Position separate from Scan Position.
- Reclassified Granular per-layer Performance Position as a controller alias to the layer-owned source Position candidate, not a second stored descriptor.
- Reclassified Layer Pan as an unverified candidate because GS-GRN-006 is per-grain Pan and no explicit R1 Layer Pan requirement was found.
- Kept the Sampler Position target OPEN; no alias to Scan was inferred.
- Kept live-input Level and recording Input Gain separate pending signal-stage evidence.

### Candidate-row classification after this pass

| Metric | Result | Interpretation |
|---|---:|---|
| Parameter-descriptor candidate rows | **218** | 219 numbered manifest entries minus one Granular controller alias; includes one unverified Layer Pan candidate and is not a final unique count. |
| Explicitly modulatable candidate rows | **97** | 95 prior YES plus two continuous Sampler engine controls under GS-MOD-005. |
| Explicitly non-modulatable candidate rows | **101** | Unchanged. |
| Modulation eligibility unresolved | **20** | One prior OPEN entry is now classified N/A because row 191 is a controller alias, not a stored descriptor. |
| Explicitly MIDI-mappable candidate rows / aliases | **20** | Row 191 remains a controller operation target; this is not a unique MIDI-target count. |
| MIDI eligibility unresolved | **198** | Row 6 Layer Pan is no longer treated as explicitly MIDI-mappable; no permission is inferred. |
| Explicitly not MIDI-mappable | **1** | Unchanged. |

Modulation classifications reconcile as 97 YES / 101 NO / 20 OPEN across 218 descriptor candidates, plus one N/A controller alias. MIDI classifications reconcile as 20 YES / 1 NO / 198 OPEN across all 219 numbered entries; the YES total includes the controller alias. These are candidate-row classifications only, not final unique semantic parameter, expanded runtime instance, modulation destination or unique MIDI-target counts.

## 4. Remaining Q-T12 blockers

- Confirm the Sampler target for the per-layer Position performance operation (dedicated base position vs Scan target).
- Define the relationship and evaluation order between base Source Position and Scan Position.
- Decide whether Layer Pan is actually an R1 product control; current R1 sources do not require it.
- Resolve whether live-input Level and recording Input Gain are the same stage or separate stages.
- Complete composite scope/addressing for layer, voice, envelope type/stage, asset and FX-slot parameters.
- Complete range, unit, default, enum, normalized mapping, response curve, smoothing/update class and persistence metadata.
- Review the proposed engine-neutral Direction/Scan keys before any canonical ID grammar is approved.
- Keep controller commands, event/pattern state, asset-edit operations and protocol state outside the ordinary parameter count.

## 5. Verification and non-claims

Document-level checks for this pass:

- Every added/renamed candidate key has an R1 requirement or domain-spec source.
- The two new Sampler rows are per-note controls and are not counted as Granular aliases.
- Direction and Scan are represented once as cross-engine semantic candidates; no duplicate Sampler rows are added.
- The four sample/loop flags remain separate.
- Layer/event mute and play/drone remain distinct.
- The 219 numbered entries reconcile as 218 descriptor candidates plus one controller alias.
- Granular Position scope is treated as four layer-owned base values; per-voice modulation results are not counted as stored descriptors.
- Layer Pan is no longer attributed to GS-GRN-006; the requirement-backed Pan is per-grain.
- The 97/101/20/N-A modulation and 20/1/198 MIDI candidate classifications reconcile arithmetically.

This is a documentation reconciliation only. No canonical IDs, parameter ABI, MIDI numbers, host automation, implementation, DSP, Plugin Shell, AU/VST3 work, benchmark, hardware test or Phase 5 execution is approved or claimed. Q-T12 and SG-08 remain open.
