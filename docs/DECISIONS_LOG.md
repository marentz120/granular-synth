# Decisions Log

Statuses: **Proposed**, **Approved**, **Rejected**, **Superseded**.

| ID | Decision | Status | Notes |
|---|---|---|---|
| DEC-001 | Use Tasty Chips GR-MEGA as primary functional benchmark | Approved | Owner-directed; does not authorize copying proprietary implementation. |
| DEC-002 | Use `marentz120/granular-synth` as shared project record | Approved | Repository supplied by owner. |
| DEC-003 | Separate reference research/planning from production implementation | Approved | Requirements and architecture review before production coding. |
| DEC-004 | Target macOS standalone, AU and VST3 | **Approved** | Product format scope confirmed by DEC-026; exact AU/VST3 component, bus and host integration remain Phase 3 technical work. |
| DEC-005 | Select JUCE/C++ | Proposed | Candidate only; compare options before approval. |
| DEC-006 | Determine first-release engines and layer/voice limits | **Approved** | Product scope resolved by DEC-017/DEC-018 under the owner's explicit product-management delegation (2026-11-27); numeric voice/grain/resource budgets remain technical Phase 3/5 work. |
| DEC-007 | Evidence tag [RN] (manufacturer release notes) is a supplemental source marker on top of the four canonical CLAUDE.md classes, never a standalone fifth class | Proposed | Issue #1; clarified per owner review of PR #2 (2026-11-27, item 1). Every [RN] occurrence in GR_MEGA_FEATURE_MAP.md now carries one of the four canonical tags (typically written `[MC via RN]`). |
| DEC-008 | R1 engines Granular + Granular Slice + Sampler; Tape L2; Spectral L3; 4 layers in R1 | **Superseded** | Original Issue #1 proposal; superseded by approved DEC-017/018 (four layers, Granular + Sampler in R1, Granular Slice deferred). Retained for history. |
| DEC-009 | Step sequencer in L2, not R1 | **Superseded** | Replaced by DEC-019: a full central performance-oriented step sequencer is required in R1. |
| DEC-010 | Plugins support live-input granulation (VST3 input bus; AU music-effect variant) | **Superseded** | Product requirement is approved in DEC-020; exact AU/VST3 component and bus implementation remains a Phase 3 technical decision. |
| DEC-011 | Framework-independent DSP core library, regardless of framework choice | Proposed | Q-T02; complements DEC-005. |
| DEC-012 | RAM-resident samples played at source rate with rate-compensated increments; streaming only for long Sampler files | Proposed | Q-T04, Q-T05. |
| DEC-013 | Stable string parameter IDs; expose all automatable parameters grouped per layer | Proposed | Q-T12 — irreversible after first public release. |
| DEC-014 | Roadmap phase numbering aligned with CLAUDE.md (8 phases) | Proposed | DEVELOPMENT_ROADMAP.md v0.2; v0.1 text preserved per phase. |
| DEC-015 | Q-P19 resolved: both studio sound design and live performance are primary use cases; the instrument must be a genuine performance tool, not merely a plugin wrapper | **Approved** | Owner decision posted as a comment on PR #2, 2026-11-27. Does not by itself decide layer count, engine scope, sequencer tier, or live plugin input — those remain separately gated (DEC-008/009/010). |
| DEC-016 | Controller-only live operability is a core R1 product requirement: standalone must be fully operable for all essential live-performance operations via MIDI controller, without requiring a computer keyboard or mouse | **Approved** | Owner decision posted as a comment on PR #2, 2026-11-27. Scope: essential *operation*, not setup/configuration (see docs/LIVE_PERFORMANCE_SPECIFICATION.md §"Setup-time versus performance-time operations"). Subsequent DEC-021 resolves the generic-controller baseline and excludes named templates/MIDI feedback from R1; plugin-context applicability is resolved at product level by DEC-020, with technical implementation still open. |

| DEC-017 | R1 has exactly four independent layers, each selectable as Granular or Sampler | **Approved** | Owner selected four independent layers; one shared transport and central sequencer. Numeric voice/grain budgets remain measurement-driven. |
| DEC-018 | R1 engine scope is Granular + Sampler; Granular Slice deferred; Tape later (L2), Spectral later (L3) | **Approved** | Owner selected Granular + Sampler. This supersedes DEC-008's inclusion of Granular Slice in R1. |
| DEC-019 | Full central step sequencer is required in R1 | **Approved** | Owner selected a TB-3-inspired step-based workflow, one sequencer for all four layers, variable pattern/step length, max 8 simultaneous events per step, pattern chaining, live performance controls and synchronization. Full behavior in R1_PRODUCT_SPECIFICATION.md. |
| DEC-020 | Live input, Freeze and recording are R1 capabilities across layers | **Approved** | Owner requires live input for each layer and per-layer/global Freeze; product-manager decision under explicit delegation adds per-layer capture plus stereo master-mix recording. Standalone and plug-in live-input support is a product requirement; exact format-specific implementation remains technical. |
| DEC-021 | Universal MIDI-controller operation and sequencer editing are R1 requirements | **Approved** | Owner requires all sequencer functions, including editing, to be accessible through generic MIDI controllers; MIDI Learn + manual CC/channel/Note mapping; no R1 MIDI feedback or named-controller template. |


| DEC-022 | R1 library uses a searchable desktop library with tags/favourites and an optional performance-bank/slot recall view; storage is not limited to benchmark fixed slot counts | **Approved** | Product-manager decision under the owner's explicit delegation (2026-11-27). Performance banks index library items; Pattern Library remains independent; preset recall does not replace active Pattern. See PRESET_LIBRARY_SPECIFICATION.md. |
| DEC-023 | R1 effects are Delay, Ping-pong Delay, Reverb, Chorus, EQ3, Saturator and Compressor | **Approved** | Product-manager decision under the owner's explicit delegation (2026-11-27), resolving Q-P11. Large Reverb, Resonator, Flanger, Vibrato, Ring Mod, Reducer and Distortion remain L2; duplicate same-type instances OPT; master FX L3. See EFFECTS_SPECIFICATION.md. |
| DEC-024 | Each R1 LFO has a selectable Poly/Mono phase mode; default is Mono (shared per-layer phase) | **Approved** | Product-manager decision under the owner's explicit delegation (2026-11-27), resolving Q-M11. Poly mode uses independent phase per voice; Mono shares one phase accumulator per layer. See MODULATION_SPECIFICATION.md. |
| DEC-025 | DAW plugin state embeds unsaved recording buffers; existing library samples remain external references with relink/collect support | **Approved** | Product-manager decision under the owner's explicit delegation (2026-11-27), resolving the product policy in Q-P08. Exact serialization, size handling and host-state implementation remain Phase 3 technical decisions. See PRESET_LIBRARY_SPECIFICATION.md. |


| DEC-026 | R1 plugin formats are AU and VST3; CLAP is optional and not an R1 release requirement | **Approved** | Product-manager decision under the owner's explicit delegation (2026-11-27), resolving Q-P02 and confirming the initial product intent in REQ-PLAT-003 / GS-PLT-001. Exact component types, bus layouts and host validation remain Phase 3/7. |
| DEC-027 | Improve benchmark limitations by default; preserve a benchmark artifact only when it has clear musical value and is deliberately selectable | **Approved** | Product-manager decision under the owner's explicit delegation (2026-11-27), resolving Q-P15. This is a product-quality policy, not a requirement to reproduce GR-MEGA artifacts or undocumented behavior. |
| DEC-028 | R1 granular sample duration target is at least 6 minutes of stereo audio per layer at 48 kHz | **Approved** | Product-manager decision under the owner's explicit delegation (2026-11-27), resolving Q-P16 and confirming GS-SMG-019. Feasibility, memory budget and exact tested reference configuration remain Phase 3/5 validation gates; the requirement does not authorize unbounded RAM use. |
| DEC-029 | Patch spray/bias is deferred from R1 to L2 | **Approved** | Product-manager decision under the owner's explicit delegation (2026-11-27), resolving Q-M12 for release-tier purposes. Benchmark semantics remain unverified; the feature is not an R1 dependency. |
| DEC-030 | Sampler loop release semantics: with Loop Release ON, note-off leaves the playhead in the loop until the voice release completes; with it OFF, note-off exits the loop at the next valid loop boundary and continues toward Stop | **Approved** | Product behavior decision under the owner's explicit delegation (2026-11-27), resolving Q-M05 for GRANULAR SYNTH. This defines our behavior and is not claimed as a verified GR-MEGA behavior. |
| DEC-031 | Macro base values are shared per layer patch; modulation is evaluated in the destination context, so per-note sources may produce per-voice modulated destinations while shared sources remain shared | **Approved** | Product behavior decision under the owner's explicit delegation (2026-11-27), resolving MAC-04. Detailed DSP evaluation order remains Phase 3. |
| DEC-032 | XY performance pad axes are normalized 0.0–1.0, default to center (0.5, 0.5), and the saved patch stores its recall position | **Approved** | Product behavior decision under the owner's explicit delegation (2026-11-27). This resolves the product-level coordinate/persistence ambiguity in MTX-04; UI interaction details remain Phase 4. |
| DEC-033 | Program Change recalls an explicitly assigned item in the active performance bank; unmapped program numbers are ignored and never recall arbitrary library items | **Approved** | Product behavior decision under the owner's explicit delegation (2026-11-27). The library remains unbounded; performance-bank slot mapping is a recall index, not a storage cap. |
| DEC-034 | If multiple layers are assigned to the same MIDI receive channel, all matching layers receive the incoming event | **Approved** | Product behavior decision under the owner's explicit delegation (2026-11-27). This avoids hidden focus/priority behavior; channel assignment UI and MPE zone implementation remain later-phase details. |


| DEC-035 | R1 granular grain-size range is 0.1–5000 ms | **Approved** | Product behavior decision under the owner's explicit delegation (2026-11-27), resolving Q-M01. This chooses the documented lower bound candidate and preserves the existing 5-second upper bound; parameter scaling/taper is Phase 3. |
| DEC-036 | R1 includes ten macros per patch; twenty macros are not required in R1 | **Approved** | Product behavior decision under the owner's explicit delegation (2026-11-27), resolving Q-M06 and MAC-07. Any expansion beyond ten requires a later scope decision. |

| DEC-037 | Sampler Env Pile-up defaults OFF in R1; users may enable it per layer | **Approved** | Product behavior decision under the owner's explicit delegation (2026-11-27). The benchmark recommends OFF for Sampler; the toggle remains available. |


| DEC-038 | R1 MPE per-note pitch-bend range is 48 semitones | **Approved** | Product behavior decision under the owner's explicit delegation (2026-11-27), matching GS-MID-002 and the benchmark reference. Zone negotiation and host/controller compatibility remain Phase 3. |
| DEC-039 | Standalone MIDI Clock Start resets the shared sequencer transport to its start; Continue resumes; Stop halts at the current position; loss of clock pulses for two expected beat intervals stops clock-dependent sequencer progression at the current position | **Approved** | Product behavior decision under the owner's explicit delegation (2026-11-27). Song Position Pointer is ignored in R1 unless later explicitly added; clock-loss handling must not free-run or jump position. |
| DEC-040 | Mono live input is centered and available to both sides of stereo layer processing; explicit LL/RR duplication is not the default | **Approved** | Product behavior decision under the owner's explicit delegation (2026-11-27). This is product routing behavior; exact channel mapping and signal tap implementation remain Phase 3. |

| DEC-041 | Approve the Phase 2 R1 release-tier classification for all 168 GS requirements as recorded in GRANULAR_SYNTH_REQUIREMENTS.md v1.0 and R1_RELEASE_SCOPE_MATRIX.md | **Approved** | Product-management decision under the owner's explicit delegation (2026-11-27). This approves tier placement only; it does not approve unresolved technical values, architecture, measured resource budgets, or implementation. GS-SEQ-010 is L2; all other tier assignments follow the reconciled matrix. |



---

### DEC-061 — Canonical Authorization and Next Claude Code Milestone

**Status:** Approved  
**Date:** 2026-12-15  
**Owner:** Adam  
**Proposed by:** Product Owner / Chief Technical Architect

**Context:** The CLAUDE.md versions on main, the Phase 3 branch and the implementation branch contain conflicting statements about the current phase and implementation authorization.

**Proposal:**
- Establish Phase 3 — Architecture Closure as the current phase; Phase 3 remains open and unapproved.
- Preserve the previously recorded owner authorization for Milestone A's framework-independent C++20 build/test foundation.
- Permit repository/PR synchronization, existing-core stabilization and Debug/Release CI validation.
- Define the next proposed Claude Code increment as Milestone A — Foundation Synchronization and CI Validation, limited to the existing PR #14–#18 stack and macOS 15 Debug/Release evidence.
- Do not authorize new runtime features, DSP, audio callbacks, real-time queues, framework/device/host/UI integration, benchmarks, numeric performance budgets, PR merges or releases.

**Owner approval:** Approved by Adam in ChatGPT on 2026-12-15. This approval is limited to the stated synchronization and CI scope.

### DEC-062 — Build Foundation Consolidation (A0 vs Milestone A)

**Status:** Approved  
**Date:** 2026-12-15  
**Owner:** Adam  
**Proposed by:** Product Owner / Chief Technical Architect

**Proposal:** Retain Milestone A as the single build foundation and consolidate the Milestone A/B core stack on `implementation/standalone-core-mainline`, based on the consolidated Phase 3 documentation package. Retire A0 and the former stacked implementation branches as competing work lines. Approved implementation: port only the useful A0 safeguards into the consolidated Milestone A/B branch: the RtGuard test harness, strict warning configuration, no-framework guard and any CI/preset coverage not already present. Do not duplicate the root CMake project or introduce a framework.

**Rationale:** Two competing roots/CI definitions create drift. RtGuard and the no-framework guard are useful safeguards, but their integration must be reviewed against the current Milestone A layout and tested.

**Owner approval:** Approved by Adam in ChatGPT on 2026-12-15. Proceed with the minimal safeguard port in `implementation/standalone-core-mainline`; do not duplicate the root build. The former PRs #14–#18 were closed as superseded; their history remains available.

### DEC-063 — Phase 3 Documentation Freeze and Closure Packaging

**Status:** Approved  
**Date:** 2026-12-15  
**Owner:** Adam  
**Proposed by:** Product Owner / Chief Technical Architect

**Proposal:**
- Stop creating new PHASE3_* analysis documents.
- Consolidate authoritative Phase 3 outcomes into PHASE3_STANDALONE_CLOSURE_DOSSIER.md and DSP_ARCHITECTURE.md.
- Preserve all source material; index or archive superseded and duplicate documents rather than deleting history.
- Pause any scheduled or automated process that posts Phase 3 documentation updates to PR #6.
- Do not mark SG-00…SG-11 Approved without the relevant owner receipt and/or required implementation or test evidence.
- Do not merge PR #6 as-is. After consolidation and review, replace its oversized change with a clean, reviewable consolidated change, preferably squash-merged after explicit owner approval.

**Rationale:** The current blocker is owner decisions and missing evidence, not a lack of analysis documents.

**Owner approval:** Approved by Adam in ChatGPT on 2026-12-15.

## Decision record template
- ID and date:
- Decision and status:
- Context:
- Options considered:
- Rationale and consequences:
- Owner approval:


### DEC-064 — Bounded Runtime Lifecycle State-Model Implementation

**Status:** Approved  
**Date:** 2026-12-16  
**Owner:** Adam

**Context:** DEC-061 restricted implementation to foundation synchronization and CI. The owner has now confirmed that the PR #25 review was satisfactory, reaffirmed the successful macOS 15 Debug/Release CI evidence (7/7 CTest entries in each configuration), and explicitly authorized moving into actual implementation.

**Approval:** Authorize one bounded, framework-independent C++20 implementation increment: a value-only runtime-generation lifecycle state model with deterministic headless tests. This is the first executable slice of the Audio Runtime lifecycle work package.

**Included:** Building/Ready/Published/Active/Retiring/Reclaimable and Failed/Cancelled/Superseded/Reclaimed state transitions; rejection of invalid transitions; generation identity preservation; Debug/Release CI coverage.

**Explicitly not authorized by this decision:** resource ownership or pointer publication, atomic/thread synchronization, bounded queues, render/audio callbacks, DSP, CoreAudio/CoreMIDI, framework/device/host/UI integration, sample decoding, grain/voice scheduling, numeric resource budgets, or claims of real-time safety. Those require their own architecture decisions and evidence. The state model does not prove that reclamation is safe; it only represents the lifecycle state after the caller has independently established the required conditions.

**Implementation policy:** Work on a separate branch based on the reviewed foundation branch. Keep PR #25 unchanged and unmerged. Submit the lifecycle increment as a separate PR for CI and review. No merge or release is authorized by DEC-064.

**Owner approval:** Explicitly approved by Adam in ChatGPT on 2026-12-16.


### DEC-065 — Bounded Runtime Ownership Transfer

**Status:** Approved  
**Date:** 2026-12-18  
**Owner:** Adam

**Context:** DEC-064 delivered the value-only lifecycle state model but did not authorize resource ownership, pointer publication, atomic synchronization or bounded queues. The owner has now explicitly approved the next bounded ownership/transfer increment.

**Decision:** For the initial single-render-thread architecture, use two independent fixed-capacity Single-Producer/Single-Consumer (SPSC) ownership-transfer channels:
1. Publication: one non-render producer (Control, after Loader preparation completes) transfers a fully prepared immutable generation handle to Render.
2. Retirement: Render transfers a generation it has stopped reading to Housekeeping, which is the sole consumer and performs reclamation.

The channel uses a compile-time-capacity ring buffer with one sentinel slot and std::atomic<std::size_t> indices. Producer publication uses release ordering; consumer observation uses acquire ordering. Consumer slot release uses release ordering; producer reuse observes it with acquire ordering. Compilation requires std::atomic<std::size_t>::is_always_lock_free.

**Alternatives considered:**
- Mutex queue: rejected because Render may block.
- Atomic shared ownership/reference counting: deferred because final-owner destruction can occur on Render and lock-free guarantees/lifetime behavior are not sufficiently explicit.
- Hazard pointers/epoch reclamation: deferred as unnecessary complexity for the initial single-reader topology; reconsider if concurrency topology expands.
- Fixed-capacity SPSC: selected because each handoff has one defined producer and one defined consumer, with bounded O(1) transfer and explicit ownership movement.

**Included:** Generic move-only handle transfer primitive; compile-time capacity parameter; full/empty behavior; producer ownership preservation on full; FIFO transfer; concurrent SPSC stress test; Debug/Release CI.

**Constraints:** Exactly one producer and one consumer per channel for its lifetime. Control/Loader must funnel publication through one producer. Queue operations do not allocate storage; RT use additionally requires a non-allocating, non-blocking handle move and moved-from destructor. Queue destruction and any cleanup of queued handles must occur only after both contexts stop and outside Render.

**Not decided:** Production queue capacities, memory/resource budgets, admission limits, overflow/fallback policy, pending-candidate count, render activation coordinator, shutdown controller, and hardware/device integration. If retirement transfer is full, Render must retain the active generation and defer activation; it must not block, allocate, destroy or overwrite the active handle. Production admission policy requires SG-05/Q-T07 evidence.

**Explicit exclusions:** DSP, audio callback, CoreAudio/CoreMIDI, framework/device/host/UI integration, multiple render threads, numeric resource budgets, and any claim that this primitive proves complete real-time safety.

**Implementation policy:** Separate branch and PR stacked on the reviewed lifecycle increment; PR #25 and PR #28 remain unchanged and unmerged. No merge or release is authorized.

**Owner approval:** Explicitly approved by Adam in ChatGPT on 2026-12-18.


### DEC-066 — Bounded Render Activation, Retirement and Shutdown Coordination

**Status:** Proposed architecture record; bounded implementation authorized under owner's standing execution delegation on 2026-12-18.  
**Date:** 2026-12-18  
**Owner:** Adam

**Context:** DEC-065 established the two SPSC ownership-transfer channels but left the Render-side activation coordinator and shutdown handoff unimplemented. The owner instructed the project to proceed with meaningful implementation without requesting per-step approval, while reporting material blockers and risks.

**Implementation boundary:** Implement the bounded coordinator described in `docs/RUNTIME_ACTIVATION_COORDINATOR_DESIGN.md`: one active handle, at most one pending handle, at most one Publication pop and one Retirement push per Render boundary, safe deferral when Retirement is full, lock-free stop request/acknowledgment, and quiescent Publication consumer handoff after producer join and Render acknowledgment.

**Not authorized or decided:** Production queue capacities, admission/resource budgets, stale-generation ordering, audio callback/device/framework integration, DSP, CoreAudio/CoreMIDI, UI, persistence, or a complete real-time-safety claim. No merge or release is authorized.

**Execution note:** The standing delegation authorizes implementation within this exact bounded proposal; it does not convert unresolved product/resource decisions into approved values. Any scope expansion or materially different architecture remains a blocker to report to the owner.


### DEC-067 — Framework-Independent Audio Processing Entry Contract

**Status:** Approved for bounded implementation by owner instruction in ChatGPT, 2026-12-18.  
**Date:** 2026-12-18  
**Owner:** Adam

**Context:** The foundation now provides validated borrowed audio buses and ProcessBlockView, plus bounded runtime generation ownership and activation. The next required seam is a deterministic, framework-independent contract for processing one already-prepared block. The owner explicitly approved expansion of scope and directed execution of the next four implementation tasks without routine stops.

**Decision:** Add a minimal C++20 Audio Path entry contract around the existing ProcessBlockView, without selecting a device API or application framework.

**Contract:**
- The host/device adapter remains responsible for acquiring device buffers and constructing a valid ProcessBlockView; this increment does not implement a device callback or adapter.
- One processing invocation handles exactly one validated block. frames() may vary per call and must not exceed the RenderCapacity validated for the exact active generation.
- Input buses are borrowed, read-only views. Main and four layer outputs are borrowed, writable views. No view or channel span may be retained beyond the call.
- A processor is invoked synchronously, must be noexcept, and returns true only after writing every sample of every active output channel for the entire block. It must not allocate, deallocate, lock, wait, perform I/O, log, or invoke unbounded work.
- If the processor returns false, the wrapper clears all active output channels to silence before returning a failure status. This prevents partially written/stale output from escaping.
- Zero-frame blocks are valid no-op calls; no sample memory is accessed.
- This contract does not define output bus aliasing, supported sample rates/block sizes, device-loss policy, latency, DSP algorithms, parameter transport, recording taps, or resource budgets. Those remain separately gated.

**Explicit exclusions:** No CoreAudio/CoreMIDI, device selection, framework/JUCE, app shell, DSP, grain/voice/FX/sequencer implementation, AU/VST3 adapter, hardware callback, numeric performance budget, or complete RT-safety claim.

**Implementation policy:** Implement the contract as a small header-only C++20 core utility with deterministic headless tests and macOS Debug/Release CI. Keep the runtime stack unmerged. No merge or release is authorized by this decision.

**Owner approval:** Explicit scope expansion and four-task autonomous execution approved by Adam in ChatGPT on 2026-12-18.


### DEC-068 — Owner-Authorized R1 Audio Engine Implementation

**Status:** Approved for incremental implementation by owner instruction in ChatGPT, 2026-12-18.  
**Date:** 2026-12-18  
**Owner:** Adam

**Context:** DEC-067 established only the block-processing entry contract. The owner has now explicitly directed the project to continue through delivery of a working audio engine.

**Decision:** Authorize incremental implementation of a framework-independent C++20 R1 audio engine, delivered as small, separately tested vertical slices. The product baseline remains four independent layers, each selecting Granular or Sampler (DEC-017/018). The engine is headless and independent of device, framework, UI and plugin integration.

**Implementation sequence:** DSP primitives; Sampler playback; Granular grain rendering and scheduling; voice/layer runtime; four-layer block rendering; deterministic offline rendering; then measured resource and real-time validation.

**Initial slice:** Add a non-owning immutable mono/stereo SampleBufferView and stateless four-point cubic Hermite interpolator, with deterministic boundary behavior and headless tests. This is an internal implementation primitive. It does not select a final user-facing interpolation mode/default or establish a quality/performance guarantee.

**Constraints:** Render must not allocate/deallocate, lock, wait, perform I/O, log, or access UI/framework APIs. Sample decode, allocation, preparation and reclamation remain off-render using the existing ownership-transfer model. All voice/grain/resource capacities remain caller-supplied/prepared until measured and explicitly decided. Do not invent numeric budgets or supported sample-rate/buffer guarantees.

**Explicit exclusions:** No CoreAudio/CoreMIDI, hardware callback/device adapter, JUCE or other framework, application UI, AU/VST3 adapter, sequencer, effects, recording/Freeze, release packaging, or full real-time-safety claim as part of the initial engine slices. These remain separate workstreams.

**Owner approval:** Explicitly authorized by Adam in ChatGPT on 2026-12-18: “קדימה עד מנוע אודיו”.


### DEC-069 — Prepared PCM Validation and Mechanical Render API Guard

**Status:** Approved for incremental engineering implementation under the owner's standing delegation for DEC-068.  
**Date:** 2026-12-21  
**Owner:** Adam

**Context:** The R1 engine now consumes immutable borrowed mono/stereo PCM views and renders through a bounded, framework-independent core. Two low-risk validation gaps can be closed without changing product behavior: malformed floating-point sample data can propagate NaN/Inf into DSP, and source-level use of common blocking/I/O APIs is not currently guarded mechanically.

**Decision:**
- Add an explicit preparation-time PCM validator that scans a prepared SampleBufferView, returns Valid or the first NonFiniteSample with deterministic channel/frame coordinates, and performs no allocation or mutation.
- The validator belongs to Loader/Housekeeping preparation, never the Render call path. It does not normalize, clamp, reject finite out-of-range samples, change source PCM, or impose a sample format/asset-size policy.
- Add a conservative CMake source-token guard over production granular/core and granular/engine headers/sources for common mutex, wait, thread, file-I/O, console/logging and C allocation APIs.
- The source-token guard is regression tooling only. It does not prove absence of indirect calls, aliases, platform APIs, syscalls, deallocation, unbounded algorithms, or complete real-time safety.
**Implementation and acceptance:**
- Header-only validator with deterministic first-error reporting.
- Headless tests for valid mono/stereo, NaN, positive infinity and negative infinity detection, including channel/frame coordinates.
- CTest registration for PCM validation and the mechanical Render API guard.
- macOS Debug/Release must pass all CTest targets on exact HEAD; Linux TSan remains green for the selected concurrent ownership tests.

**Explicit exclusions:** No file decoder, owning asset store, resampler, sample-rate policy, normalization, clipping policy, memory budget, new Render-time validation, device/framework/UI integration, or complete RT-safety claim.

**Owner approval:** Engineering implementation proceeds under Adam's explicit “קדימה עד מנוע אודיו” instruction and standing autonomous execution delegation.

### DEC-070 — Expanded Mechanical Render API Regression Guard

**Status:** Approved for incremental implementation under the owner's standing R1 engineering delegation.  
**Date:** 2026-12-21  
**Owner:** Adam

**Context:** DEC-069 introduced a conservative source-token guard for common Render-incompatible APIs. Review of the guard's token inventory showed that several standard C++ synchronization facilities and additional allocation/logging entry points were not covered. This is a tooling-coverage improvement; it does not change the Render contract or claim complete RT safety.

**Decision:**
- Extend the existing CMake source-token guard to flag additional standard synchronization facilities: shared mutex/lock, condition_variable_any, jthread, barrier, latch and counting_semaphore.
- Flag C++ atomic wait/notify spellings, explicit operator new/delete, aligned_alloc and posix_memalign, plus syslog family calls.
- Keep the guard limited to production core/engine source files and preserve its conservative token-scan behavior.
- Keep the guard's documented limitations explicit: token scans can produce false positives and can miss aliases, wrappers, indirect calls, platform APIs, syscalls and behavior in external libraries.

**Acceptance:**
- The existing `gs.realtime_core_guard` CTest runs the expanded token inventory during Configure/Test workflows.
- The change does not alter DSP, Sampler, Granular, ownership or Render behavior.
- macOS 15 Debug/Release pass all 20 CTest targets on the exact head; Linux selected ownership tests pass under ThreadSanitizer.
- Update the Render audit to record the expanded inventory and its limitations.

**Explicit exclusions:** No numeric resource budget, capacity policy, platform timing guarantee, decoder, device callback, framework, UI, plugin adapter, or complete RT-safety claim.

**Owner authorization:** Implemented under Adam's standing autonomous R1 engineering delegation and the approved DEC-068/DEC-069 boundaries.

### DEC-071 — Active-Grain Index for Granular Render Traversal

**Status:** Approved for incremental implementation under the owner's standing R1 engineering delegation.  
**Date:** 2026-12-21  
**Owner:** Adam

**Context:** Direct inspection found that GranularVoice::render_add scanned every caller-provided grain slot on every rendered frame, including inactive slots. This made the dominant grain traversal proportional to block frames multiplied by the full grain-pool capacity, even at low active-grain counts. Release cleanup also scanned the full pool.

**Decision:**
- Maintain an intrusive singly linked active-grain chain using one index link stored in each GrainState; do not add heap allocation or require a separate caller-owned index buffer.
- Keep the active chain sorted by grain-storage index. This preserves the existing accumulation order and avoids changing floating-point output when a low-index slot is reused.
- Render traverses active grains only. Grain retirement unlinks in O(1); reset/stop clears active entries only.
- Keep deterministic first-inactive-slot selection on spawn. The spawn path remains capacity-scaled and is not claimed to be constant-time.
- Treat the link field as internal voice-maintained state; callers must not mutate grain storage while it is attached to a prepared voice, copy a running voice, or operate concurrent copies over the same storage.

**Acceptance:**
- Existing granular voice, layer and four-layer/offline golden tests remain unchanged and pass.
- Add a slot-reuse regression with cancellation-sensitive sample values to prove ascending storage-index accumulation order is preserved.
- Existing selected RT allocation guard remains green; no allocation, lock, wait, I/O or logging is introduced in Render.
- macOS Debug/Release and Linux selected ThreadSanitizer tests pass on exact HEAD.

**Explicit exclusions:** No numeric grain/voice/block capacity, CPU budget, WCET guarantee, scheduling policy, sample ownership change, or device/framework integration.

**Owner authorization:** Implemented under Adam's standing autonomous R1 engineering delegation and the approved DEC-068 through DEC-070 boundaries.


### DEC-072 — Granular Lowest-Known-Free Slot Cursor

**Status:** Approved for incremental engineering implementation under the owner's standing R1 engineering delegation.  
**Date:** 2026-12-21  
**Owner:** Adam

**Context:** DEC-071 reduced per-frame grain traversal to active grains, but the deterministic first-inactive-slot spawn search still restarted at slot zero on every spawn. Once a prefix of slots was known to be active, repeatedly scanning that prefix was unnecessary.

**Decision:**
- Maintain a voice-owned cursor to the lowest slot known to be inactive.
- Begin first-free-slot search at the cursor rather than slot zero.
- Advance the cursor after a successful spawn over the now-active prefix.
- When a grain retires, move the cursor backward if the retired slot is lower than the current cursor.
- Reset the cursor to zero when runtime state is cleared.
- Preserve deterministic lowest-index free-slot selection, ascending active-chain order, and the existing sample/DSP behavior.
- Keep the worst-case spawn search and ordered active-chain insertion explicitly capacity/active-count scaled; make no constant-time or WCET claim.

**Acceptance:**
- Existing slot-reuse regression exercises retirement of a low-index slot and subsequent reuse without changing the accumulation order.
- Existing Granular, layer, four-layer/offline golden, RT guard, Debug/Release and selected TSan tests pass on exact HEAD.
- No allocation, lock, wait, I/O or logging is introduced in Render.

**Explicit exclusions:** No additional index buffer, heap storage, numeric resource budget, spawn admission change, DSP change, device/framework integration, or performance guarantee.

**Owner authorization:** Implemented under Adam's standing autonomous R1 engineering delegation and DEC-071.

### DEC-073 — Per-Note Granular Playback Increment

**Status:** Approved by owner for implementation (2026-12-21).  
**Date:** 2026-12-21  
**Owner:** Adam

**Context:** Review finding B-3 identified that Granular playback used one prepared-voice increment for every note. The engine therefore could not express different note pitches within one polyphonic Granular layer.

**Decision:**
- Make the source-frames-per-output-frame playback increment an explicit argument to each Granular note-on.
- `GranularLayer::note_on(note, envelope, playback_increment)` forwards the supplied value to the selected `GranularVoice`.
- Keep the prepared voice's existing increment as a fallback for direct kernel rendering paths that do not activate a note through `GranularLayer`; each layer note-on overrides it for that note.
- Accept finite positive, zero, and negative increments, preserving existing forward, stationary, and reverse playback semantics. Reject non-finite values before mutating voice runtime state.
- Keep pitch-to-ratio conversion, MIDI note mapping, tuning, key tracking, pitch bend and MPE policy outside the framework-independent Granular kernel. Callers supply the already-resolved increment.
- The increment applies to all active grains owned by the voice, including grains spawned after note-on; a voice cannot be re-pitched through another note-on while active.
- `reset()` and `stop()` restore the prepared default increment so a later direct-kernel render does not inherit the previous note's override.

**Acceptance:**
- Two simultaneous notes on the same layer render with distinct increments and produce deterministic, independently pitched sample trajectories.
- Non-finite increments are rejected without consuming a voice.
- Existing granular, layer, four-layer, offline golden, Debug/Release, RT guard and sanitizer tests pass.
- No allocation, lock, wait, I/O or logging is introduced in Render.

**Explicit exclusions:** No MIDI pitch conversion, tuning table, key tracking, pitch bend, MPE event routing, sample-rate conversion policy, new DSP interpolation mode, numeric resource budget, device/framework integration or UI.

**Owner authorization:** Explicit approval in chat on 2026-12-21 ("ok") for the recommendation to expose a caller-supplied per-note playback increment.


### DEC-074 — Prepared Owning Sample Asset Boundary

**Status:** Approved for incremental implementation under the owner's standing R1 engine delegation.  
**Date:** 2026-12-22  
**Owner:** Adam

**Context:** R1 Sampler and Granular kernels currently consume immutable, non-owning `SampleBufferView` instances. DEC-069 explicitly deferred an owning asset store and file decoder. The owner's R1 delivery scope includes sample assets, while Render must never perform allocation, decoding, I/O, locking, waiting, logging, or reclamation.

**Decision:** Implement a minimal prepared owning PCM asset as a separate core resource, without coupling it to a file format or device/framework API.

- A prepared asset owns decoded planar float PCM storage for one or two channels. Allocation and population happen only in the non-Render preparation context.
- Construction validates channel count, non-empty/equal frame extents and finite PCM using the existing preparation-time validator. Invalid construction fails without publishing a partially initialized asset.
- After successful preparation, channel storage is immutable and its address/extent remain stable for the entire published generation lifetime. No resize, mutation, or move of the underlying channel storage is permitted after publication.
- The asset exposes a borrowed `SampleBufferView`; the view does not extend lifetime and must not outlive the owning asset.
- Publish/retire the owning handle through the existing generation/SPSC ownership-transfer path. Render may borrow the view only while its generation is active. Housekeeping performs final destruction/reclamation after Render has relinquished the generation.
- The owning handle's move and moved-from destruction behavior must be non-allocating and non-blocking on Render. Asset destruction and PCM deallocation must never occur on Render.
- File decoding, file I/O, resampling, channel conversion policy, normalization, compression, persistence and external asset discovery remain separate work. This decision does not select a file format or a sample-rate policy.
- No global asset/voice/grain/memory budget or supported sample-rate/buffer guarantee is introduced. Prepared capacity remains caller-supplied.

**Acceptance:**
- Headless tests prove mono/stereo ownership, invalid-extent and non-finite rejection, stable view contents, and view validity while the owner remains alive.
- Ownership-transfer tests prove the asset handle is not destroyed on Render retirement and is reclaimed only by Housekeeping after the generation is no longer active.
- Tests cover full retirement-queue behavior: Render retains ownership and defers replacement; it never destroys or overwrites an asset when transfer is unavailable.
- Debug, Release, TSan and applicable ASan/UBSan CTest targets pass on the exact implementation HEAD.
- Documentation records the lifetime contract and explicit exclusions.

**Explicit exclusions:** File decoder, resampler, device/framework integration, UI, plugin adapters, runtime asset hot-reload policy beyond existing generation transfer, numeric budgets, and any complete real-time-safety or performance guarantee.

**Owner authorization:** This bounded resource-lifecycle implementation is within Adam's explicit R1 scope authorization (DEC-068) and standing autonomous execution instruction. The design does not supersede the existing queue topology or alter PR base branches.


### DEC-075 — Prepared Owning Sample Asset Implementation

**Status:** Approved implementation of DEC-074 under the owner's standing R1 delegation.  
**Date:** 2026-12-22  
**Owner:** Adam

**Decision and implementation boundary:**
- Add a non-copyable, non-movable `PreparedSampleAsset` that owns one or two planar `std::vector<float>` channels. The asset is created in a preparation context and is intended to be transferred by a nothrow-movable owning handle such as `std::unique_ptr`.
- Provide explicit mono and stereo factories. Factories reject empty extents, unequal stereo extents and non-finite PCM before returning a publishable owner.
- Expose a constant-time immutable borrowed `SampleBufferView`. The view does not own or extend the asset lifetime; callers must keep the generation owner alive while any render code uses the view.
- Keep file decoding, I/O, resampling, normalization and asset discovery out of this increment.
- Use the existing RuntimeActivationCoordinator/SPSC ownership transfer. The asset's final destruction must occur in Housekeeping or after acknowledged Render shutdown, never during Render activation/retirement.

**Acceptance:**
- Headless tests cover mono/stereo preparation, invalid extents, NaN and both infinities, borrowed view contents, ownership publication/activation/retirement and Housekeeping reclamation.
- A selected RT allocation/deallocation guard covers Render-boundary handle moves.
- The full retirement-queue deferral path is covered by the existing coordinator tests; an asset-specific backpressure regression is required before this increment is considered fully accepted.
- Exact-head macOS Debug/Release, Linux TSan and Linux ASan/UBSan CTest jobs pass.

**Explicit exclusions:** No decoder, resampler, file format, device/framework adapter, numeric budget, sample-rate guarantee or performance claim.

**Owner authorization:** DEC-074 and the standing R1 implementation delegation.


### DEC-076 — Prepared Runtime Generation Couples PCM and Borrowing Runtime State

**Status:** Approved for incremental implementation under the owner's standing R1 engine delegation.  
**Date:** 2026-12-22  
**Owner:** Adam

**Context:** DEC-074/075 establish an owning prepared PCM asset and a borrowed immutable SampleBufferView. A runtime object such as a Sampler cursor or Granular voice may retain that view. Transferring the asset independently from the runtime state does not prove that the view cannot outlive its owner.

**Decision:**
- Introduce a non-copyable, non-movable prepared generation aggregate that owns one PreparedSampleAsset and the runtime state built from a borrowed view into that asset.
- Build the runtime state and allocate the aggregate only in the preparation context. A failed builder must yield no publishable generation.
- Publish and retire the aggregate as one nothrow-movable owning handle through the existing RuntimeActivationCoordinator; do not introduce another queue or change queue capacities.
- Declare ownership members so runtime state is destroyed before its PCM asset. The generation remains at a stable address after publication.
- Render may access the generation only while it is active. Housekeeping or post-stop teardown performs destruction after ownership transfer out of Render.
- This generic primitive is an integration boundary; concrete SamplerPlaybackCursor and GranularVoice adoption remains a separately tested follow-up.

**Acceptance:**
- Headless tests prove that runtime state can borrow the exact asset view, that one generation handle survives publication/activation/replacement/retirement, and that Housekeeping receives the old generation with its view still valid.
- Failed runtime-state preparation publishes no partial generation.
- Debug, Release, TSan and applicable ASan/UBSan CTest targets pass on the exact implementation HEAD.
- No allocation, deallocation, lock, wait, I/O or logging is added to Render; no numeric budgets or sample-rate/buffer guarantees are introduced.

**Explicit exclusions:** No concrete voice-pool redesign, decoder, resampler, new queue topology, device/framework integration, UI, plugin adapter, or performance/real-time guarantee.

**Owner authorization:** This bounded lifetime aggregate is within the owner's explicit R1 engine scope (DEC-068) and the approved prepared-asset boundary (DEC-074/075).


### DEC-077 — Scope of Agent Approval Under Standing Delegation

**Status:** Approved by owner for internal engineering decisions within DEC-068.  
**Date:** 2026-12-22  
**Owner:** Adam

**Context:** The project uses multiple agent sessions for implementation, technical direction and independent review. The owner clarified which classes of internal engineering decisions may be marked approved under the existing R1 delegation, and which decisions remain reserved for explicit owner approval.

**Decision:**

Within the existing DEC-068 scope, Claude Code may mark a decision **Approved under standing delegation** only for internal engineering work that does not change musical or user-visible behavior:
- Refactors, test additions, CI and development tooling.
- Internal memory, lifecycle and ownership plumbing, including prepared assets, queues and runtime-generation ownership.
- Performance work that preserves output (bit-identical or within already-approved tolerance-identical goldens).

Explicit owner approval is required for any decision that changes how the instrument sounds or behaves. Until that approval is recorded, its status must remain **Proposed**. This includes:
- DSP output or semantics, including interpolation, envelopes, grain scheduling, gain/mixing, pitch and loop behavior.
- Voice allocation, stealing or retirement policy.
- Parameter meaning, ranges, defaults or public IDs; persistence formats.
- Changes to R1 requirements, DEC-030-style behavior decisions or GR-MEGA reference mapping.
- Scope, framework, platform or target changes.

Existing DEC-069 through DEC-072 and DEC-074 through DEC-076 remain classified as internal-engineering decisions under this policy and may retain **Approved under standing delegation** status. Apply the same classification to future decisions; do not use this delegation to approve behavior-changing decisions.

**Explicit exclusions:** This decision does not grant release, publication, version-tag or product/scope authority. It does not waive CI, evidence, traceability or required review gates for code changes.

**Owner authorization:** Explicit owner instruction recorded in the PR #54 conversation on 2026-12-22.


### DEC-078 — Construct Borrowing Runtime State In Place

**Status:** Approved under standing delegation for internal lifetime-safety engineering.  
**Date:** 2026-12-22  
**Owner:** Adam

**Context:** Review of DEC-076 found that returning `RuntimeState` by value and moving it into `PreparedSampleGeneration` can invalidate self-referential spans/pointers. A GranularVoice may borrow grain/window arrays held by its containing runtime state; moving that state after binding leaves the voice referencing the moved-from object.

**Decision:**
- Allocate the non-movable generation owner before runtime-state construction.
- Store runtime state in an in-generation `std::optional<RuntimeState>` slot.
- The preparation builder receives the asset's borrowed SampleBufferView and a reference to that empty slot; it must emplace the state in place and bind internal borrows only after emplacement.
- Do not return runtime state by value or move it after internal references are established.
- A builder failure or empty slot returns no publishable generation.
- Runtime-state access is valid only while the generation is active on Render, or during teardown after acknowledged Render stop.

**Acceptance:**
- Headless regression constructs a self-referential GranularVoice whose grain storage and window are members of the generation-owned runtime state.
- The test renders enough to spawn a grain and verifies the generation-owned grain slot becomes active.
- Exact-head macOS Debug/Release, Linux TSan and Linux ASan/UBSan CTest pass.
- No Render-side allocation/deallocation, lock, wait, I/O or logging is introduced.

**Explicit exclusions:** No change to grain scheduling, voice allocation/retirement policy, DSP output, musical behavior, numeric budgets, queue topology, decoder, resampler or device/framework integration.

**Review origin:** H-1 finding in the PR #58 review thread, 2026-12-22. This decision authorizes the bounded internal lifetime fix; it does not substitute for independent code review.

### DEC-079 — Bind Sampler Playback Cursor to Prepared Runtime Generation

**Status:** Approved under standing delegation for internal ownership/lifetime integration.  
**Date:** 2026-12-22  
**Owner:** Adam

**Context:** DEC-076/078 establish a stable generation that owns PCM and runtime state constructed in place. The SamplerPlaybackCursor retains a borrowed SampleBufferView and must therefore be created inside that generation's stable runtime-state slot.

**Decision:**
- Add a concrete Sampler runtime-state fixture that stores the generation's borrowed SampleBufferView and constructs its SamplerPlaybackCursor during preparation.
- Keep cursor creation and all optional storage construction outside Render.
- Transfer the owning generation handle through the existing RuntimeActivationCoordinator.
- Retired cursor state remains valid until Housekeeping receives and destroys its generation; active state is reclaimed only after acknowledged Render stop.
- Do not alter interpolation, loop, envelope, voice allocation or musical behavior.

**Acceptance:**
- Headless tests render expected stereo PCM through a cursor borrowing the generation-owned asset.
- Replacement transfers the old generation to Housekeeping without invalidating its cursor view.
- Post-stop reclamation transfers the active generation out of Render before destruction.
- Exact-head Debug, Release, TSan and ASan/UBSan CTest pass.
- No Render allocation, deallocation, lock, wait, I/O or logging is introduced.

**Explicit exclusions:** No Sampler voice-pool policy change, decoder, resampler, new queue, numeric capacity/budget, sample-rate guarantee or device/framework integration.

### DEC-080 — Bind Sampler Layer and Voice Pool to Prepared Generation

**Status:** Approved under standing delegation for internal ownership/lifetime integration.  
**Date:** 2026-12-22  
**Owner:** Adam

**Context:** DEC-076/078 establish a stable generation that owns PCM and runtime state constructed in place. DEC-079 binds a SamplerPlaybackCursor to that generation, but the production SamplerLayer and its caller-owned SamplerVoice pool are still external borrowers. This internal integration slice proves that the layer's span into the voice pool and each voice's cursor borrowing the sample view share one stable owner.

**Decision:**
- Construct a runtime-state object directly in the generation-owned optional slot.
- Store the borrowed immutable SampleBufferView and a caller-capacity fixed `std::array<SamplerVoice, N>` in that state.
- Construct SamplerLayer during preparation from a span over that in-generation voice array; do not move the containing runtime state after the layer span is bound.
- Construct each SamplerPlaybackCursor on note-on from the generation-owned sample view and pass it into the existing SamplerLayer/SamplerVoice path.
- Keep all array, layer, envelope and cursor preparation outside Render. Render only uses the already-prepared voice pool and existing no-allocation Sampler code.
- Preserve existing Sampler playback and envelope semantics. This increment does not alter Loop Release behavior, note mapping, voice stealing or any other musical policy.
- Keep the existing RuntimeActivationCoordinator and ownership-transfer topology unchanged.

**Acceptance:**
- Headless tests construct the runtime state in place and statically reject a movable state type.
- Tests prove two voices can render independently and caller-supplied capacity exhaustion is deterministic.
- Tests prove stereo PCM output, note-off/release progression, voice retirement and reuse.
- Exact-head macOS Debug/Release, Linux TSan and Linux ASan/UBSan CTest must pass.
- No allocation, deallocation, lock, wait, I/O or logging is added to Render; no numeric resource budget or sample-rate/buffer guarantee is introduced.
- Documentation records the ownership and lifetime contract.

**Explicit exclusions:** No Granular changes, four-layer generation aggregation, new queue, voice stealing policy, Loop Release behavior change, decoder, resampler, device/framework/UI/plugin integration, numeric budget or release work.

**Owner authorization:** Internal engineering implementation under the standing R1 delegation and DEC-077. No merge or release authority is created by this decision.


### DEC-081 — Bind Granular Layer, Voices and Grain Storage to Prepared Generation

**Status:** Approved under standing delegation for internal ownership/lifetime integration.  
**Date:** 2026-12-22  
**Owner:** Adam

**Context:** DEC-076/078 establish a stable generation owning PCM and runtime state constructed in place. The existing GranularVoice borrows the PCM view, a grain-state span and a window span; GranularLayer borrows its voice-pool span. These borrowers must share one stable generation lifetime.

**Decision:**
- Construct a non-copyable, non-movable GranularLayerRuntimeState directly in the generation-owned optional slot.
- Allocate and size the window, per-voice grain storage and voice pool during preparation only.
- Construct each GranularVoice against its final grain-storage buffer and the generation-owned immutable PCM/window views.
- Bind GranularLayer to the completed voice pool only after the pool has reached its final storage and will no longer be structurally modified.
- Keep caller-supplied capacities; do not introduce product-wide voice/grain budgets or fixed platform guarantees.
- Preserve existing GranularVoice/GranularLayer musical and DSP behavior, note allocation policy and existing ownership-transfer topology.
- Render uses only prepared storage; allocation, resizing and destruction remain outside Render.

**Acceptance:**
- Headless tests prove generation ownership of PCM, window, per-voice grain storage, voices and layer.
- Tests cover simultaneous notes, deterministic caller-capacity rejection, grain spawning/output, note-off, envelope-idle retirement and voice-slot reuse.
- A selected allocation/deallocation guard covers Render and note-off/release.
- Exact-head macOS Debug/Release, Linux TSan and Linux ASan/UBSan CTest pass.
- No move occurs after internal spans are bound; no Render allocation, deallocation, lock, wait, I/O or logging is introduced.

**Explicit exclusions:** No four-layer aggregation, cross-generation activation policy, musical behavior change, voice stealing, new queue, numeric resource budget, sample-rate/buffer guarantee, decoder, resampler, device/framework/UI/plugin integration or release work.

**Owner authorization:** Internal engineering integration within the standing R1 delegation and DEC-077.


### DEC-082 — Four-Layer Prepared Generation Ownership

**Status:** Approved by owner for bounded internal ownership implementation.  
**Date:** 2026-12-23  
**Owner:** Adam

**Context:** PRs #62 and #63 validate concrete Sampler and Granular runtime-state lifetime patterns in separate headless fixtures. The production `FourLayerAudioEngine` remains a non-owning mixer whose `LayerEngine` entries and scratch spans are supplied by its caller. The existing per-layer generation runtime-state types are test-local, so the current evidence does not yet prove production ownership of four independent layer generations.

**Proposal:** Introduce a non-copyable, non-movable `PreparedFourLayerGeneration` as one activation handle. It owns four independently prepared layer slots, each choosing a concrete Sampler or Granular generation type. Each slot owns its PCM asset, engine-specific runtime state and voice/grain storage. The aggregate owns render scratch storage and constructs the existing non-owning `FourLayerAudioEngine` only after all target storage is final. Publish/retire the complete aggregate as one `std::unique_ptr` through the existing `RuntimeActivationCoordinator`.

**Constraints:**
- Use closed compile-time engine alternatives; do not add virtual dispatch to Render.
- All allocation, preparation, storage sizing and borrowed-pointer binding occur before publication.
- No runtime state is moved after internal spans or pointers are bound.
- Caller supplies capacities; no product-wide numeric resource budget or sample-rate/buffer guarantee is introduced.
- A failed layer preparation rejects the complete candidate; active state remains unchanged.
- Render remains free of allocation, deallocation, locks, waits, I/O and logging.
- Preserve existing DSP and musical behavior.

**Acceptance:** Four independent production layer generations support arbitrary Sampler/Granular combinations; mixed offline rendering exercises the production aggregate; replacement and retirement transfer the complete aggregate through the existing coordinator; failure atomicity and RT guards are covered; exact-head Debug, Release, TSan and ASan/UBSan CTest pass.

**Explicit exclusions:** New queue topology, device/framework/UI/plugin integration, decoder, resampler, release packaging, numeric budgets and musical behavior changes.

**Owner approval:** Adam explicitly approved the four-layer ownership composition in ChatGPT on 2026-12-25. Implementation is authorized within this exact internal lifetime/ownership scope and DEC-077. No merge, release, musical-behavior change or scope expansion authority is created.


### DEC-082 — Implementation Evidence (PR #66)

The bounded production implementation is recorded in PR #66, `R1: implement owner-approved four-layer prepared generation`.

- `include/granular/engine/prepared_four_layer_generation.hpp` adds the non-copyable/non-movable aggregate owner and caller-supplied Sampler/Granular preparation specifications.
- Four independently owned `PreparedSampleGeneration` instances keep each PCM asset and its engine-specific runtime state stable. The aggregate owns all render scratch storage and binds the existing `FourLayerAudioEngine` only after preparation is complete.
- The aggregate is a single `std::unique_ptr` activation handle and is compatible with the existing `RuntimeActivationCoordinator`; no queue topology or capacity policy is changed.
- `gs.prepared_four_layer_generation` exercises all-Sampler, all-Granular and mixed production aggregates, independent layer routing, master summation, failed-preparation atomicity, replacement, retirement, stop handoff and selected RT allocation/deallocation guards for Render and activation boundaries.
- No musical behavior, DSP policy, device/framework integration or release scope is changed.

Validation checkpoint on code SHA `f4e79fbdb5e7adb3d40c029a2974bca0296a1b14` (2026-12-28): Linux ASan/UBSan Build and all 26 CTest targets passed; Linux TSan Build and both configured ownership tests passed. macOS Debug and Release were still queued at that checkpoint. Subsequent changes add activation-boundary RT guards and this implementation record; exact-head validation must be re-established on the resulting SHA before the gate is considered complete.
