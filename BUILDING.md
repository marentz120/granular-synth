# GRANULAR SYNTH — Build Foundation

This repository contains the framework-independent C++20 core build and headless test foundation. It is not an application shell or audio-engine implementation.

## Requirements

- CMake 3.25 or newer.
- A C++ compiler with C++20 support.
- macOS 15 GitHub Actions runner for the current CI validation target.

The macOS deployment target, Universal 2 architecture policy, minimum supported macOS version, framework choice and dependency licences remain separate architecture decisions. The CI runner image is used for build validation only; it does not approve a minimum supported OS or CPU architecture.

## Configure, build and test

Recommended CI-equivalent presets:

```sh
cmake --preset ci-debug
cmake --build --preset ci-debug --parallel 2
ctest --preset ci-debug

cmake --preset ci-release
cmake --build --preset ci-release --parallel 2
ctest --preset ci-release
```

Manual configuration remains supported:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DGS_BUILD_TESTS=ON -DGS_WERROR=ON
cmake --build build --config Debug --parallel 2
ctest --test-dir build -C Debug --output-on-failure
```

## Build safeguards

- `gs_warnings`: explicit compiler warning policy; CI presets enable warnings-as-errors.
- `gs_determinism`: disables floating-point contraction and rejects common fast-math flags. This constrains compiler transformations; it does not prove engine-level or cross-platform bit determinism.
- `gs.no_framework_in_core`: scans public core headers for known framework, plug-in SDK and platform audio includes. This is a mechanical include-text guard, not a linker-level proof.
- `gs.rt_guard`: test-only replacement global `new`/`delete` instrumentation. It detects only those operators on the current test thread. It does not detect malloc-family calls, locks, I/O, system-library allocations or unbounded work. It is not a real-time-safety proof.

## Current scope

- `gs_core` remains an interface target for the framework-independent core.
- C++20 is required through CMake compile features.
- Headless tests cover C++20 standard-library views and the RtGuard instrumentation.
- No third-party runtime or test framework dependency is introduced.
- No audio callback, DSP, device, MIDI, persistence, UI or plug-in behavior is implemented by this foundation.

## Evidence boundary

A passing CI run proves only that the current build targets configure, compile and pass their registered tests on the declared runner. It does not prove audio correctness, real-time safety, supported hardware, deployment compatibility, Universal 2 output or release readiness.
