# Prepared Runtime Generation — Ownership Integration

## Purpose

`PreparedSampleAsset` owns PCM, while Sampler and Granular runtime objects may retain borrowed `SampleBufferView` instances. Publishing only the asset handle is insufficient when runtime state using those views can outlive or be replaced independently.

This increment introduces a preparation-time aggregate that owns both the asset and runtime state built from a view into that asset. Publish the aggregate as one owning generation handle through the existing `RuntimeActivationCoordinator`.

## Lifetime invariant

- Prepare the asset first; its heap address remains stable.
- Allocate the generation before constructing runtime state.
- The builder receives the immutable borrowed view and an empty `std::optional<RuntimeState>` slot owned by the generation.
- The builder must `emplace` runtime state directly into that slot, then bind any self-referential spans or pointers to members of the in-place object.
- Runtime state is never moved after internal borrows are established. Builders must not return a runtime object by value or move it into the generation.
- The generation is non-copyable and non-movable. Publish its `std::unique_ptr` as the coordinator handle.
- The generation stores the owning asset before the runtime-state slot. Reverse member destruction destroys runtime borrowers before releasing PCM.
- Render borrows runtime state only while the generation is active. Housekeeping destroys retired generation handles after Render transfers them. After acknowledged stop, teardown reclaims the active generation off Render.

## Failure behavior

A missing asset, invalid view, builder failure, or builder that leaves the runtime-state slot empty returns an empty owner. No partially initialized generation is published. Builder execution, state construction and all allocation remain in preparation.

## Validation

The headless `gs.prepared_sample_generation` target covers:
- borrowed PCM binding and generation publication/activation/replacement/retirement;
- Housekeeping and post-stop reclamation;
- failed preparation without partial publication;
- a self-referential `GranularVoice` constructed in the generation-owned state slot, with grain storage and window arrays owned by that same stable state object.

The Granular regression renders a block that spawns a grain and verifies that the generation's own grain slot becomes active. ASan/UBSan on the exact HEAD is required to validate the lifetime path.

Concrete Sampler/Granular layer aggregation and voice-pool retirement remain follow-up integration work; this increment specifically closes the move-after-binding defect in the generic generation builder.

## Boundaries

No decoder, file I/O, resampler, queue topology, sample-rate guarantee, numeric capacity/budget, device callback, framework, UI or plugin adapter is introduced.


## Concrete Sampler cursor integration

The gs.prepared_sampler_generation headless target constructs a SamplerPlaybackCursor inside a SamplerRuntimeState emplaced directly in the generation-owned optional slot. The cursor borrows the generation's immutable PCM view.

The tests cover stereo sample reads and one-shot completion, replacement/retirement through the existing RuntimeActivationCoordinator, continued validity of the retired cursor until Housekeeping takes ownership, and active-generation transfer after acknowledged stop.

This is concrete cursor-to-generation integration. It does not yet claim full SamplerVoice/SamplerLayer or four-layer engine generation aggregation.


## Concrete Sampler layer and voice-pool integration

The headless `gs.prepared_sampler_layer_generation` target constructs a `SamplerLayerRuntimeState` directly in the generation-owned optional slot. That state owns its fixed-capacity `SamplerVoice` array and a `SamplerLayer` whose borrowed span refers to that array. Each voice receives a `SamplerPlaybackCursor` built from the generation-owned immutable PCM view.

The regression covers:
- in-place state construction and a non-movable runtime-state assertion;
- two simultaneous voices and deterministic rejection when caller-supplied capacity is exhausted;
- stereo render output from both voices;
- note-off and independent ADSR release progression;
- voice retirement at envelope Idle and reuse of the released slot.

This increment proves concrete SamplerLayer/SamplerVoice containment in a prepared generation. It does not yet aggregate four independent layer generations, integrate the Granular layer into the same owner, or change Sampler musical behavior.


## Concrete Granular layer, voice and grain-storage integration

The headless `gs.prepared_granular_layer_generation` target constructs a `GranularLayerRuntimeState` directly in the generation-owned optional slot. Preparation allocates and sizes the per-voice grain storage, prepares the shared window, constructs each `GranularVoice` against those stable buffers, and only then binds the `GranularLayer` span to the completed voice vector.

The runtime state is non-copyable and non-movable. Its vectors are fully reserved/populated during preparation and are not resized or mutated structurally after publication. Render uses the existing GranularLayer/GranularVoice path and caller-prepared storage only.

The regression covers:
- generation ownership of PCM, window, per-voice grain storage, voices and layer;
- two simultaneous notes and deterministic capacity rejection;
- grain spawning and rendered output;
- note-off, envelope-idle voice retirement and voice-slot reuse;
- selected allocation/deallocation guard around render and release.

This proves one concrete GranularLayer generation. Four-layer aggregation and cross-generation activation/reclamation remain separate acceptance criteria.


## Production four-layer prepared generation

The production `PreparedFourLayerGeneration` is the single non-copyable, non-movable activation handle for four independent layer generations. Each slot is a closed Sampler-or-Granular alternative backed by its own `PreparedSampleGeneration`, so each PCM asset and its runtime borrowers share one stable lifetime.

Sampler slots own their `SamplerVoice` pool and `SamplerLayer`. Granular slots own the prepared window, per-voice grain buffers, `GranularVoice` pool and `GranularLayer`. Runtime states are emplaced in their final generation-owned optional slots; no state is moved after spans are bound.

The aggregate owns eight render scratch buffers. It binds the existing `FourLayerAudioEngine` only after all layer owners and scratch storage have reached their final storage. The mixer remains non-owning. The aggregate handle is transferred as one `std::unique_ptr<PreparedFourLayerGeneration>` through the existing `RuntimeActivationCoordinator`; no queue topology or capacity change is introduced.

Preparation is all-or-nothing. An invalid asset, zero/invalid caller-supplied capacity, invalid Granular configuration, failed layer builder or allocation exception returns no aggregate. The currently active generation is unaffected because publication is attempted only after the complete candidate exists.

The production `gs.prepared_four_layer_generation` target covers all-Sampler, all-Granular and mixed arrangements, per-layer routing, master summation, guarded Render, failed preparation, coordinator replacement/retirement and post-stop ownership transfer. The coordinator boundary is also guarded against selected allocation/deallocation.

No DSP or musical policy is changed. All note, voice, grain, envelope and rendering behavior remains delegated to the existing Sampler/Granular layer implementations.
