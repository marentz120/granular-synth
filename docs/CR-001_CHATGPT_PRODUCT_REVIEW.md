# CR-001 ChatGPT Product Review — Market Research Decisions

**Status:** Product direction accepted; requirement-file reconciliation pending  
**Source:** User-provided summary of Claude market research and CR-001 proposal  
**Review scope:** Product positioning, R1 scope, UX principles, and separation of product commitments from engineering validation  
**Branch:** `docs/market-research-product-review`

## Executive decision

The market research supports a differentiated product direction:

> **Deep granular sound. Immediate creative control.**

GRANULAR SYNTH should combine professional granular depth and sound quality with fast, legible workflow and performance-oriented playability. The product should not compete on parameter count alone. It should make complex granular behavior understandable, controllable, and musically useful.

The five product pillars are accepted:

1. **Depth** — serious granular and sampler sound-design capability.
2. **Sound Quality** — high-quality sound as the normal experience, not an optional rescue mode.
3. **Visibility** — meaningful real-time visualization of the sound-generation process.
4. **Workflow** — short path from imported/live source to a useful musical result.
5. **Playability** — reliable hands-on control, MIDI integration, and live performance workflow.

These pillars are product decision criteria. They do not by themselves authorize a particular DSP algorithm, framework, architecture, or implementation.

## D1 — Positioning and pillars

**Decision: ACCEPT.**

Use the positioning statement and five pillars above as the product-level north star. Add them to PRODUCT_VISION.md during the next controlled requirements update.

All new feature proposals should be evaluated against:
- Does it increase meaningful sound-design depth?
- Does it preserve high sound quality?
- Does it make the engine's behavior easier to understand?
- Does it shorten the path from intention to sound?
- Does it improve hands-on or live playability?

A feature need not score equally on every pillar, but its trade-off should be explicit.

## D2 — Factory content in R1

**Decision: ACCEPT as an R1 product requirement.**

Factory content is part of the launch experience and proof of engine capability, not post-launch decoration. It must demonstrate more than ambient pads and drones.

Minimum content coverage for R1:
- Rhythmic and percussive use.
- Tonal and melodic use.
- Textural and ambient use.
- Sample manipulation and transformation.
- Live-input and performance use.

The exact preset count, authoring schedule, factory library size, and production resources remain to be estimated. Link this decision to the existing Q-P14 factory-content question and close that question at product-scope level; do not invent a preset count.

## Accepted product changes and requirement mapping

| Proposed requirement | Product decision | Treatment |
|---|---|---|
| GS-UI-007 — first useful sound in one action | Accept the outcome as a UX objective. A user should be able to load/drop a sample and reach an audible, controllable starting point with minimal setup. | Add to UX requirements; validate with usability testing. |
| GS-CNT-001 — factory-content coverage | Accept as R1 scope using the five content categories above. | Add to content requirements; count and resource plan remain open. |
| GS-NFR-014 — published performance figures | Accept the requirement to publish measured, reproducible performance information. | Do not publish unmeasured grain-count or polyphony claims. Benchmark protocol and target hardware are technical gates. |
| Grain visualization | Accept as a core product capability and a key differentiator. | Specify useful visual feedback for active grains and layer/voice context. |
| 30 FPS grain visualization | Do not accept as a guaranteed requirement yet. | Treat as a candidate performance target pending measurement on defined target hardware and worst-case scenes. |
| Every grain visibly rendered | Refine: the visualization must faithfully communicate active grain behavior, but must not require a one-to-one GPU/UI object for every grain under every load. | Permit aggregation/LOD under load, provided the visual meaning remains accurate and useful. |
| Controller pickup / soft takeover | Accept. Parameter changes from absolute controls must not jump on preset/layer changes. | Specify pickup behavior and clear visual feedback. |
| Endless encoders | Accept as a supported controller class. | Exact MIDI/relative-encoder protocols and compatibility matrix remain technical/product-compatibility work. |
| On-screen hardware position marker | Accept. Show the physical control's relation to the current software value where the controller protocol provides sufficient information. | Avoid promising physical-position indication for devices that do not report absolute position. |
| High-quality interpolation default | Accept the product principle: quality-first default. | Sampler and Granular engine mode details, CPU cost, and mode switching remain technical validation. |
| MPE | Preserve in R1 as already planned. | No change to existing MPE scope without a separate decision. |
| Broad assignability | Accept the user-facing principle that meaningful performance parameters should be assignable. | Must define the eligible parameter classes and exceptions; do not interpret as literally every internal/structural/action parameter being assignable. |
| Performance View | Promote to a high-priority R1 UX workspace candidate. | Design as a workspace over the same engine/state, not a separate sound engine or disconnected product mode. |

## Grain visualization — product contract

The visualization is an instrument surface, not merely decoration.

It should:
- Communicate where grains are sourced from and how they are distributed.
- Make grain size, position, pitch, and spatial behavior understandable.
- Show meaningful activity by layer and voice.
- Remain legible at low and high density.
- Degrade gracefully under load without misleading the user about engine behavior.
- Never compromise audio continuity to preserve visual detail.

The exact rendering architecture, frame-rate target, grain-object budget, and synchronization mechanism are not product decisions and remain gated for engineering.

## Controller behavior — product contract

- Switching presets or layers must not cause unintended parameter jumps when a physical control is moved.
- Absolute controls should use pickup/soft-takeover behavior where needed.
- Endless encoders should be supported through appropriate relative modes.
- The UI should communicate pickup state and current parameter value.
- Hardware-position visualization is conditional on controller data; never imply that an unsupported controller reports its physical knob position.
- MIDI Learn and assignment eligibility must be explicit. Structural operations, asset actions, and commands should not be treated as ordinary continuous modulation targets.

## Performance View — priority recommendation

Promote Performance View into the high-priority R1 UX plan. It should:
- Expose the small set of controls needed during live performance.
- Keep the grain visualization prominent and useful.
- Support layer selection and clear active-layer feedback.
- Preserve access to the same underlying patch, modulation, and engine state.
- Avoid creating a parallel state model or a separate implementation path.

The final layout, control set, and screen-size behavior remain Phase 4 UX specification work.

## Acceptance criteria — disposition

The seven proposed acceptance tests should be retained as a validation backlog, but they must be classified correctly:

- User-observable product outcomes can become acceptance tests.
- Numerical performance targets require defined hardware, test scenes, measurement methodology, and repeatability.
- Market-derived hypotheses must not be stated as facts until tested.

In particular, “4 out of 5 new users produce a musical sound within 10 seconds after dropping in a sample” is a useful usability hypothesis. It requires a defined participant profile, task wording, definition of “musical sound,” and test protocol before becoming a release gate.

## Competitive positioning — qualification

The claim that no competitor combines GR-MEGA-level depth with Tempera-like workflow is a **positioning hypothesis**, not a verified market fact. Keep it as an internal strategic hypothesis until the competitor matrix and evidence support it. External marketing must not state an absolute “first/only” claim without substantiation.

The durable differentiation to pursue is:
- Depth without workflow friction.
- High-quality sound without requiring expert setup.
- Visual feedback that explains the engine.
- Performance control that feels immediate and reliable.

## Technical and measurement gates — explicitly not approved here

The following remain outside this product decision:
- 30 FPS as a hard minimum under full load.
- A specific maximum grain count, voice count, or polyphony claim.
- CPU, memory, latency, and GPU budgets.
- Specific interpolation algorithms, filter lengths, or DSP architecture.
- Exact MIDI relative-encoder protocol support matrix.
- Exact MPE implementation details and host certification.
- Any framework, public API, SDK, or implementation choice.

These require technical proposals, benchmarks, and separate approval under the project’s existing engineering gates.

## Required documentation follow-through

After the source CR-001 file is available for line-by-line reconciliation:
1. Update PRODUCT_VISION.md with the positioning and pillars.
2. Update GRANULAR_SYNTH_REQUIREMENTS.md with accepted product outcomes and traceability.
3. Add factory-content scope and resolve Q-P14 at product level.
4. Update Phase 4 UX specifications for grain visualization, controller pickup, endless encoders, and Performance View.
5. Add the acceptance tests as testable proposals with measurement prerequisites.
6. Preserve all technical gates as open; do not implement, benchmark, merge, or release based on this document alone.

**Change boundary:** This review records product-level decisions only. It does not authorize code, DSP implementation, technical architecture, test execution, benchmark claims, PR merge, or release.
