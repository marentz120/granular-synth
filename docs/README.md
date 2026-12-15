# Project documentation index

> **Current execution priority (owner decision, 2026-11-28): macOS Standalone only. AU/VST3 implementation and host research are deferred until the Standalone readiness gate. Existing plugin-format documents are retained as historical reference, not active work queues. See [PHASE3_STANDALONE_FIRST_EXECUTION_SCOPE.md](PHASE3_STANDALONE_FIRST_EXECUTION_SCOPE.md). DEC-004/DEC-026 product-format scope is not silently superseded.

Referenced from `CLAUDE.md` ("Maintain the project documents listed in docs/README.md").

| Document | Purpose | Status |
|---|---|---|
| [PHASE3_OWNER_DECISION_RECEIPT_PACKET.md](PHASE3_OWNER_DECISION_RECEIPT_PACKET.md) | Consolidated owner receipt templates for Q-P03/Q-L04/Q-T03/Q-P10/Q-T12/AC-AUD-028 and multiple-open-document policy; no decisions preselected | Prepared 2026-12-02; owner approval pending |
- [PHASE3_QT17_PUBLIC_API_CONTRACT_EVIDENCE_ACQUISITION.md](PHASE3_QT17_PUBLIC_API_CONTRACT_EVIDENCE_ACQUISITION.md) — Apple public-API evidence for Core Audio IOProc/listener, Core MIDI receive/disconnect and AudioConverter callback/disposal; documents only stated semantics and does not claim an in-flight drain or select an API.
| [PHASE3_QT17_AUDIO_SUPPORT_PROMISE_RECEIPT_AND_EVIDENCE_BOUNDARY.md](PHASE3_QT17_AUDIO_SUPPORT_PROMISE_RECEIPT_AND_EVIDENCE_BOUNDARY.md) | Q-T17 owner receipt fields, negotiated-device invariants, evidence matrix and non-transitivity rules; no support values or hardware authorization selected | Decision preparation only; Q-T17 remains OPEN |
| [PHASE3_OWNER_RECEIPT_TO_GATE_DEPENDENCY_COVERAGE_AUDIT.md](PHASE3_OWNER_RECEIPT_TO_GATE_DEPENDENCY_COVERAGE_AUDIT.md) | Crosswalk of OD-01…OD-07 receipts to controlling gate dependencies; identifies separately open Q-T17, AR-06 and Q-T01 predecessors | Documentary audit only; no decisions closed |
| [PHASE3_CURRENT_SOURCE_REVISION_PINNING_SNAPSHOT.md](PHASE3_CURRENT_SOURCE_REVISION_PINNING_SNAPSHOT.md) | Per-file source blob identities for the Phase 3 evidence baseline; not an atomic commit snapshot or approval | Documentary provenance only |

| [PRODUCT_VISION.md](PRODUCT_VISION.md) | Product intent, benchmark and approved R1 scope | Updated 2026-11-27 |
| [R1_PRODUCT_SPECIFICATION.md](R1_PRODUCT_SPECIFICATION.md) | Authoritative R1 product decisions and behavior | Approved product scope v1.0 |
| [GR_MEGA_FEATURE_MAP.md](GR_MEGA_FEATURE_MAP.md) | Traceable GR-MEGA 1.8.d feature inventory with evidence classes | Phase 1 draft (Issue #1) |
| [PHASE1_REFERENCE_SUMMARY.md](PHASE1_REFERENCE_SUMMARY.md) | Executive summary of the reference analysis | Phase 1 draft (Issue #1) |
| [GRANULAR_SYNTH_REQUIREMENTS.md](GRANULAR_SYNTH_REQUIREMENTS.md) | Canonical requirement inventory on this branch (168 rows; 124 R1) | v1.1; CR-001 proposal in PR #13 is separate and not merged into this branch |
| [DSP_ARCHITECTURE.md](DSP_ARCHITECTURE.md) | Architecture options, RT model, framework comparison | Investigation v0.4 |
| [UI_UX_SPECIFICATION.md](UI_UX_SPECIFICATION.md) | UI/UX specification | Discovery not started (Phase 4) |
| [LIVE_PERFORMANCE_SPECIFICATION.md](LIVE_PERFORMANCE_SPECIFICATION.md) | Controller-only live-performance and R1 sequencer behavior; detailed UI/acceptance work remains later-phase | Product behavior approved v0.3; UI design pending |
| [DEVELOPMENT_ROADMAP.md](DEVELOPMENT_ROADMAP.md) | Phases, dependencies, exit criteria, milestone plan | Proposal v1.7 |
| [DECISIONS_LOG.md](DECISIONS_LOG.md) | Decision records and approval status | Living |
| [IMPLEMENTATION_STATUS.md](IMPLEMENTATION_STATUS.md) | Current implementation scope, PR evidence and owner-gated next increment | Snapshot 2026-12-15 |
| [OPEN_QUESTIONS.md](OPEN_QUESTIONS.md) | Owner decisions, technical decisions, evidence gaps | Living, v1.5 |
| [R1_REQUIREMENTS_MAPPING.md](R1_REQUIREMENTS_MAPPING.md) | Initial audit mapping requirements against R1_PRODUCT_SPECIFICATION.md; findings and non-binding recommendations | Initial pass, findings addressed 2026-11-27 |
| [R1_ACCEPTANCE_CRITERIA.md](R1_ACCEPTANCE_CRITERIA.md) | Product-level acceptance criteria for all 124 R1 requirements; 121 direct AC rows + 3 release-gate-only NFRs | Coverage complete; execution pending |
| [TESTING_STRATEGY.md](TESTING_STRATEGY.md) | Test approach and release validation | Initial principles (Phase 5) |

## Active Phase 3 — Standalone

- [PHASE3_IMMUTABLE_SOURCE_PINNED_ACQUISITION_BASELINE_2026-12-03.md](PHASE3_IMMUTABLE_SOURCE_PINNED_ACQUISITION_BASELINE_2026-12-03.md) — 14 source files re-fetched at exact PR #6 HEAD `47b7409ef6570fda53619bede05b53d17e490763`; immutable documentary provenance only, not EVID claim acceptance.

- [PHASE3_SOURCE_REVISION_DELTA_AND_ACQUISITION_READINESS_RECONCILIATION.md](PHASE3_SOURCE_REVISION_DELTA_AND_ACQUISITION_READINESS_RECONCILIATION.md) — compares the 2026-12-02 commit-pinned evidence baseline with 2026-12-03 per-file branch-ref observations; explicitly non-atomic and not admissible as a claim-acquisition snapshot.

- [PHASE3_CURRENT_IMPLEMENTATION_LINEAGE_AND_EVIDENCE_RECONCILIATION.md](PHASE3_CURRENT_IMPLEMENTATION_LINEAGE_AND_EVIDENCE_RECONCILIATION.md) — reconciles live PR #6/#7/#10/#18 metadata, corrects the SYNC-01 ancestry interpretation, and separates PR-authored/local verification claims from current GitHub status evidence; documentary only, no branch operation or gate closure.

- [PHASE3_A0_AUTHORIZATION_AND_EVIDENCE_BOUNDARY_RECONCILIATION.md](PHASE3_A0_AUTHORIZATION_AND_EVIDENCE_BOUNDARY_RECONCILIATION.md) — reconciles the explicit A0-only owner authorization on PR #6 with PR #7 ancestry and reported CI evidence; records the clang-format failure and the hard stop before A1. Documentary audit; no later milestone authorized.

- [PHASE3_CURRENT_PR_TOPOLOGY_AND_EVIDENCE_HANDOFF.md](PHASE3_CURRENT_PR_TOPOLOGY_AND_EVIDENCE_HANDOFF.md) — live PR #6/#7/#10/#18 topology and evidence boundary; distinguishes the SYNC-01 artifact in PR #10 from a merge into the active Phase 3 line, and identifies the next source-symbol audit.
- [PHASE3_RENDERCAPACITY_IMPLEMENTATION_TO_ADMISSION_CONTRACT_CROSSWALK.md](PHASE3_RENDERCAPACITY_IMPLEMENTATION_TO_ADMISSION_CONTRACT_CROSSWALK.md) — source-level evidence crosswalk for PR #18 RenderCapacity/ProcessBlockView; separates local frame/generation validation from global reservation, materialization, ownership and quiescence proof. Documentary only; no readiness gate closed.

- [PHASE3_RESOURCE_COORDINATOR_AND_RETIREMENT_SOURCE_SYMBOL_AUDIT.md](PHASE3_RESOURCE_COORDINATOR_AND_RETIREMENT_SOURCE_SYMBOL_AUDIT.md) — PR #18 source-symbol evidence for the implementation/admission gap, plus exact PR #13 requirements-head reconciliation (172 unique rows; stale 168-row historical prose identified); documentary only, no gate closure.
- [PHASE3_ADMISSION_CONTRACT_DEPENDENCY_AND_INTERFACE_SPECIFICATION.md](PHASE3_ADMISSION_CONTRACT_DEPENDENCY_AND_INTERFACE_SPECIFICATION.md) — dependency-ordered root/child admission and PRE-BND-to-IF contracts; clarifies PRE-BND-08 as non-RT dispatch only, not authorization for optional RT render workers; proposal only, no API or implementation approval.

- [PHASE3_STANDALONE_FIRST_EXECUTION_SCOPE.md](PHASE3_STANDALONE_FIRST_EXECUTION_SCOPE.md) — DEC-043 active execution boundary.
- [PHASE3_D1_CANDIDATE_DOMAIN_HANDOFF_ACCEPTANCE_LEDGER.md](PHASE3_D1_CANDIDATE_DOMAIN_HANDOFF_ACCEPTANCE_LEDGER.md) — field-level D1→D2 acceptance predicate for Q-T05/Q-T06/Q-T12/Q-T15; identifies partial evidence and blocks handoff until source-pinned domain fields reconcile.

- [PHASE3_D1_CANDIDATE_DOMAIN_CONTRACT_CONSOLIDATION.md](PHASE3_D1_CANDIDATE_DOMAIN_CONTRACT_CONSOLIDATION.md) — reconciles Q-T05 sample residency, Q-T06 immutable table versions, Q-T12 parameter semantics and Q-T15 Standalone persistence across shared identities, lifetimes, interfaces and Q-T07 overlap obligations; proposal only, no decisions, capacities or gates closed.
- [PHASE3_D1_DOMAIN_RESOURCE_VECTOR_SYMBOLIC_INSTANTIATION.md](PHASE3_D1_DOMAIN_RESOURCE_VECTOR_SYMBOLIC_INSTANTIATION.md) — instantiates the existing Global Reservation Vector across Q-T05/Q-T06/Q-T12/Q-T15, separating physical bytes, non-byte capacity, ownership records and release predicates; symbolic only, no numeric maxima or gate closure.
- [PHASE3_STANDALONE_DEVICE_AND_APP_LIFECYCLE_AUDIT.md](PHASE3_STANDALONE_DEVICE_AND_APP_LIFECYCLE_AUDIT.md) — application/document lifecycle, generation-safe device reconfiguration, device-loss/privacy behavior and initial save/autosave/recovery fixtures.
- [PHASE3_STANDALONE_PROJECT_PERSISTENCE_AND_RECOVERY_AUDIT.md](PHASE3_STANDALONE_PROJECT_PERSISTENCE_AND_RECOVERY_AUDIT.md) — Standalone project container recommendation, DEC-025/042 payload inventory, generation-consistent snapshot, atomic-save candidate, autosave/recovery, migration, asset relink/collect, failure matrix and 15 persistence fixtures; proposal only, no format implementation or durability claim.
- [PHASE3_STANDALONE_MIDI_DEVICE_AND_TRANSPORT_LIFECYCLE_AUDIT.md](PHASE3_STANDALONE_MIDI_DEVICE_AND_TRANSPORT_LIFECYCLE_AUDIT.md) — MIDI endpoint identity/selection/reconnect, per-producer bounded ingress queues, SPSC/MPSC selection gates, single-authority Internal/MIDI Clock/Link transport, DEC-039 clock loss, controller-only workflow and 31 Standalone acceptance fixtures including queue-memory admission; proposal only, no API/hardware test or timing thresholds.
- [PHASE3_STANDALONE_FRAMEWORK_AND_MACOS_TARGET_DECISION_BRIEF.md](PHASE3_STANDALONE_FRAMEWORK_AND_MACOS_TARGET_DECISION_BRIEF.md) — DEC-043-aligned comparison of JUCE Standalone vs native macOS shell, framework-free engine boundary, macOS/Universal 2 target gates, licence and implementation-spike evidence; recommendation only, no framework or deployment target approved.
- [PHASE3_STANDALONE_AUDIO_RATE_DECODE_AND_RESOURCE_ADMISSION_AUDIT.md](PHASE3_STANDALONE_AUDIO_RATE_DECODE_AND_RESOURCE_ADMISSION_AUDIT.md) — Q-T04/Q-T07/Q-T16/Q-T17 Standalone contracts for native-rate sample playback, AudioToolbox decode, negotiated device rates/buffers, deterministic grain admission, memory arithmetic and 26 planned acceptance fixtures; no numeric budget or tests approved.
- [PHASE3_STANDALONE_PARAMETER_REGISTRY_AND_STATE_CONTRACT_AUDIT.md](PHASE3_STANDALONE_PARAMETER_REGISTRY_AND_STATE_CONTRACT_AUDIT.md) — DEC-043-scoped canonical string-ID registry, immutable descriptors, real-time update ownership, MIDI Learn identity, preset migration and 15 planned validation fixtures; numeric host IDs/automation remain deferred.
- [PHASE3_R1_PARAMETER_FAMILY_INVENTORY_AND_QT12_COMPLETENESS_AUDIT.md](PHASE3_R1_PARAMETER_FAMILY_INVENTORY_AND_QT12_COMPLETENESS_AUDIT.md) — R1 parameter-family reconciliation across granular, sampler, voice, modulation, sequencer, recording and FX; known ranges vs OPEN metadata, cardinality and PREG-01…15 design fixtures.
- [PHASE3_R1_PARAMETER_DESCRIPTOR_MANIFEST_CANDIDATE.md](PHASE3_R1_PARAMETER_DESCRIPTOR_MANIFEST_CANDIDATE.md) — 219 numbered entries (218 parameter candidates + one controller alias), independent eligibility classifications and expansion formulas; not an approved registry or final count.
- [PHASE3_QT12_SAMPLER_AND_CROSS_ENGINE_ALIAS_RECONCILIATION.md](PHASE3_QT12_SAMPLER_AND_CROSS_ENGINE_ALIAS_RECONCILIATION.md) — source-based distinction of Sampler per-note controls, shared Direction/Scan semantics and unresolved parameter aliases; candidate-only, no canonical IDs approved.
- [PHASE3_QT12_PERFORMANCE_POSITION_AND_SPATIAL_SCOPE_AUDIT.md](PHASE3_QT12_PERFORMANCE_POSITION_AND_SPATIAL_SCOPE_AUDIT.md) — separates Granular source Position, Scan, per-grain Pan and XY modulation; identifies the controller alias and owner-gated Sampler Position mapping.
- [PHASE3_STANDALONE_CONTROLLER_ACTION_MAPPING_AUDIT.md](PHASE3_STANDALONE_CONTROLLER_ACTION_MAPPING_AUDIT.md) — DEC-016/021 operation-to-parameter/command/protocol map, real-time dispatch boundary and 15 planned controller-only validation fixtures; no physical MIDI assignments.
- [PHASE3_STANDALONE_ARCHITECTURE_READINESS_GATE.md](PHASE3_STANDALONE_ARCHITECTURE_READINESS_GATE.md) — consolidated SG-00…SG-11 Standalone Phase 3 exit gates, objective closure criteria, current evidence states and stop/go policy.
- [PHASE3_STANDALONE_CLOSURE_DOSSIER.md](PHASE3_STANDALONE_CLOSURE_DOSSIER.md) — final Q-T01…Q-T17 recommendation matrix, owner/legal gates, parameter-registry closure checklist, evidence requirements and exact design-complete/verified exit rules.
- [PHASE3_STANDALONE_GATE_DEPENDENCY_AND_OWNER_DECISION_SEQUENCING_MATRIX.md](PHASE3_STANDALONE_GATE_DEPENDENCY_AND_OWNER_DECISION_SEQUENCING_MATRIX.md) — hard/evidence predecessors, owner/legal decisions, separate authorization gates and critical-path order for Q-T01…Q-T17 and SG-00…SG-11; planning only, no gate closure.
- [PHASE3_API_SYMBOL_TRACEABILITY.md](PHASE3_API_SYMBOL_TRACEABILITY.md) — candidate class/API-operation mapping for all 124 R1 requirements; acceptance-link coverage is complete, while technical owner gates remain explicit.
- [PHASE3_ARCHITECTURE_TRACEABILITY.md](PHASE3_ARCHITECTURE_TRACEABILITY.md) — 124/124 R1 requirement-to-module/interface and acceptance/release-gate mapping.
- [PHASE3_ARCHITECTURE_COMPLETION_AUDIT.md](PHASE3_ARCHITECTURE_COMPLETION_AUDIT.md) — consolidated Phase 3 architecture assessment and historical audit trail.
- [PHASE5_TEST_DESIGN_BACKLOG.md](PHASE5_TEST_DESIGN_BACKLOG.md) — 124/124 R1 requirements linked to acceptance/release gates; Phase 5 fixture execution remains pending.

## Supporting Phase 3 architecture and evidence

- [PHASE3_MEMORY_ADMISSION_AND_RENDER_CAPACITY_AUDIT.md](PHASE3_MEMORY_ADMISSION_AND_RENDER_CAPACITY_AUDIT.md) — memory admission for prepared render capacity, state-I/O peaks and Standalone MIDI ingress queues; numeric budgets and benchmarks remain open.
- [PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md](PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md) — proposed serialized non-RT admission authority, atomic multi-category reservations, generation-bound retention leases, writable-page and retirement-credit accounting, status ownership and RES-ADM-01…35; no implementation or numeric budget.
- [PHASE3_RESERVATION_ENFORCED_MATERIALIZATION_AUDIT.md](PHASE3_RESERVATION_ENFORCED_MATERIALIZATION_AUDIT.md) — pre-allocation permits for project-owned sample/state/recording/Freeze materialization, bounded growth/extension, transient old+new peak and opaque decoder-workspace evidence boundary; RES-MAT-01…08 planned only.
- [PHASE3_MATERIALIZATION_PERMIT_LIFECYCLE_AND_IDEMPOTENT_ACCOUNTING_AUDIT.md](PHASE3_MATERIALIZATION_PERMIT_LIFECYCLE_AND_IDEMPOTENT_ACCOUNTING_AUDIT.md) — single-use generation-bound permit states, replay-safe issue/claim/materialize/fail/revoke/extend/cancel/release, OutcomeUnknown handling, root-envelope conservation and separate allocation disposal lifecycle; proposed only, no token ABI or implementation; RES-MAT-09…17 planned only.
- [PHASE3_BOUNDED_PERMIT_AND_COMPLETION_RECORD_CAPACITY_PROOF.md](PHASE3_BOUNDED_PERMIT_AND_COMPLETION_RECORD_CAPACITY_PROOF.md) — symbolic root/permit/idempotency/attempt/allocation/completion/disposal record maxima, replay-compaction prerequisites and fail-closed capacity rules; conditional proof only, no numeric capacities or implementation; RES-MAT-18…27 planned only.
- [PHASE3_CAPACITY_EVIDENCE_AND_ENFORCEMENT_MATRIX.md](PHASE3_CAPACITY_EVIDENCE_AND_ENFORCEMENT_MATRIX.md) — Standalone domain-by-domain evidence source, pre-boundary enforcement point, fail-closed behavior and RES-CAP-01…10 fixture crosswalk; symbolic only, no numeric caps or implementation.

- [PHASE3_REPLAY_COMPACTION_AND_GENERATION_FENCING_AUDIT.md](PHASE3_REPLAY_COMPACTION_AND_GENERATION_FENCING_AUDIT.md) — bounded replay namespaces/windows, contiguous consumed-result watermarks, non-reused producer epochs, stale-result rejection and persistent disposal handoff; conditional proposal only, no TTL, numeric window or implementation.
- [PHASE3_INTERFACE_CONTRACTS.md](PHASE3_INTERFACE_CONTRACTS.md) — cross-module IF-01…IF-12 contracts.
- [PHASE3_API_AND_SIGNAL_FLOW_SPECIFICATION.md](PHASE3_API_AND_SIGNAL_FLOW_SPECIFICATION.md) — framework-independent service boundaries, candidate APIs and signal-flow proposal.
- [SAMPLE_AND_STATE_LIFECYCLE_SPECIFICATION.md](SAMPLE_AND_STATE_LIFECYCLE_SPECIFICATION.md) — sample, recording, Freeze and generic state lifecycle; host-specific addenda are historical/deferred for active Standalone execution.
- [THREADING_AND_OWNERSHIP_SPECIFICATION.md](THREADING_AND_OWNERSHIP_SPECIFICATION.md) — thread, queue, lifetime and real-time ownership rules.
- [PHASE3_ARCHITECTURE_DECISION_REGISTER.md](PHASE3_ARCHITECTURE_DECISION_REGISTER.md) — open architecture decisions and proposed resolutions.

- [PHASE3_BOUNDED_RETIREMENT_AND_COMPLETION_CAPACITY_PROOF.md](PHASE3_BOUNDED_RETIREMENT_AND_COMPLETION_CAPACITY_PROOF.md) — Standalone producer/reader inventory and conditional symbolic proof for retirement tickets, handoff destinations and bounded completion capacity; numeric maxima and liveness remain open.

- [PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md](PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md) — Standalone root/child transaction model, product-cardinality versus concurrency distinction, required recording/Freeze/save/device/MIDI overlap scenarios, domain/reader maximum register and RES-ADM-26…35; symbolic only, no numeric caps or implementation.

- [PHASE3_REPLAY_COMPACTION_AND_GENERATION_FENCING_AUDIT.md](PHASE3_REPLAY_COMPACTION_AND_GENERATION_FENCING_AUDIT.md) — bounded replay namespaces, contiguous safe compaction watermarks and generation fencing; symbolic only.
- [PHASE3_REPLAY_NAMESPACE_CAPACITY_AND_WORKER_TERMINATION_PROOF.md](PHASE3_REPLAY_NAMESPACE_CAPACITY_AND_WORKER_TERMINATION_PROOF.md) — separates worker execution termination, side-effect closure, completion-writer fencing, result consumption and producer retry closure; conditional capacity proof and planned RES-WORK fixtures.

- [PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md](PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md) — Standalone inventory of loader/analysis, restore, save/copy, Freeze, device, MIDI, retirement and shutdown boundaries; separates worker termination from writer fencing, reader quiescence and callback-producer/audio-consumer quiescence; RES-FENCE-01…13 planned only, no executor/API or numeric capacities selected.


- [PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md](PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md) — Standalone executor cancellation/drain and Core Audio/Core MIDI/AudioToolbox callback-quiescence evidence; API semantics are classified without selecting an executor or platform API; RES-QUIESCE-01…15 planned only.
- [PHASE3_CALLBACK_REGISTRATION_ROLLOVER_AND_RECLAMATION_COMPOSITION_AUDIT.md](PHASE3_CALLBACK_REGISTRATION_ROLLOVER_AND_RECLAMATION_COMPOSITION_AUDIT.md) — composes registration rollover, callback seal/anchor/payload lifetime, consumer/reader drains, completion fencing and coexistence capacity into one Standalone predecessor-to-successor lifecycle; documentary contract only, no API, capacity or gate approval.

- [PHASE3_CALLBACK_CONTEXT_RECLAMATION_PROTOCOL_AND_TEST_ORACLE.md](PHASE3_CALLBACK_CONTEXT_RECLAMATION_PROTOCOL_AND_TEST_ORACLE.md) — separates stable callback Dispatch Anchor from reclaimable Payload Context; defines linearizable acquire/seal, independent anchor/payload/consumer/reader drains, fail-closed retention and RES-CTX-01…14 planned oracle fixtures only.
- [PHASE3_PER_DOMAIN_CALLBACK_ADMISSION_AND_SEAL_BOUNDARY_MATRIX.md](PHASE3_PER_DOMAIN_CALLBACK_ADMISSION_AND_SEAL_BOUNDARY_MATRIX.md) — DEC-043 Standalone matrix for Core Audio IOProc, Core Audio property listeners, Core MIDI receive blocks and AudioConverter input callbacks; separates source stop, external no-future-entry, in-flight return, consumer/reader drain and active-call closure; RES-DOMAIN-01…12 planned only, no API/fallback/capacity selected.
- [PHASE3_CALLBACK_FAILURE_TIMEOUT_AND_QUARANTINE_RECOVERY_STATE_MACHINE.md](PHASE3_CALLBACK_FAILURE_TIMEOUT_AND_QUARANTINE_RECOVERY_STATE_MACHINE.md) — Standalone fail-closed lifecycle for stop/fence/drain/worker/disposal failures; timeout is not release evidence, same-generation late evidence only, pre-reserved quarantine retention and 12 planned RES-QUAR fixtures; no retry policy or numeric capacity selected.
- [PHASE3_STANDALONE_SHUTDOWN_DEPENDENCY_GRAPH_AND_STATUS_PROPAGATION.md](PHASE3_STANDALONE_SHUTDOWN_DEPENDENCY_GRAPH_AND_STATUS_PROPAGATION.md) — aggregate Standalone shutdown DAG across admission, accepted work, Audio/MIDI callback fences, recording/Freeze, DEC-025/042 persistence, readers, retirement and ledger close; bounded close-scope capacity and owner-reported status vector; 18 planned RES-SHUT fixtures only, process-exit policy remains open.

- [PHASE3_CLOSE_SCOPE_CAPACITY_INVENTORY_AND_PRE_RESERVATION_PROOF.md](PHASE3_CLOSE_SCOPE_CAPACITY_INVENTORY_AND_PRE_RESERVATION_PROOF.md) — SD-00…SD-16 close-scope inventory, pre-reservation/overlap inequalities, fail-closed saturation rules and 12 planned RES-CLOSE fixtures; no numeric maxima or gate closure.
- [PHASE3_SHUTDOWN_RESERVATION_MANIFEST_AND_PRE_SEAL_GATE_CONTRACT.md](PHASE3_SHUTDOWN_RESERVATION_MANIFEST_AND_PRE_SEAL_GATE_CONTRACT.md) — generation-bound accepted-set/closure manifest, reservation-provenance and overlap validation, atomic SD-02 validate-and-seal gate, and 12 planned RES-MAN fixtures; no new pool, numeric maximum or gate closure.
- [PHASE3_RESERVATION_TO_LEDGER_RECONCILIATION_AND_OWNERSHIP_TRANSFER_PROOF.md](PHASE3_RESERVATION_TO_LEDGER_RECONCILIATION_AND_OWNERSHIP_TRANSFER_PROOF.md) — cross-lifecycle identity and byte/non-byte conservation; generation-bound Prepare/Validate/Commit/Acknowledge handoff, permit/allocation conversion, independent lease/callback/worker lifetimes and persistent-owner transfer; RES-XFER-01…14 planned only.

- [PHASE3_PER_DOMAIN_OWNERSHIP_TRANSFER_AND_PERSISTENT_RESOURCE_LIFECYCLE_MATRIX.md](PHASE3_PER_DOMAIN_OWNERSHIP_TRANSFER_AND_PERSISTENT_RESOURCE_LIFECYCLE_MATRIX.md) — applies the exact-once ResourceID/TransferID ledger proof to sample replacement, recording, Freeze, Save/Restore, device/render, MIDI, persistent assets and shutdown; RES-DOMOWN-01…16 planned only, no API/capacity/owner policy selected.

- [PHASE3_CROSS_DOMAIN_WAIT_FOR_ORDERING_AND_DEADLOCK_ANALYSIS.md](PHASE3_CROSS_DOMAIN_WAIT_FOR_ORDERING_AND_DEADLOCK_ANALYSIS.md) — Standalone wait-for graph semantics, no-hold-and-wait ordering, cross-domain overlap/deadlock review and 16 planned RES-WFG fixtures; structural proposal only, no executor/lock/capacity or liveness claim selected.

- [PHASE3_BOUNDED_COMPLETION_CHANNELS_STATUS_PROPAGATION_AND_STARVATION_ANALYSIS.md](PHASE3_BOUNDED_COMPLETION_CHANNELS_STATUS_PROPAGATION_AND_STARVATION_ANALYSIS.md) — separates immutable terminal outcomes, writer fences, revisioned domain status, exact-once coordinator reconciliation and diagnostic telemetry; defines pre-reserved bounded destinations, fail-closed saturation and starvation evidence; RES-COMP-01…16 planned only, no scheduler/capacity/liveness claim selected.

- [PHASE3_PER_DOMAIN_COMPLETION_PRODUCER_CONSUMER_AND_CAPACITY_RECONCILIATION_MATRIX.md](PHASE3_PER_DOMAIN_COMPLETION_PRODUCER_CONSUMER_AND_CAPACITY_RECONCILIATION_MATRIX.md) — Standalone per-domain terminal producer/consumer, ledger/status owner, independent fence and release predicates; reconciles Cap_term/Cap_recon/Cap_status/Cap_life with existing worker, publication, retirement, lease and replay symbols; RES-PCC-01…12 planned only, all maxima and implementation evidence remain open.

- [PHASE3_COMPLETION_RECORD_LIFETIME_COEXISTENCE_AND_SHARED_POOL_TRANSFER_PROOF.md](PHASE3_COMPLETION_RECORD_LIFETIME_COEXISTENCE_AND_SHARED_POOL_TRANSFER_PROOF.md) — Standalone logical-obligation/physical-slot coexistence matrix, composite-record and in-place-transfer proofs, feasible-overlap capacity bound and 18 planned RES-COEX fixtures; conditional only, no numeric maxima or gate closure.

- [PHASE3_FEASIBLE_STATE_CAPACITY_ENUMERATION_AND_GLOBAL_RESERVATION_VECTOR_PROOF.md](PHASE3_FEASIBLE_STATE_CAPACITY_ENUMERATION_AND_GLOBAL_RESERVATION_VECTOR_PROOF.md) — feasible Standalone overlap-state set and complete grouped byte/non-byte reservation vector; preserves component-wise/Pareto peak accounting, opaque workspace, independent command/job/attempt/completion/retirement/status dimensions and atomic fail-closed admission; RES-GVEC-01…26 planned only, all maxima open.

- [PHASE3_GLOBAL_VECTOR_COMPONENT_COMPLETENESS_AND_NO_DOUBLE_COUNT_AUDIT.md](PHASE3_GLOBAL_VECTOR_COMPONENT_COMPLETENESS_AND_NO_DOUBLE_COUNT_AUDIT.md) — audits every canonical global-vector component against its semantic owner, evidence/enforcement source and independent release predicate; corrects the V(s) projection and defines no-double-count rules with RES-GVEC-19…26 planned only.
- [PHASE3_CAPACITY_DIMENSION_OWNERSHIP_AND_SOURCE_CLOSURE_REGISTER.md](PHASE3_CAPACITY_DIMENSION_OWNERSHIP_AND_SOURCE_CLOSURE_REGISTER.md) — assigns one primary domain contract owner, the shared Resource Coordinator, evidence class, pre-boundary enforcement and release predicate to each Standalone capacity dimension; adds 12 planned RES-CAPOWN fixtures only, with all numeric maxima and owner/API/measurement gates remaining open.

## Deferred under DEC-043 — retain as historical reference

AU/VST3 host capability matrices, component/bus strategy, plugin host persistence, host-specific dirty-state notification, host prototypes and host certification are not active Phase 3 blockers until the owner-approved Standalone readiness gate. Existing documents remain available for later resumption; they do not authorize implementation or change DEC-004/DEC-026.


- [PHASE3_PRE_BOUNDARY_ENFORCEMENT_CONTRACT_AUDIT.md](PHASE3_PRE_BOUNDARY_ENFORCEMENT_CONTRACT_AUDIT.md) — Standalone first-side-effect boundary map: atomic global reservation, domain-local pre-boundary claims, fail-closed behavior and 14 planned RES-PRE fixtures; documentary only, no API/implementation or capacity closure.

- [PHASE3_CROSS_DOMAIN_RESERVATION_IDENTITY_PROPAGATION_AUDIT.md](PHASE3_CROSS_DOMAIN_RESERVATION_IDENTITY_PROPAGATION_AUDIT.md) — DEC-043 Standalone crosswalk for canonical operation, reservation, permit, attempt, completion destination/writer, allocation, reader, producer/queue, callback, retirement/disposal, transfer and shutdown identities across all 14 pre-boundary operations; RES-IDP-01…18 planned only, no ABI/capacity/gate closure.


- [PHASE3_GENERATION_ROLLOVER_AND_STALE_MESSAGE_REJECTION_PROOF.md](PHASE3_GENERATION_ROLLOVER_AND_STALE_MESSAGE_REJECTION_PROOF.md) — Standalone successor-generation linearization, stale-new-work rejection versus late accepted-work reconciliation, independent producer/writer/callback/consumer/reader fences, replay/sequence exhaustion behavior and 16 planned RES-GEN fixtures; documentary only, no token ABI, capacity or gate closure.

- [PHASE3_PER_NAMESPACE_ROLLOVER_LINEARIZATION_AND_REUSE_GATE_MATRIX.md](PHASE3_PER_NAMESPACE_ROLLOVER_LINEARIZATION_AND_REUSE_GATE_MATRIX.md) — Standalone matrix for 12 independent namespaces: owner-specific authority linearization, stale-message disposition, old-obligation closure and physical reuse gates; 18 planned RES-RLG fixtures only, no token ABI, API, capacity, fence or gate closure.


- [PHASE3_CROSS_NAMESPACE_TRANSACTION_COMMIT_AND_PARTIAL_ACTIVATION_RECOVERY_PROOF.md](PHASE3_CROSS_NAMESPACE_TRANSACTION_COMMIT_AND_PARTIAL_ACTIVATION_RECOVERY_PROOF.md) — Standalone cross-namespace transaction envelope, immutable participant set, prepare/commit classes, partial activation state vector, same-identity OutcomeUnknown recovery, reserved compensation/forward-recovery or quarantine; RES-XACT-01…18 planned only, with Global Freeze mixed-result policy still owner-gated and no atomicity/API/capacity claim selected.

- [PHASE3_CROSS_DOMAIN_RECOVERY_DISPOSITION_AND_RESOURCE_REUSE_MATRIX.md](PHASE3_CROSS_DOMAIN_RECOVERY_DISPOSITION_AND_RESOURCE_REUSE_MATRIX.md) — consolidates operation-specific failure dispositions, authority retention, identity-specific reuse predicates and cross-domain byte/non-byte conservation; planning/test-design only, no recovery policy, capacity, liveness or gate closure.

- [PHASE3_CROSS_DOMAIN_TRANSACTION_DEPENDENCY_GRAPH_AND_FAILURE_CUT_ANALYSIS.md](PHASE3_CROSS_DOMAIN_TRANSACTION_DEPENDENCY_GRAPH_AND_FAILURE_CUT_ANALYSIS.md) — Standalone transaction prerequisite/commit DAGs and operation-specific failure cuts for Restore, Save, device/render, MIDI, recording, Global Freeze, shutdown and persistent transfer; separates failure cuts from wait-for deadlocks, adds 18 planned RES-CUT fixtures, and makes no recovery-policy, capacity or liveness claim.

 
- [PHASE3_FAILURE_CUT_EVIDENCE_PROVENANCE_AND_RECOVERY_CAPACITY_MATRIX.md](PHASE3_FAILURE_CUT_EVIDENCE_PROVENANCE_AND_RECOVERY_CAPACITY_MATRIX.md) — DEC-043 Standalone crosswalk for FC-0…FC-6 source provenance, reservation/ledger revisions, retained obligations, pre-reserved recovery/quarantine capacity and exact release predicates; 16 RES-FCE fixtures planned only, no numeric capacity or gate closure.

- [PHASE3_PER_OPERATION_FAILURE_CUT_REACHABILITY_AND_INCREMENTAL_RECOVERY_VECTOR_AUDIT.md](PHASE3_PER_OPERATION_FAILURE_CUT_REACHABILITY_AND_INCREMENTAL_RECOVERY_VECTOR_AUDIT.md) — DEC-043 Standalone operation × FC-0…FC-6 reachability matrix for Restore, Save, device/render, MIDI, recording, Global Freeze, shutdown and persistent transfer; identity-aware incremental byte/non-byte recovery vectors, owner-specific release predicates and 18 planned RES-OPFC fixtures; no numeric capacity or gate closure.


- [PHASE3_FEASIBLE_STATE_FAILURE_CUT_CROSS_PRODUCT_COVERAGE_AUDIT.md](PHASE3_FEASIBLE_STATE_FAILURE_CUT_CROSS_PRODUCT_COVERAGE_AUDIT.md) — DEC-043 Standalone 14-state × FC-0…FC-6 cross-product (98 documentary cells), cross-domain overlap/recovery-vector coverage and 18 planned RES-FSC fixtures; no numeric capacity, recovery policy, executed test or gate closure.

- [PHASE3_STATE_CUT_CELL_TO_ORACLE_TRACEABILITY_AND_RESIDUAL_COVERAGE_AUDIT.md](PHASE3_STATE_CUT_CELL_TO_ORACLE_TRACEABILITY_AND_RESIDUAL_COVERAGE_AUDIT.md) — DEC-043 Standalone cell-level mapping for all 98 state/cut classifications; 96 planned RES-CELL subcases, two contract-based N/A cells, and residual platform/owner evidence gates remain open.

- [PHASE3_CONDITIONAL_CELL_PREREQUISITE_AND_EVIDENCE_GATE_MATRIX.md](PHASE3_CONDITIONAL_CELL_PREREQUISITE_AND_EVIDENCE_GATE_MATRIX.md) — DEC-043 Standalone prerequisite/evidence map for all 39 conditional state/cut cells; separates deterministic model triggers from Q-T07 capacity, Q-T15 durability, Q-T16 decoder, Q-T01/Q-T03/Q-T17 platform and AC-AUD-028 owner gates; no tests or readiness closure.

- [PHASE3_CONDITIONAL_CELL_EXECUTION_DESCRIPTOR_AND_RESULT_TAXONOMY.md](PHASE3_CONDITIONAL_CELL_EXECUTION_DESCRIPTOR_AND_RESULT_TAXONOMY.md) — Standalone logical descriptor and claim-level result taxonomy for the 96 existing state/cut subcases; separates NOT_APPLICABLE, BLOCKED, ELIGIBLE, RUNNING, PASS, FAIL and INCONCLUSIVE; pins exact identities, gates, validation scope, source provenance and reclamation evidence; no new fixture IDs, executable harness or Phase 5 authorization.


- [Conditional-Cell Descriptor Catalog and Claim-Gate Mapping](PHASE3_CONDITIONAL_CELL_DESCRIPTOR_CATALOG_AND_CLAIM_GATE_MAPPING.md) — 39 existing conditional cells, claim-level evidence gates and descriptor provenance.


- [PHASE3_CONDITIONAL_CLAIM_ORACLE_OWNERSHIP_AND_RELEASE_PREDICATE_CROSSWALK.md](PHASE3_CONDITIONAL_CLAIM_ORACLE_OWNERSHIP_AND_RELEASE_PREDICATE_CROSSWALK.md) — all 39 conditional cells mapped to semantic claim owners, independent evidence authorities and exact identity-specific release predicates; documentation/test-design only, no gate closure.


- [PHASE3_CLAIM_EVIDENCE_ARTIFACT_MANIFEST_AND_CLOSURE_CHECKLIST.md](PHASE3_CLAIM_EVIDENCE_ARTIFACT_MANIFEST_AND_CLOSURE_CHECKLIST.md) — artifact-level closure index for SG-00…SG-11 and active Standalone Q-T claims; maps owner/legal, platform/API, enforced-capacity, measurement and implementation/test evidence, provenance and closure predicates. No tests or readiness closure are claimed.


- [PHASE3_EVIDENCE_ARTIFACT_SOURCE_AUTHORITY_AND_REVISION_CROSSWALK.md](PHASE3_EVIDENCE_ARTIFACT_SOURCE_AUTHORITY_AND_REVISION_CROSSWALK.md) — current PR-head source/blob pinning for all 30 EVID labels; separates P/A/C/M/O authority, records mutable Apple API source limits and reconciles the manifest's historical revision drift. Documentation only; no gate closure.


- [PHASE3_SOURCE_AUTHORITY_CONFLICT_AND_SUPERSESSION_AUDIT.md](PHASE3_SOURCE_AUTHORITY_CONFLICT_AND_SUPERSESSION_AUDIT.md) — reconciles DEC-001…DEC-043 against older DSP/framework, AU/VST3, Freeze, persistence and parameter proposals; identifies superseded decisions, deferred host references, active owner/technical gates and stale summaries. Documentation only; no decision or readiness gate closed.


- [PHASE3_GLOBAL_VECTOR_TO_PRE_BOUNDARY_ADMISSION_COVERAGE_MATRIX.md](PHASE3_GLOBAL_VECTOR_TO_PRE_BOUNDARY_ADMISSION_COVERAGE_MATRIX.md) — maps source-defined Standalone admission boundaries to the complete global-vector dimensions, pre-side-effect reservation obligations, fail-closed behavior and evidence families; maps the canonical PRE-BND-01…14 inventory to vector dimensions and pre-side-effect obligations; identifier coverage is not implementation proof. The later implementation-reality audit records the narrow source symbols found on the separate unmerged core stack.

- [PHASE3_PRE_BOUNDARY_ENFORCEMENT_EVIDENCE_HANDOFF_AND_CLOSURE_REGISTER.md](PHASE3_PRE_BOUNDARY_ENFORCEMENT_EVIDENCE_HANDOFF_AND_CLOSURE_REGISTER.md) — PRE-BND-01…14 evidence handoff register; explicitly separates bounded non-RT job dispatch (PRE-BND-08) from disabled optional RT render workers; documentary only, no implementation proof or gate closure.


- [PHASE3_PRE_BOUNDARY_IMPLEMENTATION_SYMBOL_AND_EVIDENCE_REALITY_AUDIT.md](PHASE3_PRE_BOUNDARY_IMPLEMENTATION_SYMBOL_AND_EVIDENCE_REALITY_AUDIT.md) — compares PRE-BND-01…14 with the separate Milestone A/B source stack through PR #18; identifies only narrow frame-capacity/process-view sub-contracts as present, keeps full boundary claims open, and records branch/PR synchronization limits. No merge or gate closure.


- [PHASE3_IMPLEMENTATION_STACK_SYNCHRONIZATION_AND_EVIDENCE_HANDOFF_PLAN.md](PHASE3_IMPLEMENTATION_STACK_SYNCHRONIZATION_AND_EVIDENCE_HANDOFF_PLAN.md) — refreshed 2026-12-02 with PR head/base SHAs, ancestry comparisons and evidence boundaries; read-only plan for PR #6 and implementation PRs #14–#18, separating narrow validated value/view contracts from PRE-BND admission, callback fencing and global capacity evidence; A0 versus Milestone A/B remains owner-gated. No branch operation or gate closure.

- [PHASE3_PRE_BOUNDARY_IMPLEMENTATION_CONTRACT_GAP_ANALYSIS.md](PHASE3_PRE_BOUNDARY_IMPLEMENTATION_CONTRACT_GAP_ANALYSIS.md) — maps PRE-BND-01…14 to the narrow contracts actually reported in implementation PRs #14–#18; separates validation from reservation/admission, identifies partial render primitives and remaining callback/retirement/shutdown gaps, and preserves Standalone-first/deferred host boundaries. Documentation only; no implementation or gate closure.
- [PHASE3_EVIDENCE_MANIFEST_CLAIM_GATE_STATE_CONSISTENCY_AUDIT.md](PHASE3_EVIDENCE_MANIFEST_CLAIM_GATE_STATE_CONSISTENCY_AUDIT.md) — reconciles all 30 EVID labels against the source-authority crosswalk, all 39 conditional claim descriptors and the current SG/Q-T disposition model; confirms 7/66 readiness and 124/124 R1 traceability remain documentary only. No claim, gate or test is closed.

- [PHASE3_EVID_ACQUISITION_PACKET_READINESS_BY_AUTHORITY_CLASS.md](PHASE3_EVID_ACQUISITION_PACKET_READINESS_BY_AUTHORITY_CLASS.md) — defines immutable P/A/C/M/O acquisition packet fields, authority-specific acceptance/rejection rules, cross-authority claim combinations and non-authorization boundaries for the existing 30 EVID labels; templates only, no evidence acquisition or gate closure.
- [PHASE3_EVID_PACKET_TO_CLAIM_ACCEPTANCE_PREDICATE_INSTANTIATION_AUDIT.md](PHASE3_EVID_PACKET_TO_CLAIM_ACCEPTANCE_PREDICATE_INSTANTIATION_AUDIT.md) — instantiates proposition-specific acceptance predicates for all 30 existing EVID labels, retains their authority classes and dispositions, and separates documentation from acquisition, execution and gate closure.


- [PHASE3_STANDALONE_GATE_DEPENDENCY_AND_OWNER_DECISION_SEQUENCING_MATRIX.md](PHASE3_STANDALONE_GATE_DEPENDENCY_AND_OWNER_DECISION_SEQUENCING_MATRIX.md) — controls Q-T/SG hard/evidence/owner/authorization dependencies and D1–D5 staged closure; §12 defines immutable stage handoffs and non-PASS states. Planning only; no gate or authorization is granted.

- [PHASE3_RECOVERY_TO_RELEASE_PREDICATE_CONSISTENCY_AUDIT.md](PHASE3_RECOVERY_TO_RELEASE_PREDICATE_CONSISTENCY_AUDIT.md) — unifies recovery dispositions with object-specific release predicates for payloads, callback anchors, workers, completion destinations, readers, retirement tickets, replay records and quarantine; documentary oracle only, no tests or gates closed.

- [PHASE3_RES_FIXTURE_CROSS_FAMILY_DEDUPLICATION_AND_COVERAGE_AUDIT.md](PHASE3_RES_FIXTURE_CROSS_FAMILY_DEDUPLICATION_AND_COVERAGE_AUDIT.md) — normalizes overlapping Standalone RES fixture families by scenario, identity, claim, release predicate and evidence authority; preserves distinct callback/worker/reader and byte/non-byte claims; no fixture execution, renumbering or gate closure.


- [PHASE3_EVID_ACQUISITION_QUEUE_AND_DEPENDENCY_ORDER_AUDIT.md](PHASE3_EVID_ACQUISITION_QUEUE_AND_DEPENDENCY_ORDER_AUDIT.md) — orders the existing 30 EVID acquisition work by owner/legal, target/API, implementation/enforcement and separately authorized measurement prerequisites; documentary queue only, no evidence acquired or gates closed.

- [PHASE3_OWNER_RECEIPT_PACKET_COMPLETENESS_AND_DEPENDENCY_AUDIT.md](PHASE3_OWNER_RECEIPT_PACKET_COMPLETENESS_AND_DEPENDENCY_AUDIT.md) — audits OD-01…OD-07 receipt completeness, dependencies and non-authorization; no owner response inferred.



- [PHASE3_FINITE_INPUT_DEPENDENCY_LEDGER.md](PHASE3_FINITE_INPUT_DEPENDENCY_LEDGER.md) — enumerates symbolic maxima and proof inputs for Standalone root/child admission, permits, replay, workers, callbacks, readers, completion, allocations, retirement and persistent ownership; records authority class, enforcement point, dependencies and OPEN disposition. No numeric values or measurement authorization.

## Supplemental Phase 3 artifacts — index reconciliation (2026-12-02)

The following repository documents existed at the PR #6 head but were absent from the preceding link inventory. This list closes the navigation gap only; it does not change authority, status, scope or readiness. AU/VST3 and cross-host materials remain historical/future-format references under DEC-043.

- [PHASE3_AU_COMPONENT_STRATEGY_AUDIT.md](PHASE3_AU_COMPONENT_STRATEGY_AUDIT.md) — Historical/future-format evidence or test-design reference only; host work remains deferred under DEC-043.
- [PHASE3_AU_NON_PARAMETER_DIRTY_STATE_NOTIFICATION_FEASIBILITY_AUDIT.md](PHASE3_AU_NON_PARAMETER_DIRTY_STATE_NOTIFICATION_FEASIBILITY_AUDIT.md) — Historical/future-format evidence or test-design reference only; host work remains deferred under DEC-043.
- [PHASE3_AU_STATE_FAILURE_SIGNALLING_AND_DEC025_COMPATIBILITY_AUDIT.md](PHASE3_AU_STATE_FAILURE_SIGNALLING_AND_DEC025_COMPATIBILITY_AUDIT.md) — Historical/future-format evidence or test-design reference only; host work remains deferred under DEC-043.
- [PHASE3_AU_VST3_HOST_PERSISTENCE_FEASIBILITY_AUDIT.md](PHASE3_AU_VST3_HOST_PERSISTENCE_FEASIBILITY_AUDIT.md) — Historical/future-format evidence or test-design reference only; host work remains deferred under DEC-043.
- [PHASE3_CROSS_FORMAT_EVENT_TRANSPORT_PARITY_AUDIT.md](PHASE3_CROSS_FORMAT_EVENT_TRANSPORT_PARITY_AUDIT.md) — Historical/future-format evidence or test-design reference only; host work remains deferred under DEC-043.
- [PHASE3_CROSS_HOST_AU_SAVE_RESTORE_FAILURE_EVIDENCE_PROTOCOL.md](PHASE3_CROSS_HOST_AU_SAVE_RESTORE_FAILURE_EVIDENCE_PROTOCOL.md) — Historical/future-format evidence or test-design reference only; host work remains deferred under DEC-043.
- [PHASE3_CROSS_HOST_STATE_CALLBACK_AND_SNAPSHOT_FRESHNESS_EVIDENCE_MATRIX.md](PHASE3_CROSS_HOST_STATE_CALLBACK_AND_SNAPSHOT_FRESHNESS_EVIDENCE_MATRIX.md) — Historical/future-format evidence or test-design reference only; host work remains deferred under DEC-043.
- [PHASE3_CROSS_HOST_STATE_RESTORE_AND_RESET_EVIDENCE_MATRIX.md](PHASE3_CROSS_HOST_STATE_RESTORE_AND_RESET_EVIDENCE_MATRIX.md) — Historical/future-format evidence or test-design reference only; host work remains deferred under DEC-043.
- [PHASE3_CROSS_PR_AUTHORITY_AND_EVIDENCE_BOUNDARY_AUDIT.md](PHASE3_CROSS_PR_AUTHORITY_AND_EVIDENCE_BOUNDARY_AUDIT.md) — Historical/future-format evidence or test-design reference only; host work remains deferred under DEC-043.
- [PHASE3_HOST_CAPABILITY_EVIDENCE_MATRIX.md](PHASE3_HOST_CAPABILITY_EVIDENCE_MATRIX.md) — Supplemental Phase 3 evidence/architecture artifact; consult its status and scope notice before treating claims as active.
- [PHASE3_MPE_EVENT_NORMALIZATION_AND_LIFECYCLE_FIXTURES.md](PHASE3_MPE_EVENT_NORMALIZATION_AND_LIFECYCLE_FIXTURES.md) — Historical/future-format evidence or test-design reference only; host work remains deferred under DEC-043.
- [PHASE3_MPE_HOST_COMPATIBILITY_EVIDENCE_AUDIT.md](PHASE3_MPE_HOST_COMPATIBILITY_EVIDENCE_AUDIT.md) — Historical/future-format evidence or test-design reference only; host work remains deferred under DEC-043.
- [PHASE3_MPE_NOTE_IDENTITY_AND_LIFECYCLE_AUDIT.md](PHASE3_MPE_NOTE_IDENTITY_AND_LIFECYCLE_AUDIT.md) — Historical/future-format evidence or test-design reference only; host work remains deferred under DEC-043.
- [PHASE3_MPE_RESET_STATE_RESTORE_AND_HOST_LIFECYCLE_AUDIT.md](PHASE3_MPE_RESET_STATE_RESTORE_AND_HOST_LIFECYCLE_AUDIT.md) — Historical/future-format evidence or test-design reference only; host work remains deferred under DEC-043.
- [PHASE3_PLATFORM_AND_PLUGIN_RESEARCH.md](PHASE3_PLATFORM_AND_PLUGIN_RESEARCH.md) — Historical platform/framework research; not an implementation authorization.
- [PHASE3_STATE_CONTAINER_AND_MIGRATION_AUDIT.md](PHASE3_STATE_CONTAINER_AND_MIGRATION_AUDIT.md) — Historical/future-format evidence or test-design reference only; host work remains deferred under DEC-043.
- [PHASE3_STATE_IO_SCHEDULING_AND_PEAK_MEMORY_ADMISSION_AUDIT.md](PHASE3_STATE_IO_SCHEDULING_AND_PEAK_MEMORY_ADMISSION_AUDIT.md) — Historical/future-format evidence or test-design reference only; host work remains deferred under DEC-043.
- [PHASE3_VST3_DIRTY_STATE_NOTIFICATION_AND_SAVE_TRIGGER_AUDIT.md](PHASE3_VST3_DIRTY_STATE_NOTIFICATION_AND_SAVE_TRIGGER_AUDIT.md) — Historical/future-format evidence or test-design reference only; host work remains deferred under DEC-043.
- [PHASE3_VST3_HOST_CAPABILITY_MATRIX.md](PHASE3_VST3_HOST_CAPABILITY_MATRIX.md) — Historical/future-format evidence or test-design reference only; host work remains deferred under DEC-043.
- [PHASE3_VST3_INSTRUMENT_COMPONENT_AUDIT.md](PHASE3_VST3_INSTRUMENT_COMPONENT_AUDIT.md) — Historical/future-format evidence or test-design reference only; host work remains deferred under DEC-043.
- [PHASE3_VST3_STATE_FAILURE_PROPAGATION_EVIDENCE_PROTOCOL.md](PHASE3_VST3_STATE_FAILURE_PROPAGATION_EVIDENCE_PROTOCOL.md) — Historical/future-format evidence or test-design reference only; host work remains deferred under DEC-043.

- [PHASE3_ADMISSION_MATERIALIZATION_RECORD_CAPACITY_CROSS_DOCUMENT_CONSISTENCY_AUDIT.md](PHASE3_ADMISSION_MATERIALIZATION_RECORD_CAPACITY_CROSS_DOCUMENT_CONSISTENCY_AUDIT.md) — reconciles root admission, pre-allocation permits, idempotent permit/allocation lifecycle and symbolic completion-record capacity; finds no direct semantic contradiction, while finite maxima, writer fences, opaque decoder workspace and persistent-owner handoff remain OPEN. Documentary only; no gate closure.

- [PHASE3_DEC028_SAMPLE_DURATION_AND_MEMORY_FEASIBILITY_RECONCILIATION.md](PHASE3_DEC028_SAMPLE_DURATION_AND_MEMORY_FEASIBILITY_RECONCILIATION.md) — reconciles the approved six-minute stereo/48 kHz per-layer requirement with peak-memory feasibility evidence; keeps Q-T07 open and does not authorize measurement or reduce product scope.

- [PHASE3_CONFIGURATION_TO_ALLOCATION_BINDING_AND_RENDER_GENERATION_AUDIT.md](PHASE3_CONFIGURATION_TO_ALLOCATION_BINDING_AND_RENDER_GENERATION_AUDIT.md) — binds the PR #18 RenderCapacity/process-view primitive to the missing prepared-configuration, reservation, actual allocation extent, generation and reclamation evidence; documentary only, no PRE-BND closure.
- [PHASE3_QT07_WORKLOAD_TO_LEDGER_CAPACITY_WORKSHEET.md](PHASE3_QT07_WORKLOAD_TO_LEDGER_CAPACITY_WORKSHEET.md) — maps seven peak-overlap Standalone workloads to physical allocation identities, reservation/permit categories, independent fences, finite-input ledger symbols and required evidence; documentary only, with measurement explicitly unauthorized.

- [PHASE3_IMPLEMENTATION_PR_STACK_HEAD_AND_ANCESTRY_SNAPSHOT.md](PHASE3_IMPLEMENTATION_PR_STACK_HEAD_AND_ANCESTRY_SNAPSHOT.md) — pins the observed PR #6 documentation head and implementation PRs #14–#18 heads/base SHAs; confirms the implementation chain remains separate and all five implementation PRs remain open, Draft and unmerged. Provenance only; no branch synchronization or implementation evidence upgrade.
- [PHASE3_A0_LIVE_REF_AND_CI_STATUS_RECONCILIATION.md](PHASE3_A0_LIVE_REF_AND_CI_STATUS_RECONCILIATION.md) — live PR #6/#7 head/base and ancestry comparison; historical A0 CI is not current-head evidence; no synchronization or implementation authorization implied.

- [PHASE3_PR18_RESOURCE_COORDINATOR_AND_RETIREMENT_SOURCE_CROSSWALK.md](PHASE3_PR18_RESOURCE_COORDINATOR_AND_RETIREMENT_SOURCE_CROSSWALK.md) — source-scoped audit of PR #18 against PRE-BND-01/07/08/12/13/14; distinguishes locally enforced frame/generation predicates from reservation, worker, callback, reader, retirement and shutdown evidence not present in the inspected PR #18 delta. Does not claim repository-wide absence or close a gate.

- [PHASE3_PR18_EXACT_HEAD_CI_AND_STACK_GOVERNANCE_AUDIT.md](PHASE3_PR18_EXACT_HEAD_CI_AND_STACK_GOVERNANCE_AUDIT.md) — exact-head check-run reconciliation for PR #18: macOS Release passed, macOS Debug was cancelled, and legacy commit status remains pending; separates local Linux evidence from macOS CI and records the unresolved A0/Milestone A build-line decision without choosing or merging either line.
- [PHASE3_OWNER_LEGAL_RECEIPT_ENVELOPE_COMPLETENESS_MATRIX.md](PHASE3_OWNER_LEGAL_RECEIPT_ENVELOPE_COMPLETENESS_MATRIX.md) — six bounded owner/legal receipt envelopes with authority, scope, exclusions and downstream claims; preparation only, no decision or gate closure.

- [PHASE3_SOURCE_LINEAGE_AND_R1_INVENTORY_DIVERGENCE_AUDIT.md](PHASE3_SOURCE_LINEAGE_AND_R1_INVENTORY_DIVERGENCE_AUDIT.md) — records the directly parsed 168-row Phase 3 requirements snapshot and the separate 172-row inventory reported by open PR #13; prevents carrying 124/124 traceability forward until the later source lineage and revised R1 denominator are independently verified.

- [Phase 3 PR #13 requirements and decision lineage reconciliation](PHASE3_PR13_REQUIREMENTS_AND_DECISION_LINEAGE_RECONCILIATION.md) — exact blob-pinned comparison of the 168-row Phase 3 baseline with PR #13's 172-row / 128-R1 inventory and DEC-057…060; does not adopt or merge the dependent proposal.

- `PHASE3_CANONICAL_REQUIREMENTS_AUTHORITY_AND_PR13_DELTA_BOUNDARY.md` — exact Phase 3 source snapshot, 168-row baseline, and explicit non-adoption boundary for the dependent PR #12/#13 172-row delta.

- [PHASE3_QT17_DEVICE_TRANSITION_AND_CALLBACK_RELEASE_EVIDENCE_CROSSWALK.md](PHASE3_QT17_DEVICE_TRANSITION_AND_CALLBACK_RELEASE_EVIDENCE_CROSSWALK.md) — maps requested/negotiated device configuration, successor admission, callback entry closure, in-flight drain, audio-consumer/source-reader quiescence and retirement completion; source-pinned documentary synthesis only, no API or device promise selected.
- [PHASE3_CR001_REQUIREMENT_DELTA_ARCHITECTURE_VALIDATION_CROSSWALK.md](PHASE3_CR001_REQUIREMENT_DELTA_ARCHITECTURE_VALIDATION_CROSSWALK.md) — maps PR #13 CR-001 requirement changes (factory-content tags, grain visualization, Fast First Sound, Performance View, MIDI mapping modes, interpolation default and reproducible performance reporting) to Phase 3 interface/ownership/validation obligations. Keeps PR #13's 172/128 inventory separate from PR #6's 168/124 baseline; no adoption, implementation or gate closure implied.

- [PHASE3_QT06_IMPLEMENTATION_STACK_SOURCE_SCOPE_RECONCILIATION.md](PHASE3_QT06_IMPLEMENTATION_STACK_SOURCE_SCOPE_RECONCILIATION.md) — exact PR #14–#18 changed-file and PR #18 source-blob audit; confirms the current implementation stack has process-boundary primitives but no evidenced R1 table objects/readers/publication/retirement. Bounded source-scope finding; Q-T06 remains PARTIAL.
- [PHASE3_QT06_SOURCE_PINNED_TABLE_FAMILY_AND_READER_INVENTORY.md](PHASE3_QT06_SOURCE_PINNED_TABLE_FAMILY_AND_READER_INVENTORY.md) — source-pinned reconciliation of R1 window/interpolation requirements into candidate table families; explicitly separates product concepts from proven table objects/readers and records Q-T06 evidence gaps.
- [PHASE3_QT06_IMMUTABLE_TABLE_LIFECYCLE_CONTRACT_AND_ACCEPTANCE_MATRIX.md](PHASE3_QT06_IMMUTABLE_TABLE_LIFECYCLE_CONTRACT_AND_ACCEPTANCE_MATRIX.md) — Q-T06 identity-specific immutable table/version state machine, reader acquire/release contract, old+candidate overlap accounting and 12 planned acceptance scenarios; family inventory, finite maxima and implementation fences remain OPEN; no test or readiness closure.
- [PHASE3_QT07_WORKLOAD_TO_INTERFACE_AND_RELEASE_PREDICATE_CROSSWALK.md](PHASE3_QT07_WORKLOAD_TO_INTERFACE_AND_RELEASE_PREDICATE_CROSSWALK.md) — maps all seven Q-T07 peak-overlap workloads to exact Resource Coordinator, IF and Threading/Ownership sections plus independent release evidence; documentary only, no capacity or readiness closure.
