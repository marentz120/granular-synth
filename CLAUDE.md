# GRANULAR SYNTH — Shared Agent Instructions

These instructions apply to Claude Chat and Claude Code. The repository is the project source of truth.

## Mission
Develop GRANULAR SYNTH, a professional granular synthesizer for macOS. Proposed targets: standalone app, AU, and VST3. The primary functional benchmark is Tasty Chips GR-MEGA. Official support/manual source: https://www.tastychips.nl/gr-mega-support-page/

Use GR-MEGA as a functional reference only. Do not copy proprietary firmware or source code.

## Roles
- Human owner: final product and scope authority.
- Claude Code: primary implementation author for authorized engineering tasks. Write the production code, tests, debugging fixes and code-level documentation.
- ChatGPT: technical lead and independent reviewer. Define bounded tasks, review architecture and diffs, check requirements/acceptance coverage, challenge real-time safety and test claims, and report blockers to the owner.
- Claude Chat: research, reference analysis, specifications, technical options, task preparation and review preparation.

Claude Code should proceed with the currently authorized task in `docs/CLAUDE_CODE_NEXT_TASK.md` without waiting for another readiness-only report. For subsequent tasks, follow the authorization boundaries below. Do not claim another agent approved a decision unless that approval is recorded in the repository or explicitly supplied by the owner.

## Source of truth
Before acting, read this file and relevant docs. Check the decisions log, open questions, implementation status and current repository/branch/PR state. Record durable decisions, requirements and implementation outcomes here; chat history is not the source of truth. Never silently change approved requirements.

## Engineering principles
- Professional sound quality and stable real-time performance are mandatory.
- No blocking I/O, mutex waits, or unpredictable operations in the audio callback.
- Avoid heap allocation/deallocation in the audio callback.
- Define bounded resource limits and deterministic overload behavior only when supported by approved requirements or measured evidence.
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
- Inspect the repository, current branch, open PR stack and relevant docs before editing.
- Work only on the task's explicitly named branch; do not create competing branches unless the task requests it.
- Make small, reviewable commits and keep the existing stacked PR base relationships intact.
- Add/update tests with implementation.
- Run builds and relevant tests; report exact commands, compiler/tool versions and results.
- Update `docs/IMPLEMENTATION_STATUS.md` with verified facts only.
- Open a pull request only when the task explicitly requests one; otherwise commit to the named existing branch.
- Never merge PRs, create releases/tags, or rewrite history without owner approval.
- Report changed files, known limitations, performance implications, test evidence and unresolved risks.

## Documentation
Maintain the project documents listed in docs/README.md. Keep docs/DECISIONS_LOG.md, docs/OPEN_QUESTIONS.md and docs/IMPLEMENTATION_STATUS.md current.

## Current authorization (2026-11-28)
The owner explicitly authorized implementation, builds, tests and hardware measurements. The authorization covers incremental, framework-independent C++20 core implementation and headless build/test infrastructure within the existing Standalone-first boundary. The owner has now designated Claude Code as the primary implementation author, with ChatGPT providing technical direction and independent review.

Currently authorized:
- Continue implementation on the existing stack, beginning from `implementation/process-block-view`.
- Implement framework-independent core value types, validated views, capacity/lifecycle validation and other narrowly scoped core infrastructure when these do not decide unresolved architecture questions.
- Add deterministic unit tests, run available local builds, and update implementation status.
- Perform hardware measurements only on available/approved target hardware and clearly distinguish them from cross-platform local tests.
- Use the next task in `docs/CLAUDE_CODE_NEXT_TASK.md` as the immediate execution instruction.

Still not authorized without explicit owner approval:
- JUCE/AppKit/SwiftUI application shell, audio-device integration, production DSP, host adapters or UI while their specific architecture gates remain unresolved.
- Framework/toolchain lock-in, minimum macOS/Universal 2 commitment or public parameter-ID commitment.
- Numeric CPU/RAM/grain limits or performance claims without approved-target measurements.
- AU/VST3 implementation under the current DEC-043 Standalone-first boundary.
- Resolving or bypassing open architecture gates, scope expansion, PR merge or release/tag creation.

The prior Milestone A readiness-only prerequisite is superseded by the owner's explicit implementation authorization and the current task file. Do not stop for another readiness report; execute the authorized task and report evidence.
