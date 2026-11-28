# Product Vision

GRANULAR SYNTH is a professional granular synthesizer for macOS, intended as a standalone instrument and audio plug-in.

## Positioning

**Deep granular sound. Immediate creative control.**

The product combines professional granular depth and sound quality with a fast, legible workflow and performance-oriented playability. This is a product direction, not a claim that every workflow or performance target has already been validated.

## Product pillars

- **Depth:** serious granular and sampler sound-design capability.
- **Sound Quality:** quality-first sound and clean behavior; avoid unsupported claims such as mathematically alias-free output.
- **Visibility:** real-time visualization that faithfully explains grain activity and its relationship to the source.
- **Workflow:** a short, discoverable path from source material to a useful, controllable sound.
- **Playability:** reliable hands-on control, MIDI integration and live-performance workflow.

Use these pillars to evaluate new features and trade-offs. A feature need not maximize every pillar, but material trade-offs should be explicit (DEC-057).

## Functional benchmark
The primary benchmark is Tasty Chips GR-MEGA. Study its documented capabilities and workflows, then define an original GRANULAR SYNTH product specification. This is a functional reference, not permission to copy proprietary firmware or source code.

## Goals
- Expressive, high-quality granular sound design and musical performance.
- A coherent sample-based workflow.
- Stable, low-latency, drop-out-free real-time audio.
- Standalone and plug-in use with consistent sound and parameter behavior.
- MIDI control and automation where appropriate.
- A genuine live-performance tool, fully controller-operable for essential operations, not merely a plugin wrapper (DEC-016; see docs/LIVE_PERFORMANCE_SPECIFICATION.md).

## Delivery targets
macOS Standalone, AU and VST3 are the approved R1 delivery targets (DEC-004, DEC-026). Exact AU/VST3 component, bus and host integration remain Phase 3 technical decisions; this is not a framework or implementation approval.

## Primary use cases (decided)
Both studio sound design and live performance are primary — **DEC-015, Approved 2026-11-27**. Standalone is a complete performance instrument, not merely a plug-in wrapper.

## Approved R1 product scope
- Four independent layers, each selectable as Granular or Sampler (DEC-017).
- Granular and Sampler engines; Granular Slice deferred, Tape later (L2), Spectral later (L3).
- Live input per layer, Freeze per layer/globally, per-layer recording and stereo master-mix recording.
- Full central step sequencer, Patterns/Chains/Performance Sets, performance controls and generic MIDI-controller editing/operation.
- R1 effects: Delay, Ping-pong Delay, Reverb, Chorus, EQ3, Saturator and Compressor (DEC-023).
- Searchable desktop Preset/Library with performance-bank recall; unsaved recording buffers embedded in plugin state (DEC-022/025).
- Generic MIDI controller operation, per-layer MIDI channels, MPE, MIDI Clock input and no R1 MIDI feedback or named-controller templates (DEC-021, DEC-033…039).
- R1 product targets include ≥6 minutes stereo sample duration per layer at 48 kHz and 0.1–5000 ms grain size; technical feasibility/resource limits remain Phase 3/5 (DEC-028/035).
- See docs/R1_PRODUCT_SPECIFICATION.md and DECISIONS_LOG.md DEC-015…DEC-041.

## Still open
- Framework, supported macOS versions, CPU architectures and measured resource budgets.
- Exact AU/VST3 component/bus implementation and host validation.
- Detailed UI/UX and controller-mapping workflows.
- Legal, naming, distribution and licensing decisions; factory-content authorship, count, production schedule and sample rights remain open.

See docs/OPEN_QUESTIONS.md and docs/DECISIONS_LOG.md.
