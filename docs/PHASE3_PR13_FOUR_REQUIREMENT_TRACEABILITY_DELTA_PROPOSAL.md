# Phase 3 — PR #13 Four-Requirement Traceability Delta Proposal

**Date:** 2026-12-04  
**Status:** Proposal only; not adopted into the canonical Phase 3 requirements baseline.  
**Source authority:** PR #13 head `f118b6e2447643a59f8dc686d9adf1fb6cc764e4`.  
**Source blobs:** requirements `16b20d678831690f4e7d43221250ff6699c005b6`; decisions `9da8dca45df604e93d24d418160da722d7c15a1d`.  
**Scope:** downstream acceptance, ownership/interface, validation and API-symbol delta for the four new R1 IDs. No implementation, test execution, benchmark, or scope adoption.

## 1. Baseline and evidence boundary

The complete requirements file at the pinned PR #13 head was independently parsed in the companion source-lineage audit: 172 rows, 172 unique IDs, zero duplicates; 128 R1, 27 L2, 9 L3 and 8 OPT. Area totals reconcile to 172.

The following downstream files were fetched at that same PR #13 head:

| Artifact | Blob SHA | Four new IDs found |
|---|---|---|
| `R1_ACCEPTANCE_CRITERIA.md` | `45671ffec3fc8c6fb1511b63af0766a0cb4925ab` | 0/4 |
| `R1_REQUIREMENTS_MAPPING.md` | `113195e7db5f96b460df2f7c7d02bf982449864a` | 0/4 |
| `PHASE3_ARCHITECTURE_TRACEABILITY.md` | `defde2683995c7643adc0a455028a822ee8df5c4` | 0/4 |
| `PHASE3_API_SYMBOL_TRACEABILITY.md` | `60708ae27c975f2392d1efea9ac71695c3529e38` | 0/4 |
| `TESTING_STRATEGY.md` | `d30aef38c7c02819d380f434a4d3e3aceb277734` | GS-CNT-001 only |

This is a documentation coverage gap in the PR #13 proposal snapshot. It is not evidence of failed implementation or tests. The existing API-symbol matrix is explicitly a candidate design traceability artifact, not an implementation inventory or approved ABI.

## 2. Proposed requirement-level closure

### GS-CNT-001 — tagged factory-content coverage

**Proposed product acceptance:** For each required content category (pads/textures; rhythmic/tempo-synced granular; tonal/playable; sample manipulation/transformation using R1 Granular/Sampler workflows; live-input/performance), the release content manifest identifies at least one usable, loadable, correctly tagged representative item. Each item resolves all required assets, opens in its declared R1 engine/workflow, and has documented provenance/rights. A failed or missing asset is reported rather than silently substituted.

**Owner/module candidate:** Factory-content curation and release-content validation, with preset/library and sample-asset ownership. This is a release-content responsibility, not an audio callback subsystem.

**Interface mapping:** No existing Phase 3 IF contract is justified by the current traceability artifacts. Record an explicit content-manifest/release-validation boundary only if the interface-contract owner confirms it is an actual cross-module contract; do not assign an invented IF number.

**Validation family:** Manifest schema/uniqueness/tag checks; asset existence/hash/rights metadata checks; loadability smoke checks for each declared workflow; manual content usability review. These are planned validation activities, not executed tests.

**API-symbol disposition:** No runtime API symbol is required solely to prove the content-category obligation. Do not invent a factory-content API. If runtime browsing/manifest loading is later specified, add symbols only from an approved interface design.

### GS-UI-008 — Fast-first-sound workflow

**Proposed product acceptance:**
1. Dropping a supported sample on an empty layer selects that layer and initiates the documented load path without requiring a menu visit.
2. On successful load, the layer reaches an audible, controllable R1 starting state using only already-approved Granular/Sampler behavior; no Slice workflow is implied.
3. The user can identify load-in-progress, success, unsupported format and failure states.
4. Failure leaves the prior valid state intact (or the empty layer recoverable), with an actionable explanation; no partially published sample becomes audible.
5. UI interaction does not perform file I/O, decode, allocation-heavy preparation or blocking work on the audio callback.

**Owner/module candidate:** UI interaction/drop target; sample-import/decode and layer-state orchestration; audio publication boundary.

**Interface mapping:** Candidate interaction spans UI → sample-import request → prepared immutable sample publication → layer state/snapshot. Exact IF number and transaction owner remain to be reconciled against the canonical Interface Contracts document; none is asserted here.

**Validation family:** UI workflow test; supported/unsupported/corrupt file cases; successful-load audible-state integration check; failed-load rollback/recovery; real-time-thread safety inspection. No performance threshold is inferred.

**API-symbol disposition:** Existing candidate symbols such as `IWaveformViewModel::snapshot` and `IUiSnapshotSource::tryReadLatest` concern display/snapshot reads and do not by themselves define drag/drop, import, decode or publication. No new method name is proposed until the import/publication contract is pinned.

### GS-UI-009 — Performance View

**Proposed product acceptance:**
1. Performance View exposes the essential live-performance controls and prominent grain visualization.
2. Switching views does not change the active patch, engine, layer state, parameter values, transport or performance state.
3. Changes made in either workspace are reflected consistently in the other because both observe the same underlying state.
4. Grain visualization remains truthful and legible at low and high density; under load it may aggregate visual detail without changing audio behavior or implying a fixed 30 FPS guarantee.
5. View changes and visualization reads do not block or mutate the audio callback.

**Owner/module candidate:** UI workspace/view composition; shared patch/layer state; read-only UI snapshot and grain-visualization projection.

**Interface mapping:** Candidate boundary is shared state → immutable/read-only UI snapshot → workspace presentation. The existing UI architecture row maps UI to `ui/`, `host/`, `state/`; the exact IF contract must be verified before assigning an IF identifier.

**Validation family:** Workspace state-equivalence test; view-switch non-mutation test; cross-view parameter consistency; low/high-density visualization correctness; stale-snapshot and UI responsiveness tests. No frame-rate threshold is added.

**API-symbol disposition:** Existing `IUiSnapshotSource::tryReadLatest` is a plausible read-side candidate only. No dedicated Performance View API or grain-visualization symbol is justified by the current source snapshot. Do not add one without a concrete ownership/contract need.

### GS-NFR-014 — reproducible performance information

**Proposed product acceptance:** Every release publishes a versioned report containing the exact product/build revision, hardware and OS, audio device/driver where applicable, sample rate, buffer size, workload definition (engine, layers, voices/grains, sample and FX configuration), warm-up and run procedure, measurement method, repetitions/statistical summary, observed CPU/memory/latency/dropout results and explicit limits. Any comparison with GR-MEGA states the matched workload and method; incomparable dimensions are marked non-comparable. No grain-count/polyphony claim appears unless supported by measured results from the stated configuration.

**Owner/module candidate:** Release engineering/performance validation, with runtime metrics providers as evidence sources. This is primarily a release-evidence and reporting obligation, not a new DSP API requirement.

**Interface mapping:** No existing IF contract is established as the owner of publication/reporting. Link to the performance-measurement and release-evidence process; create an interface only if a concrete metrics producer/consumer boundary is specified.

**Validation family:** Report-schema completeness; build/configuration provenance check; reproducibility review; workload comparability audit; claim-to-measurement cross-check. Actual measurement remains gated by Q-T07 and explicit benchmark authorization.

**API-symbol disposition:** No runtime API symbol is required for publishing a release report. Runtime metric collection symbols must not be invented or treated as approved from this requirement alone.

## 3. Cross-document delta checklist

| Artifact | Required proposal change | Closure condition |
|---|---|---|
| R1 Acceptance Criteria | Add one or more AC rows for each of the four IDs | Each pass condition is observable and traced to its requirement |
| R1 Requirements Mapping | Add primary owner/module, dependencies and validation family | No blank owner/validation field; proposal status explicit |
| Architecture Traceability | Add only justified module and data-flow ownership | No fabricated IF; unresolved boundary explicitly marked |
| API Symbol Traceability | Add existing justified symbols or explicit “no runtime symbol required / pending contract” | No speculative public ABI or invented symbol |
| Testing Strategy | Expand content coverage and add UI workflow, workspace-state and release-report validation | Planned vs executed tests clearly distinguished |
| Decisions / authority | Preserve proposal lineage | DEC-057…060 remain PR #13 proposal decisions until canonical adoption |

## 4. Product-decision consistency

This proposal is bounded by the PR #13 decision snapshot:
- DEC-058 factory-content categories do not imply Granular Slice in R1.
- DEC-059 permits truthful visualization aggregation under load; it does not require one UI object per grain or a fixed 30 FPS guarantee.
- DEC-060 adds Relative mode only for supported endless-encoder protocols and preserves DEC-021's no-R1-hardware-feedback boundary.
- DEC-043 remains the Phase 3 execution-order authority: Standalone first. AU/VST3 remain approved R1 formats under DEC-004/026, but host engineering remains deferred.

No decision status is changed here. PR #13 remains a proposal dependent on PR #12; this document does not adopt its requirements or decisions into the Phase 3 canonical baseline.

## 5. Closure and prohibited claims

The four-ID delta is not closed until the relevant downstream artifacts are updated at one coherent source revision and re-read. This document alone does not change the historical Phase 3 baseline (168 rows / 124 R1 links), does not establish 128/128 acceptance coverage, and closes no documentary readiness gate.

No source code, DSP, Plugin Shell, AU/VST3 host implementation, benchmark, hardware test or Phase 5 execution is authorized or performed by this proposal.
