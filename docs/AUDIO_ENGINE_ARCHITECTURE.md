# Audio Engine Architecture — R1 Core

**Status:** Owner-authorized incremental implementation plan  
**Scope:** Framework-independent C++20 engine core; headless first  
**Owner instruction:** Proceed through implementation of a working audio engine (2026-12-18)

## Product boundary

R1 has four independent layers. Each layer selects Granular or Sampler. The engine core is shared by future standalone and plugin adapters; adapters are outside this milestone.

## Runtime boundary

- Render consumes already-prepared immutable sample data and caller-prepared bounded state.
- No file access, decoding, allocation/deallocation, locks, waits, logging, or UI/framework calls on render.
- Preparation, decoding, allocation, and destruction stay off render.
- Existing generation publication and retirement primitives define ownership transfer.
- Variable-capacity resources are supplied/prepared by the non-render owner. No voice, grain, sample-memory, or queue budgets are invented here.
- Exhausted caller-supplied capacity must produce deterministic, observable behavior without overruns or blocking.

## Module progression

1. DSP primitives: immutable sample views, interpolation, windows, deterministic RNG and sample-position math.
2. Sampler vertical slice: playback head, pitch-as-rate, one-shot/wrap/bounce, reverse, loop-boundary and release semantics. The playback cursor covers one-shot forward/reverse, wrap and bounce. SamplerVoice now implements DEC-030: Loop Release ON waits for envelope completion before exiting at the next loop boundary; OFF requests exit at the next boundary immediately, then continues toward Stop.
3. Granular vertical slice: grain state, window snapshots, deterministic spawn scheduling, caller-supplied grain storage and stereo accumulation. The first kernel now renders overlapping grains from caller-prepared storage and a caller-supplied window table; full parameterization and musical spawn modes remain future slices.
4. Voice/layer runtime: caller-supplied voice storage, note lifecycle, deterministic voice allocation/stealing, envelopes and per-layer engine selection. Sampler and Granular now each have caller-sized note layers with sample-frame ADSR and deterministic note rejection when full; no unapproved stealing policy is applied.
5. Four-layer engine render: independent layer state, stereo layer outputs and master mix. A first headless mixer now routes prepared Sampler/Granular voice kernels through four independent layer buses and a master sum using caller-supplied scratch buffers.
6. Offline renderer and golden tests: deterministic seeded renders and audio-quality checks. A headless golden test now renders a Sampler voice across different consecutive block sizes and verifies sample continuity and stereo output.
7. Resource/RT validation: allocation guard, TSan where concurrency exists, long-run tests and measured performance on a declared reference machine before numeric promises.

Sequencer, effects, recording/Freeze, device adapters, UI and AU/VST3 integration remain separate workstreams.

## Initial DSP primitive slice

### SampleBufferView
- Non-owning immutable view over decoded mono/stereo float PCM.
- Requires non-empty frames and exact channel extents.
- Does not own, allocate, decode or resample sample memory.
- Backing PCM owner guarantees lifetime for every render use.

### CubicHermiteInterpolator
- Four-point Catmull-Rom cubic interpolation.
- Stateless and allocation-free.
- Clamps positions outside sample extent to the nearest endpoint.
- Returns silence for empty spans, invalid channels or non-finite positions.
- Loop wrap/bounce is handled by playback cursors, not the interpolator.

This is the first internal Standard-quality implementation candidate from DSP_ARCHITECTURE.md. It does not finalize the product interpolation selector/default or claim measured quality/performance.

## Explicit non-goals of this slice

No owning SampleBuffer, file decoder, sample-rate conversion, Loop Release/voice-envelope integration, polyphonic Sampler engine, Grain scheduler, Voice allocator, production capacity, global grain budget, supported sample-rate/buffer matrix, device callback, CoreAudio/CoreMIDI, framework, UI, plugin adapter or complete real-time-safety claim.

## Acceptance criteria

- Mono/stereo views accept exact valid extents and reject malformed extents.
- Cubic interpolation preserves constant signals and linear ramps within floating-point tolerance.
- Boundary extension is deterministic and safe.
- Empty spans and non-finite positions return silence.
- Code compiles under C++20 without framework headers.
- New tests pass macOS Debug and Release CI; existing tests remain green.

*End of Audio Engine Architecture v0.*
