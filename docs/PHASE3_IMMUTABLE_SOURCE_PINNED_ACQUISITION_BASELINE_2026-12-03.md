# Phase 3 — Immutable Source-Pinned Acquisition Baseline

**Captured:** 2026-12-03  
**Repository:** `marentz120/granular-synth`  
**Pull request:** [#6](https://github.com/marentz120/granular-synth/pull/6)  
**Exact PR head / acquisition ref:** `47b7409ef6570fda53619bede05b53d17e490763`  
**Status:** Immutable source identity packet for documentary acquisition preparation. It is not an EVID claim packet, owner approval, implementation result, test result or gate closure.

## 1. Acquisition integrity

PR #6 metadata was read immediately before acquisition and returned head SHA `47b7409ef6570fda53619bede05b53d17e490763`. Every source below was then fetched using that exact commit SHA, not the moving branch name. GitHub returned the recorded blob SHA for each path.

This establishes one immutable Git tree identity for the listed paths. It does not establish that every repository file was inspected, that the sources are approved beyond their stated authority, or that any claim is accepted.

## 2. Commit-pinned source set

| # | Source path | Blob SHA | Authority / limitation |
|---:|---|---|---|
| 1 | `docs/DECISIONS_LOG.md` | `967a29083b3760f34bb5e46d15dcb659d4c2194e` | Decision register; approval status is determined by each entry |
| 2 | `docs/R1_PRODUCT_SPECIFICATION.md` | `b963facb75edccc229f21f6f895898bb8fa82c9d` | Approved R1 product behavior |
| 3 | `docs/OPEN_QUESTIONS.md` | `27f3020518b540a820f9961294bcf176b99b5ecc` | Open dependencies; not approval |
| 4 | `docs/PHASE3_ARCHITECTURE_TRACEABILITY.md` | `77a90bcf51eaf022cd00a36cbb2c89b07e12b876` | Documentary requirement/interface/evidence mapping |
| 5 | `docs/PHASE3_STANDALONE_ARCHITECTURE_READINESS_GATE.md` | `3e8c79f668470e1e92aff529cdc7b8b821424a4c` | SG-00…SG-11 criteria; checklist state is not gate closure |
| 6 | `docs/THREADING_AND_OWNERSHIP_SPECIFICATION.md` | `0629a4c8f8ff15eb8cfa446f439e5ee67c2dff1c` | Proposed threading/ownership contracts; implementation not implied |
| 7 | `docs/PHASE3_INTERFACE_CONTRACTS.md` | `99d9386075b1ccbe735318248846f425c6c0f0d3` | Proposed IF-01…IF-12 contracts |
| 8 | `docs/PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md` | `ad4bd19d553b0f17b7f7e0e32c1d8c16745faf82` | Proposed shared-ledger admission/accounting contract |
| 9 | `docs/PHASE3_OWNER_DECISION_RECEIPT_PACKET.md` | `3229257264e0a52763101b08a084fdb3aed4605f` | Blank owner receipt templates; blank remains OPEN |
| 10 | `docs/PHASE3_EVID_ACQUISITION_QUEUE_AND_DEPENDENCY_ORDER_AUDIT.md` | `d447c0a9e54e0f6d674309582d3a37cc2e17183f` | Acquisition ordering; not authorization |
| 11 | `docs/PHASE3_EVIDENCE_ARTIFACT_SOURCE_AUTHORITY_AND_REVISION_CROSSWALK.md` | `d8466fcbd5ede5d717d89c14b2f89fa88aee060e` | Evidence authority/revision mapping; mutable external sources need separate capture |
| 12 | `docs/PHASE3_CLAIM_EVIDENCE_ARTIFACT_MANIFEST_AND_CLOSURE_CHECKLIST.md` | `25ed1ddfc9f4d3ae6f35e6eeebf30fdc30a64aea` | Existing EVID labels and closure predicates; labels are not results |
| 13 | `docs/PHASE3_EVID_ACQUISITION_PACKET_READINESS_BY_AUTHORITY_CLASS.md` | `56852bb4ef9ef2665b45e3e9fbdf8f70e243b4db` | Packet-readiness rules by authority class |
| 14 | `docs/README.md` | `c4b84c90bec216d9aeb973e537103db55c5ce991` | Navigation/index state at the same commit |

## 3. Revision reconciliation

Compared with the 2026-12-02 historical snapshot at commit `17efe35f8160e06551e8683144ce412e1d64fd62`:

- The 13 substantive authority/contract/protocol files above retain the same blob identities as the prior snapshot and the 2026-12-03 branch-ref comparison.
- `docs/README.md` has advanced to blob `c4b84c90bec216d9aeb973e537103db55c5ce991`, reflecting later index additions and execution-priority notes.
- The separate source-authority crosswalk is at blob `d8466fcbd5ede5d717d89c14b2f89fa88aee060e`; the two owner-receipt coverage artifacts are separately indexed in the README and were not part of the historical 14-file packet.
- No historical snapshot has been overwritten.

## 4. Product and execution consistency

- DEC-043 remains the controlling execution boundary: macOS Standalone only.
- AU/VST3 remain approved product formats under DEC-004/026, but host-specific research and implementation remain deferred until the owner-approved Standalone readiness gate.
- DEC-025/042 semantics remain unchanged; AC-AUD-028 mixed-result Global Freeze policy remains owner-gated.
- The owner receipt packet is blank. Q-P03/Q-L04, Q-T03, Q-P10, Q-T12, AC-AUD-028 and multiple-open-document policy are not inferred.
- Q-T17 remains OPEN; a documentary API review does not create a supported-device promise.
- PR #6 remains open, Draft and unmerged. Its recorded 124/124 R1 links and 7/66 documentary readiness snapshot remain documentary status only.

## 5. Acquisition boundary and next action

This packet makes the source identity prerequisite admissible for preparing the existing EVID-SG00 documentary baseline packet. It does **not** acquire or accept EVID-SG00, and it does not authorize platform/API capture, implementation verification, tests, measurements, benchmarks or hardware activity.

Next: prepare the existing EVID-SG00 packet against this exact commit, preserving separate authority classes and explicit non-authorization. Any source change requires a new immutable acquisition ref and a fresh complete re-fetch.

## 6. Non-authorization

No owner decision, framework, deployment target, device matrix, API, executor, synchronization primitive, numeric capacity, allocator, benchmark, hardware test, process-memory measurement, test execution, source code, DSP, Plugin Shell, AU/VST3 host work, Phase 5 execution, release, rebase or merge is authorized or performed by this packet.
