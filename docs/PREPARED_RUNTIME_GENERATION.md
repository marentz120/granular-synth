# Prepared Runtime Generation — Ownership Integration

## Purpose

`PreparedSampleAsset` owns PCM, while Sampler and Granular runtime objects may retain borrowed `SampleBufferView` instances. Publishing only the asset handle is insufficient when runtime state using those views can outlive or be replaced independently.

This increment introduces a preparation-time aggregate that owns both the asset and runtime state built from a view into that asset. Publish the aggregate as one owning generation handle through the existing `RuntimeActivationCoordinator`.

## Lifetime invariant

- Prepare the asset first; its heap address remains stable.
- A preparation builder receives an immutable borrowed view and constructs runtime state.
- The generation stores the owning asset before runtime state. Reverse member destruction destroys runtime state before releasing PCM.
- The generation is non-copyable and non-movable. Publish its `std::unique_ptr` as the coordinator handle.
- Render borrows runtime state only while the generation is active.
- Housekeeping destroys retired generation handles after Render transfers them. After acknowledged stop, teardown reclaims the active generation off Render.

## Failure behavior

A missing asset, invalid view, or failed runtime builder returns an empty owner. No partially initialized generation is published. Builder execution and all allocation remain in preparation.

## Validation

The headless `gs.prepared_sample_generation` target covers borrowed PCM state, publication, activation, replacement, retirement, Housekeeping reclamation, and failed preparation.

This generic lifetime primitive does not yet adapt concrete `SamplerPlaybackCursor` or `GranularVoice` APIs. That follow-up must bind those concrete runtime objects to a common generation owner and prove voice/grain retirement.

## Boundaries

No decoder, file I/O, resampler, queue topology, sample-rate guarantee, numeric capacity/budget, device callback, framework, UI or plugin adapter is introduced.
