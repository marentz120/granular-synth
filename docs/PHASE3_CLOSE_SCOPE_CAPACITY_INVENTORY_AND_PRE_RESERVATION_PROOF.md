# Phase 3 Close-Scope Capacity Inventory and Pre-Reservation Proof

**Version:** 0.1 — conditional Standalone capacity proof (2026-11-29)  
**Status:** Proposed architecture contract; numeric maxima, executor/API choices and process-exit policy remain OPEN.  
**Scope:** macOS Standalone only under DEC-043. No AU/VST3 host lifecycle or callback capacity is selected here.  
**Authority:** DEC-025/028/039/040/042/043; GS-ARC-006/007; GS-MID-001…008; GS-PRS-001…009; GS-SMG-001…021; GS-NFR-001/005/008; IF-01/03/05/06/07/09/11.  
**Normative dependencies:** [Resource Coordinator Admission Transaction Audit](PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md), [Bounded Retirement and Completion Capacity Proof](PHASE3_BOUNDED_RETIREMENT_AND_COMPLETION_CAPACITY_PROOF.md), [Standalone Admission Concurrency Envelope](PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md), [Standalone Shutdown Dependency Graph](PHASE3_STANDALONE_SHUTDOWN_DEPENDENCY_GRAPH_AND_STATUS_PROPAGATION.md), and [Threading and Ownership](THREADING_AND_OWNERSHIP_SPECIFICATION.md).

## 1. Finding and proof boundary

The shutdown graph already requires a bounded close-scope lane: ordinary user-originated admission is sealed, while accepted work, recording finalization, requested persistence, source closure, reader release, retirement and disposal continue under pre-reserved ownership. The Resource Coordinator contract also prohibits a late fallback record, unbounded child creation, live-record overwrite or premature release.

The remaining gap is an explicit inventory connecting every shutdown node (SD-00…SD-16) to:
1. the capacity identity it consumes;
2. the lifecycle boundary by which that capacity must already be reserved;
3. the owner that can prove the obligation is complete;
4. the existing capacity dimension that already covers it, where applicable; and
5. the fail-closed result when the reservation is absent or exhausted.

This document supplies that inventory and a conditional proof. It does **not** assign numeric values, select a queue/allocator/executor, define user-facing quit behavior, resolve AC-AUD-028, or prove liveness. It does not authorize Phase 5 execution.

## 2. Terms and accounting rules

### 2.1 Close-scope capacity is a reservation class, not a second budget

The close-scope lane is a pre-reserved subset of the existing global Resource Coordinator pools. It is not additional spendable headroom and it is not an independent per-feature ledger.

A capacity unit may be charged to exactly one canonical identity at a time. An existing root reservation, worker completion destination, reader lease, callback anchor, retirement ticket or persistence transaction already covers its own teardown obligation; shutdown must not reserve or charge that same identity a second time. Conversely, a record cannot be treated as reusable merely because the application has entered shutdown.

### 2.2 Distinct dimensions

The inventory keeps these dimensions separate:

- **Control/status:** shutdown attempt identity and bounded owner-reported domain status cells.
- **Accepted work:** root/child, job, attempt, replay and final-writer obligations already admitted before the seal.
- **Callback/source:** registration anchors, no-future-entry evidence, in-flight callback return and consumer-generation records.
- **Reader retention:** generation-bound source/page leases and their exact release evidence.
- **Persistence/capture:** final recording watermark, Freeze participant outcomes, snapshot readers, staging and required payload bytes.
- **Retirement/disposal:** pre-publication retirement tickets, handoff/collector ownership and terminal disposal outcomes.
- **Quarantine:** retained identities for unresolved stop/fence/drain/worker/disposal obligations.
- **Physical bytes:** already-live allocations plus still-committed reservations, counted by distinct physical allocation identity.

A status transition can reuse one record in place only if the same identity remains alive across the transition and the old/new states cannot coexist. If a producer, consumer, collector or coordinator needs two records concurrently, both capacities are required. This is a no-double-count proof, not an assumed optimization.

### 2.3 Shutdown identity cardinality is not assumed

Each shutdown attempt has an immutable identity and document/runtime generation. The maximum number of simultaneously closing document/runtime generations is **OPEN** because the multiple-open-document policy remains owner-gated. The proof therefore does not assume that one application-level quit always means one document root, nor does it multiply a single-root bound by an invented constant.

## 3. Close-scope inventory mapped to SD-00…SD-16

| Shutdown node(s) | Obligation and owner | Capacity already required or reserved before boundary | Completion/release evidence |
|---|---|---|---|
| SD-00 — Intent accepted | Application lifecycle coordinator creates one immutable shutdown-attempt identity for the exact document/runtime generation | One shutdown control identity plus bounded status storage for every participating domain; reserve before sealing ordinary admission | Idempotent intent acknowledgement; duplicate quit maps to the same identity |
| SD-01 — Intent resolved | Document owner resolves Save, explicit Discard or Cancel | If Save is selected, the persistence root, staging/byte envelope, serializer job, snapshot-reader leases and terminal result destinations must be admitted before SD-02. A pending Freeze retains its existing transaction/participant records | Exact user-intent result; Save cannot be treated as committed here; Cancel before seal leaves the active generation authoritative |
| SD-02 — Ordinary admission sealed | Application coordinator and Resource Coordinator close new user-originated roots/children for the exact generation | Shutdown control/status records and all close-scope work that may be required after the seal must already be reserved. The seal does not release any existing root, permit, job, replay, reader, callback, retirement or completion capacity | Coordinator acknowledgement that ordinary admission is sealed and the accepted set is frozen |
| SD-03 — Accepted work frozen | Coordinator enumerates accepted roots, children, attempts, replay identities and final writers | Existing A_d/J_d/X_d/Cw_d/I_d and permit/allocation/completion reservations remain charged. No new arbitrary child identity is created after the seal | Each accepted operation reaches a terminal outcome, closes nested side effects, fences its final writer and has its result consumed exactly once |
| SD-04/05 — Source stop and external entry fence | Audio, MIDI, device and listener owners stop/unregister exact registration generations | Anchor/registration, in-flight, queue-generation, quarantine and terminal-evidence capacity was reserved before registration/activation. Existing anchors are not replaced by shutdown-time allocations | Exact API evidence of no-future-entry/no-later-enqueue for that registration; request/return alone is not promoted to a fence |
| SD-06 — In-flight use drained | Callback/converter owners account for every invocation already admitted | Existing anchor invocation, payload-use, active-call and completion identities remain charged; no new callback context or fallback record is allocated | Every admitted callback/active call returns; anchor and payload predicates remain separate |
| SD-07 — Consumers closed | Audio/MIDI owners drain or explicitly invalidate the exact queue/render generation | Queue slots, consumer-generation records, reader leases and any invalidation completion are already reserved with the queue/registration generation | Consumer drain or an explicitly specified generation-safe invalidation plus reader release; producer silence is insufficient |
| SD-08 — Capture finalized | Recorder/Freeze owners close writes and resolve pending capture | Recorder finalization/watermark record and writable-page capacity are reserved before recording starts. Freeze participant/result, source-reader, snapshot and retirement capacity are reserved before Freeze preparation/publication. A four-layer Freeze is one logical root with four participants, not an assumed four-worker maximum | Stable final committed-frame watermark; exact Freeze terminal result under approved policy. AC-AUD-028 remains owner-gated |
| SD-09/10 — Persistence outcome and verified commit | Persistence owner captures, serializes, verifies and commits the exact snapshot generation | Save root/job, staging bytes, required DEC-025/042 payload envelope, reader leases, replay identity and completion destinations are reserved before Save work begins and, for a shutdown-triggered Save, before SD-02 | Required chunks complete/integrity-checked; serializer/copy readers actually released; exact snapshot generation committed. Serializer completion alone is insufficient |
| SD-11 — Remaining readers closed | Each source owner releases its own generation-bound leases | L_max and the relevant page/source lease-release destinations were reserved at reader acquisition. A shutdown sweep does not create replacement lease records | Every lease is released or explicitly transferred to a bounded persistent owner; physical bytes remain charged until last owner releases |
| SD-12 — Pre-retirement worker obligations reconciled | Executor and operation owners close accepted work that can affect runtime or persisted state | Existing J_d/X_d/Cw_d, permit, replay, side-effect and child records remain reserved from dispatch. Close-only jobs, if any, require a separate pre-reserved close-scope job and completion slot | Exact accepted set terminal; nested side effects closed; final writer fenced; result consumed once. Disposal work is not folded into this node |
| SD-13 — Retirement eligible | Domain owner and collector evaluate the exact allocation-generation predicate | R_max ticket, handoff/collector destination and retirement-completion capacity were reserved before the publication that displaced the old generation. Shutdown cannot manufacture a ticket after the swap | Callback, consumer, reader, worker and side-effect obligations for that allocation identity are all closed |
| SD-14 — Disposal confirmed | Retirement collector performs non-RT disposal | Disposal job/attempt and terminal result capacity are reserved before dispatch (and retirement ownership was reserved before publication). D_d and disposal-completion dimensions remain distinct unless an in-place transfer is proven | Exact disposal result consumed once; failure/OutcomeUnknown retains bytes, ticket and quarantine identity |
| SD-15 — Root close eligible | Resource Coordinator closes root/child ownership or transfers live allocations | Root-close/status capacity and persistent-owner/disposal identity capacity are reserved before root close; I_persist_max and persistent completion bounds include outliving allocations | No unresolved child, writer, permit, replay result, reader lease, allocation, retirement credit or completion destination; every surviving allocation has explicit bounded persistent ownership |
| SD-16 — Clean shutdown eligible | Application coordinator derives aggregate status from domain owners | One bounded aggregate status cell per closing generation; no new unbounded event log is required. All underlying capacity identities remain charged until their own release predicates | Every applicable owner evidence and exact-once ledger reconciliation is complete; no pending/quarantined obligation remains |

The table is an inventory of obligations, not a claim that each row needs a new pool. “Already required” means the existing named capacity must cover the obligation; “close-only” means a distinct capacity is needed only if the operation is not already covered by an admitted root/registration/lease/publication.

## 4. Symbolic close-scope envelope

For each domain/document generation d, define the following *close-scope views* of existing pools. They are accounting subsets, not new globally spendable budgets:

- `C_status,d` — shutdown identity and bounded per-domain status cells.
- `J_close,d` — close-only job/attempt slots not already covered by accepted `J_d/X_d`.
- `C_close_done,d` — close-only terminal result destinations not already covered by `P_d`, `Cw_d`, reader-release, permit or disposal completion records.
- `L_close,d` — reader leases created by a shutdown-started operation, not already covered by `L_max`.
- `Q_close,d` — quarantine identities not already represented by a lifecycle record whose lifetime safely spans quarantine.
- `D_close,d` — close-only disposal dispatch slots not already covered by the pre-reserved `D_d`/collector envelope.
- `B_close,d` — peak shutdown-only staging bytes not already committed by a live persistence/capture root.
- `N_close_roots` — maximum simultaneously closing document/runtime generations; OPEN pending the multiple-open-document policy.

The following remain canonical and are **not renamed or replaced**: `A_d`, `U_d`, `S_max`, `P_max`, `J_d`, `X_d`, `Cw_d`, `L_max`, `R_max`, `D_d`, `I_d`, `I_persist_max`, callback-anchor/payload/queue capacities, recorder writable-page capacity and the physical byte envelope.

For capacity dimension k, let:
- `Ω` be the set of shutdown obligation identities;
- `F` be a feasible simultaneously-live subset of Ω derived from the SD dependency graph and approved overlap scenarios;
- `q(o,k)` be the maximum units of dimension k held by obligation o;
- `p(o,k)` be the units already reserved for o by its ordinary root, registration, reader, publication or an explicit close-scope reservation made before the relevant boundary.

The conditional reservation invariant is:

`For every feasible F and capacity dimension k:  Σ(o∈F) p(o,k) >= Σ(o∈F) q(o,k).`

The global pool requirement is:

`Pool_k >= max(F feasible) Σ(o∈F) q(o,k),`

after deduplicating only identical physical/record identities whose ownership is transferred in place and whose states cannot coexist.

For bytes, use the existing peak-envelope rule rather than summing logical aliases:

`PeakBytes(F) = Σ Bytes(distinct live allocation IDs in F) + Σ committed-but-unmaterialized reservation bytes in F.`

Moving growth remains old + new + workspace until old disposal. A shared immutable sample is counted once by allocation identity; independent reader leases and their release records remain separate.

### 4.1 Mandatory category inequalities

The exact domain maxima remain OPEN, but the proof requires these relationships:

1. `C_status,d >= 1 shutdown identity + bounded status cells for every participating domain instance`; multiply by `N_close_roots` only after that owner-gated maximum is established.
2. `J_close,d` and `C_close_done,d` cover every shutdown-only task/result that is not already reserved by an accepted root, recorder, Freeze or persistence transaction. Accepted pre-seal work continues to use its original `J_d/X_d/Cw_d` reservations.
3. Callback/anchor/in-flight/queue/quarantine capacity is reserved before registration, activation or queue publication; shutdown never adds a late anchor or fence record.
4. `L_close,d` is reserved before a shutdown-started save/capture begins. Existing source readers continue to consume their original `L_max` slots until actual release.
5. `R_max` and retirement handoff/completion capacity are reserved before every publication that may displace a generation. No new structural publication is admitted merely to “finish” shutdown after SD-02.
6. `D_d` and its terminal completion destination are reserved before disposal dispatch; the retirement ticket remains occupied until disposal completion is consumed.
7. `Q_close,d` covers every independently unresolved identity that cannot safely reuse an already-live lifecycle record. A quarantine transition cannot allocate its own record after a failure.
8. `B_close,d` is zero incremental demand when staging is already covered by the live root reservation; otherwise the required bytes are admitted before SD-02/operation start. No process-memory bound is claimed while Q-T16 opaque workspace remains unknown.

### 4.2 Coexistence and record-transfer rule

Do not add a second capacity charge when one stable record changes state in place (for example, Active → RetirementPending → Quarantined → Released) and no second observer needs a simultaneous record. Do count separate storage when producer, consumer, collector and coordinator records coexist, or when an old-generation completion destination must remain writable while a new-generation status cell is active.

A shared pool is valid only if its capacity covers the maximum feasible coexistence set. The existing bounded-retirement inequality for S_max + J_max + P_max + R_max + L_max remains the conservative baseline where those records can coexist; permit, replay, callback, quarantine and disposal records are added according to their own coexistence proof, not silently folded into one completion count.

## 5. Pre-reservation protocol and proof obligations

1. **At root/document admission:** reserve the shutdown identity/status capacity or prove a fixed per-root cell already exists. Record the exact owner and generation.
2. **At worker dispatch:** reserve job, attempt, replay, side-effect and final-writer completion capacity before execution. A shutdown seal freezes this accepted set; it does not recreate it.
3. **At callback/endpoint/listener registration:** reserve anchor, in-flight, queue/consumer, quarantine and terminal evidence capacity before external activation.
4. **At reader acquisition:** reserve the lease and its release/reconciliation destination before exposing the reader.
5. **At recording start:** reserve finalization/watermark metadata, page retention and writable-page headroom before the writer starts.
6. **At Freeze preparation:** reserve participant outcomes, source readers, snapshot/materialization bytes, retirement and completion capacity before preparation/publication. Do not infer the mixed-result outcome while AC-AUD-028 is open.
7. **At Save selection/start:** resolve user intent before the seal; reserve the coherent snapshot, required payload/staging bytes, serializer work, source leases and terminal result before the seal or before the Save operation's own irreversible boundary, whichever is earlier.
8. **At structural publication:** reserve each distinct displaced generation's retirement ticket, handoff/collector and terminal completion path before the safe-point swap.
9. **At disposal dispatch:** require the exact retirement predicate and reserve the disposal attempt/result before invoking the collector.
10. **At root close:** reserve persistent-owner identity and completion capacity before transferring any live allocation beyond the root.

`SealAllowed` is true only when the closing generation's manifest is complete: all pre-accepted work is represented; every post-seal teardown action that may be required has a pre-reserved path; and every resource already exposed externally has its anchor/fence/quarantine and eventual retirement path. If the manifest is incomplete, the system must not cross the ordinary-admission seal and then improvise. The safe response is to defer/reject the transition on a non-RT owner, preserve the current valid generation and report the unresolved capacity gate; exact UX remains open.

## 6. Saturation, failure and quarantine behavior

- **Before a boundary:** reject/defer root admission, worker dispatch, reader acquisition, callback registration, recording/Freeze start, Save start, publication or disposal dispatch if any required dimension is full.
- **After the boundary:** keep the exact identity and all unresolved byte/non-byte charges. Do not overwrite a live completion, reuse a retirement ticket, allocate emergency metadata, or release the old resource to free capacity.
- **During shutdown:** a full close-scope lane cannot be bypassed by ordinary admission, RT allocation, synchronous callback wait, forced worker cancellation or a timeout.
- **Quarantine:** reserve retention before the boundary that can fail. If the same lifecycle record safely spans the pending/quarantined/recovery states, transfer that record in place; otherwise a distinct quarantine record must already be reserved.
- **Partial progress:** independently completed domains may reconcile once; one quarantined domain prevents aggregate `CleanShutdownEligible` but does not roll back unrelated safe completions.
- **Process exit:** this proof does not define what the OS/process may do with an externally reachable unresolved callback anchor. Q-T01/Q-T17 and the process-exit policy remain open; no force-free/unload guarantee is claimed.

## 7. Conditional safety proof

Assume:
1. the SD dependency graph is complete for the active Standalone scope;
2. every obligation has a finite enforced maximum `q(o,k)`;
3. each capacity unit is reserved before its boundary as specified in §5;
4. global pools satisfy the feasible-overlap inequalities in §4;
5. identity/generation fencing prevents stale or duplicate completion from releasing a newer record;
6. callbacks never allocate, wait, join, drain, access the ledger or dispose memory; and
7. unknown/failing obligations retain their original charges or a pre-reserved quarantine identity.

Then:
- every obligation that can be reached after SD-02 already has a record/byte/capacity path;
- the shutdown seal cannot erase the reservation for accepted work;
- no close-only action can require an unbounded admission bypass;
- no publication can create an untracked displaced generation;
- no reader/callback/worker/disposal failure can require an emergency record;
- capacity exhaustion occurs before the boundary that would need the exhausted resource, or leaves an already-owned identity charged and quarantined;
- exact-once result/ledger reconciliation prevents duplicate completion from releasing the same capacity twice.

Therefore the model provides **conditional bounded safety** for close-scope resource ownership. It does not prove numeric finiteness until maxima are evidenced/enforced, and it does not prove liveness, bounded shutdown time or process exit with unresolved external callbacks.

## 8. Planned validation fixtures — not executed

Add these design fixtures to the Phase 5 backlog; they are not formal acceptance IDs and are not authorized for execution by this document.

| Fixture | Scenario | Required oracle |
|---|---|---|
| RES-CLOSE-01 | Shutdown intent repeats for the same generation | One shutdown identity/status envelope; no duplicate reservation or root close |
| RES-CLOSE-02 | Accepted roots/children exist when SD-02 seals ordinary admission | Original job/replay/writer reservations remain charged; no new ordinary child is admitted |
| RES-CLOSE-03 | Save is selected immediately before the seal | Save staging, reader, worker and completion envelope is reserved before SD-02; otherwise seal is deferred |
| RES-CLOSE-04 | Audio, MIDI and property-listener stop/fence obligations overlap | Each registration's anchor/fence/in-flight/quarantine identity remains separately represented |
| RES-CLOSE-05 | Recording finalization overlaps Save and pending Freeze | Watermark, writer, snapshot readers, participant results and staging use the declared overlap envelope; AC-AUD-028 outcome is not inferred |
| RES-CLOSE-06 | Save/Freeze/export readers coexist on one immutable source generation | Physical bytes counted once; independent lease/release records all remain charged |
| RES-CLOSE-07 | A structural publication immediately precedes shutdown seal | Its retirement/handoff/completion credits were reserved before publication and remain held through disposal |
| RES-CLOSE-08 | Close-only worker lane reaches its maximum | Next operation rejects/defer before dispatch; no detached job or fallback allocation |
| RES-CLOSE-09 | Close-only completion destinations reach capacity | No live result is overwritten/dropped; new boundary is rejected/deferred before dispatch |
| RES-CLOSE-10 | A stop/fence/disposal failure requires quarantine during shutdown | Existing lifecycle record transfers safely or pre-reserved quarantine slot is used; all charges remain |
| RES-CLOSE-11 | Root closes with a live allocation that must outlive the document | Persistent owner/disposal identity and completion capacity are reserved before transfer; otherwise root close is denied |
| RES-CLOSE-12 | Maximum feasible multi-domain shutdown overlap is saturated | All capacity inequalities hold or the earliest responsible boundary fails closed; no clean-shutdown claim |

Shared oracle: immutable shutdown/root/domain/resource identity, generation, owner, reservation provenance, overlap set, unresolved obligations and byte/non-byte charges. Assert no duplicate accounting, no capacity reuse before terminal evidence, no implicit Save/Discard/Cancel change, no RT work, no timeout-based release and no `CleanShutdownEligible` while any required predicate is pending/quarantined.

## 9. Traceability and gate effect

| Requirement / decision family | Architecture responsibility | Planned evidence |
|---|---|---|
| GS-NFR-001/005/008; IF-01/03/06/11 | Pre-reserved bounded control/job/completion/quarantine capacity; exact-once close/root reconciliation | RES-CLOSE-01/02/08/09/10/12 |
| GS-ARC-006/007; GS-MID-001…008; IF-07/09 | Callback/producer/consumer anchor and queue capacity exists before activation; no shutdown-time fallback | RES-CLOSE-04/10 |
| GS-SMG-007…021; DEC-042; IF-05/06/07 | Recording watermark, Freeze participants, source leases and snapshot staging fit the declared overlap envelope | RES-CLOSE-05/06 |
| GS-PRS-001…009; DEC-025; IF-03/06/11 | Save/restore readers, worker results, persistence commit and persistent-owner transfer remain bounded and generation-safe | RES-CLOSE-03/06/11 |
| GS-ARC-006/007; GS-NFR-001/008 | Publication reserves retirement/disposal path before swap; disposal is separately completed and consumed | RES-CLOSE-07/11 |
| DEC-043 | Active execution scope remains Standalone; no AU/VST3 host close-scope behavior is selected | No host fixture added |

This document refines existing R1 architecture mappings; it adds no R1 requirement, acceptance ID or readiness-gate closure.

## 10. Open evidence and explicit non-decisions

- `N_close_roots`, per-domain `A_d/U_d/S_d/P_d/J_d`, `J_d/X_d/Cw_d`, callback/anchor/in-flight/queue maxima, `N_r/L_r`, `R_max`, `D_d`, replay windows and all close-only record maxima remain OPEN.
- Multiple-open-document policy and aggregate simultaneous shutdown generations remain owner-gated.
- Q-T01/Q-T03: framework, supported macOS target, executor and process lifecycle.
- Q-T07: measured CPU/memory/grain capacity; this document authorizes no measurement.
- Q-T15: exact container/codec/migration and durability evidence.
- Q-T16: decoder/AudioConverter workspace and active-call lifecycle.
- Q-T17: device API and exact callback no-future-entry/in-flight-return guarantees.
- AC-AUD-028: mixed-result global Freeze preparation policy.
- Post-seal Cancel/abort UX and process-exit behavior with unresolved external callback anchors.

No numeric capacity, memory budget, API, allocator, queue, executor, synchronization primitive, timeout, retry policy, product behavior or process-exit policy is selected. DEC-025/028/039/040/042/043 are unchanged. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124 until independently re-audited.

No source code, DSP, Plugin Shell, UI, AU/VST3 host work, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or PR merge is authorized or performed.
