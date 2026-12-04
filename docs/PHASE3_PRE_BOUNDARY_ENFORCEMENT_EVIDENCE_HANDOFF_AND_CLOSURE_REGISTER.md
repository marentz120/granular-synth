# Phase 3 — Pre-Boundary Enforcement Evidence Handoff & Closure Register

**Status:** documentary handoff; all implementation/evidence closure states remain OPEN  
**Authority:** DEC-043 Standalone-first; PRE-BND-01…14 from `PHASE3_PRE_BOUNDARY_ENFORCEMENT_CONTRACT_AUDIT.md` §4  
**Scope:** architecture, ownership, evidence and test-design only

## 1. Purpose and evidence rule

This register converts each canonical pre-boundary into an evidence handoff. It does not claim that a reservation, permit, lease, queue, fence or implementation symbol already exists in executable code.

A row is closable only when the evidence bundle identifies the exact source revision and target/configuration, immutable operation/root/generation identities, the coordinator reservation and ledger revision, the domain-local admission receipt, the first side-effect boundary, the failure destination, the semantic release receipt, and the fixture revision/result. A design document or planned fixture alone is not proof of enforcement.

**Authority split:** Resource Coordinator owns the shared ledger and atomic global reservation. The domain owner owns local admission at the actual side-effect boundary and supplies semantic completion/release evidence. Neither authority can substitute for the other.

## 2. Evidence states

| State | Meaning |
|---|---|
| DOCUMENTED | Contract and source mapping exist; no executable proof implied |
| DECISION-BLOCKED | Required owner/platform/framework decision is unresolved |
| EVIDENCE-BLOCKED | Required API, target, capacity or implementation artifact is unavailable |
| IMPLEMENTED-UNVERIFIED | A concrete implementation exists but required oracle evidence is absent |
| VERIFIED | Exact evidence bundle and required authority have been reviewed; no row is currently in this state |

A missing capacity maximum is OPEN, never zero. An unknown outcome retains its reservation/record/bytes until reconciled. A timeout, cancellation request, unregister return or empty diagnostic queue is not a release predicate unless the selected contract proves that exact fact.

## 3. Canonical handoff matrix

| Boundary | Primary domain owner | Coordinator reservation / identity handoff | Local claim and earliest side effect | Failure oracle / retained destination | Release predicate | Evidence family and current state |
|---|---|---|---|---|---|---|
| PRE-BND-01 Root/document creation | Session/document lifecycle | Root ReservationID + Generation + LedgerRevision; A_d/U_d and root-owned B_known/non-byte dimensions | Claim root slot before candidate document/session state is created or published | Reject with prior session/ledger unchanged; retain no partial root | Root close reconciled; all child obligations transferred or closed; persistent identities transferred before root-local compaction | RES-PRE-01, root/admission and shutdown fixtures; DOCUMENTED, finite A_d/U_d and multiple-document policy OPEN |
| PRE-BND-02 Decode/materialization | Sample/decoder domain | Root-covered materialization permit, one allocation/chunk identity, permit generation and revision; PM_d/I_d/W_d/G_d and B_known; B_opaque tracked separately | Claim single-use permit before allocator/materializer call or next output chunk | No allocator call on missing/stale permit; old sample remains authoritative; unknown decoder workspace blocks total-process bound | Exact allocation disposed after reader quiescence; permit/result reconciled exactly once; opaque workspace evidence separately closed | RES-PRE-02; RES-MAT-01…27; Q-T16; DOCUMENTED / EVIDENCE-BLOCKED |
| PRE-BND-03 Restore/migration | State-I/O / restore domain | Candidate root/child reservation and staging/peak-overlap bytes; permit, allocation, replay and completion identities | Validate candidate and reserve old+new+workspace before expansion, migration output or publication | Reject candidate before next allocation/publication; old runtime and source project remain valid; retain unknown result | Candidate resources disposed or atomically transferred; readers/writers drained; durable/source identity remains valid | RES-PRE-03; state-I/O and failure-cut fixtures; Q-T15/Q-T16; DOCUMENTED / EVIDENCE-BLOCKED |
| PRE-BND-04 Save/export | Serializer/state-I/O domain | Snapshot/source-reader leases, output staging and durable destination, writer/completion/replay identities | Acquire exact generation-bound reader and destination capacity before page/range exposure, read or output creation | No read/output side effect without lease/destination; ambiguous write retains destination and operation identity | Writer fenced, durable outcome reconciled, result consumed and each source lease independently released | RES-PRE-04; state-I/O, replay and durability fixtures; Q-T15; DOCUMENTED / EVIDENCE-BLOCKED |
| PRE-BND-05 Recording activation | Recording domain | Pinned pages, writable pages, finalization/writer records, completion destination and source generation | Reserve all pages and finalization capacity before writer/session activation or first capture write | No writer activation; prior valid capture remains readable; accepted but unresolved writer stays charged | Writer fenced; finalization result consumed; pages released only after all readers and disposal obligations close | RES-PRE-05; recording capacity/lifecycle fixtures; DOCUMENTED, numeric page/writer maxima OPEN |
| PRE-BND-06 Global Freeze | Freeze coordinator | Immutable four-participant set; participant records, snapshot descriptor, page/lease and structural publication/retirement capacity | Validate and reserve complete participant set before descriptor exposure or safe-point command publication | No descriptor/command publication on incomplete reservation; partial-result disposition is not inferred | Every participant's outcome reconciled; each reader/writer/consumer released independently; policy governs mixed result | RES-PRE-06; RES-CAP-10; DEC-042; AC-AUD-028; DECISION-BLOCKED |
| PRE-BND-07 Structural publication | Structural-command producer / publication owner | S_d/P_d, immutable payload bytes, generation/reader references, retirement and completion destinations | Claim command + publication + reclaim capacity before enqueue/consumer visibility/safe-point swap | Reject enqueue before visibility; no overwrite of live command/result/retirement record | Consumer disposition, reader quiescence, retirement completion and result consumption for exact generation | RES-PRE-07; RES-ADM-07/08/16/21; IF-03/05; DOCUMENTED, finite credits and runtime proof OPEN |
| PRE-BND-08 Worker/executor dispatch | Non-RT dispatcher / task-domain owner | J_d/X_d/Cw_d, replay identity, side-effect scope, writer/result/reconciliation and failure/quarantine destinations | Reserve job, attempt and terminal destination before submit/enqueue or first external side effect | Do not dispatch if any destination absent; unknown attempt remains charged/quarantined | Execution terminated; side-effect scope closed; final writer fenced; completion consumed; retries closed or transferred | RES-PRE-08; RES-WORK-01…10; worker termination proof; Q-T01/Q-T03; DOCUMENTED / DECISION- and EVIDENCE-BLOCKED |
| PRE-BND-09 Device/render activation | Device lifecycle owner and render-generation owner | Stable callback anchor, in-flight/payload-use records, render scratch/pools, readers, old/new generation overlap and retirement/completion | Reserve callback context and render generation before external registration/enable or generation activation | No registration/enable if capacity absent; old generation remains authoritative; uncertain anchor quarantined | Exact external no-future-entry fence, admitted callback drain, audio-consumer drain, reader release and non-RT disposal | RES-PRE-09; RES-QUIESCE-08/09; RES-CTX; Q-T17/Q-T01/Q-T03; DOCUMENTED / EVIDENCE-BLOCKED |
| PRE-BND-10 MIDI producer/queue activation | MIDI endpoint/queue-set owner | Producer stream, stable anchor/in-flight records, candidate queue-set slots/bytes, consumer backlog and old/new generation overlap | Reserve full queue set and callback context before endpoint connect/enable or first producer callback | Candidate remains disabled; existing producer/consumer stream remains valid | External no-future-entry and callback return; consumer drains old queue generation; result/replay records reconciled | RES-PRE-10; RES-QUIESCE-10/11; MIDI-MEM; IF-09; Q-T17; DOCUMENTED / EVIDENCE-BLOCKED |
| PRE-BND-11 Voice/grain slot admission | Render owner | Preallocated voice/grain slots, fixed scratch and generation-retention capacity; no callback-side global-ledger mutation | Claim a prepared slot before voice/grain becomes render-visible; no pool growth in callback | Reject/drop only according to approved bounded render policy; no allocation, wait or coordinator access in RT | Slot returned after final render access and generation-specific retention/reader obligations close | RES-PRE-11; RES-CAP-07; DEC-017/018/028; Q-T07; DOCUMENTED, numeric pool/CPU evidence OPEN |
| PRE-BND-12 Retirement/disposal dispatch | Domain owner + non-RT collector | R_max/RetireDoneSlots, disposal job/result, persistent identity, quarantine and exact allocation bytes | Reserve retirement and disposal completion before publishing retirement or dispatching disposal | Reject dispatch or retain obligation quarantined; never release bytes on dispatch acceptance alone | Disposal completed off RT; writer fenced; completion consumed/reconciled; exact ResourceID released once | RES-PRE-12; RES-ADM-19…25; retirement/release-predicate proofs; DOCUMENTED, finite maxima/fence OPEN |
| PRE-BND-13 Callback-context registration/payload use | Registration owner | Stable anchor, registration generation, anchor-in-flight and payload-use records, quarantine, consumers/readers and completion | Prepare and reserve anchor/payload before external registration; linearizable payload admission before dereference | Deny stale/sealed payload access; retain anchor on unknown external fence; no RT fallback allocation | Payload: seal + admitted-use drain + applicable consumer/readers + side-effect closure. Anchor: external no-future-entry + invocation drain + disposal reconciliation | RES-PRE-13; RES-CTX-01…14; RES-QUIESCE; callback reclamation protocol; Q-T17; DOCUMENTED / EVIDENCE-BLOCKED |
| PRE-BND-14 Shutdown seal/close-only dispatch | Application lifecycle owner | Close manifest, accepted-operation set/revision, close-only jobs/results, anchors/in-flight, readers, retirement, persistent disposal and quarantine | Revalidate exact accepted set and ledger revision at the serialized seal linearization point before close-only publication | Do not seal on revision mismatch or incomplete obligations; retain close manifest and unresolved destinations | All accepted operations terminal/reconciled; callbacks/readers/writers fenced and drained; persistent transfer/disposal receipts consumed | RES-PRE-14; RES-MAN/RES-CLOSE; shutdown dependency graph; DOCUMENTED, full platform quiescence and finite close envelope OPEN |

### PRE-BND-08 scope clarification — non-RT dispatch is not RT-worker authorization

PRE-BND-08 covers bounded dispatch of non-real-time work (for example, decode preparation, state-I/O, analysis, housekeeping and deferred disposal) only when the relevant operation is otherwise in approved R1 scope. It does **not** authorize or imply parallel audio-render workers. The Threading and Ownership Specification explicitly keeps optional RT workers disabled for initial R1 unless later profiling and owner approval establish a need. Therefore:

- A non-RT job/attempt/completion envelope must be reserved before submitting that job or allowing its first external side effect.
- The audio callback must not submit, wait for, join, allocate for, or reconcile such jobs through the global coordinator.
- Any future RT-worker proposal is a separate scope/architecture decision with its own host-workgroup, deadline, synchronization and liveness evidence; it cannot be inferred from PRE-BND-08 or RES-WORK fixtures.
- RES-WORK-01…10 and RES-PRE-08 remain contract/evidence coordinates, not authorization to implement a general executor or RT worker pool.

This clarification narrows the interpretation of the existing boundary; it adds no product capability, worker count, executor choice or readiness credit.

## 4. Identity and accounting invariants

1. ReservationID/Generation and LedgerRevision identify the admitted root/bundle; a local claim must refer to that exact reservation and revision.
2. ResourceID/Generation identifies physical allocation bytes. Aliases charge once; independent leases, slots, records and callbacks remain separate non-byte obligations.
3. Permit, materialization allocation, execution attempt, completion destination, reader lease, callback anchor, producer stream, queue slot, retirement identity and disposal result have independent lifetimes unless a coexistence proof demonstrates safe record transfer.
4. Root-covered child work inherits headroom; it does not create a second root reservation. Distinct child allocation/record identities still consume their own dimensions.
5. Every applicable dimension is reserved atomically before the earliest side effect. If any dimension is unavailable, stale or unknown, reject/defer the whole bundle without partial activation.
6. B_opaque is not zero and is not silently charged to the project-owned byte ledger. No complete process-memory bound is claimed while Q-T16 remains open.
7. A lease release is not physical deallocation; callback unregister is not callback quiescence; worker cancellation is not termination; result visibility is not writer fencing.
8. Callback/RT paths do not allocate, free, wait, join, drain, log unboundedly, mutate the global ledger or invoke the coordinator.

## 5. Required evidence bundle for every row

| Evidence item | Minimum content |
|---|---|
| Source provenance | Exact document/API/source revision, blob or commit SHA, date and authority class |
| Target/configuration | Framework, macOS target, device/rate/buffer/format configuration as applicable; unresolved gates remain explicit |
| Reservation receipt | Root/child identity, ReservationID, Generation, LedgerRevision, full applicable vector before/after |
| Local admission receipt | Domain claim/permit/lease/queue/attempt identity and proof it precedes the first side effect |
| Side-effect trace | Exact first externally visible action and rejected-path proof that it did not occur |
| Failure oracle | Saturation, stale revision, failure and OutcomeUnknown behavior; exact retained destination/quarantine |
| Release receipt | Domain-specific fence, reader/consumer/writer drain, result consumption and exact-once reconciliation |
| Test artifact | Fixture revision, deterministic schedule/input, expected oracle, actual result and environment |
| Review authority | Domain owner plus platform/API or owner/legal authority where required |

## 6. Closure sequence and gates

- **Can proceed documentarily:** source/identity alignment, reservation-to-local-claim contract, failure/release taxonomy, fixture-to-requirement traceability and stale-reference cleanup.
- **Blocked on Q-T01/Q-T03:** executor/framework-specific implementation and platform lifecycle choices.
- **Blocked on Q-T07:** finite enforced maxima and authorized CPU/memory/grain evidence. No benchmark is authorized here.
- **Blocked on Q-T15:** project container, codec, migration and durability decisions/evidence.
- **Blocked on Q-T16:** decoder formats and opaque workspace bound.
- **Blocked on Q-T17:** supported device/rate/buffer matrix and exact external callback/producer fence guarantees.
- **Owner-blocked:** AC-AUD-028 mixed-result Global Freeze policy and multiple-open-document policy.

No row is promoted to VERIFIED by this register. The 14/14 statement in the coverage matrix remains identifier/mapping coverage only.

## 7. Product and scope consistency

- DEC-017/018/020 fixed R1 layer/engine scope remains unchanged.
- DEC-025/042 persistence and Freeze contracts remain unchanged; AC-AUD-028 is not inferred.
- DEC-043 keeps Standalone-first execution. AU/VST3 remain approved product formats but host engineering and numeric host IDs remain deferred.
- No Framework, API, allocator, queue primitive, executor, synchronization primitive, timeout, capacity number or owner policy is selected.
- No source code, DSP, Plugin Shell, UI, AU/VST3 host implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution or merge is authorized or performed.

**Closure conclusion:** all 14 documentary boundaries now have an evidence handoff contract. None has implementation proof or a closed capacity/platform gate by virtue of this document.
