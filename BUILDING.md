# GRANULAR SYNTH — Build Foundation

This repository now contains the first framework-independent C++20 build and test foundation. It is intentionally not an application shell or audio engine implementation.

## Requirements

- CMake 3.25 or newer.
- A C++ compiler with C++20 support.
- macOS 14 GitHub Actions runner for the initial CI target.

The macOS deployment target, Universal 2 architecture policy, exact Xcode/Apple Clang version, JUCE/framework choice and dependency licences remain open gates. The CI runner image is selected for an initial build proof only; it does not approve a minimum supported macOS version or CPU architecture.

## Configure, build and test

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DGS_BUILD_TESTS=ON
cmake --build build --config Debug --parallel 2
ctest --test-dir build -C Debug --output-on-failure
```

For an optimized build, use `Release` instead of `Debug`.

## Current scope

- `gs_core` is an interface target for the framework-independent core.
- C++20 is required through CMake compile features.
- The headless CTest targets verify the compiler language mode, standard-library view semantics, initial core value-type invariants (four-layer index bounds, sample-offset bounds, generation equality and finite-positive sample-rate representation), borrowed mono/stereo/inactive audio bus views including zero-frame callback cases, and process-block extent consistency across main, layer and physical input buses.
- No third-party runtime or test framework dependency is introduced.
- No audio callback, DSP, device, MIDI, persistence, UI or plugin behavior is implemented by this foundation.

## Evidence boundary

A passing CI run proves that this build foundation configures, compiles and runs its smoke test on the declared runner. It does not prove audio correctness, real-time safety, supported hardware, deployment compatibility, Universal 2 output, or release readiness.
