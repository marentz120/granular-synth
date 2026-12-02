# Phase 3 — Evidence Artifact Source, Authority & Revision Crosswalk

**Version:** 0.1 — Standalone evidence provenance reconciliation (2026-11-30)  
**Status:** Documentary source-authority audit only. This document does not approve a framework, platform API, finite capacity, measurement, owner policy, implementation or test result.  
**Active scope:** macOS Standalone R1 under DEC-043. AU/VST3 remain approved product formats under DEC-004/026; host-specific engineering and research remain deferred.  
**Reviewed repository snapshot:** PR #6, branch phase3/architecture-completion-audit, head 300dc81f26456d8896928c8b8b3c20daf9e9a031 (2026-11-30).  
**Controlling manifest:** [Claim Evidence Artifact Manifest and Closure Checklist](PHASE3_CLAIM_EVIDENCE_ARTIFACT_MANIFEST_AND_CLOSURE_CHECKLIST.md).

## 1. Executive findings

This crosswalk reconciles all 30 EVID labels in the controlling manifest with the current source-of-authority set at the reviewed PR head.

1. **30/30 EVID labels are present and unique** in the manifest. They remain documentary labels, not requirements, acceptance criteria, fixtures, runtime IDs or readiness criteria.
2. The manifest was authored against historical PR head  a6cfb05ab1c9678775cec602d2af53768b3e6050. The current reviewed PR head is 300dc81f26456d8896928c8b8b3c20daf9e9a031. The historical baseline is retained as history; it is not the current source snapshot.
3. **7 of the 11 principal input blob SHAs recorded in manifest §10 have changed** since that historical baseline. Four remain byte-identical. Current blob revisions are pinned in §4 below. This is revision drift caused by subsequent documentation work, not by itself a semantic conflict.
4. The current source set still distinguishes approved product decisions from proposed architecture, mutable platform references, future enforcement, authorized measurement and owner/legal receipts. No lower-authority source is promoted to close a higher-authority claim.
5. Apple Developer Documentation pages were checked on 2026-11-30 for the API symbols listed in §5. The pages are mutable and do not provide a stable content revision suitable for a durable evidence artifact. Their current text is useful for API-scope review, but a future closure record must archive the exact page or SDK/header artifact and hash it against the selected macOS SDK.
6. No source code, DSP, Plugin Shell, AU/VST3 host implementation, benchmark, hardware test, process-memory measurement or Phase 5 execution was performed.

**Disposition:** source mapping is documentary-complete at this snapshot; platform, capacity, durability, measurement and owner/legal evidence remain open as specified in the manifest.

## 2. Snapshot identity and revision rules

| Field | Reviewed value |
|---|---|
| Repository | marentz120/granular-synth |
| Pull request | #6 — open, Draft, unmerged |
| Head branch | phase3/architecture-completion-audit |
| Head commit | 300dc81f26456d8896928c8b8b3c20daf9e9a031 |
| Base branch | main |
| PR changed files | 100 |
| PR commits ahead | 1,005 |
| Manifest creation baseline | a6cfb05ab1c9678775cec602d2af53768b3e6050 |
| Review date | 2026-11-30 |

A Git blob SHA identifies the exact file content read from the reviewed branch. It is not a commit SHA, approval receipt, implementation build ID or test-result hash. The PR head commit pins the repository snapshot; each source row below pins the individual file content within that snapshot.

The manifest's §10 table is intentionally preserved as the **creation-time baseline**. Do not overwrite its historical SHAs. For current source lookup, use this crosswalk's PR head and current blob SHAs. Future acquired evidence must pin its own actual source/test commit, SDK/API version, configuration and artifact hash; it must not reuse either the manifest creation baseline or this crosswalk's snapshot as a substitute.

## 3. Authority model and precedence

| Class | What can authoritatively establish the claim | Required source form | Cannot establish by itself |
|---|---|---|---|
| **P — Product** | Approved product behavior and scope | Approved DEC entry and/or approved R1 product specification | API behavior, implementation, finite concurrency, measurement |
| **A — Platform/API** | Documented behavior of the exact public API and selected OS/SDK version | Version-pinned vendor documentation plus selected SDK/header/interface and target-version record | Undocumented callback drain, product policy, implementation correctness |
| **C — Configuration/enforcement** | A finite maximum and rejection before the obligation is created | Exact implementation/configuration commit, unit/lifetime, enforcement point, saturation behavior and verification evidence | Typical-use estimates, symbolic equations, a planned fixture |
| **M — Measurement** | Observed CPU, memory, timing, quality or hardware behavior for a declared setup | Explicitly authorized workload, target, device, toolchain, raw result and reviewer record | Universal guarantees outside the measured setup |
| **O — Owner/legal** | Product policy, support promise, scope choice, framework choice or legal/IP disposition | Explicit owner/legal receipt recorded in the repository decision record | Independent platform guarantees, legal advice from a non-legal source |

Precedence and non-substitution rules:

- DECISIONS_LOG is the repository decision register. An approved DEC entry controls over an older proposal or recommendation.
- R1_PRODUCT_SPECIFICATION is the approved product-scope baseline. R1_ACCEPTANCE_CRITERIA defines product-level acceptance intent; it is not evidence that an implementation or test passed.
- Domain specifications and Phase 3 audits define proposed contracts unless their status explicitly says approved. A recommendation in DSP_ARCHITECTURE, a framework brief or a research note is not an approved decision.
- CLAUDE.md defines agent roles and process. It is not a product, platform, legal or technical approval authority.
- A platform page proves only the behavior it documents for the symbol and version in scope. Absence of a documented drain guarantee is **insufficient evidence to claim a drain**; it is not proof that a drain can never occur.
- A symbolic capacity proof is not a finite enforced bound. A finite configured maximum is not a CPU/RAM performance result. A measurement is not a universal guarantee.
- A model/core PASS cannot close PLATFORM, DURABILITY, DECODER, CAPACITY, LIVENESS, HARDWARE, MEASUREMENT or OWNER claims.
- Callback E-A/E-B/E-C/E-D/E-0 sufficiency labels are orthogonal to P/A/C/M/O. An A-class API page may still be only E-B (stop/unregister) and therefore insufficient for an in-flight callback-return claim.

## 4. Current repository source registry

All blob SHAs below were read from branch phase3/architecture-completion-audit at reviewed PR head 300dc81f26456d8896928c8b8b3c20daf9e9a031 on 2026-11-30. The status column describes source authority, not completion of every claim that cites it.

### 4.1 Product, decisions and traceability

| Source ID | Repository path | Current blob SHA | Authority / permitted use |
|---|---|---|---|
| S-01 | docs/DECISIONS_LOG.md | 967a29083b3760f34bb5e46d15dcb659d4c2194e | Approved/proposed/rejected/superseded decision register; controlling product decision source |
| S-02 | docs/R1_PRODUCT_SPECIFICATION.md | b963facb75edccc229f21f6f895898bb8fa82c9d | Approved R1 product baseline; not DSP/framework approval |
| S-03 | docs/GRANULAR_SYNTH_REQUIREMENTS.md | 198afc9c508ebb0b3cd70ea2d84a4aa90b47e502 | Requirement source and requirement IDs |
| S-04 | docs/R1_ACCEPTANCE_CRITERIA.md | 5025dee4adb76affa6172b824b5fb18dcd70d14b | Product-level pass conditions; no executed-test evidence |
| S-05 | docs/OPEN_QUESTIONS.md | 3144c454c877f4cb8decfad1c5e9ecefb30190a7 | Current unresolved technical, owner and legal questions |
| S-06 | CLAUDE.md | a7238c974fd9f4be42f24bde33d7ab25bb63845b | Agent roles/process and source-of-truth discipline only |
| S-07 | docs/PHASE3_ARCHITECTURE_TRACEABILITY.md | 509675139f552d52002a9eddd750edd3e269aa7 | Requirement/interface/claim cross-links; not test evidence |
| S-08 | docs/PHASE3_STANDALONE_ARCHITECTURE_READINESS_GATE.md | 23d31f7b6d1017215192d7af942e4b2225eaf5f2 | Controlling SG-00…SG-11 objective gate model |
| S-09 | docs/PHASE3_STANDALONE_CLOSURE_DOSSIER.md | bfc260f75e73b0e3d09d635d1f58a50ce71e8941 | Decision/evidence closeout packet; not approval |
| S-10 | docs/PHASE5_TEST_DESIGN_BACKLOG.md | 4463cd44dad4c3e5c23f108250e81602c996670f | Planned fixtures/oracles only; no execution implied |
| S-49 | docs/PHASE3_CLAIM_EVIDENCE_ARTIFACT_MANIFEST_AND_CLOSURE_CHECKLIST.md | a68260ef9212a18f9128acaa79d2b625e8ee776e | Controlling 30-label EVID manifest; creation-time source baseline is historical |

### 4.2 Interface, threading, resource and memory contracts

| Source ID | Repository path | Current blob SHA | Authority / permitted use |
|---|---|---|---|
| S-11 | docs/PHASE3_INTERFACE_CONTRACTS.md | 0d73446889468a0a6cac111805ddd6e351fd975c | Proposed IF-01…IF-12 boundary contracts |
| S-12 | docs/THREADING_AND_OWNERSHIP_SPECIFICATION.md | 4f8bcd717dab03445343bd3e1e50d18a20473f95 | Proposed ownership, execution-context and release contracts |
| S-13 | docs/PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md | 9771ebbc207219714567dcc4a13ed0c291c3f533 | Proposed single shared-ledger admission/accounting authority |
| S-14 | docs/PHASE3_CAPACITY_DIMENSION_OWNERSHIP_AND_SOURCE_CLOSURE_REGISTER.md | 5465acbdebdc374399d65f9070d051e7f82d331e | Primary domain ownership and evidence-source assignment per capacity dimension |
| S-15 | docs/PHASE3_CAPACITY_EVIDENCE_AND_ENFORCEMENT_MATRIX.md | 3b57cc481172e53c0c188371e9a743c69cf022ac | Capacity evidence class, enforcement boundary and planned oracle |
| S-16 | docs/PHASE3_MEMORY_ADMISSION_AND_RENDER_CAPACITY_AUDIT.md | 841692ebb938cc165071d2640a19368fdcaa33af | Proposed aggregate memory/render admission; no numeric budget or implementation |
| S-17 | docs/PHASE3_RESERVATION_ENFORCED_MATERIALIZATION_AUDIT.md | 1d9804fa81092a4f8db2e543416cbfcd363f6a1a | Proposed pre-materialization permits and chunk/growth admission |
| S-18 | docs/PHASE3_MATERIALIZATION_PERMIT_LIFECYCLE_AND_IDEMPOTENT_ACCOUNTING_AUDIT.md | fbff62e401bd54c8a288c1300ea2d029ca414710 | Proposed permit, attempt and idempotent accounting lifecycle |
| S-19 | docs/PHASE3_BOUNDED_PERMIT_AND_COMPLETION_RECORD_CAPACITY_PROOF.md | c3457ae3b9904142ac772475299b15aa194e1176 | Conditional symbolic record-capacity proof; maxima remain open |
| S-20 | docs/PHASE3_REPLAY_COMPACTION_AND_GENERATION_FENCING_AUDIT.md | cc6039043d527c1257c0c6d106c7063278bbf735 | Proposed replay-retention/compaction and producer-fencing contract |
| S-21 | docs/PHASE3_REPLAY_NAMESPACE_CAPACITY_AND_WORKER_TERMINATION_PROOF.md | 3684b38dca8fcd9d0cab490eb9c25c9de714390d | Proposed worker, writer-fence, result-consumption and replay-capacity proof |
| S-22 | docs/PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md | 8f957c5f441d07f9528882788ae43f8ff9118eb5 | Worker/producer/reader boundary inventory and required fence evidence |
| S-23 | docs/PHASE3_CALLBACK_CONTEXT_RECLAMATION_PROTOCOL_AND_TEST_ORACLE.md | 18e9a77aff6d381d04aa9591571e332cf9f33504 | Proposed dispatch-anchor/payload reclamation protocol and planned oracle |

### 4.3 Platform, lifecycle, transaction and persistence contracts

| Source ID | Repository path | Current blob SHA | Authority / permitted use |
|---|---|---|---|
| S-24 | docs/PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md | 19974ce00d5a7083a4c07dea60557fb4675a1896 | Apple API evidence sufficiency audit; no executor/API selected |
| S-25 | docs/PHASE3_SHUTDOWN_RESERVATION_MANIFEST_AND_PRE_SEAL_GATE_CONTRACT.md | 14ab94557ca9c4474c4704d633f23337a0d917ac | Proposed close-scope, pre-seal and shutdown obligation manifest |
| S-26 | docs/PHASE3_CALLBACK_FAILURE_TIMEOUT_AND_QUARANTINE_RECOVERY_STATE_MACHINE.md | a46b76cfdcb6d5d41a4d17c28141e490db39f489 | Proposed failure/timeout/quarantine state machine |
| S-27 | docs/PHASE3_CROSS_DOMAIN_RESERVATION_IDENTITY_PROPAGATION_AUDIT.md | 27be503a62b0fd6f50be23a65e08317917229413 | Proposed canonical reservation/resource identity propagation |
| S-28 | docs/PHASE3_FEASIBLE_STATE_CAPACITY_ENUMERATION_AND_GLOBAL_RESERVATION_VECTOR_PROOF.md | 587e6a8a4b0e10417896e0b672c02ce1716b5a66 | Conditional feasible-state/global-vector proof; no finite maxima |
| S-29 | docs/PHASE3_CROSS_NAMESPACE_TRANSACTION_COMMIT_AND_PARTIAL_ACTIVATION_RECOVERY_PROOF.md | f5005433e96584c69115cfa38edadb2a2010c53d | Proposed participant commit and partial-activation recovery contract |
| S-30 | docs/PHASE3_GENERATION_ROLLOVER_AND_STALE_MESSAGE_REJECTION_PROOF.md | 80b8857bb92ac9c46ba3063a3a0bf1c3b32599ca | Proposed namespace-specific rollover and stale-message rules |
| S-31 | docs/PHASE3_PER_NAMESPACE_ROLLOVER_LINEARIZATION_AND_REUSE_GATE_MATRIX.md | 787bff408b49319eb5a9137ddff05fb0462b593c | Per-namespace authority, stale/late message and physical-reuse predicates |
| S-32 | docs/PHASE3_STANDALONE_DEVICE_AND_APP_LIFECYCLE_AUDIT.md | ec1d404771c27c4a205da2beea0ee71b560b8591 | Proposed Standalone device/application lifecycle; no API or device promise approved |
| S-33 | docs/PHASE3_STANDALONE_MIDI_DEVICE_AND_TRANSPORT_LIFECYCLE_AUDIT.md | 95843a79af74f7d9a438db3cd6ca9042293a6f7f | Proposed Standalone MIDI producer/consumer lifecycle; no API/maxima approved |
| S-34 | docs/PHASE3_STANDALONE_AUDIO_RATE_DECODE_AND_RESOURCE_ADMISSION_AUDIT.md | 57c0dcd05f0780909db843bea72855939fb69bc3 | Proposed Standalone audio-rate/decode/resource contract; decoder and capacities open |
| S-35 | docs/PHASE3_STANDALONE_PROJECT_PERSISTENCE_AND_RECOVERY_AUDIT.md | 1091e4e1ac3b8130c4dadc9115f7d904c9c754a4 | Proposed persistence/recovery contract; no container/durability approval |
| S-36 | docs/PHASE3_STATE_CONTAINER_AND_MIGRATION_AUDIT.md | fd0f91a122554a6151d5230771c8edba5235fa09 | Proposed container/schema/migration contract; Q-T15 remains open |
| S-37 | docs/AUDIO_IO_SPECIFICATION.md | 33487bb25a79d2a0c797af3e7c090505a75ff5b3 | Product audio/recording behavior; Freeze semantics reference DEC-042 |
| S-38 | docs/DSP_ARCHITECTURE.md | 7e3f950a9505168e71caf08859abd299fa4af699 | Investigation/recommendations only; not approved DSP architecture |
| S-39 | docs/SAMPLE_AND_STATE_LIFECYCLE_SPECIFICATION.md | c1f115e0f7ea3faaf66409762ece91cc90d6e0ed | Proposed sample/state lifecycle; no implementation authorization |
| S-40 | docs/FREEZE_BEHAVIOR_SPECIFICATION.md | d80406f08950207dee13e596d0ff9582fd6db197 | Approved product Freeze behavior under DEC-042; mixed-preparation policy remains owner-gated |
| S-41 | docs/MIDI_SPECIFICATION.md | a6e1485bd9ed963d35c74cfb683ff332bf4ba82e | R1 MIDI product behavior; protocol/lifecycle implementation remains Phase 3 |

### 4.4 Framework, controller, parameter and deferred host references

| Source ID | Repository path | Current blob SHA | Authority / permitted use |
|---|---|---|---|
| S-42 | docs/PHASE3_STANDALONE_FRAMEWORK_AND_MACOS_TARGET_DECISION_BRIEF.md | 52151ba41dc10a6c686b396f37b0e0b4ba9e4a84 | Technical recommendation only; no framework/minimum OS approved |
| S-43 | docs/PHASE3_PLATFORM_AND_PLUGIN_RESEARCH.md | bee251b15455ebf1d59a4070081591fbeb10975a | Dated research note; revalidate mutable vendor terms before legal reliance |
| S-44 | docs/PHASE3_HOST_CAPABILITY_EVIDENCE_MATRIX.md | 4d945cb82c5bc757592196858b12ad9466f0f332 | Host research inventory only; no DAW certification or compatibility promise |
| S-45 | docs/PHASE3_STANDALONE_CONTROLLER_ACTION_MAPPING_AUDIT.md | 2f2bd4b4ee171a2543074eb6d0c82138c9940e72 | Proposed Standalone controller action mapping; no physical MIDI assignment approved |
| S-46 | docs/PHASE3_R1_PARAMETER_DESCRIPTOR_MANIFEST_CANDIDATE.md | ef2ca73bc47ba8a6fa1442385d9466b19cdabe05 | Candidate parameter inventory only; not a canonical registry |
| S-47 | docs/PHASE3_R1_PARAMETER_FAMILY_INVENTORY_AND_QT12_COMPLETENESS_AUDIT.md | 66c9a08b9c50e049910547c0504a7d7693932cad | Working Q-T12 completeness audit; owner approval/final counts remain open |
| S-48 | docs/README.md | 1f117570534619e2e25f39b6efa7e94399bd4b58 | Navigation/index only; not an evidence authority |

## 5. External Apple API source register

The following official Apple pages were checked on 2026-11-30. Apple Developer Documentation is a mutable web source; these URLs do not expose an immutable revision for this audit. They are current source pointers, not archived evidence artifacts. When a target SDK is selected, acquire the corresponding SDK/header/interface revision, capture the relevant documentation snapshot, hash the captured bytes and record macOS/SDK availability and the exact symbol signature.

| External ID | Public source | Documented fact usable by the claim | Explicit non-claim / remaining gate |
|---|---|---|---|
| APL-01 | [AudioDeviceStop](https://developer.apple.com/documentation/coreaudio/audiodevicestop%28_%3A_%3A%29) | Stops IO for the given AudioDeviceIOProcID | The reviewed page does not state that all in-flight IOProc invocations have returned; do not treat stop return as E-A drain evidence |
| APL-02 | [AudioDeviceDestroyIOProcID](https://developer.apple.com/documentation/coreaudio/audiodevicedestroyioprocid%28_%3A_%3A%29) | Destroys an AudioDeviceIOProcID | Destruction wording alone does not establish the exact in-flight callback-return fence |
| APL-03 | [MIDIInputPortCreateWithProtocol](https://developer.apple.com/documentation/coremidi/midiinputportcreatewithprotocol%28_%3A_%3A_%3A_%3A_%3A%29) | The receive block is invoked on a separate high-priority Core MIDI thread | Does not establish callback serialization, maximum concurrency or drain on disconnect/dispose |
| APL-04 | [MIDIPortDisconnectSource](https://developer.apple.com/documentation/coremidi/midiportdisconnectsource%28_%3A_%3A%29) | Closes a previously established source-to-input connection | Does not state that every already-entered receive block has returned |
| APL-05 | [MIDIPortDispose](https://developer.apple.com/documentation/coremidi/midiportdispose%28_%3A%29) | Disposes of a MIDI port | Does not by itself establish producer quiescence, consumer drain or payload reclamation |
| APL-06 | [AudioObjectRemovePropertyListenerBlock](https://developer.apple.com/documentation/coreaudio/audioobjectremovepropertylistenerblock%28_%3A_%3A_%3A_%3A%29) | Unregisters the listener block from receiving notifications for the given properties | Does not explicitly establish that queued or executing listener blocks have drained |
| APL-07 | [AudioConverterDispose](https://developer.apple.com/documentation/audiotoolbox/audioconverterdispose%28_%3A%29) | Disposes of an audio converter object | Does not explicitly establish active conversion/input-callback closure |
| APL-08 | [AudioConverterComplexInputDataProc](https://developer.apple.com/documentation/audiotoolbox/audioconvertercomplexinputdataproc) | The callback supplies input buffers; the caller is responsible for not freeing or altering supplied buffers until invoked again | This is a buffer-lifetime rule, not a converter-disposal or active-call drain guarantee |
| APL-09 | [OperationQueue.cancelAllOperations](https://developer.apple.com/documentation/foundation/operationqueue/cancelalloperations%28%29) | Cancellation is cooperative; executing operations must check cancellation and finish, and completion blocks may still execute | Cancellation is not termination, side-effect closure, detached-child closure or completion-writer fencing |
| APL-10 | [OperationQueue.addBarrierBlock](https://developer.apple.com/documentation/foundation/operationqueue/addbarrierblock%28_%3A%29) | A barrier runs after operations currently enqueued have finished and prevents later operations from starting until the barrier completes | It does not seal admission from unrelated producers or account for detached work not represented in that queue |
| APL-11 | [OperationQueue.waitUntilAllOperationsAreFinished](https://developer.apple.com/documentation/foundation/operationqueue/waituntilalloperationsarefinished%28%29) | Blocks the calling thread until the queue's queued and executing operations finish | Must not be called from a real-time callback; only covers that queue's represented operations and does not prove external callback/reader quiescence |

**Evidence interpretation:** the reviewed pages support only the limited facts in the third column. They do not upgrade stop, destroy, disconnect, dispose, unregister, cancellation, queue-empty or generation change into a universal callback/worker fence. E-A can be assigned only when an exact selected API contract explicitly guarantees the relevant synchronous drain and scope. Until then, the relevant EVID claim remains PLATFORM-OPEN and old identities remain retained/quarantined under the existing ownership contracts.

## 6. EVID-to-source and authority crosswalk

The manifest's current dispositions remain controlling. This table identifies the source that defines the claim and the additional authority needed to close it; it does not change any disposition.

| EVID artifact | Current repository source set | Required external/owner authority | Source gap / closure constraint |
|---|---|---|---|
| EVID-QT01-LICENSING | S-01, S-05, S-42, S-43 | O + legal; vendor EULA/pricing source A | Commercial intent, legal entity and license tier need explicit owner/legal receipt. Vendor pricing is mutable; no framework is selected and no shell spike is authorized |
| EVID-QT02-CORE-BOUNDARY | S-11, S-38, S-06 | O + C | Interface and framework-independent-core proposals exist; public-header dependency audit and later headless build evidence do not |
| EVID-QT03-TARGET | S-05, S-32, S-34, S-42, S-24 | O + A + C + M | Minimum macOS/architecture promise, pinned SDK/toolchain and target-device evidence are missing; macOS 12+ remains provisional |
| EVID-QT04-RATE-QUALITY | S-02, S-04, S-34, S-37 | P + C + M | Product behavior and rate-compensation contract are documented; actual negotiated-rate, quality and aliasing results on an approved target are absent |
| EVID-QT05-AGGREGATE-MEMORY | S-02, S-16, S-17, S-18, S-35, S-39 | P + C + M | Symbolic overlap/accounting and materialization permits are proposals; opaque decoder workspace is not zero; process-memory measurement is not authorized |
| EVID-QT06-WINDOW-LIFETIME | S-02, S-16, S-38, S-39 | P/O + C + M | Immutable per-grain retention is a proposed lifecycle contract; approved window-generation policy, enforced storage and fast-modulation/click-free evidence are missing |
| EVID-QT07-RESOURCE-CAPACITY | S-13, S-14, S-15, S-16, S-19, S-21, S-22, S-28 | C + M + O as applicable | Domain owners and symbolic vectors are documented; finite enforced maxima, saturation results, fairness evidence and separately authorized CPU/RAM measurements are missing |
| EVID-QT08-RENDER-CPU | S-11, S-12, S-16, S-37, S-38 | C + M + O | Proposed render-thread/resource contract is not a measured worst-case result; measurement remains unauthorized |
| EVID-QT09-RT-TOOLCHAIN | S-06, S-11, S-12, S-42 | A + C | No framework/compiler/SDK/toolchain is pinned; no implemented RT instrumentation or CI guard report exists |
| EVID-QT10-SPECTRAL-DEFER | S-01, S-02, S-38 | P; O only if reopened | Preserve the approved R1 deferral; do not treat investigation text as reopening Spectral scope |
| EVID-QT11-SPECTRAL-WINDOW | S-01, S-02, S-38 | P; O only if reopened | Preserve the approved phase-vocoder/window deferral; research-only Hann 4× text is not an R1 implementation decision |
| EVID-QT12-PARAMETER-REGISTRY | S-01, S-02, S-03, S-04, S-45, S-46, S-47 | P + O + C | Candidate rows and family audit are not the final unique semantic registry; owner review, metadata/persistence reconciliation and independent counts remain open |
| EVID-QT13-MODULATION | S-02, S-03, S-04, S-11, S-38 | P/O + C + M | Product source/destination scope is distinct from control-rate/sub-block implementation policy and measured aliasing/CPU behavior |
| EVID-QT14-INTERPOLATION | S-02, S-04, S-34, S-38, S-39 | P + C + M | Product criteria and candidate design exist; comparative frequency-response, transient, aliasing and full-load results do not |
| EVID-QT15-PERSISTENCE | S-01, S-09, S-11, S-25, S-35, S-36, S-39 | O + A + C + M | Container/schema/codec/migration and durability remain proposals; worker completion is not durable commit; crash/power-loss/reopen evidence is absent |
| EVID-QT16-DECODER | S-24, S-34, S-37, S-39 | A + C + M | No exact decoder/API/SDK is selected; WAV/AIFF/FLAC and malformed-file evidence, random-access behavior and private-workspace bounds remain open |
| EVID-QT17-DEVICE-MATRIX | S-14, S-15, S-24, S-32, S-37 | O + A + C + M | Owner support promise, selected device API/target, callback fences, prepared maxima and real-device evidence are missing |
| EVID-SG00-BASELINE | S-01, S-02, S-03, S-04, S-07, S-08 | O for separate readiness authorization | Product/requirement scope and 124/124 documentary links are traceable; owner readiness authorization and all implementation/verification states remain separate |
| EVID-SG01-SHUTDOWN | S-09, S-12, S-24, S-25, S-26, S-32, S-35, S-36 | O + A + C; M where target behavior is measured | Close-scope manifest exists; Save/Discard/Cancel policy, callback/reader/worker/writer fences, durability and process-exit evidence remain open |
| EVID-SG02-DEVICE-LIFECYCLE | S-24, S-32, S-37 | A + C + M + O | Prepare/publish/retire model exists; selected API semantics, target support, callback no-future-entry/return and hardware evidence remain open |
| EVID-SG06-MIDI-LIFECYCLE | S-24, S-33, S-41 | A + C + M + O as applicable | MIDI behavior and lifecycle proposals exist; API concurrency/fence, queue/producer maxima, endpoint policy and device evidence remain open |
| EVID-AC-AUD-028-FREEZE | S-01, S-02, S-40 | O | DEC-042 fixes four-layer/global logical Freeze behavior; mixed-result preparation policy is not inferred and requires an explicit owner receipt |
| EVID-ROOT-MULTIDOC-POLICY | S-01, S-05, S-32, S-35 | O | No simultaneous-open-document count or root envelope is inferred from product cardinality or memory arithmetic |
| EVID-SG09-CONTROLLER | S-01, S-02, S-41, S-45 | O for workflow approval; later usability evidence | Essential-operation mapping is documentary; physical assignments and Phase 4 usability evidence remain pending |
| EVID-SG10-INTERFACE-TRACE | S-07, S-08, S-11, S-12, S-14 | O + C | Interface/ownership cross-links are documentary-complete; architecture approval, implementation conformance and verification remain open |
| EVID-SG11-REPRODUCIBLE-TEST | S-06, S-10, S-49, S-11 | O + C + A; M only when separately authorized | Descriptor/backlog/provenance requirements exist; harness, exact toolchain, authorized run, immutable result attempt and reviewer receipt do not |
| EVID-AUVST3-DEFERRED-SCOPE | S-01, S-02, S-11, S-42, S-43, S-44 | P; O for any scope change | DEC-004/026 preserve product formats; DEC-043 defers host-specific research/engineering. Existing host audits are reference material, not authorization to resume host work |
| EVID-QP09-HOST-CERTIFICATION | S-01, S-05, S-43, S-44 | O + A + M in a later host phase | DAW certification list and host-specific test artifacts are not approved or in current Standalone scope |
| EVID-QP10-REFERENCE-MACHINE | S-05, S-14, S-15, S-16, S-42 | O | Exact CPU/RAM/architecture/OS/device/driver/toolchain/workload configuration requires owner approval; no measurement is authorized |
| EVID-LEGAL-IP | S-01, S-05, S-06, S-42, S-43 | O + qualified legal review | Repository notes and vendor pages are not legal advice or a legal receipt; distribution, naming, third-party code and asset rights remain open |

## 7. Historical manifest revision reconciliation

Manifest §10 records the source blobs used when the manifest was created against a6cfb05ab1c9678775cec602d2af53768b3e6050. Comparing those values with the current reviewed branch snapshot yields:

| Principal input | Manifest creation-time blob SHA | Current blob SHA at PR head | Result |
|---|---|---|---|
| DECISIONS_LOG | 967a29083b3760f34bb5e46d15dcb659d4c2194e | 967a29083b3760f34bb5e46d15dcb659d4c2194e | Unchanged |
| Standalone Closure Dossier | 02dd83bb3fb28bcd12c6913a77beb63af4278887 | bfc260f75e73b0e3d09d635d1f58a50ce71e8941 | Drifted |
| Capacity Dimension Ownership Register | 955d594db7770e68f84ed4eea8d05892aa4154f6 | 5465acbdebdc374399d65f9070d051e7f82d331e | Drifted |
| Standalone Readiness Gate | 8d23d33e70ec20bde55ef78928b1f15e19b5dd3e | 23d31f7b6d1017215192d7af942e4b2225eaf5f2 | Drifted |
| Architecture Traceability | f31f74a1b2b11d8cc49b860c127a38d584a6d119 | 509675139f552d52002a9eddd750edd3e269aa7e | Drifted |
| Phase 5 Test Backlog | 0b8dbcd4e4bcf1fda4d364991cc703700135d986 | 4463cd44dad4c3e5c23f108250e81602c996670f | Drifted |
| Interface Contracts | 0a435796a885108e158c5da9bf012a98cd984ac4 | 0d73446889468a0a6cac111805ddd6e351fd975c | Drifted |
| Threading and Ownership | c7bad3398db8e592f8d54ee234fe8424a549395d | 4f8bcd717dab03445343bd3e1e50d18a20473f95 | Drifted |
| Resource Coordinator | 9771ebbc207219714567dcc4a13ed0c291c3f533 | 9771ebbc207219714567dcc4a13ed0c291c3f533 | Unchanged |
| Executor/Callback Evidence Gate | 19974ce00d5a7083a4c07dea60557fb4675a1896 | 19974ce00d5a7083a4c07dea60557fb4675a1896 | Unchanged |
| Framework/macOS Target Brief | 52151ba41dc10a6c686b396f37b0e0b4ba9e4a84 | 52151ba41dc10a6c686b396f37b0e0b4ba9e4a84 | Unchanged |

**Reconciliation rule:** the seven changed files must be read at their current blob SHA when acquiring future evidence. Their old hashes remain valid only as the manifest's creation-time provenance. No semantic conflict is inferred from hash drift alone; future evidence must cite the current content actually used.

## 8. Claim closure and acquisition rules

1. **Pin before interpreting.** Record PR/head commit, source path, blob SHA, external URL, API symbol, OS/SDK version and capture date before making a claim.
2. **Record authority separately from source identity.** A valid hash identifies the bytes; it does not make the author competent to attest the claim.
3. **Preserve scope.** A product source can close a product-policy question only. An API page can establish only documented API semantics. A proposed architecture document cannot establish implementation or enforcement.
4. **Capacity closure requires C evidence.** Record the finite maximum, unit, lifetime, overlap set, exact enforcement point, pre-boundary rejection, saturation result, canonical ResourceID/ReservationID/Generation/LedgerRevision and independent release receipt.
5. **Measurement closure requires M authorization.** Record owner authorization, exact reference machine, OS, architecture, device/driver, toolchain, workload, warm-up, raw output and artifact hash. This PR grants no such authorization.
6. **Callback/worker closure is multi-barrier.** Capture external no-future-entry, every admitted invocation return, audio-consumer drain, source-reader quiescence, execution termination, side-effect closure, completion-writer fence, result consumption/reconciliation and retry closure as distinct facts.
7. **Persistence closure is durable, not merely procedural.** Capture schema/container/codec approval, migration source/target, snapshot identity, writer fence, durable commit, crash/power-loss and reopen/recovery result. A successful serializer return is insufficient.
8. **Owner/legal closure requires an explicit receipt.** Record decision ID, exact choice, scope, date and authority in DECISIONS_LOG or the designated owner/legal record. Do not infer an unresolved choice from a recommendation or silence.
9. **AU/VST3 scope remains deferred.** DEC-004/026 product formats remain approved; DEC-043 keeps host-specific engineering/research out of the active work order until Standalone readiness is owner-approved. No host SDK/API claim is acquired in this crosswalk.
10. **No silent closure.** A changed source SHA, new documentation link, planned fixture or model-level PASS does not close an EVID, Q-T or SG item by itself.

## 9. Current blockers preserved

- Q-T01 — framework/licensing and commercial/legal receipt.
- Q-T03 — minimum macOS/architecture and pinned target toolchain.
- Q-T04 — approved device/rate matrix and quality evidence.
- Q-T05/Q-T07/Q-T08 — finite enforced capacity and separately authorized aggregate/CPU measurements.
- Q-T06 — approved window-generation policy and retirement evidence.
- Q-T09 — pinned real-time toolchain and implemented instrumentation.
- Q-T12 — final semantic parameter registry, independent counts and owner review.
- Q-T13/Q-T14 — approved control/interpolation policy and later validation.
- Q-T15 — container/schema/codec/migration and durability evidence.
- Q-T16 — exact decoder/API, format behavior and private-workspace bound.
- Q-T17 — owner support promise, exact platform API and device/callback evidence.
- AC-AUD-028 — owner choice for mixed-result Global Freeze preparation.
- Multiple-open-document policy — explicit owner choice; no document count inferred.
- Q-P09 — host certification list remains deferred.
- Q-P10 — reference-machine configuration requires owner approval.
- Legal/IP — qualified legal review and owner/legal receipts remain open.

DEC-004/026/025/042/043 are unchanged. The 7/66 documentary readiness snapshot and 124/124 R1 requirement-to-acceptance/release-gate links remain unchanged. No SG/Q-T gate is closed by this source crosswalk.

## 10. Scope guardrails and next task

This crosswalk is a documentation/provenance audit only. It does not add fixture IDs, Acceptance Criteria, requirements, readiness criteria, runtime schemas, APIs, ABIs, capacities or owner decisions.

**Completed task:** [Source Authority Conflict & Supersession Audit](PHASE3_SOURCE_AUTHORITY_CONFLICT_AND_SUPERSESSION_AUDIT.md) was completed against PR #6 head `7ef7ce48faae235ab51d9d56b57c2d93088f71b4`. It classifies approved overrides, deferred future-format references, active owner/technical gates and stale summaries without changing DECISIONS_LOG.\n\n**Next task:** Standalone Gate Dependency & Owner-Decision Sequencing Matrix. Map active Q-T/SG gates to prerequisite artifacts, decision authority, evidence acquisition path and dependency order; stop at explicit owner/legal approvals and separately authorized measurements.

No code, DSP, Plugin Shell, UI, AU/VST3 host implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or merge is performed or authorized.

## 11. Workflow supersession and current consistency audit — 2026-12-01

The original “Next task” sentence in §10 is retained as historical planning text. The Standalone Gate Dependency & Owner-Decision Sequencing Matrix it names has since been created and incorporated into the Readiness Gate (see the current matrix and Readiness Gate cross-links).

The subsequent [Evidence Manifest / Claim-Gate State Consistency Audit](PHASE3_EVIDENCE_MANIFEST_CLAIM_GATE_STATE_CONSISTENCY_AUDIT.md) verifies:

- the manifest and this crosswalk contain the same 30 unique EVID labels (30/30; no missing or extra labels);
- the conditional descriptor catalog retains 39 unique existing RES-CELL keys;
- MODEL, CAPACITY, DURABILITY, DECODER, PLATFORM, OWNER, ROOT-OWNER and LIVENESS dispositions remain non-substitutable;
- readiness remains 7/66 and R1 traceability remains 124/124;
- DECISIONS_LOG remains byte-identical at blob SHA `967a29083b3760f34bb5e46d15dcb659d4c2194e`.

The next documentary task is EVID acquisition-packet readiness by authority class (P/A/C/M/O). It may define record templates and review criteria only; it does not acquire evidence, make owner/legal decisions, select platform APIs, authorize measurement or close a gate.

The reviewed source snapshot in §§2/4 remains the historical 2026-11-30 snapshot at `300dc81f26456d8896928c8b8b3c20daf9e9a031`; this addendum does not claim that hash as the head of the branch after this update.


## 12. Current-source pin refresh — 2026-12-02

This section supersedes the earlier workflow-currentness statements for the source set below. It records the exact PR head observed before this addendum was committed; it is not an atomic repository snapshot and does not claim that every repository file was reviewed.

**PR #6 state at acquisition:** open, Draft, unmerged.  
**Observed head:** `d82a00c8f95b56488e2a9e991fe5282ece327b80`  
**Branch:** `phase3/architecture-completion-audit`

| Source read at the observed branch head | Blob SHA |
|---|---|
| DECISIONS_LOG.md | `967a29083b3760f34bb5e46d15dcb659d4c2194e` |
| PHASE3_EVIDENCE_ARTIFACT_SOURCE_AUTHORITY_AND_REVISION_CROSSWALK.md (pre-update) | `6357dd9c5d6f125218dd7f62b3d99983bdf1806a` |
| PHASE3_EVIDENCE_MANIFEST_CLAIM_GATE_STATE_CONSISTENCY_AUDIT.md | `e9dea2631b2c8414f5d10fc3ba7655bedebfb385` |
| PHASE3_CLAIM_EVIDENCE_ARTIFACT_MANIFEST_AND_CLOSURE_CHECKLIST.md | `25ed1ddfc9f4d3ae6f35e6eeebf30fdc30a64aea` |
| PHASE3_EVID_PACKET_TO_CLAIM_ACCEPTANCE_PREDICATE_INSTANTIATION_AUDIT.md | `a8d456664d39ffc3e658bc6f7b9d651a6ffcb824` |
| PHASE3_EVID_ACQUISITION_QUEUE_AND_DEPENDENCY_ORDER_AUDIT.md | `d447c0a9e54e0f6d674309582d3a37cc2e17183f` |
| PHASE3_STANDALONE_ARCHITECTURE_READINESS_GATE.md | `3e8c79f668470e1e92aff529cdc7b8b821424a4c` |
| PHASE3_STANDALONE_GATE_DEPENDENCY_AND_OWNER_DECISION_SEQUENCING_MATRIX.md | `05f21af35f6ad84c658f8b4e047e45c3f50a212a` |
| docs/README.md | `7f3565db5ec367218c63a1a13655f23734ccb521` |

### 12.1 Reconciliation result

- The packet-to-claim instantiation audit and acquisition queue already exist in the current branch. Therefore the earlier generic “prepare EVID packet envelopes” next-task wording is superseded as workflow metadata; it must not be repeated as if no packet work exists.
- The packet audit preserves all 30 existing EVID labels and their authority boundaries. It explicitly leaves owner/legal packets open, target/API packets blocked where scope is unselected, C-class enforcement blocked without implementation evidence, M-class measurement unauthorized, and Phase 5 fixtures unauthorized.
- The acquisition queue's immediate next action is limited to documentary packet-envelope preparation for owner-blocked decisions. This can specify receipt fields and acceptance/rejection rules, but cannot select options or manufacture approval.
- The Readiness Gate's staged D1–D5 handoff remains controlling. D2 is symbolic; D3 lacks applicable owner/legal/target receipts; D4 lacks approved finite maxima and measurement authorization; D5 remains downstream.
- DEC-004/026 continue to approve AU/VST3 as R1 product formats. DEC-043 continues to defer host-specific engineering/research until Standalone readiness is owner-approved.
- DEC-025 and DEC-042 remain unchanged. DECISIONS_LOG remains byte-identical at the pinned SHA above.
- Documentary readiness remains 7/66; R1 acceptance/release-gate traceability remains 124/124. These are documentary baselines, not executed verification.

### 12.2 Next bounded task

Prepare a **receipt-envelope completeness matrix** for the six already-identified owner/legal inputs (Q-P03/Q-L04/legal-IP, Q-T03, Q-P10 identity only, Q-T12, AC-AUD-028, and multiple-open-document policy). For each, list the exact question, authority, required scope/exclusions, evidence fields and downstream claims blocked. Do not choose an option, infer an owner response, authorize measurement, or close an EVID/Q-T/SG item. If the repository already contains an equivalent matrix, reconcile it rather than duplicating it.

No code, DSP, Plugin Shell, UI, AU/VST3 host work, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or merge is performed or authorized.
