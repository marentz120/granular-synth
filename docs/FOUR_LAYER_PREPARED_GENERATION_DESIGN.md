# Four-Layer Prepared Generation — Design Proposal

## Status

Proposed implementation design. This document does not claim that four-layer generation ownership is implemented or validated.

## Verified current boundary

At the current engine stack HEAD, `FourLayerAudioEngine` is a non-owning mixer. Its `LayerEngine` entries retain pointers to caller-owned `SamplerPlaybackCursor`, `SamplerLayer`, `GranularVoice`, or `GranularLayer` objects. Its four scratch buffers are also borrowed spans.

The concrete `SamplerLayerRuntimeState` and `GranularLayerRuntimeState` exercised by PRs #62 and #63 are test-local fixtures. The tests prove the lifetime pattern for one layer, but do not yet provide production runtime-state types or a production aggregate owning four layer generations. Therefore the existing tests must not be described as proof of four independent production generations.

## Proposed ownership shape

Introduce a non-copyable, non-movable `PreparedFourLayerGeneration` as the single activation handle. It owns four independently prepared layer slots. Each slot is an explicit Sampler-or-Granular alternative, with concrete production runtime-state types that own:
- one immutable prepared PCM asset and its borrowed view;
- the engine-specific voice pool;
- for Granular, per-voice grain storage and prepared window storage;
- the Sampler/Granular layer object whose spans point into that same stable runtime state.

Use a closed compile-time alternative (for example, a `std::variant` of owning pointers to the two concrete generation types) rather than virtual dispatch in Render. Each concrete generation object is allocated and fully constructed before its borrowed spans are bound. It is never moved after binding.

The four-layer aggregate also owns the render scratch storage. After all four layer slots and scratch buffers are final, preparation creates the existing `LayerEngine` pointer descriptors and the existing `FourLayerAudioEngine` mixer in place. The mixer remains non-owning; its pointers are valid because the enclosing prepared generation owns every target and is itself non-movable.

The aggregate is published as one `std::unique_ptr<PreparedFourLayerGeneration>` through the existing `RuntimeActivationCoordinator`. This preserves the existing one-handle activation/retirement topology. Housekeeping destroys the complete retired aggregate only after Render transfers ownership. Shutdown reclaims the active aggregate only after stop acknowledgment.

## Preparation and failure rules

- All allocations, vector sizing, PCM preparation, voice/grain construction and pointer binding occur before publication.
- Per-layer capacities are supplied by the caller/preparation request. No product-wide voice/grain/CPU/RAM budgets or platform guarantees are introduced.
- A layer preparation failure rejects the complete candidate; no partially prepared four-layer aggregate is published.
- The active generation remains untouched when preparation or publication fails.
- No runtime storage is resized or structurally modified after publication.
- The Render path performs only bounded pointer/variant selection, existing layer rendering and fixed-buffer mixing. No allocation, deallocation, lock, wait, I/O or logging is permitted.
- The design does not change note allocation, voice stealing, grain scheduling, DSP, interpolation, envelopes or other musical behavior.

## Acceptance criteria

1. Four independent layer slots can be configured in any Sampler/Granular combination, including all-Sampler and all-Granular.
2. Each slot owns its own PCM asset, runtime state and voice/grain storage; no borrowed view crosses layer-generation ownership.
3. A production four-layer candidate is prepared completely before it can be published.
4. The candidate is transferred as one handle through the existing activation coordinator; replacement retires the prior complete aggregate without destroying it on Render.
5. Tests cover all-Sampler, all-Granular, mixed configurations, independent per-layer output routing, master summation, deterministic capacity rejection, preparation failure atomicity, replacement, retirement, stop acknowledgment and post-stop reclamation.
6. A mixed four-layer offline render test exercises the production aggregate, not only manually assembled non-owning `LayerEngine` pointers.
7. Debug, Release, TSan and ASan/UBSan full CTest pass on the exact HEAD.
8. RT allocation/deallocation guards cover the aggregate's render and activation boundary paths.
9. Documentation and `DECISIONS_LOG.md` record the final approved ownership contract before implementation is considered complete.

## Open implementation questions to resolve by code inspection

- Exact production names and constructors for the two concrete per-layer generation types.
- How the existing `FourLayerAudioEngine::create` optional return is safely emplaced without moving self-referential storage.
- Exact caller-facing preparation request type and how four different PCM assets are supplied.
- Whether the existing offline renderer can invoke the aggregate directly without adding a second render abstraction.

These are implementation details to resolve within the current architecture; do not introduce new queue topology or product policy to answer them.

## Explicit exclusions

No device callback, CoreAudio/CoreMIDI, JUCE, UI, AU/VST3 adapter, file decoder, resampler, release packaging, new numeric budget, new sample-rate/buffer guarantee or musical behavior change.
