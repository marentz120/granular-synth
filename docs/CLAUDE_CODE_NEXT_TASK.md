# Claude Code — Immediate Implementation Task

> **Status (2026-11-30):** Completed on `implementation/render-capacity` (stacked on PR #17). See `docs/IMPLEMENTATION_STATUS.md`. A new task must be defined before further work.

**Repository:** `marentz120/granular-synth`  
**Branch:** `implementation/process-block-view`  
**Current PR:** #17 (draft; do not merge)  
**Priority:** Continue authorized framework-independent core implementation.

## Objective

Implement validated render capacity and lifecycle-generation checks in the existing core process-block model. This is a bounded core-infrastructure task; it must not choose an application framework, device API, plugin SDK, deployment target or product performance budget.

## Required repository reading

Before editing, read:
- `CLAUDE.md`
- `docs/IMPLEMENTATION_STATUS.md`
- `docs/DECISIONS_LOG.md`
- `docs/OPEN_QUESTIONS.md`
- `include/granular/core/types.hpp`
- `include/granular/core/process_block_view.hpp`
- Existing core tests and `CMakeLists.txt`

Confirm the current branch and PR stack before changing files.

## Implementation requirements

1. Add a small framework-independent `RenderCapacity` value type:
   - Carries a caller-supplied maximum frame count and lifecycle `Generation`.
   - Factory rejects a zero maximum capacity.
   - Exposes a clear predicate for whether a requested block frame count is within capacity.
   - Does not invent or hardcode a product maximum.

2. Extend `ProcessBlockView` creation/validation to receive the declared capacity and the currently active generation:
   - Reject a block whose frame count exceeds the declared capacity.
   - Reject a capacity whose generation is stale relative to the active generation.
   - Preserve the existing bus extent/layout validation and borrowed-lifetime contract.
   - Expose only the getters needed by callers; keep the API minimal.

3. Add focused unit tests for:
   - Zero capacity rejected.
   - Zero-frame block accepted when capacity is valid.
   - Exact capacity boundary accepted.
   - Capacity overflow rejected.
   - Matching generation accepted.
   - Stale generation rejected.
   - Existing valid and invalid bus extent cases remain covered.

4. Update build/test registration and `docs/IMPLEMENTATION_STATUS.md`.

## Constraints

- Do not choose JUCE, AppKit, SwiftUI, CoreAudio, CoreMIDI, AU or VST3.
- Do not define event ordering, voice/grain overload policy, queue topology, parameter IDs, sample-rate support ranges, CPU/RAM/grain budgets or persistence formats.
- Do not add locks, heap allocation, I/O or other callback-time behavior.
- Do not change requirements or close open questions by implication.
- Do not merge PR #17 or any earlier PR in the stack.
- Do not claim macOS or hardware validation unless actually run on that target.

## Verification

Run the existing test suite plus the new tests in available Debug and Release configurations. If available, also run a second compiler. Report exact commands, compiler/CMake versions, test counts and results. Keep local Linux evidence separate from macOS CI/hardware evidence.

## Completion report

When done, provide:
- Commit SHA and changed files.
- Test matrix with exact pass/fail counts.
- Updated PR #17 head SHA.
- Remaining gates/blockers.
- Any deviation from this task and why.

Execute this task directly; do not return another readiness-only report and do not ask the owner routine implementation questions.
