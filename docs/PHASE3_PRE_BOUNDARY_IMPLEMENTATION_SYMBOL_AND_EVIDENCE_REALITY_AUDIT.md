# Phase 3 — Pre-Boundary Implementation Symbol & Evidence Reality Audit

**Audit date:** 2026-12-01  
**Status:** repository inspection only; no production code changed by this audit  
**Scope:** compare PRE-BND-01…14 against the actual source present on the separate Milestone A/B implementation stack through PR #18. This audit branch is PR #6's documentation branch and does not contain that implementation stack.

## 1. Repository and branch reality

The latest inspected PR #6 is open, Draft and unmerged at `70941e93958e909dfc02f1ddc4f12eab5f63d68a` (106 changed files; 1,070 commits). Its head branch is `phase3/architecture-completion-audit`.

A separate, stacked implementation line exists:
- PR #14, `implementation/standalone-core-foundation`: build/test foundation.
- PR #15, `implementation/core-domain-types`: domain value types.
- PR #16, `implementation/audio-buffer-views`: borrowed audio bus views.
- PR #17, `implementation/process-block-view`: borrowed process-block envelope.
- PR #18, `implementation/render-capacity`: declared render-capacity and generation validation, plus a CI runner configuration change.

PR #14 is based on an older PR #6 commit (`9190eda…`), and the implementation PRs are stacked on one another. They are not merged into PR #6 or main. Therefore their symbols are real source artifacts on their respective branch stack, but they are not part of PR #6's tree and cannot be described as integrated into the architecture branch. PR #18's latest inspected head is `fb6ce0cd317aed1df29fefd83bae48582da872c4`.

## 2. Exact implementation inventory inspected

| Source path | Concrete symbols / behavior | What the source establishes | What it does not establish |
|---|---|---|---|
| `include/granular/core/types.hpp` | `FrameCount`, `SampleOffset`, `Generation`, `LayerIndex`, `SampleRate`, `kLayerCount` | Small framework-independent value types; four-layer index bound; finite-positive sample-rate representation | No supported device-rate matrix, transaction identity, reservation ledger, resource ownership or product DSP |
| `include/granular/core/audio_bus_view.hpp` | `BasicAudioBusView<float/const float>`, `AudioBusView`, `ConstAudioBusView` | Non-owning mono/stereo/inactive bus view; channel-count and exact frame-extent validation; borrowed lifetime contract | No buffer allocation/ownership, callback registration, device lifecycle, queue, synchronization or quiescence |
| `include/granular/core/process_block_view.hpp` | `ProcessBlockView::create`, bus/context accessors | Non-owning process-call envelope; checks render-capacity generation, frame capacity and bus extents before returning a view; uses `std::optional` rejection | No process callback, event dispatch/order, worker, admission coordinator, side effect, DSP or proof of RT safety for a complete runtime |
| `include/granular/core/render_capacity.hpp` | `RenderCapacity::create`, `admits`, `is_current_for` | Caller-supplied nonzero frame maximum and exact generation equality; trivially-copyable value semantics; no hardcoded product maximum | No reservation of backing memory, pool sizing, global capacity, voice/grain slots, generation creation/rollover authority or memory reclamation |
| `tests/core_types_tests.cpp`, `tests/audio_bus_view_tests.cpp`, `tests/process_block_view_tests.cpp`, `tests/render_capacity_tests.cpp` | Focused CTest executables | Reported boundary tests for value validation, bus layouts/extents, borrowed process envelope, frame capacity and generation equality | No PRE-BND transaction/failure/release oracle, concurrency/fence test, allocation interception for a full callback, platform/hardware test or Phase 5 evidence |

The inspected headers are header-only value/view contracts. No concrete `ResourceCoordinator`, `ReservationID`, `LedgerRevision`, materialization permit, allocator, reader lease, worker executor, completion writer, retirement collector, callback anchor, MIDI queue-set owner, shutdown manifest or persistent disposal implementation was found in this implementation tree.

## 3. PRE-BND implementation reality matrix

Legend: **PARTIAL** = a narrow related value/view guard exists, but not the boundary contract; **ABSENT** = no corresponding implementation symbol was found in the inspected source tree. No row is VERIFIED for its full pre-boundary contract.

| Boundary | Related source symbol found | Reality | Evidence gap / closure blocker |
|---|---|---|---|
| PRE-BND-01 Root/document creation | None | ABSENT | No root transaction, root admission, document lifecycle or child-envelope reservation |
| PRE-BND-02 Decode/materialization | `FrameCount` only | ABSENT | No decoder, allocation permit, chunk growth, allocator gate or opaque-workspace bound |
| PRE-BND-03 Restore/migration | `Generation` value only | ABSENT | No parser, candidate state, staging reservation, migration or atomic restore publication |
| PRE-BND-04 Save/export | None | ABSENT | No serializer, reader lease, staging/durable destination or writer/result reconciliation |
| PRE-BND-05 Recording activation | None | ABSENT | No capture writer, pinned/writable pages, activation gate or finalization destination |
| PRE-BND-06 Global Freeze | None | ABSENT | No participant set, source lease, snapshot descriptor or four-layer safe-point publication |
| PRE-BND-07 Structural publication | `Generation` value only | ABSENT | No command queue, publication result, swap or retirement-credit reservation |
| PRE-BND-08 Worker/executor dispatch | None | ABSENT | No job/attempt/completion slot, executor, side-effect fence or retry closure |
| PRE-BND-09 Device/render activation | `RenderCapacity`, `ProcessBlockView` | PARTIAL | Validates a caller-supplied frame limit and generation when constructing a borrowed view; does not register/start callbacks, reserve scratch/pools, fence callbacks or activate a runtime generation |
| PRE-BND-10 MIDI producer/queue activation | None | ABSENT | No MIDI endpoint, producer topology, callback anchor, queue set or consumer drain |
| PRE-BND-11 Voice/grain slot admission | `RenderCapacity`, `ProcessBlockView` | PARTIAL | Block-frame admission is not voice/grain slot admission; no pool, slot claim, overload policy or render DSP |
| PRE-BND-12 Retirement/disposal | `Generation` value only | ABSENT | No retirement ticket, collector, disposal completion, persistent identity or release proof |
| PRE-BND-13 Callback-context registration/payload use | None | ABSENT | No stable dispatch anchor, payload admission seal, in-flight count, external no-future-entry fence or reclamation |
| PRE-BND-14 Shutdown seal/close-only dispatch | None | ABSENT | No accepted-operation manifest, seal revision, close-only dispatch or drain/quarantine protocol |

**Important interpretation:** `RenderCapacity` is a validated descriptor supplied by its caller. It is not a capacity reservation and does not prove that the memory or processing resources represented by that descriptor were actually allocated. Likewise, `ProcessBlockView::create` validates a borrowed envelope; it is not itself the first-side-effect boundary for device activation or voice/grain creation.

## 4. Evidence actually reported by the implementation PRs

The PR descriptions report local Linux builds/tests for PRs #14–#18. PR #18 reports GCC 13.3 / Clang 18.1 Debug and Release, ASan/UBSan, clang-tidy and mutation checks for its narrow render-capacity increment. These are reports in the PR description, not a new execution performed by this audit.

The implementation stack also reports that earlier macOS checks on PRs #14–#17 were cancelled because the configured `macos-14-arm64-us-default` runner was unsupported. PR #18 changes the workflow runner to macOS 15 arm64, but the inspected PR description explicitly says the new CI result is not yet claimed until it has run. No deployment-target approval follows from a runner label; Q-T03 remains open.

No source inspection or PR description establishes PRE-BND enforcement, platform callback quiescence, hardware behavior, total process-memory bounds, numeric voice/grain capacity, or real-time safety of a complete audio engine.

## 5. Architecture and decision consistency

- DEC-017/018 remain respected: four independent R1 layers and Granular/Sampler engines; this audit does not add Slice, Tape or Spectral implementation.
- DEC-019/020/021 are not implemented by the inspected value/view layer; no sequencer, live-input, Freeze, recording or controller behavior is implied.
- DEC-028's six-minute stereo-per-layer target is not proven by a frame-count descriptor.
- DEC-025/042 persistence and Source Snapshot semantics are not implemented by these headers.
- DEC-043 remains the execution boundary: Standalone-first. Approved AU/VST3 product formats (DEC-004/026) do not authorize host adapters or SDK work here.
- Q-T01/Q-T03/Q-T07/Q-T12/Q-T15/Q-T16/Q-T17 remain open as applicable. No owner decision or numeric limit is inferred.

## 6. Handoff state corrections

The evidence handoff register must no longer imply that no implementation exists anywhere. The accurate state is:
- PRE-BND-09 and PRE-BND-11: **IMPLEMENTED-UNVERIFIED only for the narrow frame-capacity/process-view sub-contract**; the full PRE-BND rows remain **EVIDENCE-BLOCKED / not implemented**.
- PRE-BND-01…08 and PRE-BND-10, PRE-BND-12…14: **no matching implementation symbol found** in the inspected stack.
- No PRE-BND row is VERIFIED.
- The implementation stack's separate branch/PR status is a synchronization blocker: PR #6 does not contain these source files, and the stacked implementation PRs remain unmerged.

## 7. Next work

Highest-value next task: **implementation-stack synchronization and admission-boundary contract gap plan**. First reconcile the two build foundations and the stale branch ancestry through owner-approved repository workflow; do not merge/rebase or rewrite PR history autonomously. In parallel, keep the next authorized core increment narrowly focused on a testable pre-boundary admission primitive only after its scope is authorized and the duplicate-foundation decision is resolved. Do not jump from `RenderCapacity` to a claimed global Resource Coordinator.

No code was changed by this audit. No DSP, Plugin Shell, AU/VST3 host work, benchmark, hardware test, Phase 5 execution or PR merge was performed.


## 8. Fresh repository-state reconciliation — 2026-12-02 09:05 UTC

This addendum supersedes the PR #6 head and changed-file count recorded in §1. Fresh GitHub metadata read during this run reports:

| Item | Current value |
|---|---|
| PR #6 | open, Draft, unmerged |
| PR #6 base | `main` @ `8229c15d457c05eb85f2d93093ad9ee418b9842a` |
| PR #6 head | `phase3/architecture-completion-audit` @ `fa7fec01233939acec494e063cf964a211afe083` |
| PR #6 changed files | 123 |
| PR #18 | open, Draft, unmerged |
| PR #18 base | `implementation/process-block-view` @ `4247f9b64e9a7c198447adffb824d05b4510cfec` |
| PR #18 head | `implementation/render-capacity` @ `fb6ce0cd317aed1df29fefd83bae48582da872c4` |

The current PR #6 head is not the older `70941e9…` value recorded in §1. The implementation source reviewed for this audit remains pinned to PR #18 head `fb6ce0c…`; no claim is made that those files are present in PR #6's tree.

### 8.1 Reconfirmed scope and evidence boundary

The fetched PR #18 description confirms the narrow increment: caller-supplied nonzero frame capacity, inclusive frame admission, exact generation equality, and ProcessBlockView validation. It reports Linux GCC/Clang, sanitizer, clang-tidy and mutation results. Those remain PR-reported local Linux evidence, not a new test execution in this audit.

PR #18 also changes the CI runner label to macOS 15 arm64, while explicitly withholding a successful macOS result until a run is observed. This does not resolve Q-T03 or establish a deployment target.

The PRE-BND matrix in §3 remains unchanged: PRE-BND-09 and PRE-BND-11 are PARTIAL only for narrow frame-capacity/process-view validation; all other boundaries remain ABSENT in the inspected #14–#18 source stack; no full PRE-BND row is VERIFIED. In particular, no Resource Coordinator, reservation receipt, materialization permit, reader lease, callback anchor, worker executor, retirement collector or shutdown protocol was established.

### 8.2 Decision and synchronization guard

PR #6 and PR #18 remain separate, open Draft proposals. No merge, rebase, cherry-pick, branch update or file transfer was performed. The A0 versus Milestone A/B foundation choice remains unresolved; the recommendation in PR #18 is not owner approval.

DEC-017/018, DEC-025/042 and DEC-043 remain the controlling product constraints. Standalone-first remains active; AU/VST3 host work remains deferred. Q-T01/Q-T03/Q-T07/Q-T12/Q-T15/Q-T16/Q-T17 and AC-AUD-028 remain open as applicable. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124; neither metric is promoted by this metadata correction.

**Next task:** extend the symbol crosswalk only when a new implementation PR/head exists or a selected source line is explicitly authorized. Until then, the highest-value safe work is to maintain this source-pinned evidence boundary and avoid duplicating already indexed gap analyses.
