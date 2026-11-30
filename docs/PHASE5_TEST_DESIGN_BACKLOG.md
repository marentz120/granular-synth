

## 16. Cross-host AU save/restore failure fixtures

The protocol and evidence record are defined in [PHASE3_CROSS_HOST_AU_SAVE_RESTORE_FAILURE_EVIDENCE_PROTOCOL.md](PHASE3_CROSS_HOST_AU_SAVE_RESTORE_FAILURE_EVIDENCE_PROTOCOL.md).

| Fixture family | Stimulus | Required observable/assertion | Gate |
|---|---|---|---|
| AU-SR-01 | Successful document save/reopen | All required DEC-025 recording and DEC-042 Freeze chunks round-trip with matching identity and bytes | DEC-025 / DEC-042 |
| AU-SR-02 | AUv3 fullStateForDocument returns nil | Record host save outcome, project dirty state and reopen result; no assumed cancellation | Q-T15 / Q-P09 |
| AU-SR-03 | AUv2 ClassInfoFromDocument getter returns non-success OSStatus | Exact API result and host save outcome recorded separately | Q-T15 / Q-P09 |
| AU-SR-04 | Document restore getter fails while ClassInfo preset exists | Observe restore fallback; parameter-only fallback cannot pass document completeness | DEC-025 |
| AU-SR-05 | Document property not overridden | Observe fullState fallback and verify actual required-chunk completeness | Q-T15 |
| AU-SR-06 | Save As, autosave, recovery and project duplication | Independent result for each host workflow | Q-P09 |
| AU-SR-07 | Save while recording is active | One coherent capture token and retained committed frames | DEC-025 |
| AU-SR-08 | Persisted Freeze round-trip | Original immutable Source Snapshot generation/range and bytes retained | DEC-042 |
| AU-SR-09 | Repeated AUv2 state reads | Owned CF references released; nested Data materialization observed rather than inferred | GS-NFR-008 |
| AU-SR-10 | Corrupt/incomplete document payload | No false complete restore or stale-state success | DEC-025 / Q-T15 |

These are planned fixtures, not formal AC IDs, executed tests or pass results. Host prototypes remain separately gated; no benchmark or payload threshold is introduced.


## 17. Cross-host VST3 state failure fixtures

The protocol and evidence record are defined in [PHASE3_VST3_STATE_FAILURE_PROPAGATION_EVIDENCE_PROTOCOL.md](PHASE3_VST3_STATE_FAILURE_PROPAGATION_EVIDENCE_PROTOCOL.md). The following are planned fixtures only; they are not formal AC IDs or executed tests.

| Fixture family | Stimulus | Required observable/assertion | Gate |
|---|---|---|---|
| VST3-SR-01 | Component getState success | Complete component container and required recording/Freeze chunks emitted | DEC-025/042 |
| VST3-SR-02 | Component getState write error after prefix | Non-success callback result; partial container never reported complete | Q-T15 |
| VST3-SR-03 | Controller getState failure after component success | Component/controller results and host save outcome recorded separately | Q-P09 |
| VST3-SR-04 | Truncated/corrupt component setState input | Candidate rejected; previous runtime preserved | DEC-025 |
| VST3-SR-05 | Positive short reads | Exact declared bytes reconstructed without omission/duplication | Q-T15 |
| VST3-SR-06 | Zero-progress read before declared end | Bounded termination; no spin; restore rejected | Q-T15 |
| VST3-SR-07 | Positive short writes | Exact bytes emitted over bounded calls | Q-T15 |
| VST3-SR-08 | Zero-progress or failing write | Non-success; partial output not reported complete | Q-T15 |
| VST3-SR-09 | Seek/tell failure, wrong position or int64 overflow | Stream operation rejected without offset alias | Q-T15 |
| VST3-SR-10 | Controller setComponentState/setState failure | Separate outcomes; no duplicate parameter echo or component mutation | Q-P09 |
| VST3-SR-11 | Component/controller generation mismatch | Controller cannot mirror a different component generation | Q-T15 |
| VST3-SR-12 | Offline state callback shares process thread | No lock/wait/unbounded work; context recorded | GS-NFR-001 |
| VST3-SR-13 | Memory admission rejects candidate | Previous runtime and required payloads remain authoritative | GS-NFR-001 |
| VST3-SR-14 | Save/reopen in Live, Bitwig and REAPER | Host result and exact required-payload round-trip captured | Q-P09 |

Host prototypes remain separately gated. No test execution, benchmark, error-code mapping or payload threshold is introduced.



## 18. VST3 non-parameter dirty-state notification fixtures

The protocol is defined in [PHASE3_VST3_DIRTY_STATE_NOTIFICATION_AND_SAVE_TRIGGER_AUDIT.md](PHASE3_VST3_DIRTY_STATE_NOTIFICATION_AND_SAVE_TRIGGER_AUDIT.md). Planned fixtures only; no formal AC IDs or test executions are created.

| Fixture family | Stimulus | Required observable/assertion | Gate |
|---|---|---|---|
| VST3-DS-01 | First committed recording frame | Persisted generation advances and optional host notification is issued on UI thread | DEC-025 / Q-P09 |
| VST3-DS-02 | Sustained recording | Dirty notifications coalesce; no host call from render | GS-NFR-001 |
| VST3-DS-03 | Freeze commit | Persisted generation includes original DEC-042 snapshot identity/range | DEC-042 |
| VST3-DS-04 | Parameter-only edit | Normal parameter path; no duplicate setDirty dependency | DEC-026 |
| VST3-DS-05 | Optional IComponentHandler2 absent | Unsupported capability recorded; local dirty generation retained | Q-P09 |
| VST3-DS-06 | setDirty non-success tresult | Raw result recorded; no false clean state or unbounded retry | Q-P09 |
| VST3-DS-07 | getState captures N while state advances to N+1 | N+1 remains pending and is reasserted after callback | Q-T15 / DEC-025 |
| VST3-DS-08 | Controller disconnect/reconnect | No call while disconnected; pending generation survives | GS-NFR-001 |
| VST3-DS-09 | Offline process-thread callback | No setDirty call from process context; UI dispatch feasibility recorded | Q-P09 |
| VST3-DS-10 | Save/Save As/autosave/quit/reopen | Host dirty indication, save callback, on-disk result and exact payload reopen recorded separately | Q-P09 / DEC-025 |
| VST3-DS-11 | Revert to proven clean baseline | Any setDirty(false) behavior observed without treating getState as commit acknowledgement | Q-P09 |

These fixtures are not host pass results, certification or benchmark authorization.


## 19. Standalone MIDI device and transport fixtures — DEC-043

Detailed scenarios are specified in [PHASE3_STANDALONE_MIDI_DEVICE_AND_TRANSPORT_LIFECYCLE_AUDIT.md](PHASE3_STANDALONE_MIDI_DEVICE_AND_TRANSPORT_LIFECYCLE_AUDIT.md). These are planned Phase 5 fixtures, not executed tests or formal AC IDs.

| Fixture range | Requirement linkage | Primary assertion | Evidence still needed |
|---|---|---|---|
| MIDI-DEV-01…04 | GS-MID-001/008, GS-NFR-001 | Endpoint identity, disconnect/reconnect generation, stale-event rejection and no silent substitution | macOS endpoint behavior and reconnect lifecycle |
| MIDI-DEV-05…06 | GS-MID-003/006, GS-NFR-001 | Incomplete parser state discarded; bounded event overload and panic recovery | NRPN/14-bit parser rules and measured queue capacity |
| MIDI-DEV-07…08 | GS-MID-001/002, GS-VOI-* | Shared-channel fan-out and MPE note/expression identity | MPE endpoint compatibility matrix |
| MIDI-DEV-09 | GS-MID-005, DEC-033 | Unmapped Program Change ignored | Performance-bank mapping test data |
| MIDI-DEV-10…11 | GS-MID-001/003, GS-NFR-001 | Concurrent endpoint producers use isolated SPSC queues; same-endpoint concurrency cannot use SPSC without a serialization guarantee | Selected API callback-concurrency evidence; reviewed bounded MPSC/serialization design if required |
| MIDI-DEV-12 | GS-MID-001/006, GS-NFR-001/005 | Per-source queue saturation is observable and isolated; no callback blocking; reserved Panic path remains available | Measured per-source burst/capacity and recovery acceptance |
| MIDI-DEV-13 | GS-MID-001/003, GS-NFR-001 | Queued events from a disconnected generation are rejected after reconnect | Endpoint generation transition and queue-drain evidence |
| MIDI-MEM-01 | GS-MID-001…003, GS-NFR-001/005 | Every fixed queue slot, aligned event stride and separately allocated metadata/recovery/mailbox/parser block is counted once | Concrete event-record layout and queue implementation design; no numeric capacity assumed |
| MIDI-MEM-02 | GS-MID-001/003, GS-NFR-001 | Insufficient global headroom rejects a candidate queue set before callback activation and preserves active streams | Admission-coordinator design and observable failure state |
| MIDI-MEM-03 | GS-MID-001/003, GS-NFR-001 | Distinct active, candidate and retiring queue generations are included in peak memory until producer/consumer quiescence | Disconnect/reconnect lifecycle and reader-retirement evidence |
| MIDI-MEM-04 | GS-MID-001, GS-NFR-001/005 | Checked queue-byte multiplication/addition and size_t narrowing reject overflow before allocation; callback storage never grows | Concrete layout, checked-arithmetic tests and allocation guards |
| MIDI-CLK-01…08 | GS-MID-007, DEC-039 | Start/Continue/Stop, exact two-beat timeout, SPP ignored, no free-run or implicit restart | Clock estimator, jitter/lock thresholds and MIDI hardware traces |
| MIDI-CLK-09…12 | GS-SEQ-005, GS-SEQ-001 | One active authority; no dual clock; generation-safe source handoff | Internal/MIDI Clock/Link integration and switch-while-running UX decision |
| MIDI-UX-01…02 | GS-MID-008, DEC-016/021 | Essential performance operations controller-only; disconnect does not erase mappings/state | Phase 4 workflow and generic-controller acceptance matrix |

The MIDI fixture family now contains 31 planned scenarios (27 existing device/clock/controller fixtures plus MIDI-MEM-01…04). No numeric pass thresholds, queue capacity, tempo range, jitter tolerance, NRPN timeout or source-switch phase policy is assigned. Existing 71 unlinked R1 requirements remain tracked; this fixture catalogue does not silently mark them formally covered.


## 20. Standalone audio rate, decoder and deterministic resource admission fixtures

Detailed fixture definitions and expected contracts are in [PHASE3_STANDALONE_AUDIO_RATE_DECODE_AND_RESOURCE_ADMISSION_AUDIT.md](PHASE3_STANDALONE_AUDIO_RATE_DECODE_AND_RESOURCE_ADMISSION_AUDIT.md). These are Phase 5/7 planning fixtures only; they are not executed tests or formal acceptance-criteria pass records.

| Fixture family | Coverage | Required observable/assertion | Gate |
|---|---|---|---|
| SA-AUD-01…05 | Native source-rate playback at mismatched rates; reverse/pitch/scan/loop boundaries | Correct duration/pitch/phase, no out-of-bounds reads or uncontrolled discontinuity/aliasing | Q-T04 |
| SA-AUD-06…08 | Device-rate, buffer and channel reconfiguration | Generation-safe prepare/publish; actual callback never exceeds prepared capacity; unsupported config fails cleanly | Q-T17 / DEC-043 |
| SA-AUD-09…11 | AudioToolbox WAV/AIFF/FLAC and minimum OS/CPU parity | Exact metadata/frame count; corrupt/unsupported files rejected; FLAC fallback decision based on actual evidence | Q-T16 |
| SA-AUD-12…16 | Six-minute source, four-layer coexistence, replacement, Freeze/record/save, device negotiation and physical loopback latency | Checked memory ledger; peak admission or safe rejection; retained generations not freed early; physical latency separated from algorithmic latency | Q-T07/Q-T17 / GS-NFR-008 |
| SA-GRN-01…10 | Maximum-valid grain demand, four-layer fairness, full-pool overload, deterministic replay across callback partitions, retirement saturation and burst isolation | Fixed pool remains bounded; deterministic policy and tie-breaking; no RT allocation/lock/destruction | Q-T07 / GS-NFR-001/003/005 |

The 26 fixture IDs are planning identifiers only. No reference-machine benchmark, hardware device test or Phase 5 execution is authorized by this addition.


## 21. Standalone parameter registry and state identity fixtures

Detailed contracts are in [PHASE3_STANDALONE_PARAMETER_REGISTRY_AND_STATE_CONTRACT_AUDIT.md](PHASE3_STANDALONE_PARAMETER_REGISTRY_AND_STATE_CONTRACT_AUDIT.md). These are planning fixtures only; no implementation or test pass is claimed.

| Fixture family | Coverage | Required observable/assertion | Gate |
|---|---|---|---|
| PAR-01…04 | Inventory completeness, duplicate IDs, grammar and reorder/insert stability | Registry rejects invalid/duplicate IDs; descriptor ordering never changes identity | Q-T12 |
| PAR-05…08 | Display-name changes, units/ranges/defaults, normalized conversion, invalid values | Semantic IDs remain stable; conversions are finite and deterministic | Q-T12 / GS-NFR-006 |
| PAR-09…10 | Project/preset save-reopen, unknown/deprecated ID migration | Known values survive; unknown values report compatibility and never retarget | DEC-025 / Q-T15 |
| PAR-11…12 | MIDI Learn eligibility and parameter event ordering under load | Only midiMappable parameters selectable; bounded deterministic event publication | DEC-021 / Q-T12 |
| PAR-13…15 | Audio-thread instrumentation, undo/redo, structural command separation | No string lookup/allocation/lock/logging in render; structural actions are not continuous parameters | GS-NFR-001 / IF-02/03 |

Numeric AU/VST3 host IDs, host parameter gestures and host automation validation remain deferred under DEC-043. These 15 fixture IDs are not executed tests or formal AC pass records.


## 22. R1 parameter-family inventory and Q-T12 completeness fixtures

Detailed source reconciliation is in [PHASE3_R1_PARAMETER_FAMILY_INVENTORY_AND_QT12_COMPLETENESS_AUDIT.md](PHASE3_R1_PARAMETER_FAMILY_INVENTORY_AND_QT12_COMPLETENESS_AUDIT.md); the current inventory has 219 numbered entries (218 descriptor candidates plus one controller alias) in [PHASE3_R1_PARAMETER_DESCRIPTOR_MANIFEST_CANDIDATE.md](PHASE3_R1_PARAMETER_DESCRIPTOR_MANIFEST_CANDIDATE.md). Position/Pan scope is audited in [PHASE3_QT12_PERFORMANCE_POSITION_AND_SPATIAL_SCOPE_AUDIT.md](PHASE3_QT12_PERFORMANCE_POSITION_AND_SPATIAL_SCOPE_AUDIT.md). These are planning/review artifacts only; no approved registry, implementation or test pass is claimed.

| Fixture | Coverage | Required observable/assertion | Gate |
|---|---|---|---|
| PREG-01…04 | Requirement coverage, semantic-vs-instance identity, cardinality expansion, R1/deferred filtering | Every R1 stored parameter is represented once; repeated instances expand deterministically; deferred/host-only fields are excluded | Q-T12 / DEC-043 |
| PREG-05…08 | Descriptor metadata, derived values, structural commands, modulation destinations | Missing metadata is explicitly OPEN; derived/structural values are excluded; eligible destination set reconciles with GS-MOD-005 | Q-T12 / GS-MOD-005 / IF-03 |
| PREG-09…12 | MIDI eligibility, requirement links, source-preserved ranges/defaults, instance identity | Controller-only essential controls are mapped; every row has source IDs; generated inventory is stable and does not duplicate semantic identity | DEC-016/021 / Q-T12 |
| PREG-13…15 | Persistence scope, invalid/deprecated values, deterministic generation | Patch/Multi/Pattern/Project ownership is explicit; invalid values never silently retarget; inventory diff is reproducible | DEC-022/025 / Q-T12 |

The candidate inventory is not a one-row-per-unique-parameter registry: it has 218 descriptor candidates plus one controller alias, and remaining aliases/composite scope prevent treating that total as the final unique count. The expanded instance count, modulation destination count and unique MIDI-target count remain separate open metrics. PREG fixtures are not executed tests or acceptance passes.

## 23. Cross-domain Resource Coordinator admission transaction fixtures — 2026-11-29

Detailed contracts and lifecycle oracles are in [PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md](PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md). These are planning fixtures only; none has been executed.

| Fixture | Requirement linkage | Scenario | Required observable/assertion |
|---|---|---|---|
| RES-ADM-01 | GS-NFR-001/005/008 | Concurrent non-RT admission requests compete for shared headroom | Admission is linearizable; aggregate reservations never exceed the declared ledger envelope |
| RES-ADM-02 | GS-NFR-005/008; GS-SMG-001…021 | One multi-category reservation bundle cannot fit | Whole bundle rejected; no partial reservation or domain activation remains |
| RES-ADM-03 | GS-SMG-001…006; GS-ARC-006 | Shared immutable sample, aliases and materialized copy coexist | Shared payload counted once; copy counted separately; aliases are not copies |
| RES-ADM-04 | GS-NFR-008 | Actual prepared size is below its estimate | Reconcile exact use and release unused reservation only after confirming it was not materialized |
| RES-ADM-05 | GS-NFR-001/005 | Actual prepared size exceeds reservation | Candidate rejected before publication; old active generation remains unchanged |
| RES-ADM-06 | GS-SMG-001…021; GS-PRS-001…009 | Cancel or supersede a candidate during preparation | Candidate disposed before reservation release; stale completion cannot publish |
| RES-ADM-07 | GS-NFR-001/005 | Publication rejected by stale generation or bounded-queue saturation | Old runtime remains authoritative; candidate ownership/reservation survive until disposal |
| RES-ADM-08 | GS-NFR-001/005/008 | Publication succeeds while old readers still exist | Same allocation identity becomes active; old generation remains charged until retirement |
| RES-ADM-09 | GS-SMG-007…021; GS-MID-001…006; GS-ARC-006/007 | Sample, recording, Freeze, state I/O, MIDI reconnect and render reconfiguration overlap | Aggregate peak uses the union of simultaneously live physical allocations and capacity leases |
| RES-ADM-10 | GS-NFR-001/005 | Retirement queue/fallback capacity is saturated | New structural replacement is rejected/deferred before an unretirable old generation can be created |
| RES-ADM-11 | GS-PRS-001…009; DEC-025 | Standalone file save and host-owned stream failure paths | Reservation release follows serializer disposal; persistence completion remains distinct from runtime publication |
| RES-ADM-12 | GS-SMG-021; DEC-042; AC-AUD-028 | Global Freeze mixed-preparation path before owner decision | No subset/all-or-nothing publication result is assumed; fixture remains blocked until AC-AUD-028 is resolved |
| RES-ADM-13 | GS-SMG-007…021; GS-NFR-001/005/008 | Multiple serializers/copy readers lease overlapping pages from one source generation | Physical bytes and pinned-page capacity count distinct pages once; each reader has a lease record; the page is reusable only after the final valid lease |
| RES-ADM-14 | GS-SMG-007…021; DEC-025/042 | One required page in a multi-source capture cannot be leased | Partial acquisition rolls back off-render; no snapshot descriptor is published; source/recording remain valid |
| RES-ADM-15 | GS-SMG-007…021; GS-NFR-001/005 | Ring wrap while pages are leased | Writer uses separately reserved writable capacity and never waits or overwrites; admission rejects capture if retention plus writable headroom cannot be guaranteed |
| RES-ADM-16 | GS-SMG-001…006; GS-NFR-001/005 | Structural replacement when retirement credits/fallback slots are saturated | No safe-point swap occurs; old generation remains active; no retirement entry is overwritten |
| RES-ADM-17 | GS-SMG-001…021; GS-PRS-001…009; GS-NFR-001/005 | Retired generation still has readers; stale/duplicate completion arrives | Physical bytes and retirement credit remain charged until all valid readers quiesce and collector disposal completes; no double release |
| RES-ADM-18 | GS-NFR-001/005/008; DEC-025/042 | Admission, prepare, publish, retire and persistence fail at distinct boundaries | Each status has one authoritative owner; admission success is not operation success; prior valid state is preserved and render never waits |

No numeric threshold, concurrency count, process-memory budget, allocator primitive or test result is assigned by this fixture catalogue.

## 24. Bounded retirement and completion-capacity fixtures — 2026-11-29

Detailed inventory, equations and safety proof: [PHASE3_BOUNDED_RETIREMENT_AND_COMPLETION_CAPACITY_PROOF.md](PHASE3_BOUNDED_RETIREMENT_AND_COMPLETION_CAPACITY_PROOF.md). These fixtures are planned only.

| Fixture | Requirement linkage | Scenario | Required observable/assertion |
|---|---|---|---|
| RES-ADM-19 | GS-NFR-001/005/008; GS-SMG-001…021; GS-MID-001…006; GS-PRS-001…009 | Audit all Standalone retirement producers and reader classes | Every class has an owner, generation identity, release event and finite-bound status; no unlisted reader can retain an object |
| RES-ADM-20 | GS-NFR-001/005/008 | Exercise enforced per-domain outstanding-operation and displacement maxima | Outstanding retirement units never exceed R_max; next operation is rejected/deferred before publication |
| RES-ADM-21 | GS-NFR-001/005 | Exhaust retirement ticket, handoff, collector or terminal-completion capacity before a structural swap | No swap occurs; old generation remains authoritative; no callback waits or overwrites an outstanding record |
| RES-ADM-22 | GS-SMG-001…021; GS-ARC-006/007; GS-NFR-008 | Multiple aliases/readers share one allocation while a transaction displaces multiple distinct generations | Tickets follow distinct generations; reader/lease records follow independent readers; physical bytes are counted once per allocation |
| RES-ADM-23 | GS-NFR-001/005/008; GS-PRS-001…009 | Saturate preparation, publication, reader-release and retirement completion paths independently and concurrently | Every admitted operation retains a durable completion/ownership record; no lost acknowledgement, premature release or RT wait |
| RES-ADM-24 | GS-NFR-001/005/008 | Reader or collector remains non-quiescent while new replacements arrive | Credit stays occupied; later admissions are backpressured before swap; no early destruction, reuse or overwrite |
| RES-ADM-25 | GS-SMG-007…021; GS-MID-001…006; GS-ARC-006/007; GS-PRS-001…009; DEC-042 | State restore and four-layer Freeze overlap sample, MIDI and render retirement | Aggregate capacity covers the union of distinct generations/records; AC-AUD-028 outcome is not inferred |

No numeric threshold, capacity, callback guarantee or test result is assigned. These fixtures do not authorize Phase 5 execution.

## 25. Standalone admission concurrency-envelope fixtures — 2026-11-29

Detailed scenarios and resource oracles are in [PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md](PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md). All fixtures below are planned only and do not authorize Phase 5 execution.

| Fixture | Requirement / decision trace | Scenario | Required oracle |
|---|---|---|---|
| RES-ADM-26 | DEC-020/042; GS-SMG-007…021; GS-NFR-001/005/008 | Per-layer Freeze while recording continues | Recorder remains independent; leases, snapshot staging and writable capacity coexist; no leased-page overwrite or RT wait |
| RES-ADM-27 | DEC-025; GS-PRS-001…009; GS-SMG-009/017/020 | Save captures generation N while recording advances to N+1 | Committed-frame watermark is stable; N+1 remains dirty; writer and serializer reservations/completions remain distinct |
| RES-ADM-28 | DEC-025/042; GS-PRS-001…009; GS-SMG-021 | Save reads a Freeze snapshot while a later document mutation occurs | Exact snapshot generation remains valid until all independent readers release their leases |
| RES-ADM-29 | DEC-020/042; GS-SMG-021; AC-AUD-028 | Global Freeze across four layer participants | One root transaction, four participants, one logical boundary; mixed-preparation outcome is not inferred |
| RES-ADM-30 | GS-SMG-001…006; GS-GRN-001…020; GS-SMP-001…004; GS-NFR-001/005 | Sample replacement while old voices/grains/Sampler heads retain the prior sample | Active/candidate/retiring allocations are charged; old sample is not reclaimed before quiescence |
| RES-ADM-31 | DEC-043; GS-PLT-001…004; GS-NFR-001/005/008 | Device reconfiguration while an old render callback is in flight | Complete candidate generation is admitted; old generation remains valid through callback quiescence; no half-publish or RT resize/free |
| RES-ADM-32 | DEC-043; GS-MID-001…006; GS-NFR-001/005 | MIDI reconnect while old producers and the audio consumer retain the old queue set | Active/candidate/retiring queue sets are accounted; stale generation rejected; no concurrent SPSC writers or lost completion |
| RES-ADM-33 | DEC-025/042; GS-PRS-001…009; GS-NFR-001/005 | Restore candidate fails while current runtime remains active | Candidate is disposed before reservation release; prior runtime remains authoritative; no multi-document policy is assumed |
| RES-ADM-34 | GS-NFR-001/005/008; GS-SMG-001…021; GS-PRS-001…009 | Root restore launches sample/decode/render child work while other domains request admission | One serialized ledger prevents double spending; child work inherits root reservation; aggregate peak remains within envelope |
| RES-ADM-35 | GS-NFR-001/005/008; GS-SMG-001…021; GS-PRS-001…009 | Candidate is superseded while old readers/retirement work remain outstanding | Stale candidate cannot publish; bytes/credits remain charged until disposal/quiescence; next request is rejected/deferred at the enforced cap |

No numeric threshold, concurrency maximum, test result or owner policy is assigned. These fixtures remain unexecuted.


## 26. Reservation-enforced materialization fixtures — 2026-11-29

Detailed contract and failure semantics: [PHASE3_RESERVATION_ENFORCED_MATERIALIZATION_AUDIT.md](PHASE3_RESERVATION_ENFORCED_MATERIALIZATION_AUDIT.md). These fixtures are planned only and do not authorize Phase 5 execution.

| Fixture | Requirement linkage | Scenario | Required oracle |
|---|---|---|---|
| RES-MAT-01 | GS-NFR-005/008; GS-SMG-001…006 | Exact-size sample allocation | Full extent/known overhead is admitted before allocation; reserved bytes transition to materialized bytes without a second charge |
| RES-MAT-02 | GS-NFR-005/008; GS-SMG-001…006 | Variable-size or chunked decode | Every output chunk has a permit before materialization; cumulative output stays within the root envelope |
| RES-MAT-03 | GS-NFR-001/005; GS-SMG-001…006 | Decoder needs capacity beyond the current permit | Extension is admitted before the next allocation; denial aborts the unpublished candidate and preserves the active sample |
| RES-MAT-04 | GS-NFR-005/008; GS-SMG-001…021 | Buffer growth may move the allocation | Peak includes old + new + workspace until old storage is disposed |
| RES-MAT-05 | GS-NFR-001/005/008; GS-PRS-001…009 | Mid-decode/migration failure or cancellation | Partial candidate blocks remain charged until off-RT disposal; stale completion cannot publish |
| RES-MAT-06 | GS-NFR-008; GS-SMG-001…006 | Decoder-private workspace is opaque | Unknown workspace is explicit; no complete process-memory-bound claim or Q-T16 closure |
| RES-MAT-07 | GS-NFR-001/005/008; GS-PRS-001…009; DEC-025/042 | Corrupt/compressed chunk declares excessive expanded output | Checked arithmetic and bounded output reject before oversized materialization; prior runtime and required payloads remain intact |
| RES-MAT-08 | GS-NFR-001; GS-MID-001…006 | Allocation/growth is attempted from render or MIDI callback context | Guard reports violation; no coordinator call, allocation, resize, free or blocking wait occurs |

No numeric threshold, allocator/decoder choice, test execution, benchmark or owner policy is assigned.


## 27. Materialization permit lifecycle and idempotent accounting fixtures — 2026-11-29

Detailed state machine and conservation rules: [PHASE3_MATERIALIZATION_PERMIT_LIFECYCLE_AND_IDEMPOTENT_ACCOUNTING_AUDIT.md](PHASE3_MATERIALIZATION_PERMIT_LIFECYCLE_AND_IDEMPOTENT_ACCOUNTING_AUDIT.md). These fixtures are planned only and do not authorize Phase 5 execution.

| Fixture | Requirement linkage | Scenario | Required oracle |
|---|---|---|---|
| RES-MAT-09 | GS-NFR-005/008 | Duplicate Issue/Claim retry | Identical request/attempt returns one permit/claim; conflicting payload or second attempt cannot spend the same extent |
| RES-MAT-10 | GS-NFR-001/005/008 | Concurrent child workers under one root | Disjoint permits cannot exceed the root envelope; record/completion capacity is reserved before claim |
| RES-MAT-11 | GS-NFR-005/008; GS-SMG-001…006 | Allocator failure with definitive no-block result | Permit extent returns to the root once; duplicate failure acknowledgement causes no second ledger decrement |
| RES-MAT-12 | GS-NFR-001/005/008; GS-PRS-001…009 | Cancellation races a claimed allocation / worker outcome is unknown | Full extent remains charged until definitive reconciliation; no premature retry, release or publication |
| RES-MAT-13 | GS-NFR-005/008; GS-SMG-001…021; GS-PRS-001…009 | Duplicate/conflicting materialization completion | Identical replay is idempotent; conflicting extent/identity is quarantined and cannot double-count or publish |
| RES-MAT-14 | GS-NFR-005/008; GS-SMG-001…021 | Duplicate or stale allocation release | One allocation generation is released once; stale token/address reuse cannot release a newer allocation |
| RES-MAT-15 | GS-NFR-001/005/008; GS-SMG-001…021; GS-PRS-001…009 | Partial chunked decode/copy failure | Each successful chunk remains charged under its own identity until disposal; failed chunk does not erase earlier allocations |
| RES-MAT-16 | GS-NFR-005/008; GS-ARC-006/007; GS-PRS-001…009 | Root close with outstanding permit, lease, job or retirement/completion record | Close/release is rejected or deferred until all child obligations are terminal; unused remainder is released once |
| RES-MAT-17 | GS-NFR-005/008; GS-SMG-001…006; GS-PRS-001…009 | Duplicate extension request and stale-generation replay | Same extension ID returns one decision; conflicting replay/stale generation cannot expand or spend the envelope |

No numeric threshold, allocator/decoder choice, synchronization primitive, test execution, benchmark or owner policy is assigned.



## 28. Bounded permit and completion-record capacity fixtures — 2026-11-29

Detailed symbolic bounds and lifecycle rules are defined in [PHASE3_BOUNDED_PERMIT_AND_COMPLETION_RECORD_CAPACITY_PROOF.md](PHASE3_BOUNDED_PERMIT_AND_COMPLETION_RECORD_CAPACITY_PROOF.md). The following are planned fixtures only, not formal AC IDs or executed tests.

| Fixture | Stimulus | Required observable/assertion | Gate |
|---|---|---|---|
| RES-MAT-18 | Permit/idempotency capacity exhausted | New issue is rejected before permit publication; no replayable result is evicted | GS-NFR-005/008 |
| RES-MAT-19 | Allocation-record slot unavailable before claim | Claim and allocator start are rejected; no physical block is created | GS-NFR-001/005/008 |
| RES-MAT-20 | Materialization outcome slot unavailable | Attempt does not start without a reserved terminal destination | GS-NFR-001/005/008 |
| RES-MAT-21 | Parallel child permits approach root/global limits | Aggregate record and byte use stays within admitted maxima; next child is rejected before claim | GS-ARC-006/007 |
| RES-MAT-22 | OutcomeUnknown plus retry/cancellation | Permit, attempt, allocation reservation, completion and bytes remain charged; no timeout release | GS-NFR-005/008 |
| RES-MAT-23 | Duplicate terminal result inside replay range | Original result is returned without another slot or ledger mutation | GS-NFR-005/008 |
| RES-MAT-24 | Stale result after generation fence/compaction | Old result is rejected and cannot recreate a permit or release a reused allocation | GS-NFR-005/008 |
| RES-MAT-25 | Root close and terminal-result compaction | Compaction waits for child/worker/producer fencing and consumed outcomes | GS-NFR-005/008; GS-PRS-001…009 |
| RES-MAT-26 | Materialized allocation outlives root | Allocation record and bytes transfer to persistent owner and remain until disposal | GS-SMG-001…021; GS-PRS-001…009 |
| RES-MAT-27 | Disposal completion capacity exhausted | Disposal is not dispatched without a result slot; allocation remains charged and render never waits | GS-NFR-001/005/008 |

No numeric threshold, replay TTL, allocator/decoder choice, synchronization primitive, test execution, benchmark or owner policy is assigned.


## 29. Capacity evidence and enforcement fixtures — 2026-11-29

See [PHASE3_CAPACITY_EVIDENCE_AND_ENFORCEMENT_MATRIX.md](PHASE3_CAPACITY_EVIDENCE_AND_ENFORCEMENT_MATRIX.md). These fixtures are planned only; they are not new R1 acceptance IDs and have not been executed.

| Fixture | Scenario | Required oracle | Requirement linkage |
|---|---|---|---|
| RES-CAP-01 | Root/child envelope reaches its enforced limit | Reject before candidate creation/child dispatch; prior document/runtime and ledger remain unchanged | GS-PRS-001…009; GS-NFR-005/008 |
| RES-CAP-02 | Sample decode/chunk/replacement reaches permit or decoder-workspace bound | No unpermitted project-owned allocation/publication; old sample remains active; opaque workspace is not assumed zero | GS-SMG-001…021; GS-NFR-001/005/008; Q-T16 |
| RES-CAP-03 | Restore/migration peak cannot coexist with current runtime | Reject candidate before over-capacity materialization/publication; preserve prior runtime/project | GS-PRS-001…009; DEC-025/042 |
| RES-CAP-04 | Recording/Freeze cannot reserve complete leases plus writable-page headroom | Publish no partial snapshot descriptor; rollback partial leases off RT; recorder does not wait or overwrite leased pages | GS-SMG-001…021; DEC-025/042 |
| RES-CAP-05 | Device/render candidate overlaps an old in-flight callback generation | Keep old generation charged until quiescence; reject candidate if complete envelope/retirement path cannot be reserved | GS-ARC-006/007; GS-NFR-001/005/008; Q-T17 |
| RES-CAP-06 | MIDI reconnect creates active/candidate/retiring producer generations | Do not enable candidate callbacks before complete queue-set admission; no unproven concurrent SPSC writers | GS-MID-001…008; GS-NFR-001/005/008 |
| RES-CAP-07 | Voice/grain pool reaches deterministic admission boundary | No callback allocation/growth/unbounded work; apply existing deterministic overload contract; numeric cap sourced only from authorized Q-T07 evidence | GS-ARC-006/007; GS-NFR-001/005/008; DEC-017/028 |
| RES-CAP-08 | Permit/replay/attempt/allocation/completion/retirement metadata saturates | Reject before next async/publication boundary; do not evict replayable results or lose completions | GS-NFR-001/005/008; GS-SMG-001…021; GS-PRS-001…009 |
| RES-CAP-09 | Required cross-domain overlap reaches global peak vector | Deduplicate physical allocations; retain independent lease/non-byte charges; atomically reject next bundle when any dimension is full | GS-ARC-006/007; GS-SMG-001…021; GS-PRS-001…009 |
| RES-CAP-10 | Global Freeze has mixed preparation outcomes before AC-AUD-028 approval | Keep policy unresolved; do not assert successful-subset or all-or-nothing behavior | DEC-020/042; GS-SMG-021; AC-AUD-028 |

No benchmark, hardware test, implementation or Phase 5 execution is authorized or claimed by this fixture list.


## 30. Replay compaction and generation-fencing fixtures — 2026-11-29

Detailed protocol: [PHASE3_REPLAY_COMPACTION_AND_GENERATION_FENCING_AUDIT.md](PHASE3_REPLAY_COMPACTION_AND_GENERATION_FENCING_AUDIT.md). These are planned design fixtures only; they are not formal AC IDs and do not authorize Phase 5 execution.

| Fixture | Scenario | Required observable/assertion | Requirement linkage |
|---|---|---|---|
| RES-REPLAY-01 | Identical retry inside retained window | Return original result; one side effect and ledger transition | GS-NFR-005/008 |
| RES-REPLAY-02 | Same identity with conflicting payload/kind | Reject conflict; preserve original record and accounting | GS-NFR-005/008 |
| RES-REPLAY-03 | Out-of-order completion with lower unresolved gap | Watermark stops before gap; later result remains retained | GS-NFR-005/008 |
| RES-REPLAY-04 | Result acknowledged while old worker can still write | Completion destination is not reused prematurely | GS-NFR-001/005/008 |
| RES-REPLAY-05 | Delayed old sequence after compaction | Reject stale before permit/allocation/byte-ledger mutation | GS-NFR-005/008 |
| RES-REPLAY-06 | Producer epoch retirement and sequence rollover | Fence old epoch before non-reused new epoch; no wrap or alias | GS-NFR-005/008 |
| RES-REPLAY-07 | Root closes with live materialized allocation | Transfer allocation/disposal identity to persistent owner; retain `I_persist_max` | GS-SMG-001…021; GS-PRS-001…009 |
| RES-REPLAY-08 | OutcomeUnknown races cancel/retry/compaction | No watermark advance or capacity release before definitive reconciliation | GS-NFR-001/005/008 |
| RES-REPLAY-09 | Replay namespace/window reaches capacity | Reject before side effect; do not overwrite records or block callbacks | GS-NFR-001/005/008 |

No test was executed; no replay window, timeout, benchmark, worker model or implementation is selected.


## 31. Replay namespace and worker-termination fixtures — 2026-11-29

Detailed contract: [PHASE3_REPLAY_NAMESPACE_CAPACITY_AND_WORKER_TERMINATION_PROOF.md](PHASE3_REPLAY_NAMESPACE_CAPACITY_AND_WORKER_TERMINATION_PROOF.md). These are planned design fixtures only; they are not formal AC IDs and do not authorize Phase 5 execution.

| Fixture | Scenario | Required observable/assertion | Requirement linkage |
|---|---|---|---|
| RES-WORK-01 | Cancellation requested during an active attempt | No execution, writer, result or allocation capacity is released solely by cancellation | GS-NFR-001/005/008 |
| RES-WORK-02 | Terminal result visible while worker may still write | Completion destination remains reserved until a valid separate WriterFence | GS-NFR-001/005/008 |
| RES-WORK-03 | WriterFence precedes result consumption | Destination remains reserved until coordinator consumption/reconciliation | GS-NFR-005/008 |
| RES-WORK-04 | Result consumed before WriterFence | Result is reconciled, but destination generation is not reused | GS-NFR-001/005/008 |
| RES-WORK-05 | Executor join or close-and-drain establishes a fence | Fence covers exact epoch, accepted tasks and deferred callbacks; no late writer remains | GS-NFR-001/005/008 |
| RES-WORK-06 | Old worker reports after root/producer generation changes | Stale result rejected before permit/allocation/ledger mutation; old destination retained until fenced | GS-NFR-005/008 |
| RES-WORK-07 | Duplicate terminal publication/delivery | One authoritative outcome and one ledger transition; no write into a reused destination | GS-NFR-005/008 |
| RES-WORK-08 | Worker abandons/crashes with OutcomeUnknown | Conservative permit, attempt, completion and byte charges remain; no timeout release | GS-NFR-001/005/008 |
| RES-WORK-09 | Root close races queued/running/unfenced child attempt | Close/compaction deferred until drain/reconciliation or bounded persistent transfer | GS-PRS-001…009; GS-NFR-005/008 |
| RES-WORK-10 | Job, execution or completion capacity saturated | Reject before dispatch; old runtime remains valid; no RT wait, fallback allocation or overwrite | GS-NFR-001/005/008 |

No test was executed; no executor, worker count, timeout, benchmark or implementation is selected.


## 32. Worker-boundary inventory and callback/reader fence fixtures — 2026-11-29

Detailed contract: [PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md](PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md). Planned design fixtures only; not formal AC IDs and not authorization to execute Phase 5.

| Fixture | Scenario | Required observable/assertion | Requirement linkage |
|---|---|---|---|
| RES-FENCE-01 | Inventory completeness | Every dispatch, callback activation and reader registration has a named owner, generation, capacity reservation and applicable fence | GS-NFR-001/005/008 |
| RES-FENCE-02 | Child decode/analysis under one restore root | Root reservation is inherited; no duplicate headroom charge; attempts retain separate completion/reader records | GS-PRS-001…009; GS-SMG-001…021 |
| RES-FENCE-03 | Cancel sample decode after partial materialization | Partial bytes remain charged until side effects close and disposal completes; active sample remains unchanged | GS-SMG-001…006; GS-NFR-001/008 |
| RES-FENCE-04 | Cancel analysis while source is read | Source lease remains until reader quiescence; stale result cannot occupy publication slot | GS-SMG-001…006; GS-NFR-005/008 |
| RES-FENCE-05 | Close restore root with child attempts pending | No root compaction or candidate release before termination, fence, result reconciliation and disposal/transfer | GS-PRS-001…009; GS-NFR-005/008 |
| RES-FENCE-06 | Cancel save during serialization/copy | Leases and staging remain charged until every reader stops; no false save success | DEC-025; GS-PRS-001…009 |
| RES-FENCE-07 | Freeze and export read same source | Each reader has its own lease; one cancellation cannot release another reader's protection | DEC-020/042; GS-SMG-001…021 |
| RES-FENCE-08 | New device configuration prepared while old callback remains in flight | Old generation remains charged until audio-consumer quiescence | GS-ARC-006/007; GS-NFR-001/008 |
| RES-FENCE-09 | MIDI unregister with callback in flight | Old queue set remains until producer quiescence and audio-consumer drain | GS-MID-001…008; GS-NFR-001/008 |
| RES-FENCE-10 | Destructor schedules deferred cleanup | Disposal remains pending until nested obligation is represented, fenced and consumed or transferred | GS-SMG-001…021; GS-NFR-001/005/008 |
| RES-FENCE-11 | Shutdown with unresolved worker/save | No implicit save success or premature resource release; recovery evidence retained | GS-PRS-001…009; GS-NFR-001/008 |
| RES-FENCE-12 | Job/completion/reader/producer capacity saturation | Reject before dispatch/registration; no fallback allocation, overwrite or RT wait | GS-NFR-001/005/008 |
| RES-FENCE-13 | Stale completion after root close | Reject before current-ledger mutation; old destination retained until exact fence/reconciliation | GS-NFR-005/008; GS-SMG-001…021 |

No test was executed. No executor, callback API, capacity, benchmark or implementation is selected.


## 33. Executor close/drain and callback-quiescence fixtures — 2026-11-29

Detailed contract: [PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md](PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md). Planned design fixtures only; not formal AC IDs and not authorization to execute Phase 5.

| Fixture | Scenario | Required observable/assertion | Requirement linkage |
|---|---|---|---|
| RES-QUIESCE-01 | Executor admission closes while submitters race | No task accepted after close linearization; every accepted task has a reserved identity/destination | GS-NFR-001/005/008 |
| RES-QUIESCE-02/03 | Queued or running operation receives cancellation | Job/completion charges remain until actual terminal execution and side-effect closure | GS-NFR-001/005/008 |
| RES-QUIESCE-04/05 | Completion delivery or drain barrier races new submission | Destination remains valid through final delivery; admission seal prevents barrier bypass | GS-NFR-005/008 |
| RES-QUIESCE-06 | Parent schedules nested/deferred work | Root cannot close until child work is represented, fenced and reconciled | GS-PRS-001…009; GS-SMG-001…021 |
| RES-QUIESCE-07 | Callback entry races generation invalidation | Context remains valid until entry closure and all prior invocations return | GS-NFR-001/008 |
| RES-QUIESCE-08/09 | Core Audio stop/destroy while IOProc is in flight | Stop/destroy status alone cannot release old callback/render memory without exact fence evidence | GS-ARC-006/007; GS-NFR-001/008 |
| RES-QUIESCE-10/11 | Core MIDI disconnect/dispose while receive callback is in flight | Old refCon/queue generation remains until producer quiescence and audio-consumer drain | GS-MID-001…008 |
| RES-QUIESCE-12 | Property-listener removal races queued work | Listener context remains valid until the exact callback queue/generation is drained | GS-ARC-006/007; GS-NFR-001/008 |
| RES-QUIESCE-13 | AudioConverter disposal races active conversion/input callback | Dispose is deferred until active call and callback access end | GS-SMG-001…006; GS-NFR-001/008 |
| RES-QUIESCE-14 | Producer quiescent but audio consumer retains old records | Queue storage remains charged until consumer drain/retirement | GS-MID-001…008; GS-NFR-001/005/008 |
| RES-QUIESCE-15 | Shutdown stop/drain fails or returns OutcomeUnknown | Contexts/bytes remain quarantined; no false save/close success or early release | GS-PRS-001…009; GS-NFR-001/005/008 |

No fixture was executed; no executor, API, timeout, numeric capacity or implementation is selected.
## 34. Callback-context reclamation and deterministic oracle fixtures — 2026-11-29

Detailed proposal: [PHASE3_CALLBACK_CONTEXT_RECLAMATION_PROTOCOL_AND_TEST_ORACLE.md](PHASE3_CALLBACK_CONTEXT_RECLAMATION_PROTOCOL_AND_TEST_ORACLE.md). Planned design fixtures only; not formal R1 acceptance IDs and not authorization to execute Phase 5.

| Fixture | Scenario | Required observable/assertion | Requirement linkage |
|---|---|---|---|
| RES-CTX-01 | Callback entry races payload-admission seal | Exactly one linearized outcome: admitted and counted before seal, or denied after seal with no payload read | GS-NFR-001/008; GS-ARC-006/007 |
| RES-CTX-02 | Admitted callback is still active at seal | Payload remains valid until the admitted invocation releases after its final access | GS-NFR-001/008 |
| RES-CTX-03 | Late callback reaches anchor after payload seal | Anchor remains valid; invocation is denied before payload dereference | GS-ARC-006/007; GS-MID-001…008 |
| RES-CTX-04 | In-flight count is zero while admission remains open | Zero is not treated as stable; payload remains retained | GS-NFR-001/008 |
| RES-CTX-05 | External source fence is missing/unknown | Anchor remains charged; payload retires only if a separate safe anchor can reject late entry | GS-NFR-001/005/008 |
| RES-CTX-06 | External fence precedes return of an already-entered invocation | Anchor remains alive until that invocation returns | GS-NFR-001/008 |
| RES-CTX-07 | Anchor count reaches zero before external no-future-entry proof | Anchor is not reclaimed because another invocation may still begin | GS-ARC-006/007; GS-MID-001…008 |
| RES-CTX-08 | MIDI producer quiescent, audio consumer still owns old records | Queue generation remains charged until consumer drain and reader release | GS-MID-001…008; GS-NFR-001/005 |
| RES-CTX-09 | Audio consumer drained, producer callback still possible | Queue/anchor storage remains charged until producer fence and callback drain | GS-MID-001…008; GS-NFR-001/008 |
| RES-CTX-10 | Callback schedules deferred child work and returns | Child has independent pre-reserved identity, completion and payload/reader ownership | GS-PRS-001…009; GS-NFR-005/008 |
| RES-CTX-11 | Stale callback arrives after generation replacement | Reject before payload access, current-generation mutation or ledger decrement | GS-NFR-005/008 |
| RES-CTX-12 | Stop/unregister/drain fails or returns OutcomeUnknown | No early release or false close; unresolved anchor/payload/queue obligations remain charged | GS-PRS-001…009; GS-NFR-001/005/008 |
| RES-CTX-13 | Anchor/admitted-use capacity saturates | Reject/defer before registration activation; no callback allocation or wait | GS-NFR-001/005/008 |
| RES-CTX-14 | Duplicate release/completion races generation reuse | One exact identity is reconciled once; stale/duplicate event cannot decrement new generation | GS-NFR-005/008 |

Oracle requirements: generation-tagged event trace; deterministic barriers around acquire/seal, external fence and final return; assertion that every payload dereference has a matching admitted permit; stable-zero checks only after the relevant gate/fence; independent producer/consumer/reader assertions; exact-once ledger reconciliation; and RT trace rejection of wait/join/drain/allocation/free/ledger access/unbounded retry. Canary/poison checks are supplemental, not the proof.

No fixture was executed; no harness, callback code, benchmark, hardware test or Phase 5 run was performed.


## 35. Per-domain callback admission and seal-boundary fixtures — 2026-11-29

Detailed proposal: [PHASE3_PER_DOMAIN_CALLBACK_ADMISSION_AND_SEAL_BOUNDARY_MATRIX.md](PHASE3_PER_DOMAIN_CALLBACK_ADMISSION_AND_SEAL_BOUNDARY_MATRIX.md). Planned design fixtures only; not formal R1 acceptance IDs and not authorization to execute Phase 5.

| Fixture | Scenario | Required observable/assertion | Requirement linkage |
|---|---|---|---|
| RES-DOMAIN-01 | IOProc Stop returns while callback is held in flight | Old anchor/payload remain valid; no early byte or record release | GS-ARC-006/007; GS-NFR-001/008 |
| RES-DOMAIN-02 | IOProc DestroyIOProcID with a prior invocation outstanding | Destroy status alone does not satisfy anchor invocation drain | GS-ARC-006/007; GS-NFR-001/008 |
| RES-DOMAIN-03 | IOProc entry races payload seal | Exactly one linearized result: admitted and counted, or denied before payload dereference | GS-NFR-001/008 |
| RES-DOMAIN-04 | Property-listener removal races an already-enqueued block | Listener anchor/payload remain valid until exact queue-generation drain | GS-ARC-006/007; GS-NFR-001/008 |
| RES-DOMAIN-05 | Listener removal races a potential later enqueue | Queue barrier follows proven no-later-enqueue evidence for that registration | GS-ARC-006/007; GS-NFR-001/008 |
| RES-DOMAIN-06 | Property listener uses a concurrent queue | Every queued invocation is accounted; no serial-queue assumption | GS-NFR-001/005/008 |
| RES-DOMAIN-07 | MIDI disconnect races a receive block held in flight | Old refCon/anchor remains valid until producer fence and callback return | GS-MID-001…008; GS-NFR-001/008 |
| RES-DOMAIN-08 | Two callbacks for one MIDI endpoint overlap | Capacity and queue topology do not assume undocumented serialization | GS-MID-001…008; GS-NFR-001/005 |
| RES-DOMAIN-09 | MIDI port disposal follows disconnect with callback active | Port disposal is not accepted as in-flight drain without exact evidence | GS-MID-001…008; GS-NFR-001/008 |
| RES-DOMAIN-10 | MIDI producer is quiescent but audio consumer retains old events | Queue generation remains charged until consumer drain/rejection | GS-MID-001…008; GS-NFR-001/005 |
| RES-DOMAIN-11 | AudioConverterDispose races an active fill/conversion call | Disposal and input-buffer free wait for active-call closure | GS-SMG-001…006; GS-NFR-001/008 |
| RES-DOMAIN-12 | Input callback is invoked repeatedly with supplied buffers | Buffer lifetime follows documented converter callback contract; no premature mutation/free | GS-SMG-001…006; GS-NFR-001/008 |

Shared oracle: generation-tagged registration/callback/active-call events; deterministic barriers around source stop, seal, queue drain and final return; same-generation payload permits; exact consumer/reader closure; exact-once non-RT ledger release; fail-closed retention on missing/unknown evidence; and RT trace rejection of wait/join/drain/allocation/free/ledger access/unbounded retry.

No fixture was executed; no callback code, benchmark, hardware test or Phase 5 run was performed.


## 36. Callback failure, timeout and quarantine-recovery fixtures — 2026-11-29

Detailed proposal: [PHASE3_CALLBACK_FAILURE_TIMEOUT_AND_QUARANTINE_RECOVERY_STATE_MACHINE.md](PHASE3_CALLBACK_FAILURE_TIMEOUT_AND_QUARANTINE_RECOVERY_STATE_MACHINE.md). Planned design fixtures only; not formal R1 acceptance IDs and not authorization to execute Phase 5.

| Fixture | Scenario | Required observable/assertion | Requirement linkage |
|---|---|---|---|
| RES-QUAR-01 | Core Audio stop/unregister returns failure | Anchor and payload remain charged; no false fence or release | GS-ARC-006/007; GS-NFR-001/008 |
| RES-QUAR-02 | Stop is OutcomeUnknown, then late exact-generation evidence arrives | Timeout does not free; late evidence advances only the same identity | GS-ARC-006/007; GS-NFR-005/008 |
| RES-QUAR-03 | Callback remains in flight beyond deadline | Anchor remains live; payload follows only its independent safe predicate | GS-NFR-001/008 |
| RES-QUAR-04 | Property-listener queue drain times out after removal | Registration/anchor and queued-work records remain until no-later-enqueue plus exact queue drain | GS-ARC-006/007; GS-NFR-001/008 |
| RES-QUAR-05 | MIDI producer is fenced but audio consumer does not drain | Old queue generation, consumer records and bytes remain charged | GS-MID-001…008; GS-NFR-001/005 |
| RES-QUAR-06 | Decoder worker exits while AudioConverter fill/input callback remains active | Converter and supplied buffers are not disposed/freed | GS-SMG-001…006; GS-NFR-001/008 |
| RES-QUAR-07 | Worker publishes failure but a deferred child writer remains possible | Completion destination and child identity remain quarantined | GS-PRS-001…009; GS-NFR-005/008 |
| RES-QUAR-08 | Retirement disposal fails after readers quiesce | Allocation bytes and retirement credit remain charged until confirmed disposal | GS-ARC-006/007; GS-NFR-001/008 |
| RES-QUAR-09 | Duplicate or contradictory late completion arrives after quarantine | Exact identity is reconciled once; stale/conflicting result cannot decrement a new generation | GS-NFR-005/008 |
| RES-QUAR-10 | Quarantine/retirement capacity is full before new registration/replacement | New activation/publication is rejected/deferred; old valid generation remains authoritative | GS-NFR-001/005/008 |
| RES-QUAR-11 | Exact fence and drain evidence arrives after timeout | Same quarantined identity may progress to disposal; no automatic reactivation or record reuse | GS-ARC-006/007; GS-MID-001…008; GS-NFR-005/008 |
| RES-QUAR-12 | Shutdown deadline expires with one unresolved callback source and other domains drained | Unresolved anchor/context remains retained; no clean-retirement claim or unsafe unload | GS-PRS-001…009; GS-NFR-001/005/008 |

Shared oracle: immutable identity/generation, owner, last confirmed evidence, unresolved obligation set and byte/non-byte charge are recorded at every transition. Assert no release on timeout/failure/unknown result; exact-generation late evidence only; no duplicate reconciliation or capacity overwrite; independent anchor/payload/producer/consumer/reader/active-call/worker/disposal predicates; and no RT wait/join/drain/allocation/free/coordinator access/unbounded retry.

No fixture was executed; no callback code, benchmark, hardware test or Phase 5 run was performed.


## 37. Standalone shutdown dependency and status-propagation fixtures — 2026-11-29

Detailed contract: [PHASE3_STANDALONE_SHUTDOWN_DEPENDENCY_GRAPH_AND_STATUS_PROPAGATION.md](PHASE3_STANDALONE_SHUTDOWN_DEPENDENCY_GRAPH_AND_STATUS_PROPAGATION.md). Design only; not formal R1 acceptance IDs, executed tests, Phase 5 authorization or pass results.

| Fixture | Scenario | Required observable/assertion | Requirement linkage |
|---|---|---|---|
| RES-SHUT-01 | Repeated quit for one shutdown generation | One idempotent shutdown identity; no duplicate root close or ledger decrement | GS-PRS-001…009; GS-NFR-005/008 |
| RES-SHUT-02 | Admission seals with a pre-accepted child pending | Accepted set freezes; child reconciles; new ordinary child rejects | GS-NFR-001/005/008 |
| RES-SHUT-03 | Teardown needs completion/retirement capacity after seal | Only pre-reserved close-scope capacity is used; saturation fails closed | GS-ARC-006/007; GS-NFR-001/005/008 |
| RES-SHUT-04 | Worker cancellation returns while a nested writer remains possible | Root stays open until side effects, writer fence and result consumption close | GS-PRS-001…009; GS-NFR-005/008 |
| RES-SHUT-05 | Audio stop succeeds while IOProc is held in flight | Anchor/render payload remain live until no-future-entry and callback return | GS-ARC-006/007; GS-NFR-001/008 |
| RES-SHUT-06 | MIDI producer fenced while audio consumer owns old events | Queue remains charged until consumer disposition and reader release | GS-MID-001…008; GS-NFR-001/005 |
| RES-SHUT-07 | Recording stops with committed frames pending | Final watermark is stable; saved bytes match exact committed range | DEC-025; GS-SMG-007…021 |
| RES-SHUT-08 | Save captures N while later generation N+1 exists | N cannot mark N+1 clean | DEC-025; GS-PRS-001…009 |
| RES-SHUT-09 | Required recording/Freeze payload is corrupt or incomplete | Save is not complete; previous valid/recovery state remains authoritative | DEC-025/042; Q-T15 |
| RES-SHUT-10 | Explicit Discard with unsaved recording | Discard is tied to exact document generation; no implicit discard | DEC-025; GS-PRS-001…009 |
| RES-SHUT-11 | Cancel before admission seal | No shutdown seal or retirement; active generation remains authoritative | GS-PRS-001…009 |
| RES-SHUT-12 | Cancel after admission seal | Old generation is not blindly reopened; only reconciled abort/recovery may resume | GS-NFR-005/008 |
| RES-SHUT-13 | Mixed global-Freeze preparation at shutdown | No subset/all-or-nothing result inferred while AC-AUD-028 is open | DEC-042; AC-AUD-028 |
| RES-SHUT-14 | Serializer completes while a separate source reader remains | Reader and bytes remain charged; retirement waits for exact lease release | DEC-025/042; GS-NFR-001/008 |
| RES-SHUT-15 | Disposal fails after callback/reader drain | Allocation and retirement credit remain quarantined | GS-ARC-006/007; GS-NFR-001/008 |
| RES-SHUT-16 | One domain quarantined while independent domains complete | Completed domains reconcile once; aggregate shutdown remains non-clean | GS-NFR-005/008 |
| RES-SHUT-17 | Old-generation completion arrives after recovery starts | Stale result is rejected before new-generation mutation | GS-NFR-005/008 |
| RES-SHUT-18 | External callback anchor unresolved at process-exit boundary | No forced free/unload or clean claim; process-exit policy remains open | Q-T01/Q-T17; GS-NFR-001/008 |

Shared oracle: immutable shutdown/domain/resource identity, generation, owner, predecessor evidence, unresolved obligations and byte/non-byte charges are checked at every transition. Assert exact-once ledger/result reconciliation, no stale-generation mutation, no implicit discard, no timeout-based release, no RT wait/join/drain/allocation/free/ledger access, and no clean-shutdown claim while any required predicate is pending/quarantined.

No fixture was executed; no Phase 5 run, benchmark, hardware test or implementation was performed.

## 38. Close-scope capacity and pre-reservation fixtures — 2026-11-29

Detailed contract: [PHASE3_CLOSE_SCOPE_CAPACITY_INVENTORY_AND_PRE_RESERVATION_PROOF.md](PHASE3_CLOSE_SCOPE_CAPACITY_INVENTORY_AND_PRE_RESERVATION_PROOF.md). Design only; not formal R1 acceptance IDs, executed tests, Phase 5 authorization or pass results.

| Fixture | Scenario | Required observable/assertion | Requirement linkage |
|---|---|---|---|
| RES-CLOSE-01 | Shutdown intent repeats for the same generation | One shutdown identity/status envelope; no duplicate reservation or root close | GS-PRS-001…009; GS-NFR-005/008 |
| RES-CLOSE-02 | Accepted roots/children exist at ordinary-admission seal | Original job/replay/writer reservations remain charged; no new ordinary child is admitted | GS-PRS-001…009; GS-NFR-001/005/008 |
| RES-CLOSE-03 | Save selected immediately before the seal | Staging, reader, worker and completion envelope is reserved before SD-02; otherwise seal is deferred | DEC-025; GS-PRS-001…009; Q-T15 |
| RES-CLOSE-04 | Audio, MIDI and property-listener stop/fence obligations overlap | Each registration's anchor/fence/in-flight/quarantine identity remains separately represented | GS-ARC-006/007; GS-MID-001…008 |
| RES-CLOSE-05 | Recording finalization overlaps Save and pending Freeze | Watermark, writer, snapshot readers, participant results and staging fit the overlap envelope; no AC-AUD-028 outcome is inferred | DEC-025/042; GS-SMG-007…021 |
| RES-CLOSE-06 | Save/Freeze/export readers share one immutable source generation | Physical bytes counted once; independent lease/release records all remain charged | DEC-025/042; GS-NFR-001/008 |
| RES-CLOSE-07 | Structural publication immediately precedes shutdown seal | Retirement/handoff/completion credits were reserved before publication and remain held through disposal | GS-ARC-006/007; GS-NFR-001/008 |
| RES-CLOSE-08 | Close-only worker lane reaches its maximum | Next operation rejects/defer before dispatch; no detached job or fallback allocation | GS-PRS-001…009; GS-NFR-001/005 |
| RES-CLOSE-09 | Close-only completion destinations reach capacity | No live result is overwritten/dropped; next boundary rejects/defer before dispatch | GS-NFR-001/005/008 |
| RES-CLOSE-10 | Stop/fence/disposal failure requires quarantine during shutdown | Existing lifecycle record transfers safely or pre-reserved quarantine slot is used; all charges remain | GS-NFR-001/005/008 |
| RES-CLOSE-11 | Root closes with a live allocation that must outlive the document | Persistent owner/disposal identity and completion capacity are reserved before transfer; otherwise root close is denied | GS-PRS-001…009; GS-SMG-001…021 |
| RES-CLOSE-12 | Maximum feasible multi-domain shutdown overlap is saturated | All inequalities hold or the earliest responsible boundary fails closed; no clean-shutdown claim | GS-NFR-001/005/008; DEC-043 |

Shared oracle: immutable shutdown/root/domain/resource identity, generation, owner, reservation provenance, overlap set, unresolved obligations and byte/non-byte charges. Assert no duplicate accounting, no capacity reuse before terminal evidence, no implicit Save/Discard/Cancel change, no RT work, no timeout-based release and no CleanShutdownEligible while any required predicate is pending/quarantined.

No fixture was executed; no Phase 5 run, benchmark, hardware test or implementation was performed.


## 39. Shutdown reservation manifest and pre-seal gate fixtures — 2026-11-29

Detailed contract: [PHASE3_SHUTDOWN_RESERVATION_MANIFEST_AND_PRE_SEAL_GATE_CONTRACT.md](PHASE3_SHUTDOWN_RESERVATION_MANIFEST_AND_PRE_SEAL_GATE_CONTRACT.md). Design only; not formal R1 acceptance IDs, executed tests, Phase 5 authorization or pass results.

| Fixture | Scenario | Required observable/assertion | Requirement linkage |
|---|---|---|---|
| RES-MAN-01 | Repeated shutdown intent for the same root generation | Same manifest identity and reservation references; no duplicate slot, root close or ledger decrement | GS-PRS-001…009; GS-NFR-005/008 |
| RES-MAN-02 | Accepted child/attempt/final writer omitted from manifest | Accepted-set comparison fails; SD-02 does not seal | GS-PRS-001…009; GS-NFR-001/005/008 |
| RES-MAN-03 | One reservation reference appears in simultaneous obligations | Duplicate charge rejected unless exact in-place identity-transfer proof applies | GS-NFR-001/005/008 |
| RES-MAN-04 | Ledger/accepted-set revision changes between build and seal | Atomic gate detects stale revision and revalidates; no TOCTOU window | GS-NFR-001/005/008; IF-01 |
| RES-MAN-05 | Close-only job/result/quarantine capacity is saturated | Earliest responsible boundary blocks; no fallback allocation or unbounded bypass | GS-NFR-001/005/008 |
| RES-MAN-06 | Save selected but staging/reader/serializer/result reservation is missing | Manifest blocks; no SD-02 seal and no implicit Discard | DEC-025; GS-PRS-001…009 |
| RES-MAN-07 | Callback registration lacks anchor/in-flight/failure-retention capacity | Registration/activation rejected before external visibility | GS-ARC-006/007; GS-MID-001…008 |
| RES-MAN-08 | Published generation lacks retirement/disposal provenance | Publication gate fails before swap; shutdown cannot manufacture a ticket | GS-ARC-006/007; GS-NFR-001/008 |
| RES-MAN-09 | Pending global Freeze depends on unresolved AC-AUD-028 | No mixed-result semantics inferred; dependent gate remains blocked | DEC-042; AC-AUD-028 |
| RES-MAN-10 | Unexpected nested work appears after SD-02 | No new child admitted; existing owner record retains/quarantines it and clean status is denied | GS-NFR-005/008 |
| RES-MAN-11 | One domain completes while another is quarantined | Completed domain reconciles once; aggregate remains non-clean with exact unresolved charges | GS-NFR-001/005/008 |
| RES-MAN-12 | Duplicate/stale owner evidence is replayed | Exact-once reconciliation; stale generation cannot release or mutate a newer reservation | GS-NFR-005/008 |

Shared oracle: exact shutdown/root/manifest/resource identity, generation, accepted-set and ledger revisions, owner, reservation provenance, feasible overlap set, required/reserved extent, predecessor evidence and unresolved charges. Assert atomic validate-and-seal, no double charge, no post-seal allocation/child admission, no implicit user-intent change, no timeout-based release and no clean status while any required entry is pending/quarantined.

No fixture was executed; no Phase 5 run, benchmark, hardware test or implementation was performed.

## 40. Reservation-to-ledger reconciliation and ownership-transfer fixtures — 2026-11-29

Design-only fixtures for [Reservation-to-Ledger Reconciliation and Ownership Transfer Proof](PHASE3_RESERVATION_TO_LEDGER_RECONCILIATION_AND_OWNERSHIP_TRANSFER_PROOF.md). These are not formal acceptance IDs and are not authorized for Phase 5 execution.

| Fixture | Scenario | Required oracle |
|---|---|---|
| RES-XFER-01 | Permit maximum converts to smaller materialized allocation | Actual bytes plus returned unused extent equal original maximum; no second byte charge |
| RES-XFER-02 | Same materialization result is delivered twice | One allocation identity and one ledger mutation |
| RES-XFER-03 | Conflicting actual extent arrives for the same attempt | Conservative charge retained; no publication or last-writer-wins |
| RES-XFER-04 | Candidate publishes as Active | Same allocation identity/bytes; no duplicate physical charge |
| RES-XFER-05 | Old generation is displaced without retirement credit | Publication rejected before swap; old generation remains authoritative |
| RES-XFER-06 | Reader lease remains while allocation owner changes | Lease independently charged; allocation bytes charged once |
| RES-XFER-07 | Disposal requested without reserved terminal destination | Dispatch rejected; allocation remains charged |
| RES-XFER-08 | Root closes while live allocation lacks persistent-owner capacity | Root close blocked; source root remains owner |
| RES-XFER-09 | Root close races with persistent-owner transfer | Transfer commits first or root close remains blocked under serialized ordering |
| RES-XFER-10 | Transfer commits but acknowledgement is lost | Same TransferID reconciles OutcomeUnknown; no second transfer or byte charge |
| RES-XFER-11 | Old-generation transfer/completion arrives after slot reuse | Rejected before ledger mutation; new generation unchanged |
| RES-XFER-12 | Source and destination records coexist during handoff | Both non-byte slots charged; physical bytes charged once |
| RES-XFER-13 | Callback anchor is treated as an allocation lease | Anchor/payload/reader predicates remain separate; no premature release |
| RES-XFER-14 | Quarantine begins during partially prepared transfer | Same-generation obligations and unresolved charges remain; clean shutdown denied |

Shared oracle: immutable resource/root/transfer/attempt/lease/completion identities, generation, source/destination owner, reservation provenance, ledger revision, physical extent, non-byte slot class, predecessor evidence and exact-once transition count. Assert byte conservation, per-class record conservation, no stale-generation mutation, no timeout release and no RT/coordinator work from callbacks.

## 41. Per-domain ownership-transfer and persistent-resource fixtures — 2026-11-29

Planning only; no fixture is authorized or executed by this section. Full domain contracts are in [PHASE3_PER_DOMAIN_OWNERSHIP_TRANSFER_AND_PERSISTENT_RESOURCE_LIFECYCLE_MATRIX.md](PHASE3_PER_DOMAIN_OWNERSHIP_TRANSFER_AND_PERSISTENT_RESOURCE_LIFECYCLE_MATRIX.md).

| Fixture | Scenario | Required oracle |
|---|---|---|
| RES-DOMOWN-01 | Sample candidate publishes while old generation has active grain/reader leases | New owner commits once; old allocation stays charged until every old-generation reader is quiescent |
| RES-DOMOWN-02 | Sample decode is superseded while analysis still reads the source | Source lease remains until analysis return; stale result cannot publish |
| RES-DOMOWN-03 | Recording Stop races with an in-flight writer block | No immutable asset transfer before writer fence and exact final watermark |
| RES-DOMOWN-04 | Save and export read the same committed recording generation | One physical-byte charge; separate reader leases and release evidence |
| RES-DOMOWN-05 | Per-layer Freeze publishes while recording continues | Snapshot owner commits; recording writer and live-source owner remain independent |
| RES-DOMOWN-06 | Global Freeze has mixed participant preparation outcomes | AC-AUD-028 blocks commit; no outcome is inferred |
| RES-DOMOWN-07 | Save generation N overlaps a mutation to N+1 | N may commit; N+1 remains dirty; leases release only after exact readers stop |
| RES-DOMOWN-08 | Restore/migration candidate fails after partial materialization | Candidate charges remain until children/readers stop and disposal completes; old runtime/source file remain authoritative |
| RES-DOMOWN-09 | Audio render generation is replaced while an old callback is in flight | New publication does not release old anchor/payload; exact fence and consumer drain required |
| RES-DOMOWN-10 | Device reconfiguration completes while old IOProc remains active | Old device/render generation remains charged; builder completion is not callback quiescence |
| RES-DOMOWN-11 | MIDI endpoint disconnects while old receive callback and queued events remain | Producer fence/return and audio-consumer disposition are independently observed before queue/anchor release |
| RES-DOMOWN-12 | Collect copies a library asset but verification fails | Project reference and original source remain unchanged; failed copy is disposed after copy reader closes |
| RES-DOMOWN-13 | Relink finds a same-path asset with a different content identity | No silent substitution; explicit confirmation is required |
| RES-DOMOWN-14 | Project root closes with a retained recording/Freeze asset | Persistent-owner transfer commits before root-local identity is released |
| RES-DOMOWN-15 | Transfer commits but acknowledgement is lost | Same TransferID reconciles exactly once; one physical-byte charge and all coexisting metadata slots remain accounted |
| RES-DOMOWN-16 | One domain is quarantined while other domains finish shutdown | Completed domains reconcile once; aggregate status remains non-clean with exact unresolved charges |

Shared oracle: ResourceID/generation, root generation, TransferID, source/destination owner, reservation provenance, ledger revision, physical extent, non-byte capacity class, reader/producer/writer evidence and exact-once transition count. Assert byte and per-class record conservation, no stale-generation mutation, no timeout release, no implicit discard and no real-time coordinator work.

## 42. Cross-domain wait-for ordering and deadlock fixtures — 2026-11-29

Detailed structural contract: [PHASE3_CROSS_DOMAIN_WAIT_FOR_ORDERING_AND_DEADLOCK_ANALYSIS.md](PHASE3_CROSS_DOMAIN_WAIT_FOR_ORDERING_AND_DEADLOCK_ANALYSIS.md). These are planned design fixtures only; none is authorized or executed by this section.

| Fixture | Requirement/decision family | Stimulus | Required observable/assertion |
|---|---|---|---|
| RES-WFG-01 | DEC-025; GS-PRS-001…009; GS-SMG-007…021 | Save captures N while recording advances to N+1 | Save and recorder progress independently; exact watermark and dirty generation preserved |
| RES-WFG-02 | DEC-020/042; GS-SMG-001…021 | Freeze overlaps active recording/page wrap | Full lease/writable envelope reserved before publication or Freeze fails before switch; recorder does not stop for Freeze |
| RES-WFG-03 | DEC-025/042; GS-NFR-001/008 | Save, Freeze and export read one immutable source | One physical-byte charge, separate reader leases; no partial lease hold-and-wait |
| RES-WFG-04 | GS-ARC-006/007; GS-NFR-001/005 | Sample replacement overlaps render and analysis readers | Candidate preparation does not hold coordinator serialization; old generation retained until all readers quiesce |
| RES-WFG-05 | Q-T17; GS-ARC-006/007; GS-NFR-001/005 | Device reconfiguration overlaps old IOProc callback | No coordinator/callback wait cycle; old anchor/payload retained through exact fence/return |
| RES-WFG-06 | GS-MID-001…008; GS-NFR-001/005 | MIDI reconnect overlaps old producer and audio-consumer backlog | Producer return and consumer drain remain independent; old queue is not reused early |
| RES-WFG-07 | DEC-025/042; GS-PRS-001…009 | Restore candidate fails while current runtime is active | Current runtime remains authoritative; candidate children/readers/disposal close independently |
| RES-WFG-08 | DEC-020/042; AC-AUD-028 | Four Global Freeze participants complete in different orders | One root/one boundary; no participant waits while holding shared resources; mixed-result policy remains unresolved |
| RES-WFG-09 | DEC-025/042/043; GS-NFR-001/005/008 | Shutdown begins with Save/Recording/Freeze/MIDI/device obligations pending | Pre-seal manifest covers obligations; close-scope work is pre-reserved; no callback/worker waits for coordinator |
| RES-WFG-10 | GS-NFR-001/005/008; IF-01/11 | Persistent-owner transfer acknowledgement is lost while root close starts | Same TransferID reconciles; transfer or root close wins serialized ordering; no owner/charge is lost |
| RES-WFG-11 | GS-NFR-001/005; IF-03 | All bounded worker slots are occupied by parent tasks waiting for queued children | Capacity deadlock is detected; no blocking parent-to-child wait on the same exhausted pool |
| RES-WFG-12 | IF-01/11; GS-NFR-001/005 | Worker publishes completion while coordinator ledger operation is pending | Completion publication does not wait for coordinator lock; coordinator does not hold serialization while awaiting worker |
| RES-WFG-13 | GS-NFR-001/005/008; IF-03/11 | Completion-destination pool reaches its enforced maximum | New work rejects before dispatch/activation; existing producers never block or allocate unbounded fallback storage |
| RES-WFG-14 | GS-NFR-001/005/008; DEC-043 | One domain enters Quarantine while unrelated domains finish | Independent domains progress where resources are disjoint; aggregate status remains non-clean |
| RES-WFG-15 | GS-NFR-001/005/008; IF-05/07/09/11 | Timeout occurs while a reader/callback remains active | Timeout does not release resource or mark cycle safe; exact identity remains unresolved/quarantined |
| RES-WFG-16 | GS-NFR-001/005; IF-01/03/11 | Inject a true hold-and-wait SCC and a prerequisite-only cycle | True cycle is detected; asynchronous prerequisite cycle is not mislabeled as proven deadlock |

Shared oracle: actor/operation/root/resource identities and generations, wait-edge class, held-resource set, capacity provenance, completion destination, reader/producer/worker evidence, release predicate and aggregate status. Assert no RT wait, no coordinator hold across external wait, no partial admission, no unreserved completion, no stale-generation mutation, no timeout release and no CleanShutdownEligible with unresolved obligations.

## 43. Bounded completion channels, status propagation and starvation fixtures — 2026-11-29

Detailed contract: [PHASE3_BOUNDED_COMPLETION_CHANNELS_STATUS_PROPAGATION_AND_STARVATION_ANALYSIS.md](PHASE3_BOUNDED_COMPLETION_CHANNELS_STATUS_PROPAGATION_AND_STARVATION_ANALYSIS.md). Planning only; no fixture is authorized or executed by this section.

| Fixture | Requirement/decision family | Stimulus | Required observable/assertion |
|---|---|---|---|
| RES-COMP-01 | GS-NFR-001/005/008; IF-03/11 | Attempt reaches dispatch without a reserved terminal destination | Dispatch is rejected before the boundary |
| RES-COMP-02 | GS-NFR-005/008; IF-01/11 | Same terminal result is delivered twice with identical identity/digest | One authoritative outcome and one ledger transition |
| RES-COMP-03 | GS-NFR-001/005; IF-03/11 | Terminal result is consumed before exact writer fence | Result may reconcile; destination remains charged and cannot be reused |
| RES-COMP-04 | GS-NFR-001/005; IF-03/11 | Writer fence arrives before terminal-result consumption | Destination remains charged until result reconciliation |
| RES-COMP-05 | GS-NFR-001/005; IF-01/11 | Coordinator is delayed while a worker publishes its reserved result | Producer does not block or acquire coordinator serialization |
| RES-COMP-06 | GS-NFR-001/005/008 | Terminal/reconciliation capacity is full before a new operation | New operation rejects before dispatch; no partial reservation |
| RES-COMP-07 | GS-NFR-005/008 | Accepted producer reports destination failure or OutcomeUnknown | Exact attempt is quarantined; no overwrite, fallback allocation or timeout release |
| RES-COMP-08 | GS-NFR-005/008; IF-05/06/07 | Multiple status revisions arrive for one immutable identity | Same-identity snapshot advances monotonically; terminal/replay records remain untouched |
| RES-COMP-09 | GS-NFR-005/008; IF-05/06/07 | Older status revision arrives after a newer revision | Older revision is rejected without state regression |
| RES-COMP-10 | GS-NFR-005/008; IF-12 | Status consumer misses revisions or restarts | Authoritative non-RT snapshot is requested; no success is inferred from a gap |
| RES-COMP-11 | GS-NFR-001/005; IF-12 | UI/diagnostic consumer is stalled | Terminal delivery, ledger reconciliation and resource retention continue |
| RES-COMP-12 | GS-NFR-001/005/008; IF-01/11 | One domain floods status updates while another has a terminal result | Status traffic cannot consume another domain's terminal/reconciliation reservation |
| RES-COMP-13 | GS-NFR-001/005/008; IF-01/11 | One domain continuously publishes while another has finite accepted work | Selected service policy gives the second domain its documented service opportunity |
| RES-COMP-14 | DEC-043; GS-NFR-001/005/008 | Close-scope control traffic overlaps accepted Save/Recording/Freeze results | Reserved control capacity progresses without starving accepted-result reconciliation |
| RES-COMP-15 | DEC-043; GS-NFR-001/005/008 | One domain is quarantined while disjoint domains publish/reconcile | Disjoint domains progress; aggregate shutdown remains non-clean |
| RES-COMP-16 | GS-NFR-005/008; IF-01/11 | Reconciliation acknowledgement is lost after ledger commit | Same identity reconciles idempotently; no second mutation or premature slot reuse |

Shared oracle: immutable operation/root/domain/producer identities and generations, terminal digest, status revision, writer-fence evidence, consumer identity, reservation provenance, capacity class, ledger revision, exact-once transition count and aggregate lifecycle status. These fixtures are design obligations only, not formal acceptance IDs or executed results.

## 44. Per-domain completion producer/consumer and capacity reconciliation fixtures — 2026-11-30

Detailed contract: [PHASE3_PER_DOMAIN_COMPLETION_PRODUCER_CONSUMER_AND_CAPACITY_RECONCILIATION_MATRIX.md](PHASE3_PER_DOMAIN_COMPLETION_PRODUCER_CONSUMER_AND_CAPACITY_RECONCILIATION_MATRIX.md). Planning only; no fixture is authorized or executed by this section.

| Fixture | Requirement / decision family | Stimulus | Required observable/assertion |
|---|---|---|---|
| RES-PCC-01 | GS-NFR-001/005/008; IF-01/03/11 | Inventory every accepted asynchronous boundary and callback activation | One authoritative owner, terminal producer/consumer, status owner, reservation and applicable fence set are identified |
| RES-PCC-02 | GS-NFR-005/008; IF-01/11 | Duplicate terminal delivery with same identity/digest | One authoritative result and one ledger transition; conflicting payload is rejected |
| RES-PCC-03 | GS-NFR-001/005; IF-03/11 | Writer fence and result consumption arrive in both orders | Destination remains charged until both exact predicates hold |
| RES-PCC-04 | GS-PRS-001…009; DEC-025; Q-T15 | Serializer returns before file commit/verification | Persistence success is not published before exact commit evidence |
| RES-PCC-05 | GS-SMG-001…021; DEC-020/025/042 | Recording finalization overlaps Freeze/save readers | Final watermark/writer closure and each reader lease are independent; no RT completion allocation |
| RES-PCC-06 | GS-SMG-001…021; DEC-020/042; AC-AUD-028 | Global Freeze participants complete mixed/out of order | Participant outcomes remain distinct; root policy is not inferred |
| RES-PCC-07 | GS-ARC-006/007; Q-T17; IF-05/06/07 | Device builder completes while old callback remains active | Old anchor/payload and retirement capacity remain charged |
| RES-PCC-08 | GS-MID-001…008; Q-T17; IF-07/09 | MIDI reconnect completes while old producer callback/consumer backlog remains | Producer quiescence and consumer drain are independently proved |
| RES-PCC-09 | GS-ARC-006/007; GS-NFR-001/005/008 | Structural publication overlaps old readers | Command/result/worker completion are not conflated; retirement waits for reader quiescence |
| RES-PCC-10 | GS-NFR-005/008; IF-05/06/07/12 | Status revisions arrive out of order or consumer restarts | Same-identity monotonicity; revision gap requests authoritative snapshot |
| RES-PCC-11 | GS-NFR-001/005/008; IF-01/11 | Terminal/status/reconciliation capacity reaches its maximum | New work rejects before dispatch; accepted obligations remain represented; no cross-domain pool theft |
| RES-PCC-12 | GS-NFR-001/005/008; IF-01/11/12; DEC-043 | Disposal outlives root while shutdown includes a quarantined domain | Persistent identity remains charged; aggregate is non-clean; no timeout/process-exit release |

Shared oracle: root/domain/operation/attempt/producer identities and generations; terminal digest; status revision; writer-fence source/scope; reader/consumer identity; reservation provenance; capacity class; ledger revision; exact-once transition count; physical allocation identity/bytes; lifecycle aggregate. These are design fixtures only, not formal AC IDs or executed tests.

## 45. Completion record coexistence and shared-pool transfer fixtures — 2026-11-30

Detailed contract: [PHASE3_COMPLETION_RECORD_LIFETIME_COEXISTENCE_AND_SHARED_POOL_TRANSFER_PROOF.md](PHASE3_COMPLETION_RECORD_LIFETIME_COEXISTENCE_AND_SHARED_POOL_TRANSFER_PROOF.md). Planning only; no fixture is authorized or executed by this section.

| Fixture | Requirement / decision family | Stimulus | Required observable/assertion |
|---|---|---|---|
| RES-COEX-01 | GS-NFR-001/005/008; IF-03/11 | Permit, attempt, materialization result and allocation overlap | Every live fact is represented; no obligation is dropped; physical bytes are charged once |
| RES-COEX-02 | GS-NFR-001/005/008; IF-01/03/11 | Queued job dequeues while another attempt remains active | J_d and X_d remain independently enforced; no unrelated job slot is overwritten |
| RES-COEX-03 | GS-NFR-001/005/008; IF-03/11 | Worker returns while result consumption/fencing remains outstanding | Execution capacity and Cw destination release on their own predicates |
| RES-COEX-04 | GS-NFR-001/005/008; IF-03/11 | Terminal outcome and writer fence arrive in either order | Destination remains reserved until both facts, result consumption and reconciliation hold |
| RES-COEX-05 | GS-NFR-005/008; IF-01/11 | Coordinator receipt/acknowledgement is delayed or lost | Same-identity retry produces one ledger mutation; replay evidence remains bounded |
| RES-COEX-06 | GS-NFR-005/008; IF-05/06/07/11 | Status revision arrives while terminal/quarantine facts are live | Status coalescing cannot overwrite terminal or quarantine identity |
| RES-COEX-07 | GS-ARC-006/007; GS-NFR-001/005/008 | Structural command is consumed while publication result is produced | In-place handoff only after all command fields are consumed into a pre-reserved result destination |
| RES-COEX-08 | GS-ARC-006/007; GS-SMG-001…021; IF-05/06/07 | Reader release request races reader quiescence and ledger acknowledgement | Lease remains charged until exact reader quiescence and reconciliation |
| RES-COEX-09 | GS-ARC-006/007; GS-NFR-001/005/008 | Retirement ticket doubles as disposal result destination | Same ticket generation remains retained through collector fence and reconciliation |
| RES-COEX-10 | GS-ARC-006/007; Q-T17; IF-05/06/07 | External callback fence arrives while an invocation remains active | Anchor remains unavailable until all admitted invocations return |
| RES-COEX-11 | GS-ARC-006/007; Q-T17; IF-05/07/09 | Callback payload and dispatch anchor have different release times | Payload reuse cannot reclaim the still externally reachable anchor |
| RES-COEX-12 | DEC-020/042; AC-AUD-028; GS-SMG-021; IF-07 | Four Global Freeze outcomes overlap root aggregation | Four outcomes remain represented; root envelope covers all participants; policy remains owner-gated |
| RES-COEX-13 | DEC-025; Q-T15; GS-PRS-001…009; IF-12 | Serializer outcome overlaps file commit | Worker completion is not treated as durable commit |
| RES-COEX-14 | DEC-025/042; GS-NFR-005/008; IF-01/11/12 | Live allocation survives root close/replay compaction | Persistent disposal identity transfers before root-local identity is reclaimed |
| RES-COEX-15 | GS-NFR-005/008; IF-01/03/11 | OutcomeUnknown interrupts a composite or in-place transfer | Source/destination obligations remain charged; no timeout release |
| RES-COEX-16 | GS-NFR-001/005/008; IF-01/03/11 | Shared pool reaches maximum feasible occupancy | New operation rejects before its boundary; no overwrite, fallback allocation or pool theft |
| RES-COEX-17 | GS-NFR-001/005/008; IF-01/11 | Two bounded classes coexist in one feasible state | Capacity covers simultaneous occupancy, not max of isolated class maxima |
| RES-COEX-18 | GS-NFR-001/005/008; IF-01/11/12 | Diagnostic/status flood overlaps accepted terminal and shutdown work | Diagnostic pressure cannot consume terminal/reconciliation/quarantine reservations |

Shared oracle: logical obligation identity; physical slot identity/generation; composite schema and field ownership; producer/consumer identity; writer-fence source/scope; terminal digest; status revision; reader/consumer identity; reservation provenance; ledger revision; exact-once transition count; ResourceID/bytes; feasible overlap state; and aggregate lifecycle status. These are design fixtures only, not formal AC IDs or executed results.

## 46. Feasible-state global reservation-vector fixtures — 2026-11-30

Detailed contract: [Feasible-State Capacity Enumeration and Global Reservation Vector Proof](PHASE3_FEASIBLE_STATE_CAPACITY_ENUMERATION_AND_GLOBAL_RESERVATION_VECTOR_PROOF.md). Planning only; none of these fixtures is authorized or executed by this section.

| Fixture | Requirement / decision linkage | Stimulus | Required observable/assertion |
|---|---|---|---|
| RES-GVEC-01 | GS-NFR-001/005/008; IF-01/11 | Enumerate all admitted root/child domains and capacity dimensions | Every obligation has one owner, identity, dimension, reservation point and release predicate |
| RES-GVEC-02 | GS-SMG-001…021; GS-NFR-001/005/008 | Multiple layer aliases reference one immutable ResourceID | Physical bytes/retirement identity counted once; independent leases remain separate |
| RES-GVEC-03 | GS-SMG-001…021; Q-T07/Q-T16 | Moving sample/state growth with old + new + workspace | Peak includes all simultaneous extents; opaque workspace is not treated as zero |
| RES-GVEC-04 | GS-PRS-001…009; IF-01/03/11 | Restore root dispatches decode/render children | Child inherits root reservation; no duplicate or unreserved materialization |
| RES-GVEC-05 | GS-SMG-001…021; DEC-020/025/042; AC-AUD-028 | Recording + Freeze + Save overlap | Full union vector includes writer, pages, snapshot, leases, staging and completion |
| RES-GVEC-06 | GS-SMG-001…021; GS-ARC-006/007 | Sample replacement while old voices/grains/readers remain | Active/candidate/retiring bytes and reader/retirement dimensions remain charged |
| RES-GVEC-07 | GS-ARC-006/007; Q-T17 | Device reconfiguration with old callback generation | Candidate, anchor, in-flight callback, consumer drain and retirement are distinct |
| RES-GVEC-08 | GS-MID-001…008; Q-T17 | MIDI reconnect with old producer callbacks and consumer backlog | Active/candidate/retiring queue sets and producer/consumer fences remain separate |
| RES-GVEC-09 | GS-PRS-001…009; DEC-025/042 | Restore candidate overlaps current runtime and migration staging | One root owns children; old runtime stays authoritative until publication |
| RES-GVEC-10 | DEC-020/042; AC-AUD-028; GS-SMG-021 | Global Freeze creates four participant outcomes and root aggregate | Five logical obligations are represented; mixed-result policy is not inferred |
| RES-GVEC-11 | GS-PRS-001…009; GS-NFR-001/005/008 | Shutdown pre-seal with accepted work and close-scope operations | Manifest covers exact feasible set; no late admission or unreserved teardown |
| RES-GVEC-12 | GS-NFR-001/005/008; IF-05/06/07/11 | One domain is quarantined while another has accepted work | Quarantine charges remain; other domains cannot steal capacity |
| RES-GVEC-13 | GS-NFR-005/008; DEC-025; IF-01/11/12 | Disposal identity survives root close/replay compaction | Persistent allocation/replay/disposal capacity remains until exact transfer/release |
| RES-GVEC-14 | GS-NFR-001/005/008; IF-01/03/11 | Composite record represents simultaneous obligations | Disjoint fields, SlotGeneration, writers, consumers and aggregate release predicate are proven |
| RES-GVEC-15 | GS-NFR-001/005/008; IF-01/11 | Compare isolated maxima with feasible-state occupancy | Neither unsafe max-only nor unjustified Cartesian sum is accepted |
| RES-GVEC-16 | Q-T16; GS-NFR-001/005/008 | Decoder-private workspace has no finite evidence | `B_opaque` remains a separate unknown byte component, is not folded into `B_known` or treated as zero; no total process-memory bound is claimed and dependent gate/admission remains blocked |
| RES-GVEC-17 | GS-ARC-006/007; GS-SMG-001…021; GS-PRS-001…009 | Cross-domain bundle exhausts one non-byte dimension | Whole bundle rejects atomically before boundary; no partial charge or pool theft |
| RES-GVEC-18 | DEC-020/042/043; AC-AUD-028 | Multiple-document or mixed Freeze state while owner policy is open | No undocumented state/policy is inferred; owner gate remains explicit |

Shared oracle: root/domain/operation/generation; ResourceID and extents; reservation/materialization transition; page/lease/producer/callback/consumer identities; worker/attempt/completion/replay; slot and SlotGeneration; feasible-state ID; reservation provenance; ledger revision; exact-once transition count; lifecycle/quarantine aggregate. These are design fixtures only, not formal AC IDs or executed results.


## 21. Capacity dimension ownership and source closure fixtures

The register and its ownership/evidence semantics are defined in [PHASE3_CAPACITY_DIMENSION_OWNERSHIP_AND_SOURCE_CLOSURE_REGISTER.md](PHASE3_CAPACITY_DIMENSION_OWNERSHIP_AND_SOURCE_CLOSURE_REGISTER.md). These fixtures test that every capacity claim has one authoritative domain owner, one shared ledger authority, a legitimate evidence source and a pre-boundary enforcement/release path. They are planned only; not formal AC IDs or executed Phase 5 tests.

| Fixture | Requirement / decision linkage | Stimulus | Required observable / oracle |
|---|---|---|---|
| RES-CAPOWN-01 | GS-PRS-001…009; SG-01 | A_d/root limit is proposed without an approved multiple-document policy | O-class owner gate remains visible; root admission does not assume one document or a guessed count |
| RES-CAPOWN-02 | GS-NFR-001/005/008; IF-01/03 | Child decode/analysis job is counted as a second root | Child inherits root envelope unless a distinct allocation/capacity claim exists; no duplicate A_d charge |
| RES-CAPOWN-03 | GS-SMG-001…021; Q-T16; SG-04/05 | Decoder workspace is omitted from a sample-load bound | Opaque workspace remains unknown; no total memory bound or unpermitted materialization is claimed |
| RES-CAPOWN-04 | GS-PRS-001…009; DEC-025/042; Q-T15 | Restore peak omits old runtime or migration staging | Admission includes old + candidate + staging coexistence or rejects before materialization |
| RES-CAPOWN-05 | DEC-025/042; AC-AUD-028; GS-SMG-021 | Freeze lease capacity is counted as physical bytes or writable pages are omitted | Pinned pages, lease records and writable capacity remain distinct; no partial descriptor publication |
| RES-CAPOWN-06 | GS-ARC-006/007; Q-T17 | Device stop/destroy status is treated as callback drain | Anchor/payload remain charged until external fence, invocation return, consumer drain and reader release are established |
| RES-CAPOWN-07 | GS-MID-001…008; Q-T17 | MIDI endpoint count is treated as producer-stream/in-flight callback maximum | Producer streams and simultaneous invocations remain separate unless selected API evidence proves serialization |
| RES-CAPOWN-08 | DEC-017/028; Q-T07; SG-05 | Voice/grain cap is inferred from four layers or parameter maxima | Numeric pool limit remains open until bounded configuration and separately authorized Q-T07 evidence exist |
| RES-CAPOWN-09 | GS-NFR-001/005/008; IF-01/11 | Completion/replay records are reclaimed by timeout or before writer fencing | Claimed/unknown records remain charged until terminal reconciliation, writer fence and retry closure |
| RES-CAPOWN-10 | GS-ARC-006/007; IF-01/03/11 | One domain creates a local budget that spends shared global headroom | Coordinator rejects atomically; no per-feature sub-ledger or partial charge is authoritative |
| RES-CAPOWN-11 | GS-NFR-001/005/008; IF-01/11 | Quarantine/status storage is omitted from completion capacity | Terminal, reconciliation, status and lifecycle/quarantine records retain separate owners and release predicates |
| RES-CAPOWN-12 | DEC-025/042; IF-03/11/12 | Root closes while persistent allocation/disposal obligation remains | TransferID is committed/reconciled to bounded persistent ownership before root-local records are reclaimed |

Shared oracle: domain/root/operation/generation; primary owner; evidence class and source revision; reservation/permit/ledger identity; pre-boundary enforcement result; feasible-state ID; writer/callback/reader/consumer fence; terminal/reconciliation/quarantine status; exact-once transition count; release predicate and fixture evidence record.

These fixtures are design artifacts only. They do not set numeric thresholds, authorize benchmarks/hardware tests, or close SG-01…SG-11.


## 22. Pre-boundary enforcement fixtures — not executed

The contract is defined in [PHASE3_PRE_BOUNDARY_ENFORCEMENT_CONTRACT_AUDIT.md](PHASE3_PRE_BOUNDARY_ENFORCEMENT_CONTRACT_AUDIT.md). These fixtures verify that each side-effect boundary is preceded by its global reservation and domain-local claim. They are planned only; not formal AC IDs and not executed Phase 5 tests.

| Fixture | Requirement / decision linkage | Stimulus | Required observable / oracle |
|---|---|---|---|
| RES-PRE-01 | GS-PRS-001…009; SG-01 | Root limit reached before candidate document creation | No candidate/child work begins; current document and ledger remain unchanged |
| RES-PRE-02 | GS-SMG-001…021; Q-T16 | Decode chunk/growth requested without a current permit | No allocator call occurs; old sample remains active; permit/identity accounting is unchanged |
| RES-PRE-03 | GS-PRS-001…009; DEC-025/042 | Restore expansion exceeds admitted root/child envelope | Candidate rejected before next allocation/publication; old runtime and source project remain valid |
| RES-PRE-04 | DEC-025/042; GS-SMG-007…021 | Serializer exposes a page/range before a valid reader lease | Exposure rejected; no read begins; page generation remains charged |
| RES-PRE-05 | DEC-025; GS-SMG-007…021 | Recording start lacks writable-page/finalization capacity | Writer/session not activated; valid prior capture remains readable |
| RES-PRE-06 | DEC-042; GS-SMG-021; AC-AUD-028 | Freeze lacks required lease/participant capacity | No descriptor or safe-point command is published; mixed-result policy is not inferred |
| RES-PRE-07 | GS-SMG-003/004/020/021; IF-03 | Structural command lacks publication/retirement destinations | Enqueue rejected before command is visible to consumer |
| RES-PRE-08 | GS-NFR-001/005/008; RES-WORK | Worker dispatch lacks terminal/writer/replay/failure destinations | Dispatcher does not submit; no untracked side effect begins |
| RES-PRE-09 | GS-ARC-006/007; Q-T17 | Device callback registration lacks anchor/quarantine capacity | Registration/enable not attempted; old generation remains authoritative |
| RES-PRE-10 | GS-MID-001…008; IF-09 | MIDI producer enabled before queue-set admission | Candidate remains disabled; existing streams/queues remain valid |
| RES-PRE-11 | GS-ARC-006/007; DEC-017/028; Q-T07 | Render note/grain path attempts pool growth or coordinator access | RT guard detects forbidden path; fixed-pool admission remains bounded |
| RES-PRE-12 | GS-NFR-001/005/008; DEC-025/042 | Disposal dispatched without reserved completion/persistent destination | Dispatch rejected or obligation quarantined; allocation bytes not released |
| RES-PRE-13 | GS-NFR-001/005/008; IF-03/11 | Terminal/status/quarantine destination saturates after acceptance | No live record overwritten; exact accepted identity remains charged and unresolved |
| RES-PRE-14 | GS-PRS-001…009; GS-NFR-001/005/008 | Manifest/ledger revision changes between validation and shutdown seal | Seal withheld until revalidation at same serialized linearization point |

Shared oracle: root/generation/operation identity; PRE-BND ID; reservation/permit/lease/queue/attempt/command/retirement/disposal identity; domain-local rejection point; ledger revision; prior authoritative generation; terminal/failure/quarantine status; independent fence/release evidence. These fixtures do not authorize benchmark, hardware testing or implementation.

## 23. Cross-domain reservation identity propagation fixtures — not executed

Contract: [Cross-Domain Reservation Identity Propagation Audit](PHASE3_CROSS_DOMAIN_RESERVATION_IDENTITY_PROPAGATION_AUDIT.md). These fixtures are planned design oracles only; they are not formal AC IDs and do not authorize Phase 5 execution.

| Fixture | Requirement / decision linkage | Stimulus | Required observable / oracle |
|---|---|---|---|
| RES-IDP-01 | GS-PRS-001…009; GS-NFR-005/008 | Retry identical root operation tuple/digest | Same Root/Operation/Reservation identities and one ledger transition |
| RES-IDP-02 | GS-NFR-005/008 | Same operation tuple with different payload digest | Conflict rejected before mutation; original result retained |
| RES-IDP-03 | GS-PRS-001…009 | Delayed child arrives after logical root handle is reused with a newer RootGeneration | Prior-generation child rejected before side effect |
| RES-IDP-04 | GS-NFR-005/008 | RequestID resolves to a different canonical operation on retry | Handle collision rejected; no alias retargeting |
| RES-IDP-05 | GS-NFR-005/008; GS-SMG-001…021 | Same PermitID claim retried by same AttemptID, then by another AttemptID | Same-attempt retry is idempotent; second attempt rejected |
| RES-IDP-06 | GS-SMG-001…021; Q-T16 | Chunked decode creates multiple allocations under one parent operation | Each chunk has its own permit/resource generation; root envelope is not double charged |
| RES-IDP-07 | GS-NFR-001/005/008 | Old worker result targets a reused destination slot | Stale result rejected before current ledger mutation; old destination retained until fence/reconciliation |
| RES-IDP-08 | GS-NFR-001/005/008 | Terminal result consumed before WriterFenced | Completion destination not reused until both facts hold |
| RES-IDP-09 | DEC-025/042; GS-SMG-007…021 | Two readers lease the same page generation; one releases | One pinned-page unit remains until final exact lease release; lease records independent |
| RES-IDP-10 | GS-NFR-005/008; GS-SMG-007…021 | Duplicate/stale lease release after page-slot reuse | No double decrement or effect on newer PageGeneration |
| RES-IDP-11 | DEC-025; GS-SMG-007…021 | Recording writer rotates while Save retains the prior page | Writer, page, lease and serializer identities remain distinct and generation-correct |
| RES-IDP-12 | DEC-042; AC-AUD-028; GS-SMG-021 | Four-layer Freeze participants reference different source generations | One root transaction/boundary and four exact participant/source/lease identities; mixed-result policy not inferred |
| RES-IDP-13 | GS-SMG-001…006; IF-03/05 | Structural publication displaces an old runtime | Retirement ticket binds exact old ResourceID/Generation; candidate is not aliased to old resource |
| RES-IDP-14 | GS-ARC-006/007; Q-T17 | Old callback registration reaches a reused payload slot | Registration/anchor/payload generations reject stale access before dereference |
| RES-IDP-15 | GS-MID-001…008; DEC-039 | MIDI reconnect creates a new producer epoch and queue set | Old events rejected; endpoint identity does not substitute for producer/queue generation |
| RES-IDP-16 | GS-NFR-005/008 | Ownership-transfer acknowledgement is lost after possible commit | Same TransferID reconciles OutcomeUnknown; one ResourceID byte charge and conservative record occupancy |
| RES-IDP-17 | DEC-025/042; GS-SMG-001…021 | Root closes while a live allocation has persistent disposal ownership | Same ResourceID/Generation and disposal identity transfer before root-local compaction |
| RES-IDP-18 | GS-PRS-001…009; GS-NFR-001/005/008 | Manifest validated while LedgerRevision or a referenced generation changes | Seal withheld; manifest entry is not rebound to a newer identity |

Shared oracle: canonical operation tuple/digest; root and parent-child generations; reservation/ledger revision; local IDs and their generation scopes; current authoritative runtime/document generation; stale/conflict/unknown disposition; exact-once transition count; independent writer/producer/callback/consumer/reader fences; terminal/quarantine/transfer state; byte and non-byte deltas; release predicate.

No fixture has been executed. No benchmark, hardware test, numeric threshold or gate closure is claimed.


## 24. Generation rollover and stale-message rejection fixtures — not executed

Contract: [Generation Rollover and Stale-Message Rejection Proof](PHASE3_GENERATION_ROLLOVER_AND_STALE_MESSAGE_REJECTION_PROOF.md). These are additional design oracles; they do not replace RES-IDP/RES-REPLAY/RES-WORK/RES-FENCE/RES-MAN, add formal acceptance IDs or authorize Phase 5 execution.

| Fixture | Requirement / decision linkage | Stimulus | Required observable / oracle |
|---|---|---|---|
| RES-GEN-01 | GS-PRS-001…009; IF-03/11 | Prepare successor while predecessor is current | Predecessor remains authoritative until one commit; candidate side effects stay hidden |
| RES-GEN-02 | GS-NFR-005/008; IF-01/03 | Expected predecessor generation changes before commit | Atomic commit rejection; no partial ledger mutation; candidate remains owned for disposal |
| RES-GEN-03 | GS-PRS-001…009; IF-03/11 | Delayed child arrives after root rollover | Stale child rejected before dispatch, permit claim or ledger mutation |
| RES-GEN-04 | GS-NFR-001/005/008; IF-03/11 | Late accepted worker completion arrives after successor root activation | Original destination may reconcile; successor state and ledger generation remain unchanged |
| RES-GEN-05 | GS-NFR-001/005/008; IF-01/11 | Completion destination proposed for reuse before WriterFenced | Reuse denied; old destination remains charged/quarantined |
| RES-GEN-06 | GS-NFR-001/005/008; IF-01/11 | WriterFenced arrives before result consumption | Writer closes; destination remains unavailable until result reconciliation |
| RES-GEN-07 | GS-NFR-001/005/008; IF-01/11 | Result consumed before WriterFenced | Result reconciles once; destination remains unavailable until writer fence |
| RES-GEN-08 | GS-ARC-006/007; Q-T17; IF-05 | Callback races registration admission seal | Pre-seal invocation drains on old context or post-seal invocation is denied before payload dereference |
| RES-GEN-09 | GS-MID-001…008; DEC-039; IF-09 | Old MIDI event arrives after QueueSetGeneration rollover | Event rejected before successor routing; old queue waits for producer fence and consumer disposition |
| RES-GEN-10 | GS-SMG-001…021; DEC-025; IF-06 | Old reader releases after page-slot reuse | Only exact old LeaseID/PageGeneration closes; successor page accounting is unchanged |
| RES-GEN-11 | GS-ARC-006/007; GS-SMG-001…021; IF-05 | Old render generation retains voice/grain or consumer references | Retirement/reclamation waits for exact old references and consumer drain |
| RES-GEN-12 | GS-NFR-005/008; IF-03/11 | Compaction requested while retry remains possible or writer is unfenced | Compaction floor does not advance; old identity remains addressable |
| RES-GEN-13 | GS-NFR-005/008; IF-03/11 | Sequence/epoch reaches configured exhaustion boundary | Identity issuance fails closed; no wrap, reuse or alias |
| RES-GEN-14 | DEC-025/042; GS-SMG-001…021; IF-11 | Root-local replay compaction with live persistent allocation | Resource/disposal identity remains reachable and charged in persistent namespace |
| RES-GEN-15 | GS-NFR-001/005/008; GS-SMG-001…021; IF-01/05/11 | Disposal completion targets reused ResourceID slot | Stale completion cannot release successor bytes or retirement records |
| RES-GEN-16 | GS-PRS-001…009; IF-03/11 | Manifest revision changes between validation and seal | Seal withheld; same accepted-set snapshot is revalidated without rebinding identities |

**Shared oracle:** canonical tuple/digest; namespace owner; predecessor/successor generation; exact original destination/writer/lease/resource/queue/anchor identity; rollover linearization result; ledger revision and exact-once mutation count; stale/duplicate/conflict/OutcomeUnknown disposition; independent producer/callback/writer/consumer/reader fences; byte/non-byte deltas; retained/quarantine state; release predicate.

No fixture has been executed. No benchmark, hardware test, numeric threshold or readiness-gate closure is claimed.

## 25. Per-namespace rollover linearization and physical-reuse fixtures — 2026-11-30
Contract: [Per-Namespace Rollover Linearization and Reuse-Gate Matrix](PHASE3_PER_NAMESPACE_ROLLOVER_LINEARIZATION_AND_REUSE_GATE_MATRIX.md). These fixtures complement RES-GEN and domain-specific callback/shutdown suites; they are planned design oracles only, not formal AC IDs or authorization to execute Phase 5.

| Fixture | Requirement / decision linkage | Stimulus | Required observable / oracle |
|---|---|---|---|
| RES-RLG-01 | GS-PRS-001…009; IF-03/11 | Candidate root prepared while predecessor is current; predecessor revision changes before commit | Successor not activated; predecessor remains authoritative; candidate remains owned for safe disposal |
| RES-RLG-02 | GS-PRS-001…009; GS-NFR-005/008 | Old-root child arrives after successor commit | Rejected before dispatch/permit/ledger mutation; no rebinding |
| RES-RLG-03 | GS-NFR-001/005/008; IF-09 | Producer epoch rolls while old invocation is in flight | New submissions use successor epoch; old invocation remains on old queue/destination |
| RES-RLG-04 | GS-NFR-001/005/008; Q-T17 | Producer/queue slot offered for reuse before no-future-entry and in-flight-return evidence | Reuse denied; old queue/anchor remains charged or quarantined |
| RES-RLG-05 | GS-NFR-001/005/008; IF-03/11 | Worker slot reassigned before side-effect closure/writer fence | Reuse denied; old attempt and destination remain addressable |
| RES-RLG-06 | GS-NFR-001/005/008; IF-01/11 | Result consumed but writer not fenced | Completion destination cannot be reused |
| RES-RLG-07 | GS-NFR-001/005/008; IF-01/11 | Writer fenced but result not consumed/reconciled | Destination remains unavailable |
| RES-RLG-08 | GS-NFR-005/008; IF-01/11 | Old writer fence names a successor destination/attempt generation | Stale fence rejected before ledger mutation |
| RES-RLG-09 | DEC-025/042; GS-SMG-001…021; IF-06/07 | Page slot offered for reuse while an exact reader lease remains | Reuse denied; old page generation and pinned charge remain |
| RES-RLG-10 | GS-NFR-005/008; GS-SMG-001…021 | Duplicate old lease release after page-slot reuse | Only old lease closes idempotently; successor page unchanged |
| RES-RLG-11 | GS-ARC-006/007; GS-SMG-001…021; IF-05 | Render swap commits while old voice/grain still references displaced generation | Successor render is current; old pool remains retained |
| RES-RLG-12 | GS-ARC-006/007; Q-T17; IF-05 | Callback externally registered while local admission gate remains sealed | Candidate payload cannot be dereferenced before local activation |
| RES-RLG-13 | GS-ARC-006/007; Q-T17; IF-05 | Local callback seal commits but external fence/in-flight-return evidence is missing | Anchor/payload reuse denied; old context remains charged/quarantined |
| RES-RLG-14 | GS-MID-001…008; DEC-039; IF-09 | Queue-set switch while old producer can still enqueue | Old events remain old-generation and are drained/rejected there |
| RES-RLG-15 | GS-PRS-001…009; IF-03/11 | Shutdown manifest revision changes before validate-and-seal | Seal withheld; exact accepted set is revalidated |
| RES-RLG-16 | DEC-025/042; GS-PRS-001…009; IF-11 | Root compaction begins while persistent transfer is OutcomeUnknown | Same TransferID and ResourceID/Generation remain retained |
| RES-RLG-17 | GS-NFR-005/008; IF-03/11 | Generation/sequence exhaustion while an old identity remains retained | New issuance fails closed; no wrap, alias, reset or reuse |
| RES-RLG-18 | GS-ARC-006/007; GS-NFR-001/005/008; Q-T17 | One namespace rolls while another namespace's old fence is unresolved | Only the named namespace changes authority; unrelated obligations remain charged |

**Shared oracle:** namespace owner/stable identity; exact predecessor/successor generation; parent Root/Operation; reservation and ledger/domain revisions; prepare/commit result and linearization point; old-message class; exact destination/writer/lease/queue/anchor/resource/manifest identity; independent fence/drain/reconciliation predicates; byte/non-byte deltas; quarantine/retention state; physical reuse decision.

No fixture has been executed. No benchmark, hardware test, numeric threshold or readiness-gate closure is claimed.


## 26. Cross-namespace transaction and partial-activation recovery fixtures — 2026-11-30
Contract: [Cross-Namespace Transaction Commit, Partial Activation & Recovery Proof](PHASE3_CROSS_NAMESPACE_TRANSACTION_COMMIT_AND_PARTIAL_ACTIVATION_RECOVERY_PROOF.md). These are planned design oracles only, not formal AC IDs and not authorization to execute Phase 5.

| Fixture | Requirement / decision linkage | Stimulus | Required observable / oracle |
|---|---|---|---|
| RES-XACT-01 | IF-01/03/11; GS-NFR-005/008 | Participant set or policy revision changes after admission | Reject mutation; original envelope remains immutable |
| RES-XACT-02 | IF-01/03/11; Q-T07 | One participant lacks byte or record reservation | No prepare side effect or dispatch; predecessor unchanged |
| RES-XACT-03 | IF-03/05/06/07/11 | Required prepare fails before any commit | No participant visible; exact candidate/reservation cleanup only after quiescence |
| RES-XACT-04 | IF-01/03/11; GS-NFR-005/008 | Duplicate prepare/commit for one participant | Idempotent same receipt; no second charge/publication |
| RES-XACT-05 | IF-01/03/05/06/07/09/11 | Participant commit sees stale domain/ledger revision | Reject before mutation; predecessor remains authoritative |
| RES-XACT-06 | IF-03/05/06/07/09/11 | Class C prerequisite commits; dependent rejects | Dependency blocked; aggregate Partial/Recovering, not Committed |
| RES-XACT-07 | IF-01/03/11; GS-NFR-005/008 | Commit succeeds externally but acknowledgement is lost | OutcomeUnknown; same IDs retained and reconciled |
| RES-XACT-08 | IF-01/03/11; GS-NFR-005/008 | Compensation is retried or acknowledged ambiguously | One linked compensation identity and exact-once accounting |
| RES-XACT-09 | DEC-042; AC-AUD-028; IF-05/06/07 | Four-layer Freeze preparation has mixed outcomes | No inferred policy or subset activation before owner decision |
| RES-XACT-10 | DEC-025/042; IF-05/06/07/11 | Restore candidate fails after partial decode | Current runtime/source remains authoritative; candidate safely retained/disposed |
| RES-XACT-11 | DEC-025; Q-T15; IF-06/07/11 | Save replacement succeeds but acknowledgement is lost | Same save identity verified; newer dirty generation remains dirty |
| RES-XACT-12 | Q-T17; IF-05/07/11 | Device candidate commits while callback/render successor is not activatable | No dependent render publication; old anchor/render resources remain charged |
| RES-XACT-13 | DEC-039; GS-MID-001…008; IF-09 | MIDI endpoint transition succeeds but successor queue/producer gate fails | No event retagging/cross-generation routing; old queue retained |
| RES-XACT-14 | GS-SMG-001…021; IF-05/06/07 | Recording finalization races page publication and reader acquisition | Exact watermark/lease order; no uncommitted frame or page reuse |
| RES-XACT-15 | GS-PRS-001…009; IF-03/11 | Shutdown begins with partially committed transaction | Exact participant set in manifest; no clean-shutdown eligibility |
| RES-XACT-16 | DEC-025/042; IF-06/07/11 | Persistent transfer is OutcomeUnknown during root close | Same TransferID/ResourceID retained; no compaction or double charge |
| RES-XACT-17 | IF-03/05/06/07/09/11 | Recovery worker stalls while independent participant drains | Affected closure quarantined; independent safe drain proceeds without wait cycle |
| RES-XACT-18 | GS-NFR-005/008; IF-01/03/11 | Transaction/participant identity exhausts during partial recovery | Fail closed; no wrap, rebinding, unsafe release or successor mutation |

**Shared oracle:** immutable transaction class/policy and participant set; exact parent/participant namespace identities and generations; expected domain/ledger revisions; reservation provenance and byte/non-byte deltas; prepare/commit receipts; externally visible state; same-ID retry/reconciliation; recovery/compensation identity; independent writer/reader/callback/consumer fences; quarantine and final physical-reuse decision.

No fixture has been executed. No benchmark, hardware test, numeric threshold or readiness-gate closure is claimed.

## 27. Cross-domain transaction dependency and failure-cut fixtures — 2026-11-30

Contract: [Cross-Domain Transaction Dependency Graph and Failure-Cut Analysis](PHASE3_CROSS_DOMAIN_TRANSACTION_DEPENDENCY_GRAPH_AND_FAILURE_CUT_ANALYSIS.md). These are planned design oracles only; they are not formal AC IDs or executed Phase 5 tests.

| Fixture | Requirement / decision linkage | Stimulus | Required observable / oracle |
|---|---|---|---|
| RES-CUT-01 | IF-01/03/11; GS-NFR-005/008 | Participant/dependency set changes after admission | Reject graph mutation; immutable envelope and original reservation remain authoritative |
| RES-CUT-02 | DEC-025; GS-PRS-001…009; Q-T15 | Restore decode/migration child fails before candidate validation | Current runtime/source remains authoritative; exact child/reader/candidate obligations retained or safely disposed |
| RES-CUT-03 | IF-03/05/07/11; GS-ARC-006/007 | Restore candidate validates but commit sees stale runtime/ledger revision | Reject before publication; no partial ledger mutation; predecessor remains authoritative |
| RES-CUT-04 | DEC-025/042; Q-T15 | Save staging or verification fails before external replacement | Previous destination/project references remain authoritative; candidate cleanup waits for exact writer/reader evidence |
| RES-CUT-05 | DEC-025; Q-T15; GS-NFR-005/008 | External Save replacement may have committed but acknowledgement is lost | OutcomeUnknown; same save/transaction identity inspected and reconciled exactly once |
| RES-CUT-06 | Q-T17; IF-05/07/11 | Device candidate commits while dependent render/callback participant fails | Preserve committed participant; block dependent activation; retain old/new resources; no fictional rollback |
| RES-CUT-07 | Q-T17; GS-ARC-006/007 | Device stop/destroy returns without authoritative no-future-entry/in-flight-return proof | Old anchor/payload/render resources remain charged or quarantined; no reuse |
| RES-CUT-08 | DEC-039; GS-MID-001…008; IF-09 | MIDI endpoint is available but successor queue-set admission fails | No successor routing/activation; no event retagging; old topology remains under exact identity |
| RES-CUT-09 | GS-MID-001…008; Q-T17 | Successor queue-set commits while old producer callback is in flight | Old queue/anchor remains retained; successor events use only successor generation |
| RES-CUT-10 | DEC-025/042; GS-SMG-001…021 | Recording finalization races writer closure, watermark, page publication and reader acquisition | No uncommitted frame exposed; fences/receipts separate; exact lease/page generation retained |
| RES-CUT-11 | DEC-042; AC-AUD-028; GS-SMG-021 | Global Freeze has mixed or OutcomeUnknown participant preparations | No subset activation and no inferred all-or-nothing policy; four identities/reservations remain visible |
| RES-CUT-12 | IF-03/05/06/07/09/11 | Class C prerequisite commits and required dependent participant fails | Dependency closure stays blocked; committed participant remains authoritative; aggregate Partial/Recovering or Quarantined |
| RES-CUT-13 | IF-01/03/11; GS-NFR-005/008 | Failure requires compensation but no compensation reservation/receipt destination was admitted | No compensation side effect begins; affected closure remains retained/quarantined |
| RES-CUT-14 | IF-01/03/11; GS-NFR-005/008 | Delayed participant receipt arrives after expected generation/revision is superseded | Reject stale mutation; reconcile only exact original identity where permitted |
| RES-CUT-15 | IF-01/03/11; GS-NFR-005/008 | Recovery retry follows OutcomeUnknown | Same TransactionID/ParticipantID/external identity; no duplicate side effect or ledger charge |
| RES-CUT-16 | Q-T07; GS-NFR-001/005/008 | Quarantine/failure-retention capacity exhausted at admission | Reject before side effect; existing quarantined obligations are not overwritten or borrowed |
| RES-CUT-17 | GS-PRS-001…009; IF-03/11/12; Q-T17 | Shutdown begins with partial transaction and unresolved callback fence | Exact participants appear in manifest; seal/clean status withheld; safe independent drains may continue |
| RES-CUT-18 | DEC-025/042; IF-03/11/12 | Persistent transfer acknowledgement lost while root close/compaction begins | Same TransferID/ResourceID reconciles; no root-local compaction, double charge or ownership gap |

**Shared oracle:** immutable transaction class/participant/dependency set; edge type and authority; exact owner/generation/domain revision; commit receipts; reservation/ledger provenance and revision; participant state vector; failed-node descendant closure; old/new byte and non-byte occupancy; callback/worker/writer/producer/reader/consumer evidence; OutcomeUnknown/quarantine state; same-identity recovery; exact release predicate.

No fixture has been executed. No benchmark, hardware test, numeric threshold or readiness-gate closure is claimed.

 
## 28. Failure-cut evidence provenance and recovery-capacity fixtures — 2026-11-30

Contract: [Failure-Cut Evidence Provenance and Recovery-Capacity Matrix](PHASE3_FAILURE_CUT_EVIDENCE_PROVENANCE_AND_RECOVERY_CAPACITY_MATRIX.md). These are planned deterministic design oracles only; they are not formal acceptance IDs and do not authorize Phase 5 execution.

| Fixture | Requirement / decision linkage | Stimulus | Required observable / oracle |
|---|---|---|---|
| RES-FCE-01 | IF-01/03/11; GS-NFR-005/008 | Atomic admission lacks one required terminal/reconciliation/quarantine dimension | Reject whole bundle before side effects; no partial ledger charge |
| RES-FCE-02 | Q-T07/Q-T16; GS-NFR-001/005/008 | Capacity source is unknown/unbounded or lacks pre-boundary enforcement | Report exact gap and reject affected admission; never assume zero or infer a cap |
| RES-FCE-03 | IF-01/03/11; GS-NFR-005/008 | Prepare worker fails after candidate materialization but before commit | Candidate bytes, attempt, result destination and abort/disposal obligations remain charged until exact fences and disposal completion |
| RES-FCE-04 | DEC-025/042; Q-T15; GS-PRS-001…009 | Restore/Save candidate and predecessor/staging overlap reaches admitted peak | Count distinct old/candidate/staging allocations and readers; preserve predecessor; reject before overshoot |
| RES-FCE-05 | IF-03/05/07/11; GS-ARC-006/007 | Commit validation sees stale LedgerRevision or domain revision | Reject before mutation; retain candidate for exact safe disposition |
| RES-FCE-06 | IF-03/05/06/07/09/11 | Class C transaction partially commits, then required participant fails | Preserve committed authority; block dependent closure; use only pre-reserved forward recovery or quarantine |
| RES-FCE-07 | IF-01/03/11; GS-NFR-005/008 | Compensation requested without separate operation/reservation/terminal destination | No compensation side effect or post-failure allocation; retain/quarantine affected closure |
| RES-FCE-08 | IF-01/03/11; GS-NFR-005/008 | Commit/side-effect acknowledgement becomes OutcomeUnknown | Retry uses same TransactionID, ParticipantID, ReservationID and external identity; no duplicate charge/side effect |
| RES-FCE-09 | GS-SMG-001…021; GS-PRS-001…009; Q-T07 | Permit maximum converts to smaller materialized allocation while recovery records remain live | One ResourceID byte charge; unused extent returns once; non-byte records remain until consumed/compacted safely |
| RES-FCE-10 | Q-T17; GS-ARC-006/007; IF-05/07/11 | Callback stop/unregister returns without no-future-entry/in-flight-return evidence | Old anchor, payload and render resources remain charged/quarantined; no physical reuse |
| RES-FCE-11 | DEC-025/042; GS-SMG-001…021; IF-03/05/07/11 | Reader, writer, producer and consumer fences arrive independently/out of order | Each identity releases only on its own predicate; one fence cannot release another owner's obligation |
| RES-FCE-12 | GS-PRS-001…009; IF-03/11/12 | Shutdown pre-seal sees changed accepted set or LedgerRevision | Validate-and-seal fails; manifest is re-snapshotted/reconciled; no clean status |
| RES-FCE-13 | GS-PRS-001…009; Q-T17; GS-NFR-005/008 | Shutdown begins with unresolved callback/worker/quarantine obligations | Exact identities and existing reservations appear in manifest; clean status withheld; no duplicate close-scope charge |
| RES-FCE-14 | DEC-025/042; GS-SMG-001…021; Q-T07 | Recording + Freeze + Save overlap while failure cut is reachable | Feasible-state union covers pages, writable headroom, leases, staging, completion, disposal and quarantine without double-counting shared bytes |
| RES-FCE-15 | DEC-025/042; IF-03/11/12 | Persistent transfer is OutcomeUnknown during root close and replay compaction | Same TransferID/ResourceID/ReservationID reconciles; one byte charge and destination disposal identity remain |
| RES-FCE-16 | Q-T16; Q-T07; GS-NFR-001/005/008 | Decoder-private workspace is not bounded by selected API evidence | Complete process-memory claim remains OPEN; no zero-byte assumption, benchmark or fallback |

**Shared oracle:** immutable transaction/participant/dependency identities; evidence class/source revision; reservation and ledger/domain revisions; byte/non-byte vector; terminal/reconciliation/disposal/quarantine destination; commit receipts; independent fence evidence; same-identity recovery; accepted-set/manifest revision; exact physical-reuse decision.

No fixture has been executed. No benchmark, hardware test, numeric threshold, formal acceptance ID or readiness-gate closure is claimed.

## 29. Per-operation failure-cut reachability and incremental recovery-vector fixtures — 2026-11-30

Contract: [Per-Operation Failure-Cut Reachability and Incremental Recovery-Vector Audit](PHASE3_PER_OPERATION_FAILURE_CUT_REACHABILITY_AND_INCREMENTAL_RECOVERY_VECTOR_AUDIT.md). These are planned deterministic design oracles only; they add no formal acceptance IDs and do not authorize Phase 5 execution.

| Fixture | Requirement / decision linkage | Stimulus | Required observable / oracle |
|---|---|---|---|
| RES-OPFC-01 | DEC-025/042; Q-T15/Q-T16; IF-03/11 | Restore decode/migration fails after partial bounded materialization | Old runtime remains authoritative; candidate, child attempt, reader and disposal obligations remain charged until exact cleanup |
| RES-OPFC-02 | IF-03/05/07/11; GS-ARC-006/007 | Restore sees stale commit revision, then a separate run loses publication acknowledgement | Stale validation causes no mutation; ambiguous publication reconciles the same transaction/participant identity |
| RES-OPFC-03 | DEC-025/042; Q-T07/Q-T15; IF-03/11/12 | Concurrent Save readers and serializer staging compete for admitted headroom | Complete reader/byte/result vector is admitted atomically; no partial lease set or post-cut allocation |
| RES-OPFC-04 | DEC-025/042; Q-T15; IF-03/11/12 | Durable replacement acknowledgement is lost while reader cancellation races copy completion | Multi-participant FC-3 is used only if the selected persistence protocol requires it; same-ID reconciliation and independent reader release are proven |
| RES-OPFC-05 | Q-T01/Q-T03/Q-T17; IF-05/07/11 | Device/render candidate preparation fails or sees stale domain revision | Predecessor remains authoritative; candidate disposal uses reserved result and retirement capacity |
| RES-OPFC-06 | GS-ARC-006/007; Q-T17; IF-05/07/11 | Device participant commits but dependent render activation fails | Committed device remains authoritative; dependent closure is blocked; only pre-reserved forward recovery or quarantine is allowed |
| RES-OPFC-07 | Q-T17; GS-NFR-005/008 | Device stop/destroy returns while callback fence or in-flight return is unknown | Anchor, payload and old render resources remain charged; no timeout-based reuse |
| RES-OPFC-08 | DEC-039; GS-MID-001…008; IF-09 | Successor MIDI endpoint exists but complete queue-set reservation/preparation fails | No successor producer/routing activation; old topology and exact queue generation remain intact |
| RES-OPFC-09 | DEC-016/021/034/039; Q-T17; IF-09 | Successor MIDI routing commits while old producer callback and consumer backlog remain | New events use successor generation only; old anchor and queue remain separately retained until producer return and consumer disposition |
| RES-OPFC-10 | DEC-025/042; GS-SMG-001…021; Q-T07 | Recording writer terminates without side-effect closure or final watermark | No final watermark/publication; writer and page obligations remain charged |
| RES-OPFC-11 | DEC-025/042; GS-SMG-001…021; IF-05/07/11 | Recording watermark commits while page publication/reader acquisition is delayed or unknown | Range stays private until publication and lease are authoritative; page, lease and disposal predicates remain independent |
| RES-OPFC-12 | DEC-042; AC-AUD-028; GS-SMG-021 | One or more of four Global Freeze preparations fail or become OutcomeUnknown | Preserve all four identities and aggregate result; no subset publication or inferred all-or-nothing policy |
| RES-OPFC-13 | GS-PRS-001…009; IF-03/11/12 | Shutdown accepted set or LedgerRevision changes between manifest snapshot and seal | Seal is withheld; exact set is revalidated; no entry is omitted/rebound and no clean status is emitted |
| RES-OPFC-14 | GS-PRS-001…009; Q-T17; GS-NFR-005/008 | Shutdown begins with unresolved callback, reader, worker or disposal obligation | Exact owner identities remain in manifest and charged; safe independent drains continue; clean status remains false |
| RES-OPFC-15 | IF-01/03/11/12; GS-NFR-005/008 | Persistent destination owner may have committed but source-ledger acknowledgement is lost | Same TransferID/ResourceID reconciles; both metadata records may coexist; physical bytes are charged once |
| RES-OPFC-16 | GS-PRS-001…009; IF-03/11/12 | Root close overlaps persistent disposal and replay compaction | Destination disposal identity survives root close; replay does not compact before transfer reconciliation |
| RES-OPFC-17 | Q-T07/Q-T16; GS-NFR-001/005/008 | Restore, recording, Freeze, Save, MIDI and device/render overlap at a feasible failure cut | Identity-union byte accounting and separate non-byte dimensions are checked independently; unknown dimensions remain OPEN |
| RES-OPFC-18 | IF-01/03/11; GS-NFR-005/008 | Required compensation/recovery/quarantine destination was not reserved before the irreversible boundary | No recovery side effect or post-cut allocation begins; affected closure remains retained/quarantined |

**Shared oracle:** immutable operation/transaction/participant/reservation identities and generations; source evidence revision; expected/current ledger and domain revisions; identity-deduplicated physical bytes; separate job, terminal, reconciliation, lease, writer, callback/producer, queue, retirement, disposal and manifest occupancy; owner receipts; independent fence evidence; same-identity recovery; exact physical-reuse and clean-shutdown decisions.

No fixture has been executed. No benchmark, hardware test, numeric threshold, formal acceptance ID or readiness-gate closure is claimed.


## 30. Feasible-state × failure-cut cross-product fixtures — 2026-11-30

Contract: [Feasible-State × Failure-Cut Cross-Product Coverage Audit](PHASE3_FEASIBLE_STATE_FAILURE_CUT_CROSS_PRODUCT_COVERAGE_AUDIT.md). These are planned deterministic design oracles only. They are not formal acceptance IDs and do not authorize Phase 5 execution.

| Fixture | Requirement / decision linkage | Stimulus | Required observable / oracle |
|---|---|---|---|
| RES-FSC-01 | DEC-025/042; Q-T07; IF-01/03/11 | Recording + Freeze + Save admission lacks one required non-byte dimension | Reject the complete bundle before side effects; no partial lease/page/serializer charge |
| RES-FSC-02 | DEC-025/042; GS-SMG-001…021; IF-03/05/07/11 | One preparation/materialization fails after other participants prepare | Preserve accepted identities; exact candidate disposal; no peer lease/shared payload release |
| RES-FSC-03 | IF-01/03/11; GS-NFR-005/008 | Ledger or domain revision changes between capture and validation | Reject before mutation; no stale capture rebound to a newer generation |
| RES-FSC-04 | DEC-025/042; Q-T15; IF-03/11/12 | Save/Freeze acknowledgement is lost after possible commit while recording continues | Same TransactionID/ParticipantID/ResourceID reconciliation; no duplicate charge or side effect |
| RES-FSC-05 | Q-T07/Q-T17; IF-01/03/05/07/11 | Sample replacement and device/render successor overlap old readers/callbacks | Atomic cross-domain union or whole-bundle rejection; no local double-spend |
| RES-FSC-06 | GS-ARC-006/007; Q-T17; IF-05/07/11 | Device participant commits while dependent render/sample successor is not authoritative | Preserve committed authority; block dependent activation; pre-reserved recovery or quarantine |
| RES-FSC-07 | DEC-016/021/039; Q-T07/Q-T17; IF-01/09/11 | Device callback and MIDI producer/queue successor admission overlap | Distinct callback and producer capacities; reject whole declared bundle if either dimension fails |
| RES-FSC-08 | DEC-016/021/034/039; Q-T17; IF-09/11 | Device callback return and MIDI producer return/consumer drain complete out of order | Each anchor/queue releases only on its own exact fence/consumer predicate |
| RES-FSC-09 | DEC-025/042; Q-T15/Q-T16; IF-03/11 | Restore decode/migration overlaps Save readers and serializer staging | Child inherits root reservation; Save leases/staging remain independent and charged |
| RES-FSC-10 | DEC-025/042; Q-T15; IF-03/11/12 | Restore publication or Save durable acknowledgement becomes OutcomeUnknown during the other operation | Same original destination/operation identity; no cross-rebinding between candidate, predecessor and Save snapshot |
| RES-FSC-11 | DEC-042; AC-AUD-028; DEC-025; IF-03/05/07/11 | Four-participant Global Freeze overlaps recording and Save | Reserve four outcomes/aggregate plus recording/Save dimensions; preserve owner gate |
| RES-FSC-12 | DEC-042; AC-AUD-028; GS-SMG-021 | One Freeze participant fails/becomes unknown while recording/Save continue | Retain four identities and aggregate; no subset or all-or-nothing policy inferred |
| RES-FSC-13 | GS-PRS-001…009; DEC-025/042; IF-03/11/12 | Shutdown overlaps recording, Freeze and Save obligations | Exact accepted set/participant revisions in manifest; withhold clean status until required predicates resolve |
| RES-FSC-14 | GS-PRS-001…009; Q-T17; GS-NFR-005/008 | Shutdown overlaps old device callback with unknown platform fence | Preserve anchor/payload/render charge; stop/destroy/timeout cannot authorize reuse or clean exit |
| RES-FSC-15 | IF-01/03/11/12; GS-NFR-005/008 | Quarantined resource outlives root while persistent transfer/disposal is OutcomeUnknown | One physical ResourceID charge; exact metadata identities; no capacity borrowing; same TransferID |
| RES-FSC-16 | IF-01/03/05/06/07/09/11/12 | Multi-domain bundle partially commits and one participant fails | Immutable participant graph; committed authority preserved; dependent closure blocked |
| RES-FSC-17 | Q-T17; GS-SMG-001…021; IF-05/07/11 | Callback, producer, reader, consumer, writer and disposal fences complete out of order | No generic Done bit; physical reuse waits for every predicate applicable to that resource |
| RES-FSC-18 | GS-PRS-001…009; IF-01/03/11/12 | Shutdown starts before all multi-domain participants are terminal/reconciled | Manifest references every accepted participant/reservation revision; seal fails on set drift; clean status false |

**Shared oracle:** feasible-state ID and cut ID; immutable operation/transaction/participant/dependency identities and generations; expected/current domain and ledger revisions; identity-unioned ResourceID bytes; separate lease/page/writer/callback/producer/queue/job/terminal/reconciliation/retirement/disposal/quarantine/manifest occupancy; exact owner receipts; independent fence evidence; same-identity OutcomeUnknown reconciliation; exact physical-reuse and clean-shutdown decisions.

No fixture has been executed. No benchmark, hardware test, numeric threshold, formal acceptance ID or readiness-gate closure is claimed.


## 31. State/cut cell-to-oracle traceability fixtures — 2026-11-30

Contract: [State/Cut Cell-to-Oracle Traceability and Residual Coverage Audit](PHASE3_STATE_CUT_CELL_TO_ORACLE_TRACEABILITY_AND_RESIDUAL_COVERAGE_AUDIT.md). The 14 RES-CELL fixture families contain 96 planned deterministic subcases, one for every R/C cell in the preserved 14 × 7 matrix. They are design oracles only; they add no formal acceptance IDs and do not authorize Phase 5 execution.

| Fixture | State | Subcases | State-specific invariant |
|---|---|---|---|
| RES-CELL-00 | FS-00 Stable runtime | FC-0 R; FC-1 C; FC-2 C; FC-3 C; FC-4 C; FC-5 R; FC-6 C | Existing runtime remains authoritative; failed new work cannot mutate or reclaim it. |
| RES-CELL-01 | FS-01 Recording + per-layer Freeze | FC-0 R; FC-1 R; FC-2 R; FC-3 C; FC-4 C; FC-5 R; FC-6 C | Writer/watermark, snapshot, pinned/writable pages and reader leases remain distinct. |
| RES-CELL-02 | FS-02 Recording + Save | FC-0 R; FC-1 R; FC-2 R; FC-3 C; FC-4 C; FC-5 R; FC-6 C | Save captures N; recording may advance to N+1; serializer completion is not durable commit. |
| RES-CELL-03 | FS-03 Freeze snapshot + Save | FC-0 R; FC-1 R; FC-2 R; FC-3 C; FC-4 C; FC-5 R; FC-6 C | Immutable snapshot generation/range and every Save reader lease remain valid. |
| RES-CELL-04 | FS-04 Recording + Freeze + Save | FC-0 R; FC-1 R; FC-2 R; FC-3 C; FC-4 C; FC-5 R; FC-6 C | One coherent capture boundary; independent writer, snapshot, lease, staging and completion lifetimes. |
| RES-CELL-05 | FS-05 Sample replacement + old readers | FC-0 R; FC-1 R; FC-2 R; FC-3 R; FC-4 C; FC-5 R; FC-6 C | Old sample generation remains valid until exact reader/consumer predicates close. |
| RES-CELL-06 | FS-06 Device reconfiguration + old callback | FC-0 R; FC-1 R; FC-2 R; FC-3 R; FC-4 C; FC-5 R; FC-6 C | Device authority, callback anchor/payload, in-flight return, consumer drain and render generations remain separate. |
| RES-CELL-07 | FS-07 MIDI reconnect + old producer/consumer | FC-0 R; FC-1 R; FC-2 R; FC-3 R; FC-4 C; FC-5 R; FC-6 C | Producer epoch, queue-set generation and consumer backlog remain separate; old events are not retagged. |
| RES-CELL-08 | FS-08 Restore + current runtime | FC-0 R; FC-1 R; FC-2 R; FC-4 C; FC-5 R; FC-6 C | Restore Class A keeps the predecessor authoritative until one complete candidate publication; FC-3 is N/A. |
| RES-CELL-09 | FS-09 Global Freeze | FC-0 R; FC-1 R; FC-2 R; FC-3 C; FC-4 C; FC-5 R; FC-6 C | Four participant identities and one logical aggregate boundary; AC-AUD-028 remains unresolved. |
| RES-CELL-10 | FS-10 Shutdown pre-seal | FC-0 R; FC-1 R; FC-2 R; FC-4 C; FC-5 R; FC-6 R | Exact accepted set, reservation provenance and manifest revision; FC-3 is N/A because partial drain is not activation. |
| RES-CELL-11 | FS-11 Partial quarantine | FC-0 C; FC-1 C; FC-2 C; FC-3 C; FC-4 R; FC-5 R; FC-6 C | Quarantined obligations stay charged; disjoint progress requires proof; no capacity borrowing. |
| RES-CELL-12 | FS-12 Persistent disposal after root close | FC-0 R; FC-1 R; FC-2 R; FC-3 C; FC-4 C; FC-5 R; FC-6 C | TransferID/ResourceID bind source/destination; physical bytes count once; disposal survives root close. |
| RES-CELL-13 | FS-13 Cross-domain admitted bundle | FC-0 R; FC-1 R; FC-2 R; FC-3 R; FC-4 C; FC-5 R; FC-6 C | Immutable participant graph and global vector; atomic admission, exact committed authority and independent fences. |

**Per-cell oracle composition:** each applicable subcase combines its state invariant with the cut oracle defined in the companion audit: FC-0 atomic reject-before-side-effect; FC-1 preserve predecessor and retain candidate cleanup obligations; FC-2 reject stale identity/revision before mutation; FC-3 preserve committed participants and block dependent closure; FC-4 reconcile the same identity while retaining charges; FC-5 wait for each exact independent fence/reclamation predicate; FC-6 validate-and-seal the exact accepted set and withhold clean status.

**Shared oracle:** state/cut key; operation/transaction/participant/resource identities and generations; expected/current domain and ledger revisions; identity-unioned physical bytes; separate page/lease/writer/callback/producer/queue/job/terminal/reconciliation/retirement/disposal/quarantine/manifest dimensions; exact owner receipts; same-identity OutcomeUnknown reconciliation; physical-reuse and clean-shutdown decision.

RES-CELL-00…13 contain 96 planned subcases (57 R + 39 C). The two N/A cells have no subcase by design. Existing RES-FSC-01…18 remain separate composite cross-state fixtures. No fixture has been executed; no benchmark, hardware test, numeric threshold, formal acceptance ID or readiness-gate closure is claimed.

## 32. Conditional state/cut prerequisite and evidence-gate disposition — 2026-11-30

Contract: [Conditional Cell Prerequisite and Evidence-Gate Matrix](PHASE3_CONDITIONAL_CELL_PREREQUISITE_AND_EVIDENCE_GATE_MATRIX.md).

- The 39 C cells retain their existing RES-CELL-xx/FC-y keys; no new fixture or acceptance IDs are minted.
- Each conditional subcase now has an explicit trigger, gate union and policy-neutral model assertion.
- Missing prerequisites are reported Not Applicable for that run, not Passed.
- Model-only assertions remain separate from platform integration (Q-T01/Q-T03/Q-T17), persistence (Q-T15), decoder (Q-T16), finite capacity (Q-T07) and owner policy (AC-AUD-028).
- FS-09 Global Freeze policy assertions remain owner-blocked; no other state inherits that gate.
- All 96 RES-CELL subcases and 18 RES-FSC fixtures remain planned only. No Phase 5 execution is authorized.

## 33. Conditional-cell execution descriptor and claim-level result taxonomy — 2026-11-30

Contract: [Conditional-Cell Execution Descriptor and Result Taxonomy](PHASE3_CONDITIONAL_CELL_EXECUTION_DESCRIPTOR_AND_RESULT_TAXONOMY.md).

- Reuses the existing `RES-CELL-xx/FC-y` keys for all 96 R/C cell subcases; adds no fixture or formal acceptance IDs. RES-FSC-01…18 remain separate composite-overlap fixtures.
- Defines one logical descriptor with exact trigger, initial state, canonical identities/generations, expected domain/ledger revisions, gate set, validation scope, fault-injection boundary, reservation footprint, oracle claims, cleanup predicates, environment and source provenance.
- Assertions are claim-level so a policy-neutral MODEL claim may be ELIGIBLE while a separate PLATFORM, DURABILITY, CAPACITY, LIVENESS or OWNER claim remains BLOCKED. No aggregate scenario PASS may hide a blocked claim.
- Canonical claim dispositions: NOT_APPLICABLE, BLOCKED, ELIGIBLE, RUNNING, PASS, FAIL and INCONCLUSIVE. Missing trigger is NOT_APPLICABLE, not PASS; an unclosed gate is BLOCKED; ELIGIBLE is readiness only.
- PASS/FAIL requires actual execution at the declared scope. A MODEL/CORE result cannot close a platform, durability, capacity, liveness, hardware or measurement gate. MEASUREMENT remains unauthorized by this PR.
- Result provenance pins descriptor revision, exact source/test commit, environment, identities/generations, revisions, reservation occupancy, fault trace, owner receipts and artifact hashes. Reruns create a new ResultAttemptID; completed results are immutable.
- Teardown follows the same release predicates as the architecture contract. OutcomeUnknown, missing fence or uncertain reader/writer/callback state retains the exact identity/charge; test teardown is not a release authority.
- Worked claim splits cover FS-09/FC-3 (AC-AUD-028), FS-06/FC-6 (Q-T03/Q-T17/Q-T07) and FS-02/FC-4 (Q-T15/Q-T07).
- This is test-design documentation only. No test, benchmark, hardware run, Phase 5 execution, implementation or readiness-gate closure is claimed. The 98-cell matrix (57 R/39 C/2 N/A), 96 R/C subcases, 7/66 documentary readiness and 124/124 R1 traceability remain unchanged.


## 34. Conditional-cell descriptor catalog and claim-gate mapping — 2026-11-30

The [Conditional-Cell Descriptor Catalog and Claim-Gate Mapping](PHASE3_CONDITIONAL_CELL_DESCRIPTOR_CATALOG_AND_CLAIM_GATE_MAPPING.md) expands all 39 existing C cells into one catalog row per `RES-CELL-xx/FC-y` key.

- Reuses all existing keys; adds no fixture IDs, acceptance IDs, state/cut cells or readiness criteria. RES-FSC-01…18 remain separate composite fixtures.
- Each row binds the exact trigger, state/cut, evidence-gate condition, deterministic model oracle and claim families. State-specific identity envelopes and cut-specific revision/identity envelopes complete the logical descriptor without inventing a runtime schema.
- Claim families are split into MODEL, CAPACITY/Q-T07, DURABILITY/Q-T15, DECODER/Q-T16, PLATFORM/Q-T01/Q-T03/Q-T17, OWNER/AC-AUD-028, ROOT-OWNER and LIVENESS only when the instantiated path requires them. “Participant-specific” and “only if” gate conditions remain conditional.
- The catalog preserves the distinction between a specified model claim and a future ELIGIBLE result. No claim is executed; no PASS/FAIL, finite capacity, platform fence, durability or liveness evidence is asserted.
- DECISIONS_LOG remains unchanged; DEC-025/042/043 and DEC-004/026 format scope are preserved. AC-AUD-028, multiple-open-document policy and Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17 remain open.
- Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124. No gate is closed.

No code, DSP, Plugin Shell, AU/VST3 host implementation, benchmark, hardware test, Phase 5 execution or merge was performed.


## 35. Conditional claim-oracle ownership and release-predicate crosswalk — 2026-11-30

Normative crosswalk: [Conditional Claim Oracle Ownership and Release-Predicate Crosswalk](PHASE3_CONDITIONAL_CLAIM_ORACLE_OWNERSHIP_AND_RELEASE_PREDICATE_CROSSWALK.md).

- Maps all 39 existing conditional `RES-CELL-xx/FC-y` descriptors to the semantic domain owner/receipt source and exact claim-specific release predicate.
- Separates MODEL ownership from Resource Coordinator ledger authority, local capacity enforcement, persistence durability, decoder, platform callback/producer, owner-policy, root-policy and liveness evidence.
- Defines independent release predicates for candidate allocations, render generations, reader leases, recording writers/pages, completion destinations, callback anchors/payloads, MIDI producer/queue sets, workers, durable destinations, quarantine and persistent disposal.
- A claim PASS cannot release another domain's resource or close a different evidence gate. Unknown/unfenced obligations remain charged or quarantined; timeout, queue-empty, stop/unregister, result visibility and test teardown are insufficient.
- Reuses all existing descriptor/fixture/acceptance IDs. No tests, benchmark, hardware run or Phase 5 execution is claimed. DEC-025/042/043 and DEC-004/026 remain unchanged; AC-AUD-028 and multiple-open-document policy remain owner-gated.
- Readiness remains 7/66 and R1 traceability remains 124/124; no SG/Q-T gate is closed.


## 36. Claim evidence artifact acquisition and closure records — 2026-11-30

Normative index: [Claim Evidence Artifact Manifest](PHASE3_CLAIM_EVIDENCE_ARTIFACT_MANIFEST_AND_CLOSURE_CHECKLIST.md).

- Existing RES-* fixture families remain planned only; EVID labels are not fixtures or Acceptance Criteria.
- Any future run must bind its descriptor to the EVID artifact, exact source/test commit, environment, identity/revision, authority class and immutable ResultAttemptID.
- Platform callback tests separately capture source closure, in-flight return, consumer drain and reader release; stop/unregister/dispose is not assumed to provide all barriers.
- Capacity tests prove finite maxima and pre-boundary enforcement; measurements require separate authorization. Durability tests capture committed artifacts and reopen/recovery outcomes.
- A model/core PASS cannot close a higher-scope claim or gate.

No test, benchmark, hardware run, process-memory measurement or Phase 5 execution is authorized or claimed. No fixture, acceptance ID or readiness criterion is added.


## 37. Evidence source authority and immutable revision prerequisites — 2026-11-30

Normative crosswalk: [Evidence Artifact Source, Authority & Revision Crosswalk](PHASE3_EVIDENCE_ARTIFACT_SOURCE_AUTHORITY_AND_REVISION_CROSSWALK.md).

- Every future result must pin the exact PR/source commit, per-file blob SHA, external API/source revision, target OS/SDK, toolchain, fixture descriptor and immutable ResultAttemptID.
- A Git blob SHA proves source-byte identity only; it is not an authority receipt, implementation result or test hash.
- API pages support only their documented semantics. Stop/unregister/dispose/cancel is not a callback/worker drain unless the exact API contract proves the required scope.
- C claims require enforced finite maxima and pre-boundary rejection; M claims require separate authorization; O/legal claims require explicit receipts.
- Seven principal input blobs in the manifest's historical §10 baseline have drifted; future acquisition must use the current crosswalk revisions, not historical hashes.

No fixture or Acceptance Criteria is added. No test, benchmark, hardware run, process-memory measurement or Phase 5 execution is authorized or claimed.


## 38. DEC-043 host-fixture disposition — 2026-11-30

The [Source Authority Conflict & Supersession Audit](PHASE3_SOURCE_AUTHORITY_CONFLICT_AND_SUPERSESSION_AUDIT.md) classifies the existing AU/VST3 host-specific fixture families as future-format evidence plans.

- AU component, VST3 bus/category, host persistence, dirty-state notification, host MPE and cross-host callback fixtures remain planned reference material only.
- They are not active Standalone test execution tasks and do not authorize host prototypes, SDK integration, host certification or benchmark work.
- Revisit them only after the owner approves the Standalone readiness gate and separately authorizes the plugin-phase work.
- DEC-004/026 product-format scope remains approved; DEC-043 work sequencing is unchanged.

No fixture ID, Acceptance Criterion or pass result is added. No test was run.


### Global-vector semantic reconciliation — 2026-11-30

RES-GVEC-16 explicitly covers the separate `B_opaque` decoder/library workspace component. `J_d` remains preparation-job capacity; `X_d` and `Cw_d` remain separate execution and worker-completion capacities. These are planned oracles only; no fixture was executed and no readiness gate is closed.


## 47. Global-vector component completeness and no-double-count fixtures — 2026-11-30

Detailed contract: [Global Vector Component Completeness and No-Double-Count Audit](PHASE3_GLOBAL_VECTOR_COMPONENT_COMPLETENESS_AND_NO_DOUBLE_COUNT_AUDIT.md). The fixtures below are planned design oracles only; none is authorized or executed by this section.

| Fixture | Requirement / decision linkage | Stimulus | Required observable/assertion |
|---|---|---|---|
| RES-GVEC-19 | GS-NFR-001/005/008; IF-01/11 | Enumerate root/displacement and command/job occupancy | A_d/U_d/S_d/P_d/J_d are represented once; child inheritance and aggregate bounds do not duplicate charges. |
| RES-GVEC-20 | GS-SMG-001…021; IF-01/03/11 | Overlap permit, replay, claimed attempt and allocation records | PM_d/I_d/W_d/G_d/A_live_max/I_persist_max remain distinct where lifetimes coexist. |
| RES-GVEC-21 | GS-NFR-001/005/008; IF-05/06/07/11 | Delay typed outcomes, execution and disposal completion independently | Cmat/Cext/Ccancel/X/Cw/D and persistent variants retain their own release predicates. |
| RES-GVEC-22 | GS-SMG-001…021; IF-05/11 | One retirement waits on multiple readers and delayed disposal result | N_r/L_r/R_max/RetireDoneSlots remain independently occupied; no reader or completion slot is inferred free. |
| RES-GVEC-23 | GS-NFR-001/005/008; IF-01/11 | Keep terminal, reconciliation, status and quarantine facts live together | Cap_term/Cap_recon/Cap_status/Cap_life map to physical records; CompletionMax is derived, not added again. |
| RES-GVEC-24 | GS-MID-001…008; GS-SMG-001…021; Q-T17 | Overlap recording retention, device/MIDI producers and consumer backlog | Pinned/writable pages, producer streams, callback anchors/in-flight callbacks, queue sets, event slots and backlog remain distinct. |
| RES-GVEC-25 | GS-ARC-006/007; GS-NFR-001/005/008; DEC-025/042 | Keep render generation, close manifest, quarantine and persistent disposal live across root close | Voice/grain and generation retention, close-scope, quarantine, I_persist_max and D_persist_max remain represented until their own release. |
| RES-GVEC-26 | GS-NFR-001/005/008; IF-01/11/12; Q-T16 | Compare byte ledger, metadata backing storage and aggregate views | ResourceID bytes and record backing bytes are counted once; B_opaque stays separate; aggregate maxima and logical classes are not additive pools. |

Shared oracle: exact root/child/domain/operation/generation and ResourceID identities; per-dimension occupancy; ReservationID and LedgerRevision; slot generation and logical-to-physical mapping; writer/consumer/fence/lease/transfer receipts; and exact-once charge/release transitions. These are design fixtures only, not formal AC IDs or executed results.

No test, benchmark, hardware run, process-memory measurement or Phase 5 execution is authorized or claimed.
