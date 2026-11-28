# GRANULAR SYNTH — Implementation Status

**Updated:** 2026-11-28  
**Owner authorization:** Explicitly granted for implementation, builds, tests and hardware measurements.  
**Active branches:** `implementation/standalone-core-foundation` (PR #14), `implementation/core-domain-types` (PR #15), `implementation/audio-buffer-views` (PR #16), and `implementation/process-block-view` (PR #17)  
**Execution scope:** macOS Standalone first (DEC-043); framework-independent core only until Q-T01/Q-T03 are resolved.

## Current milestone

### Milestone A — Build and test foundation

**State:** Implemented locally; awaiting macOS CI evidence.

Delivered:
- Root CMake project with a framework-independent `gs_core` interface target.
- C++20 compile-feature requirement and compiler-extension mode disabled.
- Headless CTest smoke target.
- Debug/Release macOS GitHub Actions workflow.
- Build instructions and dependency-free baseline (no third-party runtime or test framework).
- Owner authorization recorded in `CLAUDE.md` and the implementation handoff.

### Milestone B — Core domain value types

**State:** Initial value types implemented and locally verified; API remains internal/provisional.

Added:
- `FrameCount`, `SampleOffset` and `Generation` value types.
- `LayerIndex` factory constrained to the four approved R1 layers.
- `SampleRate` finite-positive representation validation only; no supported-rate range is implied.
- Boundary tests for layer indices, zero/last/out-of-range sample offsets, generation equality and invalid sample-rate representations.

No event-ordering policy, parameter IDs, DSP, process context, numeric resource limits or device behavior was introduced.

### Milestone B — Borrowed audio bus views

**State:** Implemented and locally verified; framework-neutral value/view layer only.

Added `BasicAudioBusView<float/const float>` for explicit inactive, mono and stereo views. Creation validates channel count and exact frame extents, including zero-frame callbacks. The view is non-owning and documents that backing storage is borrowed for the process call only. Tests cover valid/invalid layouts, extent mismatch, inactive buses, read-only views and zero-frame stereo.

### Process block view

**State:** Implemented and locally verified; borrowed process envelope only.

Added `ProcessBlockView` containing the main output, four layer outputs, physical input bus list, four logical layer input routes, frame count, validated sample rate and optional borrowed context pointer. Factory validation rejects any bus whose frame extent differs from the current block. The view does not define event ordering, transport semantics, render capacity, or processing behavior.



### Executed verification

| Environment | Configuration | Result |
|---|---|---|
| GNU 14.2.0, CMake 3.31.6, Linux container | Debug configure/build + CTest | PASS — 4/4 |
| GNU 14.2.0, CMake 3.31.6, Linux container | Release configure/build + CTest | PASS — 4/4 |
| Clang 17.0.0, CMake 3.31.6, Linux container | Debug configure/build + CTest | PASS — 4/4 |

The source files were read back from GitHub and reproduced in the local test workspace before executing these commands. This is local compiler evidence, not a macOS runner result.

### CI status

The macOS 14 Debug/Release GitHub Actions workflow is committed. The automatically created workflow runs were cancelled before useful job logs were available; no macOS build or test pass is claimed. A subsequent PR-targeted run is still required.

## Explicitly not implemented

- No JUCE, AppKit or SwiftUI dependency or application shell.
- No CoreAudio/CoreMIDI device integration.
- No production DSP, grain scheduler, sampler, voice engine or FX.
- No parameter registry/public IDs.
- No project persistence implementation.
- No AU/VST3 code.
- No hardware measurement or real-time safety claim.

## Remaining architecture gates

- Q-T01/Q-L04: framework and licence/legal approval.
- Q-T03: minimum macOS and supported architecture approval.
- Q-T07: measured global grain budget and deterministic overload limits.
- Q-T12: complete semantic parameter descriptor manifest and owner review.
- Q-T15: final container schema/codec/migration and durability evidence.
- Q-T16/Q-T17: decoder/device-rate/buffer validation on approved macOS hardware.

## Next implementation increment

Next: add render-capacity and lifecycle-generation validation, then design bounded real-time infrastructure with explicit producer topology and saturation tests. Event ordering (AR-01), voice/grain overload (AR-02), parameter registry (Q-T12), framework (Q-T01) and target OS/architectures (Q-T03) remain gated.

## Progress accounting

- Milestone A source/build foundation: implemented; macOS CI proof pending.
- Milestone B core domain types: initial increment implemented and tested.
- Local verification: 3 CMake build/test configurations passed (4/4 each).
- macOS CI: pending.
- Product implementation: initial foundation only; no audio product behavior yet.
- Phase 3 / R1 release readiness: not closed.
