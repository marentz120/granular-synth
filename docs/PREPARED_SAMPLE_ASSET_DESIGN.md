# Prepared Sample Asset — Ownership and Runtime Design

**Status:** Design/acceptance specification for the R1 owning-PCM increment  
**Decision:** DEC-074  
**Base:** stacked directly on the current PR #55 head; no existing PR base is retargeted.

## Purpose

The Sampler and Granular kernels consume `SampleBufferView`, an immutable borrowed view over decoded mono/stereo float PCM. This document defines the smallest owning resource that can safely supply that view across the existing runtime generation lifecycle.

This increment is deliberately not a file decoder or asset browser.

## Proposed resource shape

A `PreparedSampleAsset` owns one or two planar PCM channels in preparation-owned storage. The implementation may use standard dynamic storage only in the non-Render preparation context. It must not expose mutable channel storage after successful construction/publication.

A successful preparation operation must:

1. Validate channel count and non-empty frame extent.
2. Validate exact equal extents for stereo channels.
3. Reject non-finite PCM using `validate_sample_pcm`.
4. Establish immutable channel storage whose address and extent remain stable until reclamation.
5. Expose a `SampleBufferView` borrowing that storage.

A failed preparation operation must not publish a partially initialized asset.

## Lifetime and ownership protocol

1. **Prepare:** Loader/Control allocates and fills PCM, validates it, and creates the immutable asset.
2. **Publish:** Control transfers an owning handle through the existing Publication SPSC channel as part of a prepared generation.
3. **Activate:** Render adopts the prepared generation only at the established render boundary and only when retirement backpressure permits.
4. **Borrow:** Sampler/Granular may retain/use the view only within the active generation lifetime. No independent view may outlive its asset.
5. **Retire:** Render transfers the old generation handle through the existing Retirement channel. If the channel is full, Render keeps ownership and defers activation; it must not destroy, allocate, block, or overwrite.
6. **Reclaim:** Housekeeping receives the retired generation and performs asset destruction and PCM deallocation outside Render.

The asset's owning handle must satisfy the queue's nothrow-move/destruction constraints. For a Render-side handle move, the moved-from destructor must be non-allocating and non-blocking. The final asset destructor must run only in Housekeeping.

## Thread and mutability rules

- PCM writes, allocation, validation, decoding and any future conversion happen off Render.
- Published PCM is immutable.
- No resize, reallocation, mutation, or storage relocation is allowed while published.
- The borrowed view does not provide ownership or synchronization.
- The generation owner, not the view, defines the lifetime boundary.
- Queue producer/consumer topology remains exactly as documented in the runtime ownership design.

## Headless acceptance tests

- Mono asset owns and exposes the exact prepared PCM.
- Stereo asset owns two equal-length channels and exposes both correctly.
- Empty, mismatched and unsupported channel extents are rejected.
- NaN and positive/negative infinity are rejected before publication.
- View data remains stable while the owner remains alive.
- Moving an owning handle through Publication and Retirement preserves exactly-once destruction.
- A full Retirement queue causes deferral with ownership retained by Render; it never triggers asset destruction on Render.
- Housekeeping performs final reclamation after Render relinquishes the generation.
- Debug, Release, TSan and applicable ASan/UBSan CTest suites pass on the exact implementation HEAD.

## Explicit non-goals

- File formats, file I/O or decoding.
- Sample-rate conversion or resampling.
- Normalization, clipping or finite out-of-range sample policy.
- Compression, streaming or disk-backed assets.
- Asset discovery, persistence, UI or hot-reload policy beyond existing generation transfer.
- Device callbacks, CoreAudio/CoreMIDI, JUCE, AU/VST3 or any framework adapter.
- Global asset, memory, voice or grain budgets.
- Supported sample-rate/buffer guarantees or measured performance claims.

## Implementation sequence

1. Add the owning PCM value/resource and a preparation factory.
2. Add focused ownership/validation tests.
3. Add a generation-level integration test using the existing SPSC/coordinator protocol.
4. Run exact-head Debug, Release, TSan and applicable ASan/UBSan.
5. Update the render audit and implementation status with exact evidence.

No implementation is considered complete until the tests above pass and the owning destructor is demonstrably excluded from Render.
