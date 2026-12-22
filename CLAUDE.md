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

**Owner-approved implementation scope:** DEC-061/062/063 remain the governance and foundation history. DEC-064 through DEC-067 authorize runtime lifecycle, ownership transfer, activation coordination and the Audio Path contract. DEC-068 (2026-12-18) supersedes the previous prohibition on production DSP and authorizes incremental implementation of the R1 framework-independent C++20 audio engine through tested vertical slices.

**Current target:** a headless engine core for four independent layers, each selecting Granular or Sampler. Work proceeds in small branches and PRs: DSP primitives → Sampler → Granular → voice/layer runtime → four-layer render → offline renderer → measured resource/RT validation.

**Standing constraints:** no render-thread allocation/deallocation, locks, waits, I/O, logging or UI/framework calls. Decode, preparation, allocation and reclamation remain off-render. Resource capacities must be caller-supplied/prepared; do not invent production voice/grain/CPU/RAM budgets or supported sample-rate/buffer guarantees. No CoreAudio/CoreMIDI, device callback, framework, app UI or AU/VST3 adapter within the engine milestone.

**Approval and merge authority:**
- Under DEC-077 and within DEC-068, Claude Code may mark decisions **Approved under standing delegation** only for internal engineering that does not change musical or user-visible behavior: refactors, tests, CI/tooling, internal memory/lifecycle/ownership plumbing, and output-preserving performance work (bit-identical or within already-approved golden tolerances).
- Any decision changing sound or instrument behavior remains **Proposed** until Adam explicitly approves it. This includes DSP semantics, interpolation, envelopes, grain scheduling, gain/mixing, pitch/loop behavior, voice allocation/stealing/retirement, parameter meanings/ranges/defaults/public IDs, persistence formats, R1 requirements, DEC-030 behavior, GR-MEGA mapping, and scope/framework/platform/target changes.
- Adam's standing merge delegation remains conditional: merge only after relevant exact-head CI passes, required independent review is recorded, and no material unresolved risk remains. An agent's approval of an internal engineering decision does not substitute for required code review or CI.
- Do not fabricate independent review. No Release, publication or version tag is authorized.

**Workflow:** inspect source and decisions first; use dedicated branches and small commits; add tests with every implementation; run exact-head macOS Debug/Release and relevant Linux TSan; report exact evidence, limitations and progress in Hebrew. Do not skip acceptance gates or claim full real-time safety without evidence.
