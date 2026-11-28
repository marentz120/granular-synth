# Testing Strategy

**Status:** Initial principles.

## DSP unit tests
- Grain window/envelope output and edge cases.
- Sample interpolation and playback boundaries.
- Scheduler rate, duration and bounded-capacity behavior.
- Pitch/time mapping and parameter scaling.
- Modulation routing, smoothing and clamping.
- Voice allocation, release and stealing.

## Real-time safety
- Detect audio-thread allocations and blocking where feasible.
- Stress dense polyphony and maximum configured grain count.
- Test CPU overload and deterministic resource reduction.
- Test sample-rate and buffer-size changes.
- Run long-duration playback and state-change tests.

## Integration
- Parameter persistence and stable parameter IDs.
- Preset save/load and missing-sample behavior.
- Standalone audio/MIDI device changes.
- AU/VST3 scanning, instantiation, automation and state restoration.
- Session save/reopen in representative hosts.

## CR-001 validation backlog — proposed, not yet release gates

These cases translate the market-research review into validation work. No case below is claimed as executed. Numeric thresholds remain proposals until the prerequisites are defined and the relevant test is authorized.

| ID | Validation intent | Current disposition / prerequisites |
|---|---|---|
| AT-MR-01 | Verify Absolute, Pickup/Soft-Takeover and Relative MIDI mapping behavior across preset/layer changes. | Define supported relative encodings, step semantics, pickup crossing behavior and eligible parameter set (Q-T12); then test no unintended jumps. |
| AT-MR-02 | Compare interpolation modes and investigate aliasing/artifacts. | Define source material, pitch sweep, render settings, alias metric and quality threshold. Do not claim alias-free output without evidence; Q-T14 remains open. |
| AT-MR-03 | Verify grain visualization under representative maximum load. | Define reference machine (Q-P10), worst-case scene, frame-time measurement, audio continuity oracle and RT-safe snapshot contract. 30 FPS is a candidate target only. |
| AT-MR-04 | Evaluate Fast First Sound usability. | Pilot hypothesis: 4/5 representative new users reach a useful audible/controllable result within 10 seconds after dropping a supported sample. Define participant profile, task, start/stop, “useful result” rubric and sample size before treating as a gate. |
| AT-MR-05 | Audit R1 factory-content coverage. | Tag all shipping presets into the five GS-CNT-001 categories. Proposed content-quality check: at least 30% have both Reverb and Delay OFF; define denominator and audit method before approval. |
| AT-MR-06 | Publish reproducible performance information for each release. | Report hardware/OS, sample rate, buffer, workload/patch configuration, measurement method and observed results/limits. Benchmark comparison only when workloads are comparable. |
| AT-MR-07 | Conduct a blind listening review for harsh/sizzly artifacts. | Phase 7 research proposal. Predefine source material, loudness matching, listener profile, rating scale, randomization and analysis; not a binary release gate yet. |

## Release validation
Define supported macOS versions, hardware, hosts and measurable thresholds before release. Record build configuration, commands, results, environment and known limitations for every milestone.

---

## Milestone A0 — test infrastructure that actually exists

Added 2026-11-27 under the Milestone A0 authorization. This section records **implemented** infrastructure only. The principles above remain the Phase 5 plan, and the mandatory test families in `CLAUDE_CODE_IMPLEMENTATION_HANDOFF.md` §7 are **not** satisfied by A0.

**What exists**

| Item | Where | Notes |
|---|---|---|
| Headless test executable | `gs_core_tests` | No host, audio device, UI or framework; runnable in CI |
| Internal test harness | `tests/support` | Zero third-party dependencies (Q-L05 open). Registration, `GS_CHECK`/`GS_CHECK_MSG`/`GS_REQUIRE`, `--list`, `--filter` |
| Test-only realtime allocation guard | `tests/support/.../RtGuard.h` | `RealtimeSectionGuard` scope + violation counter |
| Core-boundary guard | `cmake/GsNoFrameworkGuard.cmake` | CTest check that `src/core` has no framework/SDK includes |
| Determinism guard | `cmake/GsDeterminism.cmake` | Refuses fast-math style flags at configure time (protects GS-NFR-005 / GS-PLT-004) |
| CTest entries | `tests/CMakeLists.txt` | `suite.all`, `suite.core`, `suite.harness`, `suite.rtGuard`, `suite.list_is_not_empty`, `guard.no_framework_in_core` |

**Current state:** 12 harness test cases, 6 CTest entries, passing in Debug and Release on the toolchain recorded in `BUILD_AND_TOOLCHAIN_RECORD.md` §4.

**Deliberate limits — do not over-read these tests**

- A0 implements no product requirement, so no `GS-*` requirement may be claimed as tested. The tests support QA-002 and QA-004 at infrastructure level only.
- The allocation guard is **not** a realtime-safety proof. It observes only global `operator new`/`delete` within the test binary: not `malloc`/`realloc`, not allocations inside prebuilt system libraries, and not locks, blocking calls, file I/O or unbounded work. Q-T09 (interposer and/or Clang RTSan) is still an open decision.
- No golden-render harness, no deterministic block renderer, no seeded-RNG equivalence testing — those belong to Milestone B (IF-12) and need AR-01/Q-T12 first.
- No benchmark, no timing or memory measurement. Numeric thresholds remain unmeasured and unauthorized (Q-T07).

**Requirement-linked test naming**, as required from Milestone B onwards: once real requirements are implemented, test names and comments must cite the `GS-*` / `AC-*` / `IF-*` IDs they exercise. A0 establishes the convention; it has no requirements to cite yet.
