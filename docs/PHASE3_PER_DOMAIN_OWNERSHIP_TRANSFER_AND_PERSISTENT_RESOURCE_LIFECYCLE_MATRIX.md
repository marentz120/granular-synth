# Phase 3 — Per-Domain Ownership Transfer and Persistent Resource Lifecycle Matrix

**Date:** 2026-11-29  
**Status:** Standalone architecture proposal and evidence map; not an approved implementation design.  
**Active-scope authority:** DEC-043.  
**Related contracts:** Reservation-to-Ledger Reconciliation and Ownership Transfer Proof; Resource Coordinator; Threading and Ownership; Standalone device/MIDI lifecycle; Sample and State Lifecycle; Standalone Project Persistence and Recovery.

## 1. Purpose and boundary

The cross-lifecycle transfer proof establishes how one resource identity changes owner without duplicating its physical-byte charge or losing non-byte obligations. This matrix applies that proof to the actual Standalone domains so that each publication, persistence handoff, reconnect, replacement and shutdown path has an explicit source owner, destination owner, commit boundary and release predicate.

This is a refinement of existing R1 requirements. It does not add product behavior, formal acceptance IDs, numeric limits, a public ABI, a synchronization primitive, an executor choice or implementation authorization.

DEC-043 keeps the active workstream macOS Standalone. AU/VST3 component, host-state, callback and host-persistence transfers are deliberately excluded; DEC-004/026 product format scope is unchanged.

## 2. Invariants applied to every domain

1. **Identity is not an address.** Every transfer names an immutable ResourceID, resource generation, root generation, TransferID, source owner, destination owner, reservation provenance and ledger revision. Pointer reuse, path reuse and slot reuse do not establish identity.
2. **The source remains authoritative until commit.** Prepare and Validate do not transfer ownership. A destination must reserve its required record, reader/retirement/disposal and failure-retention capacity before Commit.
3. **Commit is one serialized ledger transition.** The Resource Coordinator commits the exact transfer once. Domain owners, not the coordinator, provide evidence that callbacks, workers, readers, persistence writers and disposal have actually finished.
4. **Physical bytes are charged once per allocation identity.** Ownership transfer does not copy or duplicate the physical-byte charge. If old and new payloads coexist during a copy or move, both physical extents are charged until the old one is disposed.
5. **Non-byte records remain independent.** Source/destination metadata slots, reader leases, callback anchors, producer epochs, worker attempts, completion destinations, retirement tickets, disposal completions and quarantine records are separate capacity classes. Coexisting records are both charged unless an explicit in-place lifetime proof applies.
6. **A reader lease is not an allocation-owner transfer.** Save, export, analysis, render and Freeze readers each retain their own generation-bound lease. Releasing one reader cannot release another reader or transfer the payload.
7. **Unknown is not failure evidence.** Lost acknowledgement, timeout, cancellation, stop/unregister, queue emptiness or process intent does not prove abort, quiescence or release. Reconcile with the same TransferID; retain unresolved charges.
8. **Real-time callbacks do not coordinate ownership.** Audio, MIDI and device callbacks do not reserve, transfer, reconcile, wait, allocate, free, join, drain or mutate the ledger. They publish only the bounded evidence already defined by their domain contract.
9. **Root close cannot absorb children.** A root may release root-local capacity only after every child, permit, attempt, result, lease, callback, retirement, disposal and surviving persistent allocation has been reconciled or transferred.
10. **Failure preserves the last confirmed owner.** A failed or OutcomeUnknown transfer leaves the source authoritative until a same-identity commit is proven. Quarantine retains the exact generation and all unresolved charges.

## 3. Canonical transfer envelope

Each transfer proposal carries the following logical fields (field encoding and ABI remain open):

| Field | Purpose |
|---|---|
| ResourceID + ResourceGeneration | Identifies the payload or runtime generation being transferred |
| RootID + RootGeneration | Identifies the accepted operation/document scope that admitted the work |
| TransferID | Stable idempotency identity across retry, lost acknowledgement and reconciliation |
| SourceOwnerID / DestinationOwnerID | Names the authority before and after the serialized commit |
| ReservationID set | Proves destination and failure-retention capacity was reserved before the boundary |
| LedgerRevision | Detects stale validation and concurrent ledger mutation |
| TransferKind | Distinguishes candidate publication, persistent handoff, retirement and other domain-specific transitions |
| Evidence references | Names domain-owned fence, reader, watermark, validation, commit or disposal evidence |

Logical state sequence:

- Prepared — source remains authoritative; destination capacity is reserved.
- Validated — identity, generation, reservation provenance and ledger revision match.
- Committed — the serialized coordinator changes the owner exactly once.
- Reconciled — the acknowledgement/result is consumed and source-only metadata is released when its own lifetime ends.
- AbortedBeforeCommit — permitted only when no commit occurred and no destination-owned side effect remains.
- OutcomeUnknown — both metadata obligations remain charged and the same TransferID is queried/reconciled; no new transfer is created.

A physical payload may have a separate candidate-copy lifecycle. Candidate bytes are charged independently while both copies exist; the matrix never treats metadata handoff as proof that a copy completed or that the old bytes can be freed.

## 4. Per-domain ownership matrix

| Domain | Source owner | Destination owner | Commit boundary | Independent release proof |
|---|---|---|---|---|
| Sample load / replacement | Load root owns the candidate attempt and its pre-materialization permits; decoder owns only its bounded execution scope | Layer Sample Runtime owns the successfully published sample generation; library store separately owns durable library asset identity | Candidate validates and is published at the approved render-safe boundary; old active generation becomes Retiring, not Released | Decoder/worker side effects closed; candidate readers reconciled; old render/source readers quiescent; retirement and non-RT disposal completed |
| Recording | Recording Session owns mutable writable pages and the active writer generation | Kept Recording Asset / Project Asset owner owns the finalized immutable capture; library indexing is a separate metadata transition | Stop closes the writer and establishes a final committed-frame watermark; Keep commits the exact immutable capture; Discard is an explicit exact-generation branch | Writer no-future-write evidence; all copy/save/export readers released; staging disposed; no hidden reference remains for an explicitly discarded generation |
| Per-layer Freeze | Freeze root owns the capture attempt; the live/rolling source owner remains authoritative while capture reads it | Layer Freeze Runtime owns the immutable Source Snapshot after successful publication | Snapshot is complete and validated for the selected layer at its capture boundary; global Freeze uses one root with four participants at one logical boundary | Capture reader and source lease quiescent; snapshot readers independently released; old/live source retained as required for thaw crossfade; disposal only after all users end |
| Save / autosave / export | Project Document owner remains authoritative; each save root owns its immutable snapshot descriptor and staging attempt | Verified Project File Store owns the committed on-disk candidate; runtime assets remain owned by their existing runtime/project owners | Same-volume candidate is fully written, validated and replaced under the selected persistence contract; committed generation is recorded | Serializer/copy readers quiescent; all source leases released; staging disposed; a save of N does not mark N+1 clean |
| Restore / migration | Source Project File Store remains authoritative and immutable; Restore root owns the candidate document/runtime | Active Project Runtime owns the complete validated candidate after safe-point publication | All required chunks/assets, migration results, references and render preparation validate; one complete candidate generation is published | Failed candidate disposed after all child workers/readers stop; old runtime retired only after its own callback/reader fences; source file remains unchanged |
| Audio render generation | Device/Render Configuration root owns the prepared candidate and its permits | Active Render Runtime owns the published render generation | Candidate is complete and switched at the defined safe point; displaced generation enters Retiring | Old callback admission sealed; exact no-future-entry and in-flight callback return proven; audio consumer and source readers drained; non-RT disposal completed |
| MIDI endpoint / queue | Endpoint Registration owns the receive anchor/refCon and producer epoch; queue generation has its own storage owner | Active MIDI/Transport Service owns the accepted endpoint/queue generation after registration and validation | New endpoint generation is activated without accepting stale old-epoch events; disconnect seals the old producer generation | Exact no-future-entry plus all old receive callbacks returned; audio consumer separately drains or applies the still-open post-seal disposition policy; only then queue storage and anchor may be reclaimed |
| Device reconfiguration | Device Configuration root owns the candidate device/IOProc setup and its reservations | Active Device Runtime owns the new device generation after successful activation | New configuration is prepared and activated under a single device-generation transition; old configuration becomes Retiring | Device stop/unregister is not sufficient by itself: exact external no-future-entry, in-flight IOProc return, render-consumer drain and source-reader release are required |
| Persistent library/project assets | Project/operation root owns candidate copies and references while collecting, relinking or importing | Library Asset Store owns verified collected/imported bytes; Project Document owns references and embedded document payload according to the Standalone persistence contract | Copy bytes and content identity are verified before project references change; original library sources are never moved or mutated by Collect | All copy/read leases end; candidate staging is disposed or committed; external references remain explicit when missing; loaded in-memory sample allocations have their own runtime lifecycle |
| Application shutdown | Closing Project Root owns unresolved accepted children and root-local reservations | Persistent Project/Library owners receive only resources whose durable handoff has committed; runtime retirement/disposal owners receive resources whose retirement predicates are satisfied | Atomic pre-seal manifest is validated; each surviving resource transfers by its own TransferID; root closes only after all obligations reconcile | No unresolved child, permit, callback, reader, worker, result, quarantine, retirement or disposal obligation; externally reachable unresolved anchors continue to block CleanShutdownEligible |

## 5. Domain-specific transfer rules

### 5.1 Sample load and replacement

- Decode, optional analysis, candidate materialization and publication are distinct child/reader lifetimes under the admitted load/restore root.
- The decoder does not become the long-lived owner of a published sample. It owns only its execution and side-effect scope.
- The candidate remains root-owned until validation and publication commit. A rejected or superseded candidate is disposed only after decoder, analysis and copy readers are quiescent.
- Publication transfers the candidate's runtime ownership to the target layer. The old sample generation immediately becomes Retiring and remains charged while any grain, voice, render callback or analysis reader can access it.
- A library path is a locator, not a ResourceID. External library bytes, project references and loaded runtime sample memory are three distinct ownership concerns.
- Q-T16 decoder-private workspace remains unknown until a selected decoder's actual bounds and disposal guarantees are evidenced.

### 5.2 Recording and Freeze

- Recording-in-progress is a mutable writer-owned resource, not yet a committed sample asset. A kept capture becomes an immutable asset only after the writer is fenced and the exact final committed-frame watermark is known.
- Layer recordings and stereo master-mix recording retain separate source identities and signal-tap semantics. The matrix does not choose the tap point or numeric duration.
- Save, export and Freeze/copy readers acquire independent leases against the exact source generation/range. Recording may continue only in separately reserved writable capacity; a watermark alone does not prevent ring overwrite.
- A per-layer Freeze creates an immutable Source Snapshot. The live/rolling source remains independently owned and available for thaw crossfade; recording continues independently as required by DEC-042.
- Global Freeze is one root transaction with four layer participants at one logical boundary. AC-AUD-028 remains the owner gate for mixed participant-preparation outcomes; this matrix does not select successful-subset or all-or-nothing behavior.
- Snapshot publication does not release source readers, save readers or recording writers. Each has its own terminal evidence.

### 5.3 Save, restore and migration

- A Save owns a coherent immutable snapshot and its staging, not the live document or source allocations. Each recording/Freeze reader lease remains independent until its exact serializer/copy reader stops.
- A verified file replacement transfers the committed candidate to the Project File Store. It does not transfer ownership of the live recording, Freeze snapshot or loaded sample runtime.
- If document generation N+1 appears while N is serializing, N may commit but N+1 remains dirty. A successful write is not a clean-state acknowledgement until the exact generation is reconciled.
- Restore and migration build a candidate while the current runtime remains authoritative. Candidate publication is all-or-nothing at the document/runtime generation boundary; failure leaves the old project active and the source file unchanged.
- The Standalone persistence audit requires the document snapshot to retain required unsaved recording and Freeze payloads. The exact container, codec, migration, durability and peak-disk policy remain Q-T15; this matrix does not extend or rewrite the DAW-specific wording of DEC-025.

### 5.4 Audio, device and MIDI generations

- Render candidate construction, device registration and active render publication are separate ownership steps. A new device builder completing does not release the old render generation.
- Device Stop/Destroy and MIDI Disconnect/Dispose are source-control operations, not by themselves proof of no future callback entry or return of callbacks already in flight.
- A MIDI producer epoch, endpoint count, simultaneous callback count, queue storage and audio-consumer drain are distinct capacity/evidence dimensions.
- MIDI post-seal event disposition remains open and must preserve DEC-016/021 controller-only operation, DEC-034 channel fan-out and DEC-039 transport behavior. No implicit event-drop policy is approved here.
- Audio and MIDI callbacks never execute the transfer protocol or touch Resource Coordinator state.

### 5.5 Persistent assets and root close

- A Project Document owns its document graph and references; a Library Asset Store owns verified library bytes; an Active Runtime owns loaded memory. These are not interchangeable owners.
- Collect creates a new verified copy and updates references only after verification. The original library source remains unchanged.
- Relink updates a project reference only after exact identity/content validation or explicit user confirmation for a mismatched candidate. A path match alone is insufficient.
- A surviving recording/Freeze/document payload must have a committed persistent owner before its root-local allocation or disposal identity is released.
- A missing external library asset is an explicit relink state, not permission to substitute silence or silently claim complete restore.
- Clean shutdown is an aggregate of domain-owner terminal evidence. A quarantined resource blocks clean status, even if unrelated domains finish their own safe cleanup.

## 6. Non-transfer events that must remain distinct

| Event | What it proves | What it does not prove |
|---|---|---|
| Worker completion | The reported worker attempt reached its terminal outcome | Callback return, reader release, publication, persistence commit or disposal |
| Reader lease release | One exact reader no longer needs the protected generation | No other reader, callback or writer exists |
| Callback unregister/disconnect | A source registration was asked to stop or was removed | No future entry and return of every callback already entered |
| Queue consumer drain | The consumer has disposed/rejected the exact queued generation | Producer callback quiescence or endpoint-anchor safety |
| File write completion | A writer accepted its reported bytes | Candidate validation, durable replacement or document clean state |
| Ownership Commit | The ledger's authoritative owner changed once | Payload copy completion, callback quiescence or old allocation disposal |
| Retirement eligibility | All declared readers/producers for the exact resource have ended | Disposal task completed |
| Disposal completion | The exact allocation was released by its non-RT owner | Persistent file durability or unrelated domain completion |

## 7. Failure and recovery

- Prepare failure before any destination side effect may abort and release only the unused destination reservation.
- Commit acknowledgement loss becomes OutcomeUnknown. Query/reconcile with the same TransferID; do not create a replacement transfer or release source/destination records by timeout.
- Conflicting actual byte extent, stale generation, duplicate completion or invalid provenance blocks publication and retains conservative charges.
- A source owner remains authoritative until a serialized commit is confirmed. If source and destination records coexist, both non-byte slots remain charged.
- A failed callback fence, reader drain, writer closure, file commit or disposal moves only the exact resource generation to its existing fail-closed/quarantine path. It does not stop unrelated domains from safe progress.
- No retry is automatic unless the exact operation is idempotent, bounded and owned by an approved non-RT recovery policy. No forced free, silent data loss or fallback allocation is introduced.

## 8. Planned deterministic fixtures

These fixture IDs extend the Phase 5 design backlog only. They are not formal acceptance IDs and are not authorized or executed tests.

| Fixture | Scenario | Required oracle |
|---|---|---|
| RES-DOMOWN-01 | Sample candidate publishes while old generation has active grain/reader leases | New owner commits once; old allocation stays charged until every old-generation reader is quiescent |
| RES-DOMOWN-02 | Sample decode is superseded while analysis still reads the source | Candidate attempt closes independently; source lease remains until analysis return; stale result cannot publish |
| RES-DOMOWN-03 | Recording Stop races with an in-flight writer block | No immutable asset transfer before writer fence and exact final watermark |
| RES-DOMOWN-04 | Save and export read the same committed recording generation | One physical allocation charge; separate reader leases and independent release evidence |
| RES-DOMOWN-05 | Per-layer Freeze publishes while recording continues | Immutable snapshot owner commits; recording writer and live-source owner remain independent |
| RES-DOMOWN-06 | Global Freeze has mixed participant preparation outcomes | No outcome is inferred; AC-AUD-028 blocks the dependent commit until owner policy is supplied |
| RES-DOMOWN-07 | Save generation N overlaps a mutation to N+1 | N may commit; N+1 remains dirty; leases release only after exact readers stop |
| RES-DOMOWN-08 | Restore/migration candidate fails after partial materialization | Candidate charges remain until children/readers stop and disposal completes; old runtime and source file remain authoritative |
| RES-DOMOWN-09 | Audio render generation is replaced while an old callback is in flight | New generation publication does not release old anchor/payload; exact fence and consumer drain required |
| RES-DOMOWN-10 | Device reconfiguration completes while old IOProc remains active | Old device/render generation remains charged; builder completion is not callback quiescence |
| RES-DOMOWN-11 | MIDI endpoint disconnects while old receive callback and queued events remain | Producer fence/return and audio-consumer disposition are independently observed before queue/anchor release |
| RES-DOMOWN-12 | Collect copies a library asset but verification fails | Project reference and original source remain unchanged; failed copy is disposed only after copy reader closes |
| RES-DOMOWN-13 | Relink finds a same-path asset with a different content identity | No silent substitution; explicit confirmation is required and old project reference remains authoritative |
| RES-DOMOWN-14 | Project root closes with a retained recording/Freeze asset | Persistent-owner transfer commits before root-local identity is released |
| RES-DOMOWN-15 | Transfer commits but acknowledgement is lost | Same TransferID reconciles exactly once; one physical-byte charge and all coexisting metadata slots remain accounted |
| RES-DOMOWN-16 | One domain is quarantined while other domains finish shutdown | Completed domains reconcile once; aggregate status remains non-clean with exact unresolved charges |

Shared oracle: ResourceID, resource/root generation, TransferID, owner IDs, reservation provenance, ledger revision, physical extent, non-byte capacity class, reader/producer/writer evidence and exact-once transition count. Assert byte conservation, per-class record conservation, no stale-generation mutation, no timeout release, no implicit discard and no real-time coordinator work.

## 9. Traceability and decision consistency

| Requirement / decision family | Matrix contribution | Planned fixtures |
|---|---|---|
| GS-SMG-001…021; DEC-020/028/040/042; IF-05/06/07 | Sample, recording, Freeze, source readers, immutable snapshot and render-generation ownership | RES-DOMOWN-01…06, 09 |
| GS-PRS-001…009; DEC-025; Q-T15; IF-03/06/11/12 | Save/restore/migration generations, required payloads, verified file commit, external relink/collect and persistent handoff | RES-DOMOWN-07/08, 12…15 |
| GS-ARC-006/007; Q-T17; IF-05/07/09 | Device/render candidate publication, old callback retention and non-RT retirement | RES-DOMOWN-09/10 |
| GS-MID-001…008; DEC-016/021/034/039; IF-07/09 | Endpoint/producer epoch, queue owner, consumer drain and preserved controller/transport semantics | RES-DOMOWN-11 |
| GS-NFR-001/005/008; IF-01/03/11 | Exact-once ledger commit, bounded destination capacity, stale-generation rejection and root-close reconciliation | RES-DOMOWN-14…16 |
| DEC-043 | Active work remains Standalone; AU/VST3 host transfer contracts remain deferred | No host fixture |

The 16 fixtures add no formal acceptance IDs, no executed test results and no R1 traceability-count change.

## 10. Open evidence and explicit non-decisions

- Q-T01/Q-T03: framework, macOS target, concrete executor, synchronization, ledger ABI and safe-point mechanism.
- Q-T07: measured CPU, memory, grain and concurrency capacities; this document does not authorize a benchmark or measurement.
- Q-T15: exact Standalone project container, codec, migration, file durability, recovery and peak-disk policy.
- Q-T16: decoder-private workspace and decoder/handle disposal guarantees.
- Q-T17: selected device API's no-future-entry and in-flight callback-return evidence.
- AC-AUD-028: global Freeze mixed-preparation outcome; no successful-subset or all-or-nothing policy is inferred.
- Multiple-open-document policy and N_close_roots remain owner-gated; no document concurrency maximum is invented.
- Per-domain worker, producer, reader, callback, queue, lease, completion, retirement, quarantine and persistent-owner maxima remain OPEN.
- Process exit with an externally reachable unresolved callback anchor remains open.
- The exact product-policy boundary between DAW plugin-state wording in DEC-025 and Standalone project-document persistence remains governed by the existing Standalone persistence audit/Q-T15; this matrix creates no new product decision.
- AU/VST3 host-state, component, bus, host callback and host-persistence behavior remain deferred under DEC-043.

DECISIONS_LOG is not modified. DEC-025/028/039/040/042/043 remain unchanged. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124; no readiness gate is closed.

No source code, DSP, Plugin Shell, UI, AU/VST3 host research/implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or PR merge was performed.
