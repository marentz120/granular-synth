# Testing Strategy

**Status:** Initial principles.

## DSP unit tests
- Grain window/envelope output and edge cases.
- Sample interpolation and playback boundaries.
- Scheduler rate, duration and bounded-capacity behavior.
- Pitch/time mapping and parameter scaling.
- Modulation routing, smoothing and clamping.
- Voice allocation, release and stealing.

## Real-time safety
- Detect audio-thread allocations and blocking where feasible.
- Stress dense polyphony and maximum configured grain count.
- Test CPU overload and deterministic resource reduction.
- Test sample-rate and buffer-size changes.
- Run long-duration playback and state-change tests.

## Integration
- Parameter persistence and stable parameter IDs.
- Preset save/load and missing-sample behavior.
- Standalone audio/MIDI device changes.
- AU/VST3 scanning, instantiation, automation and state restoration.
- Session save/reopen in representative hosts.

## Release validation
Define supported macOS versions, hardware, hosts and measurable thresholds before release. Record build configuration, commands, results, environment and known limitations for every milestone.


## Audio Path contract tests (DEC-067)

The framework-independent Audio Path entry utility is validated with headless tests:
- A successful processor is invoked exactly once and its fully written outputs are preserved.
- A processor that partially writes and then reports failure results in silence across every active main/layer output channel.
- Inactive output buses are skipped and their backing storage is not touched.
- A zero-frame block is accepted without invoking the processor or accessing sample memory.
- Compile-time constraints reject potentially throwing processors.
- Selected global allocation/deallocation instrumentation covers the wrapper failure path; this remains partial evidence, not a complete RT-safety proof.

The current CI matrix runs macOS 15 Debug and Release, plus Linux ThreadSanitizer for the concurrent SPSC and runtime activation tests. The Audio Path contract tests are included in both macOS CTest configurations. Hardware callbacks, device-loss behavior, supported sample-rate/buffer-size matrices, latency, and DSP acceptance tests remain future work.


## Prepared sample and Render API validation

- validate_sample_pcm is a preparation-time check for non-finite PCM values; it must run on Loader/Housekeeping, never inside Render.
- The result reports the first invalid channel/frame in deterministic order. It does not normalize or clamp finite samples.
- gs.realtime_core_guard mechanically scans production core/engine source for common blocking, I/O, logging and C allocation API tokens.
- The source-token guard is a conservative regression check only. It is not a complete RT-safety proof; call-graph review, platform-specific inspection and runtime evidence remain necessary.
