# Phase 3 — Failure-Cut Evidence Provenance and Recovery-Capacity Matrix

**Version:** 0.1 — Standalone failure-cut evidence/recovery-capacity crosswalk (2026-11-30)  
**Status:** Proposed documentary proof and planned deterministic fixtures only. No implementation, finite numeric maximum, recovery algorithm, executor, platform guarantee, benchmark or readiness-gate closure is approved.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 host-specific transaction and callback work remains deferred.  
**Authority:** DEC-025/028/039/040/042/043; AC-AUD-028; Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17; IF-01/03/05/06/07/09/11/12; GS-ARC-006/007; GS-MID-001…008; GS-PRS-001…009; GS-SMG-001…021; GS-NFR-001/005/008.  
**Normative companions:** [Cross-Domain Transaction Dependency Graph and Failure-Cut Analysis](PHASE3_CROSS_DOMAIN_TRANSACTION_DEPENDENCY_GRAPH_AND_FAILURE_CUT_ANALYSIS.md), [Capacity Evidence and Enforcement Matrix](PHASE3_CAPACITY_EVIDENCE_AND_ENFORCEMENT_MATRIX.md), [Resource Coordinator Admission Transaction Audit](PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md), [Reservation-to-Ledger Reconciliation and Ownership Transfer Proof](PHASE3_RESERVATION_TO_LEDGER_RECONCILIATION_AND_OWNERSHIP_TRANSFER_PROOF.md), [Shutdown Reservation Manifest and Pre-Seal Gate Contract](PHASE3_SHUTDOWN_RESERVATION_MANIFEST_AND_PRE_SEAL_GATE_CONTRACT.md).

## 1. Purpose and proof boundary

The failure-cut analysis defines FC-0…FC-6 and operation-specific dependency graphs. The capacity matrix defines evidence classes, enforcement points and fail-closed behavior. The Resource Coordinator and reservation-to-ledger proofs define identities and accounting continuity. This matrix binds each cut to its source, reservation, ledger/domain revision, retained byte/non-byte identities, pre-reserved result/recovery destination and exact release predicate.

This is a documentary crosswalk. It does not create a new recovery pool, infer a numeric maximum, select compensation policy, prove executor liveness or claim a total process-memory bound. Planned oracles are not implementation or verification evidence.

## 2. Immutable evidence-provenance record

| Field | Required content | Purpose |
|---|---|---|
| Transaction identity | RootID/RootGeneration, OperationID/OperationGeneration, TransactionID where applicable | Prevent retry/stale-result rebinding |
| Participant envelope | Immutable ParticipantID set, dependency edges, transaction class and declared post-cut disposition | Prevent post-admission graph/policy mutation |
| Domain authority | Owning domain, namespace generation and expected domain revision | Keep semantic commit with its owner |
| Capacity source | P/A/C/M/O class, source path/section and immutable source revision/commit | Distinguish product facts, platform guarantees, enforced configuration, authorized measurement and owner policy |
| Bound semantics | Unit, scope, lifetime, overlap assumptions and finite/enforced or OPEN state | Prevent product cardinality being mistaken for concurrency |
| Reservation provenance | ReservationID/Generation and covered resource/operation identities | Show which admitted envelope pays |
| Ledger validation | Expected LedgerRevision and per-domain revision | Reject stale transitions before mutation |
| Enforcement | Local enforcement owner and exact pre-boundary point | Prove the bound precedes the side effect |
| Result/recovery destination | CompletionDestinationID/Generation plus reconciliation, abort/disposal, quarantine or declared recovery identity | Ensure bounded outcome storage exists before async work |
| Release proof | Applicable WriterFenced, ProducerQuiescent, CallbackQuiescent, ReaderQuiescent, ConsumerDrained, ResultConsumed/Reconciled and DisposalComplete predicates | Prevent timeout or one owner's fence releasing another obligation |

A source revision is immutable evidence, not a moving branch label. A later source edit creates a new evidence revision. Missing, stale, unknown or unenforced provenance keeps the affected operation unadmitted.

## 3. Capacity model: derived view, not a second pool

Use existing canonical dimensions: A_d/U_d; S_d/P_d/J_d; R_max/S_max/P_max/J_max/L_max; PM_d/I_d/W_d/G_d/Cmat_d/Cext_d/Ccancel_d/D_d; A_live_max/I_persist_max/D_persist_max/RootMax/ReplayMax/CompletionMax; N_r/L_r; pinned and writable page slots; producer/callback/queue/render generations; and logical Cap_term,d/Cap_recon,d/Cap_status,d/Cap_life,d views. Cap_* views map to underlying bounded records and are not automatically additive pools.

For feasible state s and reachable failure cut f:

V_cut(s,f) = identity_union(V_live(s), V_incremental_postcut(s,f))

The union is identity-aware, not blind arithmetic addition. Physical byte occupancy is:

B_cut(s,f) = sum(distinct ResourceID/allocation-generation extents)
             + reserved-but-unmaterialized extents
             + known staging/workspace

For each non-byte class k: N_k(s,f) <= C_k.

Conditional closure requires V_cut(s,f) <= C_enforced component by component for every feasible state and reachable cut. Incremental post-cut obligations include only resources not already covered by live reservations/records. A ResourceID is charged once for bytes; independent leases, attempts, completion destinations, replay identities, callback anchors, retirement tickets and disposal results remain distinct unless a documented coexistence/transfer proof permits sharing.

Unknown or unbounded dimensions keep the dependent finite-capacity claim OPEN. Opaque decoder/library-private workspace under Q-T16 is unknown, not zero.

## 4. FC-0…FC-6 evidence and recovery-capacity matrix

| Cut | Required provenance/revision check | Minimum retained/recovery obligations | Fail-closed disposition and release condition |
|---|---|---|---|
| **FC-0 Admission** | Immutable envelope; source class/revision for every bound; ReservationID/Generation; expected LedgerRevision; local enforcement point | Atomic root/child reservation; candidate/predecessor/staging bytes and non-byte dimensions; bounded admission result; terminal/reconciliation and failure-retention destinations required after first side effect | Missing, stale, unknown or full dimension rejects the whole bundle before dispatch/materialization/registration/publication. No partial ledger charge. |
| **FC-1 Prepare** | OperationID/AttemptID, worker/writer identity, candidate ResourceID/generation, permit/lease identities and original reservation | Candidate + predecessor coexistence; staging/workspace; worker attempt; terminal destination; leases; abort/disposal attempt and completion destination; quarantine identity if cleanup may remain unresolved | Predecessor stays authoritative. Candidate remains charged until writer fenced, result consumed/reconciled, readers/consumers quiescent and disposal complete. |
| **FC-2 Commit validation** | Expected/current LedgerRevision, domain revision, participant namespace generation and exact receipt | FC-1 candidate/old-generation occupancy plus bounded rejection/result and candidate-disposal path | Reject stale validation before ledger/domain mutation. Preserve predecessor; candidate remains charged until exact disposal. |
| **FC-3 Partial activation** | Immutable Class C participant/dependency set; committed/uncommitted receipts; participant revisions | Committed resources; uncommitted candidates; dependent-closure state; terminal/reconciliation records; declared forward-recovery job/results or separately admitted compensation; quarantine capacity | Committed participants remain authoritative. Block descendants. Forward recovery uses only its pre-reserved envelope; compensation is a new admitted operation. Otherwise retain/quarantine affected closure. |
| **FC-4 OutcomeUnknown** | Same TransactionID/ParticipantID/OperationID/ReservationID, external-effect identity, generation/revision and authoritative reconciliation source | Conservative source + candidate/destination coexistence; same completion/replay identity; reconciliation destination; uncertain writer/reader/callback/consumer obligations | Do not release, retry as new operation or double-charge. Reconcile same identity. Timeout does not resolve uncertainty. |
| **FC-5 Fence/reclamation** | Owner-specific fence evidence; resource/lease/anchor/queue generation; completion/disposal receipt; no-future-entry and in-flight-return evidence for external callbacks | Old allocation bytes; reader/producer/callback/consumer obligations; retirement ticket; disposal attempt/result; persistent disposal identity if root may close first | Missing fence retains or quarantines the identity and charge. Writer fence cannot release a reader; unregister cannot prove no future entry; timeout cannot prove quiescence. Reuse follows exact disposal proof. |
| **FC-6 Shutdown seal** | Frozen accepted-set identity, manifest revision, exact LedgerRevision, root/transaction/participant generations and domain-owner terminal receipts | Existing root/child/attempt/replay/reader/callback/retirement/disposal/quarantine obligations; only incremental close-scope control/job/result storage | Validate-and-seal fails if accepted set or ledger revision changed or accepted work is unresolved. Manifest references canonical reservations; it does not duplicate them. |

### 4.1 Cut-specific interpretation

- FC-0 reserves the complete feasible vector atomically; AdmissionRejected uses an already bounded status path.
- FC-1 reserves attempt, completion destination and abort/disposal path before dispatch/claim; no result record is allocated after failure.
- FC-2 stale validation is a no-mutation outcome, not a release signal.
- FC-3 preserves committed authority and blocks only dependent descendants. Compensation is separately admitted.
- FC-4 retry observes/reconciles the same identity; it creates no new root, attempt, reservation or byte charge.
- FC-5 byte and non-byte reclamation are separate; lease release does not free allocation bytes.
- FC-6 close-scope capacity is an incremental subset; manifest inclusion does not duplicate a live identity.

## 5. Operation-level recovery-capacity crosswalk

| Operation | Required pre-cut capacity/evidence | Post-cut retained obligations | Release authority |
|---|---|---|---|
| Restore/migration | Root envelope; current + candidate + migration/staging bytes; child jobs/attempts; permits, allocation and completion records; source/runtime revisions | Candidate, old runtime, readers, migration results and disposal/quarantine records | Document/runtime owner; coordinator for ledger; reader/disposal owners |
| Save/autosave/recovery/collect | Snapshot leases; serializer/staging bytes; writer/result destinations; durable replacement identity and same-ID reconciliation | Snapshot readers, staged bytes, destination identity, dirty-generation and unresolved writer/result records | State-I/O owner; lease owners; coordinator |
| Device/render | Candidate device/render bytes and scratch; callback anchors/readers; retirement/completion capacity; platform evidence | Old/new generations, in-flight callbacks, consumers, anchors/payloads and disposal | Device/runtime owners plus platform no-future-entry/in-flight-return evidence |
| MIDI reconnect | Successor queue-set bytes/slots; producer/anchor records; completion and consumer-drain capacity | Old/candidate/retiring queue sets, old producers and consumer backlog under separate generations | MIDI owner plus producer-quiescence and consumer-drain owners |
| Recording/Freeze | Writer/attempt/completion; watermark; pages/writable headroom; reader leases; snapshots and abort/disposal | Uncommitted writer destination, pinned pages, leases, snapshots and quarantine | Recording/page owner, writer fence, lease owners and non-RT disposal |
| Global Freeze | One root for four participants; candidate bytes, leases, writable headroom, four terminal outcomes and aggregate result | All exact participant/source/candidate identities across mixed or unknown preparation | Freeze owner contract; AC-AUD-028 remains owner-gated |
| Shutdown | Accepted-set snapshot; manifest/control capacity; incremental close-scope jobs/results; existing lifecycle reservations | Every unresolved root/participant/reader/callback/worker/retirement/disposal/quarantine identity | Application lifecycle and each domain owner |
| Persistent transfer | Destination record; TransferID/replay result; persistent disposal/completion identity; exact ResourceID/ReservationID/LedgerRevision | Same physical bytes charged once; source/destination metadata coexist where required; destination disposal after root close | Serialized coordinator transfer commit; persistent owner for disposal |

## 6. Provenance and ledger protocol

1. Capture P/A/C/M/O, exact source revision, unit/lifetime, domain owner and enforcement location before admission.
2. Freeze transaction class, participant/dependency set, generations, expected domain revisions, recovery disposition and reservation identities.
3. Admit the complete feasible vector atomically against current LedgerRevision; child work inherits covered root capacity.
4. Validate expected ledger/domain/namespace revision at each owner commit. Mismatch rejects without mutation.
5. Write terminal, reconciliation, abort/disposal and quarantine outcomes only to destinations reserved before their async boundary.
6. Reconcile exact identities. Identical duplicates are idempotent; conflicting payloads and stale generations/revisions reject before ledger mutation.
7. Release by owner-specific predicate, not status or elapsed time.
8. Project canonical reservations/receipts into shutdown; manifest has its own revision but is not another ledger.

## 7. Shared deterministic test oracle

Capture before stimulus and after each transition: immutable transaction/participant/operation/attempt/namespace identities; evidence class/source revision/unit/lifetime; ReservationID/Generation and expected/current LedgerRevision/domain revision; bytes by distinct ResourceID; non-byte occupancy by exact identity; terminal/reconciliation/disposal/quarantine destination; commit receipts and dependent closure; OutcomeUnknown and same-ID retry state; independent writer/producer/callback/reader/consumer/disposal predicates; manifest revision and clean-status decision; final physical-reuse decision.

An oracle that reports only aggregate memory availability, one generic done flag, queue emptiness, timeout or an unqualified status string is insufficient.

## 8. Explicit evidence gaps and owner gates

| Gap | Required closure evidence |
|---|---|
| Q-T01/Q-T03 | Owner decision plus selected framework/licensing/macOS target and target-specific API/lifecycle evidence |
| Q-T07 | Separately authorized reproducible CPU/voice/grain/worker/byte/metadata evidence and enforced configuration; no benchmark is authorized here |
| Q-T15 | Approved container/codec/migration/durability contract and failure evidence |
| Q-T16 | Selected decoder/API evidence or bounded decoder-private workspace contract |
| Q-T17 | Selected API guarantee and target-specific no-future-entry/in-flight-return fence evidence |
| AC-AUD-028 | Explicit owner decision for mixed Global Freeze preparation |
| Multiple-open-document policy | Explicit owner decision; no concurrent-root count inferred |

DEC-004/026 continue to approve AU/VST3 product formats. DEC-043 keeps active engineering Standalone-only; this matrix adds no host-specific AU/VST3 implementation or research.

## 9. Planned deterministic fixtures — not executed

Sixteen fixtures are registered in PHASE5_TEST_DESIGN_BACKLOG.md §28 as RES-FCE-01…16. They add no formal acceptance IDs.

No fixture has been executed. No benchmark, hardware test, numeric threshold, process-memory measurement or readiness-gate closure is claimed.

## 10. Disposition

This matrix closes a documentation crosswalk only: each failure cut has evidence provenance, canonical reservation/ledger binding, retained-obligation view, pre-reserved recovery/failure path and exact release oracle. Numeric, platform, owner, implementation and verification gates remain open.

No DSP, Plugin Shell, UI, AU/VST3 host implementation, benchmark, hardware test, Phase 5 execution, release or merge is authorized.

## 11. Per-operation failure-cut reachability and incremental recovery-vector closure

Normative companion: [Per-Operation Failure-Cut Reachability and Incremental Recovery-Vector Audit](PHASE3_PER_OPERATION_FAILURE_CUT_REACHABILITY_AND_INCREMENTAL_RECOVERY_VECTOR_AUDIT.md).

- The operation-level matrix classifies Restore, Save, device/render, MIDI, recording, Global Freeze, shutdown and persistent transfer across FC-0…FC-6.
- Each operation/cut entry names only incremental identities not already covered by live/root reservations. The vector uses identity-union for bytes and separate non-byte capacity dimensions.
- Class A Restore does not acquire an implicit partial-activation state; Class D Save FC-3 remains conditional on the still-unselected Q-T15 persistence protocol; Class C device/MIDI/recording partial states preserve committed authority; Global Freeze FC-3 remains owner-gated; shutdown partial drain is not activation.
- Persistent transfer keeps one physical ResourceID charge while source/destination metadata may coexist. Root-local replay cannot compact before destination ownership reconciliation.
- RES-OPFC-01…18 add operation-indexed oracles but no formal acceptance IDs. They are planned only.

The operation audit closes a documentary reachability/vector crosswalk only. It does not close numeric capacity, platform, owner, implementation, liveness or verification evidence.


## 12. Feasible-state × failure-cut provenance and coverage — 2026-11-30

Companion: [Feasible-State × Failure-Cut Cross-Product Coverage Audit](PHASE3_FEASIBLE_STATE_FAILURE_CUT_CROSS_PRODUCT_COVERAGE_AUDIT.md).

- The 14 FS-00…FS-13 states are cross-classified against FC-0…FC-6. Each cell retains the same immutable transaction/participant identity, source revision, expected/current domain and ledger revision, reservation provenance and release predicate required by this matrix.
- Cross-domain state occupancy is the identity union of existing live and incremental obligations; the audit creates no second recovery or quarantine pool.
- Callback anchors/in-flight callbacks, MIDI producer anchors/consumer backlog, reader leases/pinned pages/writable pages, worker attempts, terminal/reconciliation records and disposal identities remain separate dimensions.
- RES-FSC-01…18 add simultaneous-state oracles to RES-FCE and RES-OPFC. They do not add formal acceptance IDs or executed results.
- AC-AUD-028, Q-T07/Q-T15/Q-T16/Q-T17 and multiple-open-document policy remain open. No numeric capacity or platform guarantee is inferred.

This is a documentary cross-product only; no recovery policy, benchmark, Phase 5 execution or gate closure is claimed.
