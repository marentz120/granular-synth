# Phase 3 Capacity Dimension Ownership and Source Closure Register

**Version:** 0.1 — Standalone capacity ownership/source closure register (2026-11-30)  
**Status:** Documentary architecture register only. No numeric maximum, platform API, framework, executor, allocator, synchronization primitive, benchmark or implementation is approved.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 host research and engineering remain deferred.  
**Authority:** DEC-017/019/020/025/028/039/040/042/043; Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17; SG-01…SG-11; IF-01/03/05/06/07/09/11/12.  
**Controlling crosswalk:** [Capacity Evidence and Enforcement Matrix](PHASE3_CAPACITY_EVIDENCE_AND_ENFORCEMENT_MATRIX.md), [Standalone Admission Concurrency Envelope](PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md), [Feasible-State Capacity Enumeration](PHASE3_FEASIBLE_STATE_CAPACITY_ENUMERATION_AND_GLOBAL_RESERVATION_VECTOR_PROOF.md).

## 1. Purpose and finding

The Capacity Evidence and Enforcement Matrix already identifies the evidence class, pre-boundary enforcement point, fail-closed behavior and planned oracle for each major Standalone domain. The remaining gap is ownership precision: a capacity row can still be misunderstood as having several competing authorities, or as having a single authority that owns facts it cannot prove.

This register assigns four distinct responsibilities without inventing human assignments or changing product policy:

1. **Domain contract owner** — the one architecture/service boundary authoritative for the operation's semantics, accepted state transitions and release predicate.
2. **Shared admission authority** — the Resource Coordinator, which alone serializes the global reservation ledger and exact-once accounting.
3. **Evidence authority** — the source that can legitimately establish the bound: approved product requirement/decision (P), selected platform/API guarantee (A), enforced bounded configuration (C), separately authorized measurement (M), or explicit owner policy (O).
4. **Enforcement owner** — the domain boundary that must reject before creating the obligation; the coordinator's ledger decision is necessary but does not replace domain-side pre-boundary enforcement.

A domain contract owner does not set a global numeric budget. The Resource Coordinator does not decide product semantics, platform guarantees or owner policy. A fixture does not establish a bound until its enforcement and verification evidence exist.

## 2. Ownership rules

- Exactly one **primary domain contract owner** is named for each capacity dimension below. Supporting specifications may define subordinate behavior, but may not create a second ledger or override the primary owner's release predicate.
- The Resource Coordinator remains the single shared admission/accounting authority for all dimensions that consume shared capacity.
- Callback, audio-render and MIDI producer contexts never synchronously query or mutate the coordinator. Their owners enforce already-admitted immutable limits and publish only through pre-reserved bounded channels.
- The source of a finite maximum must be explicit. Product cardinality is not concurrency evidence; API stop/dispose is not a quiescence guarantee unless the selected contract says so; typical usage is not a bounded configuration; raw payload arithmetic is not a process-memory budget.
- A row remains **OPEN** until source, unit, lifetime, pre-boundary enforcement, ledger identity, saturation behavior, release predicate and validation oracle are all evidenced. A document link alone does not close it.
- Every closure record must capture the exact source commit SHA, target/API version, configuration, fixture revision, observed result and reviewer/approval authority. Do not record only a mutable file path.

## 3. Canonical dimension ownership register

| Capacity dimension | Primary domain contract owner | Shared admission authority | Evidence class required | Enforcement owner / boundary | Release predicate | Planned oracle / current blocker |
|---|---|---|---|---|---|---|
| Root document transactions (A_d), child envelope and displaced generations (U_d) | Standalone Application and Document Lifecycle Audit | Resource Coordinator | O for multiple-open-document policy; C for enforced root/child maxima; Q-T15 for document lifecycle | Application/document service, before candidate document/runtime creation or child dispatch | Root and every child/reader/worker/retirement obligation terminal, fenced and reconciled; persistent resources transferred before root close | RES-CAP-01, RES-ADM-34/35. Multiple-open-document policy and all maxima OPEN |
| Sample, asset and decoder materialization (PM_d, G_d, Cmat_d, Cext_d, Ccancel_d, A_live_max, `B_known`; separate `B_opaque`) | Standalone Audio Rate, Decode and Resource Admission Audit, with Sample and State Lifecycle as payload authority | Resource Coordinator for project-owned `B_known`; opaque `B_opaque` remains a separate Q-T16 evidence dimension | A for selected decoder/API output/workspace guarantees; C for chunk/permit limits; M only for separately authorized aggregate measurements | Asset/decode service, before every project-owned allocation, chunk or growth permit claim | Definitive no-allocation or disposed candidate; otherwise project-owned allocation remains charged through readers, retirement and non-RT disposal; opaque workspace is not treated as zero | RES-CAP-02, RES-MAT-01…27. Q-T16 private workspace and format evidence OPEN |
| Project open, restore and migration peak | Standalone Project Persistence and Recovery Audit; State I/O Scheduling owns serializer/parser scheduling details | Resource Coordinator | O for document policy; C for parser/chunk/staging bounds; Q-T15 for schema/container/durability evidence | Project service, before candidate materialization and before each chunk/growth | Candidate rejected and disposed, or one complete candidate committed; source project/old runtime retained until its independent readers close | RES-CAP-03 and persistence fixtures. Container, codec, migration, durability and multiple-document policy OPEN |
| Recording pages, Freeze snapshots, pinned-page, lease-record and writable-page capacity | Freeze Behavior Specification owns approved snapshot semantics; Sample and State Lifecycle owns recording/page lifecycle | Resource Coordinator | P for DEC-025/042 payload semantics; O for AC-AUD-028 mixed-result policy; C for page/session/lease maxima; M for any authorized retention workload | Recording/Freeze domain owner, before writer/session activation, lease grant or snapshot descriptor publication | Each reader lease released for its exact source/page generation; writer watermark and snapshot outcome reconciled; writable/pinned capacity released independently | RES-CAP-04/10, RES-COEX, RES-CTX. Page/session maxima and AC-AUD-028 OPEN |
| Device/render generations, callback registrations and render scratch | Standalone Device and Application Lifecycle Audit owns device generation; Audio I/O Specification owns render contract | Resource Coordinator | A for selected Core Audio/device callback guarantees; C for registration/queue/scratch maxima; Q-T01/Q-T03/Q-T17 target/API evidence | Device coordinator/render-configuration builder, before callback registration or candidate generation activation | External no-future-entry, anchor invocation drain, admitted payload-use drain, audio-consumer drain, source-reader quiescence and non-RT disposal as applicable | RES-CAP-05, RES-QUIESCE-08/09, RES-CTX. Framework, target, API and callback maxima OPEN |
| MIDI producer streams, ingress queues and reconnect generations | Standalone MIDI Device, Clock and Transport Lifecycle Audit | Resource Coordinator | A for selected API callback serialization/quiescence; C for per-stream queue/producer maxima; O only for explicit endpoint/source policy | MIDI endpoint/ingress service, before enabling candidate producer callbacks | Producer callbacks quiescent, old-generation events drained or rejected by consumer, readers released, queue generation retired | RES-CAP-06, MIDI-DEV-10…13, MIDI-MEM-01…04, RES-QUIESCE-10/11. API concurrency and maxima OPEN |
| Voice/grain pools, per-layer admission and render-generation resources | Standalone Audio Rate, Decode and Resource Admission Audit; DSP Architecture remains semantic authority for engine behavior | Resource Coordinator for shared bytes/non-RT preparation; render owner for preallocated slot admission | P for approved layer/engine/parameter scope; C for fixed pool configuration; M for Q-T07 CPU/grain/RAM limits | Render-generation preparation and bounded note/grain admission using already prepared storage; no coordinator call or allocation on callback | Voice/grain no longer references generation; retirement and non-RT disposal complete; fixed slots reusable only after exact release | RES-CAP-07 and SA-GRN/SA-AUD fixtures. Numeric pool/fairness/CPU/RAM evidence OPEN; benchmark not authorized |
| Permit, replay, attempt, allocation, completion, retirement and disposal records | Resource Coordinator Admission Transaction Audit, refined by Permit Lifecycle, Replay Compaction, Worker Termination and Bounded Retirement proofs | Resource Coordinator | C for every finite record/worker/attempt/replay maximum; A for executor/fence guarantees; M only if a performance claim requires authorized measurement | Coordinator before permit issue/claim, worker dispatch, async child creation, publication and disposal dispatch | Exact terminal result consumed, writer/worker/producer fenced, retry/replay closed, ownership transferred or disposal completed; no TTL-only release | RES-CAP-08, RES-MAT, RES-REPLAY, RES-WORK, RES-XFER. Executor and all finite maxima OPEN |
| Global feasible-state byte/non-byte reservation vector | Feasible-State Capacity Enumeration and Standalone Admission Concurrency Envelope define the state set; Resource Coordinator owns admission | Resource Coordinator — sole global ledger authority | P for immutable product constraints; A/C/M/O for each contributing maximum or state exclusion | Atomic root/child admission and bounded extension before any relevant side effect; no per-feature spendable sub-ledgers | Every dimension's obligations independently satisfy its release predicate; aggregate is derived from canonical identities, not separately released | RES-CAP-09, RES-GVEC-01…18. Feasible-set exclusions and all finite maxima OPEN |
| Callback Dispatch Anchors, Payload Contexts and callback-use leases | Callback Context Reclamation Protocol; Per-Domain Callback Admission and Seal Boundary Matrix owns API-specific seal evidence | Resource Coordinator for anchor/payload/lease capacity; registration owner for external lifecycle | A for exact external no-future-entry and callback return guarantee; C for anchor/in-flight maxima | Device/MIDI/listener/decoder registration owner, before external registration and before payload admission | Anchor: external no-future-entry plus all possible anchor invocations returned. Payload: admission sealed, admitted uses drained, consumer/readers/side effects closed | RES-CTX-01…14, RES-DOMAIN-01…12, RES-QUIESCE-07…15. Selected API fence evidence OPEN |
| Completion, status, reconciliation and quarantine channels | Bounded Completion Channels analysis plus Per-Domain Completion Producer/Consumer Matrix; each domain owns its terminal outcome | Resource Coordinator owns reconciliation; domain owner owns terminal semantics/status revision | C for bounded destination/channel capacities; A for writer/worker completion guarantees; O for unresolved policy outcomes | Reserve destination before dispatch/registration; reject new work before boundary on saturation; no callback-side fallback | Terminal result consumed exactly once, writer fenced, status revision reconciled, quarantine released only after the underlying obligation closes | RES-COMP-01…16, RES-PCC-01…12, RES-WFG-01…16. Status/quarantine capacities and service fairness OPEN |
| Persistent allocation/disposal obligations after root close | Reservation-to-Ledger Ownership Transfer Proof; Persistent Resource Lifecycle Matrix | Resource Coordinator with an explicit bounded persistent owner | C for persistent identity/disposal maxima; A for disposal/worker completion evidence | Root owner and coordinator, before serialized ownership-transfer commit | Same TransferID reconciled; persistent owner retains exact allocation/disposal identity until reader quiescence and confirmed disposal | RES-XFER-01…14, RES-CLOSE-01…12, RES-GVEC-13. Persistent-owner maxima and process-exit policy OPEN |

## 4. Evidence closure record — mandatory fields

For every proposed finite maximum, record one closure row with all fields below. If any field is unknown, the dimension remains OPEN and dependent admission must reject/defer before the boundary rather than silently treating the unknown as zero.

| Field | Required content |
|---|---|
| Dimension identity | Canonical symbol, domain, unit, generation/lifetime and whether byte, slot, lease, execution, stream, callback or policy dimension |
| Primary owner | One domain contract owner from §3; no competing source of truth |
| Bound source | P/A/C/M/O classification, exact requirement/decision/API/configuration/measurement |
| Source revision | Exact Git commit SHA and document/API version used for the claim |
| Maximum and scope | Finite value, scope, overlap set and whether root-inherited or independently admitted; symbolic/OPEN if not evidenced |
| Enforcement | Exact service and pre-boundary operation that rejects before allocation/registration/dispatch/publication |
| Ledger mapping | ResourceID/ReservationID/PermitID/LeaseID/AttemptID/CompletionID/SlotGeneration as applicable; physical bytes deduplicated only by exact allocation identity |
| Saturation/failure | Observable rejection, preserved authoritative generation, OutcomeUnknown/quarantine disposition and no partial charge |
| Release proof | Exact writer, callback, reader, consumer, replay, persistence and disposal evidence required for this dimension |
| Validation | Fixture ID, preconditions, deterministic stimulus, oracle, target/configuration and recorded result |
| Approval | Named decision/evidence authority where O-class policy or explicit authorization is required |

### 4.1 No implicit substitution

- A product count (four layers, four Global Freeze participants or five logical recording targets) cannot fill a worker, reader, producer, callback, session or queue maximum.
- A worker limit cannot stand in for callback-producer or reader limits.
- A stop/disconnect/unregister/dispose return cannot stand in for callback-entry closure and in-flight return unless the selected API contract explicitly guarantees it.
- A queue-empty observation cannot stand in for producer quiescence or audio-consumer drain.
- A terminal result or UI status cannot stand in for writer fencing, ledger reconciliation or reader release.
- A file commit cannot stand in for runtime publication, and runtime publication cannot stand in for durable file commit.
- An estimated allocation size cannot authorize materialization beyond its pre-reserved permit; opaque decoder workspace is unknown, not zero.
- A timeout, cancellation request or wall-clock TTL cannot release a claimed/unknown permit, replay identity, callback anchor, reader lease or disposal obligation.

## 5. Cross-document authority and consistency rules

1. Domain specifications remain authoritative for product/payload semantics. DEC-025/042 are preserved; this register does not reinterpret embedded recording/Freeze persistence or Source Snapshot behavior.
2. The Resource Coordinator is the sole authority for global reservation and accounting transitions. Domain owners may own local bounded structures, but no local budget can spend shared headroom independently.
3. The Standalone Admission Concurrency Envelope owns the meaning of A_d as outstanding admitted root transactions. Child operations inherit the root envelope unless a distinct resource identity/capacity claim is proven.
4. The Feasible-State proof owns the allowed overlap set. A state can be excluded only by an approved policy enforced before its side-effect boundary; UI convention, rarity or current non-use is insufficient.
5. The callback reclamation protocol owns the distinction between Dispatch Anchor and Payload Context; API-specific matrices provide evidence but cannot upgrade undocumented stop/dispose semantics.
6. Worker termination, completion delivery, reader quiescence, callback quiescence, consumer drain, replay closure and disposal completion remain independent evidence dimensions.
7. AU/VST3 remain approved R1 product formats under DEC-004/026 but are not active work under DEC-043. No host capacity, callback or persistence claim is imported into this Standalone register.

## 6. Planned validation fixtures — not executed

These fixtures test the completeness and authority of the register, not numeric capacities. They are not formal AC IDs and do not authorize Phase 5 execution.

| Fixture | Scenario | Required oracle | Linkage |
|---|---|---|---|
| RES-CAPOWN-01 | A_d/root limit is proposed without an approved multiple-document policy | Register shows O-class owner gate; root admission does not assume one document or a guessed count | GS-PRS-001…009; SG-01 |
| RES-CAPOWN-02 | Child decode/analysis job is counted as a second root | Child inherits the root envelope unless it has a distinct allocation/capacity claim; no duplicate A_d charge | GS-NFR-001/005/008; IF-01/03 |
| RES-CAPOWN-03 | Decoder workspace is omitted from a sample-load bound | Q-T16 opaque workspace remains unknown; no total memory bound or unpermitted materialization is claimed | GS-SMG-001…021; Q-T16; SG-04/05 |
| RES-CAPOWN-04 | Restore peak omits old runtime or migration staging | Candidate admission includes old + candidate + staging coexistence or rejects before materialization | GS-PRS-001…009; DEC-025/042; Q-T15 |
| RES-CAPOWN-05 | Freeze lease capacity is counted as physical bytes or writable pages are omitted | Pinned pages, lease records and writable capacity remain distinct; no partial descriptor publication | DEC-025/042; AC-AUD-028; GS-SMG-021 |
| RES-CAPOWN-06 | Device stop/destroy status is treated as callback drain | Anchor and payload remain charged until exact API fence, invocation return, consumer drain and reader release are established | GS-ARC-006/007; Q-T17 |
| RES-CAPOWN-07 | MIDI endpoint count is treated as producer-stream/in-flight callback maximum | Producer streams and simultaneous invocations remain separate unless selected API evidence proves serialization | GS-MID-001…008; Q-T17 |
| RES-CAPOWN-08 | Voice/grain cap is inferred from four layers or parameter maxima | Numeric pool limit remains OPEN until C configuration and separately authorized Q-T07 evidence exist | DEC-017/028; Q-T07; SG-05 |
| RES-CAPOWN-09 | Completion/replay records are reclaimed by timeout or before writer fencing | Claimed/unknown records remain charged until terminal reconciliation, writer fence and retry closure | GS-NFR-001/005/008; IF-01/11 |
| RES-CAPOWN-10 | One domain creates a local budget that spends shared global headroom | Coordinator rejects atomically; no per-feature sub-ledger or partial charge is authoritative | GS-ARC-006/007; IF-01/03/11 |
| RES-CAPOWN-11 | Quarantine/status storage is omitted from the completion capacity | Status, terminal, reconciliation and lifecycle/quarantine records retain separate owners and release predicates | GS-NFR-001/005/008; IF-01/11 |
| RES-CAPOWN-12 | Root closes while a persistent allocation/disposal obligation remains | TransferID is committed/reconciled to bounded persistent ownership before root-local records are reclaimed | DEC-025/042; IF-03/11/12 |

## 7. Open evidence and readiness disposition

The register assigns documentary ownership; it closes no technical evidence gate and no numeric maximum.

- **Q-T01/Q-T03:** framework/licensing, supported macOS target and executor remain open.
- **Q-T07:** global voice/grain, CPU and aggregate memory values require separately authorized reference-machine measurement; no benchmark is authorized here.
- **Q-T15:** container, codec, migration and durability evidence remain open.
- **Q-T16:** required format/bit-depth coverage and decoder-private workspace remain open.
- **Q-T17:** supported device/rate/buffer matrix and callback/API lifecycle guarantees remain open.
- **AC-AUD-028:** mixed-result Global Freeze publication policy remains owner-gated.
- **Multiple-open-document policy:** remains owner-gated; no one-document or multi-document maximum is inferred.
- All worker, attempt, reader, producer, callback, queue, lease, completion, status, quarantine, replay, retirement, disposal and persistent-owner maxima remain OPEN until their source and enforcement are evidenced.
- SG-01…SG-11 states and the documentary readiness snapshot remain unchanged; 124/124 R1 acceptance/release-gate links remain documentation traceability only.

**Disposition:** use this register as the owner/source crosswalk for the existing Capacity Evidence Matrix. Next closure work must fill evidence records from approved sources or explicitly retain OPEN; it must not guess a number or promote a planned fixture to a pass.

No product decision, framework/API, numeric maximum, memory budget, allocator, synchronization primitive, executor, scheduler, benchmark, hardware test, implementation or Phase 5 execution is selected or authorized.


## 8. Pre-boundary operation identity and enforcement handoff — 2026-11-30

Normative crosswalk: [Pre-Boundary Enforcement Contract Audit](PHASE3_PRE_BOUNDARY_ENFORCEMENT_CONTRACT_AUDIT.md).

- The primary domain contract owner identifies the first side-effect boundary and enforces the local slot/lease/stream/pool claim there.
- The Resource Coordinator atomically reserves the shared incremental vector and returns a reservation identity/revision; it does not replace the domain's local check or manufacture platform/worker/callback evidence.
- The operation record must connect root/generation, reservation, permit/lease/queue/attempt/command/retirement/disposal identity, boundary ID (PRE-BND-01…14), terminal/failure destination and independent release predicate.
- A missing, unknown or unbounded dimension remains OPEN and causes rejection/defer before the relevant boundary. No local sub-ledger may spend shared headroom.
- Closure evidence must identify the exact source commit, target/configuration, enforcement artifact, fixture revision/result and approval authority. A document cross-link is not an implemented enforcement point.

RES-PRE-01…14 are planned only. This section selects no method signature, API, executor, allocator, synchronization primitive or numeric capacity.

## 9. Identity propagation evidence crosswalk — 2026-11-30

Normative audit: [Cross-Domain Reservation Identity Propagation Audit](PHASE3_CROSS_DOMAIN_RESERVATION_IDENTITY_PROPAGATION_AUDIT.md).

For each capacity dimension, the closure record must now identify the canonical operation tuple and the applicable parent/child RootID/Generation; ReservationID/Generation and LedgerRevision; local PermitID/LeaseID/AttemptID/CompletionDestinationID/ResourceID/ProducerEpoch/RegistrationID/RetirementTicketID/DisposalOperationID/TransferID; the exact generation scope of each; and the independent terminal, fence, reconciliation and release predicates.

- A capacity claim is not closed by naming a local slot or API handle; it must show how that identity is created before the boundary, propagated to every reader/writer/consumer and rejected when stale.
- A local RequestID may correlate an operation but cannot replace the canonical replay tuple or change on retry.
- Completion destination storage and writer capability are distinct capacity/lifetime dimensions.
- A shared ResourceID is byte-charged once per exact ResourceGeneration; independent leases, queue generations, attempts, callback anchors, replay and disposal records remain separately bounded.
- Manifest entries reference existing identities and ledger provenance; they are not extra resource identities.
- The identity audit adds no numeric maximum or evidence class. Missing executor/platform proof remains OPEN.

RES-IDP-01…18 are planned only; no capacity, API, owner policy or gate is closed.


## 10. Conditional-cell claim-owner and release-predicate handoff — 2026-11-30

Normative crosswalk: [Conditional Claim Oracle Ownership and Release-Predicate Crosswalk](PHASE3_CONDITIONAL_CLAIM_ORACLE_OWNERSHIP_AND_RELEASE_PREDICATE_CROSSWALK.md).

- The 39 conditional cell descriptors now resolve to the existing primary dimension/domain owner, local enforcement owner and the claim-specific receipt required for release.
- The Resource Coordinator is not promoted to semantic owner: it remains the sole shared-ledger authority. Domain owners supply operation, writer, reader, callback, producer, persistence and disposal evidence.
- A capacity closure record must preserve the exact ResourceID/Generation and ReservationID/Generation/LedgerRevision, while non-byte identities (lease, writer, anchor, queue, attempt, completion, retirement, disposal and transfer) retain independent lifetimes.
- This handoff adds no maximum and closes no evidence source. Q-T07/Q-T15/Q-T16/Q-T17, platform target/API and owner-policy evidence remain open.


## 11. Artifact-level evidence closure for capacity dimensions — 2026-11-30

Normative index: [Claim Evidence Artifact Manifest](PHASE3_CLAIM_EVIDENCE_ARTIFACT_MANIFEST_AND_CLOSURE_CHECKLIST.md).

- Q-T05/Q-T07 artifacts join product scope, finite enforced configuration, pre-boundary admission, exact unit/lifetime, saturation behavior, global-ledger identity and the domain release predicate.
- Q-T16 treats decoder/library-private workspace as unknown until an exact API/configuration bound exists; omission is never zero.
- Q-T17/SG-02/SG-06 artifacts pin API/OS/SDK and callback/producer concurrency evidence. Four layers, four Freeze participants and five recording targets are not concurrency maxima.
- Q-T15 artifacts include old+candidate+staging peaks, reader leases, durable commit and recovery evidence; worker completion is not durable commit.
- A closure record without authorized evidence class, source/blob revision, pre-boundary enforcement, exact identities or the correct release receipt remains OPEN.

No numeric maximum, sub-ledger, pool, allocator, API or synchronization primitive is added. Q-T05/Q-T07/Q-T15/Q-T16/Q-T17 remain open.


## 12. Source authority and current revision reconciliation — 2026-11-30

Normative source map: [Evidence Artifact Source, Authority & Revision Crosswalk](PHASE3_EVIDENCE_ARTIFACT_SOURCE_AUTHORITY_AND_REVISION_CROSSWALK.md).

- Each dimension's source must be classified P/A/C/M/O independently from the identity of the file/page used.
- The current source crosswalk pins the ownership register and its companion capacity matrix at PR head 300dc81f26456d8896928c8b8b3c20daf9e9a031. The manifest's earlier blob hash for this register is a historical creation-time revision, not the current source pin.
- A symbolic vector or planned fixture is not C evidence. C requires an exact finite maximum, unit/lifetime, overlap scope, pre-boundary enforcement, saturation behavior and validation result.
- M remains separate and requires explicit authorization. This PR authorizes no CPU, process-memory, hardware or benchmark measurement.
- The Resource Coordinator remains the sole shared-ledger authority; domain owners retain semantic ownership and their own release receipts. No source crosswalk changes that division.

No numeric maximum, new pool, local sub-ledger or implementation is selected. Q-T05/Q-T07/Q-T15/Q-T16/Q-T17 remain open.


## 13. Opaque workspace byte-dimension ownership — 2026-11-30

`B_known` remains under Resource Coordinator accounting by exact ResourceID/allocation generation and reservation identity. Decoder/library-private `B_opaque` is a separate Q-T16 evidence dimension; it is not silently entered as a zero-byte ResourceID and is not represented as a project-owned permit. A finite total process-memory claim requires a bounded authoritative decoder/API workspace contract or separately authorized evidence. Until then, `B_total = B_known + B_opaque` remains unknown.


## 14. Canonical vector component coverage and owner preservation — 2026-11-30

Normative audit: [Global Vector Component Completeness and No-Double-Count Audit](PHASE3_GLOBAL_VECTOR_COMPONENT_COMPLETENESS_AND_NO_DOUBLE_COUNT_AUDIT.md).

- The global vector projection is checked against every row in the ownership register, not only the broad domain labels. Root/displacement, command/publication/job, reader/lease, permit/replay/attempt/allocation, typed outcomes, execution/completion, retirement, status/lifecycle, recording, device/MIDI, render, shutdown/quarantine and persistent-owner dimensions are now explicit.
- The Resource Coordinator remains sole shared-ledger authority. The primary domain contract owner in §3 supplies semantic state, enforcement and release evidence; no vector entry transfers semantic ownership to the coordinator.
- Physical bytes are deduplicated by ResourceID/allocation generation. Non-byte identities remain distinct. A record/slot count does not add its backing bytes twice; backing bytes are charged once in B_known.
- B_opaque remains a separate Q-T16 evidence dimension, not a project-owned permit or zero-byte ResourceID. All maxima and owner/API/measurement gates remain OPEN.

No new owner, local sub-ledger, pool, numeric maximum or policy is selected.

## 15. Post-2026-11-30 blob-level reconciliation — 2026-12-01

This addendum records a read-back of the three controlling capacity artifacts from the named PR branch. It deliberately pins **blob content**, not an inferred branch-head commit: the connector read confirms the branch ref and exact file blobs, but this audit does not infer a commit SHA from file metadata.

| Artifact | Blob SHA read on 2026-12-01 | Reconciliation |
|---|---|---|
| This ownership/source-closure register | `82267e8e80bc02eb4a96057ce850cdf9ae23c33e` | Contains §§11–14, including artifact closure, source authority, opaque workspace and full vector projection. |
| Capacity Evidence and Enforcement Matrix | `bac2168fc2f8166e19be8f6774e7909031ca81e6` | §14–16 cross-reference pre-boundary enforcement, failure-cut provenance and full vector component completeness. |
| Global Vector Component Completeness and No-Double-Count Audit | `49d88a3add78bd53a152cb9d01b5e5d17e4e79cf` | §7 assigns normative ownership across vector, source register, evidence matrix, coordinator, memory admission, threading and coexistence proof. |

### Reconciled conclusions

1. **Semantic ownership is singular; accounting authority is shared centrally.** Each capacity dimension retains one primary domain contract owner and its release authority. The Resource Coordinator remains the sole global reservation/ledger authority; Memory Admission owns physical-byte accounting.
2. **Evidence responsibilities are not interchangeable.** The ownership register names semantic owner/release predicate; the capacity matrix names source/enforcement/fail-closed behavior; the global-vector audit checks component completeness and no-double-count. None substitutes for the others.
3. **Opaque decoder workspace remains a real unknown.** `B_opaque` is neither zero nor a project-owned permit. Until Q-T16 provides an authoritative finite bound, a complete process-memory bound cannot be claimed.
4. **No evidence class has been promoted.** Symbolic inequalities and planned RES fixtures remain design artifacts, not C enforcement evidence or M measurement evidence. No benchmark or measurement was performed or authorized.
5. **No closure state changed.** Q-T05/Q-T07/Q-T15/Q-T16/Q-T17, platform/API evidence, all finite maxima, AC-AUD-028 and multiple-open-document policy remain open. DECISIONS_LOG is not modified; DEC-025/042/043 and the Standalone-first boundary remain preserved.

This is a provenance/read-back reconciliation only. It adds no capacity, pool, API, allocator, executor, synchronization primitive, product decision, test result or readiness-gate closure.

