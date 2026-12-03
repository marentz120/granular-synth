# Phase 3 — CR-001 Requirement Delta to Architecture and Validation Crosswalk

**Audit date:** 2026-12-03  
**Status:** documentary impact analysis; no requirement adoption, implementation, benchmark or gate closure  
**PR identities:** PR #6 head observed as `eb758fbeba21d01f65af902dac7ea9cc75bed556`; PR #13 head observed as `f118b6e2447643a59f8dc686d9adf1fb6cc764e4`. Both were open, Draft and unmerged at inspection.

## 1. Authority and boundary

PR #13 proposes a CR-001 requirements/decision update on top of `docs/market-research-product-review`. Its patch adds DEC-057…DEC-060 and changes the requirement inventory from 168 (124 R1) to 172 (128 R1). This audit reads the PR patch and exact-head requirements/decision sources; it does not treat the proposal as merged into PR #6's Phase 3 baseline. The current Phase 3 interface-contract document still declares the 168-row requirements baseline and 124/124 domain mapping. Those figures must not be relabelled as coverage of the 172-row proposal.

PR #13 requirement patch also contains an internal historical-text residue: the §6.3 Phase 2 reconciliation paragraph still describes the original 168-row/124-R1 baseline, while the updated §6.1/§6.2 totals reconcile to 172/128. Treat the current table as the proposed inventory and retain the historical paragraph as provenance only until PR #13 corrects or explicitly labels it.

## 2. Requirement-to-architecture impact

| New/changed product requirement | Phase 3 boundary affected | Required architecture/traceability follow-up | What is not established |
|---|---|---|---|
| GS-CNT-001 / DEC-058 — five tagged R1 factory-content categories | Asset metadata, preset/library validation, content provenance | Add category tags to the content manifest contract; define a deterministic coverage audit and link each shipped preset to supported Granular/Sampler capabilities | Preset count, authoring owner, schedule, sample rights and licensing; no Slice implication |
| GS-UI-001 / DEC-059 — truthful grain position/duration relative to source with layer/voice context; detail may aggregate under load | Audio-to-UI observation boundary (IF-04), snapshot versioning and UI-side aggregation | Specify bounded snapshot fields, generation/version coherence, source-coordinate semantics and stale-snapshot handling; add acceptance mapping for truthfulness/legibility and audio-continuity protection | No fixed 30 FPS guarantee, one-object-per-grain architecture, renderer choice or measured worst-case capacity |
| GS-UI-008 / DEC-059 — Fast First Sound | Sample-drop/loader-to-layer structural command boundary (IF-03/IF-05) | Define the supported-sample eligibility result, default starting-state contract, asynchronous load progress/failure and safe publication point; verify audible result without blocking audio | No menu/UI layout, time threshold or automatic DSP defaults are approved by the decision itself |
| GS-UI-009 / DEC-059 — Performance View over same patch, engine and state | UI presentation/state ownership and persistence separation | Model Performance View as a presentation/workspace over the same canonical patch/runtime state; explicitly prohibit duplicated engine state or view-switch side effects | No detached-window behavior, host-specific presentation or rendering architecture |
| GS-MID-003 / DEC-060 — per-mapping Absolute, Pickup/Soft-Takeover, supported Relative | MIDI mapping contract, parameter registry (IF-02), mapping state transition | Extend mapping schema with mode and protocol capability; define pickup crossing/reset on preset/layer changes and relative-encoder decoder eligibility; preserve no-jump invariant | Exact relative encodings, parameter exposure/IDs (Q-T12), controller compatibility; no R1 hardware MIDI feedback (DEC-021 remains) |
| GS-GRN-020 — quality-first default interpolation wording | Granular engine configuration/default selection | Keep default mode unresolved behind Q-T14 until supported reference configuration, candidate modes and performance/quality evidence are defined | No algorithm or exact mode selected; no benchmark executed or authorized here |
| GS-NFR-014 — reproducible performance information | Test strategy, release evidence manifest, Q-T07/Q-P10 | Define report schema: hardware/OS, sample rate, buffer, workload/patch, method, observed results and limitations; require comparable workloads for comparisons | No performance claim, threshold, benchmark result or reference machine established |

## 3. Existing contract alignment

- **IF-02 Parameter Registry:** DEC-060 cannot be fully traced until Q-T12 defines eligible/exposed parameters and stable host IDs. Mapping mode belongs to mapping metadata, not a reason to renumber parameter IDs.
- **IF-03 Structural Command:** Fast First Sound must prepare sample/layer state off the audio thread and publish only a fully prepared payload at the declared safe point. The user-visible workflow cannot justify allocation, decoding, file I/O or destruction in the callback.
- **IF-04 Audio-to-UI Observation:** DEC-059 strengthens the semantic payload requirement. A snapshot must identify source-relative grain position/duration and sufficient layer/voice context; UI aggregation must not mutate or stall audio state.
- **IF-05 Loader/Sample Store:** GS-CNT-001 and GS-UI-008 depend on sample identity, format, channel layout, rate/frame metadata and immutable published assets. Content tagging is metadata; it must not imply that sample rights or provenance are solved.
- **RenderCapacity / ProcessBlockView (PR #18):** local frame-envelope and generation validation do not establish snapshot coherence, global admission, sample residency, callback drain or safe reclamation. Do not promote PR #18's local predicates into proof of these new cross-domain obligations.

## 4. Validation crosswalk — proposed only

| Validation item | Requirement(s) | Prerequisite | Execution status |
|---|---|---|---|
| Content manifest category audit | GS-CNT-001 | Canonical preset manifest and category tagging | Not executed |
| Grain snapshot semantic/coherence tests | GS-UI-001 | IF-04 schema, source-coordinate definition, worst-case scene | Not executed |
| Fast First Sound workflow test | GS-UI-008 | Supported-file matrix, load failure semantics, audible-result rubric | Not executed |
| Shared-state view-switch test | GS-UI-009 | Canonical patch/state ownership and workspace transition rules | Not executed |
| Mapping mode transition tests | GS-MID-003 | Q-T12, supported relative encodings, pickup crossing/reset rules | Not executed |
| Interpolation quality/performance evaluation | GS-GRN-020 | Q-T14, Q-P10, reproducible workload and explicit benchmark authorization | Not executed |
| Reproducible performance report | GS-NFR-014 | Q-P10/Q-T07 and approved measurement protocol | Not executed |

No benchmark, hardware test or user study was run in this audit.

## 5. Decision and scope consistency

- DEC-043 remains the active sequencing authority: macOS Standalone first. AU/VST3 product scope under DEC-004/026 is not removed, but AU/VST3 SDK/host research remains deferred.
- DEC-021 remains in force: no R1 MIDI feedback to hardware. DEC-060's local pickup indicator does not imply device feedback.
- DEC-058 explicitly excludes Granular Slice implication; R1 category coverage must use supported Granular/Sampler workflows.
- DEC-059 permits truthful visual aggregation under load; it does not create a fixed frame-rate guarantee.
- DEC-057 is positioning guidance, not measured sound-quality or market-superiority evidence.
- PR #18's RenderCapacity/ProcessBlockView work remains a local core contract only; this crosswalk does not claim global resource coordination or retirement proof.

## 6. Next work

1. Keep PR #13's 172/128 inventory separate until its dependency chain and source authority are accepted through the project governance process.
2. If adopted, regenerate the requirement-to-interface/API/validation matrix from the 172-row source; do not patch the old 124-row totals manually.
3. Resolve Q-T12 before freezing mapping schema and Q-T14 before selecting the interpolation default.
4. Define IF-04 snapshot semantics and IF-03/IF-05 loader publication obligations before implementation.
5. Keep all AU/VST3-specific work deferred under DEC-043.

**No owner decision was inferred, no implementation was authorized, and no readiness gate is closed by this document.**
