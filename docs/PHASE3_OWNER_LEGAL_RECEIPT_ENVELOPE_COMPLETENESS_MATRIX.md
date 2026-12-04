# Phase 3 — Owner/Legal Receipt-Envelope Completeness Matrix

**Status:** documentary preparation only  
**Date:** 2026-12-03  
**Authority:** PR #6 architecture/decision workstream  
**Readiness effect:** none; the recorded documentary snapshot remains 7/66 and R1 traceability remains 124/124.

## 1. Purpose and boundary

The Evidence Artifact Source, Authority & Revision Crosswalk §12.2 identifies a bounded next task: prepare receipt envelopes for six already-known owner/legal inputs. This matrix makes each envelope complete enough to accept, reject, or mark incomplete without deciding the underlying question.

A receipt is evidence of an authorized decision, not a proposal, silence, a PR comment by an unknown authority, or an inferred preference. No option is selected here. No owner/legal approval, target selection, measurement authorization, implementation authorization, or readiness-gate closure is created.

## 2. Receipt completeness rules

A receipt is **Accepted** only when all applicable fields below are present and internally consistent:

1. Stable decision/question ID and exact document revision being answered.
2. Named decision authority and an attributable approval record.
3. The exact question and selected option, or explicit free-form decision.
4. Scope, exclusions, effective date, and any conditions.
5. Explicit confirmation that the decision does not approve downstream items not named in the receipt.
6. Evidence pointer (PR comment, signed record, or other repository-authorized source) and immutable revision/URL.
7. Downstream claim IDs the receipt is intended to unblock.

A receipt is **Incomplete** if any required field is absent. It is **Rejected** if the responder lacks authority, answers a different revision/question, contradicts an approved decision, or silently expands scope. An incomplete/rejected receipt does not change any gate.

## 3. Envelope matrix

| Envelope | Exact input required | Authority / admissible evidence | Scope and exclusions that must be explicit | Downstream claims blocked until accepted |
|---|---|---|---|---|
| OWN-01 — Commercial / legal / IP (Q-P03, Q-L04 and linked legal-IP questions) | Commercial-use intent and permitted distribution; licensing/IP review disposition; any required restrictions or remediation; exact reviewed dependency/source set and revision | Product owner for commercial intent; qualified legal/IP authority for legal conclusions. Separate attributable receipts are required where authorities differ; an owner statement cannot substitute for legal advice | Must distinguish personal/internal use from commercial distribution; identify product, source/dependency scope and distribution model. Does not approve framework choice, implementation, third-party license compliance beyond the reviewed set, or release | Commercial-use assumptions; dependency/framework eligibility; license/IP closure; release/distribution claims |
| OWN-02 — Supported macOS target (Q-T03) | Minimum macOS version, supported CPU architectures, SDK/toolchain baseline, and any explicitly excluded combinations | Product owner approval for support policy, backed by engineering feasibility evidence for the exact proposed target | Must state minimum OS and architecture set separately; identify Intel/Apple Silicon/Universal policy. Does not prove device compatibility, performance, CI coverage, or audio-device support | Target-specific API/SDK selection; platform compatibility claims; target-scoped callback/API fence acquisition |
| OWN-03 — Reference-machine identity only (Q-P10) | Exact reference-machine identity and configuration intended for future measurement planning | Owner approval of the machine identity; machine inventory/evidence must identify model, CPU, memory, OS and relevant audio interface if known | Identity only. Explicitly does **not** authorize benchmark, profiling, process-memory measurement, acceptance thresholds, or claim that the machine is representative | Reference-machine identity field only; no Q-T07 capacity or performance claim is unblocked |
| OWN-04 — Parameter inventory semantics (Q-T12) | Row-level disposition of open parameter candidates and semantics: identity, scope, units, default/range/taper where applicable, persistence, modulation/MIDI eligibility, aliases/derived values, and Sampler Position treatment | Product owner for product semantics; technical owner may document consequences but cannot infer missing product behavior | Must preserve approved R1 scope and distinguish descriptor identity from controller aliases, expanded instances and host-facing IDs. Does not approve numeric AU/VST3 IDs, host automation exposure, or implementation | Canonical parameter registry; final unique descriptor/target counts; parameter API/serialization and future host mapping claims |
| OWN-05 — Global Freeze mixed-result policy (AC-AUD-028) | Explicit choice for a preparation result where one or more of the four Freeze participants fail: all-or-nothing versus successful-subset publication, plus failure visibility/retry semantics if specified | Product owner; receipt must reference DEC-042 and the exact Freeze transaction revision | Must preserve DEC-042 Source Snapshot behavior and the single logical publication boundary. Does not set numeric memory/capture limits or authorize implementation | Global Freeze transaction policy; participant publication/recovery oracle; corresponding acceptance fixture disposition |
| OWN-06 — Multiple-open-document policy | Explicit supported policy for opening/restoring another project while one or more documents are open, including save/dirty-state, resource overlap and failure behavior | Product owner; engineering may provide impact analysis but cannot select user-visible behavior | Must define whether multiple documents are supported, constrained, or rejected, and the user-visible transition. Does not establish numeric concurrency capacity or imply that current memory admission can support the chosen policy | Document-session cardinality assumptions; restore/open overlap scenarios; associated admission and lifecycle acceptance claims |

## 4. Cross-envelope dependencies and non-substitution

- OWN-01 legal/IP disposition cannot be inferred from a successful build or from a dependency manifest alone.
- OWN-02 target selection is a prerequisite for target-specific API evidence, but does not itself prove API callback quiescence.
- OWN-03 identifies a machine only. Measurement remains unauthorized until a separate explicit measurement authorization defines workload, method, limits and evidence handling.
- OWN-04 must be reconciled with the approved R1 product specification and DECISIONS_LOG; it cannot silently create public/host parameter IDs.
- OWN-05 is constrained by DEC-042. The receipt resolves only the mixed-result transaction policy left open by AC-AUD-028.
- OWN-06 changes workload/concurrency assumptions and therefore feeds the admission envelope; it cannot be converted into a numeric maximum without separate evidence and approval.

No envelope may be used as a substitute for another. A receipt for one row unblocks only the claims listed for that row and only after downstream evidence is independently supplied.

## 5. Acceptance/rejection checklist

For each submitted receipt, record:

- [ ] Correct envelope ID and question revision
- [ ] Correct decision authority
- [ ] Explicit selected option/decision
- [ ] Scope and exclusions stated
- [ ] No conflict with DEC-025/028/039/040/042/043 or approved R1 requirements
- [ ] Evidence pointer and immutable revision captured
- [ ] Downstream claim IDs explicitly named
- [ ] Independent reviewer confirms no unauthorized inference

Disposition: **NOT RECEIVED / NOT REVIEWED** for all six envelopes as of this document. This is a repository-state classification, not a claim about private communications.

## 6. Consistency and execution guardrails

- DECISIONS_LOG.md is not modified by this artifact.
- DEC-043 remains controlling: Standalone is the active engineering workstream; AU/VST3 host engineering/research remains deferred. This does not change the approved R1 product-format scope in DEC-004/026.
- DEC-042 remains the approved Freeze product behavior; only AC-AUD-028's mixed-result preparation policy remains owner-gated.
- R1 acceptance/release-gate traceability remains 124/124 links; links are not executed tests.
- Documentary readiness remains 7/66; this matrix closes no criterion.
- No code, DSP, Plugin Shell, UI, AU/VST3 host implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution, release, rebase or merge is included or authorized.

## 7. Next bounded action

When a receipt is actually supplied, validate it against §2 and the relevant row in §3, then update only the affected decision/evidence register and downstream cross-references. Until then, continue with non-owner-blocked source/document consistency work; do not manufacture a decision or repeatedly re-ask an already specified question.
