# GRANULAR SYNTH — Project Documentation

## Current execution boundary

**macOS Standalone first** under DEC-043. AU/VST3 remain approved R1 product formats but their engineering and host research are deferred until the Standalone readiness gate. Phase 3 remains open.

## Canonical product and engineering documents

| Document | Purpose | Status |
|---|---|---|
| [PRODUCT_VISION.md](PRODUCT_VISION.md) | Product intent and benchmark | Current product vision |
| [R1_PRODUCT_SPECIFICATION.md](R1_PRODUCT_SPECIFICATION.md) | Approved R1 behavior and release scope | Approved |
| [GRANULAR_SYNTH_REQUIREMENTS.md](GRANULAR_SYNTH_REQUIREMENTS.md) | Requirement inventory and release tiers | Canonical requirements |
| [R1_ACCEPTANCE_CRITERIA.md](R1_ACCEPTANCE_CRITERIA.md) | Product-level acceptance criteria | Coverage complete; execution pending |
| [DSP_ARCHITECTURE.md](DSP_ARCHITECTURE.md) | Consolidated DSP/application architecture and implementation boundary | Architecture proposal; technical gates open |
| [PHASE3_STANDALONE_CLOSURE_DOSSIER.md](PHASE3_STANDALONE_CLOSURE_DOSSIER.md) | Canonical Phase 3 closure decisions, dependencies and evidence requirements | Phase 3 remains open |
| [PHASE3_STANDALONE_ARCHITECTURE_READINESS_GATE.md](PHASE3_STANDALONE_ARCHITECTURE_READINESS_GATE.md) | SG-00…SG-11 objective readiness criteria | Gates remain open |
| [DECISIONS_LOG.md](DECISIONS_LOG.md) | Product and technical decision authority | Living; DEC-061…063 owner-approved 2026-12-15; DEC-077 v2 proposed |
| [OPEN_QUESTIONS.md](OPEN_QUESTIONS.md) | Remaining owner and technical decisions | Living |
| [IMPLEMENTATION_STATUS.md](IMPLEMENTATION_STATUS.md) | Current implementation and CI evidence | Updated 2026-12-15 |
| [SOURCE_ARCHIVE_INDEX.md](SOURCE_ARCHIVE_INDEX.md) | Index of historical Phase 3 source documents preserved on the original branch | Archive; not an active work queue |

## Supporting domain specifications

- [AUDIO_IO_SPECIFICATION.md](AUDIO_IO_SPECIFICATION.md)
- [FREEZE_BEHAVIOR_SPECIFICATION.md](https://github.com/marentz120/granular-synth/blob/phase3/architecture-completion-audit/docs/FREEZE_BEHAVIOR_SPECIFICATION.md)
- [MIDI_SPECIFICATION.md](MIDI_SPECIFICATION.md)
- [SAMPLER_SPECIFICATION.md](SAMPLER_SPECIFICATION.md)
- [SAMPLE_AND_STATE_LIFECYCLE_SPECIFICATION.md](https://github.com/marentz120/granular-synth/blob/phase3/architecture-completion-audit/docs/SAMPLE_AND_STATE_LIFECYCLE_SPECIFICATION.md)
- [THREADING_AND_OWNERSHIP_SPECIFICATION.md](https://github.com/marentz120/granular-synth/blob/phase3/architecture-completion-audit/docs/THREADING_AND_OWNERSHIP_SPECIFICATION.md)
- [PARAMETER_ID_SPECIFICATION.md](https://github.com/marentz120/granular-synth/blob/phase3/architecture-completion-audit/docs/PARAMETER_ID_SPECIFICATION.md)
- [LIVE_PERFORMANCE_SPECIFICATION.md](LIVE_PERFORMANCE_SPECIFICATION.md)

## Governance and implementation

- [DEC-077 v2 proposal](DEC-077-v2-proposal.md) — proposed and pending explicit owner approval; not active repository instruction.
- DEC-061…DEC-063 were approved by Adam on 2026-12-15. This is their recorded approval date, not a complete current authorization summary.
- Milestone A remains the single build foundation; the bounded A0 safeguards and core-type/process-view work are consolidated on `implementation/standalone-core-mainline`.
- PR #19 (governance) is merged. PR #25 (Milestone A/B foundation) is merged.
- PR #6, #7, #10 and PRs #14–#18 are closed as superseded. PR #20 is the consolidated documentation package.
- At the `main` baseline used by this documentation, no production DSP, audio callback, device integration, framework shell or R1 sound-generation behavior was recorded as implemented. Check current PRs and target-branch history before treating this as current implementation status.

For the complete historical Phase 3 document inventory, use [SOURCE_ARCHIVE_INDEX.md](SOURCE_ARCHIVE_INDEX.md).
