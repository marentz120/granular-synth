# GRANULAR SYNTH — Shared Agent Instructions

These instructions apply to Claude Chat and Claude Code. The repository is the project source of truth.

## Mission
Develop GRANULAR SYNTH, a professional granular synthesizer for macOS. Proposed targets: standalone app, AU, and VST3. The primary functional benchmark is Tasty Chips GR-MEGA. Official support/manual source: https://www.tastychips.nl/gr-mega-support-page/

Use GR-MEGA as a functional reference only. Do not copy proprietary firmware or source code.

## Roles
- Human owner (Adam): final product, musical behavior, scope and release authority.
- Claude Code: implementation, tests, debugging and code documentation, subject to the current authorization section below.
- ChatGPT: architecture and technical direction, planning, governance, milestone gates and risk assessment.

### Proposed future roles — DEC-077 v2 (not active)

The following assignments are proposed only. They do not replace the active roles above unless DEC-077 v2 receives explicit owner approval and is recorded as approved in the canonical decision log:
- Codex — proposed Builder.
- Claude Code — proposed read-only Reviewer.
- ChatGPT — proposed architecture and governance role.

DEC-077 v2 remains proposed and pending explicit owner approval. Its proposed delegated merge authority is unavailable unless and until the decision is approved and independent review provenance is verifiable. Do not claim another agent approved a decision unless that approval is recorded in the repository or explicitly supplied by the owner.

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

## Claude Code workflow (active instructions)
- Inspect the repository and relevant docs before editing.
- Work on a dedicated feature branch.
- Make small, reviewable commits.
- Add/update tests with implementation.
- Run builds and relevant tests; report exact commands/results.
- Open a pull request for substantial work; do not merge it without review.
- Report changed files, known limitations, performance implications and unresolved risks.

## Documentation
Maintain the project documents listed in docs/README.md. Keep docs/DECISIONS_LOG.md and docs/OPEN_QUESTIONS.md current.

## Proposed future workflows — DEC-077 v2 (not active)

If DEC-077 v2 is explicitly approved, Codex would act as Builder: inspect the repository, implement only authorized work, test and document it, and prepare reviewable commits and PRs. Claude Code would act as Reviewer only: inspect the exact PR head and evidence read-only, record findings and an outcome through a verifiable independent identity, and never implement or merge. These proposed workflows do not grant current authority.

## Authorization record and current limits

This section records authorization as documented on the `main` base used for this file (DEC-061, DEC-062 and DEC-063, approved 2026-12-15). It is a historical authorization snapshot, not a current authorization for PRs or work described only on open branches. Check the canonical decisions on the actual target branch before acting. Decisions in unmerged PRs do not apply to `main`.

**Current phase:** Phase 3 — Architecture Closure. Phases 1–2 are merged. The consolidated Phase 3 closure package was merged in PR #20. Phase 3 itself remains open; SG-00…SG-11 are not closed by the documentation package or the build foundation.

**Previously recorded owner authorization:** Milestone A — framework-independent C++20 build/test foundation, including builds and tests. DEC-061/062 recorded synchronization and stabilization of that foundation, the core value types and borrowed process-boundary views, the bounded A0 safeguard port, and macOS 15 Debug/Release CI validation on `implementation/standalone-core-mainline`. The PR #25 reference below is retained as historical context and must not be treated as the active PR without checking GitHub.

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

**Next implementation increment (historical):** the recorded next step was macOS 15 Debug and Release CI for PR #25. Verify current PR state and merged decisions before treating this as an active task. No authority for later scope is inferred here.

**Owner authority:** Adam has final authority. DEC-061…063 are recorded as owner-approved in `docs/DECISIONS_LOG.md`. Do not infer approval of any later scope from these decisions.
