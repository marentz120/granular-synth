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
