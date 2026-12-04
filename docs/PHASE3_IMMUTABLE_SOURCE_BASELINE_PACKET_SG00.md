# Phase 3 — Immutable Source Baseline Packet (SG-00)

**Reviewed:** 2026-12-03  
**Repository:** `marentz120/granular-synth`  
**PR:** [#6 — Phase 3: architecture audit and decision proposals](https://github.com/marentz120/granular-synth/pull/6)  
**PR state at review:** open, Draft, unmerged  
**Base:** `main` @ `8229c15d457c05eb85f2d93093ad9ee418b9842a`  
**Head branch:** `phase3/architecture-completion-audit`  
**Immutable reviewed head:** `1516c44871fffe51470306fce72dad8b17671ec0`

## 1. Purpose and boundary

This packet pins the exact repository commit and the controlling documentary sources read at that commit. It supersedes no historical snapshot: earlier manifests and crosswalks retain their creation-time SHAs. This is a provenance snapshot, not an owner receipt, implementation approval, test result, finite-capacity proof, or readiness closure.

Active execution remains macOS Standalone R1 under DEC-043. AU/VST3 remain approved product formats under DEC-004/026, but host-specific engineering and research remain deferred until the owner-approved Standalone readiness gate. No code, DSP, Plugin Shell, benchmark, hardware test, Phase 5 work, rebase, or merge is authorized by this packet.

## 2. Immutable source registry

All file blob SHAs below were fetched from the same PR head commit `1516c44871fffe51470306fce72dad8b17671ec0`:

| Source | Repository path | Blob SHA | Bytes |
|---|---|---|---:|
| S-01 | `docs/DECISIONS_LOG.md` | `967a29083b3760f34bb5e46d15dcb659d4c2194e` | 13932 |
| S-02 | `docs/R1_PRODUCT_SPECIFICATION.md` | `b963facb75edccc229f21f6f895898bb8fa82c9d` | 12175 |
| S-03 | `docs/PHASE3_STANDALONE_ARCHITECTURE_READINESS_GATE.md` | `3e8c79f668470e1e92aff529cdc7b8b821424a4c` | 74232 |
| S-04 | `docs/PHASE3_ARCHITECTURE_TRACEABILITY.md` | `77a90bcf51eaf022cd00a36cbb2c89b07e12b876` | 118650 |
| S-05 | `docs/PHASE3_CLAIM_EVIDENCE_ARTIFACT_MANIFEST_AND_CLOSURE_CHECKLIST.md` | `25ed1ddfc9f4d3ae6f35e6eeebf30fdc30a64aea` | 19845 |
| S-06 | `docs/PHASE3_EVIDENCE_ARTIFACT_SOURCE_AUTHORITY_AND_REVISION_CROSSWALK.md` | `d8466fcbd5ede5d717d89c14b2f89fa88aee060e` | 39868 |
| S-07 | `docs/PHASE3_INTERFACE_CONTRACTS.md` | `99d9386075b1ccbe735318248846f425c6c0f0d3` | 94286 |
| S-08 | `docs/PHASE3_STANDALONE_CLOSURE_DOSSIER.md` | `d58dd825e1477498324127efdd143a285ecd2367` | 21193 |

The commit SHA pins the repository tree; each blob SHA pins the exact bytes of the corresponding source file. Blob identity is not approval or evidence of execution.

## 3. Reconciliation checks

- PR #6 head returned by GitHub: `1516c44871fffe51470306fce72dad8b17671ec0`; it matches the branch ref head read during this run.
- DECISIONS_LOG blob SHA: `967a29083b3760f34bb5e46d15dcb659d4c2194e`; unchanged from the previously recorded approved-decision baseline `967a29083b3760f34bb5e46d15dcb659d4c2194e`.
- R1 Product Specification blob SHA: `b963facb75edccc229f21f6f895898bb8fa82c9d`.
- Readiness Gate blob SHA: `3e8c79f668470e1e92aff529cdc7b8b821424a4c`; it contains the SG-00…SG-11 gate model and distinguishes Documented, Decision-ready, Approved, Implemented and Verified.
- Architecture Traceability blob SHA: `77a90bcf51eaf022cd00a36cbb2c89b07e12b876`; the document describes a 124-row architecture mapping and explicitly states that mapping is not implementation or test evidence. The traceability table groups requirements by area rather than emitting one `REQ-*` row per requirement. Its 14 area counts sum to 124 (4+8+20+5+4+9+16+9+9+7+4+9+7+13); this verifies the document's stated inventory arithmetic, not 124 individual link targets or semantic referential integrity.
- Claim/Evidence Manifest blob SHA: `25ed1ddfc9f4d3ae6f35e6eeebf30fdc30a64aea`; 30 distinct named EVID labels found by lexical scan (excluding the generic word `EVIDENCE`; not a claim-closure result).
- Interface Contracts blob SHA: `99d9386075b1ccbe735318248846f425c6c0f0d3`; status remains proposed contracts, not approved public API or implementation.
- Closure Dossier blob SHA: `d58dd825e1477498324127efdd143a285ecd2367`; current disposition keeps unresolved owner/platform/capacity/durability evidence open.

## 4. CI and verification evidence boundary

For exact head `1516c44871fffe51470306fce72dad8b17671ec0`, the GitHub commit-workflow-runs query for `pull_request` returned **zero workflow runs**, and the combined commit-status query returned **zero status entries** at review time. Therefore this packet makes no claim that CI is green, red, or even executed for this exact head. Historical CI on other commits is not substituted.

No tests were executed in this run. No benchmark or hardware test was run.

## 5. Product-decision consistency

- DEC-043 Standalone-first execution boundary is preserved.
- DEC-004/026 product-format scope is not rewritten: AU/VST3 remain product targets, with host work deferred.
- DEC-025/042 persistence and product semantics remain governed by the decision register; this packet creates no new policy.
- No framework, minimum macOS target, device-support promise, numeric memory/CPU capacity, parameter-registry final count, global-Freeze mixed-result policy, or multiple-open-document policy is inferred.

## 6. Readiness and traceability disposition

The controlling PR description and gate snapshot report **7/66 documentary readiness** and **124/124 R1 traceability links**. These are recorded documentation metrics only. This run did not independently re-execute a complete 124-row referential audit and does not convert links into passing tests. No SG gate is newly closed.

## 7. Next work

1. Perform a deterministic referential audit of all 124 requirement rows against the current traceability table and acceptance/release-gate targets, recording per-row results and source SHA.
2. Reconcile the current SG gate checklist against the closure dossier and owner-decision dependency matrix without changing owner decisions.
3. Keep exact-head CI absence visible; obtain CI only through the repository's normal authorized workflow path.
4. Continue source-symbol evidence mapping for admission, reader leases, callback quiescence, retirement credits and shutdown; distinguish declaration, local enforcement, tests and independent verification.

**Open blockers remain:** Q-T01, Q-T03, Q-T04, Q-T07, Q-T12, Q-T15, Q-T16, Q-T17, AC-AUD-028, multiple-open-document policy, and the A0 versus Milestone A build-line disposition where applicable.

---
Generated as a documentary-only SG-00 provenance artifact. No product or engineering decision is made here.
