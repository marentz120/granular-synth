# Phase 3 — EVID Packet-to-Claim Acceptance Predicate Instantiation Audit

**Date:** 2026-12-01  
**Status:** Documentary predicate specification only; no evidence packet acquired, no claim accepted and no gate closed.  
**Baseline:** PR #6 head 79013dfc587e228f2aede7493aa8e2e6201c6190; controlling manifest blob 25ed1ddfc9f4d3ae6f35e6eeebf30fdc30a64aea.
**Scope:** Exact 30 EVID labels in the controlling manifest. No new EVID, RES, REQ, AC, Q-T or SG identifiers.

## 1. Control rule

The manifest remains authoritative for label identity, source authority and disposition. The Source Authority & Revision Crosswalk remains authoritative for provenance. This audit makes each existing claim reviewable; it does not replace either source.

A predicate is satisfied only by an immutable artifact with the required authority, scope, provenance and reviewer. A hash establishes identity, not correctness. Compound claims are conjunctive; UNKNOWN is never PASS.

## 2. Per-label acceptance predicates

| EVID | Existing gate / claim | Required authority | Instantiated acceptance predicate | Current disposition |
|---|---|---|---|---|
| EVID-QT01-LICENSING | Q-T01 / Q-P03 / Q-L04 | O + legal + A/C | Approved commercial intent and legal entity recorded; license tier reviewed; any framework/shell spike separately authorized. | OWNER-OPEN; no framework selected or spike authorized |
| EVID-QT02-CORE-BOUNDARY | Q-T02 / SG-10 | O + C | Public headers proven free of framework types by dependency audit; later headless build evidence separately required. | SPEC-ONLY |
| EVID-QT03-TARGET | Q-T03 / SG-01…04 | O + A + C + M | Owner-approved minimum macOS/architecture, pinned SDK/toolchain, Universal 2 identity and minimum-target evidence agree. | OWNER-OPEN / PLATFORM-OPEN; macOS 12+ remains provisional |
| EVID-QT04-RATE-QUALITY | Q-T04 / SG-03 | P + C + M | Source and negotiated render rates captured; compensation oracle and approved-target quality results pass. | SPEC-ONLY; target/quality evidence missing |
| EVID-QT05-AGGREGATE-MEMORY | Q-T05 / SG-05/07 | P + C + M | Peak model covers all listed overlaps and opaque decoder workspace; process-memory claim waits for authorized measurement. | SPEC-ONLY; measurement not authorized; opaque workspace is not zero |
| EVID-QT06-WINDOW-LIFETIME | Q-T06 / SG-05 | P/O + C + M | Owner-approved window policy; immutable per-grain retention and safe retirement/reuse demonstrated; quality validation separately evidenced. | SPEC-ONLY |
| EVID-QT07-RESOURCE-CAPACITY | Q-T07 / SG-05/10 | C + M + O as applicable | Every maximum finite and enforced before admission, fails safely at saturation and has identity-specific release proof; M/O gates remain separate. | ENFORCEMENT-OPEN; MEASUREMENT-NOT-AUTHORIZED |
| EVID-QT08-RENDER-CPU | Q-T08 / SG-05 | C + M + O | Single-render-thread worst-case four-layer result meets approved target; no measurement before authorization; optional RT workers remain inactive. | MEASUREMENT-NOT-AUTHORIZED |
| EVID-QT09-RT-TOOLCHAIN | Q-T09 / SG-11 | A + C | Compiler/SDK/toolchain pinned and implemented RT guards evidenced by instrumented build output. | IMPLEMENTATION-TEST-NOT-AUTHORIZED |
| EVID-QT10-SPECTRAL-DEFER | Q-T10 | P/O if reopened | Approved R1 Spectral latency deferral is traceable; no scope expansion without new approval. | DEFERRED |
| EVID-QT11-SPECTRAL-WINDOW | Q-T11 | P/O if reopened | Approved R1 phase-vocoder/window deferral is traceable; Hann 4x remains research-only. | DEFERRED |
| EVID-QT12-PARAMETER-REGISTRY | Q-T12 / SG-08 | P + O + C | Every unique semantic parameter has approved identity, scope, metadata, eligibility, persistence/migration, reconciled counts and owner review. | OWNER-OPEN; candidate manifest is not final |
| EVID-QT13-MODULATION | Q-T13 / SG-10/11 | P/O + C + M | Control-rate/sub-block policy approved; conformance and authorized aliasing/zipper/CPU validation separately demonstrated. | SPEC-ONLY; validation not authorized |
| EVID-QT14-INTERPOLATION | Q-T14 / SG-04/05 | P + C + M | Granular/Sampler response, transient, aliasing, reverse/loop and full-polyphony evidence exists for approved target. | SPEC-ONLY; validation not authorized |
| EVID-QT15-PERSISTENCE | Q-T15 / SG-01/07 | O + C + A + M | Owner-approved container/schema/codec and migration; coherent commit/recovery evidence satisfies fault matrix and memory admission. | SPEC-ONLY; schema/codec/durability open |
| EVID-QT16-DECODER | Q-T16 / SG-04/05 | A + C + M | Exact decoder/API selected; supported formats, malformed inputs, random access and private workspace bounded/evidenced. | PLATFORM-OPEN; format/workspace validation missing |
| EVID-QT17-DEVICE-MATRIX | Q-T17 / SG-02/03 | O + A + C + M | Owner support promise and platform target/API pinned; rate/block matrix, prepared maxima and authorized device evidence pass. | OWNER-OPEN / PLATFORM-OPEN; hardware evidence not authorized |
| EVID-SG00-BASELINE | SG-00 | Documentary mapping complete; owner authorization open | Baseline revision and active scope pinned; 124/124 links verified; separate owner readiness authorization exists. | undefined |
| EVID-SG01-SHUTDOWN | SG-01 | SPEC-ONLY; platform/process-exit evidence missing | Accepted-work manifest and close disposition complete; callback, consumer, reader, worker, writer, persistence and disposal obligations reconcile. | undefined |
| EVID-SG02-DEVICE-LIFECYCLE | SG-02 | PLATFORM-OPEN | Selected device API supports evidenced prepare/publish/retire and reconnect/loss lifecycle; callback anchor/render-generation release predicates pass. | undefined |
| EVID-SG06-MIDI-LIFECYCLE | SG-06 | PLATFORM-OPEN / ENFORCEMENT-OPEN | Core MIDI API concurrency/fence semantics, endpoint policy, finite producer/queue maxima, stale-event handling and consumer drain evidenced. | undefined |
| EVID-AC-AUD-028-FREEZE | AC-AUD-028 / DEC-042 | OWNER-OPEN; neither subset nor all-or-nothing is inferred | Explicit owner receipt selects mixed-result policy; four-layer Global Freeze remains one logical publication boundary. | undefined |
| EVID-ROOT-MULTIDOC-POLICY | SG-01/07 | OWNER-OPEN; no document count inferred | Explicit owner receipt states simultaneous-document policy and root-transaction envelope; no document count inferred. | undefined |
| EVID-SG09-CONTROLLER | SG-09 / DEC-016/021 | Mapping documented; Phase 4 evidence pending | Essential operations mapped to controller operations; workflow review and later Phase 4 usability evidence recorded. | undefined |
| EVID-SG10-INTERFACE-TRACE | SG-10 / IF-01…IF-12 | DOCUMENTARY-COMPLETE / EXECUTION-OPEN | IF-01…IF-12 ownership, timing, failure and lifetime contracts reviewed; 124/124 links reconcile; execution conformance remains separate. | undefined |
| EVID-SG11-REPRODUCIBLE-TEST | SG-11 | IMPLEMENTATION-TEST-NOT-AUTHORIZED | Authorized harness/build/fixture identity and seed pinned; raw results, hashes and independent reviewer receipt exist. | undefined |
| EVID-AUVST3-DEFERRED-SCOPE | DEC-004/026/043 | DEFERRED by DEC-043 | Approved decisions preserve AU/VST3 formats while DEC-043 defers host-specific work; no host task resumes without scope change. | undefined |
| EVID-QP09-HOST-CERTIFICATION | Q-P09 | DEFERRED to later host phase | Owner-approved DAW certification list exists and each later artifact matches its named host/version/configuration. | undefined |
| EVID-QP10-REFERENCE-MACHINE | Q-P10 / Q-T07/Q-T08 | OWNER-OPEN | Owner approval pins exact reference machine and workload; this alone is not measurement authorization. | undefined |
| EVID-LEGAL-IP | Q-L01…Q-L07 / Q-P01/Q-P14 | OWNER/LEGAL-OPEN | Qualified legal review supplies attributable receipts for distribution, naming, third-party code, content and licensing. | undefined |

## 3. Predicate evaluation protocol

For each packet, record each clause as MET, NOT_MET or UNKNOWN, with an artifact citation and exact revision. ACCEPTED_FOR_SCOPE is permitted only when every clause within that narrow proposition and all provenance/reviewer requirements pass. Otherwise use REJECTED, INCOMPLETE, BLOCKED or INCONCLUSIVE.

Never substitute product intent for owner approval, platform guarantee for application enforcement, symbolic capacity for enforced maxima, worker completion for callback/reader quiescence, or serialization completion for durable commit.

## 4. Cross-cutting prerequisites and stop conditions

1. Resolve upstream owner/legal receipts before relying on downstream framework, target or support assumptions.
2. Pin minimum macOS target and exact SDK/API scope before platform-lifecycle acceptance.
3. Resolve build-foundation ownership before C-class implementation-conformance claims span branches.
4. Keep opaque decoder/private workspace explicitly unknown until A/C evidence bounds it.
5. Keep M-class predicates blocked until explicit measurement authorization; Q-P10 reference-machine approval alone does not authorize a benchmark.
6. Keep Q-T12, AC-AUD-028 and multiple-open-document policy owner-gated; infer no default.
7. Preserve AU/VST3 product scope under DEC-004/026 while host-specific research and implementation remain deferred under DEC-043.

## 5. Consistency checks

- Exactly 30 EVID rows were read from the controlling manifest and instantiated once.
- No EVID label, fixture, acceptance criterion or readiness criterion was added.
- Existing dispositions are reproduced, not promoted.
- DECISIONS_LOG is not modified.
- Documentary readiness remains 7/66 and R1 traceability remains 124/124; these are documentary baselines, not execution results.
- No framework, deployment target, API/ABI, executor, synchronization primitive, numeric capacity, codec, owner policy or legal conclusion is selected.
- No tests, benchmark, hardware test, process-memory measurement, DSP, Plugin Shell, UI, AU/VST3 host work or Phase 5 execution is performed or authorized.

## 6. Next work

Reconcile each instantiated predicate with exact source IDs and revisions in the Source Authority & Revision Crosswalk; identify which packets can be acquired without owner/platform/measurement authorization. Do not acquire evidence or close claims during that reconciliation.