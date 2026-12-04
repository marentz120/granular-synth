# Phase 3 Architecture Completion Audit

**Version:** 0.7 — cross-format event and transport parity audit added  
**Status:** Investigation and gap audit only. No architecture decision, product-scope change, benchmark code, DSP implementation or release authorization is approved by this document.  
**Baseline:** `main` after Phase 2 merge commit `8229c15d457c05eb85f2d93093ad9ee418b9842a`.  
**Reviewed:** `DEVELOPMENT_ROADMAP.md` v0.2, `DSP_ARCHITECTURE.md` v0.4, `OPEN_QUESTIONS.md` v0.6, `R1_PRODUCT_SPECIFICATION.md` v1.1, `GRANULAR_SYNTH_REQUIREMENTS.md` v1.0, and the current Sampler, MIDI and Audio/I/O domain specifications.

---

## 1. Executive assessment

Phase 2 establishes a coherent R1 product baseline: four layers; Granular and Sampler engines; Standalone, AU and VST3; central sequencer; live input, recording and Freeze controls; generic MIDI-controller operation; and approved R1 release tiers.

The repository already contains a substantial **candidate** architecture in `DSP_ARCHITECTURE.md`, but it is not yet an approved, implementation-ready architecture. The document itself labels the framework and most technical choices as proposals. Several important interfaces are underspecified, some Phase 2 decisions have not been propagated into the architecture document, and several exit criteria require measured evidence that does not yet exist.

**Conclusion:** Phase 3 should proceed as an architecture decision and specification phase, not as implementation. The existing architecture is a useful starting proposal, not an approved design.

### Phase 3 exit blockers

1. Framework, supported macOS baseline and binary architecture are not approved (Q-T01…Q-T03).
2. Audio/plugin component and bus design is not host-validated: AU subtype/live input (Q-P06) and VST3 instrument classification, raw live-input routing, MPE Note Expression and five-output activation (Q-P09).
3. Stable parameter IDs, host exposure, parameter grouping and migration rules are not frozen (Q-T12).
4. Sample and recording-buffer lifecycle, including embedded plugin-state serialization, is incomplete (Q-T04…Q-T05, Q-T15…Q-T16, DEC-025).
5. Freeze product behavior is approved as Source Snapshot (DEC-042); the rolling-buffer retention lease and single global transaction are now specified as candidate contracts, while exact mechanisms, spare capacity, memory budget, crossfade and RT proof remain engineering work.
6. Real-time ownership, object retirement, command-queue capacity and overload behavior need a complete bounded model.
7. CPU, memory, latency and grain-budget values are not measured. The current memory figures are explicitly raw-payload arithmetic, not measured RSS or an approved budget.
8. The R1 architecture has not been traced to all 124 R1 requirements (100% module/interface coverage is a roadmap exit criterion).

---

## 2. Baseline that architecture must preserve

The following are approved product constraints, not open architecture choices:

- Exactly four independent layers, each selecting Granular or Sampler (DEC-017/018).
- R1 targets macOS Standalone, AU and VST3; CLAP is optional, not R1 (DEC-026).
- One central sequencer and one shared transport domain for all four layers (DEC-019 and product specification).
- Live input per layer in Standalone and plugin contexts; per-layer and global Freeze; per-layer recording and stereo master-mix recording (DEC-020).
- Essential Standalone live operations, including sequencer editing, must be accessible from a generic MIDI controller (DEC-016/021).
- Unsaved recording buffers are embedded in plugin state; existing library samples remain external references with relink/collect support (DEC-025).
- Granular target: at least six minutes of stereo audio per layer at 48 kHz, subject to safe measured feasibility (DEC-028).
- R1 grain-size range is 0.1–5000 ms (DEC-035); ten macros per patch (DEC-036); MPE per-note pitch bend is ±48 semitones range (DEC-038).
- No arbitrary product-level cap on pattern-library size, chain length or performance-set entries; technical limits must be explicit, safe and measured.
- R1 effects: Delay, Ping-pong Delay, Reverb, Chorus, EQ3, Saturator and Compressor (DEC-023).

Architecture must not silently change these decisions. In particular, technical resource ceilings must not be confused with product-level library/pattern limits.

---

## 3. Existing architecture assessment

### 3.1 Strong foundations to retain as candidates

- A framework-independent DSP/core library and a shared engine across Standalone/AU/VST3.
- No allocation, deallocation, blocking locks, file I/O or logging on the audio thread.
- Off-thread sample decoding and structural object construction.
- Bounded command handoff to the audio thread and deferred destruction away from RT.
- Immutable sample data and explicit sample-handle lifetime.
- A headless deterministic renderer and testable DSP modules.
- Parameter smoothing classes and separation of UI snapshots from live DSP objects.
- One central transport/sequencer across four layers.

These are sound architectural directions, but the concrete algorithms, queue bounds, ownership rules and host APIs still need specification and validation.

### 3.2 Required corrections and reconciliation

| Location | Finding | Required action |
|---|---|---|
| `DSP_ARCHITECTURE.md` §12 | State says “sample references + optional embedded audio (Q-P08)”. | Replace with DEC-025 policy: unsaved recording buffers are embedded in plugin state; library samples are references with relink/collect. Define serialization mechanics separately. |
| `DSP_ARCHITECTURE.md` §15, risk R-03 | Says “embed opt-in” and recommends reference + collect by default. | Rewrite risk around mandatory unsaved-recording embedding, large-state behavior, host save/restore constraints, interruption and recovery. |
| `DSP_ARCHITECTURE.md` §16, Q-P08 | Repeats the superseded “Reference + collect; embed opt-in” recommendation. | Mark product policy resolved by DEC-025 and specify the remaining engineering questions only. |
| `DSP_ARCHITECTURE.md` §3 | Candidate tree lists Slice, Tape and Spectral engine modules without tier qualifiers. | Label Granular and Sampler as R1; Slice/Tape as later-tier extension points and Spectral as L3. Do not imply R1 implementation scope. |
| `DSP_ARCHITECTURE.md` §9.3 | The prior revision said 10 macros, “scalable to 20”. | **Reconciled in this branch:** exactly ten macros in R1 under DEC-036; no R1 scalability implication. |
| `DSP_ARCHITECTURE.md` §12 | Suggests MIDI out “where format/host support it” and standalone MIDI clock in/out. | Reconcile with R1: MIDI clock input is required in Standalone; MIDI clock/feedback/sequencer MIDI output are not R1 commitments. |
| `DSP_ARCHITECTURE.md` §5.6 | Proposes AU `aumu` + `aufm` candidates and VST3 input bus. | Treat as options only. Validate real host insertion/routing/automation behavior before selecting the component set. |
| `DSP_ARCHITECTURE.md` §5.3 | Memory table is raw sample payload arithmetic only. | Keep explicit estimate label; do not promote these figures to a memory budget. Add measured RSS and non-audio overhead later. |

### 3.3 Requirements needing explicit architectural interpretation

- `GS-ARC-002` specifies 1–20 voices per layer and `GS-ARC-003` specifies up to 128 grains per voice, while the product specification rejects arbitrary product-level caps. Document these as explicit R1 engine/voice behavior constraints (where applicable), distinct from the measured global grain budget and safe system limits.
- Four layers at six minutes stereo float32/48 kHz represent approximately 553 MB of raw audio payload if all four buffers are resident. This excludes live-recording buffers, analysis products, copies, FX/voice state, allocator overhead and UI data. The system needs a transparent admission/eviction/replacement policy and safe behavior when memory is insufficient.
- The current design says “identical” Standalone/plugin render and also allows host-specific I/O and transport. Define the deterministic equivalence boundary precisely: same engine state, input samples, MIDI/events, sample rate and render mode; document intentional host/device differences.
- Define whether all four stereo layer outputs are mandatory or optional per host, and what happens when a host cannot expose the requested bus topology.
- Define the exact master and per-layer recording tap points, including pre/post FX and mute/solo behavior, without changing the approved product scope.

---

## 4. Technical decision register — Q-T01…Q-T17

The following is an audit recommendation, not an approval. “Proposed” means the current candidate should be evaluated; “defer” means a later gate is more appropriate. All final decisions must be recorded in `DECISIONS_LOG.md`.

| ID | Topic | Current repository state | Audit recommendation / required evidence |
|---|---|---|---|
| Q-T01 | Language/framework | C++20 + JUCE 8 proposed | Compare a minimal AU/VST3/Standalone build, deployment targets, developer workflow and full JUCE commercial/Starter obligations. Select only after licence review Q-L04. |
| Q-T02 | Core independence | Framework-free core proposed | Retain as the default architecture: no JUCE types in DSP/state domain APIs. Verify with a headless build boundary. |
| Q-T03 | macOS minimum / architectures | macOS 12+ Universal 2 proposed | Verify current JUCE/SDK/host support and required Intel coverage. Record minimum OS, arm64/x86_64 build and test matrix explicitly. |
| Q-T04 | Sample-rate handling | Source-rate playback with compensated increments proposed | Validate interpolation and aliasing across 44.1–192 kHz, source-rate mismatch, reverse playback and extreme pitch. Do not decide from memory estimates alone. |
| Q-T05 | Long-sample strategy | RAM for granular; streaming for 60-minute Sampler L2 proposed | For R1, define resident-sample policy, allocation failure, simultaneous sample replacement and peak memory. Streaming remains a later-tier option unless R1 evidence requires it. |
| Q-T06 | Grain windows | Versioned table bank + per-grain snapshot proposed | Specify table generation, precision, interpolation, version lifetime and click-free window changes; verify against window-sum and discontinuity tests. |
| Q-T07 | Global grain budget | Measurement required; value open | Define a deterministic global scheduler/admission policy first. Numeric budget requires an authorized benchmark spike on the reference machine; no number may be guessed. |
| Q-T08 | Multithreaded rendering | Architect for it; enable after R1 profiling proposed | Keep R1 single audio-thread rendering initially unless measurements prove infeasible. Define partition boundaries so later workgroup rendering does not alter DSP semantics. |
| Q-T09 | RT-safety tooling | Allocation hook + RTSan proposed | Verify toolchain availability and CI stability; use allocation/lock/I/O guards as minimum evidence even if RTSan cannot run in all CI environments. |
| Q-T10 | Spectral latency reporting | Open | Spectral is L3. Defer the product-facing latency policy to the Spectral architecture gate; R1 Granular/Sampler must remain zero-added-latency unless a verified dependency says otherwise. |
| Q-T11 | Phase-vocoder window/overlap | Hann 4× baseline proposed | Spectral is L3; defer final algorithm decision to its own design gate. Preserve the current proposal as non-binding research only. |
| Q-T12 | Parameter IDs/host exposure | Stable string IDs, expose all proposed; irreversible after release | Freeze before implementation. Define canonical string IDs, numeric host-ID mapping, reserved ranges, grouping, units/curves/defaults, automatable vs structural state, duplicate handling and migration guarantees. Generate and test a complete R1 registry inventory. |
| Q-T13 | Modulation control rate | 16–32 samples in architecture; 16 proposed in Q list | Choose one R1 control-rate policy or a documented hybrid. Validate audio-rate destinations, fast modulation, aliasing/zipper behavior and CPU cost. |
| Q-T14 | Granular interpolation | Cubic Hermite default proposed | Compare linear, Hermite and windowed-sinc under pitch/rate stress, CPU and aliasing metrics. DEC-027 favors quality but does not itself select an algorithm. |
| Q-T15 | Preset/state format | JSON + external/embedded WAV proposed | Specify versioned manifest, binary audio chunk representation, checksums, atomic save, crash recovery, migration and host-state size behavior. Must implement DEC-025 exactly. |
| Q-T16 | Audio decoding | AudioToolbox primary; portable fallback proposed | Verify required WAV/AIFF/FLAC variants, malformed files, metadata, channel layouts and licence obligations. Avoid unnecessary decoder duplication. |
| Q-T17 | Sample rates / buffers / latency | 44.1–192 kHz; 16–4096 frames; variable blocks proposed | Verify actual supported host callback patterns and all supported sample rates. Specify minimum/maximum, variable block behavior, zero-added latency and failure handling; do not claim unsupported combinations. |

### 4.1 Related questions outside Q-T01…Q-T17

- **Q-P06 / DEC-020:** the product requirement (live input per layer in Standalone and plug-in contexts) is answered; AU implementation topology remains open. The new AU component audit retains `aumu` as first validation candidate, requires a full-band input-source test, defines `aufm` fallback criteria and permits dual components only for distinct evidence-backed workflows. Exact input buses, MIDI/MPE, host routing and five-output behavior remain unproven.
- **Q-P09:** target host matrix. The current proposal names Logic Pro, Ableton Live, Bitwig and Reaper; establish exact versions and which host/format combinations are release-blocking.
- **Q-P10:** reference machine. The proposed base M1 target needs an actual machine/OS/host specification and reproducible profiling setup.
- **Q-P08 / DEC-025:** product policy is resolved; serialization size, host state callbacks, chunking, cancellation, missing-file and restore behavior are not.
- **Q-L04/Q-L05:** JUCE and third-party licence reviews are prerequisites to framework/dependency commitment.
- **Q-P03:** commercial/distribution model remains a later Phase 6/8 gate, but framework licence cost must be considered now.

---

## 5. Architecture domains that need complete specifications

The current `DSP_ARCHITECTURE.md` has useful outlines, but the following design contracts are missing or too implicit for implementation.

### 5.1 Host and application boundary
- Standalone audio/MIDI device lifecycle and device loss/reconnect.
- AU component type(s), VST3 class/component model, bus names/configurations, channel layouts and optional/required bus negotiation.
- MIDI event delivery, MPE, Program Change and host transport capabilities per format.
- Host parameter identity, automation gestures, parameter flush, state save/restore and plugin lifecycle callbacks.
- Ableton Link integration boundary and arbitration between host transport, internal clock and external MIDI Clock.

### 5.2 Parameter and state model
- Canonical parameter schema and stable ID-generation rules.
- Mapping from string IDs to AU/VST3 numeric IDs, including collision prevention and reserved IDs.
- Parameter metadata: range, units, normalized mapping, taper, default, smoothing class, automatable/modulatable/host-visible flags and version.
- Structural vs continuous changes; safe-point semantics; host automation and modulation precedence.
- Patch, layer, multi, pattern, performance set, controller mapping and global settings ownership.
- Versioned serialization, schema migrations, sample references, embedded unsaved recordings and atomic save/restore.

### 5.3 Real-time execution and ownership
- Exact thread inventory, ownership and permitted operations.
- Queue topology, SPSC producer/consumer assumptions, capacities, overflow policy and back-pressure.
- Immutable runtime snapshots and safe reclamation (including audio-thread last-reference prevention).
- Bounded work per callback, worst-case event count, sequencer scheduling and deterministic overload policy.
- Parameter and structural-command ordering at block boundaries.
- Device/host stop, reset, sample-rate change and buffer-size change behavior.

### 5.4 Audio/DSP signal flow
- Normative signal-flow diagram for voice, layer, FX, layer outputs, dry live input and master.
- Exact per-layer and master recording tap points.
- Engineering definition of the approved Freeze capture boundary, recording tap, live-input source handoff, snapshot publication/retirement and failure reporting; product interactions are fixed by DEC-042.
- Channel mapping for mono/stereo live input and multi-channel device/host buses.
- Sampler and granular interpolation, loop boundary and sample-swap behavior.

### 5.5 Resource management
- Memory categories and accounting: resident sample payloads, recording buffers, analysis data, grain/voice pools, FX delay lines, state serialization staging and UI waveforms.
- Safe memory admission/rejection and replacement behavior.
- Global grain budget policy, voice/grain overload policy and sequencer event capacity.
- CPU measurement methodology, reference patch set and quality degradation ordering.
- Latency accounting and host reporting.

---

## 6. Freeze product behavior is approved; engineering details remain

The owner approved Source Snapshot Freeze as DEC-042 on 2026-11-27. Product semantics are not open and must not be reopened as an architecture choice. The implementation architecture and validation plan must preserve the approved contract in `FREEZE_BEHAVIOR_SPECIFICATION.md` v1.0 and acceptance criteria AC-AUD-005, AC-AUD-015…027; AC-AUD-028 remains an owner-gated transaction detail:

1. Capture the current valid source region, respecting crop/loop bounds and excluding uncommitted frames; prepare the immutable snapshot off the audio thread.
2. Existing grains/voices continue; new MIDI notes and sequencer events use the snapshot.
3. Transport, envelopes, LFOs, modulation, MIDI, sequencer and layer FX/tails continue.
4. Independent recording continues at its defined tap; it does not mutate the frozen snapshot.
5. Thaw crossfades to the previous live/rolling source.
6. Global Freeze transitions all four layers at one logical boundary; partial failure is visible.
7. Immutable library samples report “already static” or disable redundant capture.
8. Missing/disconnected source or memory exhaustion fails safely, preserving the prior valid source and reporting status.
9. Freeze state and snapshot persist under DEC-025; All Sound Off does not thaw.

Still open as engineering work: owner review and host/UX validation of the proposed recording taps; selection and proof of the rolling-source retention mechanism and spare capacity; snapshot memory accounting/admission; bounded transition work; crossfade duration; object retirement; and host-state serialization limits. The key concurrency invariant is now explicit: committed frames may be overwritten by a rolling writer, so an off-thread Freeze copy must hold a bounded retention lease or fail before switching. Global Freeze is specified as one transaction payload so successful layers cannot land on different render boundaries. The proposed successful-subset behavior for mixed preparation results is not explicitly settled by DEC-042; owner review must choose it or all-or-nothing semantics before implementation. These details do not reopen the approved product behavior.

---

## 7. Required Phase 3 deliverables

| Deliverable | Required content | Exit evidence |
|---|---|---|
| `DSP_ARCHITECTURE.md` v1.0 | Approved module boundaries, signal flow, RT model, resource policies, host integration, sample/state lifecycle and explicit deferrals | No contradictory Phase 2 decisions; all architecture decisions cross-referenced |
| `PARAMETER_ID_SPECIFICATION.md` v1.0 | Stable IDs, host numeric mapping, metadata schema, grouping, automation semantics and migration policy | Full R1 parameter inventory generated; uniqueness and stability tests specified |
| `THREADING_AND_OWNERSHIP_SPECIFICATION.md` v1.0 | Threads, queues, capacities, ownership, reclamation, RT prohibitions, rolling-source retention leases and global Freeze transaction behavior | Every cross-thread object has a defined owner and bounded transfer/reclamation path; rolling-source reads cannot race ring overwrite |
| `SAMPLE_AND_STATE_LIFECYCLE_SPECIFICATION.md` v1.0 | Loading, recording, sample handles, embedded unsaved buffers, external references, save/restore and recovery | DEC-025 fully reflected; failure cases and size handling specified |
| `PLUGIN_COMPONENT_AND_BUS_SPECIFICATION.md` v1.0 | Standalone/AU/VST3 components, input/output buses, MIDI, host capabilities and fallback behavior | Host/format matrix and unresolved compatibility evidence explicit |
| `FREEZE_BEHAVIOR_SPECIFICATION.md` v1.0 | Capture boundary, freeze/thaw state machine, interactions and failure behavior | Product behavior approved and mapped to GS-SMG-021 acceptance |
| `PHASE3_ARCHITECTURE_TRACEABILITY.md` + `PHASE3_INTERFACE_CONTRACTS.md` | Every R1 requirement → module/interface → validation obligation; cross-domain contracts define ownership, timing, failure and validation | 124/124 domain mapping plus IF-01…IF-12 contract set; remaining per-requirement class/API traceability explicitly closed or deferred |
| Updated `OPEN_QUESTIONS.md` and `DECISIONS_LOG.md` | Final status of Q-T01…Q-T17 and related decisions | Each question Approved, Rejected or explicitly deferred with a phase and rationale |

---

## 8. Recommended work sequence

1. Reconcile architecture document against Phase 2 decisions (DEC-022…DEC-041) and remove stale policy statements.
2. Decide framework and platform target after current SDK/host/licence verification.
3. Specify plugin components, buses and live-input strategy; validate with the selected host matrix.
4. Define and cross-check every cross-module contract (host process, parameter registry, commands, snapshots, sample assets, recording, Freeze, transport, MIDI, audio routing, state and deterministic render).
5. Freeze parameter schema and stable host ID strategy before any public automation IDs exist.
6. Specify sample, recording and plugin-state lifecycle, implementing DEC-025 without changing its policy.
7. Define threading, queue capacities, ownership and overload behavior.
8. Verify that the architecture and validation plan fully preserve the already-approved Freeze semantics (DEC-042); close only the remaining engineering details (recording tap, snapshot memory/admission, publication/retirement, transition work and serialization). Do not reopen product behavior.
9. Define resource accounting and deterministic overload policy; separately plan the benchmark needed to set numeric budgets.
10. Complete requirement-to-architecture traceability and independent review.
11. Submit Phase 3 completion PR for owner review. Do not begin production implementation until Phase 3 is approved and Phase 4/5 gates are satisfied.

---

## 9. Explicitly outside this audit

- No production DSP, plugin shell, UI, sample decoder or benchmark code is authorized.
- No numeric CPU, RAM, latency, grain-budget or recording-duration ceiling is approved by this audit.
- No framework, minimum macOS version, AU component type or bus topology is approved.
- No proprietary GR-MEGA firmware, source, presets, artwork or undocumented file format may be copied or reverse-engineered.
- Host compatibility, legal review and distribution remain separate evidence/gates; this audit does not certify them.

**Audit outcome:** Phase 3 is correctly started, but not complete. The repository needs the deliverables in §7 before the architecture can be considered implementation-ready. The traceability table now maps all 124 R1 rows individually to proposed modules, interfaces and validation families; it does not yet provide concrete class/API signatures or passing validation evidence.


## API and signal-flow refinement (2026-11-27)

`PHASE3_API_AND_SIGNAL_FLOW_SPECIFICATION.md` adds candidate service boundaries and typed interface sketches for IF-01…IF-12, plus render ordering, signal-flow topology, recording-tap alternatives and validation obligations. It does not approve framework, ABI, numeric capacities, plugin topology or implementation. The recommended recording/routing semantics are now documented consistently across the API, Lifecycle, DSP and Plugin Bus specifications; they remain proposals pending host and UX validation.


## Recommended signal-flow defaults added (2026-11-27)

The API/signal-flow proposal now recommends one coherent routing contract across engine, recorder and host adapters: layer recording and layer output are post-FX/pre-fader; layer stem capture is independent of mute/solo; master recording is post-layer-mix/pre-host-output and reflects fader/mute/solo; live input feeds each layer before FX and follows the required parallel dry-to-master path (GS-ARC-007), with DEC-040 mono centering; voice chain preserves engine + sub-oscillator → LPF → HPF, with amp-envelope/pan placement pending validation. These are engineering recommendations pending host and UX validation, not new product-level decisions.


## Cross-document consistency audit — 2026-11-27

A deeper concurrency review found an additional Freeze gap: a committed-frame count does not keep a rolling-ring region alive while a non-RT snapshot copy is in progress. The Threading, Lifecycle, API, Interface and Acceptance documents now require a bounded retention lease (or equivalent segment rotation), independent recorder write space, and safe pre-switch failure when retention cannot be guaranteed. Global Freeze is represented as one bounded transaction with per-layer outcomes, preventing four independent commands from applying at different boundaries. The exact retention implementation and capacity remain open; no code or measurement was run.

A deeper comparison against the approved requirement inventory found and corrected a material routing contradiction:

- The initial Phase 3 recommendation to omit a parallel dry live-input path contradicted **GS-ARC-007**, which explicitly requires dry live input to be summed before the master. That recommendation has been removed from the API, DSP, Lifecycle, Plugin Bus, Interface Contracts and Roadmap documents.
- The reconciled proposal now routes live input both into the per-layer wet/FX path and through the required parallel dry path to the master. The master recording tap includes both paths. Per-layer stem/output taps remain post-FX/pre-layer-fader and represent the wet layer path. Host adapters must prevent accidental double summing of layer outputs.
- The voice-chain description now preserves the explicit GS-ARC-007 order: engine + sub-oscillator → LPF → HPF. Amp-envelope and pan placement remain engineering details requiring validation.
- The four serial FX slots per layer (R1 acceptance criteria) are distinct from the seven available effect types approved by DEC-023; there is no count conflict. Exact slot behavior/order and per-effect parameters remain to be reconciled with the Effects Specification.

This is a documentation correction to preserve approved product scope, not a new product decision. The revised routing remains an architecture proposal pending owner review and host/UX validation. No implementation, benchmark or merge was performed.


## Source-inventory arithmetic correction — 2026-11-27

A cross-check of the Phase 2 requirement inventory found a stale arithmetic expression in §6.1 of `GRANULAR_SYNTH_REQUIREMENTS.md`: it stated `124 + 26 + 9 + 8 + 1 = 168`, while the approved DEC-041 tier totals and the adjacent §6.2 table state `124 + 27 + 9 + 8 + 0 = 168`. The Phase 3 branch corrects only that arithmetic expression. No requirement row, tier, wording, or approved scope was changed. The reconciled totals remain 124 R1, 27 L2, 9 L3, 8 OPT, 0 Other (168 total).


## R1 acceptance traceability finding — 2026-11-27

The 124-row architecture traceability table was cross-checked against the current `R1_ACCEPTANCE_CRITERIA.md`. The current acceptance draft explicitly references 47 of the 124 R1 requirement IDs; 77 have no explicit AC reference yet. The detailed per-area counts and missing-ID list are recorded in §8 of `PHASE3_ARCHITECTURE_TRACEABILITY.md`.

This is not a product-scope defect and does not imply those requirements are unassigned in the architecture map. It is a test-traceability gap: the existing acceptance document is partial and explicitly defers detailed acceptance/test design to Phase 5. Phase 5 must close all 124 links, either with specific test IDs or a documented cross-cutting validation rationale. Phase 3 will not invent numeric pass thresholds or claim test evidence that does not exist.


## Event ordering and overload determinism review — 2026-11-27

The API and threading specifications now make event-time constraints explicit without inventing unresolved product precedence:

- Events are block-relative, validated in `[0, frameCount)`, preserve source-local order and use a deterministic explicit cross-source tie-break.
- Sample-accurate event classes require segmented rendering at exact offsets; block/control-rate classes must declare their update class.
- Host automation, MIDI mapping, sequencer parameter locks and UI gestures remain distinct writers. Their precedence must be specified per parameter class; queue arrival order is explicitly not a precedence rule.
- DEC-031 shared macro base values and per-voice modulation contributions remain distinct.
- The writer-precedence matrix, same-offset tie-break and overload capacities remain open; no implementation or benchmark was run.

The DSP review also found that the former grain-stealing expression used an undefined `k`, and offered “oldest” versus “longest-remaining” as interchangeable choices despite different outcomes. The revised DSP section separates voice stealing (GS-VOI-001) from global grain-budget reclamation (GS-ARC-004), records a deterministic candidate comparator, and marks it as a proposal requiring validation. No threshold, fade duration, grain budget or click-free performance claim is approved by this documentation change.


The two unresolved cross-cutting items are now tracked as AR-01 (same-offset event tie-break and parameter-writer precedence) and AR-02 (deterministic voice/grain capacity reclamation) in `PHASE3_ARCHITECTURE_DECISION_REGISTER.md` §5. Both remain OPEN; neither changes approved product scope or authorizes implementation/benchmark work.


## Sample replacement and memory-admission audit — 2026-11-27

A focused review of sample replacement and runtime ownership found that the previous documents required immutable assets and deferred destruction but did not fully define stale asynchronous load completion, the publication ownership-transfer point, per-voice/grain lifetime retention, or what happens when both the retirement queue and its fallback are saturated.

The Lifecycle, Threading and IF-05 API contracts now specify:
- per-slot monotonically increasing request generations so stale completions cannot replace newer accepted requests;
- producer ownership until successful bounded publication, followed by explicit command/engine ownership;
- independent lifetime retention for active voices, grains and sampler heads after a slot swap;
- non-RT final destruction and bounded backpressure before a swap can create an unretirable object;
- reservation-based memory admission accounting for peak coexistence (active, pending, reader-held, retiring and staging payloads), with reconciliation against actual decoded sizes;
- visible lifecycle states and safe rejection preserving the last valid active asset.

The exact retirement backpressure handshake, fallback capacity, generation storage/rollover representation, memory headroom and warning/admission thresholds remain engineering gates. No implementation, benchmark or runtime measurement was performed.


## State save/restore consistency audit — 2026-11-27

A second focused review covered DEC-025 persistence, recording snapshots and host state callbacks. The previous text required stable snapshots and atomic/recoverable saves, but did not fully define generation consistency between metadata and rolling audio, the completeness condition for all embedded recordings, or restore publication as one candidate-runtime transaction.

The Lifecycle, Threading and IF-11 API contracts now require:
- a state generation plus per-recording source generation and committed-frame range;
- bounded retention or immutable staging for rolling recording data, because committed frames alone may still be overwritten;
- one save transaction covering every required unsaved recording and Freeze chunk, with manifest lengths/format/rate/channels/frame range/generation/checksum;
- host-specific callback compliance without waiting for disk I/O, audio-thread acknowledgement or global audio quiescence;
- validated chunk bounds/checksums and memory admission before large restore allocations;
- off-thread candidate restore preparation and one safe-point publication, preserving the prior active runtime if preparation/publication fails;
- explicit relink/recovery status and no silent replacement or omission of unsaved audio;
- atomic or recoverable final save publication.

Open engineering gates remain: exact AU/VST3/Standalone callback strategy, state size and chunk limits, compression, snapshot deadlines, staging/lease capacities and recovery UX. No implementation, host prototype, benchmark or runtime test was performed.


## Host adapter and format-boundary audit — 2026-11-27

A focused adapter review found that the prior host specification listed required capabilities but did not fully normalize callback context, inactive/null bus handling, host-vs-MIDI-clock authority, lifecycle reconfiguration generations or shutdown ownership.

`PLUGIN_COMPONENT_AND_BUS_SPECIFICATION.md` now defines a framework-independent normalized process boundary and explicit rules for:
- variable/zero-frame callbacks, sample-rate and process-mode context;
- per-call bus identity versus activation, absent/null buffers and negotiated channel layouts;
- master output remaining primary when optional layer outputs are inactive, without duplicate summing;
- explicit unavailable live-input state while preserving the instrument path;
- valid host transport as the plugin-context authority, with one selected clock authority in Standalone;
- generation-checked off-thread lifecycle reconfiguration and non-RT shutdown/retirement.

`PHASE3_INTERFACE_CONTRACTS.md` §3.4 carries the same invariants across the shared-core boundary. This is a documentation-level adapter contract only. AU component choice, actual host behavior, callback timing and bus activation still require the explicitly authorized minimal host prototypes; no SDK code or host test was run.


## Acceptance traceability count correction and Phase 5 backlog — 2026-11-27

A second-pass reconciliation expanded shorthand requirement references in the AC tables instead of counting only fully repeated IDs. This found six valid direct links that the API symbol matrix had previously marked as missing: GS-MOD-002 (AC-MOD-002), GS-MOD-005 (AC-MOD-004), GS-MOD-007 (AC-MOD-003), GS-PRS-008 (AC-PRS-009), and GS-SMG-010/011 (AC-AUD-008). The AC table now spells out all requirement IDs in those trace cells to avoid ambiguity.

The corrected baseline is:
- 124 unique R1 requirements.
- 49 unique requirement IDs directly referenced by AC table rows.
- Four additional requirements referenced by cross-domain release gates in R1_ACCEPTANCE_CRITERIA.md §7: GS-PLT-004, GS-NFR-002, GS-NFR-006 and GS-NFR-007.
- 53 requirements with an existing acceptance/release-gate link; 71 without one.

This supersedes the earlier 47/77 arithmetic. No requirement tier, product behavior or approved decision changed. The 71 remaining requirements are now enumerated in PHASE5_TEST_DESIGN_BACKLOG.md with candidate test intent, evidence type and dependencies. No AC IDs, pass thresholds, test results or performance claims were invented. The backlog is planning only; Phase 5 owns final test design and acceptance wording.

No code, Plugin Shell, host prototype, benchmark or merge was performed.

## AU/VST3 callback and bus contract cross-check — 2026-11-27

A review against current Apple Audio Toolbox and Steinberg VST3 public documentation found format-specific lifecycle details that the generic adapter contract had not yet stated precisely:

- AU maximumFramesToRender is set before render-resource allocation and cannot change while resources are allocated; the host caches the render block before realtime rendering. AU parameter scheduling may be called from any thread, and a failed input pull invalidates the current input data.
- VST3 sample rate and maxSamplesPerBlock cannot change while the component is active; the host must deactivate before setupProcessing() and then reactivate/restart. The host may call process() with no audio buses to flush parameters.
- VST3 per-call bus arrays require careful handling: check numInputs/numOutputs, permit null sample pointers for inactive buses, and account for trailing inactive buses omitted from the current arrays. kDefaultActive does not guarantee host activation.
- VST3 process context is optional and should be requested through IProcessContextRequirements when supported; returned context flags remain authoritative.
- VST3 process() and setProcessing() may execute on the audio thread; offline state callbacks may occur on the same thread as processing.

These constraints are now recorded in PLUGIN_COMPONENT_AND_BUS_SPECIFICATION.md §10, THREADING_AND_OWNERSHIP_SPECIFICATION.md §10, PHASE3_INTERFACE_CONTRACTS.md §3.5 and PHASE3_PLATFORM_AND_PLUGIN_RESEARCH.md §8. The normalized contract now distinguishes declared, present, active, arranged and buffer-valid bus state, plus audio-render versus parameter-flush process kind.

This is a documentation refinement only. It does not resolve Q-P06/Q-P09, choose AUv2/AUv3 or aumu/aufm, approve the five-bus host topology, or authorize a prototype. No code, host test or benchmark was performed.

## AU/VST3 render-capacity and transient-memory audit — 2026-11-27

A focused capacity review connected the host-specific maximum block contracts to the sample/state memory ledger. The previous documents stated that scratch is preallocated and that AU/VST3 maximum block sizes are negotiated, but did not define one shared `B`/actual-`N` invariant, distinguish borrowed host bus memory from engine-owned staging, or quantify the conditional five-output-plus-live-input scratch case.

The new `PHASE3_MEMORY_ADMISSION_AND_RENDER_CAPACITY_AUDIT.md` and companion updates now define:

- AU `maximumFramesToRender`, VST3 `ProcessSetup::maxSamplesPerBlock` and Standalone device maximum as the prepared capacity source for each render-resource generation.
- Actual render frames `N` must satisfy `N <= B`; over-capacity calls take a bounded adapter failure path and never trigger an in-callback allocation or resize.
- VST3 zero-bus parameter flush is not an audio render and must not touch audio scratch or advance audio/transport.
- Host input/output buffers are borrowed callback views; the memory ledger counts only engine-owned working planes and materialized staging copies.
- Five stereo output buses represent ten channels when all are exposed. If all five are copied to float32 scratch, the conditional payload is `40 × B` bytes; one additional stereo input staging copy adds `8 × B`.
- Physical host input buses are distinct from four logical per-layer source views. A read-only input may fan out to multiple layers without four duplicate copies.
- The one-stereo-input prototype configuration is explicitly a minimum host-validation case, not a product-wide maximum; DEC-020's no-fixed-product-cap policy remains intact.
- Checked wide byte arithmetic and checked conversion to `size_t` are required. Float32 sample width and a 32-bit frame-count type do not imply a 32-bit process; Q-T03 remains open.

The audit also reconciled the API sketch's prior `mainInput + layerInput[4]` ambiguity by making the physical input-bus collection explicit and describing the per-layer views as logical routed views that may alias it.

The arithmetic examples (1,024 and 4,096 frames) are illustrative only. They do not approve Q-T17's block range, a host bus topology, a memory budget, or a 32-bit target. The raw six-minute sample/Freeze figures remain unchanged and exclude runtime overhead.

Updated companion documents:
- `SAMPLE_AND_STATE_LIFECYCLE_SPECIFICATION.md` §5.2
- `PLUGIN_COMPONENT_AND_BUS_SPECIFICATION.md` §§3, 7, 11
- `THREADING_AND_OWNERSHIP_SPECIFICATION.md` §10.4
- `PHASE3_API_AND_SIGNAL_FLOW_SPECIFICATION.md` §§3.1, 14.1
- `PHASE3_API_SYMBOL_TRACEABILITY.md` (GS-PLT-001/003, GS-ARC-006/007, GS-SMG-012; corrected `ProcessBlock::frames` symbol)
- `PHASE3_INTERFACE_CONTRACTS.md` §3.6
- `docs/README.md`

Open gates remain Q-T03, Q-T05, Q-T07, Q-T17, Q-P06/Q-P09, AR-01/AR-02 and the owner-gated interpretation of mixed-layer Global Freeze preparation failure (successful-subset versus all-or-nothing); DEC-042 Source Snapshot product semantics remain approved. No code, host prototype, benchmark, numeric memory budget or product decision was added.



## Target-host capability evidence matrix — 2026-11-28

A documentation-only review of the proposed Q-P09 hosts was completed and recorded in `PHASE3_HOST_CAPABILITY_EVIDENCE_MATRIX.md`.

The review distinguishes:
- documented multi-output host routing from proof of the exact five-stereo-output plug-in layout;
- a side-chain/detector path from the required full audio-source input to the granular engine;
- host format applicability from product format scope;
- vendor documentation from actual host certification evidence.

Key findings:
- Logic Pro documents multi-output AU instruments and aux routing, but its documented side-chain signal controls a plug-in rather than being processed by it; full `aumu` source input remains unverified.
- Ableton Live documents up to 16 stereo plug-in outputs and third-party AU/VST side-chain routing; full granular source input remains unverified.
- Bitwig documents multi-out VST chains and explicitly does not support AU. Bitwig therefore remains a VST3 host only in the R1 matrix.
- REAPER documents AU/VST3 on macOS, multichannel track routing, plug-in pin connectors and a four-stereo-output VSTi example; the exact five-output plus live-instrument-input topology remains unverified.

The matrix defines the minimum host prototype tests, session persistence checks, block/lifecycle checks and evidence fields. It does not certify any host/format cell. DEC-020, DEC-026 and GS-ARC-006 remain unchanged; Q-P06/Q-P09 remain open. No prototype, code or benchmark was performed.


## 7. VST3 instrument component audit — 2026-11-28

The new `PHASE3_VST3_INSTRUMENT_COMPONENT_AUDIT.md` establishes the following evidence-based refinements:

- VST3 instrument identity is conveyed through class subcategory metadata; the processing component remains `IComponent` + `IAudioProcessor`, with a separate `IEditController`. The SDK's `AudioEffect` helper is not the host-visible category.
- A single 16-channel event input bus is the candidate baseline. The four R1 layers remain internal engine layers; DEC-034 is implemented by internal fan-out, not by assuming four VST3 event buses or Units.
- One full-band live-audio input is the minimum host-validation case. Its `kMain` versus `kAux` bus type remains unresolved until raw source samples are proven to reach the Granular/Sampler path.
- One main stereo master plus four auxiliary stereo layer outputs remains the semantic output model. Host activation is not guaranteed by `kDefaultActive`; inactive layer outputs must not remove or double-sum layer contributions in the master.
- DEC-038 requires per-note pitch identity and VST3 Note Expression; ordinary MIDI channel pitch bend alone is insufficient.
- Simple mode, `Fx|Instrument`, per-layer VST3 Units and input/output routing metadata are not claimed.

The API model is capable of expressing the proposed topology, but this is not host evidence. No VST3 host prototype, SDK integration, DSP code or benchmark was performed. Q-P09 exact versions, live-input routing, MPE delivery, output activation and save/reopen remain blockers.


## Cross-format event, automation and transport parity audit — 2026-11-28

The new `PHASE3_CROSS_FORMAT_EVENT_TRANSPORT_PARITY_AUDIT.md` compares Apple AU and Steinberg VST3 event, parameter-automation and transport APIs and defines a candidate shared-core normalization boundary.

Key findings:
- AU uses absolute sample-time event timestamps and parameter ramps with a duration; VST3 uses block-relative discrete-event offsets and separate per-parameter automation queues describing piecewise-linear curves.
- AUValue is in the AU parameter's declared range/unit, while VST3 ParamValue is normalized [0,1]; both require canonical-ID resolution and descriptor-based conversion before shared-core evaluation.
- VST3's documented relative position -1 is a previous-block continuity anchor. It must not enter the unsigned discrete-event offset path.
- VST3 Note Expression uses explicit note IDs. AU MPE arrives through MIDI 1.0 cable/member-channel and note lifecycle, requiring an explicit internal note-identity adapter and a still-open retrigger policy.
- AU musical-context and transport-state callbacks are independently optional. VST3 ProcessContext fields require per-field validity flags and SDK 3.7+ context requirements.
- VST3 hosts are not required to split every processing block at a cycle jump; intra-block loop-wrap accuracy therefore remains host-specific.
- VST3 parameter flush without audio buses is a control-only path, not an audio block or transport tick.

The audit adds a normalized `ParameterAutomationCurve`, field-valid `TransportSnapshot`, internal `NoteInstanceId` and explicit `HostProcessKind` proposal. It preserves AR-01, Q-T12/Q-T13, Q-P09 and host transport fallback as open gates.

Product consistency check: DEC-017/019/020/026/031/034/038/039 remain unchanged. The four layers still share one transport and sequencer; MPE remains per-note at ±48 semitones; valid host transport remains authoritative in plugin contexts.

The Phase 5 backlog now contains cross-format test families for AU/VST3 event-time conversion, automation curve equivalence, MPE identity, transport validity/cycle jumps, parameter flush, same-offset batches and variable-block partition parity. These are test-design proposals only; no new AC IDs, numeric thresholds or test results were created.

No host prototype, code, DSP, Plugin Shell, benchmark, product-scope change or merge was performed. API documentation establishes representational capability, not host parity.


## Standalone-first Phase 3 readiness-gate consolidation — 2026-11-28

The controlling Standalone exit model is now maintained in [PHASE3_STANDALONE_ARCHITECTURE_READINESS_GATE.md](PHASE3_STANDALONE_ARCHITECTURE_READINESS_GATE.md), with SG-00…SG-11 closure criteria. It consolidates the app/device, audio/decode/resource, MIDI/transport, persistence/recovery, parameter-registry, controller-only, integration/traceability and testability evidence.

The gate model distinguishes **Documented → Decision-ready → Approved → Implemented → Verified**. The current audits provide broad documented/decision-ready coverage but do not establish implementation or verification. Q-T01/Q-T03/Q-T04/Q-T07/Q-T12/Q-T15/Q-T16/Q-T17 and the completed 124/124 acceptance-link baseline remain material open gates. No implementation, benchmark, hardware test, Phase 5 execution, plugin work or merge is authorized by this consolidation.


## DEC-030 / DEC-042 product-decision consistency pass — 2026-11-28

A focused cross-document audit found that the authoritative decisions and acceptance criteria had been updated, but three Phase 2 source documents still contained earlier open/deferred wording:

- `SAMPLER_SPECIFICATION.md` §3 still described Loop Release ON/OFF as unresolved even though DEC-030 and AC-SMP-007 define the product behavior. §6 also still deferred Freeze semantics despite DEC-042.
- `AUDIO_IO_SPECIFICATION.md` §1 and §10 still deferred Freeze semantics, while §§8/11 already referenced approved DEC-042 behavior.
- `GRANULAR_SYNTH_REQUIREMENTS.md` change summary, GS-SMG-021 notes, dependency table and domain-spec index still described Freeze semantics as a future Phase 3 decision and Q-M05 as open.

These stale statements are now reconciled to DEC-030, DEC-042, `FREEZE_BEHAVIOR_SPECIFICATION.md` and the existing AC-SMP-007 / AC-AUD-005, AC-AUD-015…027 criteria. No requirement IDs, release tiers or product behavior were changed.

**Remaining owner gate:** AC-AUD-028 still asks whether mixed-preparation global Freeze failure publishes the ready subset at one boundary or aborts all four layers. DEC-042 establishes the logical global action and safe/visible failure, but does not settle this transaction policy. No architecture document should silently choose either behavior before owner approval.

No code, DSP, benchmark, hardware test or Phase 5 test execution was performed.


## R1 acceptance-link closure — 2026-11-28

The R1 Acceptance Criteria now contain 71 additional criteria for the previously unlinked requirement families. A fresh mechanical reconciliation against the canonical 124-row R1 architecture inventory confirms **124/124 requirements have an explicit acceptance/release-gate link**: 121 direct AC-table rows and three release-gate-only NFRs (GS-NFR-002/006/007). Zero requirements remain unlinked.

This closes documentation-level acceptance traceability only. The new criteria are not executed tests or pass evidence; implementation fixtures, numeric tolerances, reference setup and verification remain later-phase work. See R1_ACCEPTANCE_CRITERIA.md §9 and PHASE3_ARCHITECTURE_TRACEABILITY.md §8.


## Standalone closeout dossier — 2026-11-28

The [PHASE3_STANDALONE_CLOSURE_DOSSIER.md](PHASE3_STANDALONE_CLOSURE_DOSSIER.md) consolidates the final Q-T01…Q-T17 recommendations, owner/legal gates, Q-T12 registry completion criteria and objective closure rules. R1 acceptance-link documentation is complete at 124/124; unresolved technical/owner evidence and the absence of implementation/verification still prevent a truthful 100% Phase 3 verified claim.


## AC-AUD-028 interface-contract consistency correction — 2026-11-28

A targeted cross-document review found one unqualified statement in `PHASE3_INTERFACE_CONTRACTS.md` IF-07: its timing/failure cell stated that all prepared layers switch while failed layers remain unchanged, without marking that successful-subset behavior as owner-gated. This conflicted with the explicit AC-AUD-028 status in the Freeze, Threading, API/Signal-Flow, Sample/State and readiness-gate documents.

Corrected IF-07 (now v0.7) to preserve the approved invariants—one global transaction, one safe-point publication, no switch when transaction publication fails, and visible per-layer outcomes—while stating both mixed-preparation alternatives conditionally:

- If the owner approves successful-subset semantics, all ready layers switch together and failed layers remain unchanged.
- If the owner approves all-or-nothing semantics, no layer switches unless all four are ready.

Neither alternative is selected by this correction. AC-AUD-028 remains an owner decision; no Freeze product behavior, requirement, acceptance criterion, memory limit or implementation policy was changed. DEC-042 remains approved and unchanged.

Cross-check retained the matching owner-gate language in `THREADING_AND_OWNERSHIP_SPECIFICATION.md` §4.1, `PHASE3_API_AND_SIGNAL_FLOW_SPECIFICATION.md` Freeze contract, `SAMPLE_AND_STATE_LIFECYCLE_SPECIFICATION.md`, `FREEZE_BEHAVIOR_SPECIFICATION.md` §8 and `PHASE3_STANDALONE_ARCHITECTURE_READINESS_GATE.md` SG-05/SG-10. The remaining SG-10 conflict criterion is not marked complete because AC-AUD-028 still requires owner resolution.

No code, DSP, Plugin Shell, host prototype, benchmark, hardware test or Phase 5 test execution was performed.


## Q-T12 candidate descriptor manifest — initial snapshot (superseded 2026-11-28)

Historical snapshot of the first 217-row candidate manifest; later Sampler and Performance Position reconciliations below supersede its row totals and classifications.

Added [PHASE3_R1_PARAMETER_DESCRIPTOR_MANIFEST_CANDIDATE.md](PHASE3_R1_PARAMETER_DESCRIPTOR_MANIFEST_CANDIDATE.md), a reviewable one-row-per-candidate-semantic-control inventory covering the current R1 Standalone parameter families. The manifest contains 217 candidate rows; it classifies 95 as explicitly modulation-eligible, 101 as explicitly non-destination and 21 as unresolved. MIDI eligibility is 21 explicit YES, 1 explicit NO and 195 OPEN. These counts are generated from candidate rows and must not be represented as final unique parameter, expanded runtime instance, modulation destination or MIDI-mappable counts.

The manifest also makes previously implicit blockers explicit: the current candidate ID grammar cannot directly encode simultaneous layer/voice/envelope-type/stage dimensions; several controls may be semantic aliases; structural and controller-only actions need a separate command map; and persistence scope/default/range/mapping/smoothing metadata is incomplete. The document preserves these as OPEN rather than assigning canonical IDs or inventing product policy.

Integrated the manifest into the registry audit, family inventory, Open Questions, Standalone readiness gate, architecture traceability, Phase 5 design backlog, closure dossier, README and roadmap. DEC-043 remains unchanged: Standalone R1 is the active architecture scope; AU/VST3 host IDs, parameter trees, automation and implementation remain deferred. No code, DSP, Plugin Shell, host prototype, benchmark, hardware test or Phase 5 execution was performed. PR remains open/Draft and unmerged.


## Q-T12 Sampler and cross-engine alias reconciliation — initial snapshot (superseded 2026-11-28)

Historical snapshot before the subsequent Performance Position/Spatial Scope audit below. Its candidate-row counts and unresolved Position/Pan disposition are superseded by that later correction.

Added `PHASE3_QT12_SAMPLER_AND_CROSS_ENGINE_ALIAS_RECONCILIATION.md` and updated the candidate manifest from 217 to 219 rows. Two Sampler per-note controls (Spray and Pan Spray) are separate from Granular per-grain controls; Direction and Scan are represented once as cross-engine semantic candidates where the source supports that relationship. Source Position/Scan Position, Layer Pan/Performance Position and Live Input Level/Recording Input Gain remain unmerged where semantics or signal-stage identity are unresolved. Candidate classifications now read 97 modulation YES / 101 NO / 21 OPEN and 21 MIDI YES / 1 NO / 197 OPEN. Q-T12 and SG-08 remain open; no canonical ID, implementation or verification status is approved by this documentation change.


## Q-T12 Performance Position and spatial-control scope reconciliation — 2026-11-28

Added [PHASE3_QT12_PERFORMANCE_POSITION_AND_SPATIAL_SCOPE_AUDIT.md](PHASE3_QT12_PERFORMANCE_POSITION_AND_SPATIAL_SCOPE_AUDIT.md). Source review distinguishes Granular's layer-owned base Position (GS-GRN-004 / GRN-04) from Scan offset/movement and per-grain Pan (GS-GRN-006 / GRN-07). The per-layer Granular Performance Position operation (GS-SEQ-009) is proposed as a controller alias to the source Position descriptor, not a second stored parameter. Per-voice modulation outputs are derived runtime values, not extra stored descriptors. The current R1 sources do not explicitly require a separate Layer Pan control, so `layer.spatial.pan` remains an unverified candidate and is no longer attributed to GS-GRN-006 or marked MIDI-eligible. Sampler's Position operation remains owner-gated because its specification identifies a selected spawn position and a separate Scan offset but does not define the control binding.

The 219 numbered manifest entries now classify as 218 parameter-descriptor candidates plus one controller alias. Candidate-row counts are 97 modulation YES / 101 NO / 20 OPEN / 1 N/A alias and 20 MIDI YES / 1 NO / 198 OPEN. These are not final unique parameter, expanded-instance, modulation-destination or unique MIDI-target counts. Q-T12 and SG-08 remain open; no canonical ID, product change, implementation or verification status is approved by this correction.


## Standalone MIDI producer-topology refinement — 2026-11-29

A targeted review of the Standalone MIDI lifecycle and Threading/Ownership specifications found that the generic queue inventory described one “MIDI/device → audio” SPSC path without establishing that this logical domain has only one callback producer. The endpoint lifecycle permits independently active endpoint streams, while the product decision on merging/selecting multiple endpoints remains open. An SPSC queue shared by concurrent callbacks would be invalid.

Updated the architecture without deciding the endpoint product policy or selecting a platform API:

- Threading/Ownership §3.1.1 now defines a producer stream as a serialized callback execution context, requires proof of a single producer before selecting SPSC, isolates independent callback streams, and leaves same-endpoint concurrent callbacks gated on a reviewed bounded MPSC or proven non-blocking serialization design.
- Standalone MIDI lifecycle §5.3.1 now carries endpoint identity, connection generation and source-local sequence through bounded per-stream queues, rejects stale generations, bounds per-source drain/overflow accounting and prohibits callback-arrival race as event order.
- IF-09 now states the producer/lifetime contract and separates active Standalone device ingress from deferred host ingress under DEC-043.
- SG-06 and architecture traceability now include the producer-topology closure evidence. Four planned fixtures, MIDI-DEV-10…13, cover concurrent endpoints, same-endpoint callback concurrency, per-source saturation isolation and stale queued events after reconnect. The Phase 5 backlog and README index were updated to 27 planned Standalone MIDI fixtures.

Consistency review: DEC-016/021 controller-only operation, DEC-034 shared-channel fan-out, DEC-039 clock behavior and DEC-043 Standalone-first scope remain unchanged. No decision was made about the number of active endpoints, endpoint-role merging, Core MIDI/API selection, numeric capacities or cross-source same-offset musical precedence. AU/VST3 host ingress remains deferred under DEC-043.

Documentation-only verification: source links and fixture ranges cross-checked across Threading/Ownership, Standalone MIDI lifecycle, IF-09, SG-06, architecture traceability, Phase 5 backlog and README. No code, DSP, Plugin Shell, benchmark, hardware test or Phase 5 execution was performed. SG-06 remains documented, not approved/implemented/verified.

## Standalone MIDI ingress memory-admission refinement — 2026-11-29

A review of the latest Standalone MIDI producer-topology work found that fixed queue boundedness had been specified, but the queue allocations were not yet explicitly reconciled with the global physical-memory ledger. The gap matters during endpoint activation and reconnect, when old and candidate queue generations may coexist.

Documentation updates:
- `PHASE3_MEMORY_ADMISSION_AND_RENDER_CAPACITY_AUDIT.md` §14 defines symbolic per-producer queue-slot, aligned event-stride, queue-metadata, optional recovery/mailbox/parser and transition-peak accounting. It adds checked-arithmetic and no-double-count rules.
- `THREADING_AND_OWNERSHIP_SPECIFICATION.md` §3.1.2 requires complete off-callback reservation before producer activation and non-RT retirement after producer quiescence and consumer release.
- `PHASE3_STANDALONE_MIDI_DEVICE_AND_TRANSPORT_LIFECYCLE_AUDIT.md` §5.3.2 binds queue memory to endpoint-generation lifecycle without choosing endpoint count or platform API.
- `PHASE3_INTERFACE_CONTRACTS.md` §7.1 refines IF-09 with fixed-storage admission and failure behavior.
- `PHASE3_ARCHITECTURE_TRACEABILITY.md` §13 maps the new memory obligations to GS-MID and GS-NFR requirements.
- `PHASE3_STANDALONE_ARCHITECTURE_READINESS_GATE.md` updates SG-06 from the stale 23-fixture count to 31 and adds explicit queue-memory closure evidence.
- `PHASE5_TEST_DESIGN_BACKLOG.md` adds MIDI-MEM-01…04; the Standalone MIDI fixture family now contains 31 planned scenarios (27 existing + 4 new).
- `docs/README.md` updates the active audit and memory-ledger descriptions.

The accounting remains symbolic because the endpoint/producer maximum, concrete normalized event-record layout, queue capacities and any MPSC implementation are not approved or evidenced. No numeric endpoint cap, byte budget, event ABI or platform API was selected. DEC-016/021/034/039/043 and DECISIONS_LOG remain unchanged. No code, DSP, Plugin Shell, benchmark, hardware test, Phase 5 execution or AU/VST3 implementation was performed.

## Cross-domain Resource Coordinator admission transaction — 2026-11-29

The latest memory-admission review identified a remaining integration gap: individual domains had reservation rules, but no explicit serialized transaction boundary prevented concurrent subsystems from spending the same remaining headroom or releasing accounting before candidate disposal and reader retirement.

Added [PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md](PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md) as a proposed framework-independent contract and indexed it across the active Standalone architecture.

Refinements:
- PHASE3_MEMORY_ADMISSION_AND_RENDER_CAPACITY_AUDIT.md §15 defines the aggregate physical-byte/capacity ledger and reservation continuity.
- THREADING_AND_OWNERSHIP_SPECIFICATION.md §20 establishes non-RT coordinator ownership and prohibits callback ledger access.
- SAMPLE_AND_STATE_LIFECYCLE_SPECIFICATION.md §16 binds sample, recording, Freeze and restore ownership to the shared reservation lifecycle.
- PHASE3_STATE_IO_SCHEDULING_AND_PEAK_MEMORY_ADMISSION_AUDIT.md §15 separates state-I/O admission from persistence commit and runtime publication.
- PHASE3_INTERFACE_CONTRACTS.md §7.2 maps the coordinator across IF-01/03/05/06/07/09/11.
- PHASE3_STANDALONE_AUDIO_RATE_DECODE_AND_RESOURCE_ADMISSION_AUDIT.md §11 binds decode, render and grain reservations to the same ledger.
- SG-05/06/07/10 closure criteria and Phase 5 backlog were extended; RES-ADM-01…12 are planned fixtures.
- Architecture Traceability and README now index the contract.

Verification is documentation-only. The transaction state machine distinguishes Reserved, Preparing, Prepared, PublishPending, Active, Retiring, Aborting and Released. Multi-category admission is all-or-none at the ledger level; publication retains the same accounting identity; disposal/quiescence precedes release. This does not select a thread, mutex, allocator, queue primitive, numeric budget or product behavior.

AC-AUD-028 remains open; no Global Freeze mixed-preparation policy was inferred. DECISIONS_LOG was not changed. The 7/66 documentary readiness snapshot is unchanged. No code, DSP, Plugin Shell, AU/VST3 implementation, benchmark, hardware test or Phase 5 execution was performed.


## Resource Coordinator retention-lease and retirement-capacity reconciliation — 2026-11-29

A cross-document review of the Resource Coordinator against the rolling-recording, Freeze, state-I/O and Threading/Ownership protocols found that the generic Retiring state did not yet make several bounded capacity and ownership facts explicit: multiple readers can retain the same page generation; a recorder needs writable capacity while pages are pinned; a structural swap needs a reclaim destination before publication; and admission, preparation, publication, retirement and persistence failures have different authorities.

The proposed contract was refined without selecting a page-pinning algorithm, queue topology, numeric capacity or product behavior:

- `PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md` v0.2 §§4.1–4.3 defines physical-allocation identity separately from page-generation, per-reader lease token, pinned-page capacity, writable-page capacity and retirement credit. It specifies all-or-none multi-range capture, last-reader release, generation-safe duplicate/stale-release handling, pre-publication retirement-credit reservation and boundary-specific status ownership.
- `THREADING_AND_OWNERSHIP_SPECIFICATION.md` §20 binds reader quiescence and retirement-credit transfer to the existing non-RT ownership model; render never calls the coordinator, waits, destroys or overwrites an outstanding retirement entry.
- `SAMPLE_AND_STATE_LIFECYCLE_SPECIFICATION.md` §16 and `PHASE3_STATE_IO_SCHEDULING_AND_PEAK_MEMORY_ADMISSION_AUDIT.md` §15 now distinguish multiple reader leases from physical copies and require cancellation to retain leases until readers and staging are quiescent.
- `PHASE3_MEMORY_ADMISSION_AND_RENDER_CAPACITY_AUDIT.md` §15 and `PHASE3_INTERFACE_CONTRACTS.md` §7.2 carry the capacity-vector and status-ownership obligations.
- SG-05/07/10, Architecture Traceability §15, Phase 5 backlog §23 and README now reference RES-ADM-13…18.

Consistency review preserves DEC-025 recording persistence, DEC-042 Source Snapshot behavior, DEC-043 Standalone-first scope and AC-AUD-028 as an unresolved owner gate. No decision was made about page/segment implementation, maximum reader count, writable-page reserve, retirement queue/fallback capacity, collector scheduling or status UX. The documentary readiness snapshot remains 7/66; no gate is closed by a proposal.

All six new RES-ADM fixtures are planned only. No source code, DSP, Plugin Shell, AU/VST3 implementation, benchmark, hardware test or Phase 5 execution was performed.


## Bounded retirement and completion capacity proof — 2026-11-29

A follow-up audit connected the existing retirement-credit contract to the concrete Standalone publication-producer and reader classes. The new `PHASE3_BOUNDED_RETIREMENT_AND_COMPLETION_CAPACITY_PROOF.md` distinguishes retirement units from reader claims, lists sample/graph/render/MIDI/state-restore/Freeze/recording/pool producers, and records the quiescence obligations for voices/grains, render callbacks, MIDI callbacks/consumer, capture readers and state-I/O workers.

The symbolic model defines R_max = Σ(A_d × U_d) for outstanding distinct retirement units, P_max for publication-result records, J_max for preparation jobs and L_max for reader/lease records. It requires each transaction to reserve its ticket, handoff destination, collector/terminal-completion path and command/result capacity before publication. It explicitly proves safety only conditionally: stalled readers retain tickets and trigger pre-publication backpressure; no liveness or maximum reclamation latency is claimed.

The contract is cross-linked from Resource Coordinator §10, Threading §21, Sample/State Lifecycle §17, State I/O §16, Memory Admission §16, Interface Contracts §7.3, Readiness Gate §8 and Architecture Traceability §16. Phase 5 backlog §24 adds RES-ADM-19…25 as planned fixtures.

The finite maxima remain open: outstanding operations and displacement per domain, reader/lease multiplicity, callback/producer concurrency, worker/completion capacity and concrete record sizes. Q-T07 and AC-AUD-028 remain gates. DECISIONS_LOG was not changed; DEC-025/042/043 are preserved. The 7/66 documentary readiness snapshot is unchanged. No code, DSP, Plugin Shell, AU/VST3 implementation, benchmark, hardware test or Phase 5 execution was performed.


## Reservation-enforced materialization audit — 2026-11-29

A cross-domain review identified that estimate-to-actual reconciliation is safe only when allocation itself is constrained before it occurs. The new [PHASE3_RESERVATION_ENFORCED_MATERIALIZATION_AUDIT.md](PHASE3_RESERVATION_ENFORCED_MATERIALIZATION_AUDIT.md) requires every project-owned allocation/growth to consume a bounded permit derived from an already admitted root transaction.

The refinement:
- makes reserved-to-materialized accounting a state transition under one allocation identity, not a second charge;
- requires reservation extension before the next allocation when variable output exceeds the current permit;
- accounts moving growth as old + new + workspace until disposal, without assuming realloc is in-place;
- treats opaque platform/library decoder workspace as an explicit Q-T16 evidence gap rather than zero;
- requires checked declared/expanded state-chunk sizes and preserves required DEC-025/042 payloads on restore rejection;
- adds RES-MAT-01…08 as planned fixtures and cross-links the Resource Coordinator, memory, decoder, lifecycle, threading, interface, traceability, backlog and readiness-gate documents.

DEC-025/042/043 and DECISIONS_LOG are unchanged. The 7/66 documentary readiness snapshot and 124/124 R1 acceptance/release-gate links are unchanged. No code, DSP, Plugin Shell, AU/VST3 host research/implementation, benchmark, hardware test, Phase 5 execution or PR merge was performed.


## Materialization permit lifecycle and idempotent accounting — 2026-11-29

A follow-up review found that the pre-allocation permit rule did not yet define replay-safe state transitions, cancellation during an in-flight allocator call or the distinction between permit completion and allocation disposal. Added [PHASE3_MATERIALIZATION_PERMIT_LIFECYCLE_AND_IDEMPOTENT_ACCOUNTING_AUDIT.md](PHASE3_MATERIALIZATION_PERMIT_LIFECYCLE_AND_IDEMPOTENT_ACCOUNTING_AUDIT.md).

The refinement:
- defines single-use, root-generation-bound permits for one physical allocation identity or bounded chunk;
- reserves permit, allocation-record and terminal-completion capacity before a worker may claim/allocate;
- makes Issue/Claim/Materialize/FailedNoAllocation/Revoke/Extend/Cancel/Release replay-safe by stable operation identity;
- keeps a claimed permit fully charged while its allocator outcome is in flight or unknown; cancellation is not revocation or proof of no allocation;
- transfers the permit maximum to actual allocation bytes on success, returns unused extent to the root once, and keeps allocation bytes charged through reader quiescence and confirmed non-RT disposal;
- prevents duplicate/stale release from decrementing twice or affecting a reused address/generation;
- adds RES-MAT-09…17 as planned fixtures and cross-links Resource Coordinator, Interface Contracts, Threading/Ownership, Memory Admission, Traceability, Readiness Gate, Phase 5 backlog and README.

DEC-025/042/043 and DECISIONS_LOG remain unchanged; AC-AUD-028 remains a separate owner gate. The 7/66 documentary readiness snapshot and 124/124 R1 acceptance/release-gate links are unchanged. No numeric capacity, allocator, token ABI, synchronization primitive or retry timeout was selected.

No code, DSP, Plugin Shell, UI, AU/VST3 host research/implementation, benchmark, hardware test, Phase 5 execution, process-memory measurement or PR merge was performed.


## Bounded permit and completion-record capacity proof — 2026-11-29

Added [PHASE3_BOUNDED_PERMIT_AND_COMPLETION_RECORD_CAPACITY_PROOF.md](PHASE3_BOUNDED_PERMIT_AND_COMPLETION_RECORD_CAPACITY_PROOF.md) to connect the single-use permit state machine to the finite storage required for asynchronous outcomes.

The proof separates root, permit, idempotency/replay, attempt, pre-reserved allocation, materialization/extension/cancellation outcome, live allocation and disposal-completion records. It identifies the key finite-storage condition missed by stable IDs alone: terminal replay results cannot be retained forever in a finite table, and cannot be evicted while an old producer/worker may still return. A bounded per-root operation sequence or safe compaction watermark with generation fencing is required.

The model adds RES-MAT-18…27 to the planned test backlog and cross-links Resource Coordinator, Memory Admission, Threading/Ownership, Interface Contracts, Traceability, Readiness Gate and README. A consistency pass also removed duplicated SG-05 and SG-07 checklist lines.

All maxima and record layouts remain OPEN. DECISIONS_LOG is unchanged; DEC-025/042/043 and AC-AUD-028 are preserved. The 7/66 documentary readiness snapshot and 124/124 R1 traceability links are unchanged. No code, DSP, Plugin Shell, AU/VST3 host work, benchmark, hardware test, Phase 5 execution or merge was performed.


## Capacity evidence and enforcement matrix — 2026-11-29

Added [PHASE3_CAPACITY_EVIDENCE_AND_ENFORCEMENT_MATRIX.md](PHASE3_CAPACITY_EVIDENCE_AND_ENFORCEMENT_MATRIX.md) to connect the Standalone capacity proofs to their evidence source, exact enforcement boundary, fail-closed behavior and planned validation oracle. The matrix covers root/document transactions, sample/decode, restore/migration, recording/Freeze, device/render generations, MIDI producer topology, voice/grain pools, permit/retirement/completion metadata and the aggregate cross-domain peak.

A consistency review found a duplicate symbol: the bounded permit proof used T_d for the maximum admitted root transactions, while the concurrency envelope used A_d for the same quantity. The permit proof now uses A_d; T_d is not an additional pool or multiplier. PM_d (permit records) remains distinct from P_d (publication results).

Added RES-CAP-01…10 to the planned test backlog and linked them through Resource Coordinator, Memory Admission, Threading/Ownership, IF contracts, Architecture Traceability, Readiness Gate and README. AC-AUD-028 and multiple-open-document policy remain owner-gated; Q-T07/Q-T15/Q-T16/Q-T17 remain evidence gates. The 7/66 documentary snapshot and 124/124 R1 traceability links are unchanged. No decision record, numeric maximum, framework/API, allocator, code, DSP, Plugin Shell, benchmark, hardware test or Phase 5 execution was added.


## Replay compaction and generation fencing — 2026-11-29

Added [PHASE3_REPLAY_COMPACTION_AND_GENERATION_FENCING_AUDIT.md](PHASE3_REPLAY_COMPACTION_AND_GENERATION_FENCING_AUDIT.md) to turn the bounded-permit proof's replay-compaction prerequisite into an explicit conditional protocol.

The proposal defines a complete operation identity (root generation, bounded producer slot/epoch, non-wrapping sequence, operation kind and payload digest), per-domain namespace/window bounds (`I_d >= I_control_d + Σ B_{d,k}`), and a contiguous safe watermark. Compaction requires terminal outcomes, result consumption, retry closure or epoch retirement, and proof that no old writer can touch reused completion storage. OutcomeUnknown, lower sequence gaps, unconsumed results and unfenced workers retain their records. Live allocation/disposal identity transfers to persistent ownership before root-local compaction.

Added RES-REPLAY-01…09 as planned fixtures and cross-linked the permit-capacity proof, permit lifecycle, Resource Coordinator, Threading/Ownership, Interface Contracts, Architecture Traceability, Readiness Gate, Phase 5 backlog and README. `K_d`, `B_{d,k}`, acknowledgement/worker-fence evidence and persistent-owner maxima remain OPEN. No readiness gate is closed; 7/66 documentary readiness and 124/124 R1 traceability are unchanged. DECISIONS_LOG and DEC-025/042/043 remain unchanged; AC-AUD-028 and multiple-open-document policy remain owner-gated.

No code, DSP, Plugin Shell, UI, AU/VST3 host research or implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution or PR merge was performed.


## Replay namespace capacity and worker termination — 2026-11-29

Added [PHASE3_REPLAY_NAMESPACE_CAPACITY_AND_WORKER_TERMINATION_PROOF.md](PHASE3_REPLAY_NAMESPACE_CAPACITY_AND_WORKER_TERMINATION_PROOF.md) after reviewing the replay-compaction prerequisite and identifying that “worker completed” conflated distinct safety barriers.

The new contract separately tracks execution termination, side-effect-scope closure, terminal-result publication, completion-writer fencing, coordinator result consumption and producer retry closure. It defines the pre-dispatch identity/reservation envelope, valid versus insufficient fence evidence, independent release conditions, root-close behavior and symbolic capacities J_d, X_d and Cw_d. A consumed result does not release a destination while an old writer may touch it; a fenced writer does not release a replay result while producer retries remain possible.

Integrated the contract into Replay Compaction, Resource Coordinator, Threading/Ownership, IF-01/03/06/07/11, Architecture Traceability, Phase 5 Test Design Backlog and README. Added RES-WORK-01…10 as planned fixtures only. Executor/worker topology, side-effect closure, join/drain/final-writer-fence evidence and all maxima remain OPEN.

DECISIONS_LOG and DEC-025/028/042/043 remain unchanged. AC-AUD-028 and multiple-open-document policy remain owner-gated. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124; no gate is closed.

No code, DSP, Plugin Shell, UI, AU/VST3 host research or implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution or PR merge was performed.


## Worker-boundary inventory and callback-fence evidence — 2026-11-29

Added [PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md](PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md) after cross-reading the current Standalone device/app, MIDI, sample/state, state-I/O, Resource Coordinator and Threading/Ownership contracts.

The matrix distinguishes non-RT worker tasks from MIDI/device callback producers, the audio/render consumer, the serialized admission coordinator and independent source readers. It maps sample decode and optional analysis, project restore/migration, save/autosave/recovery/export, Freeze/recording copy, device configuration preparation, MIDI endpoint/queue-set preparation, retirement/disposal and application shutdown. For each it records the root/child boundary, side effects, required fence/quiescence evidence and fail-closed ownership rule.

The key additional distinction is that worker termination does not prove callback or reader quiescence: a render-configuration builder may finish while an old audio callback is in flight; MIDI unregister may return while a producer callback is active; serializer completion may occur while another reader still owns a page lease. These resources remain charged until the exact applicable fence and consumer/reader release are established.

Added RES-FENCE-01…13 as planned fixtures and integrated the matrix into Threading/Ownership, Resource Coordinator, IF contracts, device/MIDI/state/sample lifecycle, Architecture Traceability, Readiness Gate, Phase 5 backlog and README. Executor/API semantics, worker/producer/reader/callback maxima and all numeric capacities remain OPEN. DECISIONS_LOG and DEC-025/028/039/040/042/043 remain unchanged; AC-AUD-028 remains owner-gated. Documentary readiness remains 7/66 and R1 traceability remains 124/124. No gate is closed.

No code, DSP, Plugin Shell, UI, AU/VST3 host work, benchmark, hardware test, process-memory measurement, Phase 5 execution or PR merge was performed.


## Standalone executor and callback-quiescence evidence — 2026-11-29

Added [PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md](PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md) after reviewing the worker-boundary inventory against current official Apple API references.

The audit distinguishes cooperative OperationQueue cancellation from actual task termination/drain, and distinguishes Core Audio stop/destroy, Core MIDI disconnect/dispose, property-listener removal and AudioConverter disposal from proof that an already-entered callback/active conversion has returned. The reviewed public references do not establish a universal in-flight drain for these operations. Callback-entry closure, callback return, audio-consumer drain, source-reader quiescence and result reconciliation therefore remain separate obligations.

Added RES-QUIESCE-01…15 to the Phase 5 design backlog as planned fixtures only. Updated Resource Coordinator, Threading/Ownership, Interface Contracts, device/MIDI lifecycle, traceability, readiness gate, worker inventory and README cross-links. DECISIONS_LOG remains byte-identical; DEC-025/028/039/040/042/043 and AC-AUD-028 are preserved. Documentary readiness remains 7/66 and R1 traceability remains 124/124. No gate is closed.

No code, DSP, Plugin Shell, AU/VST3 host research/implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution or PR merge was performed.
## Callback-context reclamation protocol and test oracle — 2026-11-29

Added [PHASE3_CALLBACK_CONTEXT_RECLAMATION_PROTOCOL_AND_TEST_ORACLE.md](PHASE3_CALLBACK_CONTEXT_RECLAMATION_PROTOCOL_AND_TEST_ORACLE.md) after identifying that callback-entry closure, admitted payload use, external registration lifetime and consumer/reader drain must not be collapsed into one in-flight counter or one platform stop result.

The proposal separates a stable Dispatch Anchor from the Payload Context. Callback acquire versus payload-admission seal must be linearizable: an invocation is either counted before the seal or denied before payload dereference. A payload may be reclaimed only after admitted-use drain plus its independent consumer, reader and deferred-side-effect obligations; the anchor additionally requires exact external no-future-entry evidence and return of every invocation that could have reached it. If the anchor cannot be separated safely or the API cannot fence future entry, the relevant object remains quarantined and charged.

Added RES-CTX-01…14 to the Phase 5 design backlog and linked the protocol through Threading/Ownership, Resource Coordinator, Interface Contracts, worker-boundary inventory, executor/callback evidence, Architecture Traceability, Readiness Gate and README. These are planned fixtures only. No callback API, synchronization primitive, object layout, fallback behavior or numeric capacity was selected. DECISIONS_LOG remains byte-identical (blob SHA 967a29083b3760f34bb5e46d15dcb659d4c2194e); DEC-025/028/039/040/042/043 and AC-AUD-028 are preserved. Documentary readiness remains 7/66 and R1 traceability remains 124/124. No gate is closed.

No source code, DSP, Plugin Shell, UI, AU/VST3 host work, benchmark, hardware test, process-memory measurement, Phase 5 execution or PR merge was performed.


## Per-domain callback admission and seal boundary matrix — 2026-11-29

Added [PHASE3_PER_DOMAIN_CALLBACK_ADMISSION_AND_SEAL_BOUNDARY_MATRIX.md](PHASE3_PER_DOMAIN_CALLBACK_ADMISSION_AND_SEAL_BOUNDARY_MATRIX.md) after cross-reading the current callback reclamation protocol, executor/API evidence gate, Standalone device/app lifecycle, Standalone MIDI lifecycle, Resource Coordinator, Interface Contracts and Threading/Ownership.

The matrix separates four callback domains rather than applying one generic stop rule:

- Core Audio IOProc: stop and destroy are not promoted to an in-flight callback drain; render payload also waits for audio-consumer and reader quiescence.
- Core Audio property listener: unregister and dispatch-queue drain are separate; a queue barrier is conditional on exact no-later-enqueue and queue-generation evidence.
- Core MIDI receive: disconnect/dispose, callback return/serialization and audio-consumer drain are independent; endpoint, producer-stream and in-flight callback counts remain distinct.
- AudioConverter input callback: converter disposal is separate from active conversion-call closure and supplied-buffer reader release.

Added RES-DOMAIN-01…12 as planned fixtures and cross-linked the matrix into the device/MIDI lifecycle, executor evidence, Resource Coordinator, Threading/Ownership, Interface Contracts, Architecture Traceability, Readiness Gate, Phase 5 backlog and README.

Consistency review: DEC-025/028/039/040/042/043 and the approved Standalone/R1 behavior remain unchanged. AC-AUD-028 and multiple-open-document policy remain owner-gated. Q-T01/Q-T03/Q-T16/Q-T17, exact API fences, post-seal fallbacks and all callback/queue/reader maxima remain OPEN. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124. No gate is closed.

No source code, DSP, Plugin Shell, UI, AU/VST3 host work, benchmark, hardware test, process-memory measurement, Phase 5 execution or PR merge was performed.


## Callback failure, timeout and quarantine recovery state machine — 2026-11-29

Added [PHASE3_CALLBACK_FAILURE_TIMEOUT_AND_QUARANTINE_RECOVERY_STATE_MACHINE.md](PHASE3_CALLBACK_FAILURE_TIMEOUT_AND_QUARANTINE_RECOVERY_STATE_MACHINE.md) to close the failure-path gap left by the per-domain callback seal matrix. The new proposal defines independent per-identity lifecycle states, a generation-bound Quarantined state, timeout semantics, exact late-evidence recovery, domain-specific retained ownership and shutdown behavior.

The key correction is explicit: timeout, cancellation, stop/unregister/disconnect success without the required fence, worker exit, queue emptiness or a zero observed before the correct seal cannot authorize release. Quarantine preserves the last confirmed evidence and every unresolved byte/non-byte charge; recovery is same-identity and non-RT. Retry is not automatic and requires exact idempotency evidence. Quarantine capacity must be reserved before crossing callback/worker/activation/publication boundaries; saturation rejects before the boundary.

Added RES-QUAR-01…12 to the Phase 5 design backlog and cross-linked the state machine into Resource Coordinator, Threading/Ownership, Interface Contracts, Architecture Traceability, Readiness Gate and README. DECISIONS_LOG remains unchanged; DEC-025/028/039/040/042/043 and AC-AUD-028 are preserved. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124. No gate is closed.

No code, DSP, Plugin Shell, UI, AU/VST3 host implementation/research, benchmark, hardware test, process-memory measurement, Phase 5 execution or PR merge was performed.


## Standalone shutdown dependency graph and status propagation — 2026-11-29

Added [PHASE3_STANDALONE_SHUTDOWN_DEPENDENCY_GRAPH_AND_STATUS_PROPAGATION.md](PHASE3_STANDALONE_SHUTDOWN_DEPENDENCY_GRAPH_AND_STATUS_PROPAGATION.md) after reconciling the application/device lifecycle, Resource Coordinator, worker/callback fence, persistence, Threading/Ownership and quarantine contracts.

The new partial-order graph separates ordinary admission sealing from bounded pre-reserved close-scope work; freezes the accepted root/child set; and keeps external no-future-entry, in-flight callback return, audio/MIDI consumer drain, recording final watermark, Freeze terminal state, persistence commit, worker/side-effect/writer closure, source-reader release, retirement, disposal and ledger/root close as distinct prerequisites. Save/Discard/Cancel remains explicit. The application coordinator derives a status vector from domain-owned evidence and cannot report clean shutdown while any applicable obligation is pending or quarantined.

Added RES-SHUT-01…18 to the Phase 5 design backlog as planned fixtures only. Integrated the graph into the Standalone device/app lifecycle, quarantine state machine, Resource Coordinator, Threading/Ownership, IF contracts, Architecture Traceability, Readiness Gate and docs README.

Consistency review: DECISIONS_LOG remains byte-identical; DEC-025/039/040/042/043 and the Standalone-first DEC-043 boundary are unchanged. AC-AUD-028 remains owner-gated. Q-T01/Q-T03/Q-T15/Q-T16/Q-T17, process-exit behavior with an externally reachable callback anchor, and all close-scope/domain maxima remain OPEN. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124; no gate is closed.

No code, DSP, Plugin Shell, UI, AU/VST3 host work, benchmark, hardware test, process-memory measurement, Phase 5 execution or PR merge was performed.

## Close-scope capacity inventory and pre-reservation proof — 2026-11-29

Added [PHASE3_CLOSE_SCOPE_CAPACITY_INVENTORY_AND_PRE_RESERVATION_PROOF.md](PHASE3_CLOSE_SCOPE_CAPACITY_INVENTORY_AND_PRE_RESERVATION_PROOF.md) after reconciling the shutdown dependency graph with the Resource Coordinator, bounded-retirement proof, admission concurrency envelope, Threading/Ownership and memory-admission contracts.

The inventory maps SD-00…SD-16 to shutdown control/status, accepted work, callback/source fences, consumer drain, recording/Freeze, Save, reader release, worker reconciliation, retirement, disposal, quarantine and persistent-owner transfer. It distinguishes obligations already covered by root/registration/reader/publication reservations from genuinely incremental close-only jobs/results/staging, preventing both double charging and unreserved teardown work.

A conditional overlap proof requires pre-reserved capacity to cover every feasible simultaneously-live obligation set. Save staging/readers/jobs are admitted before SD-02; callback/quarantine capacity before registration; recording finalization before recording; Freeze capacity before preparation; retirement before publication; disposal completion before dispatch; persistent-owner capacity before root transfer. N_close_roots remains OPEN because multiple-open-document policy is owner-gated.

Added RES-CLOSE-01…12 to the Phase 5 design backlog as planned fixtures only. Readiness remains 7/66; R1 acceptance/release-gate traceability remains 124/124. DECISIONS_LOG is unchanged; DEC-025/028/039/040/042/043 and AC-AUD-028 are preserved. No gate is closed.

No source code, DSP, Plugin Shell, UI, AU/VST3 host work, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or PR merge was performed.


## Shutdown reservation manifest and atomic pre-seal gate — 2026-11-29

Added [PHASE3_SHUTDOWN_RESERVATION_MANIFEST_AND_PRE_SEAL_GATE_CONTRACT.md](PHASE3_SHUTDOWN_RESERVATION_MANIFEST_AND_PRE_SEAL_GATE_CONTRACT.md) to turn the close-scope inventory into an auditable, generation-bound admission gate.

The manifest records the exact accepted root/child/attempt/writer set, reachable teardown obligations, domain owner, reservation provenance, feasible overlap set, terminal predicate and failure-retention path. It is a read-only projection of existing reservations, not a second ledger or a new capacity pool. Manifest control storage is covered by the root/control reservation before activation.

The critical correction is atomicity: accepted-set and ledger revisions must be validated at the same serialized linearization point that freezes accepted work and seals ordinary admission at SD-02. A separate check-then-seal sequence would permit a TOCTOU race. Missing capacity, stale/duplicate identities, unknown maxima or a required unresolved owner gate block the seal; no late reservation or post-seal repair is allowed.

Added RES-MAN-01…12 to the Phase 5 design backlog as planned fixtures only. DECISIONS_LOG remains byte-identical; DEC-025/028/039/040/042/043 and AC-AUD-028 are preserved. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124. No gate is closed.

No source code, DSP, Plugin Shell, UI, AU/VST3 host work, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or PR merge was performed.

## Reservation-to-ledger reconciliation and ownership transfer proof — 2026-11-29

Added [PHASE3_RESERVATION_TO_LEDGER_RECONCILIATION_AND_OWNERSHIP_TRANSFER_PROOF.md](PHASE3_RESERVATION_TO_LEDGER_RECONCILIATION_AND_OWNERSHIP_TRANSFER_PROOF.md) after reviewing the current PR's reservation-enforced materialization, permit lifecycle, bounded record-capacity, shutdown manifest, Resource Coordinator and ownership contracts.

The new proof separates physical allocation identity/bytes from non-byte record capacity and distinguishes permit conversion, publication/retirement, reader release, callback reclamation, worker-result handoff, quarantine and root-to-persistent-owner transfer. It defines a generation-bound Prepare/Validate/Commit/Acknowledge protocol, exact-once handling for unknown transfer outcomes, and root-close preconditions. Physical bytes remain charged once; coexisting source/destination metadata records remain separately charged unless a safe in-place record transfer is proven.

Added RES-XFER-01…14 to the Phase 5 design backlog as planned fixtures only. Integrated the proof into Resource Coordinator §25, Threading/Ownership §37, Interface Contracts §7.19, Architecture Traceability §32, Readiness Gate §23 and docs README.

DECISIONS_LOG remains unchanged. DEC-025/028/042/043, AC-AUD-028 and the multiple-open-document owner gate are preserved. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124; no gate is closed. No numeric capacity, transfer ABI, synchronization primitive, executor, persistence/crash-recovery behavior or owner policy is selected.

No source code, DSP, Plugin Shell, UI, AU/VST3 host work, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or merge was performed.

## Per-domain ownership-transfer and persistent-resource lifecycle — 2026-11-29

Added [PHASE3_PER_DOMAIN_OWNERSHIP_TRANSFER_AND_PERSISTENT_RESOURCE_LIFECYCLE_MATRIX.md](PHASE3_PER_DOMAIN_OWNERSHIP_TRANSFER_AND_PERSISTENT_RESOURCE_LIFECYCLE_MATRIX.md) to apply the existing TransferID/ledger proof to Standalone sample load/replacement, recording, Freeze, Save/Restore/migration, render/device, MIDI producer queues, persistent assets and shutdown.

- Each domain now identifies source owner, destination owner, serialized commit boundary and independent release evidence. The source remains authoritative until commit; OutcomeUnknown uses the same TransferID.
- Physical bytes are charged once per allocation identity; coexisting metadata, reader leases, callback anchors, producer queues, worker/completion, retirement, disposal and quarantine records remain separate capacity classes.
- Added RES-DOMOWN-01…16 to the Phase 5 design backlog as planned fixtures only and cross-linked the matrix to domain lifecycle, Resource Coordinator, Threading/Ownership, Interface Contracts, Traceability, Readiness Gate and Closure Dossier.
- Removed one duplicated trailing MIDI §17 subsection during read-back; the remaining §17 content is unchanged and the new ownership section is §18.
- DECISIONS_LOG remains byte-identical. DEC-025/028/039/040/042/043, AC-AUD-028 and multiple-open-document policy remain unchanged. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124; no gate is closed.
- Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17, all numeric maxima, process-exit behavior and the exact Standalone-versus-DAW DEC-025 wording boundary remain open. AU/VST3 host work remains deferred under DEC-043.

No source code, DSP, Plugin Shell, UI, AU/VST3 host research/implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or PR merge was performed.

## Cross-domain wait-for ordering and deadlock analysis — 2026-11-29

Added [PHASE3_CROSS_DOMAIN_WAIT_FOR_ORDERING_AND_DEADLOCK_ANALYSIS.md](PHASE3_CROSS_DOMAIN_WAIT_FOR_ORDERING_AND_DEADLOCK_ANALYSIS.md) after reviewing the current Resource Coordinator, concurrency envelope, worker-boundary, callback, shutdown and per-domain ownership-transfer contracts.

- Separated prerequisite, synchronous wait-for, ownership/retention and completion-delivery edges; a prerequisite cycle is not automatically a deadlock, and bounded-pool capacity deadlock is reviewed separately from lock cycles.
- Defined a phase order that prevents holding coordinator serialization across worker/callback/reader/platform/file/disposal waits, prevents parent workers from blocking slots needed by child work, and keeps callback producer return independent from audio-consumer drain.
- Added explicit ordering/failure analysis for Save/recording, Freeze/recording, shared readers, sample replacement, device reconfiguration, MIDI reconnect, Restore, four-participant Global Freeze, shutdown, persistent-owner transfer and partial quarantine.
- Added RES-WFG-01…16 to the Phase 5 design backlog as planned fixtures only. AC-AUD-028 and multiple-open-document policy remain owner-gated.
- DECISIONS_LOG remains unchanged. DEC-025/042/043 are preserved; documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124. No gate is closed.

No source code, DSP, Plugin Shell, UI, AU/VST3 host work, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or PR merge was performed.

## Bounded completion channels, status propagation and starvation analysis — 2026-11-29

Added [PHASE3_BOUNDED_COMPLETION_CHANNELS_STATUS_PROPAGATION_AND_STARVATION_ANALYSIS.md](PHASE3_BOUNDED_COMPLETION_CHANNELS_STATUS_PROPAGATION_AND_STARVATION_ANALYSIS.md) after reviewing the current PR's bounded permit/completion-record proof, replay/worker termination contract, worker-boundary inventory, callback-quiescence evidence, Resource Coordinator, Threading/Ownership, shutdown and cross-domain wait-for analysis.

The new contract separates immutable terminal outcomes, exact writer-fence evidence, revisioned domain status snapshots, coordinator reconciliation receipts, lifecycle aggregate status and lossy diagnostics. Every accepted attempt must have its terminal/replay/writer, status/lifecycle, reconciliation and failure-retention destinations reserved before dispatch. Terminal outcomes cannot be coalesced; only a newer status snapshot for the same immutable generation may replace an older snapshot. Result consumption and writer fencing are independent and may arrive in either order; storage remains charged until both required predicates are satisfied.

It also separates bounded-capacity safety from service fairness/liveness. Status traffic cannot consume terminal/reconciliation capacity; a domain's finite accepted result must not be starved by another domain's continuous updates; close-scope control work has reserved capacity without erasing accepted obligations. The concrete scheduler/fairness policy and numeric maxima remain open.

Added RES-COMP-01…16 to the Phase 5 design backlog and cross-linked the contract into Resource Coordinator §28, Threading/Ownership §40, Interface Contracts §7.22, Architecture Traceability §35, Readiness Gate §26 and docs README. All fixtures are planned only.

DECISIONS_LOG was not modified; DEC-025/028/039/040/042/043 and AC-AUD-028 remain unchanged. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124. No readiness gate is closed.

No source code, DSP, Plugin Shell, UI, AU/VST3 host work, benchmark, hardware test, process-memory measurement, Phase 5 execution or PR merge was performed.

## Feasible-state capacity enumeration and global reservation vector — 2026-11-30

Added [PHASE3_FEASIBLE_STATE_CAPACITY_ENUMERATION_AND_GLOBAL_RESERVATION_VECTOR_PROOF.md](PHASE3_FEASIBLE_STATE_CAPACITY_ENUMERATION_AND_GLOBAL_RESERVATION_VECTOR_PROOF.md) after reconciling the Standalone concurrency envelope, capacity evidence matrix, Resource Coordinator, bounded permit/completion model, shared-pool coexistence proof, callback/producer boundaries and shutdown pre-seal contract.

- Defined the feasible state set as required workflows plus policy-admitted states and combinations not yet excluded by an approved, pre-boundary enforced rule. This avoids both unjustified summation of mutually exclusive isolated maxima and the unsafe use of the largest isolated class maximum.
- Defined a global vector preserving distinct ResourceID bytes/reserved extents, pinned/writable pages, reader leases, producer/callback/queue, render-pool, worker/attempt/replay/completion, retirement/disposal and lifecycle/quarantine dimensions.
- Reconciled derived aggregates (S_max/P_max/J_max/L_max/R_max/CompletionMax) and logical completion classes so they are not charged again as independent pools. Composite/in-place sharing is applied only after the existing lifetime/slot proof.
- Added RES-GVEC-01…18 to the Phase 5 design backlog and linked the proof through Resource Coordinator, Interface Contracts, Threading/Ownership, Memory Admission, concurrency envelope, capacity matrix, readiness gate, architecture traceability and README.
- Q-T16 opaque decoder workspace remains unknown, all numeric maxima remain OPEN, AC-AUD-028 and multiple-open-document policy remain owner-gated, documentary readiness remains 7/66 and R1 traceability remains 124/124. No SG criterion is closed.

DECISIONS_LOG was not modified. No product policy, numeric capacity, framework/API, allocator, queue, synchronization primitive, executor, scheduler or retry/timeout was selected. No code, DSP, Plugin Shell, UI, AU/VST3 host work, benchmark, hardware test, process-memory measurement, Phase 5 execution or PR merge was performed.


## Capacity dimension ownership and source closure — 2026-11-30

Added [PHASE3_CAPACITY_DIMENSION_OWNERSHIP_AND_SOURCE_CLOSURE_REGISTER.md](PHASE3_CAPACITY_DIMENSION_OWNERSHIP_AND_SOURCE_CLOSURE_REGISTER.md) after reviewing the current Capacity Evidence Matrix, Resource Coordinator, Standalone domain audits, callback reclamation/seal contracts, worker inventory and feasible-state proof.

- Assigned one primary domain contract owner per capacity dimension while retaining the Resource Coordinator as the sole global reservation and exact-once ledger authority.
- Separated domain semantics, shared admission, evidence authority and pre-boundary enforcement so no subsystem can create an independent spendable budget or claim a platform/measurement guarantee it cannot prove.
- Classified evidence as P/A/C/M/O and required exact source commit SHA, API/configuration, unit/lifetime, ledger identity, saturation behavior, release proof and validation record for every future finite maximum.
- Covered root/child transactions, sample/decoder materialization, restore/migration, recording/Freeze, device/render, MIDI producer streams, voice/grain pools, permit/replay/completion/retirement, global feasible-state vector, callback anchor/payload, status/quarantine and persistent disposal.
- Added RES-CAPOWN-01…12 to the Phase 5 design backlog as planned register-completeness fixtures only; no fixture was executed and no numeric capacity was invented.
- DECISIONS_LOG remains byte-identical (blob SHA `967a29083b3760f34bb5e46d15dcb659d4c2194e`). DEC-025/028/039/040/042/043, AC-AUD-028 and multiple-open-document policy remain unchanged/open. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124; no SG criterion is closed.

No source code, DSP, Plugin Shell, AU/VST3 host work, benchmark, hardware test, process-memory measurement, Phase 5 execution or PR merge was performed.


## Pre-boundary enforcement contract audit — 2026-11-30

Added [PHASE3_PRE_BOUNDARY_ENFORCEMENT_CONTRACT_AUDIT.md](PHASE3_PRE_BOUNDARY_ENFORCEMENT_CONTRACT_AUDIT.md) to make the first side-effect boundary explicit across the existing capacity and ownership model.

The audit defines the ordered chain from root/child classification and checked preflight through atomic global reservation, domain-local slot/lease/queue/completion claims, permit-backed materialization, generation-checked publication/activation and independent reconciliation/release. It maps 14 boundaries: document root, sample/decode, restore, Save/Export readers, recording, Freeze, structural replacement, worker dispatch, device callbacks, MIDI producers, render pools, retirement/disposal, callback context and shutdown seal.

Added PRE-BND-01…14 and RES-PRE-01…14 as documentary identifiers and planned fixtures. Cross-links were added to the Capacity Evidence Matrix, ownership register, Resource Coordinator, IF contracts, Threading/Ownership, Memory Admission, Traceability, Phase 5 backlog and Readiness Gate.

No method/API signature, finite maximum, executor, allocator, synchronization primitive or product policy was selected. Q-T16 opaque decoder workspace, Q-T07 measurement, Q-T15 persistence, Q-T17 callback/API evidence, Q-T01/Q-T03, AC-AUD-028 and multiple-open-document policy remain open. DECISIONS_LOG is unchanged; readiness remains 7/66 and R1 traceability 124/124. No gate is closed.

## Cross-domain reservation identity propagation audit — 2026-11-30

Added [PHASE3_CROSS_DOMAIN_RESERVATION_IDENTITY_PROPAGATION_AUDIT.md](PHASE3_CROSS_DOMAIN_RESERVATION_IDENTITY_PROPAGATION_AUDIT.md) after reading the current pre-boundary, Resource Coordinator, permit, replay, worker, ownership-transfer, interface, threading, traceability and test-backlog contracts on the Phase 3 PR head.

- Mapped the identity lineage across all 14 PRE-BND boundaries, from root/child operation and reservation through permit, attempt, completion destination/writer, allocation, lease, producer/queue, callback/anchor, retirement/disposal, transfer and shutdown manifest.
- Identified and documented two cross-document terminology seams: the Resource Coordinator's operation/request handle versus the canonical replay tuple, and the transfer proof's CompletionID + WriterGeneration wording versus the worker proof's separate completion destination and writer capability.
- Corrected the transfer proof to distinguish CompletionDestinationID + DestinationGeneration from AttemptID + WriterGeneration; the logical identity crosswalk remains a proposal, not a public ABI.
- Added RES-IDP-01…18 as planned fixtures and linked the audit into Resource Coordinator, IF contracts, Threading/Ownership, capacity ownership, Architecture Traceability, Phase 5 backlog and Readiness Gate.
- DECISIONS_LOG remains byte-identical; DEC-025/028/039/040/042/043 are preserved. AC-AUD-028 and multiple-open-document policy remain owner-gated. Readiness remains 7/66 and R1 traceability remains 124/124; no gate is closed.

No numeric capacity, RequestID/OperationIdentity ABI, executor, callback fence, platform API or owner policy was selected. No code, DSP, Plugin Shell, AU/VST3 host work, benchmark, hardware test, process-memory measurement or Phase 5 execution was performed.

## Cross-domain transaction dependency graph and failure-cut analysis — 2026-11-30

Added [PHASE3_CROSS_DOMAIN_TRANSACTION_DEPENDENCY_GRAPH_AND_FAILURE_CUT_ANALYSIS.md](PHASE3_CROSS_DOMAIN_TRANSACTION_DEPENDENCY_GRAPH_AND_FAILURE_CUT_ANALYSIS.md) to compose the existing cross-namespace transaction proof with the separate wait-for/deadlock analysis.

- Kept prerequisite DAG, commit-authority, ownership/retention, completion-delivery and recovery edges distinct from synchronous wait-for edges.
- Defined FC-0…FC-6 cuts for admission, prepare, commit validation, partial activation, OutcomeUnknown, fence/reclamation and shutdown seal.
- Mapped operation-specific dependency graphs and cuts for Restore, Save/autosave/recovery/collect, device/render, MIDI reconnect, recording finalization, Global Freeze, shutdown and persistent ownership transfer.
- Defined dependent-closure blocking, independent-progress conditions, exact retained obligations and same-identity recovery. Compensation remains a separately admitted operation; otherwise the affected closure remains quarantined.
- Added RES-CUT-01…18 as planned fixtures and linked the analysis into Resource Coordinator, Interface Contracts, Threading/Ownership, Traceability, Phase 5 backlog, Readiness Gate and docs README.
- DECISIONS_LOG remains byte-identical (blob SHA `967a29083b3760f34bb5e46d15dcb659d4c2194e`). DEC-025/028/039/040/042/043 are preserved; AC-AUD-028 and multiple-open-document policy remain owner-gated. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124.

No transaction manager, DAG executor, compensation algorithm, lock order, scheduler, numeric capacity, timeout, API/ABI or liveness guarantee was selected. No code, DSP, Plugin Shell, AU/VST3 host work, benchmark, hardware test, process-memory measurement, Phase 5 execution or PR merge was performed.

 
## Failure-cut evidence provenance and recovery-capacity closure — 2026-11-30

Added [PHASE3_FAILURE_CUT_EVIDENCE_PROVENANCE_AND_RECOVERY_CAPACITY_MATRIX.md](PHASE3_FAILURE_CUT_EVIDENCE_PROVENANCE_AND_RECOVERY_CAPACITY_MATRIX.md) to close the documentary crosswalk between FC-0…FC-6 and the existing Standalone capacity/evidence contracts.

- Defined a provenance tuple for each admitted transaction: source class/reference/revision, unit/lifetime, enforcement boundary, ReservationID/Generation, expected LedgerRevision/domain revision, terminal destination and declared post-cut disposition.
- Added a cut-indexed recovery view over existing pools, using identity-deduplicated physical bytes and independent non-byte capacities; it is not a second ledger or additive emergency pool.
- Mapped FC-0…FC-6 to retained obligations, evidence sources, fail-closed behavior and exact recovery/release predicates.
- Added operation-level recovery-capacity mapping for Restore, Save, device/render, MIDI, recording/Freeze, shutdown and persistent transfer.
- Added RES-FCE-01…16 as planned fixtures and cross-linked the Capacity Matrix, Resource Coordinator, Memory Admission, Threading/Ownership, Traceability, Phase 5 backlog, Readiness Gate and README.
- DECISIONS_LOG remains unchanged. DEC-004/026 product-format approval and DEC-043 Standalone-first execution are preserved; AC-AUD-028 and multiple-open-document policy remain owner-gated. Documentary readiness remains 7/66 and R1 traceability remains 124/124.

No numeric capacity, API/ABI, executor, recovery algorithm, callback guarantee or liveness bound was selected. No code, DSP, Plugin Shell, AU/VST3 host work, benchmark, hardware test, process-memory measurement or Phase 5 execution was performed.

## Per-operation failure-cut reachability and incremental recovery-vector audit — 2026-11-30

Added [PHASE3_PER_OPERATION_FAILURE_CUT_REACHABILITY_AND_INCREMENTAL_RECOVERY_VECTOR_AUDIT.md](PHASE3_PER_OPERATION_FAILURE_CUT_REACHABILITY_AND_INCREMENTAL_RECOVERY_VECTOR_AUDIT.md) to refine the FC-0…FC-6 analysis from a cut-level crosswalk into an operation-indexed reachability and incremental-capacity proof.

- Classified eight Standalone operation families across seven failure cuts, distinguishing reachable, conditional and not-a-distinct-state cases without claiming general impossibility.
- Derived identity-aware incremental vectors for Restore, Save, device/render, MIDI, recording, Global Freeze, shutdown and persistent ownership transfer. Shared ResourceID bytes are counted once; independent leases, attempts, terminal destinations, callback/producer anchors, queues, retirement and disposal records remain distinct.
- Preserved the existing transaction classes: Restore Class A, Save Class D, device/MIDI/recording Class C, Global Freeze Class B, accepted-set shutdown and durable persistent handoff.
- Kept Save FC-3 conditional on Q-T15; Global Freeze mixed preparation owner-gated by AC-AUD-028; callback/producer fences under Q-T17; decoder-private workspace under Q-T16; finite capacity under Q-T07.
- Added RES-OPFC-01…18 as planned fixtures and cross-linked Resource Coordinator, Threading/Ownership, Interface Contracts, device/audio/MIDI/state-I/O lifecycle, Traceability, Readiness Gate, Phase 5 backlog and README.
- DECISIONS_LOG remains unchanged (blob SHA 967a29083b3760f34bb5e46d15dcb659d4c2194e). DEC-025/028/039/040/042/043 are preserved. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124.

No numeric capacity, owner policy, API/ABI, executor, recovery algorithm, benchmark, hardware test, Phase 5 execution, source code, DSP, Plugin Shell, AU/VST3 host work or PR merge was performed.


## Feasible-state × failure-cut cross-product coverage — 2026-11-30

Added [PHASE3_FEASIBLE_STATE_FAILURE_CUT_CROSS_PRODUCT_COVERAGE_AUDIT.md](PHASE3_FEASIBLE_STATE_FAILURE_CUT_CROSS_PRODUCT_COVERAGE_AUDIT.md).

- Classified all 14 existing feasible states against FC-0…FC-6 (98 documentary state/cut cells) without changing state definitions or operation transaction classes.
- Identified cross-domain overlaps where operation-local audits were insufficient by themselves: Recording+Freeze+Save; sample replacement+device/render; device callback+MIDI producer; Restore+Save; Global Freeze+recording+Save; shutdown+active callbacks/readers; quarantine+persistent disposal.
- Preserved identity-unioned physical bytes and separate lease, page, writer, callback, producer, queue, worker, completion, retirement, disposal and manifest dimensions. No recovery pool or numeric maximum was added.
- Added RES-FSC-01…18 as planned cross-product fixtures and linked the audit into the feasible-state proof, operation/failure-cut audits, Resource Coordinator, Threading/Ownership, Memory Admission, Interface Contracts, Traceability, Readiness Gate, Phase 5 backlog and README.
- DECISIONS_LOG remains unchanged. DEC-025/028/039/040/042/043 and the 7/66 documentary readiness / 124/124 R1 acceptance-link baseline are preserved. AC-AUD-028 and other owner/platform gates remain open.

No source code, DSP, Plugin Shell, UI, AU/VST3 host implementation/research, benchmark, hardware test, process-memory measurement, Phase 5 execution or PR merge was performed.


## State/cut cell-to-oracle traceability — 2026-11-30

Added [PHASE3_STATE_CUT_CELL_TO_ORACLE_TRACEABILITY_AND_RESIDUAL_COVERAGE_AUDIT.md](PHASE3_STATE_CUT_CELL_TO_ORACLE_TRACEABILITY_AND_RESIDUAL_COVERAGE_AUDIT.md) to close the cell-level mapping gap left by the 14-state × FC-0…FC-6 cross-product.

- Assigned stable RES-CELL-xx/FC-y keys to all 96 R/C cells; retained the two explicit N/A cells under Restore Class A and shutdown partial-drain semantics.
- Added 14 parameterized fixture families, RES-CELL-00…13, with 96 planned subcases and state-specific invariants composed with the cut-level oracle.
- Preserved RES-FSC-01…18 as separate composite cross-state fixtures; they are not counted as single-cell tests.
- Cross-linked the audit into Phase 5 Test Design Backlog §31, Architecture Traceability §49, Readiness Gate §38, the cross-product audit and README.
- DECISIONS_LOG remains byte-identical (blob SHA 967a29083b3760f34bb5e46d15dcb659d4c2194e). Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124. No gate is closed.
- No owner policy, API/ABI, executor, numeric capacity, recovery algorithm, benchmark, hardware test, Phase 5 execution, source code, DSP, Plugin Shell or AU/VST3 host work was selected or performed.

## Conditional state/cut prerequisite and evidence-gate audit — 2026-11-30

Added [PHASE3_CONDITIONAL_CELL_PREREQUISITE_AND_EVIDENCE_GATE_MATRIX.md](PHASE3_CONDITIONAL_CELL_PREREQUISITE_AND_EVIDENCE_GATE_MATRIX.md).

- Expanded all 39 conditional cells in the 14-state × FC-0…FC-6 register into explicit scenario prerequisites, gate unions and policy-neutral deterministic model assertions.
- Separated scenario injection from Q-T07 finite capacity, Q-T15 durability, Q-T16 decoder, Q-T01/Q-T03/Q-T17 platform evidence and AC-AUD-028 owner policy.
- Specified that an absent prerequisite is Not Applicable, never Passed; model eligibility does not prove real OS callback behavior, durable commit, finite capacity or liveness.
- Kept FS-09 × FC-3/FC-4/FC-6 owner-gated; preserved Restore/Shutdown N/A cells, 96 RES-CELL subcases and RES-FSC-01…18.
- DECISIONS_LOG remains byte-identical (blob SHA 967a29083b3760f34bb5e46d15dcb659d4c2194e); DEC-025/042/043 and DEC-004/026 are preserved. Readiness remains 7/66 and R1 traceability 124/124.
- No gate is closed; no API, capacity, executor, product policy or host work is selected.


## Conditional-cell descriptor catalog — 2026-11-30

Added [PHASE3_CONDITIONAL_CELL_DESCRIPTOR_CATALOG_AND_CLAIM_GATE_MAPPING.md](PHASE3_CONDITIONAL_CELL_DESCRIPTOR_CATALOG_AND_CLAIM_GATE_MAPPING.md), with one logical descriptor row for each of the 39 existing conditional state/cut cells.

- The catalog reuses all `RES-CELL-xx/FC-y` keys and adds no fixture, acceptance or readiness IDs.
- Each row binds the exact prerequisite, gate condition, deterministic model oracle and claim families; shared state/cut identity envelopes complete the descriptor.
- Gate claims remain independent; owner/platform/durability/capacity/decoder/liveness evidence cannot be inferred from a model result.
- This is documentation/test-design only. No test, code, benchmark, hardware run, Phase 5 execution or readiness closure was performed.
- DECISIONS_LOG remains unchanged; readiness is 7/66 and R1 traceability is 124/124.


## Feasible-state global vector and capacity-dimension reconciliation — 2026-11-30

A cross-document review of the [Feasible-State Capacity Enumeration and Global Reservation Vector Proof](PHASE3_FEASIBLE_STATE_CAPACITY_ENUMERATION_AND_GLOBAL_RESERVATION_VECTOR_PROOF.md) found two terminology/accounting gaps and corrected the dependent contracts:

- `B_opaque` decoder/library-private workspace is now an explicit separate byte component alongside coordinator-accounted `B_known`; `B_total = B_known + B_opaque` remains unknown under Q-T16, so no total process-memory bound is claimed.
- `J_d/J_max` now mean preparation-job records only. `X_d` means executing attempts and `Cw_d` means retained worker-completion destinations; the three are separately accounted wherever their lifetimes coexist.
- Updated the global vector, bounded retirement, concurrency envelope, capacity evidence, capacity ownership, Memory Admission, Phase 5 oracle and Architecture Traceability. Existing RES-GVEC-16 was sharpened; no new fixture or acceptance ID was added.
- DECISIONS_LOG is unchanged; DEC-025/042/043 remain authoritative. Documentary readiness remains 7/66 and R1 traceability remains 124/124. No gate is closed.

No numeric capacity, decoder, executor, API, synchronization primitive or owner policy was selected. No test, benchmark, hardware/process-memory measurement, code, DSP, Plugin Shell, AU/VST3 host work or Phase 5 execution was performed.
