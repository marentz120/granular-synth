# Phase 3 R1 Architecture Traceability

**Version:** 0.7 — Standalone gate dependency and owner-decision sequencing (2026-11-30)  
**Status:** Initial 124-row mapping against `GRANULAR_SYNTH_REQUIREMENTS.md` v1.0. This is an architecture coverage proposal, not evidence that the modules are implemented or tested.  
**Baseline:** DEC-041 and `R1_RELEASE_SCOPE_MATRIX.md`.

## 1. Coverage method

Each approved R1 requirement is assigned to:
- a primary architecture owner/module;
- a cross-module interface where applicable;
- an observable validation family.

The domain-level mapping below is refined by `PHASE3_INTERFACE_CONTRACTS.md`, which defines 12 cross-domain interface contracts, ownership, timing, failure behavior and minimum validation obligations. That refinement is still a proposal and does not constitute passing test evidence.

The table maps all 124 R1 rows from the approved inventory. A mapping is not an acceptance test pass. Numeric performance criteria remain Phase 5/7 work.

## 2. Requirement-to-architecture mapping

| Requirement area | R1 requirement IDs | Primary module / owner | Key interfaces | Validation family |
|---|---|---|---|---|
| Platform | GS-PLT-001…004 | `host/`, `core/`, `state/` | Standalone/AU/VST3 adapters; shared engine; render contract | Build, plugin validation, host smoke, deterministic equivalence |
| Architecture/layers | GS-ARC-001…008 | `engine/layer`, `engine/voice`, `engine/grain`, `engine/fx`, `host/` | Four layer runtimes; global scheduler; layer/master buses | Four-layer routing, voice/grain limits, deterministic overload, signal-flow tests |
| Granular engine | GS-GRN-001…020 | `engine/grain`, `core/dsp`, `sample/` | Scheduler, grain pool, window bank, interpolation, sample handle, RNG | Spawn timing, parameter math, windows, aliasing, discontinuity and CPU tests |
| Chord/scale/arp | GS-CHD-001…005 | `engine/voice`, `engine/grain`, `engine/seq` | Chord state, pitch/scale mapper, arp scheduler, note events | Chord distribution, note ordering, scale quantization, arp determinism |
| Sampler | GS-SMP-001…004 | `engine/engines/SamplerEngine`, `sample/`, `engine/voice` | Playback head, loop state, interpolation, voice allocation | Forward/reverse, loop/one-shot/bounce, loop release, interpolation, retrigger |
| Voice | GS-VOI-001…006, GS-VOI-008…010 | `engine/voice`, `core/dsp`, `engine/mod` | Voice allocator, envelopes, filters, sub-osc, MPE note map | Stealing continuity, CC64, glide, velocity, pitch bend, envelope/filter response |
| Sample management / I/O | GS-SMG-001…012, GS-SMG-017, GS-SMG-019…021 | `sample/`, `host/`, `state/` | Decoder, immutable sample, recorder, live input, freeze snapshot, export, state | File-format matrix, load/swap, recording soak, sample duration, Freeze semantics, callback RT-safety |
| Modulation | GS-MOD-001…009 | `engine/mod`, `state/`, `core/dsp` | LFO, source/destination registry, matrix, macro values, modulation snapshots | LFO modes, matrix reachability, macro semantics, modulation smoothness |
| Sequencer | GS-SEQ-001…005, GS-SEQ-008…009, GS-SEQ-011…012 | `engine/seq`, `engine/voice`, `engine/mod`, `state/` | Shared transport, pattern/event model, event scheduler, draft/undo state | Timing, sync, pattern switching, fill/mute, live edit, draft/undo and controller tests |
| MIDI | GS-MID-001…003, GS-MID-005…008 | `host/`, `engine/voice`, `engine/seq`, `state/` | MIDI adapter, MPE router, mapping registry, Program Change bank, clock adapter | Channel routing, MPE isolation, CC/NRPN, Program Change, Clock, panic |
| Effects | GS-FX-001…002, GS-FX-004, GS-FX-006 | `engine/fx`, `engine/layer`, `state/` | Four-slot chain, send paths, effect parameter registry, tail policy | FX routing, automation/modulation, tail/cut and swap tests |
| Presets/library | GS-PRS-001…009 | `state/`, `sample/`, `engine/seq` | Sample/Patch/Multi/Project model, Pattern Library, serialization, migration, undo | Save/restore, relink/collect, migration, copy/paste, undo/redo |
| UI | GS-UI-001…007 | `ui/`, `host/`, `state/` | Snapshot model, editor views, parameter gestures, controller mapping | UI responsiveness, HiDPI/accessibility, waveform/grain display, same editor component |
| Non-functional | GS-NFR-001…013 | Cross-cutting: `core/rt`, `host/`, `sample/`, `state/`, CI | RT guardrails, deterministic renderer, metrics, recovery and signing | RT-safety, CPU/RAM/latency, golden renders, host matrix, corrupted-state recovery |

## 3. Exact inventory reconciliation

| Area | Count |
|---|---:|
| PLT | 4 |
| ARC | 8 |
| GRN | 20 |
| CHD | 5 |
| SMP | 4 |
| VOI | 9 |
| SMG | 16 |
| MOD | 9 |
| SEQ | 9 |
| MID | 7 |
| FX | 4 |
| PRS | 9 |
| UI | 7 |
| NFR | 13 |
| **Total R1 rows mapped** | **124** |

The R1 mapping includes the R1 portion of split-tier requirements:
- GS-ARC-005: Granular and Sampler are R1; Granular Slice is deferred.
- GS-SMG-005: waveform overview is R1; spectrogram is L2.
- GS-MOD-004: R1 CV/modulation behavior only; Draw XY remains outside the R1 commitment where specified by the source row.
- Other mixed-scope rows retain their precise R1 subset as defined in `GRANULAR_SYNTH_REQUIREMENTS.md` v1.0 and `R1_RELEASE_SCOPE_MATRIX.md`.

## 4. Cross-cutting interface contracts still required

| Interface | Producer → consumer | Contract required |
|---|---|---|
| Parameter registry | UI/host/state → DSP/modulation/MIDI | Stable string and numeric IDs, ranges, curves, flags, smoothing and migration |
| Structural command | UI/loader/state → audio | Fully prepared immutable payload, bounded queue, safe-point swap, retirement |
| Audio snapshot | DSP → UI/meters | Fixed-size, non-blocking, versioned observational data |
| Sample handle | Loader/state → engine/voice | Immutable sample data, lifetime and safe retirement |
| MIDI event | Host/device → voice/sequencer | Timestamp/sample offset, channel/MPE context, deterministic ordering |
| Transport snapshot | Host/internal/MIDI Clock/Link → sequencer | Single clock authority, PPQ/tempo/playing state and seek/reset semantics |
| Recording buffer | Input/engine → sample/state/export | Single-writer ownership, bounded capacity, stable snapshot and overflow policy |
| Freeze snapshot | Source recorder/sample → layer engine | Immutable captured region, safe publish/thaw, memory ownership and failure state |
| Plugin state | Host ↔ state/sample | Versioned snapshot, embedded unsaved recordings, external sample references, recovery |
| Audio buses | Host/device ↔ layer/master mixer | Explicit channel layout, active/inactive bus behavior and fallback semantics |

## 5. Interface-level refinement

See `PHASE3_INTERFACE_CONTRACTS.md` for IF-01…IF-12. It defines the cross-domain contract obligations for host processing, parameter registry, structural commands, UI snapshots, sample assets, recording, Freeze, transport, MIDI, audio routing, plugin state and deterministic rendering. The area-to-interface index in that document refines the broad interface column above.

The 124 requirement rows now have individual module/interface/validation-family assignments. Exact C++ class/API signatures, method contracts, data layouts and per-test pass conditions remain an engineering specification task before implementation approval.

## 6. Per-requirement interface mapping (124 R1 rows)

The following expansion maps each approved R1 row individually to its primary module owner, applicable IF contracts and planned validation family. These are proposed design/validation assignments, not implementation evidence or passing tests. Requirement descriptions and tier authority remain in `GRANULAR_SYNTH_REQUIREMENTS.md` v1.0 and `R1_RELEASE_SCOPE_MATRIX.md`.

| Requirement | Primary module owner | Interfaces | Validation family (planned) |
|---|---|---|---|
| GS-PLT-001 | host/ | IF-01, IF-11, IF-12 | host callback, plugin state, deterministic render |
| GS-PLT-002 | host/ | IF-01, IF-11, IF-12 | host callback, plugin state, deterministic render |
| GS-PLT-003 | host/ | IF-01, IF-11, IF-12 | host callback, plugin state, deterministic render |
| GS-PLT-004 | host/ | IF-01, IF-11, IF-12 | host callback, plugin state, deterministic render |
| GS-ARC-001 | engine/layer, engine/voice, engine/grain, engine/fx | IF-01, IF-03, IF-09, IF-10, IF-12 | layer isolation, routing, voice/grain scheduling, overload |
| GS-ARC-002 | engine/layer, engine/voice, engine/grain, engine/fx | IF-01, IF-03, IF-09, IF-10, IF-12 | layer isolation, routing, voice/grain scheduling, overload |
| GS-ARC-003 | engine/layer, engine/voice, engine/grain, engine/fx | IF-01, IF-03, IF-09, IF-10, IF-12 | layer isolation, routing, voice/grain scheduling, overload |
| GS-ARC-004 | engine/layer, engine/voice, engine/grain, engine/fx | IF-01, IF-03, IF-09, IF-10, IF-12 | layer isolation, routing, voice/grain scheduling, overload |
| GS-ARC-005 | engine/layer, engine/voice, engine/grain, engine/fx | IF-01, IF-03, IF-09, IF-10, IF-12 | layer isolation, routing, voice/grain scheduling, overload |
| GS-ARC-006 | engine/layer, engine/voice, engine/grain, engine/fx | IF-01, IF-03, IF-09, IF-10, IF-12 | layer isolation, routing, voice/grain scheduling, overload |
| GS-ARC-007 | engine/layer, engine/voice, engine/grain, engine/fx | IF-01, IF-03, IF-09, IF-10, IF-12 | layer isolation, routing, voice/grain scheduling, overload |
| GS-ARC-008 | engine/layer, engine/voice, engine/grain, engine/fx | IF-01, IF-03, IF-09, IF-10, IF-12 | layer isolation, routing, voice/grain scheduling, overload |
| GS-GRN-001 | engine/grain, core/dsp, sample/ | IF-02, IF-03, IF-05, IF-09, IF-10, IF-12 | grain timing, parameter math, window/interpolation, aliasing, seeded render |
| GS-GRN-002 | engine/grain, core/dsp, sample/ | IF-02, IF-03, IF-05, IF-09, IF-10, IF-12 | grain timing, parameter math, window/interpolation, aliasing, seeded render |
| GS-GRN-003 | engine/grain, core/dsp, sample/ | IF-02, IF-03, IF-05, IF-09, IF-10, IF-12 | grain timing, parameter math, window/interpolation, aliasing, seeded render |
| GS-GRN-004 | engine/grain, core/dsp, sample/ | IF-02, IF-03, IF-05, IF-09, IF-10, IF-12 | grain timing, parameter math, window/interpolation, aliasing, seeded render |
| GS-GRN-005 | engine/grain, core/dsp, sample/ | IF-02, IF-03, IF-05, IF-09, IF-10, IF-12 | grain timing, parameter math, window/interpolation, aliasing, seeded render |
| GS-GRN-006 | engine/grain, core/dsp, sample/ | IF-02, IF-03, IF-05, IF-09, IF-10, IF-12 | grain timing, parameter math, window/interpolation, aliasing, seeded render |
| GS-GRN-007 | engine/grain, core/dsp, sample/ | IF-02, IF-03, IF-05, IF-09, IF-10, IF-12 | grain timing, parameter math, window/interpolation, aliasing, seeded render |
| GS-GRN-008 | engine/grain, core/dsp, sample/ | IF-02, IF-03, IF-05, IF-09, IF-10, IF-12 | grain timing, parameter math, window/interpolation, aliasing, seeded render |
| GS-GRN-009 | engine/grain, core/dsp, sample/ | IF-02, IF-03, IF-05, IF-09, IF-10, IF-12 | grain timing, parameter math, window/interpolation, aliasing, seeded render |
| GS-GRN-010 | engine/grain, core/dsp, sample/ | IF-02, IF-03, IF-05, IF-09, IF-10, IF-12 | grain timing, parameter math, window/interpolation, aliasing, seeded render |
| GS-GRN-011 | engine/grain, core/dsp, sample/ | IF-02, IF-03, IF-05, IF-09, IF-10, IF-12 | grain timing, parameter math, window/interpolation, aliasing, seeded render |
| GS-GRN-012 | engine/grain, core/dsp, sample/ | IF-02, IF-03, IF-05, IF-09, IF-10, IF-12 | grain timing, parameter math, window/interpolation, aliasing, seeded render |
| GS-GRN-013 | engine/grain, core/dsp, sample/ | IF-02, IF-03, IF-05, IF-09, IF-10, IF-12 | grain timing, parameter math, window/interpolation, aliasing, seeded render |
| GS-GRN-014 | engine/grain, core/dsp, sample/ | IF-02, IF-03, IF-05, IF-09, IF-10, IF-12 | grain timing, parameter math, window/interpolation, aliasing, seeded render |
| GS-GRN-015 | engine/grain, core/dsp, sample/ | IF-02, IF-03, IF-05, IF-09, IF-10, IF-12 | grain timing, parameter math, window/interpolation, aliasing, seeded render |
| GS-GRN-016 | engine/grain, core/dsp, sample/ | IF-02, IF-03, IF-05, IF-09, IF-10, IF-12 | grain timing, parameter math, window/interpolation, aliasing, seeded render |
| GS-GRN-017 | engine/grain, core/dsp, sample/ | IF-02, IF-03, IF-05, IF-09, IF-10, IF-12 | grain timing, parameter math, window/interpolation, aliasing, seeded render |
| GS-GRN-018 | engine/grain, core/dsp, sample/ | IF-02, IF-03, IF-05, IF-09, IF-10, IF-12 | grain timing, parameter math, window/interpolation, aliasing, seeded render |
| GS-GRN-019 | engine/grain, core/dsp, sample/ | IF-02, IF-03, IF-05, IF-09, IF-10, IF-12 | grain timing, parameter math, window/interpolation, aliasing, seeded render |
| GS-GRN-020 | engine/grain, core/dsp, sample/ | IF-02, IF-03, IF-05, IF-09, IF-10, IF-12 | grain timing, parameter math, window/interpolation, aliasing, seeded render |
| GS-CHD-001 | engine/voice, engine/grain, engine/seq | IF-08, IF-09, IF-12 | chord distribution, note ordering, scale/arp determinism |
| GS-CHD-002 | engine/voice, engine/grain, engine/seq | IF-08, IF-09, IF-12 | chord distribution, note ordering, scale/arp determinism |
| GS-CHD-003 | engine/voice, engine/grain, engine/seq | IF-08, IF-09, IF-12 | chord distribution, note ordering, scale/arp determinism |
| GS-CHD-004 | engine/voice, engine/grain, engine/seq | IF-08, IF-09, IF-12 | chord distribution, note ordering, scale/arp determinism |
| GS-CHD-005 | engine/voice, engine/grain, engine/seq | IF-08, IF-09, IF-12 | chord distribution, note ordering, scale/arp determinism |
| GS-SMP-001 | engine/engines/SamplerEngine, sample/, engine/voice | IF-02, IF-03, IF-05, IF-09, IF-10, IF-12 | playback/loop boundaries, note events, sample lifetime, interpolation |
| GS-SMP-002 | engine/engines/SamplerEngine, sample/, engine/voice | IF-02, IF-03, IF-05, IF-09, IF-10, IF-12 | playback/loop boundaries, note events, sample lifetime, interpolation |
| GS-SMP-003 | engine/engines/SamplerEngine, sample/, engine/voice | IF-02, IF-03, IF-05, IF-09, IF-10, IF-12 | playback/loop boundaries, note events, sample lifetime, interpolation |
| GS-SMP-004 | engine/engines/SamplerEngine, sample/, engine/voice | IF-02, IF-03, IF-05, IF-09, IF-10, IF-12 | playback/loop boundaries, note events, sample lifetime, interpolation |
| GS-VOI-001 | engine/voice, core/dsp, engine/mod | IF-02, IF-03, IF-09, IF-10, IF-12 | voice allocation/stealing, envelopes, filters, pitch/MPE |
| GS-VOI-002 | engine/voice, core/dsp, engine/mod | IF-02, IF-03, IF-09, IF-10, IF-12 | voice allocation/stealing, envelopes, filters, pitch/MPE |
| GS-VOI-003 | engine/voice, core/dsp, engine/mod | IF-02, IF-03, IF-09, IF-10, IF-12 | voice allocation/stealing, envelopes, filters, pitch/MPE |
| GS-VOI-004 | engine/voice, core/dsp, engine/mod | IF-02, IF-03, IF-09, IF-10, IF-12 | voice allocation/stealing, envelopes, filters, pitch/MPE |
| GS-VOI-005 | engine/voice, core/dsp, engine/mod | IF-02, IF-03, IF-09, IF-10, IF-12 | voice allocation/stealing, envelopes, filters, pitch/MPE |
| GS-VOI-006 | engine/voice, core/dsp, engine/mod | IF-02, IF-03, IF-09, IF-10, IF-12 | voice allocation/stealing, envelopes, filters, pitch/MPE |
| GS-VOI-008 | engine/voice, core/dsp, engine/mod | IF-02, IF-03, IF-09, IF-10, IF-12 | voice allocation/stealing, envelopes, filters, pitch/MPE |
| GS-VOI-009 | engine/voice, core/dsp, engine/mod | IF-02, IF-03, IF-09, IF-10, IF-12 | voice allocation/stealing, envelopes, filters, pitch/MPE |
| GS-VOI-010 | engine/voice, core/dsp, engine/mod | IF-02, IF-03, IF-09, IF-10, IF-12 | voice allocation/stealing, envelopes, filters, pitch/MPE |
| GS-SMG-001 | sample/, host/, state/ | IF-01, IF-05, IF-06, IF-07, IF-11 | decode/load, record soak/taps, Freeze, state/relink |
| GS-SMG-002 | sample/, host/, state/ | IF-01, IF-05, IF-06, IF-07, IF-11 | decode/load, record soak/taps, Freeze, state/relink |
| GS-SMG-003 | sample/, host/, state/ | IF-01, IF-05, IF-06, IF-07, IF-11 | decode/load, record soak/taps, Freeze, state/relink |
| GS-SMG-004 | sample/, host/, state/ | IF-01, IF-05, IF-06, IF-07, IF-11 | decode/load, record soak/taps, Freeze, state/relink |
| GS-SMG-005 | sample/, host/, state/ | IF-01, IF-05, IF-06, IF-07, IF-11 | decode/load, record soak/taps, Freeze, state/relink |
| GS-SMG-006 | sample/, host/, state/ | IF-01, IF-05, IF-06, IF-07, IF-11 | decode/load, record soak/taps, Freeze, state/relink |
| GS-SMG-007 | sample/, host/, state/ | IF-01, IF-05, IF-06, IF-07, IF-11 | decode/load, record soak/taps, Freeze, state/relink |
| GS-SMG-008 | sample/, host/, state/ | IF-01, IF-05, IF-06, IF-07, IF-11 | decode/load, record soak/taps, Freeze, state/relink |
| GS-SMG-009 | sample/, host/, state/ | IF-01, IF-05, IF-06, IF-07, IF-11 | decode/load, record soak/taps, Freeze, state/relink |
| GS-SMG-010 | sample/, host/, state/ | IF-01, IF-05, IF-06, IF-07, IF-11 | decode/load, record soak/taps, Freeze, state/relink |
| GS-SMG-011 | sample/, host/, state/ | IF-01, IF-05, IF-06, IF-07, IF-11 | decode/load, record soak/taps, Freeze, state/relink |
| GS-SMG-012 | sample/, host/, state/ | IF-01, IF-05, IF-06, IF-07, IF-11 | decode/load, record soak/taps, Freeze, state/relink |
| GS-SMG-017 | sample/, host/, state/ | IF-01, IF-05, IF-06, IF-07, IF-11 | decode/load, record soak/taps, Freeze, state/relink |
| GS-SMG-019 | sample/, host/, state/ | IF-01, IF-05, IF-06, IF-07, IF-11 | decode/load, record soak/taps, Freeze, state/relink |
| GS-SMG-020 | sample/, host/, state/ | IF-01, IF-05, IF-06, IF-07, IF-11 | decode/load, record soak/taps, Freeze, state/relink |
| GS-SMG-021 | sample/, host/, state/ | IF-01, IF-05, IF-06, IF-07, IF-11 | decode/load, record soak/taps, Freeze, state/relink |
| GS-MOD-001 | engine/mod, state/, core/dsp | IF-02, IF-03, IF-04, IF-09 | registry reachability, modulation scope/order, smoothness |
| GS-MOD-002 | engine/mod, state/, core/dsp | IF-02, IF-03, IF-04, IF-09 | registry reachability, modulation scope/order, smoothness |
| GS-MOD-003 | engine/mod, state/, core/dsp | IF-02, IF-03, IF-04, IF-09 | registry reachability, modulation scope/order, smoothness |
| GS-MOD-004 | engine/mod, state/, core/dsp | IF-02, IF-03, IF-04, IF-09 | registry reachability, modulation scope/order, smoothness |
| GS-MOD-005 | engine/mod, state/, core/dsp | IF-02, IF-03, IF-04, IF-09 | registry reachability, modulation scope/order, smoothness |
| GS-MOD-006 | engine/mod, state/, core/dsp | IF-02, IF-03, IF-04, IF-09 | registry reachability, modulation scope/order, smoothness |
| GS-MOD-007 | engine/mod, state/, core/dsp | IF-02, IF-03, IF-04, IF-09 | registry reachability, modulation scope/order, smoothness |
| GS-MOD-008 | engine/mod, state/, core/dsp | IF-02, IF-03, IF-04, IF-09 | registry reachability, modulation scope/order, smoothness |
| GS-MOD-009 | engine/mod, state/, core/dsp | IF-02, IF-03, IF-04, IF-09 | registry reachability, modulation scope/order, smoothness |
| GS-SEQ-001 | engine/seq, engine/voice, engine/mod, state/ | IF-03, IF-08, IF-09 | transport timing, event order, live edits, controller path |
| GS-SEQ-002 | engine/seq, engine/voice, engine/mod, state/ | IF-03, IF-08, IF-09 | transport timing, event order, live edits, controller path |
| GS-SEQ-003 | engine/seq, engine/voice, engine/mod, state/ | IF-03, IF-08, IF-09 | transport timing, event order, live edits, controller path |
| GS-SEQ-004 | engine/seq, engine/voice, engine/mod, state/ | IF-03, IF-08, IF-09 | transport timing, event order, live edits, controller path |
| GS-SEQ-005 | engine/seq, engine/voice, engine/mod, state/ | IF-03, IF-08, IF-09 | transport timing, event order, live edits, controller path |
| GS-SEQ-008 | engine/seq, engine/voice, engine/mod, state/ | IF-03, IF-08, IF-09 | transport timing, event order, live edits, controller path |
| GS-SEQ-009 | engine/seq, engine/voice, engine/mod, state/ | IF-03, IF-08, IF-09 | transport timing, event order, live edits, controller path |
| GS-SEQ-011 | engine/seq, engine/voice, engine/mod, state/ | IF-03, IF-08, IF-09 | transport timing, event order, live edits, controller path |
| GS-SEQ-012 | engine/seq, engine/voice, engine/mod, state/ | IF-03, IF-08, IF-09 | transport timing, event order, live edits, controller path |
| GS-MID-001 | host/, engine/voice, engine/seq, state/ | IF-01, IF-08, IF-09 | MIDI routing, MPE, CC, Program Change, clock/panic |
| GS-MID-002 | host/, engine/voice, engine/seq, state/ | IF-01, IF-08, IF-09 | MIDI routing, MPE, CC, Program Change, clock/panic |
| GS-MID-003 | host/, engine/voice, engine/seq, state/ | IF-01, IF-08, IF-09 | MIDI routing, MPE, CC, Program Change, clock/panic |
| GS-MID-005 | host/, engine/voice, engine/seq, state/ | IF-01, IF-08, IF-09 | MIDI routing, MPE, CC, Program Change, clock/panic |
| GS-MID-006 | host/, engine/voice, engine/seq, state/ | IF-01, IF-08, IF-09 | MIDI routing, MPE, CC, Program Change, clock/panic |
| GS-MID-007 | host/, engine/voice, engine/seq, state/ | IF-01, IF-08, IF-09 | MIDI routing, MPE, CC, Program Change, clock/panic |
| GS-MID-008 | host/, engine/voice, engine/seq, state/ | IF-01, IF-08, IF-09 | MIDI routing, MPE, CC, Program Change, clock/panic |
| GS-FX-001 | engine/fx, engine/layer, state/ | IF-03, IF-10 | FX chain routing, automation, tails and swap |
| GS-FX-002 | engine/fx, engine/layer, state/ | IF-03, IF-10 | FX chain routing, automation, tails and swap |
| GS-FX-004 | engine/fx, engine/layer, state/ | IF-03, IF-10 | FX chain routing, automation, tails and swap |
| GS-FX-006 | engine/fx, engine/layer, state/ | IF-03, IF-10 | FX chain routing, automation, tails and swap |
| GS-PRS-001 | state/, sample/, engine/seq | IF-02, IF-05, IF-11 | save/restore, migration, relink/collect, undo |
| GS-PRS-002 | state/, sample/, engine/seq | IF-02, IF-05, IF-11 | save/restore, migration, relink/collect, undo |
| GS-PRS-003 | state/, sample/, engine/seq | IF-02, IF-05, IF-11 | save/restore, migration, relink/collect, undo |
| GS-PRS-004 | state/, sample/, engine/seq | IF-02, IF-05, IF-11 | save/restore, migration, relink/collect, undo |
| GS-PRS-005 | state/, sample/, engine/seq | IF-02, IF-05, IF-11 | save/restore, migration, relink/collect, undo |
| GS-PRS-006 | state/, sample/, engine/seq | IF-02, IF-05, IF-11 | save/restore, migration, relink/collect, undo |
| GS-PRS-007 | state/, sample/, engine/seq | IF-02, IF-05, IF-11 | save/restore, migration, relink/collect, undo |
| GS-PRS-008 | state/, sample/, engine/seq | IF-02, IF-05, IF-11 | save/restore, migration, relink/collect, undo |
| GS-PRS-009 | state/, sample/, engine/seq | IF-02, IF-05, IF-11 | save/restore, migration, relink/collect, undo |
| GS-UI-001 | ui/, host/, state/ | IF-02, IF-04, IF-09 | snapshot safety, interaction, controller mapping |
| GS-UI-002 | ui/, host/, state/ | IF-02, IF-04, IF-09 | snapshot safety, interaction, controller mapping |
| GS-UI-003 | ui/, host/, state/ | IF-02, IF-04, IF-09 | snapshot safety, interaction, controller mapping |
| GS-UI-004 | ui/, host/, state/ | IF-02, IF-04, IF-09 | snapshot safety, interaction, controller mapping |
| GS-UI-005 | ui/, host/, state/ | IF-02, IF-04, IF-09 | snapshot safety, interaction, controller mapping |
| GS-UI-006 | ui/, host/, state/ | IF-02, IF-04, IF-09 | snapshot safety, interaction, controller mapping |
| GS-UI-007 | ui/, host/, state/ | IF-02, IF-04, IF-09 | snapshot safety, interaction, controller mapping |
| GS-NFR-001 | core/rt, host/, sample/, state/, CI | IF-01…IF-12 | RT safety, determinism, CPU/RAM/latency, recovery, host matrix |
| GS-NFR-002 | core/rt, host/, sample/, state/, CI | IF-01…IF-12 | RT safety, determinism, CPU/RAM/latency, recovery, host matrix |
| GS-NFR-003 | core/rt, host/, sample/, state/, CI | IF-01…IF-12 | RT safety, determinism, CPU/RAM/latency, recovery, host matrix |
| GS-NFR-004 | core/rt, host/, sample/, state/, CI | IF-01…IF-12 | RT safety, determinism, CPU/RAM/latency, recovery, host matrix |
| GS-NFR-005 | core/rt, host/, sample/, state/, CI | IF-01…IF-12 | RT safety, determinism, CPU/RAM/latency, recovery, host matrix |
| GS-NFR-006 | core/rt, host/, sample/, state/, CI | IF-01…IF-12 | RT safety, determinism, CPU/RAM/latency, recovery, host matrix |
| GS-NFR-007 | core/rt, host/, sample/, state/, CI | IF-01…IF-12 | RT safety, determinism, CPU/RAM/latency, recovery, host matrix |
| GS-NFR-008 | core/rt, host/, sample/, state/, CI | IF-01…IF-12 | RT safety, determinism, CPU/RAM/latency, recovery, host matrix |
| GS-NFR-009 | core/rt, host/, sample/, state/, CI | IF-01…IF-12 | RT safety, determinism, CPU/RAM/latency, recovery, host matrix |
| GS-NFR-010 | core/rt, host/, sample/, state/, CI | IF-01…IF-12 | RT safety, determinism, CPU/RAM/latency, recovery, host matrix |
| GS-NFR-011 | core/rt, host/, sample/, state/, CI | IF-01…IF-12 | RT safety, determinism, CPU/RAM/latency, recovery, host matrix |
| GS-NFR-012 | core/rt, host/, sample/, state/, CI | IF-01…IF-12 | RT safety, determinism, CPU/RAM/latency, recovery, host matrix |
| GS-NFR-013 | core/rt, host/, sample/, state/, CI | IF-01…IF-12 | RT safety, determinism, CPU/RAM/latency, recovery, host matrix |

**Count check:** 124 rows selected from the source inventory by an R1 tier marker. Mixed-tier rows are included only for their R1 commitment. No L2/L3/OPT-only row is promoted by this table.

## 7. Unmapped/uncertain status

- No R1 requirement is intentionally left without a proposed module/interface/validation-family assignment.
- Exact C++ class/API signatures, method contracts, data layouts and per-test pass conditions remain an engineering specification task before implementation approval.
- Freeze product behavior is approved by DEC-042 and specified in `FREEZE_BEHAVIOR_SPECIFICATION.md` v1.0; engineering validation still requires sample/I/O, RT ownership, state persistence and host integration evidence.
- Numeric acceptance criteria, host-specific validation, measured budgets and test implementations remain Phase 5/7 deliverables.
- The 124 count is reconciled to the approved R1 inventory; this table does not reclassify tiers.

**Audit result:** 124/124 approved R1 requirements have individual proposed module/interface/validation-family assignments, and the cross-domain contract set IF-01…IF-12 is documented. This is not yet concrete C++ class/API design and does not show that tests pass. Implementation readiness remains blocked by open technical decisions, host evidence, signal-flow details and measured resource limits.


## 8. R1 acceptance-criterion cross-check — reconciled 2026-11-28

A mechanical reconciliation compared the 124 canonical R1 requirement IDs in §6 against direct AC-table rows in R1_ACCEPTANCE_CRITERIA.md and the cross-domain release-gate criteria in that document's §7.

The acceptance coverage supplement adds 71 product-level criteria for the requirement IDs that previously had no direct AC row. One additional existing release-gate reference (GS-PLT-004) is now also directly covered by AC-UI-006. The current reconciliation is:

| Area | R1 requirements | Direct AC-table links | Release-gate-only links | Total linked | Unlinked |
|---|---:|---:|---:|---:|---:|
| PLT | 4 | 4 | 0 | 4 | 0 |
| ARC | 8 | 8 | 0 | 8 | 0 |
| GRN | 20 | 20 | 0 | 20 | 0 |
| CHD | 5 | 5 | 0 | 5 | 0 |
| SMP | 4 | 4 | 0 | 4 | 0 |
| VOI | 9 | 9 | 0 | 9 | 0 |
| SMG | 16 | 16 | 0 | 16 | 0 |
| MOD | 9 | 9 | 0 | 9 | 0 |
| SEQ | 9 | 9 | 0 | 9 | 0 |
| MID | 7 | 7 | 0 | 7 | 0 |
| FX | 4 | 4 | 0 | 4 | 0 |
| PRS | 9 | 9 | 0 | 9 | 0 |
| UI | 7 | 7 | 0 | 7 | 0 |
| NFR | 13 | 10 | 3 | 13 | 0 |
| **Total** | **124** | **121** | **3** | **124** | **0** |

The three release-gate-only IDs are GS-NFR-002 (reference-load no-dropout), GS-NFR-006 (post-release parameter-ID stability) and GS-NFR-007 (AU/pluginval and target-host validation). They remain separate release gates because their pass evidence depends on implementation, a public parameter manifest or deferred plugin-host validation.

**Mechanical result:** 124 unique R1 requirement IDs; 121 have direct AC-table rows; three have explicit cross-domain release-gate criteria; zero R1 requirements remain without an acceptance/release-gate link.

This closes the documentation trace-link gap. It does not mean criteria have been implemented, test fixtures executed or requirements passed. Numeric thresholds and host-specific evidence remain in their respective Phase 3/5/7 gates. AU/VST3 execution remains deferred under DEC-043; DEC-004/DEC-026 product format scope is unchanged.

## 9. Candidate API-symbol traceability — 2026-11-27

The 124 individual requirement rows have candidate symbol/operation assignments in `PHASE3_API_SYMBOL_TRACEABILITY.md`, linked to IF-01…IF-12. The symbol vocabulary remains proposed: no final C++ signatures, ABI, implementation or public parameter IDs are approved.

The corrected acceptance cross-check is 124/124 linked (121 direct AC rows + 3 release-gate-only NFRs); zero unlinked. The requirement-level Phase 5 planning backlog is recorded in `PHASE5_TEST_DESIGN_BACKLOG.md`; it assigns candidate test intent and evidence types but does not invent AC IDs, pass thresholds or test results.

Framework, AU component strategy, host bus layout, AR-01/AR-02, Q-T03/Q-T12, numeric resource limits and DEC-042 mixed-failure semantics remain open as recorded in the decision register.


## 10. Standalone MIDI/device/transport lifecycle mapping — DEC-043

The active Standalone lifecycle design is specified in [PHASE3_STANDALONE_MIDI_DEVICE_AND_TRANSPORT_LIFECYCLE_AUDIT.md](PHASE3_STANDALONE_MIDI_DEVICE_AND_TRANSPORT_LIFECYCLE_AUDIT.md). It refines the existing requirement-to-interface assignments; it does not add requirements or change the 124-row baseline.

| Requirement | Standalone lifecycle coverage | Interface | Validation family |
|---|---|---|---|
| GS-MID-001 | Endpoint ingress, channel routing, shared-channel fan-out | IF-09 | MIDI-DEV-07 |
| GS-MID-002 | MPE identity/connection-generation reset and 48-semitone policy preservation | IF-09 | MIDI-DEV-08 |
| GS-MID-003 | Bounded CC/14-bit CC/NRPN parsing and controller mapping ingress | IF-02/IF-09 | MIDI-DEV-05/06 |
| GS-MID-005 | Program Change active-bank lookup; unmapped values ignored | IF-09 | MIDI-DEV-09 |
| GS-MID-006 | Channel-mode/panic delivery under endpoint loss and overload | IF-09 | MIDI-DEV-03/06 |
| GS-MID-007 | Standalone external MIDI Clock input and DEC-039 timeout | IF-08/IF-09 | MIDI-CLK-01…08 |
| GS-MID-008 | Controller-only essential live-performance operation | IF-02/IF-04/IF-09 | MIDI-UX-01/02 |
| GS-SEQ-001…005 | One canonical four-layer transport; Internal/MIDI Clock/Link authority selection | IF-08/IF-09 | MIDI-CLK-01…12 |
| GS-SEQ-008…009/011…012 | Shared transport and controller-reachable performance operations | IF-03/IF-08/IF-09 | MIDI-UX-01 |

This lifecycle crosswalk adds Standalone-specific detail to the 124/124 acceptance/release-gate links. It is design-level evidence only; no test is claimed to have passed. Direct AC-table coverage is 121/124, with GS-NFR-002/006/007 retained as separate cross-domain release gates.


## 8. DEC-043 Standalone audio/resource evidence crosswalk

The Standalone-only engineering contract and fixture plan is maintained in [PHASE3_STANDALONE_AUDIO_RATE_DECODE_AND_RESOURCE_ADMISSION_AUDIT.md](PHASE3_STANDALONE_AUDIO_RATE_DECODE_AND_RESOURCE_ADMISSION_AUDIT.md). The mapping below supplements the 124-row domain/module map; it does not turn a planned fixture into a passed acceptance test.

| Requirement / decision | Standalone boundary | Audit / planned fixture family | Status |
|---|---|---|---|
| Q-T04, GS-NFR-010, GS-GRN-001…020, GS-SMP-001…004 | sample/ immutable native-rate assets → engine/grain / engine/sampler | SA-AUD-01…06: rate compensation, pitch/scan, reverse, loops, device-rate changes | Contract proposed; DSP tests not run |
| Q-T16, GS-SMG-001…006 | AudioToolbox file adapter → canonical float32 immutable sample → IF-05 | SA-AUD-09…11: WAV/AIFF/FLAC, format/bit-depth/corruption and platform parity | Decoder candidate; no implementation or compatibility claim |
| Q-T17, GS-PLT-003, GS-NFR-004 | Standalone audio-device adapter → prepared render generation / IF-01 | SA-AUD-06…08: actual negotiated rate, variable blocks, device reconfiguration and latency distinction | Validation target only |
| Q-T07, GS-ARC-001…008, GS-GRN-001…020, GS-NFR-001/003/005/008 | Preallocated global grain pool, per-layer admission, memory ledger and non-RT retirement | SA-AUD-12…16 and SA-GRN-01…10 | Numeric cap and overload policy open; no benchmark |
| DEC-025/028/042, GS-SMG-007…021 | Sample/record/Freeze/state reservation and retained immutable generations | SA-AUD-12…14; SA-GRN-05/06/08 | Fixture design only; no memory/process budget |

The 26 new fixture IDs are listed in PHASE5_TEST_DESIGN_BACKLOG.md §21. AU/VST3-specific host tests remain deferred under DEC-043; this crosswalk is for the active macOS Standalone path.


## 9. DEC-043 Standalone parameter-domain evidence crosswalk

The Standalone parameter-domain contract and fixture plan is maintained in [PHASE3_STANDALONE_PARAMETER_REGISTRY_AND_STATE_CONTRACT_AUDIT.md](PHASE3_STANDALONE_PARAMETER_REGISTRY_AND_STATE_CONTRACT_AUDIT.md). This crosswalk supplements the 124-row requirement map; planned fixtures are not implementation or pass evidence.

| Requirement / decision | Standalone boundary | Audit / planned fixtures | Status |
|---|---|---|---|
| GS-PLT-004, GS-MOD-003…009, Q-T12 | Immutable canonical string-ID registry and typed descriptors shared by UI/DSP/modulation/state | PAR-01…08 | Proposed; full inventory/grammar review pending |
| DEC-021, GS-MID-003/008 | MIDI Learn resolves eligible targets to canonical string IDs off RT | PAR-11…12 | Proposed; no mapping implementation |
| GS-PRS-001…009, DEC-025, Q-T15 | Project/preset persistence stores semantic IDs/plain values with explicit migrations | PAR-09…10, PAR-14 | Proposed; no round-trip test |
| GS-NFR-001, IF-02/03 | Resolve IDs before render; bounded typed updates; audio owns live values | PAR-12…13, PAR-15 | Contract proposed; no RT instrumentation |
| DEC-043 | Numeric AU/VST3 host IDs and host automation remain deferred | Not in active Standalone fixtures | Deferred; DEC-004/026 unchanged |

The 15 PAR fixture IDs are listed in PHASE5_TEST_DESIGN_BACKLOG.md §21; the PREG-01…15 inventory-completeness fixtures are in §22.


## 10. R1 parameter-family inventory crosswalk — DEC-043

The R1 parameter-family reconciliation is maintained in [PHASE3_R1_PARAMETER_FAMILY_INVENTORY_AND_QT12_COMPLETENESS_AUDIT.md](PHASE3_R1_PARAMETER_FAMILY_INVENTORY_AND_QT12_COMPLETENESS_AUDIT.md). The first candidate descriptor manifest is [PHASE3_R1_PARAMETER_DESCRIPTOR_MANIFEST_CANDIDATE.md](PHASE3_R1_PARAMETER_DESCRIPTOR_MANIFEST_CANDIDATE.md) (217 candidate rows); it is review evidence, not the final canonical registry or approved count.

| Requirement area | Inventory coverage | Key reconciliation rule | Status |
|---|---|---|---|
| GS-ARC / GS-GRN / GS-SMP | Layer/voice cardinality, granular controls, sampler playback/loop controls | Separate unique semantic IDs from per-layer/per-voice instances; derived density is not a writable parameter | Working inventory; exact count open |
| GS-CHD / GS-VOI | Chord/scale/arp, glide, velocity, pitch, ADSR, filters and sub-osc | Import only documented ranges/enums; defaults and curves remain OPEN where absent | Working inventory; metadata incomplete |
| GS-SMG / DEC-042 | Input, wet/dry, recording configuration, sample flags and Freeze | Separate persistent asset state and structural commands from continuous parameters | Working inventory; state mapping open |
| GS-MOD / DEC-024/031/032/036 | LFOs, matrix, source families, macros and destinations | 16 LFO instances and 10 macros per patch; 149 is a destination capability target, not a proven unique count | Working inventory; eligibility open |
| GS-SEQ / DEC-019 | Transport timing, pattern/event data, lanes, Fill, mute and performance controls | Separate pattern/event data and commands from ordinary patch parameter values | Working inventory; precedence open |
| DEC-023 / GS-ARC-007 | Seven FX types and four serial slots per layer | Four slots × four layers is 16 slot instances; effect type inventory remains seven | Working inventory; many ranges/defaults open |

The PREG-01…15 fixture designs are in PHASE5_TEST_DESIGN_BACKLOG.md §22. The inventory does not claim a final parameter count, 149 implemented destinations, registry approval or test execution.


## 11. Standalone Phase 3 exit-gate crosswalk — DEC-043

The controlling gate matrix is [PHASE3_STANDALONE_ARCHITECTURE_READINESS_GATE.md](PHASE3_STANDALONE_ARCHITECTURE_READINESS_GATE.md). It defines SG-00…SG-11 and distinguishes documented, decision-ready, approved, implemented and verified states.

| Gate | Traceability focus | Current evidence family | Closure status |
|---|---|---|---|
| SG-00 | DEC-015…043, R1 tiers, DEC-043 boundary | Decisions log, R1 requirements, Standalone-first scope | Documented; owner implementation authorization separate |
| SG-01/02 | App/document and audio-device lifecycle | DOC/PERSIST and device lifecycle audits | Documented; API/device verification open |
| SG-03/04 | Render capacity, sample rates, decode and sample lifecycle | SA-AUD-01…11; IF-01/04/05/09 | Decision-ready; Q-T04/Q-T16/Q-T17 evidence open |
| SG-05 | Grain scheduling, memory admission and deterministic overload | SA-AUD-12…16; SA-GRN-01…10; AR-01/02 | Decision-ready; Q-T07 numeric/resource proof open |
| SG-06 | MIDI endpoint, ingress, MPE and clock/transport lifecycle | MIDI device/transport fixtures; IF-08/09 | Documented; device API, source switch and measured limits open |
| SG-07 | DEC-025/042 state, save, recovery and migration | PERSIST fixtures; IF-06/07/11/12 | Decision-ready; Q-T15 encoding/durability proof open |
| SG-08 | Unique/expanded parameter inventory and state identity | PAR-01…15; PREG-01…15 | In progress; Q-T12 manifest/metadata approval open |
| SG-09 | Essential controller-only operation | DEC-016/021; GS-MID-008/GS-UI-007 | Documented; Phase 4 UX and controller acceptance open |
| SG-10 | IF-01…12 and all 124 R1 requirement mappings | Architecture Traceability; Phase 5 backlog | In progress; 124/124 linked (121 direct AC rows + 3 release-gate-only NFRs); zero unlinked; tests not executed |
| SG-11 | Harness, RT instrumentation, reference setup and evidence | Phase 5 test-design backlog | Documented; implementation and execution authorization open |

This crosswalk reports architecture design state only. It does not declare any SG gate approved, implemented or verified.


## 12. Standalone MIDI ingress producer-topology refinement

The broad GS-MID area mapping is refined by the producer-topology contract in `THREADING_AND_OWNERSHIP_SPECIFICATION.md` §§3.1.1, 6.1 and 8, the Standalone MIDI lifecycle audit §§5.3–5.3.1, and IF-09.

| Requirement linkage | Architecture responsibility | Planned validation |
|---|---|---|
| GS-MID-001…003 | Endpoint identity/generation, packet normalization and bounded per-producer ingress; queue primitive must match the proven callback concurrency model | MIDI-DEV-10/11/13; source-local ordering, stale-generation rejection and no unsound SPSC multi-writer |
| GS-MID-005/006 | Controller/command routing and bounded recovery remain separate from queue topology | MIDI-DEV-12 plus existing Program Change, channel-mode and Panic fixtures |
| GS-MID-007/008 | Clock/transport and controller-only operation consume normalized events without introducing another transport authority | Existing MIDI-CLK and MIDI-UX fixture families; no new clock or controller policy |
| GS-VOI-001…010 / GS-SEQ-001…012 | Router delivers normalized events to voice and central sequencer with source-local order and deterministic merge inputs | Existing MPE, note lifecycle, sequencer and cross-source ordering fixtures |
| GS-NFR-001/005 | Callback work remains bounded and non-blocking; queue saturation is observable and generation-safe | MIDI-DEV-10…13 plus RT instrumentation planned in the Threading specification |

This refinement adds no R1 requirement, no numeric queue capacity, no platform API choice and no cross-source musical precedence. It does not claim that any fixture has been executed or that SG-06 is closed.

## 13. Standalone MIDI ingress memory-admission traceability — DEC-043

The queue-topology refinement in §12 is now paired with a physical-memory reservation contract. The normalized event queue is a fixed allocation per proven producer stream; reconnect/topology replacement may temporarily retain more than one generation's storage.

| Requirement linkage | Architecture responsibility | Planned validation |
|---|---|---|
| GS-MID-001…003 | Bound producer-stream count and per-stream queue slots/stride; reserve the complete queue set before callback activation; generation-safe non-RT retirement | MIDI-MEM-01…04; ledger reconciliation, admission rejection, transition peak and checked arithmetic |
| GS-MID-006 | Account separately allocated reserved Panic/All Sound Off recovery storage exactly once; preserve bounded recovery when ordinary ingress saturates | MIDI-MEM-01/02 plus MIDI-DEV-12 |
| GS-NFR-001/005 | No callback-time allocation/growth/free; no blocking; fixed queue storage remains valid until producer quiescence and consumer retirement | MIDI-MEM-02…04 plus MIDI-DEV-10…13 and RT instrumentation fixtures |
| GS-SEQ-001…012 | Queue memory admission does not change normalized event ordering, one transport authority or the approved sequencer behavior | Existing MIDI-CLK-01…12 and cross-source ordering fixtures |

This adds no product requirement, endpoint-count policy, queue capacity, event ABI or platform API. The aggregate queue memory remains symbolically bounded until a finite producer-stream maximum and concrete event-slot layout are evidenced. No fixture has been executed and SG-06 remains open.

## 14. Cross-domain resource admission transaction traceability — DEC-043

The proposed shared admission authority and lifecycle are specified in [PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md](PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md). This mapping adds no product requirement and does not close an acceptance criterion.

| Requirement / decision | Coordinator responsibility | Planned evidence |
|---|---|---|
| GS-SMG-001…006; GS-SMP-001…004 | Sample decode/replacement reservation, shared-asset deduplication, candidate reconciliation and reader-held retirement | RES-ADM-03…08; SA-GRN-06 |
| GS-SMG-007…021; DEC-025/042 | Recording/Freeze retention capacity, immutable snapshot staging and state payload coexistence | RES-ADM-09/11/12; PERSIST and SA-AUD fixtures |
| GS-MID-001…006; GS-NFR-001/005 | MIDI producer queue/control storage admitted with other domains; reconnect overlap and non-RT retirement | MIDI-MEM-01…04; RES-ADM-02/09 |
| GS-ARC-006/007; GS-NFR-008 | Render generation, working planes, grain/voice pools and cross-domain peak memory | SA-AUD-12…16; SA-GRN-01…10; RES-ADM-09 |
| GS-PRS-001…009; GS-NFR-001/005 | State save/restore staging and candidate graph admission; persistence commit separated from runtime publication | RES-ADM-06…09/11; PERSIST fixtures |
| GS-NFR-001/005/008 | Serialized non-RT admission, no double-spend, checked arithmetic, no callback ledger access, retirement-safe release | RES-ADM-01…10 |

RES-ADM-01…18 are planned fixtures only. No code/test execution, benchmark, hardware run or numeric memory budget is claimed. SG-05/06/07/10 remain open to their existing evidence/owner criteria; AC-AUD-028 remains unresolved.

## 15. Retention-lease and retirement-capacity traceability — DEC-043

The Resource Coordinator audit §§4.1–4.3 refines the shared ledger from a generic Retiring state into explicit reader-lease, writable-capacity and retirement-credit obligations. This does not add product behavior or select a page-pinning/lock-free primitive.

| Requirement linkage | Architecture responsibility | Planned evidence |
|---|---|---|
| GS-SMG-007…021; DEC-042 | Generation-bound source/page/frame leases; multi-range all-or-none capture; writer uses separately reserved writable pages; Freeze does not switch before retention is secured | RES-ADM-13…15; existing Freeze and rolling-recording lifecycle fixtures |
| GS-PRS-001…009; DEC-025 | Each serializer/copy reader retains its own lease until quiescence and staging disposal; required document payloads are not reported complete early | RES-ADM-13/14/17/18; PERSIST and state-I/O fixtures |
| GS-SMG-001…006; GS-ARC-006/007 | Retirement credit is reserved before structural publication; old sample/render generations remain charged until all readers release and non-RT collector disposal completes | RES-ADM-16/17; SA-GRN-06; SA-AUD-12…16 |
| GS-NFR-001/005/008 | Distinct pinned-page, lease-record, writable-page, retirement-credit and bounded completion capacities; no render wait, overwrite, premature release or duplicate accounting | RES-ADM-13…18; RT instrumentation and lifecycle fixtures |

The resource vector is not a numeric memory budget. Lease algorithm, page/segment capacities, retirement queue/fallback size, reader maximum and collector policy remain open evidence items. No fixture has been executed and no readiness gate is closed by this mapping.

## 16. Bounded retirement and completion capacity traceability — DEC-043

The conditional capacity proof and producer/reader inventory are in [PHASE3_BOUNDED_RETIREMENT_AND_COMPLETION_CAPACITY_PROOF.md](PHASE3_BOUNDED_RETIREMENT_AND_COMPLETION_CAPACITY_PROOF.md).

| Requirement / domain | Architecture responsibility | Planned evidence |
|---|---|---|
| GS-SMG-001…006; GS-ARC-006/007 | Count distinct sample, graph, render and pool generations displaced by each admitted structural transaction; reserve one reclaim ticket per generation before publication | RES-ADM-19/20/22 |
| GS-SMG-007…021; DEC-025/042 | Separate rolling-page retention/reader leases from structural retirement units; bound Freeze, capture, serializer and copy-reader records | RES-ADM-19/22/25; existing PERSIST/Freeze fixtures |
| GS-MID-001…006; GS-NFR-001/005 | Bound producer-stream and old queue-set generations; preserve callback quiescence and audio-consumer retirement | RES-ADM-19/20/23/24; MIDI-DEV-10…13 and MIDI-MEM-01…04 |
| GS-PRS-001…009; GS-NFR-001/005/008 | Bound save/restore workers, per-reader leases and preparation/publication/persistence/retirement completions | RES-ADM-20/23/24 |
| GS-NFR-001/005/008 | Enforce R_max, S_max, P_max, J_max, L_max; reject before publication when any required capacity is unavailable; never wait or destroy on render | RES-ADM-20…24 |

RES-ADM-19…25 are planned fixtures only. The maxima remain symbolic; no numeric bound, test execution or readiness-gate closure is claimed.

## 17. Admission concurrency-envelope traceability — 2026-11-29

The domain/reader register, required overlap scenarios and root/child transaction rules are maintained in [PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md](PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md).

| Fixture family | Requirement/decision mapping | Architecture evidence |
|---|---|---|
| RES-ADM-26…29 | DEC-020/025/042; GS-SMG-007…021; GS-PRS-001…009; GS-NFR-001/005/008 | Recording/Freeze/save coexistence, four-participant global Freeze, generation-bound leases and owner-gated mixed preparation |
| RES-ADM-30 | GS-SMG-001…006; GS-GRN-001…020; GS-SMP-001…004; GS-NFR-001/005 | Active/candidate/retiring sample generations and voice/grain/Sampler reader quiescence |
| RES-ADM-31 | DEC-043; GS-PLT-001…004; GS-NFR-001/005/008 | Standalone device/render generation overlap and callback-safe retirement |
| RES-ADM-32 | DEC-043; GS-MID-001…006; GS-NFR-001/005 | Producer-stream topology, reconnect queue generations and consumer drain |
| RES-ADM-33…35 | DEC-025/042; GS-PRS-001…009; GS-SMG-001…021; GS-NFR-001/005/008 | Restore rollback, root/child reservation identity and superseded-candidate disposal |

These are planned validation links, not executed test evidence or new acceptance passes. The 124/124 R1 requirement-to-acceptance/release-gate link count is unchanged. No requirement is marked implemented or verified by this addition.


## 18. Reservation-enforced materialization traceability — DEC-043

The [Reservation-Enforced Materialization Audit](PHASE3_RESERVATION_ENFORCED_MATERIALIZATION_AUDIT.md) connects the shared admission ledger to the actual allocation boundary.

| Requirement / decision | Architecture responsibility | Planned evidence |
|---|---|---|
| GS-NFR-001 | All materialization, growth and disposal occur off render/MIDI/device callbacks; callback allocation guards remain mandatory | RES-MAT-08; RT-safety fixtures |
| GS-NFR-005/008 | Each project-owned allocation is covered before materialization; reserved/materialized/transient bytes reconcile without double charge | RES-MAT-01…05; RES-ADM-01…10 |
| GS-SMG-001…006; DEC-028 | Canonical decoded sample output, conversion and moving-growth peak are admitted before allocation | RES-MAT-01…06; SA-AUD-09…16 |
| GS-SMG-007…021; DEC-042 | Recording/Freeze copies and staging are admitted independently from source leases and pinned-page capacity | RES-MAT-04/05; RES-ADM-13…18/26/28 |
| GS-PRS-001…009; DEC-025 | Declared/expanded state-chunk extents are checked before allocation; required embedded payloads are never silently omitted | RES-MAT-05/07; PERSIST and state-I/O fixtures |

The permit is a sub-allocation of the root reservation, not a second budget. Unknown platform/library-private workspace remains explicit and prevents a complete process-memory-bound claim until characterized. RES-MAT-01…08 are planned fixtures only; no test result, benchmark, new acceptance ID or gate closure is claimed.


## 19. Materialization permit lifecycle and idempotent accounting traceability — DEC-043

The single-use permit state machine and root-envelope conservation rules are maintained in [PHASE3_MATERIALIZATION_PERMIT_LIFECYCLE_AND_IDEMPOTENT_ACCOUNTING_AUDIT.md](PHASE3_MATERIALIZATION_PERMIT_LIFECYCLE_AND_IDEMPOTENT_ACCOUNTING_AUDIT.md).

| Requirement / decision | Architecture responsibility | Planned evidence |
|---|---|---|
| GS-NFR-001 | Claim, allocate, cancel, dispose and reconcile only on non-RT owners; ambiguous claimed work cannot be revoked by callback or assumed failed | RES-MAT-10/12; RT-safety fixtures |
| GS-NFR-005/008 | Single-use permits and replay-safe operations conserve one root envelope; duplicate/stale messages cannot double-spend or double-release | RES-MAT-09…14/16/17 |
| GS-SMG-001…006; DEC-028 | Sample/chunk allocation identity, actual-size conversion, no-block failure and disposal remain charged correctly | RES-MAT-11/13/15 |
| GS-SMG-007…021; DEC-042 | Recording/Freeze partial chunks, cancellation and reader/retirement obligations remain distinct from permit completion | RES-MAT-12/14/15/16 |
| GS-PRS-001…009; DEC-025 | State restore/save allocations and child workers cannot release required payload accounting before disposal/quiescence | RES-MAT-12/15/16/17 |
| GS-ARC-006/007 | Root/child transactions reserve record/completion capacity before claim and close only after all child obligations are terminal | RES-MAT-10/16 |

RES-MAT-09…17 are planned validation links only. They do not add acceptance IDs, test results or a readiness-gate closure. The 124/124 R1 acceptance/release-gate link count is unchanged.



## 20. Bounded permit and completion-record capacity traceability — DEC-043

| Requirement / decision | Architecture responsibility | Planned evidence |
|---|---|---|
| GS-NFR-001 | Root/child admission, permit claim, worker result and disposal completion remain bounded non-RT operations; capacity exhaustion rejects before callback-visible publication | RES-MAT-19/20/27; RT-safety fixtures |
| GS-NFR-005/008 | Permit, idempotency, attempt and completion records have finite enforced retention; duplicate/stale replay cannot double-spend, double-release or resurrect a generation | RES-MAT-18/21…25 |
| GS-ARC-006/007; DEC-017/019/042 | Four-layer and Global Freeze overlap is included in the resource envelope without converting product cardinality into a concurrency cap or choosing AC-AUD-028 behavior | RES-MAT-21/25 |
| GS-SMG-001…021; DEC-028/042 | Materialized sample, recording, Freeze, queue and render allocations retain one accounting identity across root close and disposal | RES-MAT-19/22/26/27 |
| GS-PRS-001…009; DEC-025 | Save/restore child work, required payload allocations and terminal outcomes remain represented until disposal/quiescence and safe replay compaction | RES-MAT-20/22…26 |

RES-MAT-18…27 are planned validation links only. They do not add acceptance IDs, test results or a readiness-gate closure. The 124/124 R1 acceptance/release-gate link count is unchanged.


## 21. Capacity evidence and enforcement traceability — DEC-043 Standalone

| Requirement / decision family | Architecture responsibility | Planned evidence |
|---|---|---|
| GS-PRS-001…009; DEC-025 | Root document admission, restore child inheritance, bounded parsing/materialization and preservation of the prior runtime on failure | RES-CAP-01/03 |
| GS-SMG-001…021; DEC-025/042 | Sample, recording and Freeze allocation/retention; distinct pinned pages, writable pages, leases and old/new generations | RES-CAP-02/04/09/10 |
| GS-ARC-006/007; GS-NFR-001/005/008 | Device/render generations, callback-reader quiescence, fixed voice/grain pools and non-RT capacity enforcement | RES-CAP-05/07/09 |
| GS-MID-001…008 | Bounded MIDI producer-stream topology, queue-set admission and reconnect retirement | RES-CAP-06 |
| GS-NFR-001/005/008 | Permit, replay, attempt, allocation, retirement and completion-record capacity with fail-closed boundary behavior | RES-CAP-08 |
| DEC-020/042; GS-SMG-021 | Preserve Global Freeze's four-participant resource envelope without choosing mixed-preparation publication policy | RES-CAP-10; AC-AUD-028 remains owner-gated |



The cross-domain source is [PHASE3_CAPACITY_EVIDENCE_AND_ENFORCEMENT_MATRIX.md](PHASE3_CAPACITY_EVIDENCE_AND_ENFORCEMENT_MATRIX.md); RES-CAP-01…10 are planned validation links only.

The matrix is a crosswalk, not a numeric-cap source. RES-CAP-01…10 are planned validation links only; they add no acceptance IDs, executed tests or readiness-gate closure. The 124/124 R1 acceptance/release-gate link count is unchanged.


## 22. Replay compaction and generation fencing traceability — DEC-043 Standalone

| Requirement / decision | Architecture responsibility | Planned evidence |
|---|---|---|
| GS-NFR-005/008 | Stable operation identity, bounded replay namespace/window, contiguous safe watermark and stale-generation rejection prevent duplicate side effects and unbounded replay storage | RES-REPLAY-01…06 |
| GS-NFR-001/005/008 | Pre-reserved completion destinations cannot be reused while an old worker may still write; OutcomeUnknown blocks compaction and release | RES-REPLAY-03/04/08 |
| GS-SMG-001…021; DEC-028/042 | Root close transfers live allocation/disposal identity to persistent ownership before root-local replay compaction | RES-REPLAY-07 |
| GS-PRS-001…009; DEC-025 | Restore/save child operations retain replay and completion evidence through terminal reconciliation; stale prior-root results cannot mutate the current project generation | RES-REPLAY-05/06/08 |

RES-REPLAY-01…09 are planned traceability links only. They add no R1 acceptance IDs, executed tests or readiness-gate closure; the 124/124 R1 acceptance/release-gate link count is unchanged.


## 23. Worker termination and replay-capacity traceability — DEC-043 Standalone

| Requirement / decision | Architecture responsibility | Planned evidence |
|---|---|---|
| GS-NFR-001/005/008 | Separate job, execution, completion-destination and replay-record capacities; reserve before dispatch and fail closed on saturation | RES-WORK-01/02/10 |
| GS-NFR-005/008 | Terminal result, writer fence, result consumption and producer retry closure are distinct; completion storage is reused only after writer fence plus result reconciliation | RES-WORK-02…05 |
| GS-NFR-005/008 | Stale/duplicate worker results cannot mutate current permit/allocation/ledger state or write into a reused destination | RES-WORK-06/07 |
| GS-NFR-001/005/008 | OutcomeUnknown, worker abandonment and root-close races retain obligations until definitive reconciliation or bounded ownership transfer | RES-WORK-08/09 |
| GS-PRS-001…009; DEC-025/028/042 | Save/restore child jobs drain or transfer all worker/completion obligations before root-local replay compaction | RES-WORK-09 |

RES-WORK-01…10 are planned traceability links only. They add no R1 acceptance IDs, executed tests or readiness-gate closure; the 124/124 R1 acceptance/release-gate link count is unchanged.


## 24. Standalone worker-boundary inventory and fence evidence traceability — DEC-043

| Requirement / decision family | Architecture responsibility | Planned evidence |
|---|---|---|
| GS-NFR-001/005/008 | Every non-RT attempt has pre-dispatch identity, root-inherited admission, bounded side-effect scope and completion destination | RES-FENCE-01/02/12 |
| GS-SMG-001…021; GS-PRS-001…009; DEC-025/042 | Decode, restore, save, Freeze and export readers retain source/staging obligations through quiescence, disposal or explicit ownership transfer | RES-FENCE-03…07/11 |
| GS-ARC-006/007; GS-NFR-001/008 | Render-configuration builder completion is distinct from old audio-callback quiescence and safe resource retirement | RES-FENCE-08 |
| GS-MID-001…008 | MIDI control-plane preparation is distinct from callback producer quiescence and audio queue-consumer retirement | RES-FENCE-09 |
| GS-SMG-001…021; GS-NFR-001/005/008 | Retirement/disposal completion includes final cleanup, fenced result delivery and exactly-once ledger reconciliation | RES-FENCE-10/13 |
| GS-PRS-001…009; GS-NFR-001/008 | Shutdown retains unresolved save/worker/recovery obligations rather than inferring success from process exit | RES-FENCE-11 |

RES-FENCE-01…13 are planned traceability links only. They add no R1 acceptance IDs, executed tests or readiness-gate closure; the 124/124 R1 acceptance/release-gate link count is unchanged.


Worker-domain source: [PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md](PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md). RES-FENCE-01…13 are planned evidence links only; no acceptance ID or readiness-gate closure is added.


## 25. Executor and callback-quiescence evidence traceability — DEC-043 Standalone

| Requirement / decision family | Architecture responsibility | Planned evidence |
|---|---|---|
| GS-NFR-001/005/008 | Admission close, cooperative cancellation, accepted-task drain and nested-work accounting are separate; no RT caller waits or joins | RES-QUIESCE-01…06 |
| GS-ARC-006/007; GS-NFR-001/008 | Core Audio stop/destroy and property-listener removal require exact callback-entry closure and in-flight callback evidence before render/device context reclamation | RES-QUIESCE-07…09/12 |
| GS-MID-001…008; GS-NFR-001/005/008 | Core MIDI disconnect/dispose does not release callback context or queue storage until producer quiescence and independent audio-consumer drain | RES-QUIESCE-10/11/14 |
| GS-SMG-001…006; GS-NFR-001/008 | AudioConverter active fill/input-callback use ends before converter, input buffers or decoder context are disposed | RES-QUIESCE-13 |
| GS-PRS-001…009; DEC-025/042 | Shutdown and save/restore roots retain worker, reader, callback and completion obligations on failure/unknown outcome | RES-QUIESCE-06/15 |

RES-QUIESCE-01…15 are planned traceability links only. They add no acceptance IDs, executed tests or readiness-gate closure; the 124/124 R1 acceptance/release-gate link count is unchanged.

Source: [PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md](PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md).
## 26. Callback-context reclamation traceability — DEC-043 Standalone

| Requirement / decision family | Architecture responsibility | Planned evidence |
|---|---|---|
| GS-ARC-006/007; GS-NFR-001/008 | Separate Dispatch Anchor from Payload Context; linearizable acquire-versus-seal; no payload dereference without a generation-bound permit | RES-CTX-01…04 |
| GS-ARC-006/007; GS-MID-001…008 | Anchor is retained until external no-future-entry evidence and all prior invocations return; missing fence retains/quarantines it | RES-CTX-05…07/12 |
| GS-MID-001…008; GS-NFR-001/005/008 | Producer callback/anchor drain is independent from audio-consumer queue drain and reader release | RES-CTX-08/09 |
| GS-PRS-001…009; GS-SMG-001…021; GS-NFR-005/008 | Callback-created child work owns separate bounded identity, payload/reader lease and completion destination | RES-CTX-10 |
| GS-NFR-005/008 | Stale generations and duplicate terminal events cannot access/release a reused context or ledger identity | RES-CTX-11/14 |
| GS-NFR-001/005/008; GS-PRS-001…009 | Capacity saturation and unknown stop/fence outcomes fail closed without RT wait, allocation or premature release | RES-CTX-12/13 |

RES-CTX-01…14 are planned traceability links only. They add no R1 acceptance IDs, executed tests or readiness-gate closure. The 124/124 R1 acceptance/release-gate link count is unchanged.

Source: [PHASE3_CALLBACK_CONTEXT_RECLAMATION_PROTOCOL_AND_TEST_ORACLE.md](PHASE3_CALLBACK_CONTEXT_RECLAMATION_PROTOCOL_AND_TEST_ORACLE.md).


## 27. Per-domain callback admission and seal boundary — DEC-043 Standalone

| Requirement / interface family | Architecture responsibility | Planned evidence |
|---|---|---|
| GS-ARC-006/007; GS-NFR-001/008; IF-07 | Core Audio IOProc stop/destroy is distinct from external no-future-entry and in-flight callback return; render payload additionally waits for audio-consumer and source-reader drain | RES-DOMAIN-01…03 |
| GS-ARC-006/007; GS-NFR-001/008; IF-07/11 | Property-listener removal is distinct from queued-block drain; a queue barrier is valid only after no-later-enqueue evidence for the exact registration/queue generation | RES-DOMAIN-04…06 |
| GS-MID-001…008; GS-NFR-001/005/008; IF-09 | Core MIDI disconnect/dispose, producer callback quiescence, callback concurrency and audio-consumer queue drain remain separate | RES-DOMAIN-07…10 |
| GS-SMG-001…006; GS-NFR-001/008; IF-05/11 | AudioConverter active-call closure, input callback completion and supplied-buffer reader release precede converter/buffer disposal | RES-DOMAIN-11…12 |

RES-DOMAIN-01…12 are planned design fixtures only. They add no R1 acceptance IDs, executed tests or readiness-gate closure. The 124/124 R1 acceptance/release-gate link count is unchanged.

Source: [PHASE3_PER_DOMAIN_CALLBACK_ADMISSION_AND_SEAL_BOUNDARY_MATRIX.md](PHASE3_PER_DOMAIN_CALLBACK_ADMISSION_AND_SEAL_BOUNDARY_MATRIX.md).


## 28. Callback failure and quarantine recovery traceability — DEC-043 Standalone

| Requirement / interface family | Architecture responsibility | Planned evidence |
|---|---|---|
| GS-ARC-006/007; GS-NFR-001/008; IF-07 | Stop/fence failure or callback deadline expiry retains the exact anchor and payload obligations; timeout is not no-future-entry or callback return | RES-QUAR-01…03 |
| GS-ARC-006/007; GS-NFR-001/008; IF-07/11 | Property-listener removal/queue-drain failure retains registration, anchor and queued work until no-later-enqueue and exact queue drain | RES-QUAR-04 |
| GS-MID-001…008; GS-NFR-001/005; IF-09 | MIDI producer success does not release queue storage while consumer/reader drain remains unresolved | RES-QUAR-05 |
| GS-SMG-001…006; GS-NFR-001/008; IF-05 | Worker termination does not release converter/input buffers while active conversion or callback use remains | RES-QUAR-06 |
| GS-PRS-001…009; GS-NFR-005/008; IF-03/06/11 | Child writer, completion destination and replay identity remain charged until exact fence, side-effect closure and result reconciliation | RES-QUAR-07/09 |
| GS-ARC-006/007; GS-NFR-001/008 | Disposal failure retains allocation bytes and retirement credit until confirmed disposal | RES-QUAR-08 |
| GS-NFR-001/005/008 | Quarantine-capacity saturation rejects before activation; late exact-generation evidence may recover without reuse; shutdown does not force-free | RES-QUAR-10…12 |

RES-QUAR-01…12 are planned design fixtures only. They add no R1 acceptance IDs, executed tests or readiness-gate closure. The 124/124 R1 acceptance/release-gate link count is unchanged.

Source: [PHASE3_CALLBACK_FAILURE_TIMEOUT_AND_QUARANTINE_RECOVERY_STATE_MACHINE.md](PHASE3_CALLBACK_FAILURE_TIMEOUT_AND_QUARANTINE_RECOVERY_STATE_MACHINE.md).


## 29. Standalone shutdown dependency traceability — DEC-043

The aggregate contract is [PHASE3_STANDALONE_SHUTDOWN_DEPENDENCY_GRAPH_AND_STATUS_PROPAGATION.md](PHASE3_STANDALONE_SHUTDOWN_DEPENDENCY_GRAPH_AND_STATUS_PROPAGATION.md). This refines existing R1 requirement mappings; it adds no requirement or acceptance ID.

| Requirement / decision / interface | Shutdown responsibility | Planned evidence |
|---|---|---|
| DEC-025; GS-PRS-001…009; GS-SMG-007…021; IF-06 | Explicit Save/Discard/Cancel, final recording watermark, coherent required-payload snapshot, reader release and exact commit generation | RES-SHUT-07…12 |
| DEC-042; GS-SMG-017…021; IF-06/07 | Preserve immutable Freeze Source Snapshot identity/range and source/copy-reader obligations; mixed global result remains owner-gated | RES-SHUT-09/13/14 |
| DEC-039; GS-MID-001…008; IF-09 | Separate MIDI producer fence, callback return, queue-consumer disposition and queue-generation retirement | RES-SHUT-06 |
| GS-ARC-006/007; GS-NFR-001/008; IF-07 | Separate device stop, no-future-entry, IOProc return, render-consumer drain and reader release | RES-SHUT-05/14/15 |
| GS-PRS-001…009; GS-NFR-005/008; IF-03/06/11 | Freeze accepted roots/children, close side effects, fence final writers, consume results and close roots exactly once | RES-SHUT-01…04/12/17 |
| GS-NFR-001/005/008; IF-01/03/05/06/07/09/11 | Bounded close-scope admission, domain-owned status vector, quarantine, exact ledger reconciliation and fail-closed disposal | RES-SHUT-03/15/16/18 |
| DEC-043 | Standalone-only active scope; no AU/VST3 host shutdown behavior selected | No host fixture added |

RES-SHUT-01…18 are planned design fixtures only. They add no formal AC IDs, executed tests or readiness-gate closure. The 124/124 R1 acceptance/release-gate links remain unchanged.


## 30. Close-scope capacity and shutdown pre-reservation traceability — 2026-11-29

The [Close-Scope Capacity Inventory and Pre-Reservation Proof](PHASE3_CLOSE_SCOPE_CAPACITY_INVENTORY_AND_PRE_RESERVATION_PROOF.md) refines existing R1 architecture mappings; it adds no requirement or acceptance ID.

| Requirement / decision family | Architecture responsibility | Planned evidence |
|---|---|---|
| GS-NFR-001/005/008; IF-01/03/06/11 | Bounded shutdown identity/status, accepted-work completion, close-only jobs/results and exact-once root reconciliation | RES-CLOSE-01, RES-CLOSE-02, RES-CLOSE-08, RES-CLOSE-09, RES-CLOSE-10, RES-CLOSE-12 |
| GS-ARC-006/007; GS-MID-001…008; IF-07/09 | Anchor, callback, queue/consumer and quarantine capacity reserved before external activation | RES-CLOSE-04, RES-CLOSE-10 |
| GS-SMG-007…021; DEC-042; IF-05/06/07 | Recording watermark, Freeze participant, source-reader and snapshot capacity across the declared overlap | RES-CLOSE-05, RES-CLOSE-06 |
| GS-PRS-001…009; DEC-025; IF-03/06/11 | Save staging/readers/workers, exact persistence commit and persistent-owner transfer | RES-CLOSE-03, RES-CLOSE-06, RES-CLOSE-11 |
| GS-ARC-006/007; GS-NFR-001/008 | Retirement and disposal destinations reserved before publication/dispatch | RES-CLOSE-07, RES-CLOSE-11 |
| DEC-043 | Active execution scope remains Standalone; AU/VST3 shutdown behavior is not selected | No host fixture added |

RES-CLOSE-01 through RES-CLOSE-12 are planned traceability links only. They add no formal AC IDs, executed test results or readiness-gate closure; the 124/124 R1 link baseline is unchanged.


## 31. Shutdown reservation manifest and pre-seal gate traceability — DEC-043

The [Shutdown Reservation Manifest and Pre-Seal Gate Contract](PHASE3_SHUTDOWN_RESERVATION_MANIFEST_AND_PRE_SEAL_GATE_CONTRACT.md) refines existing R1 architecture mappings; it adds no requirement or acceptance ID.

| Requirement / decision family | Manifest responsibility | Planned evidence |
|---|---|---|
| GS-NFR-001/005/008; IF-01/03/11 | Complete accepted-set inventory, atomic seal, exact-once capacity/accounting and stale-revision rejection | RES-MAN-01…05, RES-MAN-10/12 |
| GS-ARC-006/007; GS-MID-001…008; IF-07/09 | Registration/anchor/consumer/quarantine provenance before external activation | RES-MAN-07 |
| GS-SMG-007…021; DEC-042; IF-05/06/07 | Recording/Freeze participant and reader closure without inferring AC-AUD-028 | RES-MAN-09/11 |
| GS-PRS-001…009; DEC-025; IF-03/06/11 | Explicit Save/Discard/Cancel branch, snapshot/staging/commit and root-generation identity | RES-MAN-01/02/06/10 |
| GS-ARC-006/007; GS-NFR-001/008 | Pre-publication retirement and pre-dispatch disposal provenance | RES-MAN-03/08 |
| DEC-043 | Active work remains Standalone; no AU/VST3 host shutdown contract | No host fixture added |

RES-MAN-01 through RES-MAN-12 are planned traceability links only. They add no formal AC IDs, executed test results or readiness-gate closure; the 124/124 R1 link baseline is unchanged.

## 32. Reservation-to-ledger reconciliation and ownership-transfer traceability — DEC-043 Standalone

| Requirement / decision | Architectural obligation | Planned fixtures |
|---|---|---|
| GS-NFR-001/005/008; IF-01/03/11 | Generation-bound transfer identity, serialized exact-once commit, byte and non-byte capacity conservation, stale evidence rejection | RES-XFER-01…05, 09…12 |
| GS-SMG-001…021; DEC-028/042; IF-05/06/07 | Allocation identity persists across publication/retirement; reader leases and callback/payload lifetimes remain independent | RES-XFER-04…07, 13 |
| GS-PRS-001…009; DEC-025; IF-03/06/11 | Root close requires persistent-owner transfer for surviving allocations and exact reconciliation of save/restore children | RES-XFER-08…11, 14 |
| DEC-043 | Active architecture remains Standalone-only; AU/VST3 host transfer behavior is not added | No host fixture |

RES-XFER-01…14 are planned design fixtures only, not executed tests or new acceptance IDs. This section adds no product behavior, numeric capacity or gate closure.

## 33. Per-domain ownership-transfer and persistent-resource traceability — DEC-043 Standalone

| Requirement / decision family | Architectural obligation | Planned fixtures |
|---|---|---|
| GS-SMG-001…021; DEC-020/028/040/042; IF-05/06/07 | Sample candidate publication, recording writer finalization, immutable Freeze snapshot, independent source readers and old render-generation retirement | RES-DOMOWN-01…06, 09 |
| GS-PRS-001…009; DEC-025; Q-T15; IF-03/06/11/12 | Save snapshot and verified file commit, restore/migration candidate publication, required recording/Freeze payloads and external relink/collect ownership | RES-DOMOWN-07/08, 12…15 |
| GS-ARC-006/007; Q-T17; IF-05/07/09 | Device/render-generation replacement and callback/consumer fences | RES-DOMOWN-09/10 |
| GS-MID-001…008; DEC-016/021/034/039; IF-07/09 | MIDI endpoint registration, producer epoch, queue storage, consumer drain and preserved transport/controller semantics | RES-DOMOWN-11 |
| GS-NFR-001/005/008; IF-01/03/11 | Exact-once owner commit, byte/non-byte conservation, persistent handoff and root-close reconciliation | RES-DOMOWN-14…16 |
| DEC-043 | Active architecture remains Standalone-only; AU/VST3 host transfer is not introduced | No host fixture |

RES-DOMOWN-01…16 are planned design fixtures only. They add no formal acceptance IDs or executed test results and do not change the 124/124 R1 acceptance/release-gate link baseline.

## 34. Cross-domain wait-for ordering and deadlock traceability — DEC-043 Standalone

| Requirement / decision family | Architectural obligation | Planned fixtures |
|---|---|---|
| GS-NFR-001/005/008; IF-01/03/11 | No coordinator hold across external wait; pre-reserved completion destinations; exact terminal-result/writer-fence reconciliation | RES-WFG-09…13, 15 |
| GS-SMG-001…021; DEC-020/028/042; IF-05/06/07 | Save/Freeze/recording/sample replacement preserve independent source readers, writable capacity, callback fences and publication order | RES-WFG-01…05 |
| GS-MID-001…008; GS-ARC-006/007; Q-T17; IF-07/09 | Device and MIDI producer/consumer progress is independent; no callback waits; old generations remain retained through their own fences | RES-WFG-05/06 |
| GS-PRS-001…009; DEC-025; Q-T15; IF-03/06/11/12 | Restore candidate does not block current runtime; persistent transfer/root close serialize without losing ownership | RES-WFG-07/10 |
| DEC-020/042; AC-AUD-028; IF-07 | Four-participant Global Freeze uses one root/boundary; mixed-result commit remains owner-gated | RES-WFG-08 |
| DEC-043; GS-NFR-001/005/008; IF-01/03/11 | Shutdown and quarantine preserve asynchronous progress and fail-closed aggregate status | RES-WFG-09/14/15 |
| GS-NFR-001/005; IF-03/11 | Detect bounded worker-pool and completion-capacity deadlock; distinguish true wait-for SCC from prerequisite-only cycles | RES-WFG-11…13/16 |

RES-WFG-01…16 are planned design fixtures only. They add no formal acceptance IDs or executed results and do not change the 124/124 R1 acceptance/release-gate link baseline.

## 35. Bounded completion/status/starvation traceability — DEC-043 Standalone

The [Bounded Completion Channels, Status Propagation and Starvation Analysis](PHASE3_BOUNDED_COMPLETION_CHANNELS_STATUS_PROPAGATION_AND_STARVATION_ANALYSIS.md) refines existing architecture obligations; it adds no R1 requirement or acceptance ID.

| Requirement / decision family | Architectural obligation | Planned fixtures |
|---|---|---|
| GS-NFR-001/005/008; IF-01/03/11 | Pre-reserved terminal and reconciliation destinations, exact-once consumption/ledger commit, writer-fence retention and fail-closed saturation | RES-COMP-01…07, 16 |
| GS-ARC-006/007; GS-SMG-001…021; IF-05/06/07 | Domain-owned evidence, independent reader/callback/consumer facts and same-identity monotonic status | RES-COMP-03/04, 08…10 |
| GS-PRS-001…009; DEC-025; Q-T15; IF-03/06/11/12 | Persistence terminal outcome and ledger receipt remain separate from UI/status projection | RES-COMP-05/10/11/16 |
| GS-MID-001…008; Q-T17; IF-07/09 | MIDI/device producer evidence remains bounded and non-blocking; no callback waits for status consumer/coordinator | RES-COMP-05/07/12 |
| GS-NFR-001/005/008; IF-01/11/12 | Per-domain service progress, control-lane capacity and starvation isolation across accepted work | RES-COMP-12…15 |
| DEC-020/042; AC-AUD-028; IF-07 | Freeze status cannot infer mixed-participant commit; owner gate remains authoritative | RES-COMP-15 |
| DEC-043 | Active work remains Standalone; AU/VST3 host completion/status channels are not introduced | No host fixture |

RES-COMP-01…16 are planned traceability links only, not executed tests or new acceptance IDs. The 124/124 R1 traceability baseline is unchanged.

## 36. Per-domain completion producer/consumer and capacity reconciliation — DEC-043 Standalone

The [Per-Domain Completion Producer/Consumer and Capacity Reconciliation Matrix](PHASE3_PER_DOMAIN_COMPLETION_PRODUCER_CONSUMER_AND_CAPACITY_RECONCILIATION_MATRIX.md) maps existing architecture obligations to terminal producers/consumers, independent fences, status ownership and capacity classes. It adds no R1 requirement or acceptance ID.

| Requirement / decision family | Architectural obligation | Planned fixtures |
|---|---|---|
| GS-SMG-001…021; GS-NFR-001/005/008; IF-03/05/06/11 | Sample/decode/analysis and replacement outcomes have exact attempt identity, source-reader release and old-generation retirement evidence | RES-PCC-01/03/09 |
| GS-PRS-001…009; DEC-025; Q-T15; IF-03/06/11/12 | Restore root/child aggregation and persistence commit are distinct from worker return and UI status | RES-PCC-01/04/12 |
| GS-SMG-001…021; DEC-020/042; AC-AUD-028; IF-07 | Recording finalization and each Freeze participant have independent terminal/fence evidence; Global Freeze root policy remains owner-gated | RES-PCC-05/06 |
| GS-ARC-006/007; Q-T17; IF-05/06/07 | Device/render candidate completion does not release old callback or audio-consumer generations | RES-PCC-07 |
| GS-MID-001…008; Q-T17; IF-07/09 | MIDI control-plane completion is distinct from receive callback producer quiescence and audio-consumer drain | RES-PCC-08 |
| GS-ARC-006/007; GS-NFR-001/005/008; IF-01/03/11 | Structural command, publication result, worker completion, retirement and reader records remain distinct unless safe in-place transfer is proved | RES-PCC-09/11 |
| GS-NFR-001/005/008; IF-01/11/12; DEC-043 | Persistent disposal and shutdown aggregate preserve unresolved identities; no timeout/process-exit release | RES-PCC-10…12 |

RES-PCC-01…12 are planned traceability links only, not formal acceptance IDs or executed results. The 124/124 R1 traceability baseline is unchanged.

## 37. Completion record coexistence and shared-pool transfer traceability — DEC-043 Standalone

The [Completion Record Lifetime Coexistence and Shared-Pool Transfer Proof](PHASE3_COMPLETION_RECORD_LIFETIME_COEXISTENCE_AND_SHARED_POOL_TRANSFER_PROOF.md) refines existing capacity/ownership obligations. It adds no R1 requirement or acceptance ID.

| Requirement / decision family | Architectural obligation | Planned fixtures |
|---|---|---|
| GS-NFR-001/005/008; IF-01/03/11 | Map every live logical obligation to pre-reserved physical slots/composite fields; exact writer, consumer, replay and ledger predicates before reuse | RES-COEX-01…05/15…17 |
| GS-ARC-006/007; GS-SMG-001…021; IF-05/06/07 | Preserve independent reader, callback-anchor, payload, consumer, retirement and disposal lifetimes; permit only proved ticket/result transfer | RES-COEX-08…11/16 |
| GS-PRS-001…009; DEC-025; Q-T15; IF-03/06/11/12 | Keep serializer outcome, durable commit, root-local replay and persistent disposal identity distinct until safe transfer | RES-COEX-13/14 |
| DEC-020/042; AC-AUD-028; GS-SMG-021; IF-07 | Represent four Global Freeze participant outcomes plus root aggregate; preserve unresolved mixed-result owner gate | RES-COEX-12 |
| GS-MID-001…008; Q-T17; IF-07/09 | Keep MIDI/device callback input queues separate from non-RT completion slots | RES-COEX-18 |
| GS-NFR-001/005/008; IF-01/11/12; DEC-043 | Isolate diagnostics/status pressure from terminal, reconciliation and quarantine capacity; fail closed on unproved sharing | RES-COEX-06/16/18 |

RES-COEX-01…18 are planned traceability links only, not formal AC IDs or executed results. The 124/124 R1 traceability baseline is unchanged.

## 38. Feasible-state global reservation-vector traceability — DEC-043 Standalone

The [Feasible-State Capacity Enumeration and Global Reservation Vector Proof](PHASE3_FEASIBLE_STATE_CAPACITY_ENUMERATION_AND_GLOBAL_RESERVATION_VECTOR_PROOF.md) maps the global capacity argument to existing R1 requirements, decisions, interfaces and planned fixtures. It adds no formal acceptance criterion.

| Requirement / decision family | Architectural obligation | Planned fixtures |
|---|---|---|
| GS-ARC-006/007; GS-NFR-001/003/005/008; IF-01/03/11 | One global byte/non-byte ledger covers every feasible admitted overlap; no partial multi-domain reservation | RES-GVEC-01/05/15/17 |
| GS-SMG-001…021; DEC-020/025/042; IF-03/06/07/11/12 | Recording, Freeze and Save preserve distinct page, snapshot, lease, writer, staging and completion obligations | RES-GVEC-05/10 |
| GS-SMG-001…021; Q-T16; IF-03/11 | Decoder/materialization peak includes known extents and explicit opaque-workspace uncertainty | RES-GVEC-03/16 |
| GS-ARC-006/007; Q-T17; IF-05/06/07/09 | Device callback and MIDI producer/consumer generations remain separately bounded through reconfiguration/reconnect | RES-GVEC-07/08 |
| GS-PRS-001…009; DEC-025; Q-T15; IF-03/11/12 | Restore/Save preserve old runtime, candidate, migration/staging and durable ownership until exact commit/release | RES-GVEC-04/09/13 |
| GS-NFR-001/005/008; IF-01/03/05/06/07/09/11/12 | Shared-pool occupancy is derived from feasible states and proved slot mapping; saturation rejects before the boundary | RES-GVEC-02/11/14/15/17 |
| DEC-017/020/028/042; Q-T07; AC-AUD-028 | Four layers/four Freeze participants and resource maxima are not conflated; owner policy remains open | RES-GVEC-10/18 |
| DEC-043; Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17 | Standalone-only active scope and all framework/platform/resource evidence gates remain open | RES-GVEC-01/06/12/16/18 |

RES-GVEC-01…18 are planned traceability fixtures only, not executed tests or new acceptance IDs. DECISIONS_LOG is unchanged; documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124. No gate is closed.


## 39. Capacity dimension ownership and source closure traceability — DEC-043 Standalone

The [Capacity Dimension Ownership and Source Closure Register](PHASE3_CAPACITY_DIMENSION_OWNERSHIP_AND_SOURCE_CLOSURE_REGISTER.md) maps each global capacity dimension to one authoritative domain contract, the shared Resource Coordinator, its legitimate evidence class, enforcement boundary and release predicate.

| Requirement / decision family | Architectural obligation | Planned fixtures |
|---|---|---|
| GS-PRS-001…009; DEC-025/042; IF-01/03/11/12 | Root/document, restore, migration and persistent-owner capacities have one domain owner and root/child identity; no undocumented multi-document assumption | RES-CAPOWN-01/02/04/12 |
| GS-SMG-001…021; Q-T16; IF-03/06/07/11 | Sample/decoder/recording/Freeze materialization, pinned pages, reader leases and writable headroom have distinct owners and pre-boundary permits | RES-CAPOWN-03/05 |
| GS-ARC-006/007; GS-NFR-001/005/008; Q-T17; IF-05/06/07/09 | Device/render and callback anchor/payload capacities require exact API evidence, registration limits and independent callback/consumer/reader fences | RES-CAPOWN-06/07 |
| GS-MID-001…008; GS-NFR-001/005/008; IF-09/11 | MIDI producer streams, callback concurrency and queue generations are distinct capacity dimensions; API serialization is not inferred from endpoint count | RES-CAPOWN-07 |
| DEC-017/028; Q-T07; GS-ARC-006/007 | Voice/grain capacity derives from approved engine scope, bounded pool configuration and separately authorized measurement—not layer count alone | RES-CAPOWN-08 |
| GS-NFR-001/005/008; IF-01/03/11 | Permit, replay, worker, completion, retirement, status and quarantine records are reserved before their respective boundaries and released only on independent proof | RES-CAPOWN-09/10/11 |
| GS-ARC-006/007; GS-SMG-001…021; GS-PRS-001…009; DEC-043 | One global Resource Coordinator admits the feasible-state vector atomically; no local sub-ledger spends shared headroom | RES-CAPOWN-10 |

RES-CAPOWN-01…12 are planned register-completeness fixtures, not formal AC IDs or executed tests. The 124/124 R1 acceptance/release-gate links remain unchanged; no readiness gate is closed.


## 40. Pre-boundary enforcement contract traceability — DEC-043 Standalone

The [Pre-Boundary Enforcement Contract Audit](PHASE3_PRE_BOUNDARY_ENFORCEMENT_CONTRACT_AUDIT.md) maps each resource-bearing obligation to its first side-effect boundary, global reservation, local enforcement owner, failure disposition and independent release evidence.

| Requirement / decision family | Boundary obligation | Planned fixtures |
|---|---|---|
| GS-PRS-001…009; SG-01 | Root admission and child dispatch occur only after root/child envelope reservation; prior document remains authoritative on rejection | RES-PRE-01/03/14 |
| GS-SMG-001…006; Q-T16; IF-05 | Every project-owned decode allocation/chunk/growth is preceded by a permit; opaque decoder workspace remains OPEN | RES-PRE-02 |
| DEC-025/042; GS-PRS-001…009; IF-06/11 | Reader lease precedes source-range exposure; Save/Export staging and completion capacity precede work | RES-PRE-03/04 |
| DEC-025/042; GS-SMG-007…021; IF-06/07 | Recording writer and Freeze snapshot claims precede activation/descriptor publication; AC-AUD-028 remains owner-gated | RES-PRE-05/06 |
| GS-SMG-003/004/020/021; IF-03 | Command, publication result and retirement credit precede structural enqueue/swap | RES-PRE-07 |
| GS-NFR-001/005/008; IF-03/05/06/07/09/11 | Worker attempt, side-effect, writer-fence, terminal/replay and failure destinations precede dispatch | RES-PRE-08/13 |
| GS-ARC-006/007; Q-T17; IF-01 | Callback anchor/in-flight/payload/consumer/reader capacity precedes device registration and generation activation | RES-PRE-09 |
| GS-MID-001…008; IF-09 | Queue-set/producer/anchor capacity precedes MIDI callback enable; endpoint count is not producer concurrency | RES-PRE-10 |
| DEC-017/028; Q-T07; IF-01/10 | Fixed pool is prepared/accounted; note/grain admission is local and bounded on render | RES-PRE-11 |
| GS-NFR-001/005/008; DEC-025/042 | Disposal job/result/persistent identity precedes dispatch; bytes release only after independent disposal evidence | RES-PRE-12 |
| GS-PRS-001…009; GS-NFR-001/005/008 | Shutdown manifest and ledger revision are validated/sealed at one serialized point | RES-PRE-14 |

RES-PRE-01…14 are planned only. They add no formal acceptance IDs and are not executed tests. No readiness gate is closed.

## 41. Cross-domain reservation identity propagation traceability — DEC-043 Standalone

The [Cross-Domain Reservation Identity Propagation Audit](PHASE3_CROSS_DOMAIN_RESERVATION_IDENTITY_PROPAGATION_AUDIT.md) connects the existing pre-boundary, reservation, permit, worker, lease, callback, retirement, transfer and shutdown contracts without adding product requirements or acceptance IDs.

| Requirement / decision family | Identity obligation | Planned fixtures |
|---|---|---|
| GS-PRS-001…009; GS-NFR-001/005/008; IF-03/11/12 | Root/child operation identity, reservation provenance, document/runtime generation and manifest/ledger revision remain linked through open/restore/save/close | RES-IDP-01…04, 18 |
| GS-SMG-001…021; DEC-025/028/042; IF-05/06/07 | Permit/attempt/allocation and reader/source/page identities survive decode, recording, Freeze, Save, replacement and disposal | RES-IDP-05/06, 09…13 |
| GS-ARC-006/007; Q-T17; IF-01/03/05 | Device registration, dispatch anchor, payload, runtime/render generation and retirement identity are distinct and stale access is rejected | RES-IDP-13/14 |
| GS-MID-001…008; DEC-016/021/034/039; IF-09 | Endpoint, producer epoch, queue-set generation, source sequence and consumer retirement remain linked without endpoint-count substitution | RES-IDP-15 |
| GS-NFR-001/005/008; IF-01/03/05/06/07/09/11 | Attempt, writer capability, completion destination, terminal result, replay and reconciliation identities cannot be substituted or reused early | RES-IDP-07/08 |
| GS-SMG-001…021; DEC-025/042; IF-05/06/07/11 | Resource identity and persistent disposal ownership transfer exactly once across root close | RES-IDP-16/17 |
| GS-NFR-001/005/008; IF-01/03/11 | Shutdown accepted-set manifest references canonical identities and rejects stale ledger/generation revisions | RES-IDP-18 |
| DEC-043 | Active work remains Standalone; AU/VST3 host-specific identity work remains deferred | No host fixture added |

The complete planned fixture set is RES-IDP-01…18; the rows above partition the full set without adding new R1 acceptance IDs.

RES-IDP-01…18 are planned design fixtures only. They add no formal acceptance IDs, executed results or readiness-gate closure; the 124/124 R1 acceptance/release-gate link baseline is unchanged.


## 42. Generation rollover and stale-message rejection traceability — DEC-043 Standalone

The [Generation Rollover and Stale-Message Rejection Proof](PHASE3_GENERATION_ROLLOVER_AND_STALE_MESSAGE_REJECTION_PROOF.md) composes identity propagation, replay compaction, worker fencing, callback reclamation, resource retirement and shutdown sealing.

| Requirement / decision family | Rollover obligation | Planned fixtures |
|---|---|---|
| GS-PRS-001…009; GS-NFR-005/008; IF-03/11/12 | Root successor is reserved/prepared; old child work is rejected or reconciled only under its original root identity | RES-GEN-01…04 |
| GS-NFR-001/005/008; IF-01/03/11 | Completion destination, writer capability, result consumption and replay closure remain independent across attempt/slot reuse | RES-GEN-05…07, 12 |
| GS-ARC-006/007; Q-T17; IF-01/03/05 | Registration seal, in-flight callback return, payload admission and render-consumer drain remain independent | RES-GEN-08, 11 |
| GS-MID-001…008; DEC-039; IF-09 | Old producer epoch and queue set cannot route events into successor topology | RES-GEN-09 |
| GS-SMG-001…021; DEC-025/042; IF-05/06/07 | Exact reader/page/resource generations prevent stale release or retirement of successor storage | RES-GEN-10, 11, 15 |
| GS-NFR-005/008; DEC-025/042 | Replay compaction waits for retry closure, writer fencing and persistent disposal transfer | RES-GEN-12…15 |
| GS-PRS-001…009; IF-03/11 | Shutdown manifest cannot seal from a stale generation or ledger revision | RES-GEN-16 |
| DEC-043 | Active work remains Standalone; AU/VST3 host-specific generation mapping remains deferred | No host fixture added |

RES-GEN-01…16 are planned design fixtures only. They add no formal acceptance IDs or executed results and close no readiness criterion. Existing 124/124 R1 acceptance/release-gate links remain a documentary baseline, not test evidence.

## 43. Per-namespace rollover linearization and reuse-gate traceability — DEC-043 Standalone
The [Per-Namespace Rollover Linearization and Reuse-Gate Matrix](PHASE3_PER_NAMESPACE_ROLLOVER_LINEARIZATION_AND_REUSE_GATE_MATRIX.md) decomposes the generation-safety proof into authority, old-obligation and physical-reuse gates.

| Requirement / decision family | Traceability obligation | Planned fixtures |
|---|---|---|
| GS-PRS-001…009; DEC-025; IF-03/06/11/12 | Root successor commit, accepted-child closure, exact shutdown seal and persistent transfer retain their own identities/revisions | RES-RLG-01/02/15/16 |
| GS-NFR-001/005/008; IF-01/03/11 | Worker slot, AttemptID, writer capability, completion destination and replay record have separate commit/reuse conditions | RES-RLG-05…08/17 |
| GS-SMG-001…021; DEC-025/028/042; IF-05/06/07 | Resource/page publication, reader lease and render retirement cannot reclaim storage while exact old references remain | RES-RLG-09…11 |
| GS-ARC-006/007; Q-T17; IF-05/07 | Callback local seal, platform no-future-entry, admitted-use return, consumer drain and anchor/payload disposal remain distinct | RES-RLG-12/13/18 |
| GS-MID-001…008; DEC-039; IF-09 | Producer epoch and queue-set authority switch without retagging old events or reusing an undrained queue | RES-RLG-03/04/14 |
| DEC-042; AC-AUD-028 | Four Freeze participant identities remain separate; no mixed-result policy is inferred | No policy change |
| DEC-004/026/043 | Approved AU/VST3 product scope is preserved while active engineering remains Standalone-only | No host fixture |

RES-RLG-01…18 are planned design oracles only. They add no formal acceptance IDs or executed results. The 124/124 R1 acceptance/release-gate links remain a documentary baseline; no SG criterion is closed.


## 44. Cross-namespace transaction and partial-activation recovery traceability — DEC-043 Standalone

The [Cross-Namespace Transaction Commit, Partial Activation & Recovery Proof](PHASE3_CROSS_NAMESPACE_TRANSACTION_COMMIT_AND_PARTIAL_ACTIVATION_RECOVERY_PROOF.md) connects per-namespace rollover to multi-participant prepare, commit, partial activation and recovery without adding product requirements or formal acceptance IDs.

| Requirement / decision family | Traceability obligation | Planned fixtures |
|---|---|---|
| IF-01/03/11; GS-NFR-005/008 | Immutable participant set, exact reservation/revision, idempotent commit and OutcomeUnknown reconciliation | RES-XACT-01…08/18 |
| DEC-042; AC-AUD-028; GS-SMG-001…021 | Four-layer Freeze preserves one logical boundary; mixed-result policy remains owner-gated | RES-XACT-09 |
| DEC-025/042; GS-PRS-001…009; IF-06/07/11 | Restore/Save/Collect preserve source/runtime authority, required payload and exact external-commit identity | RES-XACT-10/11/16 |
| GS-ARC-006/007; Q-T17; IF-05/07 | Device/render/callback partial activation retains old generations until independent fences and drains close | RES-XACT-12 |
| DEC-039; GS-MID-001…008; IF-09 | MIDI endpoint/producer/queue-set transitions do not retag or cross-route old events | RES-XACT-13 |
| GS-SMG-001…021; IF-05/06/07 | Recording watermark, page publication and reader lease are reconciled without exposing uncommitted frames | RES-XACT-14 |
| GS-PRS-001…009; IF-03/11/12 | Shutdown manifest includes exact accepted transaction/participant identities and blocks false clean shutdown | RES-XACT-15/17 |
| DEC-004/026/043 | AU/VST3 product formats remain approved while active engineering remains Standalone-only | No host fixture added |

RES-XACT-01…18 are planned design fixtures only. They add no formal acceptance IDs or executed results. The 124/124 R1 acceptance/release-gate links remain documentary; no readiness gate is closed.

## 45. Cross-domain transaction dependency and failure-cut traceability — DEC-043 Standalone

The [Cross-Domain Transaction Dependency Graph and Failure-Cut Analysis](PHASE3_CROSS_DOMAIN_TRANSACTION_DEPENDENCY_GRAPH_AND_FAILURE_CUT_ANALYSIS.md) composes the immutable transaction envelope, participant commit receipts, wait-for analysis, resource retention and shutdown manifest into operation-specific dependency/failure-cut oracles.

| Requirement / decision family | Traceability obligation | Planned fixtures |
|---|---|---|
| DEC-025; GS-PRS-001…009; Q-T15 | Restore/Save/Collect preserve source/runtime authority, required payload, external commit identity and same-ID reconciliation | RES-CUT-02…05/18 |
| DEC-042; AC-AUD-028; GS-SMG-001…021 | Four-layer Freeze keeps one logical boundary and all participant identities; mixed-result policy remains owner-gated | RES-CUT-10/11 |
| GS-ARC-006/007; Q-T17; IF-05/07 | Device/render/callback dependencies retain old generations until platform and consumer fences are evidenced | RES-CUT-06/07/17 |
| DEC-039; GS-MID-001…008; IF-09 | MIDI endpoint, producer, queue and consumer generations do not retag or cross-route old events | RES-CUT-08/09 |
| GS-SMG-001…021; GS-NFR-001/005/008 | Recording watermark/page/reader, quarantine and completion obligations survive partial failure | RES-CUT-10/12/13/16 |
| GS-PRS-001…009; IF-03/11/12 | Shutdown manifest preserves exact participant set and blocks false clean status | RES-CUT-17/18 |
| DEC-004/026/043 | AU/VST3 remain approved product formats; active engineering and this graph remain Standalone-only | No host fixture added |

RES-CUT-01…18 are planned design fixtures only. They add no formal acceptance IDs or executed results. The 124/124 R1 acceptance/release-gate links remain documentary; no readiness gate is closed.

 
## 46. Failure-cut evidence provenance and recovery-capacity traceability — DEC-043 Standalone

The [Failure-Cut Evidence Provenance and Recovery-Capacity Matrix](PHASE3_FAILURE_CUT_EVIDENCE_PROVENANCE_AND_RECOVERY_CAPACITY_MATRIX.md) links FC-0…FC-6 to evidence provenance, canonical capacity dimensions, reservation/ledger revisions and release predicates.

| Requirement / decision family | Traceability obligation | Planned fixtures |
|---|---|---|
| IF-01/03/11; GS-NFR-005/008 | Admission has bounded terminal/reconciliation/failure destinations and rejects atomically when any dimension is missing | RES-FCE-01/02 |
| DEC-025/042; GS-PRS-001…009; Q-T15 | Restore/Save retain predecessor, candidate, staging and reader obligations through prepare/commit/recovery | RES-FCE-03…05 |
| IF-03/05/06/07/09/11 | Partial activation preserves committed authority and uses pre-reserved forward recovery or separately admitted compensation | RES-FCE-06/07 |
| IF-01/03/11; GS-NFR-005/008 | OutcomeUnknown reconciles the same operation/reservation/external identity without duplicate charge | RES-FCE-08/09/15 |
| GS-ARC-006/007; Q-T17; IF-05/07/11 | Callback/producer/reader/writer/consumer fences independently gate retention and physical reuse | RES-FCE-10/11 |
| GS-PRS-001…009; IF-03/11/12 | Shutdown validate-and-seal binds exact accepted set and ledger revision; unresolved obligations block clean status | RES-FCE-12/13 |
| DEC-025/042; GS-SMG-001…021; Q-T07/Q-T16 | Feasible byte/non-byte recovery envelope covers required overlaps without claiming unknown decoder workspace is zero | RES-FCE-14/16 |

RES-FCE-01…16 are planned only. They add no formal acceptance IDs or executed results. The 124/124 R1 acceptance/release-gate links remain documentary; no readiness gate is closed.

## 47. Per-operation failure-cut reachability and incremental recovery-vector traceability — DEC-043 Standalone

The [Per-Operation Failure-Cut Reachability and Incremental Recovery-Vector Audit](PHASE3_PER_OPERATION_FAILURE_CUT_REACHABILITY_AND_INCREMENTAL_RECOVERY_VECTOR_AUDIT.md) classifies FC-0…FC-6 for eight Standalone operation families and maps only incremental obligations not already covered by canonical live/root reservations.

| Requirement / decision family | Traceability obligation | Planned fixtures |
|---|---|---|
| DEC-025/042; GS-PRS-001…009; Q-T15/Q-T16 | Restore preserves predecessor/candidate authority, decoder/migration staging, exact readers and same-ID publication reconciliation; Save preserves watermark, reader leases, staged destination and dirty-generation identity | RES-OPFC-01…04 |
| GS-ARC-006/007; Q-T01/Q-T03/Q-T17; IF-05/07/11 | Device/render partial activation retains committed device authority, dependent render closure, callback anchor/payload, consumer drain and retirement | RES-OPFC-05…07 |
| DEC-016/021/034/039; GS-MID-001…008; Q-T17; IF-09 | MIDI endpoint, producer epoch, queue-set generation and consumer backlog remain separate through reconnect and shutdown overlap | RES-OPFC-08/09 |
| DEC-025/042; GS-SMG-001…021; Q-T07 | Recording writer closure, committed watermark, page publication, pinned/writable pages, reader leases and disposal remain independently accounted | RES-OPFC-10/11 |
| DEC-042; AC-AUD-028; GS-SMG-021 | Four-participant Global Freeze retains all participant outcomes and the aggregate; mixed-result policy remains owner-gated | RES-OPFC-12 |
| GS-PRS-001…009; IF-03/11/12; Q-T01/Q-T03/Q-T17 | Shutdown manifest references exact accepted reservations and blocks clean status while any callback/reader/worker/persistence/retirement obligation remains unresolved | RES-OPFC-13/14 |
| IF-01/03/11/12; GS-NFR-005/008 | Persistent transfer reconciles exact TransferID/ResourceID and persistent disposal identity without double-charging physical bytes | RES-OPFC-15/16 |
| Q-T07/Q-T16; GS-NFR-001/005/008 | Feasible-state recovery vector uses identity-union byte accounting and separate non-byte capacities; unknown decoder workspace remains OPEN | RES-OPFC-17/18 |
| DEC-004/026/043 | AU/VST3 remain approved product formats; active operation/cut audit is Standalone-only | No host-specific fixture added |

RES-OPFC-01…18 are planned only and add no formal acceptance IDs or executed results. The 124/124 R1 acceptance/release-gate links remain documentary; no readiness gate is closed.


## 48. Feasible-state × failure-cut cross-product traceability — DEC-043 Standalone

| Requirement / decision family | Cross-product obligation | Planned fixtures |
|---|---|---|
| DEC-025/042; GS-SMG-001…021; Q-T07; IF-03/05/07/11 | Recording, Freeze and Save coexist with independent writer, page, lease, staging and completion lifetimes | RES-FSC-01…04, 11…13 |
| GS-ARC-006/007; Q-T01/Q-T03/Q-T17; IF-05/07/11 | Sample replacement/device-render successor overlap retains old readers, callback anchors, render generations and retirement | RES-FSC-05/06 |
| DEC-016/021/034/039; GS-MID-001…008; Q-T17; IF-09 | Device callbacks and MIDI producer/queue/consumer lifetimes remain separate during concurrent transitions | RES-FSC-07/08 |
| DEC-025/042; Q-T15/Q-T16; IF-03/11/12 | Restore and Save overlap without rebinding candidate, predecessor or captured snapshot identities | RES-FSC-09/10 |
| DEC-042; AC-AUD-028; GS-SMG-021 | Four Global Freeze participants plus recording/Save overlap; no mixed-result policy inferred | RES-FSC-11/12 |
| GS-PRS-001…009; IF-03/11/12; Q-T17 | Shutdown manifest accounts for exact accepted recording/Freeze/Save and callback obligations | RES-FSC-13/14 |
| IF-01/03/11/12; GS-NFR-005/008 | Quarantine and persistent disposal retain exact ResourceID/TransferID ownership through root close | RES-FSC-15 |
| IF-01/03/05/06/07/09/11/12; GS-NFR-001/005/008 | Multi-domain atomic admission, partial activation, independent fences and accepted-set shutdown | RES-FSC-16…18 |
| DEC-004/026/043 | AU/VST3 remain approved R1 product formats; active cross-product audit is Standalone-only | No host-specific fixture added |

The 14-state × 7-cut matrix contains 98 documentary classifications. RES-FSC-01…18 are planned design fixtures only; they add no formal R1 acceptance IDs or executed results. The existing 124/124 acceptance/release-gate links are unchanged.

Normative cross-product source: [PHASE3_FEASIBLE_STATE_FAILURE_CUT_CROSS_PRODUCT_COVERAGE_AUDIT.md](PHASE3_FEASIBLE_STATE_FAILURE_CUT_CROSS_PRODUCT_COVERAGE_AUDIT.md). It classifies 14 feasible states against FC-0…FC-6 (98 documentary cells) and adds RES-FSC-01…18 as planned simultaneous-state fixtures only.


## 49. State/cut cell-to-oracle traceability — DEC-043 Standalone

The [State/Cut Cell-to-Oracle Traceability and Residual Coverage Audit](PHASE3_STATE_CUT_CELL_TO_ORACLE_TRACEABILITY_AND_RESIDUAL_COVERAGE_AUDIT.md) maps every cell in the 14-state × FC-0…FC-6 matrix to a stable planned cell-subcase key.

| State family | Traceability obligation | Planned cell fixtures |
|---|---|---|
| FS-00 / FS-13 | Stable runtime and cross-domain bundle preserve root/child ownership, global vector, atomic admission and exact committed authority | RES-CELL-00; RES-CELL-13 |
| FS-01…04 | Recording, per-layer/global Freeze and Save preserve writer/watermark, immutable snapshot, pinned/writable pages, independent leases, staging and completion lifetimes | RES-CELL-01…04 |
| FS-05…07 | Sample replacement, device/render reconfiguration and MIDI reconnect preserve old readers/callbacks/producers/queues/consumers through independent fences | RES-CELL-05…07 |
| FS-08…09 | Restore Class A retains predecessor until one publication; Global Freeze retains four participants and one logical boundary with AC-AUD-028 unresolved | RES-CELL-08/09 |
| FS-10…12 | Shutdown accepted-set seal, partial quarantine and persistent disposal retain exact manifest, TransferID/ResourceID and unresolved obligations | RES-CELL-10…12 |
| DEC-004/026/043 | AU/VST3 remain approved R1 product formats; active cell audit is Standalone-only | No host-specific fixture added |

The cell key RES-CELL-xx/FC-y maps every R/C cell; the 2 N/A cells (FS-08 × FC-3 and FS-10 × FC-3) retain their Class A / shutdown-contract rationale and have no subcase. Total: 98 classified cells, 96 planned subcases (57 R, 39 C), 14 fixture families. RES-FSC-01…18 remain additional composite cross-state fixtures and are not counted as single-cell coverage.

These are planned traceability links only, not formal AC IDs, executed results or pass evidence. The 124/124 R1 acceptance/release-gate links remain documentary; no SG criterion or Q-T gate is closed.

## 50. Conditional-cell prerequisite and evidence-gate traceability — DEC-043 Standalone

| Requirement / decision family | Traceability obligation | Conditional cell keys |
|---|---|---|
| IF-01/03/11/12; GS-NFR-005/008; Q-T07 | Explicit overlap/revision prerequisite, identity-unioned occupancy and fail-closed admission/recovery assertion | FS-00, FS-01…04, FS-11, FS-13 C cells |
| DEC-025; GS-PRS-001…009; Q-T15 | Durable Save/Restore/Collect/transfer acknowledgement and same-identity OutcomeUnknown preconditions | FS-00/01…04/08/09/10/12/13 C cells where persistence participates |
| GS-ARC-006/007; GS-MID-001…008; Q-T01/Q-T03/Q-T17 | Device/MIDI callback, producer, consumer and shutdown overlap; platform evidence remains separate from model injection | FS-00/01/04/05/06/07/08/09/11/12/13 C cells where platform resources participate |
| GS-SMG-001…021; Q-T16 | Decoder preparation/workspace and sample-reader retention conditions | FS-05/08 C cells where decode/migration participates |
| DEC-042; AC-AUD-028 | Four Global Freeze participant mixed-result policy remains owner-gated; structural retention can be modeled without choosing the outcome | FS-09 × FC-3/FC-4/FC-6 |
| DEC-004/026/043 | Approved AU/VST3 product formats are preserved; active conditional-cell engineering remains Standalone-only | No host-specific cell added |

The companion matrix maps all 39 C cells to explicit prerequisites and gates. It does not change the 98-cell classification, the 96 planned RES-CELL subcases, 124/124 R1 traceability links or any readiness status.

## 53. Conditional-cell descriptor and result provenance — 2026-11-30

Normative companion: [Conditional-Cell Execution Descriptor and Result Taxonomy](PHASE3_CONDITIONAL_CELL_EXECUTION_DESCRIPTOR_AND_RESULT_TAXONOMY.md).

- Reuses the 96 existing `RES-CELL-xx/FC-y` R/C keys and keeps RES-FSC-01…18 as separate composite fixtures; no new acceptance or fixture IDs are created.
- Descriptor fields bind each claim to its trigger, state/cut, canonical operation/participant/resource identities and generations, expected domain/ledger revisions, evidence gates, validation scope, fault-injection boundary, reservation footprint, owner oracle and exact release predicate.
- Claim-level status prevents a model assertion from masking an independently blocked platform/durability/capacity/owner claim. NOT_APPLICABLE is not PASS; BLOCKED is not execution; ELIGIBLE is readiness only; PASS/FAIL requires execution at the declared scope; INCONCLUSIVE preserves ambiguous evidence.
- Result provenance requires exact descriptor and source/test commit revisions, environment, identity/revision observations, resource occupancy, schedule trace, owner receipts and artifact hashes. Each rerun has a new ResultAttemptID.
- Teardown follows the same ownership/fence/reclamation contract as production; unresolved or OutcomeUnknown obligations remain charged/quarantined.
- This is a documentation/test-design contract, not a runtime API, ABI or executable harness. No tests, benchmark, hardware test or Phase 5 execution are authorized or claimed.

No SG criterion is closed. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124.


## 54. Conditional-cell descriptor catalog traceability — 2026-11-30

Normative catalog: [Conditional-Cell Descriptor Catalog and Claim-Gate Mapping](PHASE3_CONDITIONAL_CELL_DESCRIPTOR_CATALOG_AND_CLAIM_GATE_MAPPING.md).

- The catalog contains one descriptor row for each of the 39 existing C cells and reuses the exact `RES-CELL-xx/FC-y` keys.
- Each row traces trigger/prerequisite, state/cut, deterministic MODEL oracle and applicable external claim families; the state identity envelope and failure-cut identity/revision envelope supply the exact lineage requirements.
- Gate mappings remain claim-scoped: Q-T07 capacity, Q-T15 durability, Q-T16 decoder, Q-T01/Q-T03/Q-T17 platform, AC-AUD-028 owner policy, multiple-open-document root policy and executor liveness are not collapsed into one scenario status.
- Conditional alternatives (“participant-specific,” “only if,” “where applicable”) are evaluated against the instantiated path. They are not silently treated as all active or all closed.
- The 39 descriptors add no fixtures or formal acceptance IDs. All 96 R/C subcases and 18 RES-FSC composite fixtures remain planned only; no test execution or readiness closure is claimed.

DEC-004/026/025/042/043 and the 124/124 documentary R1 traceability baseline are preserved. Documentary readiness remains 7/66.


## 55. Conditional claim-owner and release-predicate traceability — 2026-11-30

Normative crosswalk: [Conditional Claim Oracle Ownership and Release-Predicate Crosswalk](PHASE3_CONDITIONAL_CLAIM_ORACLE_OWNERSHIP_AND_RELEASE_PREDICATE_CROSSWALK.md).

- All 39 existing conditional `RES-CELL-xx/FC-y` keys are joined to the domain owner that supplies the semantic MODEL receipt and the exact release predicate for the relevant cut.
- CAPACITY maps to the Resource Coordinator for shared-ledger authority plus the dimension's local enforcement owner; DURABILITY, DECODER and PLATFORM map to their respective domain/evidence owners; OWNER, ROOT-OWNER and LIVENESS remain separately gated.
- Exact receipts preserve Operation/Participant/Resource/Lease/Writer/Anchor/QueueSet/Transfer identities and generations, domain/LedgerRevision and evidence provenance.
- Independent writer fencing, callback no-future-entry/invocation return, payload drain, reader quiescence, consumer drain, result reconciliation, retry closure and non-RT disposal are not collapsed.
- No fixture or acceptance IDs are added; no tests are executed and no gate is closed.

DEC-025/042/043 and DEC-004/026 are preserved. Readiness remains 7/66 and R1 traceability remains 124/124.


## 56. Claim-level evidence artifact provenance — 2026-11-30

Normative index: [Claim Evidence Artifact Manifest](PHASE3_CLAIM_EVIDENCE_ARTIFACT_MANIFEST_AND_CLOSURE_CHECKLIST.md).

- The 124/124 R1 mapping is a requirement-to-acceptance/release-gate documentary crosswalk, not test evidence.
- Every later implementation/platform/durability/capacity/owner claim must pin its EVID artifact, source/blob revision, authority class, environment, scope, result attempt and raw artifact hash.
- Resource claims retain exact Operation/Participant/Resource/Reservation/Generation/LedgerRevision identities and the independent release receipt.
- Callback/worker claims keep external no-future-entry, in-flight return, writer fencing, result reconciliation, consumer drain and reader quiescence distinct.
- AU/VST3 remain approved product formats but are not active host-specific work under DEC-043.

No requirement, fixture or acceptance ID is added. No test is executed; readiness remains 7/66.


## 57. Evidence artifact source, authority and revision crosswalk — 2026-11-30

Normative crosswalk: [Evidence Artifact Source, Authority & Revision Crosswalk](PHASE3_EVIDENCE_ARTIFACT_SOURCE_AUTHORITY_AND_REVISION_CROSSWALK.md).

- Pins all 30 existing EVID labels to current repository source/blob revisions at PR head 300dc81f26456d8896928c8b8b3c20daf9e9a031.
- Distinguishes product decisions, public API semantics, enforced configuration, separately authorized measurement and owner/legal receipts (P/A/C/M/O).
- Reconciles the seven changed principal-input blob SHAs in the manifest's historical creation baseline; the historical table remains preserved and is not a current source pin.
- Apple stop/unregister/dispose/cancel pages remain limited to their documented semantics; no undocumented callback/worker drain is inferred.
- AU/VST3 product scope remains approved, while host-specific engineering/research stays deferred under DEC-043.

No EVID, fixture, Acceptance Criteria or readiness ID is added. No test or gate closure is claimed; readiness remains 7/66 and R1 traceability 124/124.


## 58. Source authority conflict and supersession traceability — 2026-11-30

Normative audit: [Source Authority Conflict & Supersession Audit](PHASE3_SOURCE_AUTHORITY_CONFLICT_AND_SUPERSESSION_AUDIT.md).

- Maps the approved DEC hierarchy against candidate DSP/framework proposals, historical AU/VST3 research, Freeze, persistence and parameter documents.
- Confirms that DEC-008/009/010 are superseded by DEC-017/018/019/020; DEC-004/026 product formats remain approved while DEC-043 defers host work.
- Preserves DEC-042 Source Snapshot semantics and AC-AUD-028's unresolved mixed-result owner policy.
- Separates DEC-025/042 payload requirements from Q-T15's unapproved Standalone container encoding/durability.
- Separates Standalone canonical string IDs from deferred AU/VST3 numeric host IDs and host exposure under Q-T12/DEC-043.
- Marks host-specific AU/VST3/MPE/persistence fixtures as future references, not active Standalone work or executed tests.

No R1 requirement, AC, fixture, EVID or readiness ID is added. The 124/124 traceability baseline is unchanged; no test or gate closure is claimed.


## 59. Standalone gate dependency and owner-decision sequencing traceability — 2026-11-30

Normative crosswalk: [Standalone Gate Dependency & Owner-Decision Sequencing Matrix](PHASE3_STANDALONE_GATE_DEPENDENCY_AND_OWNER_DECISION_SEQUENCING_MATRIX.md).

- Maps Q-T01…Q-T17 and SG-00…SG-11 to hard predecessors, evidence prerequisites, owner/legal receipts, separate authorization and deferred scope.
- Preserves the DEC-043 Standalone-only execution boundary; DEC-004/026 AU/VST3 product-format scope remains approved, while host-specific work remains deferred.
- Makes Q-P10 reference-machine approval distinct from benchmark authorization and Q-T01 framework recommendation distinct from shell-spike authorization.
- Connects Q-T05/Q-T07 closure to Q-T15 peak memory, Q-T03/Q-T17 target evidence, AC-AUD-028 and multiple-open-document policy.
- No requirement, Acceptance Criteria, fixture, EVID or readiness ID is added. No owner policy, technical choice, test result or gate closure is claimed.

The 124/124 R1 acceptance/release-gate traceability baseline and 7/66 documentary readiness snapshot remain unchanged.


## 60. Staged closure and dependency-cycle control — 2026-11-30

Normative rule: [Standalone Gate Dependency & Owner-Decision Sequencing Matrix](PHASE3_STANDALONE_GATE_DEPENDENCY_AND_OWNER_DECISION_SEQUENCING_MATRIX.md) §11.

- Q-T05/Q-T06/Q-T12/Q-T15 candidate design outputs are parallel inputs to the symbolic Q-T07 reservation vector.
- Finite Q-T07 evidence is a later prerequisite for capacity/quality/persistence verification, not for the initial symbolic domain models.
- Q-T12 candidate registry and Q-T15 candidate schema are prepared in parallel; final registry-to-state mapping is reconciled after owner review.
- This staged interpretation prevents circular documentary prerequisites while preserving all final evidence and owner gates.

No R1 requirement, Acceptance Criteria, fixture, EVID or readiness ID is added. No gate closes; readiness remains 7/66 and R1 traceability 124/124.


## 61. Feasible-state global reservation vector and capacity-dimension reconciliation — 2026-11-30

Normative proof: [Feasible-State Capacity Enumeration and Global Reservation Vector Proof](PHASE3_FEASIBLE_STATE_CAPACITY_ENUMERATION_AND_GLOBAL_RESERVATION_VECTOR_PROOF.md).

- The global byte model distinguishes coordinator-accounted project-owned `B_known` from decoder/library-private `B_opaque`; `B_total = B_known + B_opaque` remains unknown while Q-T16 has no finite authoritative workspace bound.
- The non-byte vector preserves `J_d` preparation-job records, `X_d` executing attempts and `Cw_d` worker-completion destinations as independent capacities; `J_max` is not a completion-record maximum.
- RES-GVEC-16 is the existing planned oracle for unknown `B_opaque`; no new fixture or Acceptance Criteria ID is introduced.
- The 14-state feasible set, 98 state/cut cells, DEC-025/042/043 and the Standalone-only work boundary remain unchanged. Q-T07/Q-T16, finite maxima and owner/platform gates remain open.

No test, benchmark, process-memory measurement, implementation or Phase 5 execution was performed. Readiness remains 7/66; R1 traceability remains 124/124.


## 62. Global vector component completeness and no-double-count traceability — 2026-11-30

Normative audit: [Global Vector Component Completeness and No-Double-Count Audit](PHASE3_GLOBAL_VECTOR_COMPONENT_COMPLETENESS_AND_NO_DOUBLE_COUNT_AUDIT.md).

- Cross-links the complete V(s) projection to the Capacity Dimension Ownership Register, Capacity Evidence Matrix, Resource Coordinator, Memory Admission, Threading/Ownership and completion-record coexistence proof.
- The projection explicitly preserves root/displacement; S/P/J; N/L; PM/I/W/G/A_live/I_persist; typed outcomes and X/Cw/D; R_max/RetireDoneSlots; Cap_term/Cap_recon/Cap_status/Cap_life; page, producer, callback, queue, render, close-scope, quarantine and persistent dimensions.
- Aggregate views and logical classes are not new additive pools. Backing metadata bytes are counted once in B_known; B_opaque remains an unresolved Q-T16 evidence dimension.
- Adds planned RES-GVEC-19…26 only; no R1 requirement or Acceptance Criteria ID is added. R1 traceability remains 124/124 and readiness remains 7/66.


## 63. Pre-boundary implementation symbol and evidence reality — 2026-12-01

Normative audit: [Pre-Boundary Implementation Symbol & Evidence Reality Audit](PHASE3_PRE_BOUNDARY_IMPLEMENTATION_SYMBOL_AND_EVIDENCE_REALITY_AUDIT.md).

- Inspected the separate implementation stack through PR #18: `FrameCount`, `SampleOffset`, `Generation`, `LayerIndex`, `SampleRate`, borrowed `BasicAudioBusView`, `ProcessBlockView` and caller-supplied `RenderCapacity`.
- PRE-BND-09 and PRE-BND-11 have only narrow frame-capacity/process-view sub-contracts; these are not callback activation or voice/grain admission. PRE-BND-01…08, PRE-BND-10 and PRE-BND-12…14 have no matching implementation symbol in the inspected source tree.
- The implementation PRs #14…#18 are a separate, stacked, unmerged line and are not contained in PR #6. Source existence on that line is not evidence of integration into the architecture branch.
- PR-reported Linux tests are recorded as reported evidence only; cancelled macOS runs and the pending macOS 15 check do not establish macOS support, Q-T03 closure or platform/hardware behavior.
- DEC-017/018/019/020/025/028/042/043 remain unchanged. No numeric capacity, API/ABI, owner policy or full PRE-BND verification is claimed.

No formal R1 Acceptance Criteria, fixture, EVID or readiness ID is added. R1 traceability remains 124/124; documentary readiness remains 7/66. No gate closes.
