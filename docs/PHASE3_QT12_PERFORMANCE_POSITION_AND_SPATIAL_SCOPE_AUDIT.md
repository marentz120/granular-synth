# Phase 3 Q-T12 — Performance Position and Spatial-Control Scope Audit

**Version:** 0.1 — source-based scope reconciliation (2026-11-28)  
**Status:** Proposed manifest correction; no product behavior, canonical ID or engine-control mapping is newly approved.  
**Scope:** R1 Standalone parameter semantics under DEC-043. AU/VST3 host exposure remains deferred.

## 1. Finding

The current candidate inventory conflates three different concepts:

1. **Position** — the source/spawn-centre coordinate used by the Granular engine.
2. **Scan** — movement/offset behavior applied relative to the source/spawn position.
3. **Pan** — stereo placement of an individual grain.

The R1 performance requirement also names a per-layer Position control. The source evidence strongly supports treating the Granular performance control as a controller-facing alias of the layer's base Position parameter, rather than as Layer Pan or as a second stored parameter descriptor.

The Sampler target is not fully specified: its note-on uses a selected scan/spawn position and Scan offsets the central spawn position, but the current Sampler product specification does not define whether the performance control changes a separate base position or the Scan offset. That engine-specific mapping remains OPEN.

## 2. Source evidence

| Source | Exact product/benchmark meaning | Consequence |
|---|---|---|
| `GS-SEQ-009` | Requires layer mix and per-layer Position performance controls. | Establishes a per-layer performance operation, but does not itself name Pan. |
| `GS-GRN-004` | Requires Position at ≥14-bit resolution. | Supports a Granular Position parameter. |
| `GR_MEGA_FEATURE_MAP.md` §2.1, `GRN-04` | Position slider sets the grain spawn centre in the sample; Shift+slider scrubs when zoomed. | Strongly identifies Granular Position as a source/spawn-centre value. |
| `ARCH-02` | A position slider exists; engine control functions may remap by engine, while Scan and Pitch retain their meaning. | Does not establish that Position and Scan are aliases across engines. |
| `GS-GRN-006` / `GRN-07` | Pan is per-grain static pan. | Must map to the grain-pan descriptor, not Layer Pan. |
| `GS-MOD-004` and DEC-032 | XY performance pad is a modulation source; it replaces the earlier “Pos X/Pos Y” source terminology and has its own saved recall position. | XY pad axes are not the per-layer audio-source Position control. |
| `SAMPLER_SPECIFICATION.md` §2 | A note-on creates a playback head at the selected scan/spawn position; Scan offsets the central spawn position and respects crop/loop bounds. | Sampler has a selected spawn position and a Scan offset, but the exact performance-control binding and separate base parameter are not explicit. |

## 3. Candidate disposition

### 3.1 Granular

- Treat `grain.source_position` as a **Layer-scoped base parameter**, with four stored layer values in R1.
- Treat `performance.layer.position` as the **controller/performance alias** for the active layer's Granular source Position, not as a second stored descriptor.
- Per-voice modulation may produce an effective render value for each voice, but those derived values are not separate stored parameter descriptors and must not inflate the unique descriptor count.
- Keep `engine.scan.position` separate. Scan changes/moves the spawn position; it is not the base Position value.

This is the best-supported interpretation of the current R1/benchmark evidence, but remains a proposed registry mapping pending owner review.

### 3.2 Sampler

- Do not alias the Position performance operation to `engine.scan.position` by assumption.
- Do not create a canonical `sampler.playback.start_position` descriptor yet: the source describes a selected scan/spawn position but does not settle whether it is an independently stored base value or a control derived from the shared Position surface.
- Keep the Sampler target OPEN until the owner confirms whether Sampler has a dedicated base playback start/spawn-position control separate from Scan.

### 3.3 Pan

- `grain.pan` is the requirement-backed descriptor for GS-GRN-006 / GRN-07.
- The current R1 product specification confirms independent layer output/mix controls but does not explicitly require a separate Layer Pan parameter.
- Retain `layer.spatial.pan` only as an **unverified candidate**, not as a confirmed R1 descriptor and not as an explicitly MIDI-mappable control.
- Do not use GS-GRN-006 or GS-SEQ-009 as evidence for Layer Pan.

### 3.4 XY performance pad

The XY pad is a modulation source with DEC-032 coordinate and recall behavior. It is not an alias for source Position, Scan Position or Pan. Keep its axes and saved recall position in their existing modulation/state domains.

## 4. Manifest and count treatment

The manifest remains 219 numbered entries for review, but they now comprise:

- **218 parameter-descriptor candidates**, including one unverified Layer Pan candidate.
- **1 controller/performance alias entry** (`performance.layer.position`), which is not counted as a separate stored parameter descriptor.

Candidate-row classifications after this correction:

| Classification | Count | Treatment |
|---|---:|---|
| Modulation YES | 97 | Candidate rows only |
| Modulation NO | 101 | Candidate rows only |
| Modulation OPEN | 20 | Candidate rows only |
| Modulation N/A | 1 | Performance alias; not a parameter descriptor |
| MIDI YES | 20 | Includes the controller alias row; not a unique-target count |
| MIDI NO | 1 | Candidate rows only |
| MIDI OPEN | 198 | Candidate rows only |

These are row classifications, not final unique-parameter, expanded-instance, modulation-destination or unique MIDI-target totals. The four independent Q-T12 counts remain OPEN.

For `grain.source_position`, the candidate expansion is four layer-owned base values. Per-voice modulation evaluation is a derived runtime contribution, not an additional stored descriptor instance. Other parameter families retain their own source-backed expansion rules.

## 5. Required follow-up

1. Owner confirms the Sampler mapping described in the question below.
2. Reconcile any other candidate rows whose scope is Layer base value versus per-voice effective modulation.
3. Recompute the four independent counts only after all alias, scope and descriptor/state boundaries are reconciled.
4. Keep canonical ID grammar, public host IDs, parameter exposure and persistence migration unapproved until the complete inventory is reviewed.

## 6. Owner decision required

For the R1 per-layer Position performance control when a layer is using **Sampler**, should it:

- **A — Dedicated base position:** control a stored base playback start/spawn position for new Sampler notes, while Scan remains a separate offset/movement control; or
- **B — Scan target:** control the Sampler Scan position/offset itself, with no separate base-position parameter?

The current documents do not conclusively choose A or B. No Sampler mapping is selected by this audit.

## 7. Non-claims

This audit does not approve a product change, canonical parameter ID, value range/default, modulation or MIDI policy beyond the existing requirement-backed classification, host parameter, DSP behavior, Plugin Shell, AU/VST3 implementation, benchmark or test result.
