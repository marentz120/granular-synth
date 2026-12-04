# Phase 3 source-lineage audit — canonical R1 inventory divergence

**Audit date:** 2026-12-03  
**Target documentation line:** `phase3/architecture-completion-audit`  
**Scope:** documentation and PR lineage only. No merge, rebase, code, test, benchmark or owner decision.

## Finding

The Phase 3 branch currently resolves `docs/GRANULAR_SYNTH_REQUIREMENTS.md` to blob `198afc9c508ebb0b3cd70ea2d84a4aa90b47e502`. A direct parse of the complete fetched file found **168 requirement rows and 168 unique IDs**. Its own §6 states that the Phase 2 pass added or removed no IDs and that the inventory remains 168.

The open PR #6 description also reports the 168-row baseline and 124/124 R1 traceability (121 direct acceptance-table links plus 3 release-gate-only NFRs).

However, the open PR #13 description reports a later CR-001 requirements revision with **172 rows** (128 R1, 27 L2, 9 L3, 8 OPT), including four new requirement IDs: `GS-CNT-001`, `GS-UI-008`, `GS-UI-009`, and `GS-NFR-014`. PR #13 also reports decisions DEC-057…DEC-060. Its description says it depends on PR #12.

**Evidence boundary:** the 172-row count and four IDs are claims in PR #13's description, not independently verified file contents in this audit. The PR search result does not expose its head ref/SHA. Therefore this audit does not assert that PR #13 is merged, canonical, or already present in the Phase 3 branch.

## Consequence for the 124-row claim

The 124/124 figure remains valid only for the 168-row Phase 3 source snapshot and its then-current R1 classification. It must not be silently carried forward to a 172-row inventory or a changed R1 tier count. The four reported additions may change the R1 denominator and acceptance/release-gate mapping; that must be recalculated from the exact revised requirements file and reconciled against acceptance criteria, ownership, IF mapping, validation family, traceability, and readiness gates.

## Required reconciliation sequence

1. Obtain the exact head SHA and dependency state for PR #12 and PR #13; verify whether either is merged or remains a proposal.
2. Fetch the complete revised requirements file at its immutable head SHA and independently parse all IDs, tiers, duplicates and area totals.
3. Classify the four reported IDs against approved DEC-057…DEC-060 status and verify the decisions log at the same revision.
4. Recompute the R1 denominator and direct-AC versus release-gate-only links; do not assume 124/124 still applies.
5. Reconcile every affected requirement across acceptance criteria, owner/IF/validation mappings, API symbol traceability, readiness gates and architecture documents.
6. Pin a new coherent source baseline only after the owner-approved canonical lineage is established. Do not merge or rebase PRs as part of this audit.

## Product-decision consistency

The Phase 3 branch's `DECISIONS_LOG.md` blob remains `967a29083b3760f34bb5e46d15dcb659d4c2194e`; it contains approved DEC-043 (Standalone-first sequencing) and approved DEC-004/026 (AU and VST3 remain R1 formats). The reported DEC-057…060 changes are not present in that Phase 3 decisions-log blob. This is a source-lineage difference, not evidence that the later decisions are invalid.

DEC-043 remains controlling for execution order: no AU/VST3 host engineering is started before Standalone readiness. No new product behavior is inferred from the PR #13 summary.

## Status

- Phase 3 requirements snapshot: 168 rows / 168 unique IDs — directly parsed.
- PR #13 reported snapshot: 172 rows — description only; not independently verified here.
- 124/124 traceability: historical Phase 3 baseline only; not transferable until recalculated.
- New engineering/readiness gates closed: **0**.
- Owner decision required now: **none**. The next action is source retrieval and lineage verification, not a product choice.
- Prohibited actions preserved: no merge, rebase, DSP, Plugin Shell, AU/VST3 host implementation, benchmark, hardware test or Phase 5 execution.


## 2026-12-04 — PR #13 changed-file patch verification

A fresh read-only inspection of PR #13's changed-file list and exact returned patches narrows the earlier evidence boundary:

- The changed-file list confirms PR #13 changes both `docs/GRANULAR_SYNTH_REQUIREMENTS.md` and `docs/DECISIONS_LOG.md`, alongside OPEN_QUESTIONS, PRODUCT_VISION, TESTING_STRATEGY, UI_UX_SPECIFICATION and the Phase 5 decision register.
- The requirements patch directly shows the addition of `GS-CNT-001`, `GS-UI-008`, `GS-UI-009` and `GS-NFR-014`; it also changes `GS-GRN-020`, `GS-MID-003`, `GS-UI-001` and `GS-UI-004`.
- The same patch directly changes the stated reconciliation to 128 R1 + 27 L2 + 9 L3 + 8 OPT = 172 and adds CNT as an area. This is now **patch-verified PR content**, not merely a PR-description assertion.
- The DECISIONS_LOG patch directly adds DEC-057…DEC-060 as Approved entries, including quality-first interpolation default qualification, factory-content categories, grain-visualization/Performance View/Fast First Sound outcomes, and per-mapping Relative mode with the DEC-021 no-hardware-feedback boundary.

This remains evidence of the proposed PR diff only. The connector did not provide an immutable PR #13 head SHA or a full fetched head file in this inspection, and PR #13 is not adopted into the Phase 3 branch by this audit. Therefore the 172-row count has **not** been independently reparsed from the complete PR-head file, and the revised R1 acceptance denominator/traceability has not been recalculated.

## Updated disposition

1. Keep the Phase 3 canonical baseline at 168 rows / 124 R1 for its pinned source revision.
2. Treat PR #13's four additions, edited requirements and DEC-057…060 as concrete, patch-verified proposal content, not as adopted Phase 3 authority.
3. Next evidence step: obtain an immutable PR #13 head revision and complete requirements/decision files, parse all 172 rows and unique IDs, then recompute R1 acceptance, owner, IF, validation-family and API-symbol mappings against that exact revision.
4. Preserve DEC-043 execution order: Standalone first; AU/VST3 remain approved R1 formats, but host work stays deferred.

No merge, rebase, branch synchronization, code, tests, benchmark, hardware test, DSP, Plugin Shell, AU/VST3 host implementation or Phase 5 execution was performed. No readiness gate is closed.


## 2026-12-04 — immutable PR #13 metadata and patch reconciliation

A fresh PR metadata read establishes:
- PR #13 is **OPEN, Draft, unmerged**, base `docs/market-research-product-review` at `ff3578bf646c03e7195122c76d825615a8bfe5ef`, head `docs/cr001-canonical-reconciliation` at `f118b6e2447643a59f8dc686d9adf1fb6cc764e4`.
- PR #13 explicitly depends on PR #12. Its current metadata reports 7 changed files, 7 commits and 92 additions / 22 deletions.
- The exact changed-file list contains `docs/GRANULAR_SYNTH_REQUIREMENTS.md` and `docs/DECISIONS_LOG.md`, plus OPEN_QUESTIONS, PHASE5_DECISION_CLOSURE_REGISTER, PRODUCT_VISION, TESTING_STRATEGY and UI_UX_SPECIFICATION.

The exact PR patch was fetched and inspected. It directly confirms:
- Four added R1 IDs: `GS-CNT-001`, `GS-UI-008`, `GS-UI-009`, `GS-NFR-014`.
- Existing requirement text changes: `GS-GRN-020`, `GS-MID-003`, `GS-UI-001`, `GS-UI-004`.
- Revised count reconciliation: 128 R1 + 27 L2 + 9 L3 + 8 OPT = 172; area totals include CNT=1, UI=9 and NFR=14.
- DEC-057…DEC-060 are added to the PR's decision-log patch as Approved. DEC-059 explicitly does not approve a fixed 30 FPS guarantee or one-UI-object-per-grain design. DEC-060 retains DEC-021's no-hardware-feedback boundary.

**Lineage disposition:** PR #13 is a coherent *proposal branch snapshot*, not yet the Phase 3 canonical baseline. Its dependency PR #12 is not merged into PR #13's base, and PR #13 is not merged into `main` or the Phase 3 branch. PR #6 remains OPEN/Draft/unmerged at head `db849413be5477db801cb7b02faace2696bbd0aa`.

The Phase 3 branch still contains the 168-row requirements blob `198afc9c508ebb0b3cd70ea2d84a4aa90b47e502` and DECISIONS_LOG blob `967a29083b3760f34bb5e46d15dcb659d4c2194e`. Thus DEC-057…060 are approved in the PR #13 proposal history but are not yet present in the Phase 3 decision-log snapshot. Do not silently apply them to Phase 3 or transfer the old 124/124 traceability claim to the 172-row proposal.

**Remaining verification boundary:** the PR patch proves the additions and count-table edits, but this run did not independently parse the complete 172-row file at the PR head, nor recompute all 128 R1 acceptance, owner, IF, validation-family and API-symbol mappings. The next safe task is that full exact-head reconciliation after PR #12 dependency status is established. No merge, rebase, branch synchronization, implementation or owner decision is implied.


## 2026-12-04 — immutable PR #13 head: full inventory and traceability delta

This pass closes the prior source-retrieval gap using the exact PR metadata and commit-pinned file reads.

### Immutable lineage

- PR #12: OPEN / Draft / unmerged; base `docs/r1-parameter-contract-reconciliation` at `09a8503f807943e7e0c1ef044f54d8e88b47ba74`; head `docs/market-research-product-review` at `ff3578bf646c03e7195122c76d825615a8bfe5ef`.
- PR #13: OPEN / Draft / unmerged; base PR #12's head `ff3578bf646c03e7195122c76d825615a8bfe5ef`; head `docs/cr001-canonical-reconciliation` at `f118b6e2447643a59f8dc686d9adf1fb6cc764e4`.
- PR #13 requirements file fetched at that exact head: `docs/GRANULAR_SYNTH_REQUIREMENTS.md`, blob `16b20d678831690f4e7d43221250ff6699c005b6`.
- PR #13 decisions file fetched at that exact head: `docs/DECISIONS_LOG.md`, blob `9da8dca45df604e93d24d418160da722d7c15a1d`.

### Independent parse result

A row-level parse of the complete requirements file at the immutable PR #13 head produced:

| Check | Result |
|---|---:|
| Requirement rows | 172 |
| Unique IDs | 172 |
| Duplicate IDs | 0 |
| R1 | 128 |
| L2 | 27 |
| L3 | 9 |
| OPT | 8 |
| Area totals | PLT 6, ARC 10, GRN 23, CHD 7, SLC 6, SMP 7, TAP 2, SPC 6, VOI 10, SMG 21, MOD 12, SEQ 12, MID 8, FX 8, PRS 10, CNT 1, UI 9, NFR 14 |

The tier sum and area sum both reconcile to 172. This independently confirms the PR #13 description's inventory counts and uniqueness claim.

### Four-new-ID downstream traceability check

The following complete documents were fetched at the same immutable PR #13 head and checked for each new requirement ID:

| New R1 ID | R1 Acceptance Criteria | R1 Requirements Mapping | Phase 3 Architecture Traceability | API Symbol Traceability | Testing Strategy |
|---|---|---|---|---|---|
| GS-CNT-001 | Missing | Missing | Missing | Missing | Present |
| GS-UI-008 | Missing | Missing | Missing | Missing | Missing |
| GS-UI-009 | Missing | Missing | Missing | Missing | Missing |
| GS-NFR-014 | Missing | Missing | Missing | Missing | Missing |

Pinned downstream files:
- `R1_ACCEPTANCE_CRITERIA.md`: `45671ffec3fc8c6fb1511b63af0766a0cb4925ab`
- `R1_REQUIREMENTS_MAPPING.md`: `113195e7db5f96b460df2f7c7d02bf982449864a`
- `PHASE3_ARCHITECTURE_TRACEABILITY.md`: `defde2683995c7643adc0a455028a822ee8df5c4`
- `PHASE3_API_SYMBOL_TRACEABILITY.md`: `60708ae27c975f2392d1efea9ac71695c3529e38`
- `TESTING_STRATEGY.md`: `d30aef38c7c02819d380f434a4d3e3aceb277734`

Interpretation: PR #13 reconciles the requirements inventory but does not yet propagate all four new R1 IDs through acceptance, ownership/mapping, architecture and API-symbol traceability. GS-CNT-001 has a testing-strategy mention, but that alone is not an acceptance criterion or architecture/API mapping. The other three IDs were not found in the fetched testing strategy either. This is a documentary coverage gap, not evidence of failed implementation or tests.

### Decision consistency

At the same PR #13 head, DEC-057…DEC-060 are present in the decisions log as Approved. The wording preserves the relevant constraints: DEC-058 does not imply Granular Slice in R1; DEC-059 permits truthful aggregation under load and does not require 30 FPS or one UI object per grain; DEC-060 keeps the DEC-021 prohibition on R1 MIDI hardware feedback. DEC-043 and the Phase 3 decision log remain untouched by this audit.

### Updated disposition and next action

1. Treat 172/172 unique IDs and 128 R1 as independently verified **for PR #13's proposed immutable snapshot only**.
2. Do not carry the old 124/124 traceability claim onto this snapshot.
3. The next highest-value action is a four-ID downstream traceability delta proposal: define product acceptance evidence for CNT/UI/NFR outcomes, assign owners/interfaces/validation families, and map only justified architecture/API symbols. Do not invent runtime symbols for content or reporting requirements.
4. PR #13 remains a proposal dependent on PR #12; no canonical Phase 3 baseline is changed by this audit.

No merge, rebase, implementation, test execution, benchmark, hardware test, DSP, Plugin Shell, AU/VST3 host work or readiness-gate closure was performed.
