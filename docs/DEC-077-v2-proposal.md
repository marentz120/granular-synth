### DEC-077 v2 — Agent Engineering Authority, Review and Merge Governance

**Status:** Proposed — pending explicit owner approval. This proposal supersedes DEC-077 v1 only if and when v2 is approved.
**Date:** 2026-12-22
**Owner:** Adam

**Purpose:** Define agent roles and authority boundaries for implementation, review, merge, product decisions, and release activities.

**Roles**
- **Codex — Builder:** May inspect and edit code, implement approved work, write and run tests, debug, update engineering documentation, create commits, and open PRs within the authorized project scope.
- **Claude Code — Reviewer only:** Read-only review role. May inspect repository content, diffs, requirements, tests, CI evidence, and risks; may report findings and recommend APPROVE, REQUEST CHANGES, or BLOCKED. Must not edit files, implement fixes, create commits, or open or merge PRs.
- **Adam — Product Owner:** Retains final authority over product behavior, musical decisions, scope, and release authorization.
- **ChatGPT — Architecture and governance:** Provides architecture direction, planning, risk assessment, and governance coordination. It does not substitute for owner approval or independent code review.

**Delegated internal engineering authority**
Codex may independently implement internal engineering work within the standing delegation, including refactoring, tests, CI/build tooling, internal memory/ownership/lifecycle plumbing, thread-safety and real-time-safety corrections, and output-preserving performance improvements. Bug fixes are included only where expected behavior is already defined by an approved requirement or decision. Every change must include rationale, tests, evidence, and traceability.

**Owner-reserved authority**
Explicit owner approval is required before implementing or approving material changes to DSP output or semantics; interpolation, envelopes, gain, mixing, grain scheduling; Granular or Sampler playback behavior; pitch, looping, voice allocation, stealing or retirement; public parameters, ranges, defaults, IDs or persistence; R1 requirements, product scope, framework or platform commitments. These decisions remain Proposed until owner approval is recorded.

**Independent review**
Every substantial PR requires independent review by Claude Code in its read-only role. Review must identify the exact HEAD SHA, inspect implementation and tests, record findings and an explicit outcome, and be repeated after material changes to the reviewed SHA. The Builder cannot review its own work. Review provenance must be verifiable; a comment posted under the repository owner's account does not establish independent reviewer identity. If independent review cannot be established, the PR is not eligible for delegated merge.

**Delegated merge authority**
Agents may merge internal-engineering-only PRs to their intended target branch, including main, only when:
1. The PR contains no owner-reserved product or musical behavior change.
2. All required CI checks pass on the exact current HEAD SHA; no required job is queued, cancelled, skipped, or incomplete.
3. Claude Code has recorded an independent approval for that exact SHA.
4. No unresolved Critical or High findings remain.
5. Requirements, acceptance criteria, dependency order, and target branch are correct.
6. Branch protection and repository policy are respected.
7. Merge evidence, including PR, HEAD SHA, CI runs, review outcome, and merge commit SHA, is recorded.

If any condition is unmet or uncertain, the PR remains open. Stacked PRs must be merged in dependency order and against current compatible bases.

**Product-change PRs**
PRs containing owner-reserved behavior or product changes require explicit owner approval, recorded against the relevant decision, in addition to independent review and exact-HEAD CI success. Agents may prepare such PRs but may not merge them under the internal-engineering delegation.

**Release authority**
No agent is authorized by this decision to create or publish releases, version tags, binaries, or packages, declare R1 complete, or change commercial/product commitments. Explicit owner authorization is required.

**Historical reconciliation**
This decision does not retroactively approve historical behavior changes. Previously approved internal engineering decisions remain valid unless superseded or found defective. Historical behavior changes without clear owner authorization must be listed for reconciliation; this must not unnecessarily block unrelated delegated internal engineering.

**Audit evidence**
For each autonomous action, preserve relevant decision/requirement references, PR number, exact HEAD SHA, CI run identifiers and conclusions, review outcome and provenance, owner approval references where required, and merge commit SHA.

**Exclusions**
This decision does not expand DEC-068 product scope, approve musical behavior, waive tests/reviews, override owner decisions, or grant release authority.

**Owner approval:** Pending. This proposal becomes effective only after explicit approval by Adam and recording of the approved version in the canonical decision log.

