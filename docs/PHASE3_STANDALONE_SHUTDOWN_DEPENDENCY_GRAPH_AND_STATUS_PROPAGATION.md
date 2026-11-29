# Phase 3 Standalone Shutdown Dependency Graph and Status Propagation

**Version:** 0.1 — cross-domain shutdown dependency contract (2026-11-29)  
**Status:** Proposed architecture and evidence model only. No process-exit policy, executor, platform API, timeout, UI behavior or numeric capacity is approved.  
**Execution scope:** macOS Standalone only under DEC-043. AU/VST3 host shutdown behavior remains deferred.  
**Authority:** DEC-015/016/020/025/039/040/042/043; IF-03/05/06/07/09/11; GS-ARC-006/007; GS-MID-001…008; GS-PRS-001…009; GS-SMG-001…021; GS-NFR-001/005/008.  
**Related contracts:** Standalone Device and App Lifecycle; Callback Failure/Timeout/Quarantine; Resource Coordinator; Threading and Ownership; State I/O Scheduling; Standalone MIDI Lifecycle; Worker Boundary Inventory; Callback Context Reclamation.

## 1. Purpose and conclusion

The existing documents define local close, worker-drain, callback-fence, persistence, reader-release and retirement rules. This document supplies the missing **aggregate dependency graph**: which independently owned facts must be established before the application may report a clean shutdown disposition.

Shutdown is not one boolean, one timeout or one global "stop" call. It is a directed acyclic set of obligations whose owners report evidence independently. A domain may finish while another is pending or quarantined; the application coordinator aggregates those facts but does not manufacture them.

The graph preserves these invariants:

- No new user-originated document/runtime work is admitted after the ordinary-admission seal.
- Already accepted work is completed or cooperatively cancelled, including nested work, side effects, final writers and completion reconciliation.
- Shutdown-only persistence and retirement work may proceed only through bounded, already-reserved close-scope capacity; sealing ordinary admission must not require unbounded fallback allocation.
- External callback entry, in-flight callback return, audio/MIDI consumer drain, source-reader release, worker termination and disposal are separate evidence.
- DEC-025/042 payloads are not silently discarded; a save is successful only after the complete required snapshot is committed and verified.
- Timeout, cancellation, UI disappearance, process-exit request or executor-idle observation is not proof of quiescence or disposal.
- An unresolved externally reachable anchor/context remains retained and charged. The process-exit/unload policy for that condition remains open.

This is a proposal for ordering and evidence. It does not select a framework, executor, synchronization primitive, platform API, file format, retry policy, UI message or process-exit behavior.

## 2. Shutdown identity and evidence ownership

Every shutdown attempt should carry an immutable identity sufficient to reject stale completions:

- Shutdown attempt ID and application generation.
- Document generation and persistence snapshot/commit generation, when a document is open.
- Runtime/render generation.
- Audio-device/IOProc and property-listener registration generations.
- MIDI endpoint, producer-stream and queue-set generations.
- Root transaction, child operation, worker attempt and completion-destination identities.
- Allocation, reader-lease, retirement and disposal identities.

The exact record layout is not selected. Reusing a generation or completion slot while an old callback/worker can still report is prohibited.

| Owner | Owns the evidence | Must not claim |
|---|---|---|
| Application lifecycle coordinator | Shutdown identity, user intent, admission seal, aggregate status and dependency evaluation | Callback return, worker termination, file commit or memory disposal |
| Document/persistence owner | Save/discard decision, snapshot generation, required-payload completeness, file verification/commit and dirty state | Runtime publication or reader release owned elsewhere |
| Audio engine/recorder/Freeze owner | Final recording watermark, render-consumer state, Freeze transaction outcome and engine-generation references | External IOProc no-future-entry or device API guarantees |
| Device/Core Audio owner | Stop request, exact registration fence and callback-entry/return evidence | Reader or serializer completion |
| MIDI owner | Endpoint/producer fence, callback return, queue-generation disposition and consumer evidence | Audio consumer drain merely from disconnect |
| Worker/executor owner | Accepted task set, child/side-effect closure, writer fence, terminal outcome and result handoff | Callback/reader quiescence |
| Reader owners | Exact source-generation leases and final reader release | Worker termination based only on task completion |
| Resource Coordinator | Reservations, permits, capacity, exact-once ledger reconciliation and root-close eligibility | Domain-specific stop/fence/reader/disposal facts |
| Retirement collector | Non-RT disposal completion for exact allocation identities | External no-future-entry or a clean application shutdown by itself |

## 3. Admission seal and bounded close-scope work

### 3.1 Ordinary admission

The application coordinator first resolves the existing Save / Discard / Cancel intent for document close/quit. Once shutdown proceeds, it seals ordinary user-originated root admission and ordinary child dispatch for the closing document/runtime generation.

The seal freezes the accepted ordinary-operation set. It does not erase accepted work or release its reservations. Each accepted operation must reach a definitive terminal outcome, have its child/deferred work closed, fence any final writer, and have its result consumed/reconciled exactly once.

### 3.2 Teardown is not an unbounded exception

Shutdown still needs to perform bounded internal work: recording finalization, a requested final save, executor drain, callback unregistration, reader release, retirement and disposal. These operations must not be blocked merely because ordinary user admission is sealed.

The proposed contract is a **close-scope lane** whose control, completion, persistence, retirement and quarantine capacity is reserved before the corresponding runtime/resource boundary is activated, or is already covered by a live root reservation. It is not a general-purpose bypass:

- Only operations named by the shutdown dependency graph may use it.
- Every close-scope operation has a bounded identity, owner, payload/byte envelope and completion destination.
- No new user-originated work or arbitrary child work is admitted through it.
- If required close-scope capacity is unavailable, the transition is rejected/deferred before crossing the relevant boundary; no RT allocation, blocking wait or overwrite of a live record is permitted.
- The exact numeric capacity and implementation mechanism remain OPEN.

This distinction avoids a deadlock in which the system seals every kind of admission and then cannot reserve the records needed to prove safe retirement.

### 3.3 Cancel after the seal

A Cancel decision before the irreversible admission seal leaves the application/document active. If cancellation is requested after the seal, the system must not simply reopen the old generation or revive stale tasks. It requires a separately specified abort/recovery transition with a fresh generation and full reconciliation. The precise UI/cancel window remains an owner/UX decision.

## 4. Aggregate dependency graph

The following graph is intentionally a partial order. Independent branches may progress concurrently, but the final eligibility node requires every applicable predecessor.

```text
Shutdown intent
  -> Save / Discard / Cancel resolved
  -> Ordinary admission sealed; accepted set frozen
       |-> Pre-existing roots/children reconciled
       |     -> side effects closed
       |     -> final writers fenced
       |     -> terminal outcomes consumed
       |
       |-> Audio/MIDI/device sources asked to stop or unregister
       |     -> exact external no-future-entry evidence
       |     -> all already-entered callbacks/active calls returned
       |     -> render and queue consumers drained or explicitly closed
       |
       |-> Recording writer reaches final committed-frame watermark
       |-> Pending Freeze reaches a valid owner-approved terminal state
                    |
                    v
       Final persistence decision and coherent snapshot
          |-> Save: serialize/copy -> release snapshot readers
          |        -> verify required payloads -> commit exact generation
          |-> Discard: record explicit user-authorized discard outcome
          |-> Cancel: abort/recovery path; not clean shutdown
                    |
                    v
       All remaining source readers and pre-retirement worker obligations reconciled
                    |
                    v
       Runtime/resource retirement eligible
                    -> non-RT disposal confirmed
                    -> Resource Coordinator exact-once reconciliation
                    -> root/child closure or explicit persistent-owner transfer
                    |
                    v
       CleanShutdownEligible (only if every required predicate is true)
```

### 4.1 Dependency nodes and exit evidence

| Node | Required evidence | Primary owner |
|---|---|---|
| SD-00 — Intent accepted | Immutable shutdown attempt ID; document state and user intent identified | Application coordinator |
| SD-01 — Intent resolved | Save, explicit Discard or Cancel outcome; no implicit discard | Document/application owner |
| SD-02 — Ordinary admission sealed | No new user-originated root/child work for the closing generation; close-scope lane remains bounded | Application coordinator + Resource Coordinator |
| SD-03 — Accepted work frozen | Exact pre-seal root/child/worker set enumerated; late dispatch rejected or attached only to an already reserved child identity | Resource Coordinator + operation owners |
| SD-04 — Source stop requested | Stop/unregister/disconnect requested for each exact audio, MIDI, listener and other external registration generation | Device/MIDI/domain owners |
| SD-05 — External entry fenced | Selected API evidence proves no future entry/enqueue for each exact registration; request/status alone is insufficient | Device/MIDI/domain owners |
| SD-06 — In-flight use drained | Every callback/active conversion call that could touch the generation has returned; anchor and payload predicates remain distinct | Callback/domain owners |
| SD-07 — Consumers closed | Audio render consumer is quiescent; MIDI/other queues are consumed or explicitly invalidated under a closed generation; no queue is freed on producer silence alone | Audio/MIDI owners |
| SD-08 — Capture finalized | Recorder writer is closed at a final committed-frame watermark; pending Freeze work has a valid terminal result under the approved policy | Recorder/Freeze owners |
| SD-09 — Persistence outcome | Save branch has a coherent immutable snapshot; Discard branch has explicit authorization; Cancel enters abort/recovery | Document/persistence owner |
| SD-10 — Save commit verified | For Save: serializer/copy work is terminal, snapshot readers are released, required chunks are complete and integrity-checked, and the exact snapshot generation is committed | Persistence owner |
| SD-11 — Remaining readers closed | Sample, recording-page, Freeze, export, decoder, state-I/O and other source-generation leases are released or transferred to an explicit persistent owner | Each reader owner |
| SD-12 — Pre-retirement worker obligations reconciled | Exact pre-existing and persistence/capture task sets that can affect runtime or saved state are terminal; nested side effects closed; final writers fenced; results consumed once. Disposal tasks are tracked separately at SD-14. | Executor + operation owners + coordinator |
| SD-13 — Retirement eligible | All applicable callback, consumer, reader, worker and side-effect obligations for the exact allocation generation are closed | Domain owner + retirement collector |
| SD-14 — Disposal confirmed | Exact non-RT disposal tasks completed; each disposal completion was consumed once; allocation and retirement identities remain charged until this evidence | Retirement collector + coordinator |
| SD-15 — Root close eligible | No child/completion/permit obligation remains; every live allocation was disposed or transferred with an explicit persistent owner and capacity | Resource Coordinator |
| SD-16 — Clean shutdown eligible | Persistence disposition is valid and every applicable source, worker, consumer, reader, retirement, disposal and ledger predicate is proven | Application coordinator derives; it does not author evidence |

### 4.2 Important non-edges

The graph deliberately does **not** infer these implications:

- Stop requested (
otRightarrow) external no-future-entry.
- Unregister/disconnect/destroy returned (
otRightarrow) all in-flight callbacks returned.
- Worker terminal result published/consumed (
otRightarrow) completion writer fenced.
- Worker termination (
otRightarrow) source-reader quiescence.
- MIDI producer quiescence (
otRightarrow) audio-consumer drain.
- Audio consumer drain (
otRightarrow) source-reader release.
- Serializer completion (
otRightarrow) every independent reader released.
- Zero observed before the correct seal/fence (
otRightarrow) stable zero.
- Disposal requested (
otRightarrow) disposal confirmed.
- Root close (
otRightarrow) persistent allocations may be forgotten; ownership must transfer explicitly.
- Timeout, process termination request or UI disappearance (
otRightarrow) clean shutdown.

## 5. Domain-specific dependency obligations

| Domain | Stop/close obligation | Additional barrier before reclamation |
|---|---|---|
| Core Audio IOProc | Stop request and exact IOProc registration lifecycle | External no-future-entry, all in-flight IOProc returns, audio-consumer quiescence, applicable sample/recording readers |
| Core Audio property listeners | Remove the exact listener registration | No-later-enqueue proof for that registration, exact queue-generation drain and anchor invocation drain |
| Core MIDI receive | Disconnect/dispose the exact endpoint/port generation | Producer callback quiescence and in-flight return, followed by audio-consumer drain or explicit old-generation invalidation and reader release |
| AudioConverter/decoder | Stop new decode work and close the exact conversion attempt | Active conversion/fill-call closure, input callback return, supplied-buffer/source-reader release and non-RT disposal |
| Recording | Stop new writes at a defined audio boundary | Final committed-frame watermark, page/reader lease closure and persistence disposition |
| Freeze | Resolve the exact per-layer/global transaction | Immutable Source Snapshot identity/range and all source/copy readers closed; AC-AUD-028 remains owner-gated for mixed global preparation results |
| Project persistence | Resolve Save/Discard/Cancel and capture a coherent snapshot | Required DEC-025/042 payload completeness, serializer/copy reader release, exact file verification/commit and dirty-generation reconciliation |
| Worker/executor | Freeze accepted task set; cooperatively cancel or complete each operation | Nested work and side effects closed, final writer fenced, terminal result consumed; no detached writer |
| Resource Coordinator | Seal ordinary admission and retain all accepted reservations | Exact-once release/transfer of every permit, allocation, lease, completion and retirement record |
| Retirement/disposal | Accept only exact eligible allocation identities | Confirmed off-RT disposal; failure/unknown outcome remains quarantined |

## 6. Persistence and user-intent branch

The graph preserves the existing document close semantics and does not invent a new data-loss policy.

### Save

- Capture only a coherent document/runtime generation with a final committed recording watermark.
- Preserve the required unsaved-recording and Freeze payloads under DEC-025/042 and the active Standalone project-persistence contract.
- Keep serializer/copy readers leased until their actual last access; worker completion alone does not release them.
- Mark a generation clean only after the complete required payload set is verified and the exact snapshot generation is committed.
- If a newer persistent generation exists, it remains dirty; an older successful save cannot mark it clean.
- Save failure or OutcomeUnknown cannot be reported as a successful clean shutdown. Existing recovery/keep-open behavior remains authoritative; no fallback or data discard is inferred.

### Explicit Discard

- Discard is a user-authorized persistence outcome, not a timeout or a shortcut around callback/worker/reader/disposal barriers.
- The discard decision must be associated with the closing document generation.
- Resource retirement still requires all runtime ownership and quiescence predicates.

### Cancel

- Cancel before the admission seal leaves the current document/runtime authoritative.
- Cancel after the seal requires a separately specified generation-safe abort/recovery path; reopening old admission or accepting stale completions is prohibited.
- The exact post-seal UX policy remains open.

### Pending Freeze

A pending global Freeze cannot be resolved by this graph into successful-subset or all-or-nothing behavior. AC-AUD-028 remains the owner gate. Until the approved policy and a valid terminal outcome exist, the affected Freeze transaction and its source/readers remain pending or quarantined; the application must not claim a clean persisted result.

## 7. Status propagation and aggregate disposition

Status is a vector of owner-reported facts, not one mutable global boolean. Each status carries shutdown ID, domain/resource identity, generation, owner, evidence reference, last confirmed transition and unresolved obligations.

| Proposed internal status | Meaning | Authoritative reporter |
|---|---|---|
| `ShutdownRequested` | Shutdown attempt created; no closure implied | Application coordinator |
| `IntentPending` | Save/Discard/Cancel decision not resolved | Document/application owner |
| `AdmissionSealed` | Ordinary user-originated admission closed for the exact generation | Application coordinator + coordinator acknowledgement |
| `StopPending` | External source stop/unregister requested, not yet fenced | Device/MIDI/domain owner |
| `FencePending` | No-future-entry or writer-fence evidence outstanding | Exact source/executor owner |
| `CallbackDrainPending` | One or more entered callbacks/active calls have not returned | Callback/domain owner |
| `ConsumerDrainPending` | Audio/queue consumer still owns generation data | Audio/MIDI owner |
| `WorkerDrainPending` | Accepted task, child, side effect or completion writer remains | Executor/operation owner |
| `CaptureFinalizationPending` | Recording watermark or Freeze transaction is unresolved | Recorder/Freeze owner |
| `SavePending` | Snapshot serialization/verification/commit incomplete | Persistence owner |
| `SaveCommitted` | Exact required snapshot generation was verified and committed | Persistence owner |
| `SaveFailed` | Save failed or is OutcomeUnknown; no clean-save claim | Persistence owner |
| `ReaderDrainPending` | One or more generation-bound reader leases remain | Reader owner |
| `RetirementPending` | Reclamation predicates or disposal remain outstanding | Domain owner/collector |
| `ShutdownQuarantined` | Failure/timeout/unknown evidence retains one or more exact identities and charges | Domain owner reports; coordinator retains accounting |
| `CleanShutdownEligible` | Every applicable dependency predicate is proven and reconciled | Application coordinator derives from owner evidence |
| `ShutdownAborted` | A generation-safe abort/recovery path returned the application to a valid active state | Application coordinator after all owners reconcile |

A single unresolved domain prevents `CleanShutdownEligible`, but does not erase successful evidence from independent domains. Quarantine is not a global rollback: already completed independent disposals remain completed and are not replayed or double-reconciled.

These are proposed internal statuses, not UI text, public ABI values, AU/VST3 return codes or a selected status-transport mechanism.

## 8. Capacity, liveness and deadlock controls

- The close-scope control/completion/retirement/quarantine records are bounded and reserved before the resource boundary that can later require them.
- The ordinary-admission seal freezes user work but does not invalidate pre-reserved teardown obligations.
- Accepted ordinary operations cannot create unbounded child work after the seal. Any continuation must be an already reserved child or a permitted close-scope operation.
- The executor's accepted-task set is explicit; detached tasks are not included in an "idle" snapshot and are not permitted to outlive their owner without a separately bounded persistent owner.
- All joins, waits, drains, unregisters, file operations, ledger mutations and disposal are non-real-time. A disposal worker cannot be required to finish before the allocation becomes retirement-eligible; conversely, retirement eligibility does not release bytes until the disposal result is terminal and consumed.
- Audio, MIDI and device callbacks never coordinate shutdown, wait for a dependency, allocate fallback records, perform file I/O, access the ledger or free their own context.
- A stalled domain may remain quarantined while independent domains continue. No deadline converts a pending predicate into a completed one.
- No finite liveness guarantee is claimed until executor/API behavior, domain maxima, close-scope capacity and process-exit policy are selected and verified.

## 9. Failure and quarantine behavior

If any stop, fence, callback return, worker termination, side-effect closure, consumer drain, reader release, save commit or disposal fails or is OutcomeUnknown:

1. Preserve the exact immutable identity/generation and its last confirmed evidence.
2. Retain all unresolved byte and non-byte charges, anchors, payloads, queue records, worker/completion records and reader leases.
3. Mark only the affected obligation/domain as pending or quarantined.
4. Continue independent safe drain/disposal work without attributing its result to the failed domain.
5. Accept late evidence only for the same identity; stale/duplicate/conflicting results cannot mutate a newer generation.
6. Do not claim clean shutdown, clean save, root closure or resource release until all applicable predicates are satisfied.
7. Keep process-exit/unload behavior open when externally reachable callback code/context may remain. This document does not authorize forced free, forced unload, a UI block, or process termination as a workaround.

The existing Callback Failure/Timeout/Quarantine State Machine remains the per-identity authority. This document only aggregates its obligations into application shutdown.

## 10. Planned deterministic fixtures

Design only. These are not formal R1 acceptance IDs, executed tests, Phase 5 authorization or pass results.

| Fixture | Scenario | Required oracle | Requirement/decision linkage |
|---|---|---|---|
| RES-SHUT-01 | Repeated quit request for the same shutdown generation | One idempotent shutdown identity; no duplicate root close or ledger decrement | GS-PRS-001…009; GS-NFR-005/008 |
| RES-SHUT-02 | Ordinary admission seals while a pre-accepted child operation is pending | Accepted set is frozen; child is reconciled; new ordinary child is rejected | GS-NFR-001/005/008 |
| RES-SHUT-03 | Teardown needs a completion/retirement record after ordinary admission seal | Only pre-reserved close-scope capacity is usable; saturation fails closed without fallback allocation | GS-ARC-006/007; GS-NFR-001/005/008 |
| RES-SHUT-04 | Worker cancellation returns while nested child writer remains possible | Root stays open; destination/side effect remains charged until writer fence and result consumption | GS-PRS-001…009; GS-NFR-005/008 |
| RES-SHUT-05 | Audio stop succeeds while an IOProc callback is held in flight | Anchor/render payload remain live until exact no-future-entry and in-flight return | GS-ARC-006/007; GS-NFR-001/008 |
| RES-SHUT-06 | MIDI producer is fenced while the audio consumer still owns old-generation events | Queue/consumer records remain charged until drain or explicit generation invalidation and reader release | GS-MID-001…008; GS-NFR-001/005 |
| RES-SHUT-07 | Recording stops during quit with committed frames pending | Final watermark is stable; saved payload matches the exact committed range | DEC-025; GS-SMG-007…021 |
| RES-SHUT-08 | Save captures generation N while a later persistent generation N+1 is observed | N cannot mark N+1 clean; latest dirty generation remains visible | DEC-025; GS-PRS-001…009 |
| RES-SHUT-09 | Required recording/Freeze chunk is missing or corrupt during final save | Save is not reported complete; previous valid project/recovery state remains authoritative | DEC-025/042; Q-T15 |
| RES-SHUT-10 | Explicit Discard is selected with unsaved recording data | Discard is tied to the exact document generation; no implicit discard is inferred | DEC-025; GS-PRS-001…009 |
| RES-SHUT-11 | Cancel arrives before admission seal | No shutdown seal or resource retirement occurs; active generation remains authoritative | GS-PRS-001…009 |
| RES-SHUT-12 | Cancel arrives after admission seal | Old generation is not blindly reopened; only a separately reconciled abort/recovery generation may resume | GS-NFR-005/008 |
| RES-SHUT-13 | Global Freeze has mixed preparation results at shutdown | No success-subset/all-or-nothing outcome is inferred while AC-AUD-028 is open | DEC-042; AC-AUD-028 |
| RES-SHUT-14 | Serializer reports completion while a separate source reader still holds a lease | Reader/bytes remain charged; runtime retirement waits for the exact lease release | DEC-025/042; GS-NFR-001/008 |
| RES-SHUT-15 | Retirement disposal fails after all callbacks/readers drain | Allocation and retirement credit remain quarantined; no clean-shutdown claim | GS-ARC-006/007; GS-NFR-001/008 |
| RES-SHUT-16 | One domain is quarantined while independent domains finish | Completed domains remain reconciled once; aggregate shutdown remains non-clean | GS-NFR-005/008 |
| RES-SHUT-17 | Old-generation completion arrives after shutdown recovery starts | Stale completion is rejected before new-generation ledger/status mutation | GS-NFR-005/008 |
| RES-SHUT-18 | Shutdown reaches process-exit boundary with externally reachable anchor unresolved | No forced free/unload or clean disposition; process-exit policy is reported as an open gate | Q-T01/Q-T17; GS-NFR-001/008 |

Shared oracle: record shutdown/domain/resource identity, generation, owner, prerequisite evidence, terminal result, unresolved obligation set and byte/non-byte charge at every transition. Assert graph predecessor satisfaction, exact-once result/ledger reconciliation, no stale-generation mutation, no implicit discard, no timeout-based release, no RT wait/join/drain/allocation/free/ledger access and no clean-shutdown claim while any required predicate is pending/quarantined.

## 11. Traceability and decision consistency

| Requirement / decision | Shutdown responsibility | Planned fixtures |
|---|---|---|
| DEC-025; GS-PRS-001…009; GS-SMG-007…021 | Preserve required unsaved-recording/project payloads, coherent snapshot generation, explicit Save/Discard/Cancel and exact commit outcome | RES-SHUT-07…12 |
| DEC-042; GS-SMG-017…021 | Retain original Freeze Source Snapshot identity/range and source readers through final persistence/retirement | RES-SHUT-09/13/14 |
| DEC-039; GS-MID-001…008 | Stop external MIDI ingress without conflating producer fence and audio-consumer/queue retirement | RES-SHUT-06 |
| GS-ARC-006/007; GS-NFR-001/008; IF-07 | Device/IOProc stop, no-future-entry, callback return, render-consumer and reader barriers precede reclamation | RES-SHUT-05/14/15 |
| GS-PRS-001…009; GS-NFR-005/008; IF-03/06/11 | Root/child close, worker writer fencing, completion consumption and generation-safe recovery | RES-SHUT-01…04/12/17 |
| GS-NFR-001/005/008; IF-01/03/05/06/07/09/11 | Bounded close-scope admission, independent domain status, exact ledger reconciliation and fail-closed quarantine | RES-SHUT-03/15/16/18 |
| DEC-043 | Active work remains Standalone only; AU/VST3 host lifecycle and error mapping are not selected here | No AU/VST3 fixture added |

This adds no R1 requirement or acceptance ID. The 124/124 R1 acceptance/release-gate traceability baseline is unchanged.

## 12. Open evidence and explicit non-decisions

Remain open:

- Q-T01/Q-T03: framework, supported macOS target, executor choice and process-level lifecycle/unload guarantees.
- Q-T15: exact Standalone container, commit/durability and recovery evidence.
- Q-T16: decoder/AudioConverter active-call and workspace lifecycle.
- Q-T17: selected device API and exact callback stop/no-future-entry/in-flight-return evidence.
- AC-AUD-028: mixed-result global Freeze preparation policy.
- Numeric root/child/worker/callback/producer/reader/completion/retirement/quarantine and close-scope capacities.
- Exact post-seal Cancel/abort UX, process-exit behavior under unresolved external callbacks and any bounded fallback policy.

No framework, API, executor, queue, synchronization primitive, timeout, retry, process-exit policy, UI status text, numeric capacity, memory budget or product behavior is selected. DEC-025/039/040/042/043 remain unchanged. Documentary readiness remains 7/66; R1 traceability remains 124/124. No readiness gate is closed.

No source code, DSP, Plugin Shell, UI, AU/VST3 host implementation/research, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or merge is authorized or performed.


## 13. Close-scope capacity inventory and seal-eligibility proof — 2026-11-29

The [Close-Scope Capacity Inventory and Pre-Reservation Proof](PHASE3_CLOSE_SCOPE_CAPACITY_INVENTORY_AND_PRE_RESERVATION_PROOF.md) supplies the capacity layer for SD-00…SD-16.

- SD-00/01 require a shutdown identity/status cell and, for Save, a fully admitted persistence root, staging envelope, serializer, source-reader leases and terminal destinations before SD-02.
- SD-02 is permitted only when the shutdown reservation manifest covers all accepted work and every teardown obligation that can be reached after the seal. The seal does not create new capacity or erase old reservations.
- SD-04…SD-07 use registration/anchor, callback, queue/consumer and quarantine capacity reserved before external activation. SD-08 uses recording/Freeze capacity reserved before writer/capture start.
- SD-09…SD-12 preserve existing persistence, reader and worker reservations; shutdown-only work needs distinct pre-reserved close-scope slots only when no existing root covers it.
- SD-13/14 use retirement and disposal paths reserved before publication/dispatch. SD-15 requires a bounded persistent-owner identity before any live allocation outlives its root.
- Capacity is checked over feasible concurrent obligation sets, not by adding mutually exclusive phases or assuming a single open document. N_close_roots remains OPEN.
- Missing capacity prevents the responsible boundary from being crossed; after a boundary, unresolved identities remain charged/quarantined. No timeout, callback stop request or empty queue is a release predicate.

RES-CLOSE-01…12 are planned only. This refines the graph without changing its partial order, Save/Discard/Cancel branch, AC-AUD-028 gate or process-exit non-decision. SG-01 remains open.


## 14. Shutdown reservation manifest and atomic SD-02 gate — 2026-11-29

The [Shutdown Reservation Manifest and Pre-Seal Gate Contract](PHASE3_SHUTDOWN_RESERVATION_MANIFEST_AND_PRE_SEAL_GATE_CONTRACT.md) supplies the canonical inventory and race-free admission boundary for the close-scope proof.

- One immutable manifest identity is scoped to the exact shutdown/root/root-generation. It references the accepted root/child set, externally exposed registrations/readers and every reachable teardown path.
- Manifest storage is covered by the existing root/control reservation before activation; the manifest is not a second ledger or shutdown-time allocation.
- The Resource Coordinator validates the accepted-set revision, ledger revision, reservation provenance, failure-retention paths and feasible overlap inequalities at the same serialized linearization point that freezes the accepted set and seals ordinary admission at SD-02.
- A separate validate-then-seal sequence is prohibited. Stale revisions, missing/duplicate capacity, unknown maxima or a required unresolved owner gate block the seal; existing runtime ownership remains authoritative.
- After SD-02, inventories are immutable; only same-generation evidence/state advances. Unexpected nested work remains charged/quarantined and blocks CleanShutdownEligible.

RES-MAN-01…12 are planned only. This refines the graph without selecting a synchronization primitive, manifest encoding, numeric capacity, Save/Discard/Cancel policy or process-exit behavior. SG-01 remains open.
