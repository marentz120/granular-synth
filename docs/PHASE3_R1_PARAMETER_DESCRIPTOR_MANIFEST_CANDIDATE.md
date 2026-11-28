# R1 Parameter Descriptor Manifest — Candidate Inventory

**Version:** 0.3 — Performance Position and spatial-control scope reconciliation (2026-11-28)  
**Status:** Candidate only; not an approved registry, ID grammar, parameter count or host-exposure manifest.  
**Active scope:** macOS Standalone R1 under DEC-043. AU/VST3 numeric host IDs, host parameter trees and host automation remain deferred.  
**Authority:** R1 product requirements and domain specifications; DEC-017/018/021/023/024/030/031/036/037/038/042/043; Q-T12; the family inventory and Standalone registry audit.

## 1. Reading rules

- Each numbered entry is either a **candidate semantic descriptor** or an explicitly labelled controller alias; it is not a runtime object instance. Row 191 is a controller alias and is excluded from the descriptor-candidate count. Repeated controls use a cardinality template in the fifth column.
- `candidateKey` is a review key only. It is **not** a canonical ID and must not be persisted or published. The approved grammar is still open.
- `YES` under Mod? is limited to continuous values in domains explicitly covered by GS-MOD-005 (R1 engines, voice, envelopes, filters, LFOs, effects and macros). `NO` means the current product rule excludes it (discrete/structural/source/reference). `OPEN` means the source or semantic boundary is insufficient.
- `YES` under MIDI? means the control is explicitly within the controller-only essential-operation set or directly named as a required performance control. `OPEN` is not an implicit permission. Structural performance commands are listed separately in §4.
- Ranges, defaults, units, normalized mapping, response curves, smoothing/update class and persistence details remain `OPEN` unless the notes explicitly cite source-backed information. Do not infer missing metadata.
- Potential aliases are reconciled in `PHASE3_QT12_SAMPLER_AND_CROSS_ENGINE_ALIAS_RECONCILIATION.md` and `PHASE3_QT12_PERFORMANCE_POSITION_AND_SPATIAL_SCOPE_AUDIT.md`; unresolved pairs remain separate candidate rows and must not be merged silently.
- AU/VST3 fields are intentionally absent under DEC-043.

## 2. Candidate descriptor rows

| # | Candidate key (non-canonical) | Semantic control | Scope | Multiplicity / expansion | Type | Mod? | MIDI? | Source / unresolved note |
|---:|---|---|---|---|---|---|---|---|
| 1 | `layer.engine.selection` | Engine selection | Layer | 4 instances (DEC-017) | enum | NO | NO | GS-ARC-001/005; DEC-017/018; Persisted enum vs structural transition remains open. |
| 2 | `layer.midi.channel` | MIDI channel assignment | Layer | 4 instances (DEC-017) | enum | NO | OPEN | GS-MID-001; Omni/disabled/channel-domain semantics open. |
| 3 | `layer.mix.output_level` | Layer output level | Layer | 4 instances (DEC-017) | continuous | OPEN | YES | GS-ARC-007; GS-SEQ-009; DEC-016; Exact range, unit and default open. |
| 4 | `layer.mix.mute` | Layer mute | Layer | 4 instances (DEC-017) | boolean | NO | YES | GS-SEQ-008/011; DEC-016; Parameter vs performance command boundary needs one canonical representation. |
| 5 | `layer.mix.solo` | Layer solo | Layer | 4 instances (DEC-017) | boolean | NO | OPEN | GS-ARC-007; Solo interaction semantics open. |
| 6 | `layer.spatial.pan` | Layer output pan (unverified candidate) | Layer | 4 candidate instances; no explicit R1 pan requirement identified | continuous | OPEN | OPEN | R1_PRODUCT_SPECIFICATION.md §2.1 confirms layer output/mix controls but does not name pan; GS-GRN-006 / GRN-07 is per-grain pan and maps to row 21. GS-SEQ-009 requires Position, not Pan. Do not treat this row as requirement-backed or MIDI-mappable without owner/product clarification. |
| 7 | `layer.spatial.ms_width` | Layer mid-side width | Layer | 4 instances (DEC-017) | continuous | YES | OPEN | GS-GRN-007; Per-layer; range and gain law open. |
| 8 | `voice.polyphony` | Layer polyphony | Layer | 4 instances (DEC-017) | integer | NO | OPEN | GS-ARC-002; 1–20 voices/layer; default and transition open. |
| 9 | `voice.glide.time` | Glide time | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | OPEN | GS-VOI-003; 0–2000 ms; default and curve open. |
| 10 | `voice.glide.always` | Glide Always mode | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | boolean | NO | OPEN | GS-VOI-003; Mode interaction open. |
| 11 | `voice.velocity.sensitivity` | Velocity sensitivity | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | OPEN | GS-VOI-004; 0–100%; default open. |
| 12 | `voice.velocity.curve` | Velocity curve | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | enum | NO | OPEN | GS-VOI-004; Curve family/default open. |
| 13 | `voice.pitch_bend.range` | Pitch-bend range | Layer | 4 instances (DEC-017) | continuous | YES | OPEN | GS-VOI-005; DEC-038; 0–48 semitones; patch/device ownership requires reconciliation. |
| 14 | `voice.transpose.semitones` | Transpose semitones | Layer | 4 instances (DEC-017) | continuous | YES | OPEN | GS-VOI-005; Default and bounds open. |
| 15 | `voice.transpose.cents` | Transpose cents | Layer | 4 instances (DEC-017) | continuous | YES | OPEN | GS-VOI-005; Bounds/default open. |
| 16 | `grain.rate` | Grain rate | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | OPEN | GS-GRN-001; 0.1–1000 grains/s per voice. |
| 17 | `grain.size` | Grain size | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | OPEN | GS-GRN-002; 0.1–5000 ms. |
| 18 | `grain.source_position` | Granular source/spawn-centre Position | Layer | 4 layer-owned base values; per-voice modulation outputs are derived runtime values, not separate stored descriptors | continuous | YES | YES | GS-GRN-004; GRN-04; DEC-016; ≥14-bit control resolution. Proposed Layer scope follows the per-layer Position performance control and position slider/spawn-centre evidence; final scope remains subject to Q-T12 review. |
| 19 | `grain.spray.amount` | Grain position spray amount | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | OPEN | GS-GRN-005; 0→full sample; 0→full sample; distribution equation/default open; Sampler is a separate per-note control; see the Sampler-specific candidate row and alias audit. |
| 20 | `grain.spray.polarity` | Grain spray polarity | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | enum | NO | OPEN | GS-GRN-005; Bipolar/+unipolar/−unipolar; sampler reuse/availability requires source confirmation. |
| 21 | `grain.pan` | Grain pan | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | OPEN | GS-GRN-006; Potential alias with layer pan; confirm whether independent. |
| 22 | `grain.pan_spray.amount` | Grain pan spray amount | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | OPEN | GS-GRN-006; Range/default open; Sampler is a separate per-note control; see the Sampler-specific candidate row and alias audit. |
| 23 | `grain.pan_spray.distribution` | Grain pan-spray distribution | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | enum | NO | OPEN | GS-GRN-006; At least uniform and centre-weighted. |
| 24 | `engine.direction.probability` | Forward/reverse direction probability | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | OPEN | GS-GRN-008; GS-SMP-001; SMP-04 says Sampler direction behaves as in Granular; one shared semantic candidate, applied per grain vs per playback head. |
| 25 | `engine.scan.rate` | Grain scan rate | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | YES | GS-GRN-009; DEC-016; −2×…+2×; −2×…+2×; exact semantic split from position open; ARCH-02/SMP-05 preserve Scan meaning across engines; Sampler offsets central spawn position. Shared value domain remains OPEN. |
| 26 | `engine.scan.position` | Grain scan position | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | YES | GS-GRN-009; DEC-016; Domain and relation to source position open; ARCH-02/SMP-05 preserve Scan meaning across engines; relation to base Source Position remains OPEN. |
| 27 | `grain.scan.mode` | Grain scan fine/snap mode | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | enum | NO | OPEN | GS-GRN-009; Fine and ±0.25 snap modes. |
| 28 | `grain.pitch.coarse` | Grain coarse pitch | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | YES | GS-GRN-010; DEC-016; ±1 octave. |
| 29 | `grain.pitch.fine` | Grain fine pitch | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | YES | GS-GRN-010; DEC-016; ±1 semitone. |
| 30 | `grain.pitch.spray` | Grain pitch spray amount | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | OPEN | GS-GRN-010; Range/default open. |
| 31 | `grain.pitch.spray_polarity` | Grain pitch-spray polarity | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | enum | NO | OPEN | GS-GRN-010; Polarity enum requires source reconciliation. |
| 32 | `grain.pitch.snap_mode` | Grain semitone/chord snap mode | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | enum | NO | OPEN | GS-GRN-010; Off/semitone/chord behavior and values open. |
| 33 | `grain.ratio.mode` | Granular ratio mode | Layer | 4 instances (DEC-017) | enum | NO | OPEN | GS-GRN-011; Free/DensitySize/DensityRate/ScanRate/ScanOverlap/TimeStretch. |
| 34 | `grain.window.family` | Grain window family | Layer | 4 instances (DEC-017) | enum | NO | OPEN | GS-GRN-012; PowAR/Raised Cosine. |
| 35 | `grain.window.powar.sides` | PowAR side mode | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | enum | NO | OPEN | GS-GRN-012; Enum values/default open. |
| 36 | `grain.window.powar.tilt` | PowAR tilt | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | OPEN | GS-GRN-012; Range/default/curve open. |
| 37 | `grain.window.powar.curve` | PowAR curve | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | OPEN | GS-GRN-012; Range/default/curve equation open. |
| 38 | `grain.window.raised_cosine.tilt` | Raised-cosine tilt | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | OPEN | GS-GRN-012; Range/default open. |
| 39 | `grain.window.raised_cosine.curve` | Raised-cosine curve | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | OPEN | GS-GRN-012; Range/default open. |
| 40 | `grain.window.raised_cosine.am` | Raised-cosine AM amount | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | OPEN | GS-GRN-012; Range/default open. |
| 41 | `grain.trigger.key_mode` | Grain key-trigger mode | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | enum | NO | OPEN | GS-GRN-014; Off/On/Legato. |
| 42 | `grain.trigger.clock_division` | Grain clock division | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | enum | NO | OPEN | GS-GRN-014; Straight/triplet/dotted divisions 1/64…64/1. |
| 43 | `grain.trigger.voice_clock_sync` | Voice clock-sync mode | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | boolean/enum | NO | OPEN | GS-GRN-014; Exact value set and phase/reset semantics open. |
| 44 | `grain.spawn.mode` | Grain spawn mode | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | enum | NO | OPEN | GS-GRN-015; Gradual/Direct/Direct reset/Recycle. |
| 45 | `grain.pitch.local_mode` | Local/birth-pitch mode | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | boolean | NO | OPEN | GS-GRN-016; ON/OFF. |
| 46 | `grain.reclamation.stealing_threshold` | Grain-stealing threshold | Layer | 4 instances (DEC-017) | continuous | NO | OPEN | GS-GRN-017; 0=off; 0=off; max and interaction with global budget unresolved; reclamation policy control is not a modulation destination. |
| 47 | `grain.normalization.enabled` | Grain-count normalization/compression | Layer | 4 instances (DEC-017) | boolean | NO | OPEN | GS-GRN-018; ON/OFF. |
| 48 | `grain.interpolation.quality` | Granular interpolation quality | Layer | 4 instances (DEC-017) | enum | NO | OPEN | GS-GRN-020; Linear and at least cubic-Hermite-quality mode. |
| 49 | `sampler.playback_speed_pitch` | Sampler playback speed/pitch | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | YES | GS-SMP-001; DEC-016; Pitch=speed; range/default open. |
| 50 | `sampler.playback.spray_amount` | Sampler start-position spray amount | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | OPEN | GS-SMP-001; SMP-04; randomizes playback start position per note/playback head, not per grain; range, distribution and default OPEN. |
| 51 | `sampler.playback.pan_spray_amount` | Sampler pan-spray amount | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | OPEN | GS-SMP-001; SMP-04; randomizes stereo placement per note/playback head, not per grain; range, distribution and default OPEN. |
| 52 | `sampler.loop.sample_start` | Sample region start | Sample asset | Per sample asset; active asset count OPEN | continuous/position | OPEN | OPEN | GS-SMG-006; Frame/time/normalized representation open; asset-region metadata, not per-voice state. |
| 53 | `sampler.loop.sample_stop` | Sample region stop | Sample asset | Per sample asset; active asset count OPEN | continuous/position | OPEN | OPEN | GS-SMG-006; Frame/time/normalized representation open; asset-region metadata, not per-voice state. |
| 54 | `sampler.loop.start` | Loop start | Sample asset | Per sample asset; active asset count OPEN | continuous/position | OPEN | OPEN | GS-SMG-006; Boundary and storage representation open; asset-region metadata, not per-voice state. |
| 55 | `sampler.loop.end` | Loop end | Sample asset | Per sample asset; active asset count OPEN | continuous/position | OPEN | OPEN | GS-SMG-006; Boundary and storage representation open; asset-region metadata, not per-voice state. |
| 56 | `sampler.loop.mode` | Sampler loop mode | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | enum | NO | OPEN | GS-SMG-006; One-shot/loop/ping-pong. |
| 57 | `sampler.scan.trigger_mode` | Sampler scan trigger mode | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | enum | NO | OPEN | GS-SMG-006; Off/On/Legato/Poly. |
| 58 | `sampler.scan.sync` | Sampler scan sync | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | boolean/enum | NO | OPEN | GS-SMG-006; Division and phase semantics open. |
| 59 | `sampler.loop.clock_sync` | Sampler loop clock sync | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | boolean/enum | NO | OPEN | GS-SMG-006; Division and phase semantics open. |
| 60 | `sampler.release.looped` | Sampler looped-release mode | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | boolean | NO | OPEN | GS-SMP-002; DEC-030; ON continues loop through release; OFF exits at next valid loop boundary toward Stop. |
| 61 | `sampler.interpolation.quality` | Sampler interpolation quality | Layer | 4 instances (DEC-017) | enum | NO | OPEN | GS-SMP-003; High-quality polyphase/windowed-sinc option. |
| 62 | `sampler.voice.env_pileup` | Sampler Env pile-up | Layer | 4 instances (DEC-017) | boolean | NO | OPEN | GS-SMP-004; DEC-037; Default OFF; user may enable. |
| 63 | `sampler.edit.soft_cut_crossfade` | Sample soft-cut crossfade | Sample asset/editor | Asset/edit instances; count OPEN | continuous | OPEN | OPEN | GS-SMG-007; Exact crossfade unit/range and whether descriptor or edit-operation setting remain open. |
| 64 | `chord.mode` | Chord mode | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | enum | NO | OPEN | GS-CHD-001; Mode set/default open. |
| 65 | `chord.slot.fine_tune` | Chord-slot fine tune | Layer/patch slot | Up to 12 slots per chord | continuous | OPEN | OPEN | GS-CHD-001; Slot schema and range/default open; Slot schema and range/default open; chord note payload itself is structured state. |
| 66 | `arp.mode` | Arpeggiator mode | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | enum | NO | OPEN | GS-CHD-003; Ten modes enumerated in family inventory. |
| 67 | `scale.selection` | Scale selection | Layer/voice | 4 layers ×1–20 voices/layer | enum/reference | NO | OPEN | GS-CHD-005; preset/user scale registry, root and tuning representation open. |
| 68 | `scale.quantization_target_mode` | Scale quantization target mode | Layer/voice | 4 layers ×1–20 voices/layer | enum | NO | OPEN | GS-CHD-005; per-voice/per-grain/sub-osc target modes. |
| 69 | `env.pitch.attack` | pitch envelope attack | Layer/voice/envelope/stage | 4 envelope types ×4 stages per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; 0.1 ms–45 s; default, curve and smoothing OPEN. |
| 70 | `env.pitch.attack.curve` | pitch envelope attack curve | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | enum | NO | OPEN | GS-VOI-006; Curve equations and values OPEN. |
| 71 | `env.pitch.attack.bipolar_amount` | pitch envelope attack bipolar amount | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; Range/default OPEN. |
| 72 | `env.pitch.attack.invert` | pitch envelope attack invert | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | boolean | NO | OPEN | GS-VOI-006; Default OPEN. |
| 73 | `env.pitch.decay` | pitch envelope decay | Layer/voice/envelope/stage | 4 envelope types ×4 stages per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; 0.1 ms–45 s; default, curve and smoothing OPEN. |
| 74 | `env.pitch.decay.curve` | pitch envelope decay curve | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | enum | NO | OPEN | GS-VOI-006; Curve equations and values OPEN. |
| 75 | `env.pitch.decay.bipolar_amount` | pitch envelope decay bipolar amount | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; Range/default OPEN. |
| 76 | `env.pitch.decay.invert` | pitch envelope decay invert | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | boolean | NO | OPEN | GS-VOI-006; Default OPEN. |
| 77 | `env.pitch.sustain` | pitch envelope sustain | Layer/voice/envelope/stage | 4 envelope types ×4 stages per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; sustain domain OPEN; default, curve and smoothing OPEN. |
| 78 | `env.pitch.sustain.curve` | pitch envelope sustain curve | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | enum | NO | OPEN | GS-VOI-006; Curve equations and values OPEN. |
| 79 | `env.pitch.sustain.bipolar_amount` | pitch envelope sustain bipolar amount | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; Range/default OPEN. |
| 80 | `env.pitch.sustain.invert` | pitch envelope sustain invert | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | boolean | NO | OPEN | GS-VOI-006; Default OPEN. |
| 81 | `env.pitch.release` | pitch envelope release | Layer/voice/envelope/stage | 4 envelope types ×4 stages per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; 0.1 ms–45 s; default, curve and smoothing OPEN. |
| 82 | `env.pitch.release.curve` | pitch envelope release curve | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | enum | NO | OPEN | GS-VOI-006; Curve equations and values OPEN. |
| 83 | `env.pitch.release.bipolar_amount` | pitch envelope release bipolar amount | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; Range/default OPEN. |
| 84 | `env.pitch.release.invert` | pitch envelope release invert | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | boolean | NO | OPEN | GS-VOI-006; Default OPEN. |
| 85 | `env.filter.attack` | filter envelope attack | Layer/voice/envelope/stage | 4 envelope types ×4 stages per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; 0.1 ms–45 s; default, curve and smoothing OPEN. |
| 86 | `env.filter.attack.curve` | filter envelope attack curve | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | enum | NO | OPEN | GS-VOI-006; Curve equations and values OPEN. |
| 87 | `env.filter.attack.bipolar_amount` | filter envelope attack bipolar amount | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; Range/default OPEN. |
| 88 | `env.filter.attack.invert` | filter envelope attack invert | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | boolean | NO | OPEN | GS-VOI-006; Default OPEN. |
| 89 | `env.filter.decay` | filter envelope decay | Layer/voice/envelope/stage | 4 envelope types ×4 stages per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; 0.1 ms–45 s; default, curve and smoothing OPEN. |
| 90 | `env.filter.decay.curve` | filter envelope decay curve | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | enum | NO | OPEN | GS-VOI-006; Curve equations and values OPEN. |
| 91 | `env.filter.decay.bipolar_amount` | filter envelope decay bipolar amount | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; Range/default OPEN. |
| 92 | `env.filter.decay.invert` | filter envelope decay invert | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | boolean | NO | OPEN | GS-VOI-006; Default OPEN. |
| 93 | `env.filter.sustain` | filter envelope sustain | Layer/voice/envelope/stage | 4 envelope types ×4 stages per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; sustain domain OPEN; default, curve and smoothing OPEN. |
| 94 | `env.filter.sustain.curve` | filter envelope sustain curve | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | enum | NO | OPEN | GS-VOI-006; Curve equations and values OPEN. |
| 95 | `env.filter.sustain.bipolar_amount` | filter envelope sustain bipolar amount | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; Range/default OPEN. |
| 96 | `env.filter.sustain.invert` | filter envelope sustain invert | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | boolean | NO | OPEN | GS-VOI-006; Default OPEN. |
| 97 | `env.filter.release` | filter envelope release | Layer/voice/envelope/stage | 4 envelope types ×4 stages per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; 0.1 ms–45 s; default, curve and smoothing OPEN. |
| 98 | `env.filter.release.curve` | filter envelope release curve | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | enum | NO | OPEN | GS-VOI-006; Curve equations and values OPEN. |
| 99 | `env.filter.release.bipolar_amount` | filter envelope release bipolar amount | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; Range/default OPEN. |
| 100 | `env.filter.release.invert` | filter envelope release invert | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | boolean | NO | OPEN | GS-VOI-006; Default OPEN. |
| 101 | `env.amp.attack` | amp envelope attack | Layer/voice/envelope/stage | 4 envelope types ×4 stages per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; 0.1 ms–45 s; default, curve and smoothing OPEN. |
| 102 | `env.amp.attack.curve` | amp envelope attack curve | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | enum | NO | OPEN | GS-VOI-006; Curve equations and values OPEN. |
| 103 | `env.amp.attack.bipolar_amount` | amp envelope attack bipolar amount | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; Range/default OPEN. |
| 104 | `env.amp.attack.invert` | amp envelope attack invert | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | boolean | NO | OPEN | GS-VOI-006; Default OPEN. |
| 105 | `env.amp.decay` | amp envelope decay | Layer/voice/envelope/stage | 4 envelope types ×4 stages per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; 0.1 ms–45 s; default, curve and smoothing OPEN. |
| 106 | `env.amp.decay.curve` | amp envelope decay curve | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | enum | NO | OPEN | GS-VOI-006; Curve equations and values OPEN. |
| 107 | `env.amp.decay.bipolar_amount` | amp envelope decay bipolar amount | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; Range/default OPEN. |
| 108 | `env.amp.decay.invert` | amp envelope decay invert | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | boolean | NO | OPEN | GS-VOI-006; Default OPEN. |
| 109 | `env.amp.sustain` | amp envelope sustain | Layer/voice/envelope/stage | 4 envelope types ×4 stages per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; sustain domain OPEN; default, curve and smoothing OPEN. |
| 110 | `env.amp.sustain.curve` | amp envelope sustain curve | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | enum | NO | OPEN | GS-VOI-006; Curve equations and values OPEN. |
| 111 | `env.amp.sustain.bipolar_amount` | amp envelope sustain bipolar amount | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; Range/default OPEN. |
| 112 | `env.amp.sustain.invert` | amp envelope sustain invert | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | boolean | NO | OPEN | GS-VOI-006; Default OPEN. |
| 113 | `env.amp.release` | amp envelope release | Layer/voice/envelope/stage | 4 envelope types ×4 stages per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; 0.1 ms–45 s; default, curve and smoothing OPEN. |
| 114 | `env.amp.release.curve` | amp envelope release curve | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | enum | NO | OPEN | GS-VOI-006; Curve equations and values OPEN. |
| 115 | `env.amp.release.bipolar_amount` | amp envelope release bipolar amount | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; Range/default OPEN. |
| 116 | `env.amp.release.invert` | amp envelope release invert | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | boolean | NO | OPEN | GS-VOI-006; Default OPEN. |
| 117 | `env.aux.attack` | aux envelope attack | Layer/voice/envelope/stage | 4 envelope types ×4 stages per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; 0.1 ms–45 s; default, curve and smoothing OPEN. |
| 118 | `env.aux.attack.curve` | aux envelope attack curve | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | enum | NO | OPEN | GS-VOI-006; Curve equations and values OPEN. |
| 119 | `env.aux.attack.bipolar_amount` | aux envelope attack bipolar amount | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; Range/default OPEN. |
| 120 | `env.aux.attack.invert` | aux envelope attack invert | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | boolean | NO | OPEN | GS-VOI-006; Default OPEN. |
| 121 | `env.aux.decay` | aux envelope decay | Layer/voice/envelope/stage | 4 envelope types ×4 stages per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; 0.1 ms–45 s; default, curve and smoothing OPEN. |
| 122 | `env.aux.decay.curve` | aux envelope decay curve | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | enum | NO | OPEN | GS-VOI-006; Curve equations and values OPEN. |
| 123 | `env.aux.decay.bipolar_amount` | aux envelope decay bipolar amount | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; Range/default OPEN. |
| 124 | `env.aux.decay.invert` | aux envelope decay invert | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | boolean | NO | OPEN | GS-VOI-006; Default OPEN. |
| 125 | `env.aux.sustain` | aux envelope sustain | Layer/voice/envelope/stage | 4 envelope types ×4 stages per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; sustain domain OPEN; default, curve and smoothing OPEN. |
| 126 | `env.aux.sustain.curve` | aux envelope sustain curve | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | enum | NO | OPEN | GS-VOI-006; Curve equations and values OPEN. |
| 127 | `env.aux.sustain.bipolar_amount` | aux envelope sustain bipolar amount | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; Range/default OPEN. |
| 128 | `env.aux.sustain.invert` | aux envelope sustain invert | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | boolean | NO | OPEN | GS-VOI-006; Default OPEN. |
| 129 | `env.aux.release` | aux envelope release | Layer/voice/envelope/stage | 4 envelope types ×4 stages per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; 0.1 ms–45 s; default, curve and smoothing OPEN. |
| 130 | `env.aux.release.curve` | aux envelope release curve | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | enum | NO | OPEN | GS-VOI-006; Curve equations and values OPEN. |
| 131 | `env.aux.release.bipolar_amount` | aux envelope release bipolar amount | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | continuous | YES | OPEN | GS-VOI-006; Range/default OPEN. |
| 132 | `env.aux.release.invert` | aux envelope release invert | Layer/voice/envelope/stage | 4×4 per voice; voice count 1–20/layer | boolean | NO | OPEN | GS-VOI-006; Default OPEN. |
| 133 | `filter.lpf.cutoff` | LPF cutoff | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | OPEN | GS-VOI-008; 0–20 kHz; mapping/default/Nyquist clamp open. |
| 134 | `filter.hpf.cutoff` | HPF cutoff | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | OPEN | GS-VOI-008; 0–20 kHz; mapping/default/Nyquist clamp open. |
| 135 | `filter.lpf.resonance` | LPF resonance | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | OPEN | GS-VOI-008; Range/unit/default open. |
| 136 | `filter.hpf.resonance` | HPF resonance | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | OPEN | GS-VOI-008; Range/unit/default open. |
| 137 | `filter.lpf.slope` | LPF slope | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | enum | NO | OPEN | GS-VOI-008; 6/12/18/24 dB/oct. |
| 138 | `filter.hpf.slope` | HPF slope | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | enum | NO | OPEN | GS-VOI-008; 6/12/18/24 dB/oct. |
| 139 | `filter.routing` | Filter routing | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | enum | NO | OPEN | GS-VOI-008; LP / LP+HP / HP. |
| 140 | `filter.lpf.bypass` | LPF bypass | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | boolean | NO | OPEN | GS-VOI-008; Default open. |
| 141 | `filter.hpf.bypass` | HPF bypass | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | boolean | NO | OPEN | GS-VOI-008; Default open. |
| 142 | `filter.lpf.key_tracking` | LPF key tracking amount | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | OPEN | GS-VOI-009; Range/default open. |
| 143 | `filter.hpf.key_tracking` | HPF key tracking amount | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | OPEN | GS-VOI-009; Range/default open. |
| 144 | `sub_osc.octave` | Sub-oscillator octave | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | enum | NO | OPEN | GS-VOI-010; −1/−2 octave choices. |
| 145 | `sub_osc.level` | Sub-oscillator level | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | OPEN | GS-VOI-010; Range/default open. |
| 146 | `sub_osc.poly_balance` | Sub-oscillator poly balance | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | continuous | YES | OPEN | GS-VOI-010; Range/default open. |
| 147 | `sub_osc.quantize` | Sub-oscillator quantization mode | Layer/voice | 4 layers × 1–20 voices/layer (GS-ARC-002) | enum | NO | OPEN | GS-VOI-010; Enum values/default open. |
| 148 | `live_input.level` | Live-input level | Layer | 4 instances (DEC-017) | continuous | OPEN | OPEN | GS-SMG-008/012; Do not alias to recording gain until stage identity is resolved. |
| 149 | `recording.input_gain` | Recording input gain | Layer | 4 instances (DEC-017) | continuous | OPEN | OPEN | GS-SMG-008; ±12 dB stated; separate from live-input level pending signal-stage confirmation. |
| 150 | `live_input.wet` | Live-input wet amount | Layer | 4 instances (DEC-017) | continuous | OPEN | OPEN | GS-SMG-012; GS-ARC-007; Range/default/gain law open. |
| 151 | `live_input.dry` | Live-input dry amount | Layer | 4 instances (DEC-017) | continuous | OPEN | OPEN | GS-SMG-012; GS-ARC-007; Parallel dry-to-master routing is separately required. |
| 152 | `recording.buffer.mode` | Recording buffer size mode | Layer | 4 instances (DEC-017) | enum | NO | OPEN | GS-SMG-011; AUTO/fixed. |
| 153 | `recording.buffer.length` | Fixed recording buffer length | Layer | 4 instances (DEC-017) | continuous | NO | OPEN | GS-SMG-011; Seconds/bars representation and capacity admission open. |
| 154 | `recording.buffer.length_unit` | Recording buffer length unit | Layer | 4 instances (DEC-017) | enum | NO | OPEN | GS-SMG-011; Seconds or bars. |
| 155 | `recording.buffer.channel_mode` | Initial recording buffer channel mode | Layer | 4 instances (DEC-017) | enum | NO | OPEN | GS-SMG-011; Mono/stereo. |
| 156 | `recording.start_mode` | Record start mode | Layer | 4 instances (DEC-017) | enum/command | NO | OPEN | GS-SMG-008; DEC-016; Exact mode enumeration open; Exact mode enumeration open; recording start/stop are commands and are not listed as essential controller-only operations in the current Live Performance table. |
| 157 | `recording.mode` | Recording one-shot/loop mode | Layer | 4 instances (DEC-017) | enum | NO | OPEN | GS-SMG-008; One-shot/loop. |
| 158 | `recording.scrolling.enabled` | Scrolling recording enabled | Layer | 4 instances (DEC-017) | boolean | NO | OPEN | GS-SMG-010; Default open. |
| 159 | `recording.head_distance` | Record/playhead distance | Layer | 4 instances (DEC-017) | continuous | NO | OPEN | GS-SMG-010; Unit/range/default open. |
| 160 | `recording.mono_duplication_mode` | Mono duplication mode | Layer | 4 instances (DEC-017) | enum | NO | OPEN | GS-SMG-008; LL/RR behavior; enum-vs-routing command boundary open. |
| 161 | `lfo.rate` | LFO rate | Layer/LFO | 4 LFOs/layer ×4 layers =16 LFO instances | continuous | YES | OPEN | GS-MOD-001; 0–50 Hz free or tempo-synchronized. |
| 162 | `lfo.rate_mode` | LFO free/sync mode | Layer/LFO | 16 LFO instances | enum | NO | OPEN | GS-MOD-001; Free or tempo-synchronized. |
| 163 | `lfo.sync_division` | LFO sync division | Layer/LFO | 16 LFO instances | enum | NO | OPEN | GS-MOD-001; Division set/default open. |
| 164 | `lfo.waveform` | LFO waveform | Layer/LFO | 16 LFO instances | enum | NO | OPEN | GS-MOD-001; Sine/triangle/rising saw/falling saw/square/random-S&H. |
| 165 | `lfo.phase` | LFO phase | Layer/LFO | 16 LFO instances | continuous | YES | OPEN | GS-MOD-001; Domain/default open. |
| 166 | `lfo.amplitude_quantization` | LFO amplitude quantization | Layer/LFO | 16 LFO instances | continuous/discrete | YES | OPEN | GS-MOD-001; Continuous through two steps; exact domain open. |
| 167 | `lfo.polarity` | LFO polarity | Layer/LFO | 16 LFO instances | enum | NO | OPEN | GS-MOD-001; Four polarity modes. |
| 168 | `lfo.key_sync` | LFO key-sync mode | Layer/LFO | 16 LFO instances | enum | NO | OPEN | GS-MOD-001; Off/On/Legato. |
| 169 | `lfo.phase_mode` | LFO Poly/Mono phase mode | Layer/LFO | 16 LFO instances | enum | NO | OPEN | GS-MOD-001/002; DEC-024; Mono default shared per layer; Poly per-voice phase. |
| 170 | `mod_matrix.row.enabled` | Modulation matrix row enabled | Layer/patch matrix row | ≥50 rows; matrix owner cardinality OPEN | boolean | NO | OPEN | GS-MOD-003; Row capacity is not a parameter-instance count. |
| 171 | `mod_matrix.row.source` | Modulation matrix row source | Layer/patch matrix row | ≥50 rows; matrix owner cardinality OPEN | enum/reference | NO | OPEN | GS-MOD-003/004; Source registry includes MIDI, LFO, envelope, random, XY and sequencer sources. |
| 172 | `mod_matrix.row.curve` | Modulation matrix row curve | Layer/patch matrix row | ≥50 rows; matrix owner cardinality OPEN | enum | NO | OPEN | GS-MOD-003; Curve equation/taper remains open. |
| 173 | `mod_matrix.row.amount` | Modulation matrix row amount | Layer/patch matrix row | ≥50 rows; matrix owner cardinality OPEN | continuous | NO | OPEN | GS-MOD-003; Mapping control; not itself a destination. |
| 174 | `mod_matrix.row.polarity` | Modulation matrix row polarity | Layer/patch matrix row | ≥50 rows; matrix owner cardinality OPEN | enum | NO | OPEN | GS-MOD-003; Four polarity modes in MODULATION_SPECIFICATION. |
| 175 | `mod_matrix.row.destination` | Modulation matrix row destination | Layer/patch matrix row | ≥50 rows; matrix owner cardinality OPEN | reference | NO | OPEN | GS-MOD-003/005; Reference to eligible descriptor; not a separate DSP destination. |
| 176 | `lfo.direct_route.amount` | Direct LFO route amount | Layer/LFO | 16 LFO instances | continuous | NO | OPEN | GS-MOD-006; One destination per LFO; destination reference is mapping state. |
| 177 | `envelope_follower.attack` | Envelope follower attack | Layer | 4 instances (DEC-017) | continuous | OPEN | OPEN | GS-MOD-004; Layer/input source; range/default open. |
| 178 | `envelope_follower.release` | Envelope follower release | Layer | 4 instances (DEC-017) | continuous | OPEN | OPEN | GS-MOD-004; Layer/input source; range/default open. |
| 179 | `envelope_follower.gain` | Envelope follower gain | Layer | 4 instances (DEC-017) | continuous | OPEN | OPEN | GS-MOD-004; Layer/input source; range/default open. |
| 180 | `macro.value` | Macro value | Layer patch macro | 10 macros per patch (DEC-036); number of patches OPEN | continuous | YES | YES | GS-MOD-008; DEC-036; DEC-016; Base value shared per layer patch (DEC-031); assignment records are separate mapping state. |
| 181 | `transport.internal_bpm` | Internal transport BPM | Global transport | Singleton | continuous | OPEN | YES | GS-SEQ-005; DEC-016/019; Range/default/smoothing open. |
| 182 | `sequencer.swing` | Sequencer swing | Global/pattern | Pattern count OPEN | continuous | OPEN | YES | GS-SEQ-003; DEC-016/019; Units/range/transform open. |
| 183 | `sequencer.humanize` | Sequencer humanize | Global/pattern | Pattern count OPEN | continuous | OPEN | YES | GS-SEQ-003; DEC-016/019; Units/range/transform open. |
| 184 | `sequencer.quantization` | Sequencer quantization | Global/pattern | Pattern count OPEN | enum | NO | YES | GS-SEQ-003; DEC-016/019; Grid/triplet/per-pattern modes. |
| 185 | `sequencer.microtiming` | Sequencer microtiming | Pattern/event | Event count OPEN | continuous | OPEN | YES | GS-SEQ-003; DEC-016/019; Event-level timing data; descriptor-vs-event payload boundary open. |
| 186 | `pattern.length` | Pattern length | Pattern | Pattern count OPEN | integer | NO | YES | GS-SEQ-001; DEC-016/019; Variable length; no product-level cap. |
| 187 | `pattern.step_resolution` | Pattern step/edit resolution | Pattern | Pattern count OPEN | enum | NO | YES | GS-SEQ-001; DEC-016/019; Variable resolution; exact values open. |
| 188 | `performance.fill.enabled` | Performance Fill enabled | Global/performance | Singleton | boolean | NO | YES | GS-SEQ-011; DEC-016/019; Latched toggle. |
| 189 | `performance.fill.intensity` | Performance Fill intensity | Global/performance | Singleton | continuous | OPEN | YES | GS-SEQ-011; DEC-016/019; Continuous intensity; range/transform open. |
| 190 | `performance.layer.play_drone` | Layer play/drone mode | Layer | 4 instances | enum/boolean | NO | YES | GS-SEQ-008/011; DEC-016; Controller-reachable; exact state encoding open. |
| 191 | `performance.layer.position` | Per-layer Position performance control (controller alias) | Layer | 4 operation targets; Granular aliases row 18; Sampler target unresolved | control alias / operation target | N/A | YES | GS-SEQ-009; DEC-016; proposed Granular target is layer-owned `grain.source_position`; not a second stored descriptor. Sampler target requires owner clarification. See PHASE3_QT12_PERFORMANCE_POSITION_AND_SPATIAL_SCOPE_AUDIT.md. |
| 192 | `fx.slot.dry` | FX slot dry amount | Layer/FX slot | 4 layers ×4 slots =16 slot instances | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §1–4; Common per-slot mix control. |
| 193 | `fx.slot.wet` | FX slot wet amount | Layer/FX slot | 4 layers ×4 slots =16 slot instances | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §1–4; Common per-slot mix control. |
| 194 | `fx.slot.enabled` | FX slot enabled/bypass | Layer/FX slot | 4 layers ×4 slots =16 slot instances | boolean | NO | OPEN | EFFECTS_SPECIFICATION.md §2/7; Persisted slot state; whether parameter descriptor or structural state remains open. |
| 195 | `fx.send.audio_input_gain` | FX audio-input send gain | Layer | 4 instances | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §2; Benchmark-derived −100…+24 dB candidate; product range not approved. |
| 196 | `fx.send.synth_gain` | FX synth send gain | Layer | 4 instances | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §2; Benchmark-derived −100…+24 dB candidate; product range not approved. |
| 197 | `fx.delay.delay_time_length` | delay — Delay time/length | Layer/FX slot | Up to 4 slots/layer ×4 layers; active control count depends on selected slot type | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §3–5; Exact unit/range/default/curve OPEN; duplicate effect types are not an R1 commitment. |
| 198 | `fx.delay.feedback_amount` | delay — feedback amount | Layer/FX slot | Up to 4 slots/layer ×4 layers; active control count depends on selected slot type | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §3–5; Exact unit/range/default/curve OPEN; duplicate effect types are not an R1 commitment. |
| 199 | `fx.ping_pong_delay.ping_pong_delay_time_length` | ping pong delay — Ping-pong Delay time/length | Layer/FX slot | Up to 4 slots/layer ×4 layers; active control count depends on selected slot type | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §3–5; Exact unit/range/default/curve OPEN; duplicate effect types are not an R1 commitment. |
| 200 | `fx.ping_pong_delay.feedback_amount` | ping pong delay — feedback amount | Layer/FX slot | Up to 4 slots/layer ×4 layers; active control count depends on selected slot type | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §3–5; Exact unit/range/default/curve OPEN; duplicate effect types are not an R1 commitment. |
| 201 | `fx.reverb.reverb_room_size` | reverb — Reverb room size | Layer/FX slot | Up to 4 slots/layer ×4 layers; active control count depends on selected slot type | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §3–5; Exact unit/range/default/curve OPEN; duplicate effect types are not an R1 commitment. |
| 202 | `fx.reverb.damping` | reverb — damping | Layer/FX slot | Up to 4 slots/layer ×4 layers; active control count depends on selected slot type | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §3–5; Exact unit/range/default/curve OPEN; duplicate effect types are not an R1 commitment. |
| 203 | `fx.reverb.width` | reverb — width | Layer/FX slot | Up to 4 slots/layer ×4 layers; active control count depends on selected slot type | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §3–5; Exact unit/range/default/curve OPEN; duplicate effect types are not an R1 commitment. |
| 204 | `fx.chorus.chorus_rate` | chorus — Chorus rate | Layer/FX slot | Up to 4 slots/layer ×4 layers; active control count depends on selected slot type | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §3–5; Exact unit/range/default/curve OPEN; duplicate effect types are not an R1 commitment. |
| 205 | `fx.chorus.feedback` | chorus — feedback | Layer/FX slot | Up to 4 slots/layer ×4 layers; active control count depends on selected slot type | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §3–5; Exact unit/range/default/curve OPEN; duplicate effect types are not an R1 commitment. |
| 206 | `fx.chorus.centre` | chorus — centre | Layer/FX slot | Up to 4 slots/layer ×4 layers; active control count depends on selected slot type | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §3–5; Exact unit/range/default/curve OPEN; duplicate effect types are not an R1 commitment. |
| 207 | `fx.chorus.bandwidth` | chorus — bandwidth | Layer/FX slot | Up to 4 slots/layer ×4 layers; active control count depends on selected slot type | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §3–5; Exact unit/range/default/curve OPEN; duplicate effect types are not an R1 commitment. |
| 208 | `fx.eq3.eq3_low_gain` | eq3 — EQ3 low gain | Layer/FX slot | Up to 4 slots/layer ×4 layers; active control count depends on selected slot type | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §3–5; Exact unit/range/default/curve OPEN; duplicate effect types are not an R1 commitment. |
| 209 | `fx.eq3.mid_gain` | eq3 — mid gain | Layer/FX slot | Up to 4 slots/layer ×4 layers; active control count depends on selected slot type | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §3–5; Exact unit/range/default/curve OPEN; duplicate effect types are not an R1 commitment. |
| 210 | `fx.eq3.high_gain` | eq3 — high gain | Layer/FX slot | Up to 4 slots/layer ×4 layers; active control count depends on selected slot type | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §3–5; Exact unit/range/default/curve OPEN; duplicate effect types are not an R1 commitment. |
| 211 | `fx.eq3.low_mid_crossover_frequency` | eq3 — low-mid crossover frequency | Layer/FX slot | Up to 4 slots/layer ×4 layers; active control count depends on selected slot type | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §3–5; Exact unit/range/default/curve OPEN; duplicate effect types are not an R1 commitment. |
| 212 | `fx.eq3.mid_high_crossover_frequency` | eq3 — mid-high crossover frequency | Layer/FX slot | Up to 4 slots/layer ×4 layers; active control count depends on selected slot type | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §3–5; Exact unit/range/default/curve OPEN; duplicate effect types are not an R1 commitment. |
| 213 | `fx.saturator.saturator_drive` | saturator — Saturator drive | Layer/FX slot | Up to 4 slots/layer ×4 layers; active control count depends on selected slot type | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §3–5; Exact unit/range/default/curve OPEN; duplicate effect types are not an R1 commitment. |
| 214 | `fx.saturator.post_gain` | saturator — post gain | Layer/FX slot | Up to 4 slots/layer ×4 layers; active control count depends on selected slot type | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §3–5; Exact unit/range/default/curve OPEN; duplicate effect types are not an R1 commitment. |
| 215 | `fx.compressor.compressor_threshold` | compressor — Compressor threshold | Layer/FX slot | Up to 4 slots/layer ×4 layers; active control count depends on selected slot type | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §3–5; Exact unit/range/default/curve OPEN; duplicate effect types are not an R1 commitment. |
| 216 | `fx.compressor.knee` | compressor — knee | Layer/FX slot | Up to 4 slots/layer ×4 layers; active control count depends on selected slot type | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §3–5; Exact unit/range/default/curve OPEN; duplicate effect types are not an R1 commitment. |
| 217 | `fx.compressor.ratio` | compressor — ratio | Layer/FX slot | Up to 4 slots/layer ×4 layers; active control count depends on selected slot type | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §3–5; Exact unit/range/default/curve OPEN; duplicate effect types are not an R1 commitment. |
| 218 | `fx.compressor.attack` | compressor — attack | Layer/FX slot | Up to 4 slots/layer ×4 layers; active control count depends on selected slot type | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §3–5; Exact unit/range/default/curve OPEN; duplicate effect types are not an R1 commitment. |
| 219 | `fx.compressor.release` | compressor — release | Layer/FX slot | Up to 4 slots/layer ×4 layers; active control count depends on selected slot type | continuous | YES | OPEN | EFFECTS_SPECIFICATION.md §3–5; Exact unit/range/default/curve OPEN; duplicate effect types are not an R1 commitment. |

## 3. Independent count reconciliation (candidate baseline only)

| Metric | Current candidate result | Interpretation / limitation |
|---|---:|---|
| Parameter-descriptor candidate rows | **218** | §2 has 219 numbered entries: 218 parameter candidates plus one controller alias (row 191). Includes the unverified Layer Pan candidate; not an approved final unique R1 count. |
| Explicitly modulatable candidate rows | **97** | Source-policy eligible descriptor candidates only; not a verified GS-MOD-005 destination count because aliases, scope and dynamic slot/voice expansion remain open. |
| Explicitly non-modulatable candidate rows | **101** | Discrete, mapping/reference or non-destination candidates under current classification. |
| Modulation eligibility unresolved | **20** | Must not be counted as destinations until descriptor policy is decided. |
| Explicitly MIDI-mappable candidate rows / aliases | **20** | Candidate-row classification only; includes the controller alias row 191 and is not a unique MIDI-target count. |
| MIDI eligibility unresolved | **198** | Cannot be promoted to MIDI-mappable by inference. |
| Explicitly not MIDI-mappable | **1** | Current structural/discrete exclusions; some enum controls may still be mappable after explicit review. |

### Expanded runtime instances — do not collapse into the unique-row count

- Layer-scoped rows expand to four layer instances where stated. The Granular base Position candidate is Layer-scoped (four stored values); per-voice modulation results are derived runtime values, not extra stored descriptors.
- LFO descriptors: 9 semantic rows × 16 LFO instances = **144** descriptor instances.
- Envelope descriptors: 64 semantic rows per voice × 4–80 active voices across the four layers = **256–5,120** possible runtime instances, using the approved 1–20 voices/layer bound. This is a cardinality envelope, not a resource or CPU claim.
- Matrix row fields: 6 semantic field definitions × at least 50 rows × matrix-count. The number/ownership of matrices is not settled; do not multiply by four until the product state model confirms it.
- Macro value: 1 semantic descriptor template × 10 macros per patch. Patch count is not capped here.
- FX: 2 common mix controls plus 23 effect-specific control templates; there are 16 slot containers. Each slot selects one effect type, so simultaneous active control count depends on the chosen type (4–7 controls per slot, including dry/wet), not 25 × 16.
- Voice/layer/event/pattern fields with unresolved storage scope remain formulaic; no single expanded-instance total is asserted.

## 4. Explicit non-descriptor dispositions

| Candidate item | Disposition | Source |
|---|---|---|
| `grain.density` — Grain density = rate × size | Excluded from ordinary parameter descriptor rows: Derived/read-only; GS-GRN-003 |
| `voice.sustain_runtime` — MIDI sustain/hold response | Excluded from ordinary parameter descriptor rows: Protocol/runtime state; GS-VOI-002 |
| `sample.import.normalize` — Normalize-on-import | Excluded from ordinary parameter descriptor rows: Import operation option; GS-SMG-004 |
| `performance.layer.position` — Per-layer Position performance operation | Controller alias, not a second stored Granular descriptor; Sampler target unresolved; GS-SEQ-009 / GS-GRN-004 |
| `performance.layer.position` — Per-layer Position performance operation | Controller alias, not a second stored descriptor for Granular; Sampler target remains unresolved; GS-SEQ-009 / GS-GRN-004 |
| `sample.edit.crop` — Crop mode/target and crop commit | Excluded from ordinary parameter descriptor rows: Structural edit command/state; GS-SMG-004/007 |
| `sample.view.zoom_scroll` — Waveform zoom/scroll | Excluded from ordinary parameter descriptor rows: UI-only view state; GS-SMG-005 |
| `sample.asset.normalize` — Normalize sample asset | Excluded from ordinary parameter descriptor rows: Asset edit operation; GS-SMG-004 |
| `chord.capture` — Chord record/hold | Excluded from ordinary parameter descriptor rows: Performance command/captured structured state; GS-CHD-004 |
| `chord.note_payload` — Up to 12 chord slots/note payload | Excluded from ordinary parameter descriptor rows: Structured patch data; GS-CHD-001 |
| `chord.distribution` — Chord distribution mode | Excluded from ordinary parameter descriptor rows: Engine-derived behavior, not established as a user control; GS-CHD-002 |
| `scale.user_data` — User scale data | Excluded from ordinary parameter descriptor rows: Structured scale asset/state; GS-CHD-005 |
| `mod.sources` — Mod wheel/key/velocity/pitch bend/aftertouch/MPE/random/XY/sequencer/follower sources | Excluded from ordinary parameter descriptor rows: Source signals/protocol context, not target parameter descriptors; GS-MOD-004 |
| `mod.macro_assignments` — Macro destination/start/end/curve/invert assignments | Excluded from ordinary parameter descriptor rows: Mapping records, not macro value descriptors; GS-MOD-008 |
| `mod.monitor` — Summed modulation/recent destinations | Excluded from ordinary parameter descriptor rows: Observational UI state; GS-MOD-009 |
| `sequencer.event_data` — Event pitch, event parameter payload, locks and modulation lane values | Excluded from ordinary parameter descriptor rows: Pattern/event data structures; GS-SEQ-001/002 |
| `sequencer.navigation` — Pattern select/chain/Performance Set order | Excluded from ordinary parameter descriptor rows: Commands and ordered pattern state; GS-SEQ-004 |
| `sequencer.edit_commands` — Draft/save/undo/redo | Excluded from ordinary parameter descriptor rows: Editing commands/transaction state; GS-SEQ-012 |
| `freeze.commands` — Per-layer/global Freeze and thaw | Excluded from ordinary parameter descriptor rows: Stateful structural commands; GS-SMG-021; DEC-042 |
| `fx.slot.order_type` — FX slot order and effect-type selection | Excluded from ordinary parameter descriptor rows: Structural chain state/commands; GS-ARC-007 |
| `transport.protocol` — Playing/stopped, MIDI Clock, Link, DAW transport | Excluded from ordinary parameter descriptor rows: Transport protocol/runtime state; DEC-019/039 |

Controller-only actions that must be covered by a separate command/mapping contract include panic/all-notes-off, chord capture/hold, Freeze/thaw, sequencer transport and pattern navigation, event/step editing, pattern draft/save/undo/redo, and MIDI Learn entry/exit. These are not made continuous parameter descriptors by the controller-only requirement (DEC-016/021; GS-MID-008; GS-CHD-004; GS-SEQ-001…012; GS-SMG-021; DEC-042). The operation-to-target matrix and bounded dispatch proposal are now documented in [PHASE3_STANDALONE_CONTROLLER_ACTION_MAPPING_AUDIT.md](PHASE3_STANDALONE_CONTROLLER_ACTION_MAPPING_AUDIT.md); action keys remain non-canonical review keys.

## 5. Unresolved reconciliation items

1. **Canonical scope grammar:** the candidate grammar has one scope/index, while several controls are simultaneously layer-, voice-, envelope-type- and stage-scoped. A composite-key or parent-object addressing rule is required before canonical IDs can be approved.
2. **Alias resolution:** layer pan vs grain pan vs performance position; grain source position vs scan position; shared Sampler/Granular spray, pan-spray, direction and scan; pitch-bend/transpose ownership; live-input level vs recording input gain; and repeated dry/wet concepts need semantic equivalence tests before rows are merged.
3. **Descriptor vs structured state:** engine selection, MIDI channel assignment, sample region markers, chord slots, sample-edit crossfade, recording modes, matrix source/destination references, pattern metadata and FX slot enablement need explicit registry/state classification.
4. **MIDI eligibility:** the explicit YES set is a conservative lower bound. The 8-knob engine section and all sequencer editing operations require a separate operation-to-controller map; they do not justify marking every underlying field MIDI-mappable.
5. **Modulation eligibility:** the YES set applies only to explicit continuous destination domains. Discrete stepped modulation, layer mix, live-input controls, sequencer controls and effect slot state require explicit product/technical policy.
6. **FX slot expansion:** R1 requires four slots per layer and seven effect types; duplicate same-type instances are not required. The active per-slot descriptor set is type-dependent.
7. **Parameter count:** 217 is a candidate-row count, not the final unique count. The final unique, expanded-instance, modulation-destination and MIDI-mappable metrics must be signed off independently after the above decisions.

## 6. Required metadata completion per row

The following fields remain separate from this candidate inventory and must be completed or explicitly marked OPEN before SG-08 can close: canonical ID/grammar; descriptor type confirmation; unit; plain range or enum values; default; normalized mapping; response curve/version; smoothing/update class; persistence scope/schema version; modulatable and MIDI-mappable decision; acceptance fixture mapping; deprecation/migration behavior.

## 7. Planned validation links

- **PREG-01:** every R1 parameter-like requirement represented or explicitly dispositioned.
- **PREG-02:** unique semantic definitions distinct from expanded instances.
- **PREG-03:** deterministic expansion for four layers, 16 LFOs, 10 macros/patch and 16 FX slot containers.
- **PREG-04:** no L2/L3/OPT or deferred host-only fields leak into R1.
- **PREG-05:** complete metadata or explicit OPEN marker for every descriptor.
- **PREG-06…15:** derived-value exclusion, structural/protocol separation, modulation and MIDI eligibility, persistence, uniqueness, and RT-safe resolution as specified in the family inventory and registry audit.

**Disposition:** this is the first reviewable one-row-per-candidate-semantic-control inventory. It materially advances Q-T12 but does not close it. Owner review is still required for the canonical grammar, alias resolution and final inventory; no implementation, benchmark, Phase 5 execution or AU/VST3 work is authorized.


## 5. Alias reconciliation

The current source-based alias dispositions, including the two added Sampler per-note controls and cross-engine Direction/Scan candidates, are maintained in [PHASE3_QT12_SAMPLER_AND_CROSS_ENGINE_ALIAS_RECONCILIATION.md](PHASE3_QT12_SAMPLER_AND_CROSS_ENGINE_ALIAS_RECONCILIATION.md). The 219 rows remain candidate descriptors, not a final unique semantic count. No unresolved pair was merged, and no canonical ID was approved.
