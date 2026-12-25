# Four-Layer Prepared Generation — Approved Implementation Contract

## Status
Owner-approved by Adam on 2026-12-25. This authorizes the bounded internal ownership implementation described below; it does not claim implementation or validation is complete.

## Verified current boundary
At the engine stack HEAD, `FourLayerAudioEngine` is a non-owning mixer. Its `LayerEngine` entries retain pointers to caller-owned layer objects and its scratch buffers are borrowed spans. The concrete Sampler and Granular runtime-state fixtures currently live in tests. They do not prove production aggregate ownership.

## Approved ownership composition
Introduce a non-copyable, non-movable `PreparedFourLayerGeneration` as the single activation handle. It owns four independently prepared layer slots. Each slot is a closed Sampler-or-Granular alternative, and owns:
- one immutable prepared PCM asset and its borrowed view;
- its engine-specific runtime state;
- its voice pool and, for Granular, per-voice grain storage and prepared window storage;
- the layer object whose spans point into that same stable runtime state.

Use closed compile-time alternatives (for example, a variant of owning pointers to concrete generation types), not virtual dispatch in Render. Allocate and fully construct each concrete generation before binding borrowed spans. Never move a runtime state after binding.

The aggregate owns render scratch storage. After all layer and scratch storage is final, construct the existing `LayerEngine` descriptors and `FourLayerAudioEngine` in place. The mixer remains non-owning; the enclosing generation owns all targets and is itself non-movable.

Publish and retire the aggregate as one `std::unique_ptr<PreparedFourLayerGeneration>` through the existing `RuntimeActivationCoordinator`. Do not add a queue or change queue topology/capacities. Housekeeping reclaims retired aggregates only after Render transfers ownership; shutdown reclaims the active aggregate only after stop acknowledgment.

## Preparation and failure rules
- Allocation, PCM preparation, voice/grain construction, sizing and pointer binding occur before publication.
- Every layer's capacities are caller-supplied. Do not invent product-wide voice/grain/CPU/RAM budgets or platform guarantees.
- Any layer preparation failure rejects the complete candidate; no partial aggregate is publishable.
- The active generation is untouched if preparation or publication fails.
- No runtime storage is resized or structurally modified after publication.
- Render performs bounded selection, existing layer rendering and fixed-buffer mixing only. No allocation, deallocation, lock, wait, I/O or logging.
- Preserve all existing DSP and musical behavior: no changes to note allocation, voice stealing, grain scheduling, gain, envelopes, interpolation or parameter semantics.

## Acceptance criteria
1. Four independent production layer slots support any Sampler/Granular combination, including all-Sampler, all-Granular and mixed.
2. Each slot owns its PCM asset, runtime state and voice/grain storage; no borrowed view crosses generation ownership.
3. A complete four-layer candidate is prepared before publication.
4. The complete candidate transfers through the existing activation coordinator; replacement retires the prior aggregate without Render-side destruction.
5. Tests cover all-Sampler, all-Granular, mixed modes, independent routing, master summation, deterministic capacity rejection, preparation-failure atomicity, replacement, retirement, stop acknowledgment and post-stop reclamation.
6. Mixed offline rendering exercises the production aggregate, not manually assembled borrowed pointers.
7. Debug, Release, TSan and ASan/UBSan CTest pass on the exact implementation HEAD.
8. RT allocation/deallocation guards cover render and activation-boundary paths.
9. The final ownership contract and evidence are recorded in the decisions log.

## Explicit exclusions
No new queue topology, device callback, CoreAudio/CoreMIDI, JUCE, UI, AU/VST3 adapter, decoder, resampler, release packaging, numeric budget, sample-rate/buffer guarantee or musical behavior change.
