# Audio Path — Framework-Independent Processing Contract

**Decision:** DEC-067  
**Status:** Approved bounded implementation  
**Scope:** One validated block, one synchronous processor invocation, borrowed buffers only.

## 1. Purpose

This contract defines the seam between an eventual host/device adapter and the framework-independent C++20 processing core. It builds on ProcessBlockView, AudioBusView, RenderCapacity, and the bounded runtime ownership model.

It is not a device API, callback implementation, DSP engine, or framework selection.

## 2. Block input

The caller must construct a valid ProcessBlockView before invoking the processing entry point. ProcessBlockView validation already enforces:
- Exact active-generation match with the prepared RenderCapacity.
- frames <= prepared maximum.
- Every present input/output bus has exactly the block frame extent.
- At most two channels per bus under the current AudioBusView representation.

Block size may vary between invocations. The core must not assume a fixed device block size. A zero-frame block is valid and performs no sample access.

SampleRate currently validates only a finite positive numeric value. It does not promise support for a particular hardware or host sample-rate set.

## 3. Buffer ownership and lifetime

- All bus views are borrowed and non-owning.
- Input buses are read-only.
- Main output and four layer outputs are writable.
- The processor must not retain ProcessBlockView, spans, or pointers after the call returns.
- The caller owns all backing storage and guarantees it remains valid for the duration of the call.
- This increment makes no aliasing guarantee. Processor implementations must not rely on input/output or output/output aliasing. A later adapter contract must either guarantee disjoint storage or define explicit in-place semantics.

## 4. Processor entry

The entry utility accepts a callable with this exact semantic shape:

`bool processor(ProcessBlockView& block) noexcept`

The callable:
- Runs synchronously on the caller's processing thread.
- Returns true only if it has written every sample of every active output channel for the full block.
- Returns false if it cannot produce a complete valid output block.
- Must not throw, allocate/deallocate, acquire locks, wait, perform I/O, log, call UI/framework APIs, or perform unbounded work.
- Must treat all input buses as read-only and must not retain borrowed memory.

No virtual dispatch, thread creation, queue draining, ownership reclamation, or resource preparation is performed by the entry utility.

## 5. Failure behavior

If the processor returns false, the wrapper clears every active channel in the main output and all four layer outputs to zero before returning ProcessorFailedSilenced. This prevents partially written samples or stale contents from being emitted.

On success, the wrapper returns Processed. The processor is responsible for fully writing all active output samples; the wrapper does not pre-clear successful output.

A zero-frame block returns Processed without invoking the processor. This avoids calling DSP code with an empty block and guarantees no buffer access.

## 6. Boundedness

The wrapper has no allocation, locks, I/O, waits, logging, or internal dynamic storage. Its own work is:
- O(1) dispatch for a non-empty block, plus
- On processor failure only, a fixed number of output-channel traversals proportional to frames (up to ten active channels: master stereo plus four stereo layer outputs).

The failure clear is bounded by the caller-provided frame count, which is itself bounded by the validated RenderCapacity. This is a structural bound, not a numeric latency guarantee.

## 7. Non-goals and deferred decisions

This contract does not decide or implement:
- CoreAudio, AudioUnit, AVAudioEngine, device selection, hot-plug, or a hardware callback.
- JUCE, iPlug2, another framework, or app-shell integration.
- AU/VST3 component or bus layouts.
- DSP, sample decoding, grain scheduling, voice allocation, effects, sequencer, recording, Freeze, or parameter automation.
- Output bus aliasing or in-place processing semantics.
- Supported sample-rate/buffer-size matrix, latency, CPU/RAM limits, overload thresholds, or measured performance.
- Full real-time safety proof. The existing RtGuard and ThreadSanitizer are partial evidence only.

## 8. Acceptance criteria

1. Valid non-empty block invokes the processor exactly once.
2. Successful processor output is preserved without wrapper pre-clearing.
3. Processor failure after partially writing output results in silence on every active output channel.
4. Inactive output buses remain untouched and cause no invalid access.
5. Zero-frame block does not invoke the processor and does not access sample memory.
6. Variable block sizes up to the declared capacity are accepted through the existing ProcessBlockView validation.
7. Compile-time checks reject potentially throwing processor callables.
8. The entry utility compiles without a framework and passes macOS Debug/Release CI.
9. Selected allocation instrumentation detects no allocation/deallocation in wrapper dispatch or failure clearing.

*End of Audio Path contract.*
