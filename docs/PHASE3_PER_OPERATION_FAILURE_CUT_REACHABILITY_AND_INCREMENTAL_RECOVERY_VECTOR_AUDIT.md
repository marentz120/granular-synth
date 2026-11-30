# Phase 3 — Per-Operation Failure-Cut Reachability and Incremental Recovery-Vector Audit

**Version:** 0.1 — Standalone operation/cut reachability and incremental-vector audit (2026-11-30)  
**Status:** Proposed documentary proof and planned deterministic fixtures only. No numeric capacity, recovery algorithm, executor, platform guarantee, owner policy, implementation or readiness-gate closure is approved.  
**Execution scope:** macOS Standalone under DEC-043. AU/VST3 remain approved R1 product formats under DEC-004/026, but host-specific engineering and host research remain deferred.  
**Authority:** DEC-025/028/039/040/042/043; AC-AUD-028; Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17; IF-01/03/05/06/07/09/11/12; GS-ARC-006/007; GS-MID-001…008; GS-PRS-001…009; GS-SMG-001…021; GS-NFR-001/005/008.  
**Normative companions:** [Cross-Domain Transaction Dependency Graph and Failure-Cut Analysis](PHASE3_CROSS_DOMAIN_TRANSACTION_DEPENDENCY_GRAPH_AND_FAILURE_CUT_ANALYSIS.md), [Failure-Cut Evidence Provenance and Recovery-Capacity Matrix](PHASE3_FAILURE_CUT_EVIDENCE_PROVENANCE_AND_RECOVERY_CAPACITY_MATRIX.md), [Resource Coordinator Admission Transaction Audit](PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md), [Threading and Ownership Specification](THREADING_AND_OWNERSHIP_SPECIFICATION.md), [Phase 5 Test Design Backlog](PHASE5_TEST_DESIGN_BACKLOG.md).

## 1. Purpose and proof boundary

The dependency graph defines the operation DAGs and FC-0…FC-6. The evidence/provenance matrix binds each cut to source revision, reservation, ledger revision, retained obligations and release predicates. This audit adds the missing operation-indexed reachability view:

- Which cuts are reachable for each Standalone operation under its current transaction class.
- Which cuts are conditional on a specific overlap, external acknowledgement, platform fence or owner decision.
- Which cuts are not a distinct operation-level state under the current contract.
- Which incremental byte and non-byte obligations must be covered before the operation crosses its first irreversible boundary.
- Which obligations are already covered by a live/root reservation and therefore must not be charged twice.

This is a symbolic closure audit, not a numeric capacity proof, implementation design, liveness proof or product-policy decision. It does not create a recovery pool. It does not assume that a reachable cut has a selected recovery algorithm. Where a required recovery path is not declared and pre-reserved, the valid disposition remains blocked/quarantined rather than allocating after failure.

The eight operation families are Restore/migration, Save/autosave/recovery/collect, device/render reconfiguration, MIDI reconnect, recording finalization/page publication, Global Freeze, application shutdown and persistent ownership transfer.

## 2. Reachability notation

| Mark | Meaning |
|---|---|
| **R** | Reachable in the operation's current documented state graph. |
| **C** | Conditional on the stated overlap, external acknowledgement, platform evidence or owner-gated policy. The condition is not assumed true. |
| **N/A** | Not a distinct operation-level cut under the current transaction class/contract. This is not a claim that the failure is impossible elsewhere. |
| **—** | No separate incremental obligation beyond the already retained canonical identities; it never means that an obligation may be released. |

FC-6 is cross-operation: it applies when shutdown overlaps an accepted operation. For the Shutdown operation itself, FC-6 is its own terminal seal/clean-status boundary.

A cut is classified by the semantic event, not by a generic error code. For example, a failed preparation is FC-1; a stale revision before mutation is FC-2; a lost acknowledgement after a possible commit is FC-4; and an unresolved fence/reclamation is FC-5. One incident may traverse more than one cut in sequence, but the same identity and byte extent are not charged again at each cut.

## 3. Canonical incremental recovery vector

For an operation, feasible state and cut, define:

\[
V_{\mathrm{inc}}(o,s,f)
=
V_{\mathrm{required}}(o,s,f)
\setminus_{\mathrm{identity}}
V_{\mathrm{already\ covered}}(o,s)
\]

The set difference is identity-aware. It is not subtraction of aggregate counters. The complete obligation is:

\[
V_{\mathrm{cut}}(o,s,f)
=
\operatorname{identity\_union}
\left(V_{\mathrm{live}}(s),V_{\mathrm{inc}}(o,s,f)\right)
\]

The following symbols are views over existing Resource Coordinator dimensions, not new additive pools:

| Symbol | Incremental obligation represented |
|---|---|
| **ΔB** | Distinct physical allocation extents, reserved-but-unmaterialized extents, known staging and workspace. Count bytes once per ResourceID/allocation generation. |
| **ΔJ** | Bounded child-job, worker-attempt or close-scope job records. Child work inherits root-covered headroom; it is not a second root reservation. |
| **ΔT** | Bounded terminal/completion destination records, including exact participant outcomes. |
| **ΔR** | Reconciliation/status records and same-identity outcome accounting. |
| **ΔL** | Independent reader-lease records. Lease records are not physical bytes. |
| **ΔPin** | Distinct pinned page/segment identities retained against reuse. |
| **ΔW_page** | Recorder writable page/segment headroom unavailable while pages are retained. |
| **ΔF_writer** | Writer capability, final-writer fence and recording-attempt records. |
| **ΔA_cb** | Callback anchors and callback-entry/in-flight records with exact generations. |
| **ΔP_prod** | Producer anchors/epochs and producer callback in-flight records. This is distinct from audio/device callback capacity. |
| **ΔQ** | Fixed queue slots, queue-generation metadata and consumer backlog obligations. |
| **ΔRet** | Retirement tickets/credits for distinct displaced generations. |
| **ΔD** | Disposal-completion and persistent ownership/disposal identities. |
| **ΔM** | Shutdown manifest entries and incremental close-scope control/result records. The manifest references existing reservations; it does not duplicate them. |
| **ΔX** | A declared forward-recovery or compensation job/result envelope. It is admissible only if reserved before the original irreversible boundary. |

The vector also retains the existing separate recorder writable-page headroom, materialization permits/allocation records, producer epochs, callback-consumer drain, replay identities, status channels and quarantine records wherever applicable. They are not collapsed into one scalar.

For every feasible state and reachable cut, conditional closure requires each applicable dimension to fit its enforced capacity. Unknown/unbounded dimensions remain OPEN. In particular, opaque decoder-private workspace under Q-T16 is unknown, not zero. No symbol in this audit assigns a numeric maximum.

## 4. Operation × failure-cut reachability matrix

| Operation | FC-0 Admission | FC-1 Prepare | FC-2 Commit validation | FC-3 Partial activation | FC-4 OutcomeUnknown | FC-5 Fence/reclamation | FC-6 Shutdown seal |
|---|---:|---:|---:|---:|---:|---:|---:|
| Restore / migration — Class A | R | R | R | N/A | C | R | C |
| Save / autosave / recovery / collect — Class D | R | R | R | C | C | R | C |
| Device reconfiguration / render successor — Class C | R | R | R | R | C | R | C |
| MIDI endpoint / queue-set reconnect — Class C | R | R | R | R | C | R | C |
| Recording finalization / page publication — Class C within recording ownership | R | R | R | R | C | R | C |
| Global Freeze — Class B | R | R | R | C | C | R | C |
| Application shutdown | R | R | R | N/A | C | R | R |
| Persistent ownership transfer — durable handoff | R | R | R | C | C | C | C |

Interpretation constraints:

1. Restore is Class A: a single runtime publication boundary. Independently visible child activation is outside this contract; child preparation failures remain FC-1/FC-2. If an implementation exposes child commits, the transaction class must be reviewed rather than silently treating them as atomic.
2. Save is Class D. FC-3 is conditional because Q-T15 has not selected the container/codec/file-commit protocol. If the selected design has multiple externally visible durable participants, each needs an explicit partial-commit contract; otherwise a single replacement boundary has no separate partial-activation state.
3. Device, MIDI and recording use Class C dependency/ownership boundaries. Their partial states are reachable and must preserve committed authority and block dependent activation.
4. Global Freeze has four exact participants and one logical boundary under DEC-042. Mixed preparation is owner-gated by AC-AUD-028. The table does not choose successful-subset or all-or-nothing semantics.
5. Shutdown's partial drain is not product activation. It is represented by unresolved accepted-set obligations and FC-6, not by inventing a partial-activation policy.
6. Persistent transfer has a conditional partial-handoff state if destination-owner commit and source-ledger reconciliation are separately observable. The same ResourceID remains one physical byte charge while source/destination metadata may coexist.
7. FC-6 is conditional for every non-shutdown operation on overlap with shutdown. It is reachable for shutdown itself.

## 5. Per-operation incremental vector and release contract

### 5.1 Restore / migration

**Evidence:** DEC-025/042; Q-T15/Q-T16; state-I/O §§15–18; dependency graph §5.1. Current runtime remains authoritative until complete candidate validation and runtime publication.

| Cut | Incremental obligations not already covered by the root/live envelope |
|---|---|
| FC-0 | ΔB for distinct candidate, migration/decode staging and known workspace; ΔJ; ΔT/ΔR; ΔL; ΔRet; ΔD. Existing runtime bytes remain in the total feasible-state vector but are not charged again if already ledgered. |
| FC-1 | ΔB for materialized candidate/chunk growth; ΔJ/ΔT; exact source-reader ΔL; candidate abort/disposal ΔD and any required ΔRet. |
| FC-2 | ΔT for bounded rejection; ΔR for exact stale-revision outcome; ΔD for candidate disposal. Stale validation mutates neither runtime authority nor ledger. |
| FC-3 | N/A under the Class A single-publication contract. Any independently visible child commit is a contract/classification violation, not a new implicit recovery policy. |
| FC-4 | ΔT/ΔR only for same-identity publication reconciliation if not already reserved. Keep old and candidate generations charged until authoritative outcome is known. |
| FC-5 | ΔL/ΔRet/ΔD for old-runtime reader, audio-consumer, voice/grain and disposal obligations not already represented. Release each only on its own owner evidence. |
| FC-6 | ΔM plus only incremental close-scope ΔJ/ΔT/ΔR. The manifest references the existing restore root and child reservations. |

**Release predicate:** failed candidate bytes remain charged until candidate writers are fenced, readers/consumers are quiescent, result is reconciled and non-RT disposal completes. After successful publication, old-runtime reuse still waits for old-generation readers/consumers and disposal. No timeout or candidate-validation result releases the predecessor.

### 5.2 Save / autosave / recovery / collect

**Evidence:** DEC-025/042; Q-T15; state-I/O §§3–8 and §§15–18; dependency graph §5.2. Recording may continue after a coherent committed watermark is captured; a save of generation N cannot mark later generation N+1 clean.

| Cut | Incremental obligations not already covered by the root/live envelope |
|---|---|
| FC-0 | ΔJ for snapshot/copy/serializer/file-commit work; ΔL per independent reader/source range; ΔPin for page-backed retained ranges; ΔB for distinct serializer/staging extents; ΔT/ΔR; ΔD for candidate disposal and destination reconciliation. |
| FC-1 | Retain the exact snapshot leases, staging extents, writer/attempt and completion destination: ΔL/ΔPin/ΔB/ΔJ/ΔT. Cancellation does not release a reader before quiescence and owned staging disposal. |
| FC-2 | ΔT/ΔR for bounded rejection and ΔD for candidate cleanup. A stale snapshot or dirty generation cannot be rebound to a newer document revision. |
| FC-3 | C only if the selected Q-T15 persistence design exposes multiple independently committed durable participants. Reserve ΔX/ΔT/ΔR per declared participant before the first durable side effect. If the selected design is one replacement boundary, no separate FC-3 state is claimed. |
| FC-4 | ΔT/ΔR/ΔD for same-operation verification/reconciliation of the staged candidate and destination identity. No second save identity or second writer is created. |
| FC-5 | ΔL/ΔPin/ΔD for every independent serializer/copy reader and staged allocation; serializer completion is not another reader's quiescence. |
| FC-6 | ΔM plus incremental close-scope ΔJ/ΔT/ΔR and any still-open reader/writer obligations. Existing save reservations are referenced, not duplicated. |

**Release predicate:** each lease releases only after its exact reader is quiescent; staged bytes release only after the owning writer is closed/fenced and disposal is complete; persistence status is emitted by state I/O. File replacement durability remains Q-T15 evidence, not a memory-ledger inference.

### 5.3 Device reconfiguration / render successor

**Evidence:** Q-T01/Q-T03/Q-T17; device lifecycle §§4, 11–16; audio/resource admission §§11–13; dependency graph §5.3. Device, callback registration/anchor, render generation and source readers remain separate participants.

| Cut | Incremental obligations not already covered by the root/live envelope |
|---|---|
| FC-0 | ΔB for candidate device/render buffers and known scratch; ΔJ; ΔT/ΔR; ΔA_cb for candidate callback anchor/payload; ΔRet for displaced generations. |
| FC-1 | Candidate bytes plus ΔJ/ΔT/ΔA_cb/ΔRet for prepared participants and bounded failure/disposal outcomes. The active predecessor remains authoritative. |
| FC-2 | ΔT/ΔR for stale device/render/ledger validation; ΔD for candidate disposal. Reject before domain or ledger mutation. |
| FC-3 | ΔT/ΔR for participant receipts; ΔA_cb/ΔRet for old and successor callback/render identities; ΔX only for a declared, pre-reserved forward-recovery path. A committed device participant stays authoritative while dependent render activation is blocked. |
| FC-4 | ΔT/ΔR/ΔA_cb for same-identity reconciliation when device commit or callback state is ambiguous. Keep old/new generations charged. |
| FC-5 | ΔA_cb/ΔRet/ΔD plus independent audio-consumer and source-reader obligations. Stop/destroy return or timeout is not callback no-future-entry or in-flight-return proof. |
| FC-6 | ΔM plus unresolved callback/reader/retirement/disposal identities and only incremental close-scope work. |

**Release predicate:** old callback anchor/payload and render resources require the selected platform's no-future-entry evidence, in-flight callback return, audio-consumer drain, source-reader quiescence and non-RT disposal as applicable. Q-T17 remains open; no Core Audio stop/destroy guarantee is inferred.

### 5.4 MIDI endpoint reconnect / queue-set transition

**Evidence:** DEC-016/021/034/039; Q-T17; MIDI lifecycle §§4–7 and §§14–18; dependency graph §5.4. Endpoint identity, producer epoch, queue-set generation and consumer progress are independent.

| Cut | Incremental obligations not already covered by the root/live envelope |
|---|---|
| FC-0 | ΔB for the complete successor queue set; ΔP_prod for producer anchors/epochs; ΔQ for fixed slots, metadata and consumer backlog; ΔJ/ΔT/ΔR for preparation and outcome. |
| FC-1 | ΔP_prod/ΔQ/ΔJ/ΔT for candidate producer/queue identities; candidate remains unavailable until complete topology admission and preparation. |
| FC-2 | ΔT/ΔR/ΔQ for stale endpoint/queue-generation validation and safe candidate disposition. |
| FC-3 | ΔP_prod/ΔQ/ΔRet/ΔR for successor routing plus retained old producer/queue/consumer obligations. No old event is retagged to the new queue generation. |
| FC-4 | ΔT/ΔR/ΔP_prod for same-identity routing/endpoint reconciliation if acknowledgement is unknown. |
| FC-5 | ΔP_prod/ΔQ/ΔRet/ΔD for old producer callback closure, consumer drain/rejection and off-RT queue disposal. These predicates are independent. |
| FC-6 | ΔM plus unresolved producer/queue/consumer/retirement identities and incremental close-scope results. |

**Release predicate:** old anchor/refCon requires callback-entry closure and in-flight producer return; old queue storage additionally requires consumer disposition/drain. Disconnect/dispose, generation invalidation and queue emptiness alone do not prove both. Endpoint/producer maxima and Core MIDI callback guarantees remain open.

### 5.5 Recording finalization / page publication

**Evidence:** DEC-025/042; GS-SMG-001…021; Q-T07; recording/page lifecycle and dependency graph §5.5. Writer fence, side-effect closure, committed-frame watermark, page publication and reader lease are separate facts.

| Cut | Incremental obligations not already covered by the root/live envelope |
|---|---|
| FC-0 | ΔW_page for writable-page headroom; ΔPin for retained page identities; ΔB for distinct staging; ΔF_writer; ΔT/ΔR; ΔL; ΔRet/ΔD for publication, reader and abort/disposal paths. |
| FC-1 | ΔF_writer/ΔT/ΔL/ΔPin/ΔW_page/ΔRet for the active writer attempt, pre-reserved completion destination, readers and displaced page generations. |
| FC-2 | ΔT/ΔR for stale watermark/page-generation validation; no page descriptor or reader-visible range is published. |
| FC-3 | ΔB for distinct private/published page extents; ΔPin/ΔW_page/ΔF_writer/ΔT/ΔL/ΔRet for the state where watermark is committed but publication/reader acquisition is not yet authoritative. The range remains private/retained. |
| FC-4 | ΔT/ΔR/ΔL for same-identity publication/reader reconciliation. Do not expose an unleased range or count an uncommitted frame. |
| FC-5 | ΔF_writer/ΔL/ΔPin/ΔW_page/ΔRet/ΔD for writer side-effect closure, independent reader release, pinned-page retirement and non-RT disposal. |
| FC-6 | ΔM plus outstanding writer, watermark, lease, page, completion and retirement identities; close-scope work is already reserved. |

**Release predicate:** final writer side-effect closure precedes the committed watermark; publication receipt precedes reader visibility; each reader releases its own lease; pinned pages and writable headroom release only under the recording/page owner and collector predicates. A new recording generation needs its own admitted writable and completion capacity.

### 5.6 Global Freeze

**Evidence:** DEC-042; AC-AUD-028; GS-SMG-021; dependency graph §5.6. Four exact layer participants share one logical Global Freeze boundary.

| Cut | Incremental obligations not already covered by the root/live envelope |
|---|---|
| FC-0 | ΔB for four candidate snapshots and known copy workspace; ΔL for source ranges; ΔPin for page-backed source ranges; four participant ΔT outcomes plus one aggregate ΔT; ΔJ/ΔR/ΔRet. |
| FC-1 | Retain all exact source/candidate identities, per-participant attempts and completion destinations: ΔB/ΔL/ΔPin/ΔJ/ΔT/ΔR/ΔRet. No participant is silently omitted. |
| FC-2 | ΔT/ΔR for exact participant/domain/ledger revision validation; stale evidence rejects before the logical boundary. |
| FC-3 | C and owner-gated. Retain all four participant outcomes, sources, candidates and leases. Reserve only the recovery envelope explicitly declared by the owner-approved policy; until then do not publish a subset and do not infer all-or-nothing abort. |
| FC-4 | ΔT/ΔR for same-identity reconciliation of each unknown participant and the aggregate result; all affected leases/candidates remain charged. |
| FC-5 | ΔL/ΔPin/ΔRet/ΔD for each source lease, snapshot generation, reader/consumer and disposal obligation. |
| FC-6 | ΔM plus four participant outcomes, aggregate status and outstanding source/snapshot/retirement identities. |

**Release predicate:** the owner-approved Global Freeze policy must first define the mixed-preparation outcome. DEC-042's one logical boundary remains invariant. AC-AUD-028 is not resolved by this audit; no implementation may turn a status count into subset publication or an inferred abort policy.

### 5.7 Application shutdown

**Evidence:** GS-PRS-001…009; IF-03/05/06/07/09/11/12; shutdown dependency/manifest contracts; device lifecycle §§3, 11 and 14. Shutdown is a partial order of owner-reported obligations, not one global done flag.

| Cut | Incremental obligations not already covered by accepted roots |
|---|---|
| FC-0 | ΔM for the frozen accepted-set/manifest snapshot; incremental close-scope ΔJ/ΔT/ΔR only. Existing operation reservations are referenced, not charged again. |
| FC-1 | ΔJ/ΔT/ΔR for bounded close-scope drain/finalization tasks that were reserved before the corresponding irreversible boundary. |
| FC-2 | ΔM/ΔR for accepted-set and LedgerRevision revalidation. Withhold seal on mismatch; do not omit or rebind an entry. |
| FC-3 | N/A as an activation cut. Partial safe drains are expected lifecycle progress and remain represented as per-owner obligations; they do not authorize clean status. |
| FC-4 | ΔM/ΔR for same-manifest/same-revision reconciliation when seal or close acknowledgement is unknown. |
| FC-5 | ΔA_cb/ΔP_prod/ΔQ/ΔL/ΔPin/ΔW_page/ΔF_writer/ΔRet/ΔD for unresolved callback, producer, consumer, reader, worker, retirement and disposal identities. Retain existing charges; no cross-owner release. |
| FC-6 | ΔM plus only outstanding close-scope ΔJ/ΔT/ΔR. Clean status requires every accepted obligation to have its exact owner terminal/fence/release evidence. |

**Release predicate:** validate-and-seal binds the exact accepted set and ledger revision. Safe independent drains may continue, but unresolved callback anchors, readers, workers, persistence, recording, Freeze, retirement or disposal prevent CleanShutdownEligible. Process-exit/unload with an externally reachable unresolved anchor remains open under Q-T01/Q-T17.

### 5.8 Persistent ownership transfer

**Evidence:** Resource Coordinator §§25–26 and §39; reservation-to-ledger reconciliation and per-domain ownership-transfer contracts; dependency graph §5.8. Transfer metadata and physical bytes have different lifetimes.

| Cut | Incremental obligations not already covered by the root/live envelope |
|---|---|
| FC-0 | ΔT/ΔR/ΔD for destination ownership, TransferID replay result and persistent disposal identity. ΔB is added only if a distinct copy allocation is actually part of the declared operation; no copy is inferred. |
| FC-1 | ΔT/ΔR/ΔD for prepared destination record and same-identity transfer outcome. Existing ResourceID bytes remain charged once. |
| FC-2 | ΔT/ΔR/ΔD for stale destination/ledger rejection and exact retained ownership records. |
| FC-3 | C if destination-owner commit is independently authoritative before source-ledger reconciliation. Keep both ownership metadata records and the same single ResourceID byte charge; do not invent a rollback. |
| FC-4 | ΔT/ΔR/ΔD for same-TransferID/ResourceID reconciliation. No second transfer identity or byte charge. |
| FC-5 | C where root-local storage is retired or persistent disposal outlives the root: ΔRet/ΔD plus the exact owner/fence evidence. |
| FC-6 | C when root shutdown overlaps transfer: ΔM/ΔR/ΔD for the same transfer identity and accepted-set reference; replay compaction waits for destination ownership reconciliation. |

**Release predicate:** serialized coordinator transfer commit and destination-owner disposal authority remain distinct. Root-local replay cannot compact until exact destination ownership and charge reconcile. Persistent disposal identity survives root closure where required.

## 6. Cross-operation invariants

1. **No post-cut allocation dependency.** Every terminal, reconciliation, abort, disposal, quarantine and declared recovery destination needed after an irreversible boundary is reserved before that boundary.
2. **No duplicate physical-byte charge.** A shared ResourceID/allocation generation is counted once even when multiple operations retain it; independent lease, pinned-page, writable-page, attempt, completion, producer, callback, retirement and disposal dimensions remain separate.
3. **No root/child double reservation.** Child jobs consume the already admitted root envelope unless a separately declared extension is atomically admitted before further materialization.
4. **No cross-owner fence substitution.** WriterFenced does not prove ReaderQuiescent; producer return does not prove consumer drain; callback unregister does not prove no-future-entry; serializer completion does not release another reader's lease.
5. **No status-as-authority.** Telemetry, timeout, queue emptiness and a generic done flag cannot authorize commit, release or clean shutdown.
6. **No implicit compensation.** Compensation is a new canonical operation with its own admission and result path. If not pre-admitted before the original irreversible boundary, the affected closure remains retained/quarantined.
7. **No false finite-memory claim.** Q-T16 decoder-private workspace, unknown platform buffers and unbounded concurrency remain explicit gaps; unknown is not zero.
8. **No RT recovery work.** Audio, device and MIDI callback contexts do not allocate, free, reserve, traverse transaction graphs, wait, reconcile or compensate.
9. **No policy inference.** DEC-042 is preserved; AC-AUD-028 remains owner-gated. No device fallback, MIDI event drop/replay, process-exit timeout or multiple-open-document policy is inferred.
10. **No AU/VST3 scope expansion.** DEC-004/026 remain approved product formats; DEC-043 keeps this audit Standalone-only.

## 7. Evidence and owner-gate disposition

| Operation | Evidence already available | Evidence still missing / gate |
|---|---|---|
| Restore | Current-runtime/candidate lifecycle, child/root ownership, permit/lease and stale-revision contracts | Q-T15 container/codec/migration/durability; Q-T16 decoder workspace; Q-T07 finite memory/concurrency envelope |
| Save | Watermark, per-reader lease, serializer/copy worker and same-generation dirty-state contracts | Q-T15 file/container durability and selected commit semantics; worker/reader maxima |
| Device/render | Candidate/predecessor ownership and separate callback/consumer/reader predicates | Q-T01/Q-T03 selected target/API; Q-T17 no-future-entry/in-flight-return guarantee; callback and reconfiguration maxima |
| MIDI | Endpoint/producer-epoch/queue-generation separation and consumer-drain contract | Q-T17 selected API callback guarantee; endpoint/producer/in-flight maxima and post-seal event disposition |
| Recording | Writer closure, committed watermark, page publication and independent reader lease contracts | Q-T07 writable/pinned/lease/retirement maxima and authorized capacity evidence |
| Global Freeze | Four-layer product behavior and one logical boundary under DEC-042 | AC-AUD-028 owner decision for mixed preparation; Q-T07 snapshot/lease/workspace maxima |
| Shutdown | Accepted-set manifest, validate-and-seal and per-owner drain graph | Q-T01/Q-T03/Q-T17 process-exit/unload evidence; close-scope and unresolved-anchor maxima |
| Persistent transfer | ResourceID/TransferID and reservation-to-ledger ownership-transfer contracts | Persistent-owner maximum, durable acknowledgement/reconciliation evidence and process-exit behavior |

No new owner decision is inferred. AC-AUD-028 and multiple-open-document policy remain open. Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17 remain open as applicable.

## 8. Shared deterministic oracle

For each operation/cut fixture, capture before stimulus, at the cut and after each recovery transition:

- Operation/Transaction/Participant/Attempt/Reservation IDs and all relevant namespace generations.
- Immutable participant/dependency set, transaction class and expected domain/LedgerRevision.
- Source class/reference/revision, bound unit/lifetime and enforcement point for each finite dimension.
- Distinct ResourceID/allocation-generation extents, reserved-but-unmaterialized bytes, staging/workspace and quarantine bytes.
- Independent occupancy for jobs/attempts, terminal destinations, reconciliation/status, leases, pinned pages, writable-page headroom, writer fences, callback anchors, producer anchors/epochs, queue slots, retirement tickets, disposal identities and manifest entries.
- Exact owner commit receipts, external-effect identity and same-ID retry/reconciliation state.
- Independent WriterFenced, ProducerQuiescent, CallbackNoFutureEntry, CallbackReturned, ConsumerDrained, ReaderQuiescent and DisposalComplete evidence, where applicable.
- Final visible authority, dependent closure, user-visible status, physical-reuse decision and CleanShutdownEligible decision.

The oracle fails if any required dimension exceeds its enforced bound, any post-cut record is allocated without prior reservation, one physical extent is double charged, a non-byte obligation is collapsed into bytes, a stale receipt mutates the ledger, or a release occurs without its exact owner predicate.

## 9. Planned deterministic fixtures — not executed

Eighteen operation-indexed fixtures are registered in PHASE5_TEST_DESIGN_BACKLOG.md §29 as RES-OPFC-01…18. They add no formal acceptance IDs and do not authorize Phase 5 execution.

| Fixture | Operation / cut | Stimulus | Required oracle |
|---|---|---|---|
| RES-OPFC-01 | Restore FC-0/FC-1 | Candidate decode/migration fails after partial bounded materialization | Old runtime remains authoritative; candidate, child attempt, reader and disposal obligations remain charged until exact cleanup |
| RES-OPFC-02 | Restore FC-2/FC-4 | Stale commit revision, then lost publication acknowledgement on a separate run | Stale validation causes no mutation; ambiguous publication reconciles the same transaction/participant identity |
| RES-OPFC-03 | Save FC-0/FC-1 | Concurrent save readers and serializer staging compete with admitted headroom | Complete reader/byte/result vector admitted atomically; no partial lease set or post-cut allocation |
| RES-OPFC-04 | Save FC-3/FC-4/FC-5 | Durable replacement acknowledgement is lost; reader cancellation races copy completion | Multi-participant FC-3 is used only if the selected Q-T15 protocol requires it; same-ID reconciliation and independent reader release are proven |
| RES-OPFC-05 | Device FC-1/FC-2 | Device/render candidate prepare fails or sees stale domain revision | Predecessor remains authoritative; candidate disposal uses reserved result and retirement capacity |
| RES-OPFC-06 | Device FC-3 | Device participant commits but dependent render activation fails | Committed device remains authoritative; dependent closure is blocked; only pre-reserved forward recovery or quarantine is allowed |
| RES-OPFC-07 | Device FC-4/FC-5 | Stop/destroy returns while callback fence or in-flight return is unknown | Anchor, payload and old render resources remain charged; no timeout-based reuse |
| RES-OPFC-08 | MIDI FC-0/FC-1 | Successor endpoint exists but complete queue-set reservation/preparation fails | No successor producer/routing activation; old topology and exact queue generation remain intact |
| RES-OPFC-09 | MIDI FC-3/FC-5 | Successor routing commits while old producer callback and consumer backlog remain | New events use successor generation only; old anchor and queue remain separately retained until producer return and consumer disposition |
| RES-OPFC-10 | Recording FC-1/FC-2 | Writer termination occurs without side-effect closure or final watermark | No final watermark/publication; writer and page obligations remain charged |
| RES-OPFC-11 | Recording FC-3/FC-4/FC-5 | Watermark commits while page publication/reader acquisition is delayed or unknown | Range stays private until publication and lease are authoritative; page, lease and disposal predicates remain independent |
| RES-OPFC-12 | Global Freeze FC-3/FC-4 | One or more of four participant preparations fail or become OutcomeUnknown | Preserve all four identities and aggregate result; no subset publication or inferred all-or-nothing policy |
| RES-OPFC-13 | Shutdown FC-0/FC-2/FC-6 | Accepted set or LedgerRevision changes between manifest snapshot and seal | Seal is withheld; exact set is revalidated; no entry is omitted/rebound and no clean status is emitted |
| RES-OPFC-14 | Shutdown FC-5/FC-6 | Unresolved callback, reader, worker or disposal obligation remains | Exact owner identities remain in manifest and charged; safe independent drains continue; clean status remains false |
| RES-OPFC-15 | Persistent transfer FC-3/FC-4 | Destination owner may have committed but source-ledger acknowledgement is lost | Same TransferID/ResourceID reconciles; both metadata records may coexist; physical bytes charged once |
| RES-OPFC-16 | Persistent transfer FC-5/FC-6 | Root close overlaps persistent disposal and replay compaction | Destination disposal identity survives root close; replay does not compact before transfer reconciliation |
| RES-OPFC-17 | Cross-operation vector | Restore, recording, Freeze, Save, MIDI and device/render overlap at a feasible failure cut | Identity-union byte accounting and separate non-byte dimensions fit only if every enforced component bound is satisfied; unknown dimensions remain OPEN |
| RES-OPFC-18 | Cross-operation recovery | Required compensation/recovery/quarantine destination was not reserved before the irreversible boundary | No recovery side effect or post-cut allocation begins; affected closure remains retained/quarantined |

## 10. Traceability and closure disposition

| Requirement / decision family | Operation/cut obligation | Planned fixtures |
|---|---|---|
| DEC-025/042; GS-PRS-001…009; Q-T15/Q-T16 | Restore/Save candidate, predecessor, staging, watermark, leases and durable same-ID reconciliation | RES-OPFC-01…04 |
| GS-ARC-006/007; Q-T01/Q-T03/Q-T17 | Device/render candidate and predecessor, callback anchor/payload, consumer drain and physical reuse | RES-OPFC-05…07 |
| DEC-016/021/034/039; GS-MID-001…008; Q-T17 | MIDI endpoint, producer epoch, queue generation and consumer backlog remain separate | RES-OPFC-08/09 |
| DEC-025/042; GS-SMG-001…021; Q-T07 | Writer side-effect closure, watermark, page publication, pinned/writable pages and independent leases | RES-OPFC-10/11 |
| DEC-042; AC-AUD-028 | Four-participant Global Freeze and owner-gated mixed preparation | RES-OPFC-12 |
| GS-PRS-001…009; IF-03/11/12; Q-T01/Q-T03/Q-T17 | Accepted-set manifest, callback/reader/worker/disposal close and clean-status withholding | RES-OPFC-13/14 |
| IF-01/03/11/12; GS-NFR-005/008 | TransferID/ResourceID exact-once ownership and persistent disposal | RES-OPFC-15/16 |
| Q-T07/Q-T16; GS-NFR-001/005/008 | Feasible-state byte/non-byte vector, unknown-workspace treatment and pre-reserved recovery/quarantine | RES-OPFC-17/18 |
| DEC-004/026/043 | AU/VST3 remain approved product formats; this audit remains Standalone-only | No host-specific fixture added |

This audit closes only the operation-indexed documentary reachability and symbolic-vector crosswalk. It does not close any SG criterion, Q-T gate or owner decision. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124.

## 11. Explicit non-decisions and scope guardrails

No numeric capacity, worker/reader/producer/callback maximum, API/ABI, framework, decoder, executor, scheduler, synchronization primitive, retry timeout, compensation algorithm, recovery policy, device fallback, MIDI event drop/replay policy, process-exit policy or multiple-open-document policy is selected.

No benchmark, hardware test, process-memory measurement, Phase 5 execution, source code, DSP, Plugin Shell, UI, AU/VST3 host research/implementation, release or PR merge is authorized or performed.


## 12. Feasible-state cross-product coverage — 2026-11-30

Companion: [Feasible-State × Failure-Cut Cross-Product Coverage Audit](PHASE3_FEASIBLE_STATE_FAILURE_CUT_CROSS_PRODUCT_COVERAGE_AUDIT.md).

- The operation × cut matrix remains authoritative for each operation's transaction class and operation-local reachability.
- The companion classifies the 14 feasible system states against the same FC-0…FC-6 semantics, so an operation's incremental vector is evaluated alongside concurrent domains' already-live obligations.
- It does not widen Restore Class A, Save Class D, Class C device/MIDI/recording, Class B Global Freeze or the accepted-set shutdown contract.
- RES-FSC-01…18 add simultaneous-state oracles; RES-OPFC-01…18 remain the operation-local baseline. A cross-product fixture does not replace its per-operation owner/release predicate.
- Global Freeze mixed-result behavior remains gated by AC-AUD-028; Save FC-3 remains conditional on Q-T15; platform fences remain gated by Q-T17; opaque decoder workspace remains unknown under Q-T16.

No numeric capacity, recovery algorithm, policy, API/ABI, executor, liveness claim or implementation is selected. The new fixtures are planned only.
