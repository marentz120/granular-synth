# GRANULAR SYNTH — Build Foundation

This branch consolidates the framework-independent C++20 Milestone A/B core foundation and headless tests. It is not an application shell or audio-engine implementation.

## Requirements
- CMake 3.25 or newer.
- A C++ compiler with C++20 support.
- macOS 15 GitHub Actions runner for current CI validation.

The macOS deployment target, Universal 2 architecture policy, minimum supported macOS version, framework choice and dependency licences remain separate architecture decisions. The CI runner image does not approve a minimum supported OS or CPU architecture.

## Configure, build and test

```sh
cmake --preset ci-debug
cmake --build --preset ci-debug --parallel 2
ctest --preset ci-debug

cmake --preset ci-release
cmake --build --preset ci-release --parallel 2
ctest --preset ci-release
```

## Build safeguards
- `gs_warnings`: explicit compiler warning policy; CI presets enable warnings-as-errors.
- `gs_determinism`: disables floating-point contraction and rejects common fast-math flags. This constrains compiler transformations; it does not prove engine-level or cross-platform bit determinism.
- `gs.no_framework_in_core`: scans public core headers for known framework, plug-in SDK and platform audio includes. This is a mechanical include-text guard, not a linker-level proof.
- `gs.rt_guard`: test-only replacement global `new`/`delete` instrumentation. It does not detect malloc-family calls, locks, I/O, system-library allocations, cross-thread events or unbounded work. It is not a real-time-safety proof.

## Test coverage

Seven CTest entries are registered:
- `gs.build_smoke` — C++20 compiler and standard-library smoke test.
- `gs.core_types` — frame count, sample offset, generation, layer index and sample-rate representation validation.
- `gs.audio_bus_views` — borrowed mono/stereo/inactive bus layouts and frame-extent validation.
- `gs.render_capacity` — caller-supplied frame capacity and exact generation semantics.
- `gs.process_block_views` — process envelope, layer buses, capacity, generation and extent validation.
- `gs.rt_guard` — test-only allocation/deallocation guard behavior.
- `gs.no_framework_in_core` — mechanical include scan of public core headers.

## Evidence boundary

A passing CI run proves only that the build targets configure, compile and pass all registered tests on the declared runner. It does not prove audio correctness, real-time safety, supported hardware, deployment compatibility, Universal 2 output or release readiness. No production DSP or audio callback is implemented.
