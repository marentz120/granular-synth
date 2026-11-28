# GRANULAR SYNTH — Implementation Status

**Updated:** 2026-11-28  
**Owner authorization:** Explicitly granted for implementation, builds, tests and hardware measurements.  
**Active branch:** `implementation/standalone-core-foundation`  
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

### Executed verification

| Environment | Configuration | Result |
|---|---|---|
| GNU 14.2.0, CMake 3.31.6, Linux container | Debug configure/build + CTest | PASS — 1/1 |
| GNU 14.2.0, CMake 3.31.6, Linux container | Release configure/build + CTest | PASS — 1/1 |
| Clang 17.0.0, CMake 3.31.6, Linux container | Debug configure/build + CTest | PASS — 1/1 |
| Clang 17.0.0, direct C++20 compile | Warning flags + smoke executable | PASS |

The source was read back from the implementation branch and reproduced in the local test workspace before executing these commands. This is local compiler evidence, not a macOS runner result.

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

Milestone B begins with framework-independent core value types and validation tests only. It will not introduce parameter IDs, event-ordering policy, resource limits, a JUCE dependency or device APIs before their respective gates are closed.

## Progress accounting

- Milestone A source/build foundation: implemented.
- Local verification: 3 CMake build/test configurations passed, plus one direct Clang smoke compile.
- macOS CI: pending.
- Product implementation: initial foundation only; no audio product behavior yet.
- Phase 3 / R1 release readiness: not closed.
