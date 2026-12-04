# Phase 3 — R1 Row-Level Audit Boundary and Core/Host Evidence Separation

**Date:** 2026-12-03  
**Workstream:** PR #6 documentation audit  
**Status:** Audit protocol and source-boundary findings; not a completed 124-row verification.

## 1. Immutable inputs inspected

| Source | Blob SHA | Scope actually inspected |
|---|---|---|
| `docs/GRANULAR_SYNTH_REQUIREMENTS.md` | `198afc9c508ebb0b3cd70ea2d84a4aa90b47e502` | Full 40,840-character file; release-tier totals, platform rows and early architecture/granular rows |
| `docs/PHASE3_INTERFACE_CONTRACTS.md` | `99d9386075b1ccbe735318248846f425c6c0f0d3` | Full 94,286-character file; status, DEC-043 applicability boundary and opening contract rules |
| `docs/PHASE3_API_SYMBOL_TRACEABILITY.md` | `5a7ed545d222111c2a2ca55d53690b6016ccd845` | Full 4,561-character file; AU save/restore §18 and VST3 state-failure §19 |

These are per-file immutable blob identities on the inspected Phase 3 branch. They are not claimed to be one atomic repository commit snapshot.

## 2. Requirement inventory: what is and is not established

The requirements source states 168 total rows: 124 R1, 27 L2, 9 L3 and 8 OPT. This confirms the declared inventory totals, not row-level referential integrity.

The PR #6 description reports 124/124 acceptance/release-gate links, split into 121 direct acceptance-table links and 3 release-gate-only NFRs. It also reports that all 124 rows have a primary owner, IF mapping and planned validation family. This is a PR-maintained claim, not independently re-counted in this audit.

Accordingly, the current audit disposition is:

- Inventory totals: **source-declared**.
- 124/124 acceptance links: **PR-reported; row-by-row independent verification pending**.
- Owner / IF / validation-family coverage: **PR-reported; row-by-row independent verification pending**.
- Executed acceptance tests: **not established by these mappings**.
- Implementation or independent verification: **not inferred from a document link**.

A future row audit must export each R1 ID and independently resolve its acceptance criterion (or explicitly documented release-gate-only NFR), primary owner, IF mapping, planned validation family, evidence authority, source revision and gate. Missing, duplicate, stale and ambiguous links must remain separate outcomes; aggregate counts must not conceal them.

## 3. Platform requirement versus active implementation scope

The requirements inventory includes:
- GS-PLT-001: Standalone macOS plus AU and VST3 built around one shared DSP/state core (R1).
- GS-PLT-002: Apple Silicon and Intel Universal 2 (R1).
- GS-PLT-003: proposed sample-rate and buffer-size envelope, explicitly linked to Q-T17.

The Interface Contracts source states that, under DEC-043, the active target is macOS Standalone. Shared-engine/domain contracts remain applicable where they support Standalone. AU/VST3 adapter implementation, SDK semantics, host callbacks, host capability evidence and plugin-host validation are deferred until Standalone readiness. This is consistent with the PR #6 scope guardrails and does not remove AU/VST3 from approved product format scope.

Therefore this Phase 3 pass does not create AU/VST3 host work or treat host-specific traceability entries as current Standalone implementation evidence.

## 4. Core implementation evidence boundary — PR #18

The current open-PR search identifies PR #18 as “validated render capacity and lifecycle-generation checks”, stacked on PR #17. Its PR description reports:
- a value-type RenderCapacity with nonzero maximum, inclusive frame admission and exact generation equality;
- ProcessBlockView validation of generation, capacity and bus extents;
- compile-time and runtime tests for boundaries, overflow, generation mismatch and bus extents;
- no allocation, locking, throwing or I/O added to the borrowed view path.

These statements are PR-description evidence. This audit did not fetch and independently inspect the PR #18 diff or execute its tests. It therefore does not upgrade those claims to independently verified implementation evidence.

Even if the described checks pass, their scope is local process-block admission. They do not, by themselves, establish global reservation, physical allocation ownership, callback quiescence, reader-lease release, retirement-credit sufficiency or safe reclamation.

## 5. Required row-audit outcome taxonomy

Use one disposition per relationship, not one optimistic status per requirement:

| Disposition | Meaning |
|---|---|
| LINKED | Exact target exists and resolves at the pinned source revision |
| MISSING | Required relationship has no target |
| STALE | Target exists only at a superseded or incompatible revision |
| AMBIGUOUS | Multiple targets or semantics prevent deterministic resolution |
| DECLARED_ONLY | Contract/evidence plan exists; implementation not established |
| IMPLEMENTED | Exact source symbol exists at a pinned implementation revision |
| TESTED | A named test ran against the pinned revision with recorded result |
| INDEPENDENTLY_VERIFIED | Independent evidence satisfies the stated scope and authority |

A relationship can be LINKED while its claim remains DECLARED_ONLY. TESTED does not imply platform, capacity, durability, hardware or owner approval unless that evidence is explicitly within the test's authority.

## 6. Product-decision consistency

- DEC-043 Standalone-first remains the active sequencing boundary.
- AU/VST3 remain approved product formats; host engineering remains deferred.
- No numeric capacity, platform support promise, framework, allocator, synchronization primitive or API-specific callback-drain guarantee is selected by this audit.
- No product decision log was edited.

## 7. Next executable documentation task

Perform the actual 124-row extraction and relationship resolution from the canonical architecture traceability and acceptance sources, pinning every input blob SHA. Do not report 124/124 as independently verified until the row-level result table, unresolved exceptions and reproducible counts are committed.

## 8. Scope

Documentation only. No DSP, Plugin Shell, UI, AU/VST3 host implementation, benchmark, hardware test, Phase 5 execution, branch rebase or merge.
