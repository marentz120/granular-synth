# Phase 3 — Per-Domain Completion Producer/Consumer and Capacity Reconciliation Matrix

**Version:** 0.1 — Standalone completion-boundary inventory (2026-11-30)  
**Status:** Conditional architecture/evidence matrix; no executor, queue, callback API, scheduler, record layout, numeric maximum or implementation is approved.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 host completion producers, host callbacks and host-state channels remain deferred.  
**Authority:** DEC-020/025/028/039/040/042/043; Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17; GS-ARC-006/007; GS-MID-001…008; GS-PRS-001…009; GS-SMG-001…021; GS-NFR-001/005/008; IF-01/03/05/06/07/09/11/12.  
**Related contracts:** Bounded Completion Channels, Status Propagation and Starvation Analysis; Worker Boundary Inventory and Fence Evidence Matrix; Replay Namespace Capacity and Worker Termination Proof; Bounded Permit and Completion Record Capacity Proof; Bounded Retirement and Completion Capacity Proof; Capacity Evidence and Enforcement Matrix; Resource Coordinator Admission Transaction Audit.

## 1. Finding and scope

The current documents define the generic channel taxonomy, worker/callback boundaries, symbolic capacity dimensions and exact-once Resource Coordinator behavior. The remaining gap is one consolidated per-domain mapping that answers, for every accepted asynchronous boundary:

1. Who is authorized to produce the terminal outcome?
2. Who consumes the outcome first, and who performs ledger reconciliation?
3. Which independent writer, callback, consumer or reader fence is still required?
4. Which existing capacity symbols cover the obligation?
5. Which status owner publishes the domain projection and lifecycle aggregate?
6. What exact evidence permits each record, lease or allocation to be reused?

This matrix reconciles the existing symbols. It does not create a second completion pool, infer a finite maximum from product cardinality, or treat all callback/event traffic as worker completion.

**Important boundary:** a MIDI/device callback may publish a bounded input event, but it is not thereby the producer of a terminal operation result. Likewise, the audio render callback may write into already-reserved recording pages, but it does not allocate or publish a dynamic terminal-completion object. Lifecycle outcomes are produced and consumed on their documented non-real-time owner paths.

## 2. Normative channel ownership rules

- **Terminal producer:** the exact attempt or domain owner that can prove its side-effect scope has closed. A worker's function return is insufficient if deferred work or writes remain possible.
- **First terminal consumer:** the owning domain/lifecycle service, which validates identity and domain-specific success/failure semantics.
- **Ledger consumer:** the Resource Coordinator, which performs the serialized, exact-once accounting transition. The coordinator owns ledger facts, not platform callback or persistence truth.
- **Writer-fence source:** the executor or domain/platform owner able to prove that the exact producer epoch can no longer write to the destination. This evidence is independent of terminal publication and consumption.
- **Status producer:** the authoritative domain owner, publishing a generation-bound, monotonic snapshot. UI and diagnostics are observers only.
- **Lifecycle aggregate producer:** the application/document lifecycle coordinator, deriving aggregate state from domain-owned evidence. It must preserve unresolved/quarantined state and cannot manufacture success from a missing result.
- **Record reuse:** only after the exact terminal outcome is consumed/reconciled and every applicable writer/producer fence is established. Reader leases, callback-producer quiescence, audio-consumer drain and persistence commit remain separate release predicates where applicable.

A single physical record may transition between logical roles only when the design proves that the roles cannot coexist, the transition is atomic with respect to all producers/consumers, and no result or retry can be lost. Otherwise, both records require capacity.

## 3. Per-domain producer/consumer inventory

| Domain / accepted boundary | Terminal producer and first consumer | Ledger / status consumers | Independent fence or release evidence | Existing capacity mapping |
|---|---|---|---|---|
| **Sample load, decode, analysis and replacement** | Each decode/materialization attempt publishes its own immutable result after decoder side effects close. The sample/asset lifecycle owner consumes it. Optional analysis is a separate attempt with its own result. | Resource Coordinator consumes permit/allocation/disposal outcomes; project lifecycle consumes the sample status revision. | Exact attempt and decoder side-effect closure; completion-writer fence; analysis source-reader lease release; for replacement, old render/voice/grain/Sampler readers quiesce before retirement. | A_d; J_d/X_d/Cw_d; PM_d/I_d/W_d/G_d/Cmat_d; L_r/L_max for independent readers; S_d/S_max and P_d/P_max for structural publication; R_max for distinct displaced generations. Q-T16 private decoder workspace remains unknown. |
| **Project open, restore and migration** | Each parse, migration, asset-resolution, decode and render-preparation child attempt publishes a distinct terminal result. The document/restore owner consumes child results and publishes one root outcome only after all required children and candidate validation are resolved. | Resource Coordinator reconciles child permits, allocations, transfers and disposal; project lifecycle consumes the root status. | Every child has execution, side-effect, writer-fence and result-consumption evidence. Old runtime remains authoritative until complete candidate publication; failed candidate readers quiesce and candidate resources are disposed or transferred. | A_d for the root; J_d/X_d/Cw_d per child attempt; PM_d/I_d/G_d/Cmat_d for materialization; L_max for readers; S_max/P_max/R_max for publication and displaced generations; RootSlots and replay/persistent-owner records. Multiple-open-document policy remains owner-gated. |
| **Save, autosave, recovery and export** | Serializer/copy attempts publish worker outcomes after their source reads and writes close. The persistence transaction owner consumes them. A separate file-commit/verify/replace result is required where the storage protocol has an independent commit boundary. | Resource Coordinator consumes reservation/lease/disposal transitions; project lifecycle consumes persistence status and the committed generation/watermark. | Each snapshot/recording/Freeze reader releases its own lease only after source-reader quiescence. Serializer/file writer is fenced. Persistence success requires the specified durable commit/rollback evidence, not serializer return. | A_d/J_d/X_d/Cw_d; L_r/L_max for every independent source reader; I_d/ReplayMax for retry-safe operations; staging and output physical bytes in the byte ledger; Cap_term,d and Cap_recon,d for worker and ledger outcomes. Q-T15 durability/container evidence remains open. |
| **Recording finalization** | The real-time writer contributes only to preallocated page/segment storage. A non-RT finalizer publishes the terminal recording outcome after the final committed-frame watermark and writer closure are established. Recording lifecycle owner consumes it. | Resource Coordinator reconciles retained-page, lease, allocation and disposal changes; project lifecycle consumes recording status and persistence eligibility. | Final watermark plus exact writer-scope closure; each Freeze/save/export reader independently releases its lease. Stop request, last observed block or UI progress is not terminal evidence. | Recording/session and page capacities; pinned-page and writable-page dimensions; L_r/L_max; A_d/J_d/X_d/Cw_d for non-RT finalization; Cap_status,d/Cap_life,d for bounded lifecycle projection. Five logical targets are not a session-concurrency maximum. |
| **Per-layer and Global Freeze** | Each participant's capture/copy attempt publishes its own terminal outcome. The Freeze transaction owner consumes all participant results and applies only the approved root publication rule. | Resource Coordinator reconciles leases, snapshot allocations and retirement; Freeze/project lifecycle consumes participant and root status. | Source-generation reader quiescence, destination-writer fence, retained recording-page leases and publication/retirement evidence. Four participant results do not by themselves decide the mixed-result root outcome. | One global root with four participants under DEC-020/042; J_d/X_d/Cw_d/Cmat_d; L_max and pinned/writable-page capacity; S_max/P_max/R_max; Cap_life,d for unresolved participant/root state. AC-AUD-028 remains owner-gated; no all-or-nothing or successful-subset policy is inferred. |
| **Audio device and render-generation reconfiguration** | The non-RT configuration builder publishes candidate preparation outcome. Device/render lifecycle owner consumes it. The audio callback is a consumer, not a worker-completion producer. | Resource Coordinator reconciles candidate/retirement accounting; application lifecycle consumes device status. | Builder termination does not prove old callback quiescence. Exact external no-future-entry, in-flight callback return, audio-consumer relinquishment and source-reader release are independent as applicable. | A_d/J_d/X_d/Cw_d; S_max/P_max for configuration publication; R_max and retirement/disposal completion for old generations; callback-anchor/payload and lifecycle/quarantine capacity. Q-T17 and Q-T01/Q-T03 API/framework evidence remain open. |
| **MIDI topology, endpoint and queue-set reconnect** | Control-plane connect/reconnect/disconnect attempts publish lifecycle terminal outcomes. MIDI receive callbacks publish bounded input events only; they do not create worker terminal results. MIDI lifecycle owner consumes control outcomes. | Resource Coordinator reconciles queue-set allocation/retirement; MIDI/application lifecycle consumes status. Audio render consumes or rejects old-generation events. | Control-plane task fence, exact callback-producer quiescence, and independent audio-consumer drain/rejection of old queue records. Endpoint count is not producer-stream count without API serialization evidence. | A_d/J_d/X_d/Cw_d for control-plane jobs; bounded producer-stream and queue-set/event capacities; S_max/P_max for topology publication; R_max for displaced queue sets; Cap_life,d for producer epochs. No MIDI callback waits, allocates or reconciles. |
| **Runtime graph, FX, voice/grain and structural-pool publication** | Non-RT preparer publishes candidate result; the structural/audio consumer returns a bounded accepted/rejected publication result. The runtime-generation owner consumes it. | Resource Coordinator reconciles retirement tickets and allocation state; lifecycle owner publishes generation status. | A rejected/stale/full command returns candidate ownership to the producer. A successful swap retains old objects until all render/voice/grain readers quiesce and non-RT disposal completes. | J_d/X_d/Cw_d for preparation; S_max for commands; P_max for publication results; R_max/RetireDoneSlots and L_max for displaced generations/readers; physical bytes by allocation ID. Q-T07 numeric pool/voice/grain limits remain open. |
| **Retirement, disposal and persistent ownership** | Non-RT collector publishes one disposal outcome for each exact retirement/disposal identity. Resource Coordinator consumes and commits the terminal accounting transition. | Domain owner receives reconciliation acknowledgement; application lifecycle consumes unresolved/quarantine aggregate status. | All applicable readers and callback consumers quiesce; destructor/deferred cleanup side effects close; completion writer is fenced; result is consumed. A live allocation transfers its disposal identity to a bounded persistent owner before root replay state is reclaimed. | R_max; RetireDoneSlots and separate handoff/collector slots where not transferred in place; D_d/D_persist_max; I_d/I_persist_max; Cw_d/Cw_persist_max; L_max; Cap_recon,d and Cap_life,d. |
| **Application/document shutdown** | Application lifecycle coordinator derives the aggregate from domain-owner outcomes; it does not invent a synthetic success for missing work. Close-scope jobs publish through their pre-reserved domain destinations. | Resource Coordinator reconciles every ledger obligation; shutdown controller/UI observes the owner-reported aggregate. | Pre-seal manifest and exact accepted-set seal; all child results reconciled or explicitly transferred; callback/reader/consumer fences; persistence and disposal completion. Process exit is not a completion fence. | Existing A_d/J_d/Cw_d/replay/permit/reader/retirement/disposal reservations plus only incremental close-scope records not already covered. Cap_life,d remains separately represented for unresolved quarantine/status. Process-exit behavior with an externally reachable callback anchor remains open. |

The table is an inventory of logical ownership boundaries, not a claim that each row needs a separate thread, queue, record pool or executor.

## 4. Canonical capacity-symbol reconciliation

The following mapping prevents the same obligation from being counted twice while preserving distinct lifetimes:

| Existing symbol / class | Canonical meaning | Relationship to completion classes |
|---|---|---|
| A_d / RootSlots | Admitted root transactions and their inherited child envelope | Bounds multiplicity; it is not a terminal record or worker count. |
| J_d / J_max | Queued/dispatched preparation-job records through safe job closure | Distinct from X_d and Cw_d; a queued job is not an executing attempt or reusable completion destination. |
| X_d / X_max | Simultaneously executing attempts | Execution capacity only; it does not replace terminal, writer-fence or reconciliation storage. |
| Cw_d / Cw_max / Cw_persist_max | Worker completion destinations retained until both exact writer fencing and result consumption/reconciliation; persistent variant covers work allowed to outlive its root | Principal per-attempt worker destination. A typed result may use this same destination only with a proven in-place lifetime transition; otherwise coexistence requires separate capacity. |
| Cmat_d / Cext_d / Ccancel_d / D_d | Materialization, extension, cancellation/revoke and disposal outcomes | Operation-specific terminal classes. Do not blindly add them to Cw_d if they are the same destination; do not collapse them if their records can coexist. |
| S_d / S_max and P_d / P_max | Structural commands and publication-result records | Separate from worker completion and terminal operation outcomes unless a record-transfer/no-coexistence proof is explicit. |
| R_max / RetireDoneSlots | Distinct displaced retirement identities and their disposal-completion destinations | Retirement units are deduplicated by allocation generation; each independent reader still consumes its own lease record. |
| N_r / L_r / L_max | Reader-instance and generation-bound lease/release-record bounds | Separate from retirement-ticket count and completion count. A reader can delay one retirement unit without creating another physical allocation. |
| I_d / ReplayMax / I_persist_max | Replay/idempotency identities and safe retained operation windows | Separate from terminal-result storage whenever the replay tombstone and terminal result can coexist. TTL alone is not a release rule. |
| Cap_term,d | Logical per-domain terminal-outcome class from the completion-channel contract | Must be instantiated by the applicable Cw/typed-operation/publication/retirement destinations above. It is not an extra pool on top of them. |
| Cap_recon,d | Exact-once coordinator reconciliation receipt or equivalent reserved ledger outcome | May be the terminal record after a proven in-place state transition; otherwise it is a distinct coexisting record and needs separate reservation before admission. |
| Cap_status,d | Generation-bound, monotonic domain-status snapshots | Separate from terminal/replay/reconciliation records. Only same-identity snapshots may coalesce; no cross-domain overwrite. |
| Cap_life,d | Lifecycle aggregate, unresolved/quarantine and close-scope control records | Map to existing root/close-scope/quarantine reservations where identities coincide; reserve separately where lifetimes coexist. Diagnostics are not a substitute. |
| CompletionMax | Global maximum of simultaneously outstanding completion records across asynchronous boundaries | Aggregate envelope over the union of feasible overlapping record identities. It is not an additional pool to add to Cw_max, P_max, RetireDoneSlots or typed outcome slots. |

### 4.1 Conservation and no-double-count rules

1. Count one worker completion destination per accepted attempt until both its exact writer fence and result reconciliation are complete. The two pending conditions do not create two copies of the same destination.
2. Count typed materialization/extension/cancellation/disposal outcomes separately only when they can coexist with the worker destination or have an independent producer/consumer lifetime.
3. Keep structural command, publication result, reader lease, retirement ticket, replay identity, status snapshot and reconciliation receipt distinct unless an explicit in-place transfer proof shows non-coexistence.
4. Count physical backing bytes once by allocation ID in the global byte ledger; non-byte slot capacities remain independent constraints.
5. Evaluate shared-pool capacity over each feasible overlap set, not by summing mutually exclusive scenarios and not by omitting required overlaps.
6. A status snapshot may be coalesced only for the same immutable identity and newer revision. Terminal results, writer-fence evidence and reconciliation obligations are never coalesced or overwritten.
7. If a consumer is stalled, its records remain charged. New work backpressures before admission; accepted work never blocks a real-time producer or allocates an emergency record.

For each class k and feasible simultaneous obligation set F, the conditional bound remains:

\[
Capacity_{k} \geq \max_{F \in \mathcal{F}} \sum_{o \in F} need(o,k)
\]

The values and the set of feasible overlaps remain OPEN until A_d, J_d, X_d, producer/reader maxima and all relevant operation bounds are evidenced and enforced.

## 5. Cross-domain delivery and failure order

- Domain producer closes its side-effect scope and publishes one immutable terminal result into its pre-reserved destination.
- The exact writer-fence evidence may arrive before or after result consumption; neither fact substitutes for the other.
- The domain owner validates the outcome and its generation, then the Resource Coordinator performs the exact-once ledger transition.
- A lost acknowledgement is reconciled with the same immutable identity; it does not create a second operation or release the old destination.
- The domain owner publishes a monotonic status revision. The application lifecycle coordinator derives its aggregate from the authoritative domain snapshot and unresolved obligations.
- UI/diagnostic consumers may miss or coalesce status snapshots; this cannot alter terminal delivery, ledger reconciliation or resource retention.
- If any post-acceptance outcome is unknown, the exact destination and related allocation/lease/retirement identities remain charged or quarantined. Timeout, cancellation, empty queue and process exit are not release evidence.

## 6. Planned validation fixtures — not executed

These fixtures extend the existing RES-COMP, RES-WORK, RES-FENCE, RES-CAP and RES-ADM families. They add no formal R1 acceptance IDs and are not authorized or executed by this document.

| Fixture | Requirement / decision linkage | Stimulus | Required oracle |
|---|---|---|---|
| RES-PCC-01 | GS-NFR-001/005/008; IF-01/03/11 | Inventory every accepted asynchronous boundary and callback activation | Exactly one authoritative domain owner, terminal producer/consumer, status owner, reservation provenance and applicable fence set are identified; no boundary is omitted |
| RES-PCC-02 | GS-NFR-005/008; IF-01/11 | Deliver an identical terminal result more than once | Same identity/digest produces one authoritative result and one ledger transition; conflicting payload is rejected |
| RES-PCC-03 | GS-NFR-001/005; IF-03/11 | Result consumption and writer fence arrive in both possible orders | Destination remains charged until both exact conditions are satisfied; no slot reuse or stale-writer mutation |
| RES-PCC-04 | GS-PRS-001…009; DEC-025; Q-T15 | Serializer returns while file commit/verification remains unresolved | No PersistenceComplete or clean-save status is published before the persistence owner's exact commit evidence |
| RES-PCC-05 | GS-SMG-001…021; DEC-020/025/042 | Recording finalization overlaps Freeze/save readers | Final watermark and writer closure are separate from each reader lease; no RT completion allocation and no early page reuse |
| RES-PCC-06 | GS-SMG-001…021; DEC-020/042; AC-AUD-028 | Four Global Freeze participant outcomes arrive mixed or out of order | Participant outcomes remain distinct; root status stays unresolved under the owner gate; neither publication policy is inferred |
| RES-PCC-07 | GS-ARC-006/007; Q-T17; IF-05/06/07 | Device builder completes while an old audio callback still references the retired generation | Candidate completion does not release old callback anchor/payload or retirement capacity |
| RES-PCC-08 | GS-MID-001…008; Q-T17; IF-07/09 | MIDI control-plane reconnect completes while old receive callback and audio backlog remain | Control outcome, producer quiescence and consumer drain are independently observed; old queue set is not reused early |
| RES-PCC-09 | GS-ARC-006/007; GS-NFR-001/005/008 | Structural publication is rejected or accepted with old readers active | P_d/S_d results are distinct from worker completion; old generation is retained through reader quiescence and disposal |
| RES-PCC-10 | GS-NFR-005/008; IF-05/06/07/12 | Same-identity status revisions arrive out of order or a consumer restarts | Newer revision remains authoritative; revision gap triggers an owner snapshot; terminal/replay records are untouched |
| RES-PCC-11 | GS-NFR-001/005/008; IF-01/11 | Terminal, status or reconciliation capacity reaches its enforced maximum | New operation rejects before dispatch; accepted obligations remain represented; domains cannot consume each other's reserved terminal/reconciliation capacity |
| RES-PCC-12 | GS-NFR-001/005/008; IF-01/11/12; DEC-043 | Disposal outlives its root while shutdown aggregates a quarantined domain | Persistent disposal/replay identity remains charged; aggregate status is non-clean; no process-exit or timeout release is inferred |

Shared oracle: root/domain/operation/attempt/producer identities and generations; terminal digest; status revision; writer-fence source and scope; reader/consumer identities; reservation class/provenance; ledger revision; exact-once transition count; physical allocation identity/bytes; and lifecycle aggregate.

## 7. Evidence still required

| Evidence | Owner/source | State |
|---|---|---|
| Selected Standalone executor and exact completion-writer fence | Q-T01/Q-T03; executor/API design | OPEN |
| Finite A_d/J_d/X_d/Cw_d and typed result maxima per domain | Standalone concurrency envelope and enforced configuration | OPEN |
| Finite producer-stream and in-flight callback maxima | Q-T17 and selected Core Audio/Core MIDI API evidence | OPEN |
| Finite reader/lease, retirement and persistent-disposal maxima | Q-T07/Q-T15/Q-T16 plus bounded lifecycle configuration | OPEN |
| Whether terminal and reconciliation records can transfer in place | Record-lifetime/layout and atomic ownership-transfer proof | OPEN |
| Cap_status,d and Cap_life,d backing storage and enforcement | Domain/lifecycle design and global byte-ledger admission | OPEN |
| Coordinator consumer service/fairness and bounded backlog assumptions | Selected executor/scheduler and finite workload envelope | OPEN |
| File durability/commit evidence and recording finalization semantics | Q-T15 and recording/state-I/O contracts | OPEN |
| Global Freeze mixed-result root policy | AC-AUD-028 owner decision | OPEN |
| Process exit with an externally reachable callback anchor | Standalone lifecycle owner decision and platform evidence | OPEN |

## 8. Governance and non-claims

This matrix completes the documentation-level producer/consumer inventory requested by the bounded completion analysis. It does not close implementation evidence: the matrix is a proposed boundary map, and all numeric maxima, API guarantees, storage layouts and service-progress claims remain OPEN.

DECISIONS_LOG.md remains unchanged. DEC-025/028/039/040/042/043 are preserved. DEC-043 continues to limit active engineering work to Standalone; AU/VST3 host completion channels remain deferred without changing approved R1 format scope. AC-AUD-028 and multiple-open-document policy remain owner-gated. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124; no gate is closed.

No source code, DSP, Plugin Shell, UI, AU/VST3 host research/implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or PR merge was performed.

## 9. Record-lifetime coexistence and shared-pool proof — 2026-11-30

The [Completion Record Lifetime Coexistence and Shared-Pool Transfer Proof](PHASE3_COMPLETION_RECORD_LIFETIME_COEXISTENCE_AND_SHARED_POOL_TRANSFER_PROOF.md) refines the matrix's final capacity question: which logical obligations may share one physical slot, and only after which handoff predicates.

- A logical terminal result, writer-fence fact, reconciliation receipt, replay tombstone, status snapshot and lifecycle/quarantine fact remain distinct obligations even when a composite record stores disjoint fields for the same identity.
- Composite co-residence is not sequential reuse. In-place transfer is permitted only after the old consumer, writer, retry and owner obligations have ended at a defined linearization point.
- Permit/attempt/result, command/publication, lease/release and retirement/disposal transitions are conditional. The default is separate pre-reserved capacity until the exact layout and lifetime proof exists.
- Global Freeze requires four independently represented participant outcomes plus the root aggregate; a fixed composite root envelope must contain all four participant cells. AC-AUD-028 remains owner-gated.
- CompletionMax is computed from feasible simultaneous slot occupancy after proved sharing, not by summing all per-class maxima or taking only their largest value.

RES-COEX-01…18 are planned fixtures only. No record layout, synchronization primitive, numeric capacity or gate closure is selected.
