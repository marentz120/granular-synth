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

**Current phase:** Phase 3 — Architecture Closure. Phases 1–2 are merged. Phase 3 remains open and unapproved; PR #6 is a Draft and must not be merged until its closure package and owner receipts are reviewed.

**Previously recorded owner authorization:** Milestone A — the framework-independent C++20 build and test foundation, including builds and tests. This does not authorize DSP, audio-engine behavior, a framework, host integration, UI, benchmarks or hardware performance claims. Existing implementation PRs #14–#18 remain Draft and unmerged; their presence is not equivalent to acceptance or merge approval.

**Authorized work under the existing scope:**
- Repository inspection, documentation review and branch/PR synchronization.
- Build-system maintenance and CI execution for the existing framework-independent core.
- Debug/Release builds and tests for existing code, including macOS CI validation.
- Stabilization and defect correction strictly within the existing core value-type, borrowed-view and render-capacity foundations.
- Documentation consolidation, decision/approval tracking and requirements traceability.
- Preparation of narrow implementation assignments for owner review.

**Not authorized:**
- Production DSP, audio callback or audio-engine implementation.
- Grain scheduling, sampler, voices, effects, sequencer runtime or real-time queues.
- JUCE, AppKit, SwiftUI, CoreAudio, CoreMIDI or any other framework/host/device integration.
- Framework/toolchain lock-in or minimum macOS / architecture commitment.
- Final public parameter IDs, parameter registry semantics or persistence schema.
- Numeric CPU, memory, grain, voice or latency budgets; benchmark execution or performance claims.
- AU/VST3 implementation, scope expansion, merge of PR #20 or PR #22 without separate technical review, release or tag creation. PR #6 and PRs #14–#18 are closed as superseded; their source history is retained. Governance PR #19 was merged under the explicit DEC-061…063 owner approval.

**Next Claude Code milestone proposed:** Milestone A — Foundation Synchronization and CI Validation. Scope is limited to synchronizing the existing PR #14–#18 stack against the reviewed architecture baseline and obtaining macOS 15 Debug/Release CI evidence. No new runtime feature is included. This assignment is **APPROVED under DEC-061**. Porting the listed A0 safeguards into Milestone A is **APPROVED under DEC-062**, subject to the bounded scope and tests in the decision record.

**Owner authority:** Adam has final authority. No recommendation, PR description, agent instruction or historical implementation constitutes approval of a new decision. Do not mark a proposal Approved until an explicit owner approval receipt is recorded.
