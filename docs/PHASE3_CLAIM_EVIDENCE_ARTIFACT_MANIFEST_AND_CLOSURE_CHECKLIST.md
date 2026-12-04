# Phase 3 — Claim Evidence Artifact Manifest and Closure Checklist

**Version:** 0.1 — Standalone evidence-artifact manifest (2026-11-30)  
**Status:** Documentary evidence plan only; not an approval, platform guarantee, measurement, implementation report, test result or readiness closure.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 remain approved product formats under DEC-004/026; host-specific engineering and research remain deferred.  
**Baseline source commit:** a6cfb05ab1c9678775cec602d2af53768b3e6050

## 1. Purpose and non-substitution rule

The existing architecture identifies claims, domain owners, evidence authorities, planned oracles and exact release predicates. This manifest turns those requirements into an artifact-level closeout index: what record must exist, who may attest it, what it must contain and what closes the claim.

EVID identifiers are documentary tracking labels only. They are not R1 requirements, Acceptance Criteria, Phase 5 fixture IDs, runtime identifiers or new readiness criteria. Existing RES-* fixtures and approved decisions are unchanged.

A recommendation is not an approval; an API name is not a platform guarantee; product cardinality is not a concurrency maximum; a symbolic bound is not enforced capacity; and a planned oracle is not a test result.

## 2. Evidence authority and state taxonomy

| Class | Authority | Establishes | Does not substitute for |
|---|---|---|---|
| P | Approved product requirement/decision | Product behavior and scope | API guarantees, finite maxima or measurements |
| A | Versioned public platform/API contract | Documented behavior for the exact API/OS/SDK | Undocumented callback drain or product policy |
| C | Enforced bounded configuration/implementation | Finite maximum and pre-boundary rejection | Typical-use estimates or symbolic proposals |
| M | Separately authorized measurement | Observed CPU, memory, timing, quality or hardware behavior | Universal guarantees beyond the measured setup |
| O | Explicit owner/legal receipt | Product policy, support promise, framework or owner-gated choice | Legal advice or independent platform evidence |

The callback audit's E-A/E-B/E-C/E-0 sufficiency labels are orthogonal to P/A/C/M/O. An E-B stop/unregister contract is not an E-A in-flight drain.

Current artifact states:
- **SPEC-ONLY:** design/test plan exists; no implementation or external proof.
- **OWNER-OPEN / LEGAL-OPEN:** explicit owner or legal receipt missing.
- **PLATFORM-OPEN:** exact API/OS/SDK semantics or target evidence missing.
- **ENFORCEMENT-OPEN:** finite bound and pre-boundary enforcement not demonstrated.
- **MEASUREMENT-NOT-AUTHORIZED:** measurement is required but this PR does not authorize it.
- **IMPLEMENTATION-TEST-NOT-AUTHORIZED:** build or executed test is outside this PR's authorization.
- **DEFERRED:** deliberately outside the active Standalone work order.
- **DOCUMENTARY-COMPLETE / EXECUTION-OPEN:** documentary mapping complete; implementation/verification remains open.

These are evidence dispositions, not pass/fail results.

## 3. Active technical decision artifacts

| Artifact ID | Gate | Required artifact and closure predicate | Authority | Current disposition |
|---|---|---|---|---|
| EVID-QT01-LICENSING | Q-T01 / Q-P03 / Q-L04 | Owner-confirmed commercial intent/legal entity; reviewed JUCE EULA tier; if selected, pinned framework and separately authorized minimal shell/device-lifecycle spike | O + legal + A/C | OWNER-OPEN; no framework selected or spike authorized |
| EVID-QT02-CORE-BOUNDARY | Q-T02 / SG-10 | Architecture review; public-header dependency audit proving framework types do not leak into core; later headless build/API evidence | O + C | SPEC-ONLY |
| EVID-QT03-TARGET | Q-T03 / SG-01…04 | Owner-approved minimum macOS/architecture promise; pinned Xcode/SDK/toolchain; Universal 2 build identity; clean-install/device matrix on minimum Intel and Apple Silicon targets | O + A + C + M | OWNER-OPEN / PLATFORM-OPEN; macOS 12+ remains provisional |
| EVID-QT04-RATE-QUALITY | Q-T04 / SG-03 | Immutable source-rate and actual negotiated render-rate evidence; rate-compensation oracle; reverse/loop/pitch/scan/aliasing results on approved target | P + C + M | SPEC-ONLY; target/quality evidence missing |
| EVID-QT05-AGGREGATE-MEMORY | Q-T05 / SG-05/07 | Aggregate peak model for four layers, Freeze, recording, replacement, old+candidate generations, save staging and decoder workspace; later exact process-memory evidence | P + C + M | SPEC-ONLY; measurement not authorized; opaque workspace is not zero |
| EVID-QT06-WINDOW-LIFETIME | Q-T06 / SG-05 | Approved window-table generation policy, per-grain immutable version retention, retirement/reuse proof and fast-modulation/click-free validation | P/O + C + M | SPEC-ONLY |
| EVID-QT07-RESOURCE-CAPACITY | Q-T07 / SG-05/10 | Finite enforced voice/grain/pool, layer-floor, reader/worker/callback/producer and record maxima; valid parameter combinations; overload/fairness policy; authorized reference-machine CPU/RAM evidence | C + M + O as applicable | ENFORCEMENT-OPEN; MEASUREMENT-NOT-AUTHORIZED |
| EVID-QT08-RENDER-CPU | Q-T08 / SG-05 | Evidence that the approved single-render-thread model meets the approved worst-case four-layer target; worker seam remains inactive absent separate approval | C + M + O | MEASUREMENT-NOT-AUTHORIZED |
| EVID-QT09-RT-TOOLCHAIN | Q-T09 / SG-11 | Pinned compiler/toolchain and supported instrumentation; debug/CI guards for allocation, blocking, locks, I/O and logging; actual instrumented-build report | A + C | IMPLEMENTATION-TEST-NOT-AUTHORIZED |
| EVID-QT10-SPECTRAL-DEFER | Q-T10 | Explicit deferral of Spectral latency reporting with Spectral L3; R1 Granular/Sampler latency scope remains unchanged | P/O if reopened | DEFERRED |
| EVID-QT11-SPECTRAL-WINDOW | Q-T11 | Explicit deferral of phase-vocoder window/overlap with Spectral L3; Hann 4× remains research-only | P/O if reopened | DEFERRED |
| EVID-QT12-PARAMETER-REGISTRY | Q-T12 / SG-08 | Final row per unique semantic parameter; canonical ID grammar, composite scope/expansion, metadata, modulation/MIDI eligibility, persistence/migration, four separate reconciled counts and owner review | P + O + C | OWNER-OPEN; candidate manifest is not final |
| EVID-QT13-MODULATION | Q-T13 / SG-10/11 | Approved control-rate/sub-block policy plus aliasing, zipper, interpolation and CPU validation across fast sources/rates | P/O + C + M | SPEC-ONLY; validation not authorized |
| EVID-QT14-INTERPOLATION | Q-T14 / SG-04/05 | Granular/Sampler interpolation comparison with frequency response, aliasing, transients, reverse/loop and full-polyphony evidence | P + C + M | SPEC-ONLY; validation not authorized |
| EVID-QT15-PERSISTENCE | Q-T15 / SG-01/07 | Owner-reviewed container/schema/codec/extension; migration matrix; coherent snapshot/commit receipts; crash/power-loss/reopen/relink/recording/Freeze evidence; staging-memory admission | O + C + A + M | SPEC-ONLY; schema/codec/durability open |
| EVID-QT16-DECODER | Q-T16 / SG-04/05 | Selected decoder/API version; WAV/AIFF/FLAC container/bit-depth and malformed-file matrix; random-access semantics; output/private-workspace bounds; minimum-target results | A + C + M | PLATFORM-OPEN; format/workspace validation missing |
| EVID-QT17-DEVICE-MATRIX | Q-T17 / SG-02/03 | Owner-approved support promise; negotiated-rate/variable-block matrix; prepared maximum enforcement; real-device, permission, sleep/wake, reconnect and callback-generation evidence | O + A + C + M | OWNER-OPEN / PLATFORM-OPEN; hardware evidence not authorized |

## 4. Readiness, owner and platform artifacts

| Artifact ID | Gate / claim | Required artifact and closure predicate | Current disposition |
|---|---|---|---|
| EVID-SG00-BASELINE | SG-00 | Version-pinned approved product/requirement baseline, active-scope statement, 124/124 R1 links and separate owner readiness authorization | Documentary mapping complete; owner authorization open |
| EVID-SG01-SHUTDOWN | SG-01 | Exact close-scope accepted-work manifest; Save/Discard/Cancel disposition; no-future-entry, callback return, consumer drain, reader/worker/writer closure, persistence result, disposal and ledger reconciliation | SPEC-ONLY; platform/process-exit evidence missing |
| EVID-SG02-DEVICE-LIFECYCLE | SG-02 | Selected Standalone device API/version; prepare/publish/retire; device loss/reconnect/sleep-wake; callback anchor/render-generation release evidence | PLATFORM-OPEN |
| EVID-SG06-MIDI-LIFECYCLE | SG-06 | Core MIDI API/version; callback serialization/concurrency; endpoint policy; bounded producer/queue maxima; reconnect generations, stale-event rejection, consumer disposition and drain | PLATFORM-OPEN / ENFORCEMENT-OPEN |
| EVID-AC-AUD-028-FREEZE | AC-AUD-028 / DEC-042 | Explicit owner choice for mixed-preparation outcome across four-layer Global Freeze; preserve the approved one-logical-boundary behavior | OWNER-OPEN; neither subset nor all-or-nothing is inferred |
| EVID-ROOT-MULTIDOC-POLICY | SG-01/07 | Explicit owner policy for simultaneous open documents and resulting root-transaction envelope | OWNER-OPEN; no document count inferred |
| EVID-SG09-CONTROLLER | SG-09 / DEC-016/021 | Essential-operation-to-controller mapping, workflow review and Phase 4 interaction/usability evidence | Mapping documented; Phase 4 evidence pending |
| EVID-SG10-INTERFACE-TRACE | SG-10 / IF-01…IF-12 | Reviewed interface contracts, producer/consumer ownership, timing/failure/lifetime semantics, 124/124 requirement links and open-claim cross-links | DOCUMENTARY-COMPLETE / EXECUTION-OPEN |
| EVID-SG11-REPRODUCIBLE-TEST | SG-11 | Authorized harness/build identity, fixture revision, deterministic seed, exact source/test commits, target/toolchain/environment, immutable result attempt, raw logs/traces, hashes and reviewer receipt | IMPLEMENTATION-TEST-NOT-AUTHORIZED |
| EVID-AUVST3-DEFERRED-SCOPE | DEC-004/026/043 | Scope receipt preserving approved AU/VST3 product formats while keeping host research/adapters/SDK evidence deferred until Standalone authorization | DEFERRED by DEC-043 |
| EVID-QP09-HOST-CERTIFICATION | Q-P09 | Owner-confirmed DAW certification list and later host-specific certification artifacts | DEFERRED to later host phase |
| EVID-QP10-REFERENCE-MACHINE | Q-P10 / Q-T07/Q-T08 | Owner-approved exact CPU/RAM/architecture/OS/device/driver/toolchain/workload configuration | OWNER-OPEN |
| EVID-LEGAL-IP | Q-L01…Q-L07 / Q-P01/Q-P14 | Legal/IP receipts for distribution, naming, third-party code, factory content and licensing/rights | OWNER/LEGAL-OPEN |

## 5. SG-to-artifact closure map

| Readiness gate | Required artifacts | Documentary position | Remaining closure class |
|---|---|---|---|
| SG-00 | EVID-SG00-BASELINE, EVID-AUVST3-DEFERRED-SCOPE | 124/124 links and active scope documented | Owner readiness authorization |
| SG-01 | EVID-SG01-SHUTDOWN, EVID-QT03-TARGET, EVID-QT15-PERSISTENCE | Lifecycle/close-scope contracts documented | Owner policy, platform fences, durability and execution |
| SG-02 | EVID-SG02-DEVICE-LIFECYCLE, EVID-QT17-DEVICE-MATRIX | Generation/retirement model documented | API, target and hardware evidence |
| SG-03 | EVID-QT04-RATE-QUALITY, EVID-QT17-DEVICE-MATRIX | Source-rate/prepared-capacity contracts documented | Support matrix and validation |
| SG-04 | EVID-QT16-DECODER, EVID-QT14-INTERPOLATION | Decoder candidate and fixture plan documented | API/format/workspace and quality evidence |
| SG-05 | EVID-QT05-AGGREGATE-MEMORY, EVID-QT06-WINDOW-LIFETIME, EVID-QT07-RESOURCE-CAPACITY, EVID-QT08-RENDER-CPU | Symbolic accounting, permits and retirement documented | Finite maxima and separately authorized measurement |
| SG-06 | EVID-SG06-MIDI-LIFECYCLE | Endpoint-generation/ingress contracts documented | API fence, burst limits and hardware evidence |
| SG-07 | EVID-QT15-PERSISTENCE, EVID-ROOT-MULTIDOC-POLICY | Snapshot/commit/migration proposal documented | Owner policy, schema/codec and durability |
| SG-08 | EVID-QT12-PARAMETER-REGISTRY | Candidate inventory documented | Complete metadata, final counts and owner approval |
| SG-09 | EVID-SG09-CONTROLLER | Essential-operation mapping documented | Phase 4 usability evidence |
| SG-10 | EVID-SG10-INTERFACE-TRACE, EVID-QT02-CORE-BOUNDARY | 124/124 and IF-01…IF-12 documentation exist | Architecture approval and implementation verification |
| SG-11 | EVID-SG11-REPRODUCIBLE-TEST, EVID-QT09-RT-TOOLCHAIN | Planned fixtures/provenance taxonomy exist | Authorized harness and executed evidence |

This map does not alter the existing 7/66 readiness model.

## 6. Dependency and acquisition order

1. Q-P03/Q-L04 and applicable legal decisions precede Q-T01 framework selection or a shell spike.
2. Owner approval of minimum macOS/architecture and a pinned SDK/toolchain precedes target-specific Q-T03/Q-T16/Q-T17 platform evidence.
3. Q-P10 approval plus explicit measurement authorization precede Q-T05/Q-T07/Q-T08 measurements. This PR authorizes no benchmark or process-memory measurement.
4. The exact decoder/API and target must be pinned before Q-T16 format, malformed-file, random-access and private-workspace evidence.
5. Container/schema/codec/migration decisions precede Q-T15 crash/power-loss/reopen evidence.
6. Exact target/API versions precede SG-02/SG-06 callback serialization, no-future-entry, in-flight-return, queue-concurrency and hardware claims.
7. AC-AUD-028 and multiple-open-document policy require explicit owner receipts.
8. Q-T12 requires final candidate reconciliation and owner review before the canonical registry is frozen.
9. Phase 5 execution requires separate explicit authorization; a fixture descriptor or model oracle is not execution.
10. AU/VST3 host research/implementation remains deferred until the owner-approved Standalone readiness gate. DEC-004/026 product scope is preserved.

A missing prerequisite blocks the dependent artifact; it is never replaced by lower-scope evidence.

## 7. Mandatory provenance record

Every acquired artifact must capture, as applicable: Artifact ID; gate/claim; authority class; exact source URL, commit and blob SHA; API/OS/SDK version; target architecture and hardware/device/driver; compiler/toolchain/framework/build configuration; fixture/descriptor revision; source/test commit; deterministic seed; environment; immutable ResultAttemptID; raw logs/traces/results; artifact hash; reviewer and owner/legal receipt.

Resource evidence also records OperationID, ParticipantID, ResourceID/Generation, ReservationID/Generation, LedgerRevision, byte/non-byte dimension and release receipt. Callback evidence separately records RegistrationID/Generation, external no-future-entry, admitted invocation return, consumer drain, reader quiescence and disposal. Persistence evidence records document/root generation, snapshot identity, writer fence, durable commit, migration and reopen/recovery outcome.

An artifact hash proves byte identity, not claim sufficiency. A mutable branch URL without a pinned revision is insufficient.

## 8. Closure checklist

- [ ] Exact claim, scope and required evidence-authority class are identified.
- [ ] Artifact exists and pins immutable source/configuration revisions.
- [ ] Producer/attester is authorized to establish that claim.
- [ ] Target OS, architecture, SDK/API, hardware/device and toolchain are exact where relevant.
- [ ] Acceptance predicate is observable and matches the source contract.
- [ ] Failure, saturation, stale-generation, retry and teardown paths are covered where relevant.
- [ ] Resource identities and LedgerRevision reconcile; shared physical allocations are not double-counted.
- [ ] Reader, writer, worker, callback anchor/payload, producer/queue, consumer, replay and disposal predicates remain independent.
- [ ] Stop/unregister/dispose is not treated as in-flight drain unless the exact contract proves it.
- [ ] Durability includes commit, crash/power-loss and reopen evidence; worker completion alone is insufficient.
- [ ] Measurement has exact workload/configuration and explicit authorization.
- [ ] Owner/legal choices are explicit, dated and linked to the decision register.
- [ ] Raw evidence, hashes, reviewer receipt and limitations are retained.
- [ ] Readiness, traceability and PR summaries are updated without changing approved product decisions.

## 9. Scope guardrails and current disposition

- 124/124 R1 links are documentary completeness, not passing tests. All RES-* fixtures remain planned unless a separately authorized result record exists.
- Model/core evidence cannot close platform, durability, decoder, capacity, liveness, hardware, measurement or owner claims.
- Stop/unregister/dispose, queue-empty, timeout, cancellation, generation rollover and test teardown do not independently authorize reclamation.
- Unknown decoder-private workspace is not zero. Symbolic capacities remain open until finite enforced bounds and evidence exist.
- DEC-025 and DEC-042 remain unchanged; AC-AUD-028 remains owner-gated.
- DEC-004/026 continue to approve AU/VST3 product formats; DEC-043 defers host-specific engineering and research.
- No code, DSP, Plugin Shell, UI, AU/VST3 host work, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or merge is performed or authorized.

SG-00…SG-11 retain their recorded states. Documentary readiness remains 7/66 and R1 traceability remains 124/124. Q-T01/Q-T03/Q-T04/Q-T05/Q-T06/Q-T07/Q-T08/Q-T09/Q-T12/Q-T13/Q-T14/Q-T15/Q-T16/Q-T17 and the owner/legal gates remain open or deferred as specified. No gate is closed.

## 10. Pinned source baseline

The manifest is authored against PR #6 head a6cfb05ab1c9678775cec602d2af53768b3e6050. Principal input blob revisions:

| Source | Blob SHA |
|---|---|
| DECISIONS_LOG | 967a29083b3760f34bb5e46d15dcb659d4c2194e |
| Standalone Closure Dossier | 02dd83bb3fb28bcd12c6913a77beb63af4278887 |
| Capacity Dimension Ownership Register | 955d594db7770e68f84ed4eea8d05892aa4154f6 |
| Standalone Readiness Gate | 8d23d33e70ec20bde55ef78928b1f15e19b5dd3e |
| Architecture Traceability | f31f74a1b2b11d8cc49b860c127a38d584a6d119 |
| Phase 5 Test Backlog | 0b8dbcd4e4bcf1fda4d364991cc703700135d986 |
| Interface Contracts | 0a435796a885108e158c5da9bf012a98cd984ac4 |
| Threading and Ownership | c7bad3398db8e592f8d54ee234fe8424a549395d |
| Resource Coordinator | 9771ebbc207219714567dcc4a13ed0c291c3f533 |
| Executor/Callback Evidence Gate | 19974ce00d5a7083a4c07dea60557fb4675a1896 |
| Framework/macOS Target Brief | 52151ba41dc10a6c686b396f37b0e0b4ba9e4a84 |

Future evidence must pin its own actual source/test commit and artifact revisions rather than reusing this baseline label.


## 11. Current source revision reconciliation — 2026-11-30

Normative current-source map: [Evidence Artifact Source, Authority & Revision Crosswalk](PHASE3_EVIDENCE_ARTIFACT_SOURCE_AUTHORITY_AND_REVISION_CROSSWALK.md).

- Section 10 above remains the historical creation-time snapshot against PR head a6cfb05ab1c9678775cec602d2af53768b3e6050; its historical blob SHAs are intentionally not rewritten.
- The current reviewed PR head is 300dc81f26456d8896928c8b8b3c20daf9e9a031. Seven of the eleven principal input blobs in the historical table have since changed; the current per-file blob SHAs are pinned in the crosswalk.
- Four principal inputs remain byte-identical. Hash drift alone does not establish a semantic conflict; future evidence must cite the exact current content it actually used.
- Apple API pages are mutable pointers, not immutable evidence artifacts. A future A-class closure must capture the exact page/SDK/header revision and target OS/SDK scope.

No EVID state, fixture, acceptance ID, owner decision or readiness criterion changes. Documentary readiness remains 7/66; R1 traceability remains 124/124.
