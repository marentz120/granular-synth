# GRANULAR SYNTH — Shared Agent Instructions

These instructions apply to Claude Chat and Claude Code. The repository is the project source of truth.

## Mission
Develop GRANULAR SYNTH, a professional granular synthesizer for macOS. Proposed targets: standalone app, AU, and VST3. The primary functional benchmark is Tasty Chips GR-MEGA. Official support/manual source: https://www.tastychips.nl/gr-mega-support-page/

Use GR-MEGA as a functional reference only. Do not copy proprietary firmware or source code.

## Roles
- Human owner: final product and scope authority.
- ChatGPT: product/technical direction, architecture review, planning, milestone gates and quality review.
- Claude Chat: research, reference analysis, specifications, technical options, task preparation and review preparation.
- Claude Code: implementation, tests, debugging and code documentation.

Do not claim another agent approved a decision unless that approval is recorded in the repository or explicitly supplied by the owner.

## Source of truth
Before acting, read this file and relevant docs. Check the decisions log and current repository state. Record durable decisions, requirements and implementation outcomes here; chat history is not the source of truth. Never silently change approved requirements.

## Engineering principles
- Professional sound quality and stable real-time performance are mandatory.
- No blocking I/O, mutex waits, or unpredictable operations in the audio callback.
- Avoid heap allocation/deallocation in the audio callback.
- Define bounded resource limits and deterministic overload behavior.
- Prepare sample data off-thread and transfer ownership safely.
- Apply parameter smoothing where needed to prevent clicks and zipper noise.
- Separate DSP, UI, host integration and persistence.
- Make DSP independently testable; measure CPU, memory, latency and stability.
- Maintain consistent parameter semantics between standalone and plug-in formats.

## Reference-analysis discipline
For every GR-MEGA feature, label it:
- Manual-confirmed: cite manual revision, section and page.
- Interpretation: explain uncertainty.
- Proposal: GRANULAR SYNTH design recommendation.
- Unverified: evidence still required.

Never present assumptions as manufacturer specifications. Verify numeric limits against the actual target manual revision.

## Development phases and gates
1. Reference research and feature map.
2. Product requirements and release scope.
3. DSP/application architecture.
4. UI/UX specification.
5. Implementation plan and acceptance criteria.
6. Incremental implementation.
7. Testing, profiling and optimization.
8. Packaging and release.

Do not skip gates without owner approval. Do not attempt to build the entire instrument in one task.

## Claude Code workflow
- Inspect the repository and relevant docs before editing.
- Work on a dedicated feature branch.
- Make small, reviewable commits.
- Add/update tests with implementation.
- Run builds and relevant tests; report exact commands/results.
- Open a pull request for substantial work; do not merge it without review.
- Report changed files, known limitations, performance implications and unresolved risks.

## Documentation
Maintain the project documents listed in docs/README.md. Keep docs/DECISIONS_LOG.md and docs/OPEN_QUESTIONS.md current.

## Current authorization

**Status: APPROVED BY OWNER — DEC-061, DEC-062 and DEC-063 (2026-12-15).**

**Current phase:** Phase 3 — Architecture Closure. Phases 1–2 are merged. The consolidated Phase 3 closure package was merged in PR #20. Phase 3 itself remains open; SG-00…SG-11 are not closed by the documentation package or the build foundation.

**Previously recorded owner authorization:** Milestone A — framework-independent C++20 build/test foundation, including builds and tests. DEC-061/062 now authorize synchronization and stabilization of that foundation, the core value types and borrowed process-boundary views, the bounded A0 safeguard port, and macOS 15 Debug/Release CI validation on `implementation/standalone-core-mainline`. PR #25 is the active Draft implementation PR.

**Authorized work:**
- Repository inspection and synchronization.
- Framework-independent C++20 core build/test maintenance.
- Existing domain value types, borrowed bus/process views and render-capacity validation.
- Warning policy, floating-point compiler constraints, no-framework include guard, CMake presets and test-only RtGuard instrumentation.
- Debug/Release builds and CI validation on macOS 15.
- Documentation and requirements/evidence traceability within the approved scope.

**Not authorized:**
- Production DSP, audio callback or audio-engine implementation.
- Grain scheduling, sampler, voices, effects, sequencer runtime or real-time queues.
- JUCE, AppKit, SwiftUI, CoreAudio, CoreMIDI or other framework/host/device integration.
- Framework/toolchain lock-in or minimum macOS / architecture commitment.
- Final public parameter IDs, parameter registry semantics or persistence schema.
- Numeric CPU, memory, grain, voice or latency budgets; benchmark execution or performance claims.
- AU/VST3 implementation, scope expansion, merge of PR #25 before CI and technical review, release or tag creation.

**Next implementation increment:** complete macOS 15 Debug and Release CI for PR #25, inspect all seven CTest results, and resolve any build/test defects within the existing framework-independent scope. No new runtime feature is included.

**Owner authority:** Adam has final authority. DEC-061…063 are recorded as owner-approved in `docs/DECISIONS_LOG.md`. Do not infer approval of any later scope from these decisions.


## Current governance addendum — 2026-12-22

This addendum supersedes conflicting role and authorization snapshots elsewhere in this file **only after the governance reconciliation containing it is merged to `main`**. Until then, it is proposed branch content and does not activate authority on `main`.

- **Codex — Builder only.** Implements work within reconciled owner-approved engineering scope; may test, document, commit and prepare PRs. No self-review or autonomous merge.
- **Claude Code — Independent Reviewer only, read-only.** Reviews the exact current PR HEAD, diff, requirements, tests and CI; reports APPROVE / REQUEST CHANGES / BLOCKED. No file edits, implementation, commits, PR creation or merge.
- **Adam — Product Owner.** Final authority for product and musical behavior, scope and release.
- **ChatGPT — Architecture and Governance.** Planning, architecture, risk and governance coordination; does not replace owner approval or independent review.

**Authorization basis:** The reconciliation recognizes the historical owner approvals recorded in PR #58 (DEC-068, DEC-077 v1, DEC-076, DEC-078) and PR #60 (DEC-079). DEC-068 authorizes incremental framework-independent C++20 R1 audio-engine implementation within its stated exclusions. DEC-077 v1 limits delegated decisions to internal engineering that does not change musical or user-visible behavior. DEC-079 is limited to Sampler cursor ownership/lifetime integration without musical behavior changes. These records were absent from the starting `main`; their historical approval is not misrepresented as prior presence on `main`.

**DEC-077 v2:** Adam approved the v2 role and review model on 2026-12-22, subject to the conditions in `docs/DECISIONS_LOG.md`. It supersedes v1 prospectively only after the reconciliation is merged to `main`.

**Mandatory controls:** Every PR requires independent Claude Code review of the exact current HEAD and exact-HEAD CI success. No unresolved Critical or High findings. Musical/output semantics, Granular/Sampler playback behavior, public parameters, product scope, platform/framework and release decisions remain owner-reserved.

**Merge and release controls:** Autonomous/delegated merge is **DISABLED**. Do not auto-apply after reviewer approval. Do not merge PRs, enable auto-merge, create release tags, publish artifacts or declare R1 complete. Merge is a manual owner-controlled action until independent reviewer identity and GitHub review-recording provenance are verifiable and all required gates pass. No agent has release authority.

**Source of truth:** GitHub `main` remains canonical. Decisions in unmerged PRs or branches do not automatically apply to `main`. Verify the target branch's current decision log and this addendum before execution.
