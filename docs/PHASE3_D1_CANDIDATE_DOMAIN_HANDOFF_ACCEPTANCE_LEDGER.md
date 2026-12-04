# Phase 3 — D1 Candidate Domain Handoff Acceptance Ledger

**Date:** 2026-12-03  
**Status:** Documentary control artifact; no D1→D2 handoff is declared.  
**Scope:** Q-T05 / Q-T06 / Q-T12 / Q-T15 candidate contracts under DEC-043 (macOS Standalone R1).  
**Authority:** Approved product decisions and requirements; current Phase 3 readiness gate and staged dependency/handoff rules.

## 1. Purpose

The D1→D2 transition requires a version-pinned Candidate Domain Contract Set. The existence of four design documents is not sufficient: each candidate must expose the same minimum handoff fields, and cross-domain identity, lifetime and resource accounting must reconcile.

This ledger makes that acceptance predicate reviewable without choosing an owner-gated policy, a codec, a decoder, a parameter ID grammar, a capacity, a platform target or an implementation primitive.

**Current result: D1 candidate work exists, but the complete handoff is NOT READY.** This is a documentary assessment, not a failed test or a readiness-gate score change.

## 2. Controlling handoff predicate

For each of Q-T05, Q-T06, Q-T12 and Q-T15, the pinned candidate contract must identify:

1. Semantic owner and decision authority.
2. Stable object identity and generation/revision identity.
3. Creation, publication, reader acquisition, retirement and release lifecycle.
4. Immutable versus mutable state, including the writer for mutable state.
5. Producer/consumer interfaces and timing boundary.
6. Symbolic byte demand and all distinct non-byte occupancy dimensions.
7. Root reservation ownership and child-operation inheritance.
8. Pre-materialization / pre-publication admission point and rejection disposition.
9. Reader, writer, worker and callback fences required before release.
10. Failure, cancellation, stale-generation and OutcomeUnknown behavior.
11. Exact source revision(s), authority class and unresolved assumptions.
12. Explicit cross-contract dependencies and no-double-count rules.

A field may remain unresolved in D1 only if it is named, assigned to an owner/evidence authority, and does not make the symbolic model ambiguous. An omitted dimension or unnamed release predicate blocks handoff.

## 3. Domain acceptance ledger

| Domain | Candidate output required at D1 | Evidence currently available | Remaining D1 acceptance work | Disposition |
|---|---|---|---|---|
| Q-T05 — sample residency | Asset/source identity; prepared-sample generation; source-rate and channel/frame metadata; residency/streaming disposition; decode workspace; sample-reader leases; replacement/retirement lifecycle; symbolic old+candidate+workspace peak | D1 consolidation describes immutable prepared samples, root/child reservation, generation-bound readers and replacement overlap | Pin the controlling sample-lifecycle and decoder source revisions; enumerate every sample-owned allocation and opaque decoder workspace separately; identify exact reader-acquisition and release receipts; preserve six-minute stereo target as product input, not a concurrency or memory maximum | PARTIAL — handoff blocked |
| Q-T06 — window/table lifetime | Table-family identity; immutable table version; build/publication boundary; per-grain/version reader ownership; replacement and retirement lifecycle; symbolic simultaneous-version footprint | D1 consolidation describes immutable per-grain table-version ownership and reader retention | Pin the controlling table lifecycle contract; enumerate table families and all version/reader identities; state symbolic coexistence and exact reader-quiescence/retirement receipt; do not invent table sizes or version maxima | PARTIAL — handoff blocked |
| Q-T12 — parameter semantics | Candidate semantic identity/version; descriptor versus runtime value versus derived value/command distinction; scope and expansion rules; metadata/eligibility/persistence fields; source requirement links | D1 consolidation records immutable descriptor metadata, runtime writer ownership and separation of structural commands; readiness gate records 219 candidate entries | Pin the exact candidate manifest and source requirement revision; reconcile every OPEN field and alias; keep four counts independent; identify unresolved Sampler Position/composite-scope/default/range/unit/eligibility items; no public host IDs | PARTIAL — owner review and reconciliation open |
| Q-T15 — project/state | Document and snapshot generation; payload/chunk/resource identity; coherent capture boundary; recording/Freeze payload inclusion; serializer/copy reader leases; staging/materialization; commit/recovery lifecycle; symbolic old+candidate+staging peak | D1 consolidation records candidate document versus active document, stable snapshot, DEC-025/042 payload semantics and separate durable commit | Pin the controlling state-I/O/persistence candidate sources; enumerate every payload and staging allocation; identify serializer and snapshot-reader release receipts; retain codec/container/migration/durability as explicit owner/technical gates | PARTIAL — handoff blocked |

No domain is marked complete merely because its concepts appear in the consolidation document. The detailed source documents must be pinned and their field-level contracts reconciled.

## 4. Cross-domain consistency checks

The following invariants are mandatory before D1→D2:

- **One physical allocation, one identity:** bytes are charged once by ResourceID + ResourceGeneration. Aliases/references do not duplicate payload bytes.
- **Non-byte occupancy stays distinct:** reader leases, writable pages, worker jobs, callback/producer slots, permits, completion records and retirement credits are not interchangeable with bytes.
- **One root envelope:** child decode, table build, parameter restore and snapshot-copy work inherit the root reservation unless a separately admitted extension is explicitly required.
- **Old + candidate coexistence:** replacement and restore models include both generations plus staging/workspace until the relevant release predicates pass.
- **Reader-specific release:** generation change, cancellation, queue emptiness or worker completion alone cannot release an object still reachable by a valid reader.
- **Freeze boundary:** DEC-042's four-layer logical source-snapshot semantics remain authoritative. AC-AUD-028 still blocks selection of successful-subset versus all-or-nothing preparation.
- **Persistence boundary:** DEC-025/042 define payload semantics; they do not select the Standalone container, codec, migration policy or durability protocol.
- **Registry boundary:** candidate semantic descriptors are not public AU/VST3 parameter IDs and do not reactivate host work under DEC-043.

## 5. D1→D2 acceptance decision

The handoff may be declared READY only when all four domain rows have pinned source revisions and satisfy the 12-field predicate in §2, and the cross-domain checks in §4 have no unowned or double-counted dimension.

At that point the output is a **Symbolic Global Reservation Vector + Feasible Overlap Set**. It must include each byte and non-byte dimension, semantic owner, admission point, saturation disposition and independent release predicate. It must not include guessed numeric maxima.

The following remain downstream and cannot be inferred from D1:
- D3 owner/legal/target receipts (including Q-T03, Q-P10, Q-T12 review, AC-AUD-028 and multiple-open-document policy as applicable).
- D4 finite enforced maxima, platform/decoder evidence and separately authorized measurements.
- D5 coupled domain verification and durability/quality evidence.

## 6. Owner and authorization boundaries

No new owner decision is required to complete this documentary ledger. If source documents expose a product-policy ambiguity that cannot be resolved from approved decisions, leave the affected row BLOCKED and request an explicit owner receipt; do not choose a default.

This artifact does not authorize production code, DSP, Plugin Shell, UI implementation, AU/VST3 host research or implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or merge.

## 7. Pinned source revisions used for this assessment

| Source | Blob SHA |
|---|---|
| `PHASE3_STANDALONE_ARCHITECTURE_READINESS_GATE.md` | `3e8c79f668470e1e92aff529cdc7b8b821424a4c` |
| `PHASE3_STANDALONE_GATE_DEPENDENCY_AND_OWNER_DECISION_SEQUENCING_MATRIX.md` | `05f21af35f6ad84c658f8b4e047e45c3f50a212a` |
| `PHASE3_D1_CANDIDATE_DOMAIN_CONTRACT_CONSOLIDATION.md` | `afb420728a180913221165e19d8e108f792b86b0` |
| `PHASE3_CLAIM_EVIDENCE_ARTIFACT_MANIFEST_AND_CLOSURE_CHECKLIST.md` | `25ed1ddfc9f4d3ae6f35e6eeebf30fdc30a64aea` |
| `PHASE3_OWNER_DECISION_RECEIPT_PACKET.md` | `3229257264e0a52763101b08a084fdb3aed4605f` |
| `DECISIONS_LOG.md` | `967a29083b3760f34bb5e46d15dcb659d4c2194e` |
| `docs/README.md` | `07419405fd61f548d4907e7bd38450b6b8b7b6bf` |

These are per-file blob identities observed on the branch during this run, not an atomic repository snapshot. Re-pin all sources to one exact commit before any formal evidence acquisition or handoff acceptance.

## 8. Status effect

- D1 candidate work: IN PROGRESS.
- D1→D2 handoff: BLOCKED pending field-level source pinning and reconciliation.
- D2 symbolic vector: NOT PRODUCED by this artifact.
- D3/D4/D5: unchanged and blocked by their existing prerequisites.
- Documentary readiness: unchanged at 7/66.
- R1 acceptance/release-gate links: unchanged at 124/124; links are not executed tests.
- DECISIONS_LOG: unchanged; DEC-004/026/025/042/043 preserved.


## 9. Live source-pin refresh — 2026-12-04

This addendum refreshes the D1 evidence inputs against the currently observed
`phase3/architecture-completion-audit` ref. The values below are **per-file blob
identities**, not an atomic repository snapshot or a claim that all files came
from one immutable commit. A formal D1→D2 receipt still requires a single exact
commit pin and a repeat read at that commit.

| Domain / authority | Current file | Observed blob SHA | Use and limitation |
|---|---|---|---|
| Cross-domain contract | `PHASE3_D1_CANDIDATE_DOMAIN_CONTRACT_CONSOLIDATION.md` | `afb420728a180913221165e19d8e108f792b86b0` | Shared identity, ownership and overlap rules; not a substitute for domain detail. |
| Q-T05 / Q-T15 lifecycle | `SAMPLE_AND_STATE_LIFECYCLE_SPECIFICATION.md` | `c1f115e0f7ea3faaf66409762ece91cc90d6e0ed` | Sample/state lifecycle source; decoder-private workspace and finite maxima remain evidence gaps. |
| Q-T12 candidate inventory | `PHASE3_R1_PARAMETER_DESCRIPTOR_MANIFEST_CANDIDATE.md` | `ef2ca73bc47ba8a6fa1442385d9466b19cdabe05` | Candidate descriptor inventory only; not owner approval or final public host IDs. |
| Q-T12 completeness | `PHASE3_R1_PARAMETER_FAMILY_INVENTORY_AND_QT12_COMPLETENESS_AUDIT.md` | `66c9a08b9c50e049910547c0504a7d7693932cad` | Candidate-family coverage; open semantic fields and final counts remain owner-gated. |
| Q-T15 state I/O | `PHASE3_STATE_IO_SCHEDULING_AND_PEAK_MEMORY_ADMISSION_AUDIT.md` | `9ed1722d90c1e96b409c8a6207659e48ec8a5a8f` | Scheduling/peak-admission proposal; not durable-commit or crash-recovery evidence. |
| Shared interfaces | `PHASE3_INTERFACE_CONTRACTS.md` | `99d9386075b1ccbe735318248846f425c6c0f0d3` | Cross-domain boundary vocabulary; not implementation proof. |
| Shared resource vector | `PHASE3_D1_DOMAIN_RESOURCE_VECTOR_SYMBOLIC_INSTANTIATION.md` | `2b377becbfc23b5cc65f2df0bdacae498f21a0f8` | Symbolic terms only; no finite maxima are established. |
| Capacity ownership | `PHASE3_CAPACITY_DIMENSION_OWNERSHIP_AND_SOURCE_CLOSURE_REGISTER.md` | `25c5f03acadac828a893dd05b4d9e5d1077cec0c` | Domain owner / shared-ledger responsibility and evidence-class rules. |
| Product authority | `DECISIONS_LOG.md` | `967a29083b3760f34bb5e46d15dcb659d4c2194e` | Approved decisions; unchanged in this work. |

### Refresh findings

1. The previous §7 pin list was a historical acquisition set and must not be
   represented as the current D1 source set. This addendum supersedes it for
   current source discovery while preserving the historical record.
2. Q-T05 and Q-T15 share the sample/state lifecycle source, but their evidence
   claims remain separate: sample decode/residency versus document snapshot,
   serialization, commit and recovery.
3. Q-T12 now has two independently pinned candidate artifacts (manifest and
   family-completeness audit). Neither resolves owner-gated semantics.
4. Q-T06 remains **unclosed**: the current source set does not yet provide a
   complete, independently pinned table-family inventory with finite retained
   version/reader bounds and exact reclamation receipts. Do not infer these
   from generic interface or resource-coordinator documents.
5. Q-T05 opaque decoder workspace, Q-T07 finite enforced maxima, Q-T15 exact
   container/codec/migration and durability, Q-T17 platform/device evidence,
   AC-AUD-028 and multiple-open-document policy remain open.

### Status effect

- D1 source discovery: refreshed for the listed files.
- D1→D2: **BLOCKED**; no atomic commit-level source packet and Q-T06 domain
  source closure is still missing.
- D2 numeric capacity, D3 owner receipts and D4 measurement: unchanged.
- Readiness remains 7/66; R1 traceability remains 124/124 for the existing
  168-requirement baseline only.
- No product decision, owner receipt, API, capacity, test result or readiness
  gate was changed. No measurement was performed or authorized.
