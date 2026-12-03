# Phase 3 — SG-00 Follow-up: Exact-Head Referential Integrity and Revision Audit

**Reviewed:** 2026-12-03  
**Repository:** `marentz120/granular-synth`  
**PR:** [#6 — Phase 3: architecture audit and decision proposals](https://github.com/marentz120/granular-synth/pull/6)  
**Reviewed PR head:** `279d8844dd6e0600c0dcf99058b1e628ed40ded2`  
**Base:** `main` @ `8229c15d457c05eb85f2d93093ad9ee418b9842a`  
**Status:** Documentary provenance and cross-reference audit only. No implementation, test pass, owner approval or readiness closure is claimed.

## 1. Why this follow-up exists

The prior SG-00 packet pins PR #6 at `1516c44871fffe51470306fce72dad8b17671ec0`. PR #6 has since advanced to `279d8844dd6e0600c0dcf99058b1e628ed40ded2`. The old packet remains a valid historical snapshot; it must not be silently relabelled as the current head.

This follow-up pins the controlling sources actually fetched at the newer exact head. The commit identifies the complete repository tree; the blob SHAs below identify the exact bytes reviewed.

## 2. Exact-head source registry

| Source | Path | Blob SHA | Bytes |
|---|---|---|---:|
| Decisions | `docs/DECISIONS_LOG.md` | `967a29083b3760f34bb5e46d15dcb659d4c2194e` | 13,932 |
| Architecture traceability | `docs/PHASE3_ARCHITECTURE_TRACEABILITY.md` | `77a90bcf51eaf022cd00a36cbb2c89b07e12b876` | 118,650 |
| Standalone readiness gate | `docs/PHASE3_STANDALONE_ARCHITECTURE_READINESS_GATE.md` | `3e8c79f668470e1e92aff529cdc7b8b821424a4c` | 74,232 |
| Claim/evidence manifest | `docs/PHASE3_CLAIM_EVIDENCE_ARTIFACT_MANIFEST_AND_CLOSURE_CHECKLIST.md` | `25ed1ddfc9f4d3ae6f35e6eeebf30fdc30a64aea` | 19,845 |
| Evidence authority crosswalk | `docs/PHASE3_EVIDENCE_ARTIFACT_SOURCE_AUTHORITY_AND_REVISION_CROSSWALK.md` | `d8466fcbd5ede5d717d89c14b2f89fa88aee060e` | 39,868 |
| API symbol traceability | `docs/PHASE3_API_SYMBOL_TRACEABILITY.md` | `5a7ed545d222111c2a2ca55d53690b6016ccd845` | 4,561 |
| Prior SG-00 packet | `docs/PHASE3_IMMUTABLE_SOURCE_BASELINE_PACKET_SG00.md` | `d9f93a88becd44aa7ffe3ea4c405d5771f573e49` | 6,518 |

## 3. Referential-integrity findings

### 3.1 R1 requirement inventory

The architecture traceability document explicitly enumerates 14 requirement areas and reports a total of 124 mapped R1 rows:

| Area | Count |
|---|---:|
| PLT | 4 |
| ARC | 8 |
| GRN | 20 |
| CHD | 5 |
| SMP | 4 |
| VOI | 9 |
| SMG | 16 |
| MOD | 9 |
| SEQ | 9 |
| MID | 7 |
| FX | 4 |
| PRS | 9 |
| UI | 7 |
| NFR | 13 |
| **Total** | **124** |

The source itself labels this an initial architecture mapping, not implementation or test evidence. This audit verifies the published inventory arithmetic and source identity; it does **not** independently resolve every individual requirement ID against the full requirements source, nor does it prove that every linked contract, test and gate exists or passes. Therefore “124/124” remains a documentary mapping count, not a completed acceptance-criteria execution count.

### 3.2 Evidence labels

The controlling manifest is described by the authority crosswalk as containing 30 distinct EVID labels. EVID labels are documentary tracking labels only; they are not requirements, acceptance criteria, fixtures, runtime IDs or readiness criteria. Presence/uniqueness does not establish evidence sufficiency or claim closure.

### 3.3 Gate state semantics

The readiness gate defines distinct states: Documented, Decision-ready, Approved, Implemented and Verified. A gate closes only at its required state. A written architecture or planned fixture cannot be promoted to implementation or verification.

## 4. Revision drift and source authority

The earlier SG-00 packet remains pinned to commit `1516c44871fffe51470306fce72dad8b17671ec0`. This follow-up is pinned to `279d8844dd6e0600c0dcf99058b1e628ed40ded2`. These are two separate immutable snapshots, not competing claims about one revision.

At the reviewed head:
- `DECISIONS_LOG.md` is byte-identical to the prior packet's recorded blob SHA.
- Architecture traceability, readiness, evidence manifest and authority crosswalk are pinned to their current blobs in §2.
- The evidence crosswalk retains its own reviewed historical source snapshot in its body; that historical date/head must not be confused with this follow-up's current review head.
- No owner/legal receipt is inferred from a prepared receipt envelope.

## 5. Product-decision consistency

The current Decisions Log keeps DEC-004 approved for macOS Standalone, AU and VST3 product formats, while DEC-043 approves Standalone-first execution and defers AU/VST3 host engineering/research until the owner-approved Standalone readiness gate. These are compatible: product-format scope is not erased by sequencing.

This audit makes no framework selection, minimum macOS decision, parameter-ID commitment, memory/capacity budget, audio-device support promise or mixed Freeze failure-policy decision. Those remain open where the source records them as open.

## 6. AU/VST3, threading and memory boundary

The API symbol traceability file describes candidate AU/VST3 evidence operations. Candidate operation names are not production API/ABI commitments and do not authorize host implementation. Under DEC-043, host-specific engineering remains deferred.

For real-time and lifetime claims, the current source set continues to distinguish:
- capacity validation from physical resource reservation;
- callback stop/unregister from proof that in-flight callbacks have drained;
- callback quiescence from reader/worker quiescence;
- a declared retirement protocol from enforced and tested safe reclamation.

No new source-level enforcement or independent verification is established by this documentary audit.

## 7. Result and next work

**Verified in this run:** exact PR #6 head and seven controlling blob identities; the 14-area inventory arithmetic (124); the distinction between inventory, EVID labels and executed evidence; and consistency of DEC-004 with DEC-043.

**Not verified:** row-by-row referential integrity for all 124 requirements; execution of acceptance tests; platform/API guarantees; finite resource bounds; AU/VST3 host behavior; callback drain, reader leases, retirement or shutdown enforcement; CI on this exact head.

**Next highest-value task:** perform a deterministic row-level audit against the exact-head `GRANULAR_SYNTH_REQUIREMENTS.md`, `PHASE3_INTERFACE_CONTRACTS.md`, `PHASE3_API_SYMBOL_TRACEABILITY.md` and readiness-gate predicates. Report missing targets and stale IDs without inventing formal AC/test IDs. Keep all unverified claims open.

No PR is merged; no branch is rebased; no DSP, Plugin Shell, AU/VST3 host implementation, benchmark, hardware test or Phase 5 work is performed.
