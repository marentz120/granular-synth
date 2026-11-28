# Product Vision

GRANULAR SYNTH is a professional granular synthesizer for macOS. The current execution priority is the macOS Standalone application; plugin formats are deferred in the work order (DEC-043).

## Functional benchmark
The primary benchmark is Tasty Chips GR-MEGA. Study its documented capabilities and workflows, then define an original GRANULAR SYNTH product specification. This is a functional reference, not permission to copy proprietary firmware or source code.

## Goals
- Expressive, high-quality granular sound design and musical performance.
- A coherent sample-based workflow.
- Stable, low-latency, drop-out-free real-time audio.
- A complete macOS Standalone instrument first; future plug-in formats should reuse the shared engine where practical.
- MIDI control and automation where appropriate.
- A genuine live-performance tool, fully controller-operable for essential operations, not merely a plugin wrapper (DEC-016; see docs/LIVE_PERFORMANCE_SPECIFICATION.md).

## Delivery targets
DEC-004 and DEC-026 retain the approved product-format scope of macOS Standalone, AU and VST3. **Execution sequencing is narrower:** Standalone is the only active target now; AU/VST3 engineering, research and host validation are deferred until the Standalone readiness gate (DEC-043). This sequencing does not revoke the approved product-format decisions.

## Primary use cases (decided)
Both studio sound design and live performance are primary — **DEC-015, Approved 2026-11-27**. Standalone is a complete performance instrument, not merely a plug-in wrapper.

## Approved R1 product scope
- Four independent layers, each selectable as Granular or Sampler (DEC-017).
- Granular and Sampler engines; Granular Slice deferred, Tape later (L2), Spectral later (L3).
- Live input per layer, Freeze per layer/globally, per-layer recording and stereo master-mix recording.
- Full central step sequencer, Patterns/Chains/Performance Sets, performance controls and generic MIDI-controller editing/operation.
- R1 effects: Delay, Ping-pong Delay, Reverb, Chorus, EQ3, Saturator and Compressor (DEC-023).
- Searchable desktop Preset/Library with performance-bank recall; unsaved recording buffers and Freeze snapshots persist in the Standalone project/document state under DEC-025/042.
- Generic MIDI controller operation, per-layer MIDI channels, MPE, MIDI Clock input and no R1 MIDI feedback or named-controller templates (DEC-021, DEC-033…039).
- R1 product targets include ≥6 minutes stereo sample duration per layer at 48 kHz and 0.1–5000 ms grain size; technical feasibility/resource limits remain Phase 3/5 (DEC-028/035).
- See docs/R1_PRODUCT_SPECIFICATION.md and DECISIONS_LOG.md DEC-015…DEC-041.

## Still open
- Framework, supported macOS versions, CPU architectures and measured resource budgets.
- AU/VST3 component/bus implementation and host validation (deferred under DEC-043).
- Detailed UI/UX and controller-mapping workflows.
- Legal, naming, distribution, licensing and factory-content decisions.

See docs/OPEN_QUESTIONS.md and docs/DECISIONS_LOG.md.
