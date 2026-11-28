# Project documentation index

> **Current execution priority (owner decision, 2026-11-28): macOS Standalone only. AU/VST3 implementation and host research are deferred until the Standalone readiness gate. Existing plugin-format documents are retained as historical reference, not active work queues. See [PHASE3_STANDALONE_FIRST_EXECUTION_SCOPE.md](PHASE3_STANDALONE_FIRST_EXECUTION_SCOPE.md). DEC-004/DEC-026 product-format scope is not silently superseded.


Referenced from `CLAUDE.md` ("Maintain the project documents listed in docs/README.md").

| Document | Purpose | Status |
|---|---|---|
| [PRODUCT_VISION.md](PRODUCT_VISION.md) | Product intent, benchmark and approved R1 scope | Updated 2026-11-27 |
| [R1_PRODUCT_SPECIFICATION.md](R1_PRODUCT_SPECIFICATION.md) | Authoritative R1 product decisions and behavior | Approved product scope v1.0 |
| [GR_MEGA_FEATURE_MAP.md](GR_MEGA_FEATURE_MAP.md) | Traceable GR-MEGA 1.8.d feature inventory with evidence classes | Phase 1 draft (Issue #1) |
| [PHASE1_REFERENCE_SUMMARY.md](PHASE1_REFERENCE_SUMMARY.md) | Executive summary of the reference analysis | Phase 1 draft (Issue #1) |
| [GRANULAR_SYNTH_REQUIREMENTS.md](GRANULAR_SYNTH_REQUIREMENTS.md) | Requirements with proposed tiers and traceability | Draft v0.5 |
| [DSP_ARCHITECTURE.md](DSP_ARCHITECTURE.md) | Architecture options, RT model, framework comparison | Investigation v0.4 |
| [UI_UX_SPECIFICATION.md](UI_UX_SPECIFICATION.md) | UI/UX specification | Discovery not started (Phase 4) |
| [LIVE_PERFORMANCE_SPECIFICATION.md](LIVE_PERFORMANCE_SPECIFICATION.md) | Controller-only live-performance and R1 sequencer behavior; detailed UI/acceptance work remains later-phase | Product behavior approved v0.3; UI design pending |
| [DEVELOPMENT_ROADMAP.md](DEVELOPMENT_ROADMAP.md) | Phases, dependencies, exit criteria, milestone plan | Proposal v0.2 |
| [DECISIONS_LOG.md](DECISIONS_LOG.md) | Decision records and approval status | Living |
| [OPEN_QUESTIONS.md](OPEN_QUESTIONS.md) | Owner decisions, technical decisions, evidence gaps | Living, v1.2 |
| [R1_REQUIREMENTS_MAPPING.md](R1_REQUIREMENTS_MAPPING.md) | Initial audit mapping requirements against R1_PRODUCT_SPECIFICATION.md; findings and non-binding recommendations | Initial pass, findings addressed 2026-11-27 |
| [TESTING_STRATEGY.md](TESTING_STRATEGY.md) | Test approach and release validation | Initial principles (Phase 5) |

- PHASE3_API_SYMBOL_TRACEABILITY.md — candidate class/API-operation mapping for all 124 R1 requirements; acceptance gaps and owner gates remain explicit.
- [PHASE3_STANDALONE_DEVICE_AND_APP_LIFECYCLE_AUDIT.md](PHASE3_STANDALONE_DEVICE_AND_APP_LIFECYCLE_AUDIT.md) — Standalone app/device state machines, generation-safe audio reconfiguration, device-loss/privacy behavior, project save/autosave/recovery transactions and DEC-025/DEC-042 acceptance fixtures; proposal only, no API/framework selected or tests executed.\n- [PHASE5_TEST_DESIGN_BACKLOG.md](PHASE5_TEST_DESIGN_BACKLOG.md) — 71 R1 requirements still needing explicit acceptance/test links or cross-cutting rationale; planning only, no thresholds or test IDs assigned.
- [PHASE3_MEMORY_ADMISSION_AND_RENDER_CAPACITY_AUDIT.md](PHASE3_MEMORY_ADMISSION_AND_RENDER_CAPACITY_AUDIT.md) — AU/VST3/Standalone maximum-block capacity, transient scratch accounting, physical-input versus per-layer source routing, and validation obligations; proposal only, no budgets or benchmarks.
- [PHASE3_HOST_CAPABILITY_EVIDENCE_MATRIX.md](PHASE3_HOST_CAPABILITY_EVIDENCE_MATRIX.md) — official Logic/Live/Bitwig/REAPER host evidence for AU/VST3 multi-output and live-input routing; evidence gaps and prototype exit criteria, not certification.
- [PHASE3_AU_COMPONENT_STRATEGY_AUDIT.md](PHASE3_AU_COMPONENT_STRATEGY_AUDIT.md) — evidence-based `aumu`/`aufm` trade-off, full-band live-input and MIDI/MPE host-test gates; recommendation only, no AU subtype selected.
- [PHASE3_VST3_INSTRUMENT_COMPONENT_AUDIT.md](PHASE3_VST3_INSTRUMENT_COMPONENT_AUDIT.md) — VST3 instrument category, processor/controller split, event/live-audio buses, five outputs, MPE Note Expression and host-validation gates; recommendation only, no category or bus type selected.
- [PHASE3_CROSS_FORMAT_EVENT_TRANSPORT_PARITY_AUDIT.md](PHASE3_CROSS_FORMAT_EVENT_TRANSPORT_PARITY_AUDIT.md) — AU/VST3/Standalone event timestamps, automation curves, MPE note identity, transport validity and loop-discontinuity parity; proposal and test design only.
- [PHASE3_VST3_HOST_CAPABILITY_MATRIX.md](PHASE3_VST3_HOST_CAPABILITY_MATRIX.md) — host-by-host VST3 evidence for instrument discovery, raw live input, MPE, five stereo outputs, bus activation and session persistence; evidence map only, no host certified.


- [PHASE3_MPE_NOTE_IDENTITY_AND_LIFECYCLE_AUDIT.md](PHASE3_MPE_NOTE_IDENTITY_AND_LIFECYCLE_AUDIT.md) — AU cable/member-channel versus VST3 noteId lifecycle, per-note expression mapping, bounded identity ownership and AR-03…AR-05 review gates; proposal only, no final matching or type mapping selected.
- [PHASE3_MPE_HOST_COMPATIBILITY_EVIDENCE_AUDIT.md](PHASE3_MPE_HOST_COMPATIBILITY_EVIDENCE_AUDIT.md) — official Logic/Live/Bitwig/REAPER MPE host evidence, distinguishing channelized MIDI 1.0 MPE from VST3 Note Expression; evidence map and Phase 5 fixtures only, no host certified.

- [PHASE3_MPE_EVENT_NORMALIZATION_AND_LIFECYCLE_FIXTURES.md](PHASE3_MPE_EVENT_NORMALIZATION_AND_LIFECYCLE_FIXTURES.md) — deterministic AU/VST3/Standalone MPE ingress, identity, expression, fan-out, release, channel-reuse and overload fixtures; Phase 5 test design only, with AR-03…AR-05 and host evidence gates open.
- [PHASE3_MPE_RESET_STATE_RESTORE_AND_HOST_LIFECYCLE_AUDIT.md](PHASE3_MPE_RESET_STATE_RESTORE_AND_HOST_LIFECYCLE_AUDIT.md) — distinguishes MIDI controller/note/sound reset, host render reset and persistent state restore; documents DEC-025/DEC-042 persistence, MPE generations and AR-06 owner gate.


- [PHASE3_CROSS_HOST_STATE_RESTORE_AND_RESET_EVIDENCE_MATRIX.md](PHASE3_CROSS_HOST_STATE_RESTORE_AND_RESET_EVIDENCE_MATRIX.md) — official Logic/Live/Bitwig/REAPER state-save, preset/reset and process-reload evidence; separates host documentation from AU/VST3 API contracts, DEC-025/DEC-042 payload tests, AR-06 alternatives and unverified bus/callback behavior. Evidence map only; no host certified.

- [PHASE3_STATE_CONTAINER_AND_MIGRATION_AUDIT.md](PHASE3_STATE_CONTAINER_AND_MIGRATION_AUDIT.md) — Q-T15 proposal for a versioned manifest/binary-chunk envelope, AU/VST3 host-stream boundaries, interrupted-save semantics, schema migration, corruption handling and peak memory admission; recommendation only, no final format/codec/size limit approved.

- [PHASE3_AU_VST3_HOST_PERSISTENCE_FEASIBILITY_AUDIT.md](PHASE3_AU_VST3_HOST_PERSISTENCE_FEASIBILITY_AUDIT.md) — separates AU dictionary state and VST3 IBStream contracts from Logic/Live/Bitwig/REAPER evidence; records Ableton's opaque binary state block, host-process and memory implications, and Phase 5 payload fixtures. Evidence and test design only; no host certified or size/deadline approved.
- [PHASE3_STATE_IO_SCHEDULING_AND_PEAK_MEMORY_ADMISSION_AUDIT.md](PHASE3_STATE_IO_SCHEDULING_AND_PEAK_MEMORY_ADMISSION_AUDIT.md) — bounded state-save scheduling, committed-frame capture watermarks, rolling-recording retention leases, AU/VST3 callback constraints, cancellation and unified peak-memory admission; proposal and Phase 5 fixtures only, no host prototype or numeric budget.

- [PHASE3_CROSS_HOST_STATE_CALLBACK_AND_SNAPSHOT_FRESHNESS_EVIDENCE_MATRIX.md](PHASE3_CROSS_HOST_STATE_CALLBACK_AND_SNAPSHOT_FRESHNESS_EVIDENCE_MATRIX.md) — separates AU/VST3 API thread annotations from Logic/Live/Bitwig/REAPER host evidence; defines coherent multi-source capture freshness, AU nil and VST3 result failure gates, and Phase 5 callback fixtures. Evidence/test design only; no host prototype or certification.

- [PHASE3_AU_STATE_FAILURE_SIGNALLING_AND_DEC025_COMPATIBILITY_AUDIT.md](PHASE3_AU_STATE_FAILURE_SIGNALLING_AND_DEC025_COMPATIBILITY_AUDIT.md) — distinguishes AUv3 nullable state dictionaries from AUv2 OSStatus, documents ClassInfoFromDocument restore fallback, CF-object ownership, DEC-025 failure constraints and unverified Logic/Live/REAPER save outcomes. Research and Phase 5 fixtures only; no host certified.

- [PHASE3_CROSS_HOST_AU_SAVE_RESTORE_FAILURE_EVIDENCE_PROTOCOL.md](PHASE3_CROSS_HOST_AU_SAVE_RESTORE_FAILURE_EVIDENCE_PROTOCOL.md) — reproducible AU save/restore failure evidence protocol for Logic Pro, Ableton Live and REAPER; separates API/documentation facts from observed host outcomes and defines DEC-025/DEC-042 payload oracles. Documentation/test design only; no host prototype or certification.

- [PHASE3_VST3_STATE_FAILURE_PROPAGATION_EVIDENCE_PROTOCOL.md](PHASE3_VST3_STATE_FAILURE_PROPAGATION_EVIDENCE_PROTOCOL.md) — reproducible VST3 component/controller and IBStream failure protocol for Ableton Live, Bitwig Studio and REAPER; separates API results, stream progress, host save outcome and DEC-025/DEC-042 payload oracles. Documentation/test design only; no host certified or prototype authorized.



- [PHASE3_VST3_DIRTY_STATE_NOTIFICATION_AND_SAVE_TRIGGER_AUDIT.md](PHASE3_VST3_DIRTY_STATE_NOTIFICATION_AND_SAVE_TRIGGER_AUDIT.md) — optional VST3 IComponentHandler2::setDirty semantics, UI-thread/Connected and generation-coalescing contract, save-race handling, host evidence gaps and Phase 5 fixtures; documentation only, no host certified.

- [PHASE3_AU_NON_PARAMETER_DIRTY_STATE_NOTIFICATION_FEASIBILITY_AUDIT.md](PHASE3_AU_NON_PARAMETER_DIRTY_STATE_NOTIFICATION_FEASIBILITY_AUDIT.md) — evaluates the absence of a documented AU equivalent to VST3 IComponentHandler2::setDirty for non-parameter recording/Freeze mutations; separates fullState serialization, parameter observers/KVO and render observers; defines internal persisted-generation tracking and host-prototype acceptance oracles. Documentation only; no AU host certified or workaround approved.
