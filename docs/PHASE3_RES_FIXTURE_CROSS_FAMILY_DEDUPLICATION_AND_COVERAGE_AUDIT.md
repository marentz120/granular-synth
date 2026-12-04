# Phase 3 — RES Fixture Cross-Family Deduplication and Coverage Audit

**Date:** 2026-12-01  
**Status:** Documentary inventory and test-design normalization only. No fixture executed and no readiness gate closed.  
**Scope:** macOS Standalone under DEC-043. AU/VST3 host-specific fixtures remain deferred.  
**Authority:** DEC-025, DEC-028, DEC-039, DEC-040, DEC-042, DEC-043; current README fixture inventory; State/Cut Cell-to-Oracle Traceability; Conditional Claim Oracle Ownership Crosswalk; Recovery-to-Release Predicate Consistency Audit; Phase 5 Test Design Backlog.

## 1. Audit objective and evidence boundary

The repository contains multiple planned RES-* families that exercise related lifecycle boundaries at different abstraction levels. Reusing similar stimulus is not itself duplication: a state/cut cell, a domain contract fixture, and a release-predicate oracle may assert different claims and require different evidence.

This audit defines a normalization rule so future test design does not multiply equivalent cases or silently merge distinct claims. The inventory is derived from the current documentation index and the named crosswalks; it is not a claim that every underlying fixture row was independently re-executed or exhaustively inspected.

## 2. Canonical coverage dimensions

Every planned fixture should be represented by this tuple before it is counted as unique:

`(operation, state, failureCut, boundary, identity, retainedObject, predicate, evidenceAuthority, expectedDisposition)`

Where:
- **operation/state/failureCut** identify the scenario and the point at which it fails;
- **boundary** identifies the producer, callback, worker, consumer, reader, persistence or shutdown boundary;
- **identity** pins root/generation/operation/resource/attempt/destination as applicable;
- **retainedObject** distinguishes physical payload from logical records and obligations;
- **predicate** names the exact claim being asserted;
- **evidenceAuthority** distinguishes deterministic model oracle from platform/API, capacity, persistence or owner evidence;
- **expectedDisposition** is a fail-closed result such as retain, quarantine, reject, reconcile or release.

Two fixtures are candidates for deduplication only when all applicable tuple fields and the asserted claim are equivalent. Shared stimulus with different identities, release predicates or evidence authorities remains separate coverage.

## 3. Cross-family inventory and overlap classification

| Family / inventory | Primary coverage level | Overlap that must not be mistaken for duplication |
|---|---|---|
| RES-FSC-01…18; 14 states × FC-0…FC-6 | Feasible state/failure-cut coverage | Scenario reachability and incremental recovery vector |
| RES-CELL subcases (96 planned) | Cell-level oracle traceability | Claim-level decomposition for conditional cells |
| RES-REG-01…10 | Callback registration rollover | External no-future-entry, anchor drain, payload/consumer/reader separation |
| RES-CTX-01…14 | Callback context reclamation | Linearizable payload admission/seal and distinct anchor lifetime |
| RES-DOMAIN-01…12 | Per-domain callback admission boundaries | API-specific producer boundary and evidence requirements |
| RES-QUIESCE-01…15; RES-FENCE-01…13 | Platform/executor and worker fence evidence | External API guarantee versus deterministic model state |
| RES-QUAR (12 planned); RES-SHUT (18); RES-CLOSE (12); RES-MAN (12) | Failure retention and shutdown closure | Quarantine disposition, aggregate close DAG, accepted-set seal and reservation manifest |
| RES-XFER-01…14; RES-DOMOWN-01…16 | Ownership transfer and persistent-resource lifecycle | Transfer identity/receipt versus domain-specific owner lifecycle |
| RES-WFG (16); RES-COMP (16); RES-PCC (12); RES-COEX (18) | Ordering, completion and record lifetime | Deadlock graph, terminal result ownership, producer/consumer capacity and physical-slot coexistence |
| RES-GVEC-01…26; RES-CAPOWN (12); RES-PRE (14); RES-IDP (18) | Capacity-vector, owner and admission coverage | Component completeness, semantic ownership, pre-side-effect enforcement and identity propagation |
| RES-GEN (16); RES-RLG (18); RES-XACT (18) | Generation and transaction rollover | Namespace authority, cross-namespace partial activation and recovery |
| RES-CUT (18); RES-FCE (16); RES-OPFC (18) | Failure-cut provenance and per-operation recovery | Dependency graph, evidence provenance and operation-specific reachability |

The family ranges above are inventory labels from the indexed design documents. They are not additive counts of unique tests. In particular, RES-FSC, RES-CELL and the 39 conditional-cell descriptors are related layers of the same scenario model, not three independent scenario populations.

## 4. Canonical ownership rules

1. **Scenario owner:** the state/cut catalog owns whether a scenario is feasible, conditional or not applicable.
2. **Claim owner:** the conditional-claim crosswalk owns the semantic claim and exact release predicate.
3. **Boundary owner:** the relevant domain/callback/worker contract owns admission, fencing and quiescence semantics.
4. **Capacity owner:** Resource Coordinator and the capacity ownership register own the relevant byte/non-byte reservation dimension; domain owners supply their own enforcement and release evidence.
5. **Evidence authority:** the source-authority crosswalk owns provenance/revision pinning. A deterministic model oracle cannot substitute for platform, measured-capacity, persistence or owner evidence.
6. **Execution status:** planned fixture descriptions remain planned until a separately authorized execution artifact records exact source revision, environment, result and claim-level evidence.

No family may mark another family's claim PASS merely because it reuses the same stimulus.

## 5. Deduplication decisions

| Pattern | Disposition | Reason |
|---|---|---|
| Same state/cut and same predicate repeated under multiple family names | Candidate for one canonical scenario with family-specific claim links | Avoid duplicate stimulus while retaining each claim mapping |
| Same stimulus, different object identity (anchor vs payload; worker vs reader; producer vs consumer) | Keep distinct assertions | Independent lifetimes and release authority |
| Same scenario, deterministic oracle plus external API evidence | Keep as separate evidence items under one scenario | Model correctness does not prove platform behavior |
| Same scenario, byte capacity plus record/slot capacity | Keep separate dimensions | Physical bytes and logical/non-byte capacity are not interchangeable |
| Same failure cut, different operation or participant set | Keep distinct | Reachability, partial commit and recovery obligations differ |
| Conditional cell lacking prerequisites | Keep descriptor; mark NOT_APPLICABLE for that run | Not a pass and not a deleted test |
| Owner-gated Global Freeze outcome | Retain policy-neutral structural assertions; keep behavior-dependent outcome blocked | AC-AUD-028 remains unresolved |

No fixture IDs are deleted, renumbered or declared equivalent in this audit. Any future consolidation must preserve a many-to-many mapping from canonical scenario to all applicable RES keys and R1/claim references.

## 6. Minimum normalized fixture record

Each future fixture record should include:
- canonical scenario key and all legacy RES aliases;
- source commit and source blob SHAs actually used;
- operation, state, failure cut and preconditions;
- exact root/generation/operation/resource/attempt/destination identities;
- semantic claim owner and exact release predicate;
- expected disposition and exact-once ledger effect;
- evidence class: deterministic model, platform/API, enforced capacity, persistence, measurement or owner approval;
- status: PLANNED, BLOCKED, ELIGIBLE, RUNNING, PASS, FAIL, INCONCLUSIVE or NOT_APPLICABLE;
- explicit statement of what the result does not prove.

A missing prerequisite is NOT_APPLICABLE for that run; missing authority/evidence is BLOCKED; uncertainty is INCONCLUSIVE. None is PASS.

## 7. Residual coverage risks

- The indexed fixture families are extensive, but no executed coverage report exists in this audit.
- The cross-product's 96 planned conditional subcases are traceability descriptors, not 96 executed tests.
- Q-T07 finite enforced byte/non-byte maxima and quarantine/recovery headroom remain open.
- Q-T15 durability and recovery evidence remain open.
- Q-T16 decoder-private workspace and active-call lifecycle remain open.
- Q-T17 selected-target callback no-future-entry and in-flight return evidence remain open.
- Q-T01/Q-T03 framework/executor and supported macOS target remain open.
- AC-AUD-028 Global Freeze mixed-result policy remains owner-gated; multiple-open-document and unresolved-anchor process-exit policy remain open.

## 8. Decision and scope consistency

DEC-025 recording-buffer and external-library-sample semantics are unchanged. DEC-042 Source Snapshot Freeze behavior is unchanged; this audit does not infer the mixed-result preparation policy. DEC-043 keeps active execution Standalone-first. DEC-004/026 continue to approve AU/VST3 as product formats, while host-specific engineering remains deferred.

The documented baseline remains 7/66 Standalone readiness criteria and 124/124 R1 traceability links. Neither count changes. This document adds no formal acceptance ID, implementation symbol, API/ABI, numeric maximum or readiness completion.

No source code, DSP, Plugin Shell, UI, AU/VST3 host research/implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or merge is authorized or performed.
