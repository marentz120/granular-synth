# GRANULAR SYNTH — Implementation Status

**Updated:** 2026-11-30  
**Owner authorization:** Explicitly granted for implementation, builds, tests and hardware measurements.  
**Active branches:** `implementation/standalone-core-foundation` (PR #14), `implementation/core-domain-types` (PR #15), `implementation/audio-buffer-views` (PR #16), `implementation/process-block-view` (PR #17) and `implementation/render-capacity` (stacked on PR #17)  
**Execution scope:** macOS Standalone first (DEC-043); framework-independent core only until Q-T01/Q-T03 are resolved.

## Current milestone

### Milestone A — Build and test foundation

**State:** Implemented locally; awaiting macOS CI evidence.

Delivered:
- Root CMake project with a framework-independent `gs_core` interface target.
- C++20 compile-feature requirement and compiler-extension mode disabled.
- Headless CTest smoke target.
- Debug/Release macOS GitHub Actions workflow.
- Build instructions and dependency-free baseline (no third-party runtime or test framework).
- Owner authorization recorded in `CLAUDE.md` and the implementation handoff.

### Milestone B — Core domain value types

**State:** Initial value types implemented and locally verified; API remains internal/provisional.

Added:
- `FrameCount`, `SampleOffset` and `Generation` value types.
- `LayerIndex` factory constrained to the four approved R1 layers.
- `SampleRate` finite-positive representation validation only; no supported-rate range is implied.
- Boundary tests for layer indices, zero/last/out-of-range sample offsets, generation equality and invalid sample-rate representations.

No event-ordering policy, parameter IDs, DSP, process context, numeric resource limits or device behavior was introduced.

### Milestone B — Borrowed audio bus views

**State:** Implemented and locally verified; framework-neutral value/view layer only.

Added `BasicAudioBusView<float/const float>` for explicit inactive, mono and stereo views. Creation validates channel count and exact frame extents, including zero-frame callbacks. The view is non-owning and documents that backing storage is borrowed for the process call only. Tests cover valid/invalid layouts, extent mismatch, inactive buses, read-only views and zero-frame stereo.

### Process block view

**State:** Implemented and locally verified; borrowed process envelope only.

Added `ProcessBlockView` containing the main output, four layer outputs, physical input bus list, four logical layer input routes, frame count, validated sample rate and optional borrowed context pointer. Factory validation rejects any bus whose frame extent differs from the current block. The view does not define event ordering, transport semantics or processing behavior.

### Render capacity and lifecycle-generation validation

**State:** Implemented and locally verified (Linux GCC/Clang). macOS CI result: see the PR for `implementation/render-capacity`.

Added `RenderCapacity` (`include/granular/core/render_capacity.hpp`): a trivially copyable value carrying a caller-declared maximum frame count and the lifecycle `Generation` it was prepared for. The factory rejects a zero maximum; no product maximum is hardcoded. `admits(frames)` is an inclusive upper bound; `is_current_for(active)` is exact equality, so older and newer generations are both rejected and no ordering or rollover policy is implied (consistent with the per-namespace generation rules in the Phase 3 rollover proof).

`ProcessBlockView::create` now also takes the declared `RenderCapacity` and the active `Generation`, rejecting a stale/non-active generation or a block exceeding capacity before the existing bus-extent checks. The validated capacity is exposed via `capacity()`. The borrowed-lifetime contract is unchanged; no allocation, locking or I/O was added.

Test coverage added: zero capacity rejected; single-frame and max-`size_t` capacities; inclusive boundary; overflow; exact/older/newer/advanced generation; `uint64` extremes do not alias; zero-frame block accepted with valid capacity and rejected with stale generation; empty physical-input list; extent mismatch for the main output, each of the four layer outputs, physical input and each of the four layer inputs. Each negative case changes exactly one field of an accepted baseline. Previously the main-output and layer-input mismatch paths had no test.



### Executed verification

| Environment | Configuration | Result |
|---|---|---|
Render-capacity increment (2026-11-30), all with `-Werror` on top of the project warning set:

| Environment | Configuration | Result |
|---|---|---|
| GCC 13.3.0, CMake 3.28.3, Linux (Ubuntu 24.04) | Debug | PASS — 5/5 |
| GCC 13.3.0, CMake 3.28.3, Linux | Release | PASS — 5/5 |
| Clang 18.1.3, CMake 3.28.3, Linux | Debug | PASS — 5/5 |
| Clang 18.1.3, CMake 3.28.3, Linux | Release | PASS — 5/5 |
| GCC 13.3.0 + ASan/UBSan (`-fno-sanitize-recover=all`) | Debug | PASS — 5/5 |
| clang-tidy 18 (bugprone, performance, clang-analyzer) on new/changed tests and headers | — | 0 findings |
| Mutation check: 9 deliberate defects in the new validation logic | Debug | 9/9 detected |

Tests use explicit failure returns, not `assert`, so Release results are not hollowed out by `NDEBUG`. This is local Linux evidence, not a macOS result.

Earlier increments (recorded 2026-11-28): GNU 14.2.0 Debug/Release and Clang 17.0.0 Debug — 4/4.

### CI status

Root cause of the cancelled runs on PRs #14–#17 identified: GitHub rejects the `macos-14` image (check-run annotation: "The configuration 'macos-14-arm64-us-default' is not supported"), so jobs were cancelled before a runner was assigned. `implementation/render-capacity` switches the workflow to `macos-15` (arm64 only; runner OS is not a deployment-target decision — Q-T03 remains open). PRs #14–#17 themselves still have no macOS evidence; their branches were not modified.

## Explicitly not implemented

- No JUCE, AppKit or SwiftUI dependency or application shell.
- No CoreAudio/CoreMIDI device integration.
- No production DSP, grain scheduler, sampler, voice engine or FX.
- No parameter registry/public IDs.
- No project persistence implementation.
- No AU/VST3 code.
- No hardware measurement or real-time safety claim.

## Repository synchronization findings (2026-11-30) — owner decisions required

- **Duplicate build foundations.** The A0 skeleton (PR #7, folded into the docs chain by PR #10; `gs::core`, `src/core`, `CMakePresets.json`, RtGuard test harness, macOS 15 CI green) and Milestone A (PR #14 onwards; header-only `GranularSynth::Core`, `include/granular/core`) both define the root `CMakeLists.txt`, `.gitignore` and CI. They cannot both land. `CLAUDE.md` designates the PR #14–#17 stack as the implementation line; the A0 line has not been formally retired. Owner decision required: retire A0, or port its RtGuard/warnings/no-framework guard into the Milestone A stack.
- **Stale stack base.** `phase3/architecture-completion-audit` (PR #6 head) is 576 docs-only commits ahead of the point PR #14 branched from (`9190eda`). A trial merge onto the PR #17 tip is conflict-free (only `docs/README.md` overlaps, auto-merged). No rebase or merge was performed.
- **Two parallel doc chains.** PRs #9–#13 branch from an older PR #6 commit (`10165e2`) and are 801 commits behind PR #6's head.

## Remaining architecture gates

- Q-T01/Q-L04: framework and licence/legal approval.
- Q-T03: minimum macOS and supported architecture approval.
- Q-T07: measured global grain budget and deterministic overload limits.
- Q-T12: complete semantic parameter descriptor manifest and owner review.
- Q-T15: final container schema/codec/migration and durability evidence.
- Q-T16/Q-T17: decoder/device-rate/buffer validation on approved macOS hardware.

## Next implementation increment

Done: render-capacity and lifecycle-generation validation. Next: design bounded real-time infrastructure with explicit producer topology and saturation tests. Event ordering (AR-01), voice/grain overload (AR-02), parameter registry (Q-T12), framework (Q-T01) and target OS/architectures (Q-T03) remain gated.

## Progress accounting

- Milestone A source/build foundation: implemented; macOS CI proof pending.
- Milestone B core domain types: initial increment implemented and tested.
- Render capacity / generation validation: implemented and tested locally.
- Local verification: 4 compiler/configuration combinations plus sanitizers passed (5/5 each).
- macOS CI: pending.
- Product implementation: initial foundation only; no audio product behavior yet.
- Phase 3 / R1 release readiness: not closed.
