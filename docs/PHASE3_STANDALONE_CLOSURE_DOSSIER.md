# Phase 3 Standalone Closure Dossier

**Version:** 0.3 — Standalone gate dependency and owner-decision sequencing (2026-11-30)  
**Status:** Review-ready dossier; not a technical approval, implementation authorization or test report.  
**Execution boundary:** DEC-043 — macOS Standalone only. AU/VST3 engineering and host research remain deferred until the owner-approved Standalone readiness gate. DEC-004/DEC-026 product format scope remains approved and unchanged.

## 1. Closure statement

The documentation-level R1 requirement-to-acceptance traceability gap is closed: all 124 R1 requirement IDs have an explicit acceptance/release-gate link (121 direct AC-table rows and three release-gate-only NFRs). The 71 previously unlinked requirements now have direct product-level criteria in R1_ACCEPTANCE_CRITERIA.md §9.

This does **not** close Phase 3 engineering readiness. The remaining blockers are concrete and finite: technical decisions that require owner/legal approval or reference-machine evidence, the complete parameter descriptor manifest, and the absence of implementation and verification artifacts. This dossier identifies the exact decision and evidence needed for each.

## 2. Technical decision register — Standalone disposition

| ID | Working recommendation | What can be decided from current evidence | What still blocks closure |
|---|---|---|---|
| Q-T01 | C++20 + JUCE 8 is the leading Standalone shell candidate; keep the engine/domain core framework-free. Native AppKit/SwiftUI + C++ is fallback. | Decision brief and trade-offs are documented. | Owner/legal entity must confirm Q-P03 distribution intent and Q-L04 licence tier; then owner authorizes a minimal shell/device-lifecycle spike. No framework approval is implied. |
| Q-T02 | Framework-independent C++ domain/DSP core; no JUCE/AppKit types in core public headers. | Recommended boundary is explicit and consistent with IF contracts. | Confirm through architecture review and later headless build/API test. |
| Q-T03 | Universal 2 (arm64 + x86_64) remains the R1 binary target; macOS 12+ is provisional only. | Architecture target and deployment uncertainty are documented. | Owner approval of minimum OS plus clean-install/device tests on minimum supported Intel and Apple Silicon targets. |
| Q-T04 | Preserve immutable source-rate assets; compensate playback increment using sourceRate / actualRenderRate × pitch/scan; no SRC/decode on render callback. | Algorithmic contract and fixture matrix are documented. | Granular/Sampler quality, reverse/loop, rate-switch and aliasing verification on approved target. |
| Q-T05 | Resident RAM for R1 granular and regular sampler assets; defer long-file disk streaming to later scope unless R1 requirements force it. | Direction documented; six-minute stereo per-layer payload arithmetic calculated. | Measured aggregate memory budget including four layers, Freeze, recording, replacement and save staging. |
| Q-T06 | Versioned window table bank; each active grain retains an immutable window/table version snapshot. | Lifetime/transition direction documented. | Define table-generation policy and verify fast modulation, retirement and click-free behavior. |
| Q-T07 | Fixed preallocated global grain-slot pool; deterministic per-layer admission; no adaptive CPU-feedback scheduler in initial R1. | Architecture direction and overload failure model documented. | Reference-machine stress evidence must determine pool count, layer floor, max voices, valid parameter combinations and steal/reject policy. |
| Q-T08 | Single render thread for initial R1; retain a future worker-partition seam but do not activate workers without profiling. | Simpler deterministic architecture is documented. | Worst-case four-layer CPU profile and evidence that one thread meets approved performance targets. |
| Q-T09 | Allocation/lock/blocking/I/O/logging guards in debug and CI; evaluate Clang RTSan only where supported by the pinned toolchain. | Tooling direction documented. | Toolchain pin and successful instrumentation proof after implementation exists. |
| Q-T10 | Spectral latency reporting is deferred with the Spectral L3 engine; R1 Granular/Sampler add zero algorithmic latency. | R1 scope excludes Spectral; separate algorithmic vs device latency is documented. | Reopen only when Spectral L3 architecture is active. |
| Q-T11 | Phase-vocoder window/overlap is deferred with Spectral L3; Hann 4× may remain a research baseline, not an R1 decision. | R1 scope excludes Spectral. | Reopen only when Spectral L3 architecture is active. |
| Q-T12 | One immutable canonical string-ID registry; semantic IDs shared by UI/DSP/modulation/MIDI Learn/state/undo; resolve strings off render thread; structural actions are commands. | Family inventory and descriptor/state contract are documented; 15 PAR and 15 PREG fixtures are designed. | Complete one row per unique semantic parameter; reconcile unique, expanded, modulatable and MIDI-mappable counts; finish metadata/eligibility and persistence mapping; owner reviews grammar before implementation. |
| Q-T13 | 16-sample control-rate sub-block is the working candidate; audio-rate destinations interpolate between control updates. | Candidate and trade-off are recorded. | Modulation aliasing/zipper/CPU tests across fast sources and target rates. |
| Q-T14 | Granular default cubic Hermite with Linear selectable; Sampler retains required polyphase/windowed-sinc high-quality option. | Candidate is documented. | Frequency response, aliasing, transient, reverse and full-polyphony CPU comparison. |
| Q-T15 | One self-contained project container with versioned header, UTF-8 manifest, binary audio chunks and completion footer; coherent snapshot generations; embedded unsaved recordings and Freeze payloads; external library samples relink/collect. JSON remains a candidate manifest encoding only. | Persistence ownership, snapshot and commit model are documented. | Final container schema/codec/extension, migration contract, crash/power-loss durability and aggregate memory admission evidence. |
| Q-T16 | AudioToolbox random-access/Extended Audio File Services primary decoder; no fallback unless approved fixtures fail. | Platform API candidate and format caveats documented. | Verify all required WAV/AIFF/FLAC bit-depth/container variants and malformed-file cases on minimum macOS + Intel/Apple Silicon. |
| Q-T17 | Validate 44.1/48/88.2/96/176.4/192 kHz and 16–4096-frame capacities as test targets; use actual negotiated rate and prepared maximum. | Runtime capacity invariant and validation matrix documented. | Owner approves support promise; test real devices and variable block sizes. |

## 3. Product and owner gates outside technical recommendation authority

| Gate | Current status | Required closure action |
|---|---|---|
| Q-P03 / Q-L04 | OPEN — commercial/distribution intent and JUCE licence entity/cap are not settled | Owner confirms intended commercial model/legal entity; legal/licence review follows. Do not assume licence eligibility. |
| Q-P09 | OPEN — Logic, Live, Bitwig and REAPER target certification list | Keep host certification outside active Standalone work; owner confirms final list before Phase 7. |
| Q-P10 | OPEN — M1 base Apple Silicon minimum performance target and latest M-series test target recorded as candidate | Owner confirms reference hardware; publish exact RAM/CPU/OS/device configuration for measurement. |
| Q-P01 / Q-P14 | OPEN — final brand identity and factory-content ownership/licensing | Before distribution/content production; not a Standalone architecture blocker. |
| Q-L01…Q-L07 | Legal/IP questions | Legal review before public naming, distribution and content release; no technical inference can close these. |

## 4. Parameter registry completion checklist

The family-level inventory now has a 219-entry candidate manifest at `PHASE3_R1_PARAMETER_DESCRIPTOR_MANIFEST_CANDIDATE.md`: 218 parameter-descriptor candidates plus one controller/performance alias. It is not the final registry: candidate keys are not canonical IDs and composite scope/metadata remain incomplete. Granular per-layer Performance Position is proposed as an alias to the layer-owned source Position descriptor; Layer Pan remains unverified; Sampler's Position target is owner-gated. See `PHASE3_QT12_PERFORMANCE_POSITION_AND_SPATIAL_SCOPE_AUDIT.md`. To close Q-T12, reconcile and approve the manifest with:

- Canonical string ID and approved grammar, including a representation for composite layer/voice/envelope-stage scope.
- Requirement IDs and source specification.
- Scope and deterministic instance expansion (global/layer/voice/pattern/project).
- Type (continuous, boolean, enum, command exclusion).
- Unit, range/enum values, default, normalized mapping and response curve.
- Smoothing/update class and render-thread publication semantics.
- Modulatable and MIDI-mappable flags with explicit rationale.
- Persistence owner and migration/deprecation behavior.
- Acceptance fixture IDs.

Report four separate metrics: unique semantic parameter count, expanded runtime instance count, modulation destination count and MIDI-mappable count. Never use the benchmark 149 destination figure as a proxy for any of these counts. Never infer missing ranges/defaults from UI intuition.

## 5. Acceptance and verification closure

| Evidence family | Document status | Required execution evidence |
|---|---|---|
| Product acceptance links | Complete: 124/124 linked | No additional requirement-link work needed |
| Phase 5 fixtures | Design exists across lifecycle, audio, MIDI, persistence, parameter and integration domains | Implement harness and execute with deterministic seeds/oracles |
| Real-time safety | Contract and proposed instrumentation documented | Instrumented build proves no allocation, lock, I/O, logging, blocking or unbounded render work |
| DSP/audio quality | Required behavior and test families documented | Golden renders, aliasing/interpolation, click, timing and CPU measurements |
| Device/MIDI lifecycle | State machines and fixture design documented | Real hardware hotplug, permission, sleep/wake, clock and controller tests |
| Persistence/recovery | Container/snapshot proposal and failure matrix documented | Crash/power-loss/reopen/migration/relink/Freeze/recording round-trip evidence |
| Resource admission | Memory ledger and exact raw sample payload arithmetic documented | Reference-machine worst-case four-layer stress evidence and measured limits |
| Packaging | Deployment/signing/notarization requirements identified | Clean-machine signed/notarized installer proof after implementation |

## 6. Exit decision rules

Phase 3 Standalone architecture may be declared **design-complete** only when:
1. Q-T01…Q-T17 active Standalone decisions are either approved, explicitly deferred with rationale, or have a named evidence owner and closure criterion.
2. The Q-T12 manifest is complete and approved.
3. Every R1 requirement has an architecture owner, interface, acceptance link and validation family (124/124 acceptance links now exist).
4. All cross-domain interfaces have coherent ownership, timing, failure and lifecycle semantics.
5. Open risks are recorded with measurable closure evidence and no contradictory source documents remain.

Phase 3/implementation transition may be declared **authorized** only when the owner approves the implementation gate and required legal/framework/deployment decisions are resolved.

Phase 3/architecture may be declared **verified** only after the authorized implementation and test evidence exists. Documentation alone cannot satisfy this state.

## 7. Current closeout classification

- **Closed — documentation coverage:** 124/124 R1 requirements have explicit acceptance/release-gate links; 121 direct AC rows plus three separate NFR release gates; zero unlinked.
- **Closed — architecture organization:** Standalone lifecycle, device, audio-rate/decode, resource, MIDI/transport, persistence, parameter-domain and readiness gates have indexed source documents and crosswalks.
- **Open — technical design/owner evidence:** Q-T01/Q-T03/Q-T04/Q-T07/Q-T12/Q-T15/Q-T16/Q-T17 as specified above; Q-P03/Q-P09/Q-P10 and legal questions remain with owner.
- **Not started/authorized:** production implementation, build system, CI, device tests, benchmarks and Phase 5 test execution are not claimed by this workstream.
- **Deferred:** AU/VST3 engineering and host research under DEC-043; product formats remain approved under DEC-004/026.

**Recommended disposition:** use this dossier as the final review packet for the Standalone architecture gate. It closes documentation ambiguity and makes every remaining blocker actionable. It does not manufacture owner approvals or measurement results.

## 8. Admission concurrency-envelope disposition

The Standalone admission concurrency envelope is now documented in [PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md](https://github.com/marentz120/granular-synth/blob/phase3/architecture-completion-audit/docs/PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md) and cross-linked to the Resource Coordinator, bounded-retirement proof, Threading/Ownership, Memory Admission, State I/O, device/MIDI/audio audits, readiness gate, interface contracts, traceability and Phase 5 backlog.

This closes a documentation gap between symbolic maxima and required workflow overlap. It does not close any numeric maximum: A_d/U_d, callback/producer counts, reader/worker/lease multiplicities and concrete record capacities remain OPEN. Four layers, four global-Freeze participants and five recording targets are product cardinalities, not concurrency caps. The 7/66 documentary readiness snapshot and 124/124 requirement links are unchanged. AC-AUD-028 and multiple-open-document policy remain owner gates. No benchmark, hardware test, implementation or Phase 5 execution was performed.

## 9. Reservation-to-ledger ownership-transfer disposition

The cross-lifecycle accounting and handoff contract is documented in [PHASE3_RESERVATION_TO_LEDGER_RECONCILIATION_AND_OWNERSHIP_TRANSFER_PROOF.md](https://github.com/marentz120/granular-synth/blob/phase3/architecture-completion-audit/docs/PHASE3_RESERVATION_TO_LEDGER_RECONCILIATION_AND_OWNERSHIP_TRANSFER_PROOF.md).

This improves documentary closure for permit conversion, allocation lifecycle, independent reader/worker/callback obligations and persistent-owner transfer. It does not close Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17, approve a numeric capacity or implementation, resolve AC-AUD-028/multiple-open-document policy, or change the Standalone-only active scope under DEC-043. AU/VST3 engineering remains deferred; no benchmark or Phase 5 execution is authorized.

## 10. Per-domain ownership-transfer disposition

The [Per-Domain Ownership Transfer and Persistent Resource Lifecycle Matrix](https://github.com/marentz120/granular-synth/blob/phase3/architecture-completion-audit/docs/PHASE3_PER_DOMAIN_OWNERSHIP_TRANSFER_AND_PERSISTENT_RESOURCE_LIFECYCLE_MATRIX.md) now connects the cross-lifecycle ledger proof to the Standalone sample, recording, Freeze, Save/Restore, device/render, MIDI, library-asset and shutdown owners.

This closes the documentation gap between the generic TransferID/ledger protocol and each domain's actual commit boundary and independent release evidence. It does not close Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17, choose a numeric maximum, resolve AC-AUD-028 or multiple-open-document policy, prove process-exit safety, or authorize implementation. DEC-043 continues to defer AU/VST3 engineering and host research. The 16 RES-DOMOWN fixtures are planned only; no benchmark or Phase 5 execution is authorized.


## 11. Claim evidence artifact manifest and closure checklist — 2026-11-30

The [Claim Evidence Artifact Manifest and Closure Checklist](https://github.com/marentz120/granular-synth/blob/phase3/architecture-completion-audit/docs/PHASE3_CLAIM_EVIDENCE_ARTIFACT_MANIFEST_AND_CLOSURE_CHECKLIST.md) is the artifact-level index for SG-00…SG-11 and active Standalone Q-T decisions. It distinguishes existing specifications from missing owner/legal receipts, exact platform evidence, finite enforced maxima, authorized measurements and later implementation/test artifacts.

EVID labels are documentary tracking references only. No fixture, Acceptance Criteria or readiness ID is added. Q-T01/Q-T03/Q-T07/Q-T12/Q-T15/Q-T16/Q-T17, AC-AUD-028 and multiple-open-document policy remain open as applicable. Q-T10/Q-T11 and AU/VST3 host work remain deferred. No framework selection, spike, benchmark, process-memory measurement, hardware test, Phase 5 execution or implementation is authorized.

No SG criterion is closed. Readiness remains 7/66 and R1 traceability 124/124.


## 12. Evidence source authority and revision crosswalk — 2026-11-30

The [Evidence Artifact Source, Authority & Revision Crosswalk](https://github.com/marentz120/granular-synth/blob/phase3/architecture-completion-audit/docs/PHASE3_EVIDENCE_ARTIFACT_SOURCE_AUTHORITY_AND_REVISION_CROSSWALK.md) is the current PR-head source map for the 30 EVID labels in the Claim Evidence Artifact Manifest.

It distinguishes approved product decisions from proposed architecture, mutable Apple API pages, future enforced-configuration evidence, separately authorized measurements and explicit owner/legal receipts. It also reconciles the manifest's historical creation-time source hashes against the current branch blob SHAs without rewriting that historical record.

This update creates no approval, test result, fixture, Acceptance Criteria or readiness criterion. Q-T01/Q-T03/Q-T04/Q-T05/Q-T06/Q-T07/Q-T08/Q-T09/Q-T12/Q-T13/Q-T14/Q-T15/Q-T16/Q-T17, AC-AUD-028, multiple-open-document policy and applicable legal/owner gates remain open or deferred as recorded. Readiness remains 7/66 and R1 traceability 124/124.


## 13. Source authority conflict and supersession closeout — 2026-11-30

The [Source Authority Conflict & Supersession Audit](https://github.com/marentz120/granular-synth/blob/phase3/architecture-completion-audit/docs/PHASE3_SOURCE_AUTHORITY_CONFLICT_AND_SUPERSESSION_AUDIT.md) reconciles older proposal language with the approved DEC hierarchy and DEC-043 work order.

- DEC-008/009/010 are historical superseded proposals; DEC-017/018/019/020 govern the approved R1 product scope.
- DEC-004/026 keep AU/VST3 in the R1 product target, while DEC-043 defers host-specific engineering/research until the Standalone readiness gate is owner-approved.
- Q-T01/Q-T03 remain open; JUCE and macOS 12+ are candidates only. Q-T12 remains owner-review gated; numeric host IDs and host exposure are deferred.
- DEC-042 product semantics are approved; AC-AUD-028 mixed-result global Freeze preparation remains an explicit owner decision.
- DEC-025/042 payload semantics are approved; Q-T15 exact Standalone container/codec/migration/durability remains open.
- Host-specific AU/VST3 evidence protocols are retained as future reference, not active Standalone work.

No technical decision, owner policy, test result or readiness criterion is created or closed. Readiness remains 7/66 and R1 traceability remains 124/124.


## 14. Standalone gate dependency and owner-decision sequencing — 2026-11-30

The [Standalone Gate Dependency & Owner-Decision Sequencing Matrix](https://github.com/marentz120/granular-synth/blob/phase3/architecture-completion-audit/docs/PHASE3_STANDALONE_GATE_DEPENDENCY_AND_OWNER_DECISION_SEQUENCING_MATRIX.md) is the current ordering crosswalk for the Q-T and SG closure work.

It separates:
- hard predecessors that must exist before a dependent gate can close;
- evidence prerequisites that allow design to continue but block verification;
- owner/legal decisions that cannot be inferred from technical documents;
- separate authorization for spikes, measurements, hardware runs and Phase 5 execution; and
- deferred work under DEC-043 or outside R1.

The critical dependencies are Q-P03/Q-L04 before Q-T01; Q-T03 before minimum-target platform claims; Q-P10 plus separate measurement authorization before Q-T07 capacity measurements; Q-T17 before device/rate claims; Q-T05/Q-T06/Q-T15 plus AC-AUD-028 and multiple-open-document policy before finite aggregate memory closure; and Q-T12 owner review before registry implementation. Q-T02, source-backed inventory reconciliation, persistence alternatives and deterministic model proofs can proceed in parallel.

No owner decision, technical approval, measurement, implementation or test result is created by this sequencing map. Q-T01/Q-T03/Q-T04/Q-T05/Q-T06/Q-T07/Q-T09/Q-T12/Q-T13/Q-T14/Q-T15/Q-T16/Q-T17 remain open/proposed as recorded; Q-T08/Q-T10/Q-T11 remain deferred. Readiness remains 7/66 and R1 traceability remains 124/124.


## 15. Staged closure for coupled resource and persistence gates — 2026-11-30

The dependency matrix's staged-closure rule prevents circular gating:

- Q-T05 asset/residency, Q-T06 table lifetime, Q-T12 semantic inventory and Q-T15 candidate container are design baselines that can proceed in parallel.
- Their symbolic payload, table, recording/Freeze and state-I/O peak vectors feed Q-T07's symbolic global reservation model; no finite number is inferred.
- Q-T07 finite capacity evidence follows owner/target prerequisites (Q-P10, Q-T03/Q-T17, AC-AUD-028 and multiple-open-document policy) and separate measurement authorization.
- Q-T12 owner-reviewed descriptors are then reconciled into the Q-T15 schema; Q-T15's migration/persistence evidence completes the state-mapping validation.

A candidate schema is not a durable container; a symbolic vector is not a finite capacity; and an approved reference machine is not benchmark authorization. The Q-T and SG states, 7/66 readiness snapshot and 124/124 traceability remain unchanged.


---

## 16. Owner-approved execution baseline — 2026-12-15

**Owner approvals:** DEC-061, DEC-062 and DEC-063 were explicitly approved by Adam on 2026-12-15 and recorded in `docs/DECISIONS_LOG.md`.

### Approved execution sequence
1. Keep `implementation/standalone-core-foundation` as the single build foundation.
2. Port A0 safeguards into that line without duplicating the root build: warning policy, floating-point compiler constraints, no-framework include guard, CMake presets/CI coverage and test-only RtGuard instrumentation.
3. Validate the resulting foundation in macOS 15 Debug and Release. A queued workflow is not a pass; inspect both jobs and all CTest results.
4. Freeze creation of additional Phase 3 analysis documents. Consolidate the authoritative architecture and closure status in this dossier and `DSP_ARCHITECTURE.md`; retain source artifacts through the source archive index.
5. PR #6 and implementation PRs #14–#18 were closed as superseded after preserving their source branches. The consolidated documentation package is PR #20; the synchronized implementation stack is PR #25. Governance PR #19 is merged.

### Implementation evidence boundary
The Milestone A code stack contains C++20 domain/process boundary primitives and build/test safeguards. It does not contain a production audio callback, DSP engine, grain scheduler, sampler runtime, real-time queue, device integration or UI. RtGuard instruments only global C++ `new`/`delete` in the test executable and is not a real-time-safety proof.

### Current gate interpretation
The 124/124 R1 requirement-to-acceptance links are documentary traceability. The historical 7/66 readiness checklist count is not a verified product-completion percentage. SG-00…SG-11 remain individually open until their own owner, implementation and evidence predicates are met. No Phase 3 gate is closed by the build foundation or this dossier update.
