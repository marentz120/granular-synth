# Phase 3 Standalone Gate Dependency & Owner-Decision Sequencing Matrix

**Version:** 0.1 — dependency and owner-decision sequencing (2026-11-30)  
**Status:** Planning/traceability artifact only. It does not approve a technical choice, owner policy, implementation, measurement, benchmark or Phase 5 execution.  
**Scope:** macOS Standalone R1 under DEC-043.  
**Authority:** Approved R1 decisions and requirements; DEC-004/026/025/042/043; Q-T01…Q-T17; Q-P03/Q-P10/Q-L04/Q-L05; AC-AUD-028; AR-06; SG-00…SG-11; the current Standalone Closure Dossier and Readiness Gate.

## 1. Purpose and controlling result

The Standalone workstream now has broad architecture contracts, resource/callback/replay/transaction proofs, 124/124 R1 acceptance/release-gate links and a claim-evidence source crosswalk. The remaining execution risk is no longer simply a missing document: it is **dependency inversion**—attempting to close a downstream gate before its owner policy, target configuration, capacity input or platform evidence exists.

This matrix establishes the order in which existing gates can be prepared, decided, implemented and verified. It does not change any decision status or readiness score.

**Current baseline retained:**
- Documentary readiness: **7/66**; no new criterion is marked complete.
- R1 acceptance/release-gate traceability: **124/124**; links are documentary, not executed tests.
- DEC-043: Standalone is the only active engineering target for this workstream.
- DEC-004/026: AU and VST3 remain approved R1 product formats; host-specific research and engineering remain deferred until the owner approves the Standalone readiness gate.
- DEC-025/042: product payload semantics remain authoritative; Q-T15's exact Standalone container framing, codec, migration and durability remain open.
- AC-AUD-028 and multiple-open-document policy remain owner-gated.

## 2. Dependency semantics

| Class | Meaning | Closure rule |
|---|---|---|
| **Hard predecessor** | A decision or evidence item must exist before the dependent gate can be closed | Do not mark the dependent gate Approved/Verified first |
| **Evidence predecessor** | Design may proceed in parallel, but validation cannot be claimed yet | Keep the dependent claim Decision-ready/Blocked |
| **Owner gate** | Only the product owner or legal authority can supply the required policy/approval | Do not infer a default or silently choose an option |
| **Authorization gate** | A separate explicit permission is needed for a spike, benchmark, hardware run or Phase 5 execution | Approval of a target/machine is not execution authorization |
| **Deferred** | Outside the active Standalone path under DEC-043 or outside R1 | Retain as reference; do not put on the current critical path |

A dependency edge is not automatically a serial implementation order. Independent documentary work can continue in parallel, but downstream closure must preserve the predecessor and evidence rules above.

## 3. Critical-path overview

```text
Approved R1 baseline + DEC-043 scope
              |
              v
Owner / legal / environment decisions
  | Q-P03 + Q-L04 -> Q-T01 framework decision
  | Q-T03 minimum macOS + architecture target
  | Q-P10 reference machine (then separate measurement authorization)
  | Q-T12 registry grammar / semantic-owner review
  | AC-AUD-028 Global Freeze preparation policy
  | multiple-open-document policy
  | Q-T17 support promise; AR-06 restore-with-active-notes policy
              |
              v
Standalone platform + audio/sample + state/resource contracts
  | Q-T02 / Q-T04 / Q-T05 / Q-T06 / Q-T09 / Q-T12
  | Q-T15 / Q-T16 / Q-T17
              |
              v
Finite enforced capacities + target-specific evidence
  | Q-T07, memory/CPU and overlap proofs
  | callback / reader / worker / decoder / durability evidence
              |
              v
Owner implementation-gate authorization
              |
              v
Authorized implementation -> CI / device / acceptance evidence
              |
              v
Owner-approved Standalone readiness gate
              |
              v
Later AU/VST3 host research and engineering
```

The diagram is an ordering aid, not a claim that every item is strictly serial. Q-T02, parameter inventory preparation, persistence-schema analysis and deterministic model proofs can progress in parallel while owner/platform evidence is pending.

## 4. Q-T gate dependency matrix

| Gate | Current disposition | Must precede closure | Can proceed before predecessor? | Closure evidence / boundary |
|---|---|---|---|---|
| **Q-T01 — framework** | PROPOSED; JUCE 8 is only the leading candidate | Q-P03 commercial/distribution intent; Q-L04 licence tier/entity review; owner framework approval; exact toolchain pin; separately authorized minimal Standalone shell/device-lifecycle spike | Comparison and framework-free core boundary can be maintained | Owner/legal receipt, selected framework/toolchain, reproducible approved spike. No shell is authorized by this matrix |
| **Q-T02 — framework-free core** | PROPOSED | Architecture review of public-boundary independence; later headless build/API evidence | Yes; independent of shell selection | Core contracts remain free of JUCE/AppKit types; later build/API proof |
| **Q-T03 — macOS target / architectures** | OPEN; Universal 2 is a target candidate, macOS 12+ is provisional | Owner approval of minimum macOS and architecture support promise; selected SDK/toolchain; clean-install and device-lifecycle evidence on minimum supported Intel/Apple Silicon targets | Target options and compatibility analysis can proceed | Explicit owner target receipt plus target-specific build/install/device evidence; do not treat macOS 12+ as approved |
| **Q-T04 — sample-rate handling** | PROPOSED | Q-T17 negotiated-rate/buffer contract and approved target; Granular/Sampler rate, reverse, loop, device-change and aliasing evidence | Source-rate algorithm and no-render-decode contract can be reviewed | Target-specific audio evidence; no decode/SRC on render callback |
| **Q-T05 — long-sample residency** | PROPOSED | Design closure: DEC-028 six-minute stereo-per-layer target and source/residency semantics. Verification closure: Q-T07 finite envelope, Q-T15 staging-peak model and separately authorized Q-P10 measurement | Design and payload arithmetic can proceed in parallel with Q-T07/Q-T15 candidate models | Measured aggregate memory envelope and explicit R1 resident/streaming disposition; arithmetic alone is not a memory cap |
| **Q-T06 — window table lifecycle** | PROPOSED | Design closure: immutable per-grain table-version ownership and symbolic footprint. Verification closure: retirement/reclamation proof and Q-T07 capacity evidence | Lifecycle, snapshot and symbolic table-size work can proceed in parallel | Defined table-generation/retirement policy plus later modulation, click and capacity evidence |
| **Q-T07 — global grain/resource budget** | OPEN; numeric maxima intentionally unset | Symbolic stage: Q-T05/Q-T06/Q-T15 candidate peak vectors. Finite-evidence stage: Q-P10, Q-T03/Q-T17, AC-AUD-028, multiple-open-document policy and separate measurement authorization | Symbolic vector/enforcement design can proceed before any finite number is known | Finite enforced maxima, saturation behavior, fairness/reclamation evidence and separately authorized CPU/RAM measurements. No benchmark is authorized here |
| **Q-T08 — worker activation** | DEFERRED outside initial R1 unless measured single-thread feasibility requires reopening | Approved R1 scope change/reopen condition and profiling evidence | No active worker implementation | Keep the single-render-thread R1 direction; no worker activation |
| **Q-T09 — RT-safety tooling** | PROPOSED | Q-T01/Q-T03 toolchain and SDK pin; implementation/build/CI harness | Guard requirements and instrumentation plan can proceed | Reproducible debug/CI instrumentation after implementation; no toolchain-specific pass is claimed |
| **Q-T10 — Spectral latency** | DEFERRED with Spectral L3 | Spectral L3 activation | No active R1 work | Retain historical research only |
| **Q-T11 — phase-vocoder window/overlap** | DEFERRED with Spectral L3 | Spectral L3 activation | No active R1 work | Retain Hann 4× only as research baseline, not an R1 decision |
| **Q-T12 — parameter registry** | PROPOSED; candidate inventory exists, not a canonical registry | Design/owner stage: complete semantic inventory, aliases/composite scope, Sampler Position, metadata and owner grammar review. Integration stage: map the approved registry into the Q-T15 state schema | Candidate inventory and Q-T15 candidate schema can be prepared in parallel; final mapping follows registry review | Approved canonical grammar/manifest and independently reconciled unique, expanded, modulatable and MIDI-mappable counts; numeric Host IDs remain deferred |
| **Q-T13 — modulation control rate** | PROPOSED; 16-sample block is a candidate | Design closure: modulation semantics and candidate update/interpolation contract. Verification closure: Q-T07 CPU envelope and fast-source aliasing/zipper evidence | Mathematical and deterministic fixture design can proceed | Target-specific quality/CPU evidence; no block size is approved by this matrix |
| **Q-T14 — interpolation default** | PROPOSED; cubic Hermite candidate | Design closure: algorithm contract and Q-T04 source-rate semantics. Verification closure: Q-T07 full-polyphony envelope plus frequency-response, transient, reverse and aliasing evidence | Algorithm comparison/specification can proceed | Authorized quality/CPU evidence; no benchmark or default selection is made here |
| **Q-T15 — Standalone project container** | PROPOSED | Design closure: DEC-025/042 payload inventory, coherent snapshot model, candidate descriptor envelope and container alternatives. Integration/verification closure: Q-T12 approved registry mapping, Q-T16 asset relink/collect evidence, multi-document policy and Q-T07 peak-memory envelope | Candidate schema, ownership and failure model can proceed in parallel with Q-T12/Q-T07 design work | Owner/architecture-reviewed schema, framing, codec, extension and migration contract plus crash/power-loss/reopen evidence; JSON remains only a candidate manifest encoding |
| **Q-T16 — decoder** | PROPOSED; AudioToolbox primary candidate | Q-T03 minimum OS/SDK; required WAV/AIFF/FLAC bit-depth/container matrix; malformed-file and random-access evidence | API-source review and fixture specification can proceed | Target-specific decoder evidence. Q-L05 review is required only if a third-party fallback is selected |
| **Q-T17 — rates/buffers/device support** | PROPOSED; values are validation targets, not a universal device promise | Q-T03 minimum target; owner support-promise review; selected device API and actual device matrix; Q-P10 for reference-machine tests | Capability matrix and negotiated-rate invariants can proceed | Owner-approved support envelope plus real device/reconfiguration evidence; physical I/O latency remains distinct from algorithmic latency |

## 5. Owner and legal decision register

These inputs are not technical defaults. They remain open until the relevant authority records a receipt.

| Decision | Authority | Downstream gates affected | Required disposition |
|---|---|---|---|
| **Q-P03 — commercial/distribution intent** | Product owner | Q-T01, signing/notarization and licence planning | Confirm personal/internal vs commercial distribution and intended channel |
| **Q-L04 — JUCE licence tier/entity** | Owner + legal review | Q-T01 and any JUCE-based spike/distribution | Review current EULA, legal entity and applicable tier/cap; do not rely on the historical quoted cap alone |
| **Q-T03 — minimum macOS / architecture promise** | Product owner | Q-T01 toolchain compatibility; Q-T04/Q-T16/Q-T17 target evidence; SG-02…04 | Approve minimum OS and Intel/Apple Silicon support scope |
| **Q-P10 — reference machine** | Product owner | Q-T05/Q-T07/Q-T13/Q-T14 measurement and SG-05/11 | Confirm exact reference machine(s), RAM, OS and device configuration; this is not permission to benchmark |
| **Q-T12 — registry grammar and semantic edge cases** | Product owner | Q-T12 and Q-T15 state/migration mapping | Review composite scope, aliases, Sampler Position, Layer Pan disposition, metadata and final counts |
| **AC-AUD-028 — mixed-result Global Freeze preparation** | Product owner | Q-T07, SG-05, global transaction/recovery and completion-capacity proofs | Choose the approved all-or-nothing vs successful-subset preparation policy; DEC-042 Source Snapshot semantics remain unchanged |
| **Multiple-open-document policy** | Product owner | Root-transaction maxima, Q-T07, Q-T15 snapshot/save/recovery and SG-01/05/07 | Define whether/how many documents may be open and the intended save/close overlap; no synthetic Q-ID is assigned |
| **Q-T17 — supported device/rate/buffer promise** | Product owner | Q-T04/Q-T17 and device evidence | Approve the product support envelope; validation targets do not imply every physical device supports every combination |
| **AR-06 — restore with active notes/voices** | Product owner | Restore/runtime-generation ownership and later host lifecycle | Decide terminate vs non-addressable old-generation tails; host-specific tests remain deferred under DEC-043 |
| **Q-P09 — host certification list** | Product owner | Later AU/VST3 certification phase only | Keep deferred; it is not a current Standalone blocker |
| **Q-L05 — third-party library licensing** | Owner + legal review | Q-T16 only if a third-party decoder fallback is selected | Review the exact dependency/version/licence before inclusion; AudioToolbox primary-candidate work does not itself select a third-party library |

**Important separation:** approving Q-P10 selects a reference environment; it does not authorize a benchmark or measurement. Approving Q-T01 does not authorize a shell spike unless the spike is separately authorized. A target candidate, proposed API or planned fixture is not a closure receipt.

## 6. SG-00…SG-11 dependency crosswalk

| Gate | Primary predecessors | Current closure blocker |
|---|---|---|
| SG-00 Scope/product baseline | Approved R1 decisions; DEC-043 | Maintain boundary; owner transition authorization is separate |
| SG-01 App/document lifecycle | Multiple-open-document policy; AR-06 where restore semantics apply; Q-T15 recovery | Owner policy and later lifecycle implementation/evidence |
| SG-02 Device lifecycle | Q-T03, Q-T17, selected API/toolchain | Owner target and actual device/reconfiguration evidence |
| SG-03 Render/audio rate | Q-T03, Q-T04, Q-T17 | Approved target plus negotiated-rate/buffer evidence |
| SG-04 Decode/sample lifecycle | Q-T03, Q-T16; Q-L05 only for third-party fallback | Approved target and format/bit-depth/malformed-file evidence |
| SG-05 Grain/memory admission | Q-T05, Q-T06, Q-T07, Q-T15, Q-P10, AC-AUD-028, multiple-open-document policy | Finite enforced capacities, owner policy and separately authorized measurements |
| SG-06 MIDI/transport | Standalone MIDI/device API, endpoint/source policy and bounded ingress evidence | API/source policy and device/hardware evidence; worker counts do not bound callback producers |
| SG-07 Persistence/recovery | DEC-025/042, Q-T15, Q-T05/Q-T07, Q-T16, document policy | Container/migration/durability and peak-memory evidence |
| SG-08 Parameter registry/state | Q-T12, Q-T15, owner grammar/alias review | Complete approved registry and persistence/migration mapping |
| SG-09 Controller-only performance | DEC-016/021 and Phase 4 workflow design | Owner UX review and later controller acceptance evidence; not a host-format task |
| SG-10 Cross-domain integration | IF-01…IF-12 plus active Q-T gates and owner policies | Remaining interface semantics, source receipts and target evidence |
| SG-11 Testability/reproducibility | Q-P10, Q-T01/Q-T03 target/toolchain, approved harness and explicit execution authorization | Reference environment, harness, implementation and authorized test evidence |

## 7. Work that can continue without owner decisions

The following are safe parallel workstreams because they do not choose product policy or claim platform/measurement evidence:

1. Keep Q-T02's framework-independent core boundary precise and reviewable.
2. Reconcile the existing Q-T12 candidate inventory against approved R1 requirements and source specifications, while marking owner-gated rows explicitly.
3. Continue Q-T15 container/schema alternatives and failure/recovery contracts without selecting an irreversible encoding or extension.
4. Maintain Q-T04/Q-T16/Q-T17 API-source and target-compatibility evidence plans without asserting unsupported device guarantees.
5. Continue deterministic model-level proofs for reservation, generation, replay, transaction and release predicates; keep MODEL claims separate from CAPACITY, PLATFORM, DURABILITY and LIVENESS.
6. Keep the Phase 5 backlog linked to the relevant prerequisites, but do not execute fixtures.

## 8. Explicitly deferred or separately authorized work

- AU/VST3 SDK research, component/bus design, host persistence, host prototypes, plugin validation and host certification remain deferred by DEC-043. DEC-004/026 product scope is not changed.
- Q-T08 worker activation remains deferred unless approved R1 feasibility evidence requires reopening.
- Q-T10/Q-T11 remain deferred with Spectral L3.
- Benchmarks, CPU/RAM measurements, hardware tests, implementation spikes and Phase 5 execution require separate explicit authorization. None is performed or authorized by this matrix.
- Production DSP, Plugin Shell, UI, engine implementation, release and PR merge remain outside this workstream.

## 9. Non-closure statement

This matrix adds **no** product decision, technical approval, owner policy, API/ABI, executor, synchronization primitive, numeric capacity, benchmark result, test result, fixture ID, Acceptance Criteria ID or readiness criterion.

It does not change DEC-025/042/043, the 124/124 traceability baseline or the 7/66 readiness snapshot. No SG gate or Q-T decision is closed by dependency mapping alone.

## 10. Next execution order

1. Maintain this matrix as the controlling sequencing crosswalk.
2. Continue only parallel documentary tasks that do not require owner decisions.
3. Surface the owner-gated decisions as explicit blockers; do not infer their answers.
4. Once owner receipts exist, update the dependent Q-T/SG status and evidence manifest before any implementation authorization.
5. Keep measurements and Phase 5 execution blocked until separately authorized.


## 11. Staged closure and anti-cycle rule — 2026-11-30

A dependency graph that treats every gate as one indivisible state creates false cycles among Q-T05, Q-T06, Q-T07 and Q-T15, and between Q-T12 and Q-T15. These gates have distinct design, owner/decision, enforcement and verification stages. The stages below are the controlling interpretation of §4; they do not close a gate by themselves.

| Stage | Inputs / work | Output | What remains blocked |
|---|---|---|---|
| **D1 — parallel design baselines** | Q-T05 asset/residency semantics; Q-T06 immutable table/version model; Q-T12 source-backed semantic inventory and candidate grammar; Q-T15 candidate container/payload/snapshot model | Versioned, symbolic domain contracts with unresolved fields explicit | Numeric capacity, owner approval, durability and platform verification |
| **D2 — symbolic resource envelope** | Compose D1 candidate asset, table, recording/Freeze, state-I/O and replacement peaks into the existing global byte/non-byte reservation vector | Symbolic Q-T07 envelope and explicit overlap set; no guessed maxima | Finite Q-T07 bounds and measured CPU/RAM claims |
| **D3 — owner and target receipts** | Q-P03/Q-L04, Q-T03, Q-P10, Q-T12 review, AC-AUD-028, multiple-open-document policy, Q-T17 support promise and AR-06 as applicable | Explicit owner/legal/target inputs | Any dependent approval or measurement whose prerequisites remain absent |
| **D4 — finite enforcement/evidence** | Q-T07 finite maxima, pre-boundary rejection and saturation evidence using the approved target and separately authorized measurement; Q-T16 decoder and Q-T17 device evidence | Evidence-backed capacity/platform envelope | Domain-specific quality, persistence and full lifecycle verification |
| **D5 — coupled domain verification** | Q-T05/Q-T06/Q-T13/Q-T14 consume the finite resource envelope; Q-T12 approved registry is mapped into Q-T15; Q-T15 durability/recovery is tested against the approved schema and peak-memory envelope | Consistent sample/resource/parameter/state closure package | Implementation and Phase 5 remain separately gated |

**No-cycle rules:**

1. Q-T05 design does not wait for a final Q-T07 number; Q-T07's symbolic model consumes the Q-T05 payload/residency model. Q-T05's final feasibility claim then consumes Q-T07 evidence.
2. Q-T06 design records table identity, lifetime and symbolic footprint before Q-T07; its final capacity/retirement claim consumes the finite envelope.
3. Q-T15 candidate schema and Q-T12 candidate semantic inventory are prepared in parallel. Q-T12 owner-reviewed descriptors feed the final Q-T15 mapping; Q-T15's final migration/persistence evidence is then fed back into Q-T12's persistence validation. Neither candidate document is treated as a final approval.
4. Q-T07 uses the Q-T15 **candidate peak vector**, not a final container codec, to establish symbolic demand. The finite memory proof is validated against the selected Q-T15 implementation only later.
5. Q-T13/Q-T14 mathematical/algorithmic design may proceed before Q-T07; performance/quality closure waits for its finite target-specific envelope and separately authorized tests.

This staged model removes circular *documentary prerequisites* without weakening any final evidence requirement. It does not select a codec, table size, modulation block, interpolation mode, pool count, memory budget or owner policy.



## 12. Stage transition and evidence handoff contract — 2026-12-01

The D1–D5 sequence is a dependency-control model, not a single global project phase flag. A work item may advance only when its own stage-entry predicates are met; downstream stages consume immutable, version-pinned outputs rather than silently editing predecessor assumptions.

| Transition | Required handoff artifact | Minimum acceptance predicate | Must remain open when |
|---|---|---|---|
| D1 → D2 | Candidate Domain Contract Set (Q-T05/Q-T06/Q-T12/Q-T15) | Each contract identifies semantic owner, identity/lifetime, symbolic demand, unresolved fields and source revision; cross-contract references are internally consistent | Product semantics, schema fields or ownership are still ambiguous |
| D2 → D3 | Symbolic Global Reservation Vector + Feasible Overlap Set | Every byte and non-byte dimension has one semantic owner, admission point, saturation disposition and independent release predicate; no numeric maximum is inferred | Any dimension is unowned, double-counted, omitted or lacks a release predicate |
| D3 → D4 | Owner/Legal/Target Receipt Bundle | Each required decision is explicit, scoped, dated and tied to the exact target/configuration; reference-machine approval is kept separate from measurement authorization | Any applicable owner/legal/target receipt is absent or conditional |
| D4 → D5 | Finite Enforcement & Evidence Package | Every finite maximum has an enforced pre-boundary rejection point, saturation oracle, exact configuration, independent release proof and separately authorized measurement where required | Bounds are symbolic only, opaque workspace remains unbounded, or platform/fence evidence is incomplete |
| D5 → domain closure | Domain Verification Dossier | Domain-specific model, capacity, durability, decoder, platform and liveness claims are separately dispositioned; result scope matches the claim | Any claim relies on a lower-scope substitute or unresolved owner policy |

**Handoff invariants**

1. Every handoff pins source commit/blob revisions and carries forward unresolved assumptions; a later source change triggers semantic re-review of affected predicates.
2. A stage may produce a candidate artifact while its predecessor's final verification remains open, but it cannot label the dependent claim VERIFIED.
3. BLOCKED means a known prerequisite is absent; INCONCLUSIVE means an attempted evaluation lacks sufficient evidence; neither is PASS.
4. No handoff grants implementation, shell-spike, benchmark, hardware-test or Phase 5 authorization. Those permissions remain separate and explicit.
5. The Resource Coordinator remains the shared ledger/reservation authority; domain owners retain semantic completion and release authority. The handoff does not collapse these roles.

**Current disposition:** D1 candidate work may continue in parallel for Q-T05/Q-T06/Q-T12/Q-T15. D2 remains symbolic. D3 lacks applicable owner/legal/target receipts. D4 has no approved finite maxima or measurement authorization. D5 remains downstream. This is a sequencing clarification only: no Q-T/SG state, DECISION, numeric bound or readiness score changes.
