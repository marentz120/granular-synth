# Phase 3 Architecture Decision Register

**Version:** 0.9 — source-authority and supersession reconciliation added  
**Status:** Recommendations for owner review. None of the proposed technical decisions below is approved by this document.  
**Authority:** `OPEN_QUESTIONS.md` v1.5, `DECISIONS_LOG.md`, `DSP_ARCHITECTURE.md` v0.6 candidate, and the Phase 3 supporting specifications.

## 1. Recommended decisions

| ID | Topic | Recommendation | Evidence / validation needed | Proposed disposition |
|---|---|---|---|---|
| Q-T01 | Framework | C++20 + JUCE 8 for Standalone/AU/VST3 shells | Confirm licence tier and legal entity; build minimal shell; compare required host workflows | Approve conditionally after Q-L04 and host prototype |
| Q-T02 | Core independence | Framework-free DSP, engine and state domain APIs | Headless build and unit-test target; no JUCE types in core headers | Approve |
| Q-T03 | macOS minimum / architectures | macOS 12+; Universal 2 (arm64 + x86_64) | Verify SDK/toolchain and target-host support; test clean OS installations | Approve conditionally after validation |
| Q-T04 | Sample-rate handling | Keep source-rate audio; compensate playback increments by sourceRate/hostRate | Measure aliasing/interpolation across source/host rates, reverse and extreme pitch | Approve after DSP tests |
| Q-T05 | Long samples | R1 uses resident RAM buffers; defer disk streaming for long Sampler assets to L2 | Measure six-minute-per-layer memory and concurrent replacement/recording overhead | Approve R1 policy; budget remains open |
| Q-T06 | Grain windows | Versioned window table bank; each grain retains a stable table/version snapshot | Window shape/sum tests, modulation transitions and retirement lifetime tests | Approve after test design |
| Q-T07 | Global grain budget | Deterministic fixed global budget for R1; no adaptive CPU-feedback scheduling initially | Authorized benchmark spike on the reference machine; stress patch and overload behavior | Defer numeric value until measured |
| Q-T08 | Multithreaded rendering | Single audio render thread for initial R1; preserve a future worker partition seam | Profile worst-case four-layer load; only add workers if measured necessary | Defer worker activation until post-R1 profiling |
| Q-T09 | RT-safety tooling | Allocation/lock/blocking guards in debug/CI; evaluate Clang RTSan where supported | Verify supported toolchain and test coverage | Approve tooling direction |
| Q-T10 | Spectral latency reporting | Defer to Spectral L3 architecture; R1 Granular/Sampler add zero latency | Verify R1 path and host latency behavior | Defer Q-T10 to L3 |
| Q-T11 | Phase-vocoder window/overlap | Defer final choice to Spectral L3; retain Hann 4× only as research baseline | Spectral-specific quality/latency/CPU tests | Defer Q-T11 to L3 |
| Q-T12 | Parameter IDs/host exposure | Stable canonical string IDs plus explicit append-only numeric host-ID manifest; expose all explicitly automatable R1 parameters; exclude structural actions | Review `PARAMETER_ID_SPECIFICATION.md`; generate full inventory and validate AU/VST3 mapping | Owner approval required before any public build |
| Q-T13 | Modulation control rate | 16-sample control sub-block for control-rate sources; interpolate audio-rate destinations | Fast modulation, aliasing/zipper and CPU tests | Approve after tests |
| Q-T14 | Granular interpolation | Cubic Hermite default; retain Linear selectable; Sampler has its required polyphase/windowed-sinc option | Frequency response, aliasing and full-polyphony CPU comparison | Approve after tests |
| Q-T15 | Standalone project container and migration | One self-contained file: versioned header + UTF-8 manifest + binary audio chunks + completion footer. JSON remains a candidate manifest encoding only. External library assets are references with relink/collect; unsaved recordings and Freeze snapshots are embedded per DEC-025/042. Future AU/VST3 adapters reuse the canonical logical payload but are deferred under DEC-043. | Validate coherent multi-source capture-boundary publication; stale-snapshot rejection; retention leases; concurrent save admission; cancellation; interrupted save; bounds/corruption; schema migration; peak memory; same-volume temporary-file replacement and crash/power-loss behavior. User-preset payload scope remains open. | Standalone container structure recommended; exact framing/codec/extension/limits and migration remain unapproved pending Standalone evidence |
| Q-T16 | Audio decoding | AudioToolbox primary for R1 WAV/AIFF/FLAC; add a portable decoder only if required variants fail validation | Test exact required bit depths, float PCM, malformed files and Intel/Apple Silicon parity | Approve conditionally after format tests |
| Q-T17 | Rates/buffers/latency | Retain proposed 44.1–192 kHz, 16–4096 frames and variable blocks as target matrix; zero added R1 latency | Validate on reference machine and every target host; revise only with evidence | Approve after host/engine validation |

## 2. Related architecture decisions

| Topic | Recommendation | Gate |
|---|---|---|
| VST3 live input | Instrument with optional stereo input bus; master stereo output plus four optional stereo layer outputs | Host prototype and Q-P09 matrix |
| VST3 instrument identity and event routing | One instrument-classified component; candidate `Instrument|Synth|Sampler`; one 16-channel event bus with internal layer fan-out; full-band audio input bus type remains open | Verify category discovery, raw audio source routing, MPE Note Expression, five outputs, bus activation and save/reopen in each Q-P09 VST3 host; see `PHASE3_VST3_INSTRUMENT_COMPONENT_AUDIT.md` |
| AU component strategy | Retain `aumu` as first validation candidate; test full-band input on the instrument component. If it fails DEC-020, test `aufm` against the complete MIDI/MPE/instrument workflow; dual only for distinct proven workflows | Logic plus at least one additional target AU host; full-band source path, Note On/Off, MPE, five outputs, automation and state/reopen evidence; see `PHASE3_AU_COMPONENT_STRATEGY_AUDIT.md` |
| Shared engine | One framework-independent engine/state implementation for Standalone, AU and VST3 | Q-T02 |
| RT workers | Do not enable in R1 absent measured need | Q-T08 |
| Sample data | Immutable decoded float32 buffers; off-thread decode/analysis and safe swap | Q-T04/Q-T05/Q-T16 |
| Plugin state | Embed unsaved recordings; external library references with relink/collect | DEC-025; host state prototype |
| Freeze | Source Snapshot Freeze per `FREEZE_BEHAVIOR_SPECIFICATION.md` v1.0 | **Approved — DEC-042**; engineering limits remain open |
| R1 DSP latency | Granular and Sampler add no algorithmic latency | GS-NFR-004 validation |
| Resource ceilings | Measured safe limits, deterministic overload and user-visible failure; no guessed numeric caps | Q-T07 and Phase 5 |

## 3. Explicit deferrals

- Spectral phase-vocoder implementation and latency policy (Q-T10/Q-T11): L3 engine gate.
- Multithreaded render workers (Q-T08): only after profiling demonstrates a need.
- Long-file Sampler disk streaming (Q-T05): later tier unless R1 feasibility requires a new scope decision.
- CLAP: optional, not R1 (DEC-026).
- Factory content, product naming and commercial distribution: later release gates.

A deferral must be recorded with the target phase and rationale. It does not mean the item is silently considered solved.

## 4. Required owner approvals

The following are architecture/product decisions that should not be silently committed:
1. Framework and core boundary (Q-T01/Q-T02), subject to licence and prototype evidence.
2. Minimum macOS and Universal 2 support target (Q-T03).
3. Parameter ID and host-exposure contract (Q-T12), irreversible once public automation is shipped.
4. Freeze semantics are approved as Source Snapshot (DEC-042); numeric memory limits, capture duration and crossfade remain engineering gates.
5. AU component strategy and host-visible bus topology (Q-P06), subject to host validation.
6. VST3 instrument category, live-input bus type, simple-mode support and host-visible Unit/routing metadata, subject to host validation; see `PHASE3_VST3_INSTRUMENT_COMPONENT_AUDIT.md`.

Other numeric values remain conditional on measurement and must not be approved by document wording alone.

**Status:** This register consolidates proposed technical decisions for a single owner review after evidence and prototypes are complete.


## 5. Additional cross-cutting architecture questions (open)

These questions were exposed by the Phase 3 event-time and overload audit. They are not new product-scope decisions and must be resolved before the relevant implementation contracts are frozen.

| ID | Question | Candidate direction | Evidence required | Status |
|---|---|---|---|---|
| AR-01 | What deterministic tie-break and writer precedence apply when host automation, MIDI mapping, sequencer parameter locks and UI writes target the same parameter at the same sample offset? | Preserve source-local order; use an explicit stable cross-source ordering key; define precedence by parameter/update class rather than producer arrival time. Keep base parameter writes separate from modulation contributions under DEC-031. | Written per-parameter writer matrix; exact-offset tests for simultaneous sources; host automation/MIDI/sequence-lock tests across variable block sizes. | OPEN — no precedence selected |
| AR-02 | What is the exact deterministic reclamation policy when voice or global grain capacity is exhausted? | Keep voice stealing and grain-budget reclamation separate. Candidate ordering: released/non-sustained/oldest voices for GS-VOI-001; release-voice grains then oldest spawn sequence with stable layer/voice/grain tie-break for GS-ARC-004. | Resolve eligibility/fallback when all voices are held; define spawn rejection accounting, fade envelope and thresholds; seeded overload tests and listening validation. Numeric budget requires separately authorized benchmark (Q-T07). | OPEN — candidate only |

The current DSP proposal's former `threshold·k` expression is not a usable formula (`k` is undefined); “oldest” and “longest-remaining” are distinct policies. The updated DSP specification marks this ambiguity and records the candidate comparator without approving it. Neither AR-01 nor AR-02 authorizes implementation or benchmark work.


## 6. MPE identity and lifecycle questions (open)

| ID | Question | Candidate direction | Evidence required | Status |
|---|---|---|---|---|
| AR-03 | AU MPE same-pitch Note Off matching, shared member-channel behavior, sustain/release tails and zone reconfiguration | Separate source-note identity from member-channel expression scope; report ambiguous matches; snapshot/detach released voices before channel reuse | MPE 1.1 protocol review; same-pitch retrigger, shared-channel, sustain and channel-reuse fixtures; owner review of user-visible ambiguity behavior | OPEN — no FIFO/LIFO policy selected |
| AR-04 | VST3 Note Expression mapping for product Pressure and Timbre, including host delivery/recording behavior | Tuning is the standard pitch candidate; Pressure/Timbre use explicitly declared standard or custom types; do not silently alias semantics | SDK type review; Note Expression discovery and event tests in each Q-P09 host | OPEN — type mapping not selected |
| AR-05 | Public AU/VST3 metadata and exact conversion for DEC-038's 48-semitone per-note range | Preserve the existing project interpretation; convert through explicit signed semitone units and host-specific normalized domains | Confirm DEC-038 wording against MPE 1.1 default and test minimum, center and maximum in target hosts | OPEN — metadata/conversion not frozen |

These questions refine GS-MID-002 and DEC-038 without changing product scope. See PHASE3_MPE_NOTE_IDENTITY_AND_LIFECYCLE_AUDIT.md. No implementation or benchmark is authorized by these proposals.

## 7. State-restore voice lifecycle question

| ID | Question | Candidate direction | Evidence required | Status |
|---|---|---|---|---|
| AR-06 | When state restore commits while notes/voices are active, terminate old voices at commit or let them finish as non-addressable tails under the old immutable runtime generation? | Never persist or rebind old host-note identities; make audible old-voice treatment an explicit owner choice | Owner decision, then fixtures for held notes, release tails, reused VST3 noteId/member channel and controller synchronization | OPEN — owner decision required |

AR-06 changes audible behavior and cannot be inferred from DEC-025. No behavior is selected by this register.


## 8. State callback and freshness evidence gate

| Gate | Candidate requirement | Evidence needed | Status |
|---|---|---|---|
| AU callback context | Do not assume a UI/non-RT caller or render suspension | Callback thread and render-overlap trace in each target AU host | OPEN — Q-P09 |
| AU failure signal | Distinguish AUv3 nullable dictionary getters from AUv2 AudioUnitGetProperty OSStatus; never return stale/incomplete state as successful | Verify AUv3 nil bridge mapping, AUv2 save-error behavior, and document-restore ClassInfo fallback in each target host | OPEN — Q-T15/Q-P09 |
| VST3 concurrency | State calls may occur while Processing; process-owned state remains immutable to callback readers | Concurrent get/set-state and process trace; offline context included | OPEN — Q-T15/Q-P09 |
| VST3 failure propagation | A non-success result/short stream must not produce a successful truncated project | Host-visible save/restore result and rollback behavior | OPEN — Q-T15/Q-P09 |
| Capture-boundary coherence | One state epoch and one coherent watermark vector across all required sources | Multi-source staggered-commit fixture; torn-vector rejection | OPEN — Q-T15 |
| Freshness | A descriptor must match the capture token; stale descriptors cannot satisfy DEC-025 | Commit-before/after-boundary and stale-descriptor fixtures | OPEN — Q-T15 |

This section adds evidence requirements only. It does not select an AU failure policy, callback primitive, capture ABI, callback deadline or owner-visible product behavior.


## 9. AU failure-surface refinement — evidence gate

The AU failure gate is explicitly split into three observations:

1. AUv3 nullable **fullStateForDocument** getter and its bridge mapping when nil is returned.
2. AUv2 **AudioUnitGetProperty(ClassInfoFromDocument)** non-success OSStatus and the host's **save** outcome.
3. ClassInfoFromDocument error/not-implemented behavior and the documented **restore** fallback to ClassInfo.

The restore fallback must not silently satisfy DEC-025 if the preset state lacks required document audio chunks. No error constant, save-failure policy, preset payload expansion or host behavior is approved here. See **PHASE3_AU_STATE_FAILURE_SIGNALLING_AND_DEC025_COMPATIBILITY_AUDIT.md**.


## 10. Cross-host AU save/restore failure evidence gate

The controlled procedure is specified in **PHASE3_CROSS_HOST_AU_SAVE_RESTORE_FAILURE_EVIDENCE_PROTOCOL.md**.

| Gate | Required evidence | Status |
|---|---|---|
| Logic Pro / AU | Successful document round-trip plus nil/OSStatus failure outcome and reopen verification | OPEN — Q-P09 |
| Ableton Live / AU | Same fixture; distinguish per-instance Set persistence from AU getter failure handling | OPEN — Q-P09 |
| REAPER / AU | Same fixture; verify actual AU path rather than extrapolating from VST compatibility settings | OPEN — Q-P09 |
| Required payload integrity | All unsaved recording chunks and persisted Freeze payload identities/bytes survive | OPEN — DEC-025/042 |
| Save failure truthfulness | Host-visible success/failure and on-disk state are captured independently from getter result | OPEN — Q-T15/Q-P09 |
| Restore fallback completeness | ClassInfo fallback is accepted only when document kind and required-chunk manifest pass | OPEN — DEC-025 |
| CF ownership | Owned CF state references are released; nested payload copies are observed, not assumed | OPEN — GS-NFR-008 |

This section defines evidence requirements only. It does not authorize a host prototype, select an AU error constant, choose a payload limit or weaken DEC-025. No owner decision is made.


## 11. Cross-host VST3 state failure evidence gate

The controlled procedure is specified in **PHASE3_VST3_STATE_FAILURE_PROPAGATION_EVIDENCE_PROTOCOL.md**.

| Gate | Required evidence | Status |
|---|---|---|
| Component save | getState result, exact stream bytes and required chunk inventory | OPEN — Q-T15 |
| Controller save | getState result and host outcome separated from component result | OPEN — Q-P09 |
| Stream progress | Partial read/write, zero progress, EOF, seek/tell failure and checked offsets | OPEN — Q-T15 |
| Component restore | Corrupt/truncated state rejected; old runtime preserved | OPEN — DEC-025 |
| Controller mirror | setComponentState/setState use the same component generation without duplicate parameter writes | OPEN — Q-T15/Q-P09 |
| Host behavior | Live, Bitwig and REAPER host-visible failure, project dirty state, rollback and reopen outcome | OPEN — Q-P09 |
| Callback context | Realtime and offline callback thread/process overlap observed | OPEN — Q-T15/Q-P09 |

This is an evidence gate only. It does not choose a tresult mapping, promise host rollback, approve a host prototype or weaken DEC-025/DEC-042.



## 12. VST3 non-parameter dirty-state notification evidence gate

The controlled procedure is specified in **PHASE3_VST3_DIRTY_STATE_NOTIFICATION_AND_SAVE_TRIGGER_AUDIT.md**.

| Gate | Required evidence | Status |
|---|---|---|
| Optional interface | IComponentHandler2 presence/absence on each pinned VST3 host/build | OPEN — Q-P09 |
| API context | setDirty called only UI-thread & Connected; raw tresult retained | OPEN — Q-P09 |
| Non-parameter mutation | Recording/Freeze/structural state mutation advances persisted-state generation | OPEN — DEC-025/042 |
| Coalescing | Sustained recording does not invoke host callbacks per audio block | OPEN — GS-NFR-001 |
| Save race | Generation newer than getState snapshot remains pending and is reasserted after callback | OPEN — Q-T15/Q-P09 |
| Host outcome | Project dirty indicator, save invocation, on-disk state and reopen payload are observed separately | OPEN — Q-P09 |
| Unsupported/failure path | Missing optional interface or non-success result never clears local dirty generation | OPEN — Q-P09 |

This is an evidence gate only. It does not select a VST3 minimum host version, callback dispatcher, retry/clear policy, queue capacity, host certification or product behavior.


## 5. DEC-043 Standalone-first refinement (2026-11-28)

The active technical recommendation for Q-T01/Q-T03 is now scoped to the macOS Standalone application. The detailed rationale and gates are in [PHASE3_STANDALONE_FRAMEWORK_AND_MACOS_TARGET_DECISION_BRIEF.md](PHASE3_STANDALONE_FRAMEWORK_AND_MACOS_TARGET_DECISION_BRIEF.md).

| ID | Standalone-first recommendation | What remains open |
|---|---|---|
| Q-T01 | Keep C++20 + JUCE 8 as the leading Standalone shell candidate; preserve a framework-free C++ engine/domain core. Compare native AppKit/SwiftUI + C++ as the fallback. | JUCE licence/entity fit (Q-L04/Q-P03), exact release/toolchain, minimal Standalone build spike, audio/MIDI device lifecycle proof. No framework approval yet. |
| Q-T02 | Keep DSP, engine and state-domain public APIs framework-independent. | Header/API audit and headless deterministic test target; current status is a design proposal, not verified implementation. |
| Q-T03 | Retain Universal 2 (arm64 + x86_64) as the current R1 target requirement/candidate; macOS 12+ remains provisional only. | Pin Xcode/SDK/framework/API set and pass clean-install/audio-device matrix on minimum Intel and Apple Silicon configurations. No deployment minimum is approved. |

**Execution consequence:** AU/VST3 component, bus, host, host-persistence and plugin-validation work is deferred under DEC-043. Existing plugin-specific rows above remain historical future-format recommendations and must not be treated as active Standalone blockers. This refinement does not supersede DEC-004/DEC-026.


## 6. DEC-043 Standalone audio and resource refinement (2026-11-28)

The active R1 technical contracts for Q-T04/Q-T07/Q-T16/Q-T17 are detailed in [PHASE3_STANDALONE_AUDIO_RATE_DECODE_AND_RESOURCE_ADMISSION_AUDIT.md](PHASE3_STANDALONE_AUDIO_RATE_DECODE_AND_RESOURCE_ADMISSION_AUDIT.md).

| ID | Active Standalone recommendation | Gate / status |
|---|---|---|
| Q-T04 | Preserve immutable decoded assets at native source rate; calculate source-frame increment from sourceRate / actual negotiated renderRate × pitch/scan ratio. No unconditional full-file SRC on import and no SRC in the callback. | Conditional recommendation; DSP tests required for duration, pitch, reverse, loops, aliasing and device-rate changes. |
| Q-T07 | Fixed preallocated global grain-slot pool; deterministic per-layer admission and explicit bounded overload policy. Evaluate per-layer guaranteed floors plus shared remainder. | Numeric pool/floors and reject/steal behavior remain OPEN until voice demand is reconciled and authorized reference-machine stress evidence exists. |
| Q-T16 | AudioToolbox random-access / Extended Audio File Services as the primary macOS WAV/AIFF/FLAC decoder. Portable fallback only if required fixtures fail. | Conditional on format/bit-depth/corruption parity tests on minimum macOS and Intel + Apple Silicon. |
| Q-T17 | Use actual device-negotiated sample rate/channel layout and prepared maximum. Retain 44.1–192 kHz and 16–4096 frames as validation targets, not universal device guarantees. | Conditional on Standalone device enumeration/reconfiguration and latency tests. Separate zero algorithmic latency from physical I/O latency. |

**Resource arithmetic:** six-minute stereo 48 kHz float32 raw audio is 138.24 MB decimal per layer; four full-length independent sources are 552.96 MB decimal. This is payload arithmetic, not a process-memory budget. The 1,000 grains/s × 5,000 ms requirement range implies up to 5,000 overlapping grains per voice before polyphony and layer concurrency; therefore a numeric global grain cap cannot be selected until maximum voices and valid parameter combinations are resolved.

**Execution scope:** these recommendations apply to the Standalone device/audio path only. Plugin host-rate/bus behavior and host validation remain deferred by DEC-043. No tests, benchmarks or code were run.


## 7. DEC-043 Standalone parameter-domain refinement (2026-11-28)

See [PHASE3_STANDALONE_PARAMETER_REGISTRY_AND_STATE_CONTRACT_AUDIT.md](PHASE3_STANDALONE_PARAMETER_REGISTRY_AND_STATE_CONTRACT_AUDIT.md).

| Q-T12 concern | Standalone working recommendation | Gate |
|---|---|---|
| Canonical identity | One immutable canonical string-ID registry shared by UI, DSP, modulation, MIDI Learn, presets/projects, undo/redo and tests | Owner review of grammar and complete generated R1 inventory |
| Descriptor/value separation | Immutable descriptors; mutable runtime values owned by audio/render domain | Header/API and RT ownership verification |
| Event updates | Resolve IDs off RT; bounded typed commands with deterministic offsets/order | IF-02/03 implementation and event-order tests |
| Structural operations | Device/sample/engine/project operations are commands, not continuous parameter values | Command inventory and UI/controller behavior review |
| Persistence/migration | Store semantic IDs and plain values with versioned migrations | Project/preset round-trip and unknown-ID recovery fixtures |
| Host numeric IDs | No AU/VST3 numeric allocation in the active Standalone phase | Deferred by DEC-043 until plugin work resumes |

The 15 PAR fixtures are planned only. Q-T12 remains PROPOSED; no final grammar, full inventory, numeric host ID, implementation or test pass is approved.


## 8. DEC-043 R1 parameter inventory refinement (2026-11-28)

See [PHASE3_R1_PARAMETER_FAMILY_INVENTORY_AND_QT12_COMPLETENESS_AUDIT.md](PHASE3_R1_PARAMETER_FAMILY_INVENTORY_AND_QT12_COMPLETENESS_AUDIT.md).

| Q-T12 concern | Working disposition | Remaining gate |
|---|---|---|
| R1 semantic parameter families | Reconciled against the approved R1 requirements and current domain specifications | Generate one descriptor row per unique semantic parameter and prove no R1 omissions |
| Repeated cardinality | Record four layers, four LFOs per layer, ten macros per patch, four envelopes per voice and four FX slots per layer separately from unique IDs | Deterministic expansion and count reconciliation |
| Metadata | Preserve only source-backed ranges/enums; unknown range/default/unit/curve/smoothing stays OPEN | Product/engineering decisions for each missing field |
| Modulation destinations | Derive from explicit descriptor eligibility; exclude derived, structural, protocol and deferred features | Reconcile GS-MOD-005 and the conditional 149-destination benchmark target |
| MIDI Learn eligibility | Explicitly map essential controller-only performance controls and eligible parameter targets | Reconcile DEC-016/021 and GS-MID-003/008 |
| Persistence | Assign each stored value to Patch/Multi/Pattern/Project or runtime/device state | Complete per-field mapping against DEC-022/025/042 |
| Host IDs | Continue to defer numeric AU/VST3 IDs and host automation under DEC-043 | Revisit only after Standalone readiness gate |

The family inventory and PREG-01…15 fixtures are design artifacts. They do not close Q-T12, prove a final parameter count, approve the grammar or authorize implementation.


## 9. R1 disposition reconciliation — 2026-11-28

The following decisions are now explicitly outside the active R1 Standalone exit gate, preventing L3 or post-R1 optimization work from being treated as a current blocker:

| Decision | R1 disposition | Reopen condition |
|---|---|---|
| Q-T08 multithreaded render workers | Defer worker activation; initial R1 remains single-render-thread with a future partition seam only. | Reopen only if approved reference-machine profiling shows single-thread R1 cannot meet approved performance targets. |
| Q-T10 Spectral latency reporting | Defer with Spectral L3. R1 Granular/Sampler algorithmic latency contract remains zero added algorithmic latency. | Reopen when Spectral L3 architecture is activated. |
| Q-T11 phase-vocoder window/overlap | Defer final decision with Spectral L3; Hann 4× is research baseline only, not an R1 commitment. | Reopen when Spectral L3 architecture is activated. |
| Q-T05 long-file streaming | R1 working direction is resident immutable buffers; long-file Sampler streaming remains L2. Aggregate RAM feasibility remains a Q-T07/Q-T15 measurement gate, not a reason to invent a memory cap. | Reopen only if the approved R1 reference-machine workload fails its memory admission target. |

These are scope dispositions, not claims that implementation or performance verification has occurred. Q-T01/Q-T03/Q-T04/Q-T07/Q-T12/Q-T15/Q-T16/Q-T17 remain active Standalone technical gates as listed in the Closure Dossier.


## 10. Source authority conflict and supersession audit — 2026-11-30

See [PHASE3_SOURCE_AUTHORITY_CONFLICT_AND_SUPERSESSION_AUDIT.md](PHASE3_SOURCE_AUTHORITY_CONFLICT_AND_SUPERSESSION_AUDIT.md).

- §1 Q-T recommendations remain proposals; they do not approve framework, deployment target, numeric capacity, parameter schema or persistence encoding.
- §2 AU/VST3 component, bus, host and persistence rows are future-format recommendations only. DEC-043 defers their research, prototype, implementation and validation until the owner approves the Standalone readiness gate. DEC-004/026 product scope remains unchanged.
- §5–§9 remain the controlling Standalone-first reconciliation. They supersede any reading of earlier all-format rows as active work items.
- DEC-042 approves Source Snapshot Freeze; AC-AUD-028 remains the unresolved owner decision for mixed-result global preparation.
- DEC-025/042 approve payload semantics; Q-T15 still governs the unapproved Standalone container/schema/codec/migration/durability details.
- Standalone canonical string-ID work remains subject to Q-T12 review; numeric AU/VST3 host IDs and host exposure remain deferred.

No proposal in this register is promoted to Approved by this section.
