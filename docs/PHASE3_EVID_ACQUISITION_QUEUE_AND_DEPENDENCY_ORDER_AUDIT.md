# Phase 3 — EVID Acquisition Queue & Dependency Order Audit

**Date:** 2026-12-02  
**Status:** Documentary scheduling and dependency audit only. No evidence was acquired, no test/measurement was run, no claim was accepted and no gate was closed.  
**Scope:** Existing 30 EVID labels and existing Q-T/SG/owner gates only; no new identifiers or decisions.  
**Authority:** The controlling EVID manifest, source-authority/revision crosswalk, packet-readiness protocol, packet-to-claim predicates and Standalone gate dependency matrix remain normative.

## 1. Finding

The acquisition protocol and the per-label predicates are now defined, but the next operational risk is starting acquisition in an order that cannot produce an admissible claim. This queue orders work by prerequisite and authority, not by convenience. It distinguishes **document preparation**, **owner decision**, **platform acquisition**, **implementation/enforcement evidence**, and **authorized measurement**. A queue position is not permission to perform the activity.

The current source snapshot is the PR branch at the time this audit was prepared. Individual source revisions must be pinned again when a packet is actually acquired; historical SHA tables are not silently rewritten.

## 2. Queue states

| State | Meaning | Permitted action |
|---|---|---|
| READY-DOCUMENTARY | Existing source and predicate are sufficient to prepare a packet template | Prepare fields/checklist only |
| OWNER-BLOCKED | Explicit owner/legal receipt is a hard predecessor | Wait for attributable receipt |
| PLATFORM-BLOCKED | Target/API/SDK must be pinned before the claim can be acquired | Continue source research only; no platform claim |
| STACK-BLOCKED | Implementation-stack authority/branch relationship is unresolved | No enforcement claim or integration |
| AUTHORIZATION-BLOCKED | Separate written authorization is required | Do not run build/test/spike/benchmark/hardware activity outside current scope |
| DEFERRED | Outside active Standalone work under approved decisions | Retain as reference; do not schedule as active work |

These states describe acquisition eligibility, not pass/fail or gate completion.

## 3. Ordered acquisition queue

| Order | Existing EVID / claim family | Required predecessor | Next admissible artifact | Current state |
|---:|---|---|---|---|
| 0 | EVID-SG00-BASELINE; EVID-AUVST3-DEFERRED-SCOPE | Current approved decisions and immutable source snapshot | Documentary baseline packet: decision revision, active scope, 124/124 link report, explicit non-authorization boundary | READY-DOCUMENTARY; owner readiness authorization remains separate |
| 1 | EVID-QT01-LICENSING; EVID-LEGAL-IP | Q-P03 commercial/distribution intent; Q-L04 and qualified legal review | Attributable owner/legal receipt with exact entity, distribution scope and reviewed licence/IP disposition | OWNER-BLOCKED |
| 2 | EVID-QT03-TARGET; EVID-QP10-REFERENCE-MACHINE | Owner-approved minimum OS/architecture promise; separate reference-machine decision | Target receipt and machine receipt as distinct packets; exact OS/architecture/SDK/toolchain fields | OWNER-BLOCKED; machine approval does not authorize measurement |
| 3 | EVID-QT12-PARAMETER-REGISTRY | Complete semantic inventory and owner review of aliases, composite scope, Sampler Position, metadata and persistence | Signed registry review packet with four independently reconciled counts | OWNER-BLOCKED |
| 4 | EVID-AC-AUD-028-FREEZE; EVID-ROOT-MULTIDOC-POLICY | Explicit owner choices for mixed-result Freeze and simultaneous open documents | Two separate decision receipts; neither choice may be inferred from architecture | OWNER-BLOCKED |
| 5 | EVID-QT16-DECODER; EVID-SG02-DEVICE-LIFECYCLE; EVID-SG06-MIDI-LIFECYCLE; EVID-SG01-SHUTDOWN | Approved target and exact API/SDK scope | A-class immutable API/SDK/header packet, recording only explicitly documented semantics and omissions | PLATFORM-BLOCKED |
| 6 | EVID-QT15-PERSISTENCE | DEC-025/042 payload semantics plus owner-approved container/schema/codec/migration choices; Q-T12 mapping; multi-document policy | Decision packet first, then schema/migration design packet; durability evidence later | OWNER-BLOCKED for choices; C/M evidence not eligible yet |
| 7 | EVID-QT02-CORE-BOUNDARY; EVID-QT09-RT-TOOLCHAIN; EVID-SG10-INTERFACE-TRACE | Authorized implementation branch/stack and pinned toolchain; public interface contract | Exact source/build/configuration packet with enforcement point and reproducible output | STACK-BLOCKED / AUTHORIZATION-BLOCKED |
| 8 | EVID-QT05-AGGREGATE-MEMORY; EVID-QT06-WINDOW-LIFETIME; EVID-QT07-RESOURCE-CAPACITY | Q-T05/Q-T06 symbolic model; target/device envelope; Freeze and multi-document decisions; finite implementation maxima | C-class pre-boundary enforcement packet per dimension, including saturation and identity-specific release receipt | STACK-BLOCKED; finite maxima not established |
| 9 | EVID-QT04-RATE-QUALITY; EVID-QT13-MODULATION; EVID-QT14-INTERPOLATION; EVID-QT17-DEVICE-MATRIX | Approved target/API and implementation; exact workload; Q-P10 where measurement is relevant | Deterministic conformance artifacts first; M-class results only after explicit measurement authorization | PLATFORM/STACK/AUTHORIZATION-BLOCKED |
| 10 | EVID-QT08-RENDER-CPU; EVID-QT05 process-memory portion; EVID-QT07 measured portion | Q-P10 reference machine plus separate explicit measurement authorization and approved workload | Raw M-class measurement packet with environment, repetitions, raw data, digest and reviewer | AUTHORIZATION-BLOCKED; no benchmark authorized |
| 11 | EVID-SG11-REPRODUCIBLE-TEST | Separate Phase 5/harness authorization and implementation/build identity | Immutable test-result packet with seed, fixture revision, raw logs, hashes and independent reviewer | AUTHORIZATION-BLOCKED |
| 12 | EVID-QT10-SPECTRAL-DEFER; EVID-QT11-SPECTRAL-WINDOW; EVID-QP09-HOST-CERTIFICATION | Explicit scope reopening / later host phase | No active acquisition; preserve deferral receipt | DEFERRED |

## 4. Parallel work that is safe now

The following work does not require owner choices or execution authorization, provided it remains documentary:

- Re-pin current source and blob revisions at packet-acquisition time.
- Prepare blank packet envelopes for the 30 existing EVID labels.
- Review source authority and ensure each proposition has the correct P/A/C/M/O class.
- Refine deterministic, non-executed acceptance predicates and traceability links.
- Maintain the Standalone-only boundary and identify stale references to deferred AU/VST3 host work.
- Record missing prerequisites as BLOCKED rather than fabricating an artifact or assigning a default.

## 5. Hard sequencing rules

1. Owner/legal receipts precede any dependent framework, target, support, policy or licence claim.
2. Target and exact API/SDK scope precede target-specific platform assertions.
3. A-class API semantics and C-class application enforcement are separate packets; neither substitutes for the other.
4. A finite symbolic capacity equation is not C-class enforcement evidence. Enforcement must be observed at the pre-side-effect boundary and under saturation.
5. Q-P10 machine approval and measurement authorization are distinct. Neither the current PR nor this audit authorizes benchmarks, hardware tests or process-memory measurements.
6. A build/test authorization is separate from an architecture document or PR review. Planned fixtures remain unexecuted.
7. A packet may be accepted for a narrow proposition while the parent EVID remains blocked by another required authority class.
8. Deferred AU/VST3 host work must not enter the active queue before the owner-approved Standalone readiness gate, consistent with DEC-043.

## 6. Immediate next action

The highest-value next action is **documentary packet-envelope preparation for the owner-blocked decisions**, not technical acquisition:

- Q-P03/Q-L04 and legal/IP;
- Q-T03 minimum macOS/architecture target;
- Q-P10 reference-machine identity (without measurement authorization);
- Q-T12 final parameter-registry review;
- AC-AUD-028 Global Freeze mixed-result policy;
- multiple-open-document policy.

Each receipt must state the exact question, selected option, scope, exclusions, approving authority and effective date. Until then, downstream packets remain blocked. No default is selected by this queue.

## 7. Consistency and non-authorization

- DEC-025/042 payload and Freeze semantics are unchanged; AC-AUD-028 remains owner-gated.
- DEC-043 Standalone-first sequencing is unchanged. AU/VST3 remain approved product formats under DEC-004/026, but host-specific work stays deferred.
- Documentary readiness remains **7/66** and R1 traceability remains **124/124**. Neither is advanced by this queue.
- No EVID, RES, REQ, AC, Q-T or SG identifier is created, renumbered or closed.
- No framework, macOS target, API, executor, synchronization primitive, numeric capacity, decoder, container, codec or owner policy is selected.
- No code, DSP, Plugin Shell, UI, AU/VST3 host research/implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or merge is performed or authorized.
