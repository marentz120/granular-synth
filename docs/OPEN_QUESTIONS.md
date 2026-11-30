# Open Questions

**Version:** 1.5 (DEC-043 source-authority and active-scope reconciliation, 2026-11-30). Product decisions delegated by the owner to ChatGPT as product manager are recorded as Approved in DECISIONS_LOG.md; technical, legal and evidence questions remain open until their relevant gate.

**Change summary (v0.5 → v0.6):** Q-P02, Q-P07, Q-P08, Q-P11, Q-P15, Q-P16, Q-M01, Q-M05, Q-M06, Q-M11 and Q-M12 were resolved or tiered under the owner's explicit product-management delegation and recorded in DEC-022…DEC-037. Q-P18 is answered by DEC-018; MIDI and audio product behaviors were further settled by DEC-038…DEC-040; DEC-041 approves all 168 release-tier assignments. Six domain specifications, R1 Release Scope Matrix and R1 Acceptance Criteria are included. Architecture, numeric feasibility, remaining evidence and legal questions stay open for their proper gates.
**Change summary (v0.6 → v0.7):** Added Q-T15 state I/O scheduling, capture-watermark, retention-lease, callback-context, cancellation and aggregate peak-admission evidence gates. No product decision or requirement tier changed.
**Change summary (v0.7 → v0.8):** Added cross-host state-callback thread, AU failure-signalling, VST3 offline-context and coherent multi-source snapshot-freshness evidence gates. No product decision or requirement tier changed.
**Change summary (v0.8 → v0.9):** Split AUv3 nullable dictionary semantics from AUv2 OSStatus semantics; documented the ClassInfoFromDocument restore fallback separately from save failure. No product decision or requirement tier changed.
**Change summary (v0.9 → v1.0):** Added a reproducible Logic/Live/REAPER AU save/restore failure evidence protocol with document-payload oracles, nil/OSStatus separation, restore-fallback validation and host-workflow records. No host prototype, product decision or requirement tier changed.
**Change summary (v1.0 → v1.1):** Added a VST3 component/controller and IBStream failure-propagation protocol, short-transfer/zero-progress fixtures, controller-generation synchronization evidence and host outcome separation. No host prototype, product decision or requirement tier changed.
**Change summary (v1.1 → v1.2):** Added optional IComponentHandler2 dirty-state notification evidence, UI-thread/Connected constraints, generation coalescing, save-race handling and host compatibility fixtures. Removed an accidentally duplicated VST3 evidence section; no product decision or requirement tier changed.
**Change summary (v1.3 → v1.4):** Q-T08 worker activation and Q-T10/Q-T11 Spectral decisions are explicitly deferred outside R1. Q-T15 now uses the Standalone single-file project-container recommendation; JSON is only a candidate manifest encoding, and AU/VST3 transport remains deferred under DEC-043.\n**Change summary (v1.4 → v1.5):** Reconciled the Phase 3 remaining-gates summary with DEC-043: Standalone-only gates remain active; AU/VST3 host research, host persistence, certification and format-specific component/bus work are deferred. No product decision or requirement tier changed.
**Owners of answers:** **Owner** = product owner (human, final authority) · **CGPT** = ChatGPT (technical decision authority) · **Research** = Claude (investigation task)

Status values: `OPEN` · `PROPOSED` (recommendation given, awaiting approval) · `RESOLVED-EVIDENCE` (settled by documentary evidence, no owner decision needed) · `ANSWERED` (move to DECISIONS_LOG.md).

## v0.1 checklist → v0.2 tracking

Every item from the v0.1 list is kept and mapped:

| v0.1 item | v0.2 ID | State |
|---|---|---|
| Owner: Relationship to GR-MEGA (parity / inspired-by / baseline + differentiation) | Q-P15 | **ANSWERED — DEC-027** |
| Owner: Confirm formats | Q-P02 | **ANSWERED — DEC-026** |
| Owner: Layer model (4 fixed, more, configurable) | Q-P04 | **ANSWERED — DEC-017** |
| Owner: First-release engines | Q-P20 | **ANSWERED — DEC-018** |
| Owner: Approve framework after comparison | Q-T01 (comparison in DSP_ARCHITECTURE.md §2) | OPEN |
| Owner: Minimum macOS / Apple Silicon–Intel | Q-T03 | OPEN |
| Owner: Main use case (studio / live / both) | Q-P19 | **ANSWERED** — both (DEC-015) |
| Research: Inspect manual 1.8.d with page/section refs | — | **Done** (GR_MEGA_FEATURE_MAP.md) |
| Research: Manual vs firmware version differences | Q-I15 | **Partly done** — release notes 1.8.0–1.8.4 reviewed (feature map §16); roadmap 1.9–1.12 not reviewed |
| Research: Verify numeric limits against manual | Q-M01…M19 | **Done**; 15 manual conflicts logged |
| Research: Map performance, MIDI and automation workflows | — | **Done** (feature map §11) |
| Research: Legal and product-differentiation boundaries | §F | OPEN — legal advice recommended |
| Technical: Sample rates, buffer sizes, latency | Q-T17, Q-T10 | OPEN — proposal given |
| Technical: CPU/memory budgets and baseline hardware | Q-P10, Q-T07 | OPEN |
| Technical: Sample formats, max asset size, streaming | Q-T05, Q-P16, GS-SMG-001 | OPEN — proposal given |
| Technical: Preset/project portability; embedded vs linked samples | Q-P07, Q-P08 | OPEN — proposal given |
| Technical: Host compatibility, signing/distribution | Q-P09, Q-P03 | OPEN |

---

## 0. Product-scope decisions resolved for R1

The owner explicitly delegated remaining open product decisions to ChatGPT as product manager on 2026-11-27, with the constraint that no decision may contradict an already-approved owner decision. The following product questions are now answered and recorded in DECISIONS_LOG.md:

| ID | Resolution | Decision |
|---|---|---|
| Q-P04 | **ANSWERED** | Exactly four independent layers in R1, each selectable as Granular or Sampler (DEC-017/018). |
| Q-P05 | **ANSWERED** | Full central performance-oriented step sequencer in R1 (DEC-019), not L2. |
| Q-P06 | **ANSWERED** | Live input to each layer in Standalone and plug-in contexts; format-specific AU/VST3 implementation remains Phase 3 work (DEC-020). |
| Q-P12 | **ANSWERED** | Generic class-compliant MIDI controller support, MIDI Learn + manual CC/channel/Note mapping; no named-controller template or MIDI feedback in R1 (DEC-021). |
| Q-P20 | **ANSWERED** | Granular + Sampler in R1; Granular Slice deferred; Tape later (L2), Spectral later (L3) (DEC-018). |

These answers establish the product baseline; they do **not** close Phase 2, approve a framework, set measured performance budgets, or authorize implementation.

### Remaining gates

- **Phase 2:** complete the domain specifications, R1 requirement/tier matrix, traceability and product-level acceptance criteria. Q-P07, Q-P08 and Q-P11 are now answered; technical format/host decisions remain Phase 3.
- **Phase 3 active execution (DEC-043):** macOS Standalone only. Resolve the active Standalone technical/evidence gates Q-T01…Q-T07, Q-T09, Q-T12…Q-T17 as scoped in the Standalone Closure Dossier; Q-T08 worker activation and Q-T10/Q-T11 Spectral work are deferred. Q-P10 reference-machine approval remains a Standalone measurement prerequisite. AU/VST3 component/bus decisions, host persistence, host certification and format-specific live-input implementation (Q-P06/Q-P09) are deferred until the owner approves the Standalone readiness gate; DEC-004/026 product-format scope remains approved. Freeze semantics are resolved by DEC-042; AC-AUD-028 mixed-result preparation remains an owner decision.
- **Evidence/research:** Q-P13 (physical GR-MEGA access), Q-I15 (firmware roadmap 1.9–1.12), remaining manual ambiguities and undocumented behaviors.
- **Legal/release:** Q-L01…Q-L07, product naming and distribution questions before release.

## A. Product decisions (Owner)

| ID | Question | Context / options | Recommendation | Blocks | Status |
|---|---|---|---|---|---|
| Q-P01 | Final product name and visual identity. Is "GRANULAR SYNTH" a working title? | Must avoid confusion with Tasty Chips trademarks/trade dress (see Q-L03) | Keep as working title; brand decision before Phase 8 | Phase 8 | OPEN |
| Q-P02 | Plugin formats | AU + VST3 (stated); CLAP (cheap with modern frameworks); AAX (Pro Tools; extra SDK, signing, cost); AUv3 (sandbox, iPad path) | AU + VST3 in R1; CLAP optional, not R1 | Phase 3 | **ANSWERED — DEC-026** (component/bus implementation Phase 3) |
| Q-P03 | Commercial product or personal/internal tool? Distribution channel? Copy protection? | Affects licence tier (JUCE), notarization, installer, licensing system | Decide before Phase 6 | Phase 6 | OPEN |
| Q-P04 | Layer model and R1 layer count | 4 fixed layers · more layers · configurable count | Exactly four independent Granular layers in R1 | Phase 2–3 | **ANSWERED — DEC-017** |
| Q-P05 | Step sequencer tier | R1 vs L2; standalone live performance must not depend on a DAW | Full central performance-oriented step sequencer in R1 | Phase 2 | **ANSWERED — DEC-019** |
| Q-P06 | Live-input granulation in plugins | Live input per layer is a core product workflow; AU/VST3 component and bus implementation is host-specific | Yes: live input per layer in Standalone and plug-in contexts; exact AU/VST3 implementation is Phase 3 | Phase 3 | **ANSWERED — DEC-020** |
| Q-P07 | Library model | (a) Benchmark-style fixed slots: 50 projects × 128 presets × 128 multis; (b) desktop file library with browser, tags, favourites, plus an optional performance-bank view for MIDI Program Change | Searchable desktop library with tags/favourites; performance banks index library items and are not a fixed storage cap | Phase 2/4 | **ANSWERED — DEC-022** |
| Q-P08 | Recorded/edited samples in plugin state | (a) always embed audio in DAW project; (b) reference files + "collect" on save; (c) embed only unsaved recordings | Embed unsaved recording buffers in plugin state; reference library files and support relink/collect | Phase 3 | **ANSWERED — DEC-025** (serialization/size policy remains Phase 3) |
| Q-P09 | Host certification list | Logic Pro, Ableton Live, Bitwig, Reaper, Cubase, Studio One, MainStage? | Logic, Live, Bitwig, Reaper for R1 | Phase 7 | OPEN |
| Q-P10 | Reference machine and minimum supported Mac | Defines CPU budget and acceptance tests | Reference: Apple Silicon M1 (base) as minimum performance target; also test latest M-series | Phase 5 | OPEN |
| Q-P11 | R1 effect set | Proposal: Delay, PP Delay, Reverb, Chorus, EQ3, Saturator, Compressor | Seven-effect set approved for R1; advanced set remains L2 | Phase 2 | **ANSWERED — DEC-023** |
| Q-P12 | Dedicated hardware-controller support (a *specific* controller template/target)? | Generic controller operation is required by DEC-016/021; a named template is optional | Generic class-compliant MIDI controller, MIDI Learn + manual CC/channel/Note mapping; no named template or feedback in R1 | Phase 4 | **ANSWERED — DEC-021** |
| Q-P13 | GR-MEGA unit access for A/B | Needed only to verify residual benchmark ambiguities; product scope does not depend on parity | If physical access becomes available, use it for optional follow-up verification; not a Phase 2/R1 blocker | Post-Phase 2 research | DEFERRED — access not confirmed |
| Q-P14 | Factory content | Who produces samples/presets; licensing of samples | Decide before Phase 8 | Phase 8 | OPEN |
| Q-P15 | Fidelity policy | Where the benchmark has a *limitation* (linear interpolation in granular, window crackle, 128-grain bunching, crackling auto-slice, 8192-FFT mono), do we replicate or improve? | Improve by default; preserve artifacts only when deliberately selectable and musically useful | Phase 2 | **ANSWERED — DEC-027** |
| Q-P16 | Granular sample-length ceiling | Benchmark: 5m49s efficient limit | R1 product target: at least 6 minutes stereo per layer at 48 kHz; feasibility and memory profile validated in Phase 3/5 | Phase 2 | **ANSWERED — DEC-028** |
| Q-P17 | Document naming | Earlier chat drafts used `GR_MEGA_FEATURE_MAP.md` / `DSP_ARCHITECTURE.md`; the repository uses `GR_MEGA_FEATURE_MAP.md` / `DSP_ARCHITECTURE.md` | Repository names are canonical; drafts merged into them | Admin | RESOLVED-EVIDENCE |
| Q-P18 | Engine scope after R1 | Order Tape (L2) before Spectral (L3)? | Tape L2 before Spectral L3 | Phase 2 | **ANSWERED — DEC-018** |
| Q-P19 | Main use case: studio sound design, live performance, or both? | Drives priority of sequencer, MIDI-controller templates, standalone features, CPU headroom targets | **ANSWERED (DEC-015, 2026-11-27):** both, and the instrument must be a genuine performance tool, not merely a plugin wrapper. Raises priority of Q-P05 (sequencer reassessment, docs/LIVE_PERFORMANCE_SPECIFICATION.md) and establishes DEC-016 (controller-only operability); does not itself decide Q-P12's specific-controller question | Phase 2 | **ANSWERED** |
| Q-P20 | First-release engines | Granular-only · Granular + Sampler · broader engine set | Granular + Sampler in R1; Granular Slice deferred; Tape L2, Spectral L3 | Phase 2 | **ANSWERED — DEC-018** |
| Q-P21 | R1 Freeze behavior | Source snapshot · grain/voice hold · post-FX latch · full engine pause | Source Snapshot: immutable current source region; voices/notes/transport/modulation/FX continue; independent recording continues; thaw crossfades back; global applies to all four layers; static samples report already static; state persists under DEC-025 | Phase 3 | **ANSWERED — DEC-042** |

---

## B. Technical decisions (CGPT review → Owner approval)

| ID | Decision | Options | Recommendation | Trade-off summary | Status |
|---|---|---|---|---|---|
| Q-T01 | Language/framework | C++/JUCE 8 · C++/iPlug2 · raw SDKs · Rust/nih-plug | C++20 + JUCE 8 | Mature AU/VST3/standalone support and community vs. licence cost above revenue cap | PROPOSED |
| Q-T02 | Core independence | DSP core on JUCE types vs framework-free | Framework-free | Slightly more glue code; big gain in testability and portability | PROPOSED |
| Q-T03 | macOS minimum / architectures | 11, 12, 13+ ; Universal 2 vs arm64-only | macOS 12+, Universal 2 | Workgroup APIs need 11+; Intel support costs test time | OPEN |
| Q-T04 | Sample-rate handling | A: source rate + compensated increment · B: SRC to host rate on load · C: fixed 48 kHz engine | A | Memory/latency-friendly; needs good interpolation | PROPOSED |
| Q-T05 | Long samples | RAM only · RAM + streaming (sampler) | RAM for granular; streaming for 60-min sampler in L2 | Streaming adds a disk thread and complexity | PROPOSED |
| Q-T06 | Grain window implementation | Analytic per sample · table bank + per-grain snapshot | Table bank + snapshot | Memory for tables vs CPU for pow/cos | PROPOSED |
| Q-T07 | Global grain budget value | Fixed number vs adaptive (CPU-load feedback) | Measure on reference machine; start fixed, consider adaptive later | Adaptive is non-deterministic → harder to test | OPEN |
| Q-T08 | Multithreaded rendering | Single RT thread · RT workers joined to host audio workgroup | Single render thread for initial R1; retain a future worker seam but do not activate workers without profiling | Worker complexity and host variance; worst-case four-layer CPU profile remains the evidence gate | DEFERRED — worker activation post-R1 unless measured R1 feasibility requires reopening |
| Q-T09 | RT-safety tooling | Allocation interposer only · + RTSan (Clang) | Both in CI | Toolchain constraints | PROPOSED |
| Q-T10 | Spectral latency reporting | Always report · report only when live input is processed · never | Defer with Spectral L3; R1 Granular/Sampler add zero algorithmic latency | R1 excludes Spectral; reopen only when Spectral L3 architecture is activated | DEFERRED — L3, not an active R1/Standalone blocker |
| Q-T11 | PV analysis window & overlap | Hann 4× · Hann 8× · per-FFT-size | Defer final choice with Spectral L3; Hann 4× remains research baseline only | Spectral quality/latency/CPU comparison belongs to L3 | DEFERRED — L3, not an active R1/Standalone blocker |
| Q-T12 | Parameter ID scheme and host exposure | Expose all · curated subset | Stable semantic string IDs; expose only explicitly eligible controls after full inventory and review | Long automation lists vs. discoverability; irreversible public host IDs after first release | PROPOSED — candidate inventory v0.3 (218 descriptor candidates + 1 controller alias); grammar/eligibility/host exposure and final counts open |
| Q-T13 | Control-rate size for modulation | 8 / 16 / 32 / 64 samples | 16 (≤ 0.36 ms @ 44.1 kHz) | CPU vs modulation resolution; audio-class targets are interpolated anyway | PROPOSED |
| Q-T14 | Interpolation default for granular | Linear (benchmark) · cubic Hermite · sinc | Cubic Hermite default, selectable | ~2× cost vs benchmark | PROPOSED |
| Q-T15 | Standalone project container and migration | Single-file container with versioned header, UTF-8 manifest, binary chunks and completion footer | One self-contained R1 project file; JSON is a candidate manifest encoding only, not approved. Embed unsaved recordings and Freeze snapshots per DEC-025/042; external library assets remain references with relink/collect. Exact framing, manifest encoding, chunk codec, compression, extension, migration and user-preset scope remain open. | Self-validation and recoverability vs. payload size, compatibility and implementation complexity | PROPOSED |
| Q-T16 | Audio file decoding | AudioToolbox only · libsndfile/dr_libs | AudioToolbox primary, portable fallback | Platform lock-in vs. dependency | PROPOSED |
| Q-T17 | Supported sample rates, buffer sizes, latency (REQ-AUD-005) | 44.1–48 kHz only · 44.1–96 · 44.1–192 kHz; buffers 32–2048 · 16–4096 | 44.1–192 kHz, 16–4096 frames, variable block size; 0 added latency except spectral | Wider range = more test matrix | PROPOSED |

---

### Q-T01 / Q-T03 execution clarification under DEC-043 (2026-11-28)

The active scope is macOS Standalone only. The recommendation is now documented in `PHASE3_STANDALONE_FRAMEWORK_AND_MACOS_TARGET_DECISION_BRIEF.md`: C++20 + JUCE 8 is the leading Standalone shell candidate, with a framework-free C++ engine/domain core; native AppKit/SwiftUI + C++ remains the fallback. This is not framework approval. Q-T01 remains PROPOSED pending Q-P03/Q-L04 licence review, exact toolchain pinning and an owner-authorized minimal Standalone build/device-lifecycle spike.

For Q-T03, Universal 2 (arm64 + x86_64) remains the current R1 target requirement/candidate. macOS 12+ is provisional, not an approved deployment minimum. Pin the framework/toolchain/API combination and validate clean installations plus audio-device lifecycle on minimum Intel and Apple Silicon configurations before closing the gate. No implementation, benchmark or hardware test has been run.

Under DEC-043, AU/VST3 component, bus, host-persistence and plugin-validation research is deferred until the owner-approved Standalone readiness gate; those future-format questions do not block the active Standalone architecture decision. DEC-004/DEC-026 remain unchanged.

### Q-T04 / Q-T07 / Q-T16 / Q-T17 Standalone technical refinement (2026-11-28)

The DEC-043-aligned technical contract and acceptance design are documented in `PHASE3_STANDALONE_AUDIO_RATE_DECODE_AND_RESOURCE_ADMISSION_AUDIT.md`.

| ID | Standalone recommendation | Status / closure evidence |
|---|---|---|
| Q-T04 | Preserve immutable samples at native source rate; compensate playback increment by sourceRate / actual renderRate × pitch/scan ratio. Keep optional SRC off the callback and use it only where a defined import/export or quality path requires it. | Remains PROPOSED until Granular and Sampler rate/aliasing/loop/reverse/device-change tests pass. |
| Q-T07 | Fixed preallocated global grain pool; deterministic per-layer admission with a guaranteed-floor/shared-capacity model evaluated before selection. No adaptive CPU-feedback scheduling in initial R1. | OPEN. Numeric slot count, per-layer floor, max voices, valid combined rate/size demand and reject/steal policy require authorized M1 stress/CPU/RAM evidence. |
| Q-T16 | AudioToolbox random-access file services / Extended Audio File Services as primary macOS WAV/AIFF/FLAC decoder. Add a portable fallback only if required fixtures fail on the approved macOS/CPU matrix. | Remains PROPOSED until required bit-depth/container/malformed-file fixtures pass on minimum macOS and Intel + Apple Silicon. A FLAC type identifier is not itself a compatibility guarantee. |
| Q-T17 | Retain 44.1/48/88.2/96/176.4/192 kHz and 16–4096-frame capacities as validation targets; use actual device-negotiated rate, channel layout and prepared maximum. | Remains PROPOSED until Standalone device capability/reconfiguration tests pass. Do not promise every physical device supports every combination. Distinguish zero algorithmic latency from physical device I/O latency. |

The audit calculates the raw six-minute stereo 48 kHz float32 payload at 138.24 MB decimal (about 131.84 MiB) per layer, or 552.96 MB decimal (about 527.34 MiB) for four independent sources. This is exact payload arithmetic, not a process-memory budget. Four additional full-length copies would raise only those source/snapshot payloads to about 1.03 GiB, excluding all other runtime memory.

The same audit reconciles the R1 maximum granular demand range: 1,000 grains/s × 5,000 ms implies up to 5,000 overlapping grains per voice before polyphony and four-layer concurrency. Because the maximum active voice count and valid combined parameter policy are not yet fixed, no global grain-slot count is inferred.

All new Standalone fixture IDs are planning identifiers, not executed tests or formal AC pass results. AU/VST3 host-specific validation remains deferred under DEC-043; DEC-004/DEC-026 remain unchanged.

### Q-T12 Standalone parameter-domain refinement (2026-11-28)

The active Standalone parameter registry and state contract is documented in `PHASE3_STANDALONE_PARAMETER_REGISTRY_AND_STATE_CONTRACT_AUDIT.md`.

- Recommend one immutable canonical string-ID registry for UI, DSP, modulation, MIDI Learn/manual mapping, presets/projects, undo/redo and tests.
- Keep runtime values separate from immutable descriptors; audio/render owns live parameter state and receives bounded typed commands. Resolve strings to compact immutable registry keys off the audio thread.
- Structural actions are commands, not continuous parameters.
- Numeric AU/VST3 host IDs, host parameter trees and host automation gestures are deferred under DEC-043. Existing numeric ranges in `PARAMETER_ID_SPECIFICATION.md` remain future-format proposals, not Standalone commitments.
- Q-T12 remains PROPOSED. A candidate inventory now exists, but the final grammar, alias resolution, descriptor semantics, migration policy and owner review remain open. The 15 PAR fixtures are design only; no registry implementation or tests have been performed.

### Q-T12 inventory completeness refinement (2026-11-28)

The working source reconciliation is maintained in `PHASE3_R1_PARAMETER_FAMILY_INVENTORY_AND_QT12_COMPLETENESS_AUDIT.md`; the candidate inventory is `PHASE3_R1_PARAMETER_DESCRIPTOR_MANIFEST_CANDIDATE.md` (218 descriptor candidates plus one controller alias). Sampler/cross-engine alias decisions are tracked in `PHASE3_QT12_SAMPLER_AND_CROSS_ENGINE_ALIAS_RECONCILIATION.md`, with Position/Pan scope in `PHASE3_QT12_PERFORMANCE_POSITION_AND_SPATIAL_SCOPE_AUDIT.md`.

- It enumerates R1 parameter families across all approved domains and distinguishes stored values from derived displays, MIDI/transport protocol state, UI view state and structural commands.
- It records only source-backed ranges/enums/cardinalities. Unknown units, ranges, defaults, normalized mappings, curves, smoothing classes and eligibility flags remain explicitly OPEN.
- Exact metrics remain separate: unique semantic parameter count, expanded per-layer/per-voice instance count, modulation destination count and MIDI-mappable count.
- The 149 benchmark destination figure is a capability target where corresponding R1 parameters exist, not evidence that 149 unique R1 destinations have been enumerated or implemented.
- Candidate manifest v0.3 contains 219 numbered entries: 218 parameter-descriptor candidates plus one controller alias. Classifications are 97 modulation YES / 101 NO / 20 OPEN / 1 N/A alias; MIDI is 20 YES / 1 NO / 198 OPEN. These are candidate-row classifications, not approved final unique/expanded/destination/unique-MIDI-target counts.
- The manifest keeps Sampler per-note Spray/Pan Spray separate and shares Direction/Scan review semantics only where source evidence supports it. Granular per-layer Performance Position is now proposed as a controller alias to the layer-owned source Position parameter; Layer Pan remains an unverified candidate, and the Sampler Position target remains owner-gated. Source/Scan composition, live-input/recording-gain stage identity, composite scope, state-vs-parameter and MIDI command-map questions remain open. Q-T12 remains PROPOSED.
- Added [PHASE3_QT12_SAMPLER_AND_CROSS_ENGINE_ALIAS_RECONCILIATION.md](PHASE3_QT12_SAMPLER_AND_CROSS_ENGINE_ALIAS_RECONCILIATION.md) to record evidence-backed Sampler/Granular aliases and preserve unresolved pairs.
- Added [PHASE3_QT12_PERFORMANCE_POSITION_AND_SPATIAL_SCOPE_AUDIT.md](PHASE3_QT12_PERFORMANCE_POSITION_AND_SPATIAL_SCOPE_AUDIT.md) to distinguish Granular source Position, Scan, per-grain Pan, the XY modulation pad and the unresolved Sampler performance-position target.
- Added [PHASE3_STANDALONE_CONTROLLER_ACTION_MAPPING_AUDIT.md](PHASE3_STANDALONE_CONTROLLER_ACTION_MAPPING_AUDIT.md) to map the DEC-016/021 essential-operation set to parameter, command and native-protocol targets. It closes only the documentation-level operation-to-target gap; physical bindings, action semantics, mapping persistence and controller acceptance remain open.
- PREG-01…15 are design fixtures only. No registry implementation or tests are claimed.

## C. Manual ambiguities & inconsistencies (resolve by A/B test, Tasty Chips release notes, or owner ruling)

| ID | Item | Manual evidence | Proposed resolution | Status |
|---|---|---|---|---|
| Q-M01 | Grain size minimum | 5 ms (p.39) vs 0.1 ms (p.142) | R1 product range 0.1–5000 ms; parameter taper/scaling Phase 3 | **ANSWERED — DEC-035** |
| Q-M02 | Granular sample length | 5m49s (p.74, p.171) vs 3 min (p.162) | Product target ≥6 min stereo at 48 kHz; benchmark discrepancy does not change our requirement | **ANSWERED — DEC-028** |
| Q-M03 | Ratio modes: TimeStretch existence & ScanRate at scan = 0 | 6 modes on p.40 vs 5 enums p.143/147; division by scan undefined | Implement 6; at |scan| < ε hold last valid rate/size | PROPOSED |
| Q-M04 | Scan modes count / "kill" | "four modes" lists 3 (p.58); spec "Bounce, wrap, kill" (p.162) | One-shot = kill/stop; implement 3 modes; verify on unit | OPEN |
| Q-M05 | Looped release ON/OFF semantics | p.58–59 vs p.102–103 contradict | GRANULAR SYNTH behavior: ON continues looping through voice release; OFF exits at the next valid loop boundary and continues toward Stop. This is our product behavior, not a verified benchmark claim. | **ANSWERED — DEC-030** |
| Q-M06 | Number of macros | 10 (p.23) vs 20 NRPNs (p.150) | Ten macros are R1; 20 are not required in R1 | **ANSWERED — DEC-036** |
| Q-M07 | Mod source count (24/25/26) | p.78, p.157–158, p.163 | Use enumerated source table (25 + None) as reference | **RESOLVED-EVIDENCE** |
| Q-M08 | Mod destination count (140/149/150) | p.23, p.76, p.78, p.158–161 | Use enumerated destination table (149) as benchmark reference; GRANULAR SYNTH implements only destinations for R1 parameters | **RESOLVED-EVIDENCE** |
| Q-M09 | Grain-count normalization law | Only "max volume at density 17" (p.33) | Energy-preserving 1/√density beyond d0; match level at density 17 by measurement | OPEN |
| Q-M10 | Tape chord: tracking head = first or lowest note | p.48 "TBV" | Lowest note (consistent with p.53 rule "lowest chord note matches the played note") | PROPOSED |
| Q-M11 | LFO scope: per voice or per layer | p.79 "each layer has its own LFOs"; key sync Legato | Per-LFO Poly/Mono mode; default Mono (shared per-layer phase), Poly uses per-voice phase | **ANSWERED — DEC-024** |
| Q-M12 | Patch spray / patch bias semantics | p.19 "grain counts boosted based on which part of the screen you focus on" | Deferred to L2; benchmark semantics remain unverified and are not an R1 dependency | **ANSWERED — DEC-029** (tier decision only; behavior research may continue for L2) |
| Q-M13 | Spectral C+Shift: Amp smear vs FFT reducer | p.37 vs p.49, p.148 | Firmware 1.8.0 release notes: FFT reducer merged into amp threshold → C+Shift = Amp smear; no separate reducer needed | RESOLVED-EVIDENCE |
| Q-M14 | Grain key trigger values (On/Off vs Off/On/Legato) | p.54 vs p.135 | Implement Off/On/Legato | PROPOSED |
| Q-M15 | Sequencer "Rate sets time signature" | p.22 vs p.134 | Treat as rate division; time signature not modelled per layer | PROPOSED |
| Q-M16 | "Voice sync" vs "Clock retrigger" | p.55 text vs p.54 screenshot | Release notes 1.8.0-a19: "voice retrigger" renamed "voice sync" (screenshot is from 1.8.0-a14). Very likely the same control; confirm on unit | PROPOSED |
| Q-M17 | Spawn modes 3 vs 4 | p.55 vs p.162 | Implement 4 | PROPOSED |
| Q-M18 | Envelope minimum 0 vs 0.1 ms | p.143 vs p.163 | 0.1 ms minimum (click-safe) | PROPOSED |
| Q-M19 | "Sampler slice mode possible" | p.162 only | Treat as Slice engine with sampler-style (single head) playback option — L2 | OPEN |

---

## D. Undocumented or under-documented items (Research tasks)

| ID | Item | Evidence | Investigation plan | Status |
|---|---|---|---|---|
| Q-I01 | Master EQ (5 bands) | NRPN 300–370; RN 1.8.0 (Q ≤ 18, gain ≤ 24 dB) | Signal-path position still unknown; videos / unit | OPEN |
| Q-I02 | Envelope loop modes | NRPN 160/165/170/175 | Same | OPEN |
| Q-I03 | Grain probability | NRPN 1125; RN 1.8.0 (Shift + knob A) | Control location known; exact behavior to verify | OPEN |
| Q-I04 | Drawing modulator (Draw X/Y) | p.80; NRPN 1100–1104, 1122–1124; RN 1.8.0 | Confirmed as touchscreen "Draw XY" trajectory modulator with waypoints; detailed semantics still to verify. Natural fit for mouse/trackpad in software | PROPOSED |
| Q-I05 | Front-panel "mod pages" 1–4 | NRPN 340–347, 397–400, 1135–1144 | Same | OPEN |
| Q-I06 | Window parameter 3 | NRPN 217 | Same | OPEN |
| Q-I07 | Filter mode enum (SVF modes), routing, bypass | NRPN 289, 293, 391; RN 1.8.0 (classic SVF notch) | Full mode list still unknown | OPEN |
| Q-I08 | Pan-spray distribution shapes | p.37; NRPN 505 | Same | OPEN |
| Q-I09 | Auto-slice detection algorithm | p.46 | Our own design (spectral-flux onset detector) — no investigation needed beyond A/B feel | PROPOSED |
| Q-I10 | Gran filter analysis (centroid map) | p.56 | Our own design: per-window spectral centroid map computed on load | PROPOSED |
| Q-I11 | Full scale list incl. microtonal | p.54 | Use standard scale set + Scala import | PROPOSED |
| Q-I12 | Sub-oscillator waveform | — | Unit / videos; default sine | OPEN |
| Q-I13 | Phase-vocoder hop/overlap/window | — | Our own design (Q-T11) | PROPOSED |
| Q-I14 | Resonator scale list ("inharmonic e.g. metal rods") | p.86 | Physical-model mode tables (bars, plates) — our design | PROPOSED |
| Q-I15 | Firmware changes and roadmap | Release notes 1.8.0–1.8.4 reviewed → feature map §16. Roadmap 1.9–1.12 (Dec 2026–Jul 2027) not yet reviewed | Review roadmap at Phase 2 start | OPEN |
| Q-I16 | Voice-stealing keyboard-position heuristic | p.120 | Our own design (protect lowest/highest held notes) | PROPOSED |
| Q-I17 | "Pos Y" modulation source | RN 1.8.4 mentions POS X and POS Y; manual table lists only Pos X | Verify; our XY pad covers both | OPEN |
| Q-I18 | Sequencer preset switching ("Elektron-style", System → preset change) | RN 1.8.0 only | Capture semantics before Phase 4/5 acceptance design for the R1 sequencer | OPEN |

---

## E. Technical risks (summary — detail in DSP_ARCHITECTURE.md §15)

| ID | Risk | Severity | Mitigation owner |
|---|---|---|---|
| R-01 | Worst-case grain load > single core | High | CGPT / Claude (Phase 3 benchmark) |
| R-02 | Parameter-ID scheme instability | High (irreversible) | CGPT (Q-T12) |
| R-03 | Plugin state size with audio | Medium | Owner (Q-P08) |
| R-04 | AU live-input host behavior | Medium | Claude research (Q-P06) |
| R-05 | Spectral engine CPU/latency | Medium (deferred to L3) | CGPT |
| R-06 | Click artefacts under modulation | High (quality) | Claude (architecture), tests |
| R-07 | Memory with 4 long samples | Medium | Q-T05 |
| R-08 | Undocumented benchmark behavior → user expectation mismatch | Medium | Owner (Q-P13, Q-P15) |
| R-09 | Framework licence | Low–Medium | Owner (Q-L04) |

---

## F. Legal / IP (Owner; legal advice recommended)

| ID | Question | Notes | Status |
|---|---|---|---|
| Q-L01 | May we import GR-1 / GR-MEGA patch files? | Formats are undocumented; implementing an importer requires analysing their files. Interoperability may be lawful in many jurisdictions but needs advice. Not in R1. | OPEN |
| Q-L02 | May we adopt the GR-MEGA MIDI CC numbering for compatibility? | A CC map is a functional interface; still confirm. | OPEN |
| Q-L03 | Naming / marketing references to "GR-MEGA", "Tasty Chips" | Avoid implying affiliation; comparative statements only with legal review. | OPEN |
| Q-L04 | JUCE 8 EULA tier and obligations | Starter tier has a revenue/funding cap (currently quoted at $20k/yr); paid tiers above. Review full EULA text. | OPEN |
| Q-L05 | Third-party library licences (SRC, decoders, FFT fallback, test frameworks) | Prefer BSD/MIT/zlib; avoid GPL in shipped binary unless the product is GPL. | OPEN |
| Q-L06 | Reference implementations of published algorithms (e.g. RTPGHI in GPL toolboxes) | Implement from papers, not from GPL code, unless licence-compatible. | OPEN |
| Q-L07 | Manual-derived documentation | Our docs paraphrase the manual with page references for internal use; do not redistribute manual text or screenshots. | PROPOSED |

## G. Phase 3 MPE reset and state-restore gate

| ID | Question | Dependency / evidence | Status |
|---|---|---|---|
| AR-06 | When state restore commits while notes/voices are active, should old voices terminate or finish as non-addressable tails under the old immutable runtime generation? | Owner decision; then host tests for held notes, release tails, VST3 noteId/member-channel reuse and controller synchronization | OPEN — owner decision required |

See PHASE3_MPE_RESET_STATE_RESTORE_AND_HOST_LIFECYCLE_AUDIT.md. CC 121/123/120 remain distinct; no new product requirement or default controller value is approved.

*End of OPEN_QUESTIONS.md*

## H. Q-T15 state I/O scheduling and memory-admission evidence — 2026-11-28

The State I/O Scheduling Audit adds engineering evidence gates without changing DEC-025, DEC-042 or product scope:

- Define and verify the per-source committed-frame watermark used by a save snapshot; a stale prepared descriptor must not be reported as a successful DAW document save.
- Verify retention leases/ring-wrap behavior while recording continues into reserved writable capacity; lease exhaustion must fail capture without stopping or corrupting the recording.
- Record actual AU/VST3 callback thread/context in normal and offline modes; no render-thread acknowledgement wait, disk I/O or unbounded capture is permitted.
- Observe AU dictionary Data materialization and VST3 IBStream short-transfer behavior only in an owner-authorized host prototype.
- Define bounded in-flight save/restore jobs and aggregate physical-memory/retention admission; exact capacities and numeric budgets remain unapproved.
- Verify cancellation releases leases only after all serializer/copy readers are quiescent.
- Preserve the distinction between required DAW document payloads and unresolved user-preset payload scope.

See `PHASE3_STATE_IO_SCHEDULING_AND_PEAK_MEMORY_ADMISSION_AUDIT.md`. These are Q-T15/Q-P09 engineering gates, not new owner-approved product behavior. AR-06 and the mixed-layer Global Freeze preparation-failure policy remain open; no decision is inferred here.


## I. Cross-host state callback and snapshot freshness evidence — 2026-11-28

The new `PHASE3_CROSS_HOST_STATE_CALLBACK_AND_SNAPSHOT_FRESHNESS_EVIDENCE_MATRIX.md` records additional Q-T15/Q-P09 engineering gates:

- Determine the actual AU state-property callback thread and render overlap in Logic Pro, Ableton Live and REAPER. Apple does not specify a universal callback thread; AUv3 getters are nullable dictionaries, while the bridged AUv2 AudioUnitGetProperty surface returns OSStatus.
- Verify AUv3 nil-to-AUv2 bridge mapping and AUv2 non-success OSStatus handling during save in each AU host. Separately verify the documented ClassInfoFromDocument-to-ClassInfo fallback during document restore; a preset-only fallback must not be counted as a complete DEC-025 restore.
- Verify VST3 component state callbacks while Processing and host-visible handling of non-success `tresult`, short stream transfers and invalid state.
- Include the Steinberg offline same-thread get/set-state clarification as supplemental evidence; do not generalize it into a guarantee for every host.
- Publish/read one coherent capture-boundary vector across all required recording/Freeze sources. Independent per-source watermark reads can produce a torn snapshot.
- Reject stale descriptors; never report a successful DEC-025 document save with stale or missing required audio.
- Record Bitwig hosting mode and per-process/aggregate memory in any future authorized prototype.

These are technical evidence gates, not owner product decisions. Q-T15 and Q-P09 remain open; DEC-025/DEC-042 and AR-06 are unchanged. No host prototype or benchmark is authorized by this update.


## J. AU state failure-surface evidence — 2026-11-28

The dedicated **PHASE3_AU_STATE_FAILURE_SIGNALLING_AND_DEC025_COMPATIBILITY_AUDIT.md** refines the earlier AU failure shorthand:

- AUv3 **fullState** and **fullStateForDocument** are nullable dictionary properties without a separate error result in the getter signature. The public documentation does not define the nil-to-AUv2 bridge mapping or host save behavior.
- AUv2 **AudioUnitGetProperty** returns OSStatus; this is an explicit API-level result, not proof of host project-save rollback.
- Apple's documented ClassInfoFromDocument fallback to ClassInfo applies to document **restore** when the document property errors or is unimplemented. It is not a save-time fallback rule.
- A preset-only ClassInfo fallback cannot satisfy DEC-025 if required unsaved-recording or Freeze chunks are absent.
- AUv2 Core Foundation state objects are owned references that must be released. Deep-copy behavior for nested Data is not inferred; account only for actual materialization/copies.
- Logic, Live and REAPER save/restore outcomes remain unobserved. Q-T15/Q-P09 stay open; no error code, payload-scope change or host certification is selected.

No product decision or requirement tier changes. See the dedicated audit for Phase 5 fixtures and source register.


## K. Cross-host AU save/restore failure evidence protocol — 2026-11-28

The new **PHASE3_CROSS_HOST_AU_SAVE_RESTORE_FAILURE_EVIDENCE_PROTOCOL.md** converts the current API and public-host-documentation findings into a future reproducible observation protocol for Logic Pro, Ableton Live and REAPER AU.

- Documentary evidence is not treated as observed failure behavior. Logic documents project setting recall; Ableton documents AU support and per-instance Set persistence; the reviewed REAPER guide does not establish AU getter-failure semantics.
- AUv3 nil, AUv2 non-success OSStatus, document restore fallback, host-visible Save result, project dirty/on-disk state and reopened payload are recorded as separate facts.
- A successful DEC-025 document state must include all required unsaved recording chunks and the approved DEC-042 Freeze payloads with original Source Snapshot identity/range.
- A ClassInfo preset fallback is not a complete document restore unless its container kind and required-chunk manifest satisfy DEC-025.
- Save, Save As, autosave/recovery, project duplication, reopen and user-preset workflows are independent evidence cases.
- No maximum payload, callback deadline, error constant, checksum algorithm, host certification or host behavior is inferred.

Q-T15 and Q-P09 remain open. AR-06 remains an owner decision. DEC-025/DEC-042, the 124 R1 requirements now have 124/124 acceptance/release-gate links (121 direct AC rows + 3 release-gate-only NFRs); execution evidence remains open. No host prototype or benchmark is authorized by this protocol.


## L. Cross-host VST3 state failure propagation evidence — 2026-11-28

The dedicated **PHASE3_VST3_STATE_FAILURE_PROPAGATION_EVIDENCE_PROTOCOL.md** defines the future VST3 component/controller and stream-failure observations for Ableton Live, Bitwig Studio and REAPER.

- Record component getState and controller getState results separately; the documented load sequence is component setState, controller setComponentState, then controller setState.
- Record every IBStream read/write tresult, requested count, actual count and checked int64 position. Positive short progress, zero progress, EOF, stream error and host-visible save result are distinct observations.
- Verify that a failed/truncated required component stream is never reported as a complete DEC-025 document and that the prior runtime remains active after failed restore preparation.
- Verify controller synchronization against the same component generation and detect duplicate host parameter writes.
- Observe realtime/offline callback context and host handling of component/controller failures; Steinberg API annotations do not establish host rollback or save atomicity.

Q-T15/Q-P09 remain open. DEC-025/DEC-042, AR-06, the 124 R1 requirements and 124/124 acceptance/release-gate links (121 direct AC rows + 3 release-gate-only NFRs) are unchanged. No tresult mapping, error constant, payload limit, host certification or prototype authorization is introduced.



## M. VST3 non-parameter dirty-state notification — 2026-11-28

The dedicated **PHASE3_VST3_DIRTY_STATE_NOTIFICATION_AND_SAVE_TRIGGER_AUDIT.md** defines the optional `IComponentHandler2::setDirty` evidence gate.

- Steinberg documents the extension as optional (released in VST 3.1.0); `setDirty` reports non-parameter state changes and is annotated UI-thread & Connected.
- `setDirty(true)` tells the host it should save before quitting; it is not a documented immediate-save command or project-commit acknowledgement.
- Recording and Freeze mutations require a coalesced persisted-state generation notification; parameter edits remain on the normal parameter path.
- Audio/process threads publish bounded generation metadata only. The connected controller/UI context performs the host callback; offline process-thread callbacks must never call it.
- A successful `getState` is not proof of project commit. Newer generations racing the captured snapshot remain pending for post-callback reassertion.
- Ableton Live, Bitwig Studio and REAPER support/behavior are not established by the reviewed host documentation and require a separately authorized prototype.

Q-T15 and Q-P09 remain open. DEC-025/DEC-042/DEC-026, AR-06, the 124 R1 requirements and 124/124 acceptance/release-gate links (121 direct AC rows + 3 release-gate-only NFRs) are unchanged. No host minimum version, dispatcher, retry policy, queue capacity, product behavior or certification is selected.

*End of OPEN_QUESTIONS.md*


### Standalone Phase 3 closeout packet (2026-11-28)

The consolidated technical recommendations, owner/legal approval dependencies and exact evidence required to close each remaining Q-T gate are in PHASE3_STANDALONE_CLOSURE_DOSSIER.md. Product decisions are not reopened. Q-T01/Q-T03/Q-T04/Q-T07/Q-T12/Q-T15/Q-T16/Q-T17 remain open/proposed until their stated approval or measurement criteria are met. The 124/124 acceptance-link gap is closed; no implementation/test pass is claimed.


## N. DEC-043 source-authority and active-work reconciliation — 2026-11-30

The [Source Authority Conflict & Supersession Audit](PHASE3_SOURCE_AUTHORITY_CONFLICT_AND_SUPERSESSION_AUDIT.md) is the current reconciliation of older proposals and host evidence plans against DEC-001…DEC-043.

- DEC-004/026 continue to approve AU and VST3 as R1 product formats. DEC-043 changes the work order only: macOS Standalone is the sole active engineering scope until the owner approves the Standalone readiness gate.
- The AU/VST3, cross-host persistence, dirty-state, host MPE and component/bus sections retained in this file are future evidence protocols. Their planned fixtures are not active Standalone execution tasks and no host prototype or certification is authorized.
- DEC-005 remains Proposed; JUCE 8 is a candidate, not an approved framework. Q-T03's macOS 12+ target remains provisional; Universal 2 remains a target candidate, not a completed support promise.
- DEC-042 approves Source Snapshot Freeze. AC-AUD-028 remains open for the mixed-result preparation policy; no successful-subset or all-or-nothing policy is inferred.
- DEC-025/042 define required persisted payloads. Q-T15's single-file container is a recommendation; exact schema, codec, extension, limits, migration and durability remain open.
- Standalone canonical string IDs are the current parameter-domain direction. Numeric host IDs, host parameter trees and host automation exposure remain deferred under DEC-043; Q-T12 owner review remains open.
- No product decision, requirement tier, technical gate status or owner decision is changed by this reconciliation.

The historical AU/VST3 sections remain available for a later plugin phase. Do not resume their research, prototypes or host tests before the Standalone readiness gate is owner-approved.
