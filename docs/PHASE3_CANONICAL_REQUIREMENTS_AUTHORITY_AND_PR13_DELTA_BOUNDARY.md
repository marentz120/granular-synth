# Phase 3 Canonical Requirements Authority and PR #13 Delta Boundary

**Audit date:** 2026-12-03  
**Audit ref:** `phase3/architecture-completion-audit`  
**Purpose:** Prevent a downstream requirements inventory from being silently treated as the active Phase 3 baseline.

## 1. Exact Phase 3 source snapshot

The following files were fetched from the same branch ref during this audit:

| Source | Blob SHA | Audit role |
|---|---|---|
| `docs/GRANULAR_SYNTH_REQUIREMENTS.md` | `198afc9c508ebb0b3cd70ea2d84a4aa90b47e502` | Canonical Phase 3 inventory at this ref |
| `docs/DECISIONS_LOG.md` | `967a29083b3760f34bb5e46d15dcb659d4c2194e` | Approved decision authority |
| `docs/PHASE3_API_SYMBOL_TRACEABILITY.md` | `5a7ed545d222111c2a2ca55d53690b6016ccd845` | Architecture/API mapping source |
| `docs/PHASE3_STANDALONE_ARCHITECTURE_READINESS_GATE.md` | `3e8c79f668470e1e92aff529cdc7b8b821424a4c` | Gate status authority |

The requirements document's own §6.1 defines the counting rule; §6.2 reconciles **168 rows = 124 R1 + 27 L2 + 9 L3 + 8 OPT** across 17 areas. The 168 unique requirement rows were independently extracted from §3/§4 in this audit. The split-tier rows are counted once under their primary R1 tier as specified in §6.1/§6.3.

A naïve parser that only accepts a bare `R1` token undercounts approved rows whose tier cell includes qualifiers (for example `R1 — Approved`). Do not use a simplistic first-token regex as an independent R1 count. The authoritative totals are the document's reconciled §6.2 table, checked against its stated row-count method.

## 2. PR #13 is a distinct, dependent proposal

GitHub PR #13, **“docs: apply CR-001 decisions to canonical requirements”**, describes a later inventory of **172 rows: 128 R1, 27 L2, 9 L3, 8 OPT**. Its body reports four new unique R1 IDs:

| New ID reported by PR #13 | Area | Reported intent | Phase 3 disposition |
|---|---|---|---|
| `GS-CNT-001` | CNT | Bounded factory-content coverage | Delta only; not present in the Phase 3 168-row inventory at this ref |
| `GS-UI-008` | UI | Fast First Sound | Delta only |
| `GS-UI-009` | UI | Performance View | Delta only |
| `GS-NFR-014` | NFR | Grain visualization/performance-related product outcome | Delta only |

PR #13 explicitly says it is intentionally dependent on PR #12. Its exact pull ref `refs/pull/13/head` was subsequently fetched and blob-pinned in `PHASE3_PR13_REQUIREMENTS_AND_DECISION_LINEAGE_RECONCILIATION.md`: requirements blob `16b20d678831690f4e7d43221250ff6699c005b6`, Decisions Log blob `9da8dca45df604e93d24d418160da722d7c15a1d`. That later audit verifies the 172-row / 128-R1 inventory, the four added IDs, and DEC-057…DEC-060 in the PR #13 source. This supersedes the earlier limitation recorded in this paragraph. The verification establishes the content of the dependent proposal only; it does not make that proposal canonical for Phase 3 or prove acceptance/architecture traceability for all 128 R1 rows.

**No automatic adoption:** the Phase 3 branch's canonical requirements and Decisions Log remain unchanged. DEC-057…DEC-060 are not present in the Phase 3 Decisions Log snapshot above. They must not be described as approved on this branch merely because a dependent PR reports them.

## 3. Traceability consequences

The existing Phase 3 readiness gate records 124/124 R1 acceptance/release-gate links for the 168-row baseline (121 direct acceptance rows + 3 release-gate-only NFRs). That figure is valid only for that baseline and its linked acceptance authority.

It does **not** establish 128/128 coverage for the PR #13 inventory. Before any adoption of PR #13, the owner/reviewer must require a same-commit reconciliation of:
- all 172 unique requirement IDs and one primary tier per row;
- all 128 R1 rows against acceptance criteria or explicit release-gate rationale;
- primary architecture owner, IF mapping, API-symbol mapping and validation family;
- the four new IDs against product decisions and acceptance oracles;
- all changed existing rows for semantic/tier changes, not just newly added IDs.

The current Phase 3 API traceability document contains extensive cross-host and candidate evidence sections. Those sections are not proof that deferred AU/VST3 host work is authorized or implemented. DEC-043 still governs execution order.

## 4. Product and execution consistency

- DEC-004/DEC-026 preserve Standalone, AU and VST3 as approved product formats.
- DEC-043 keeps macOS Standalone as the active execution priority and defers AU/VST3 engineering and host-specific research until the owner-approved Standalone readiness gate.
- DEC-025 and DEC-042 remain the approved project-state and Freeze product policies; their engineering and persistence evidence gates remain separate.
- The readiness gate remains a proposed objective gate model. Its recorded documentary checklist is 7/66; no gate is closed by this reconciliation.
- No DSP, Plugin Shell, UI implementation, AU/VST3 host implementation, benchmark, hardware test, or Phase 5 execution is authorized by this document.

## 5. Next controlled action

Complete the schema-aware 128-R1 referential-integrity audit against acceptance criteria, primary owner, IF mapping, API-symbol mapping, validation family and evidence authority using the exact PR #13 pull-ref blobs. Separately review the PR #12 dependency and obtain the required owner/reviewer acceptance before any baseline-adoption change. Until then, retain the 168-row Phase 3 baseline and label 172/128 as a verified but non-canonical PR #13 proposal.

**Status:** Documentary authority boundary clarified; no requirement, decision, acceptance link, or readiness gate was changed or closed.
