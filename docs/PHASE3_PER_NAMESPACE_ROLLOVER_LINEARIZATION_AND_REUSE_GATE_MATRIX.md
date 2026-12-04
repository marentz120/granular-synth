# Phase 3 Per-Namespace Rollover Linearization and Reuse-Gate Matrix

**Version:** 0.1 — Standalone namespace authority/reuse matrix (2026-11-30)  
**Status:** Proposed documentary contract. No token encoding, sequence width, public API/ABI, executor, synchronization primitive, platform fence, numeric capacity or implementation is approved.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 host-specific lifecycle and generation mappings remain deferred.  
**Authority:** DEC-025/028/039/040/042/043; IF-01/03/05/06/07/09/11/12; GS-ARC-006/007; GS-MID-001…008; GS-NFR-001/005/008; GS-PRS-001…009; GS-SMG-001…021.  
**Companion:** [Generation Rollover and Stale-Message Rejection Proof](PHASE3_GENERATION_ROLLOVER_AND_STALE_MESSAGE_REJECTION_PROOF.md).

## 1. Purpose and critical distinction

The companion proof defines a generic successor-generation protocol. This matrix closes the next documentation gap: each namespace needs its own authority owner, successor-preparation requirements, linearization point, stale-message disposition and physical-reuse gate.

Three events must not be conflated:

1. **Authority rollover:** the successor becomes authoritative for new work in one namespace.
2. **Old-obligation closure:** already accepted work from the predecessor is reconciled, fenced, drained or transferred under its original identity.
3. **Physical storage reuse:** a record, slot, page, queue, anchor, payload or allocation may be assigned to a successor identity.

Authority rollover does not imply old-obligation closure. Old-obligation closure does not automatically imply that every associated physical allocation is disposed. Storage reuse is permitted only by the exact predicate for that storage class.

A namespace is the pair of an owning authority and a stable object/slot identity. Generation values are comparable only within the same namespace and identity scope. A generation from one row below cannot fence a generation from another row.

## 2. Per-namespace linearization and reuse matrix

| Namespace / stable identity | Authority owner | Successor preparation before rollover | Linearization point for new authority | Old-message disposition | Physical reuse gate |
|---|---|---|---|---|---|
| **Root / document** — RootID + RootGeneration | Document/application lifecycle owner; Resource Coordinator owns shared reservation accounting | Reserve successor root envelope, candidate document/runtime, child-operation and close-scope destinations, required reader/worker/retirement capacity; preserve the predecessor's accepted set | One serialized document-lifecycle commit validates expected RootGeneration and exact reservation/ledger revision, then changes the authoritative root for new child admission | New child work naming the old root is rejected before dispatch/ledger mutation. Late accepted child outcomes reconcile only to their original destinations. | Reuse of a RootID/slot requires all old child operations terminal and reconciled, old readers/workers closed, old runtime retired, and surviving allocations transferred to persistent ownership. Multiple-open-document policy remains owner-gated; no singleton assumption is inferred. |
| **Producer / replay epoch** — ProducerSlot + ProducerEpoch + non-wrapping sequence floor | Exact producer/source owner; replay ledger is reconciled by Resource Coordinator | Reserve successor epoch, queue/replay window and completion/replay records while retaining old-epoch records and any old queue still reachable | The producer's serialized admission gate seals old-epoch submissions and makes the successor epoch authoritative for new submissions. This is not the platform callback fence. | Old-epoch new submissions and sequences below the compacted floor are rejected before mutation. Accepted old operations retain their canonical tuple and may complete/reconcile in the old namespace. | Reuse of the producer slot or its backing queue requires no-future-entry evidence, in-flight producer return, old-queue consumer disposition, closure of accepted operations/writers and retry closure. If the successor starts before old drain, old and new storage must remain distinct and separately reserved. |
| **Worker execution slot** — WorkerSlot + WorkerSlotGeneration + AttemptID | Selected executor/scheduler owner; operation owner retains side-effect-scope authority | Before dispatch, reserve the AttemptID, side-effect scope, permit/allocation identities and exact completion destination/writer capability | Dispatch acceptance commits the slot-to-attempt assignment and generation before the attempt can execute. A slot reassignment is a later, separate commit. | A late completion remains attached to its original AttemptID and destination. It cannot be relabelled as the current slot attempt. | Reassign the slot only after execution termination, external side-effect closure, exact writer fencing, terminal-result consumption/reconciliation and clearing of slot-local references. If the selected executor cannot prove these facts, retain/quarantine the slot. |
| **Completion destination** — CompletionDestinationID + DestinationGeneration | Resource Coordinator owns bounded destination accounting; attempt owner supplies the outcome | Reserve the destination and its failure/reconciliation path before dispatch; bind it to one AttemptID/WriterCapability | A successor destination generation is committed only after the old writer is fenced and its result is consumed/reconciled against that exact destination. | A stale/reused destination generation is rejected before current-ledger mutation. A late result is never redirected to the successor destination. | Destination storage may be reused after **both** WriterFenced and ResultConsumed/Reconciled hold for the exact old destination. Replay metadata may still need retention; destination reuse does not itself authorize replay compaction. |
| **Writer capability** — AttemptID + WriterGeneration | Exact attempt/executor owner | Grant one generation-bound write capability and bind it to the pre-reserved destination before dispatch | Grant becomes effective at the accepted dispatch record; revocation linearizes only when authoritative executor evidence closes that exact writer capability | A mismatched or stale fence closes nothing. A valid old fence closes only its AttemptID/WriterGeneration and cannot release a successor writer or destination. | Writer capability is never retargeted. A reusable writer slot requires proof that no further write can occur, plus the destination/result predicates where the destination is also reused. Cancellation, timeout, worker-done status and result visibility are insufficient. |
| **Resource / page** — ResourceID + ResourceGeneration; PageID + PageGeneration | Owning sample/state/recording/render domain; Resource Coordinator owns byte and record ledger | Reserve identity, byte extent, allocation record, permit and retirement credit before materialization or publication. Page rotation reserves the next writable-page identity before switching. | Resource authority changes at the owning publication/safe-point commit after expected old generation and retirement credit validate. A page becomes the active writable page at the recording owner's serialized page-rotation commit. | Old publication, disposal or release messages affect only the exact old ResourceID/PageID generation. An old page write is rejected after its writer/session generation is sealed. | Reuse of an address/page slot requires writer closure, all exact reader leases released, render/voice/callback/consumer references quiescent as applicable, retirement eligibility and confirmed non-RT disposal/reconciliation. Address equality is not identity. |
| **Reader lease** — LeaseID + ReaderGeneration, bound to exact SourceID/SourceGeneration, PageID/PageGeneration, range and watermark | Source/persistence reader owner; Resource Coordinator accounts the lease record and pinned-page union | Reserve the lease record and pin capacity before exposing the source/page range | Lease acquisition linearizes when the exact lease is committed and accounted **before** the reader can dereference/expose the range. Release linearizes when the owner records exact LeaseID/ReaderGeneration closure once. | A stale or duplicate release closes only the named old lease; it cannot decrement a successor page or another reader's lease. | Reuse of a lease record requires the reader to have stopped accessing the range and exact release to be reconciled. Physical page reuse additionally requires the final lease and all other page/consumer/reader predicates to close. |
| **Runtime / render generation** — RuntimeGeneration + RenderGeneration | Runtime/document owner prepares candidate; audio/render owner controls safe-point activation and retirement evidence | Prepare the complete candidate graph and bounded pools, reserve displaced-generation retirement and all required completion paths; keep the candidate hidden from the audio consumer | One audio safe-point swap validates the expected active generation and publishes the candidate as the generation used for subsequent render work | A stale structural command is rejected before swap. An already accepted publication result reconciles only against its original destination and retirement ticket. | Reuse of old render-pool storage requires audio-consumer drain, no active voice/grain/source references to the old generation, applicable reader/callback quiescence and completed non-RT retirement/disposal. |
| **Device callback registration / anchor / payload** — RegistrationID + RegistrationGeneration; stable AnchorID/Generation; Payload ResourceID/Generation | Device/registration owner controls external registration; callback-context owner controls local admission seal and payload lifetime | Reserve stable anchor, payload, bounded invocation/use and failure-retention capacity before external registration. Keep local callback admission sealed until the candidate is ready. | Local activation linearizes when the exact prepared registration generation is published Active at its admission gate after registration preparation. Teardown linearizes locally when that generation is sealed against new payload admission. Neither point asserts an OS-level callback fence. | A post-seal invocation is denied before payload dereference. A pre-seal admitted invocation completes against the old anchor/payload generation. Late teardown evidence closes only the exact registration. | Anchor/payload reuse requires platform-specific no-future-entry evidence, return of all admitted callbacks, applicable audio-consumer/source-reader drain, result reconciliation and non-RT disposal. Stop/unregister success or timeout alone is not sufficient. |
| **MIDI producer / queue topology** — ProducerSlot + ProducerEpoch; QueueSetID + QueueSetGeneration; endpoint identity | MIDI endpoint/producer owner controls ingress; queue consumer owns drain/disposition | Prepare successor queue set, producer epoch, anchors, in-flight/failure records and bounded queue capacity before enabling ingress | The serialized ingress/routing gate switches the authoritative QueueSetGeneration and accepted ProducerEpoch for new routing. Platform callback registration and producer quiescence remain separate. | Old events are rejected before successor routing. Events already accepted remain in the old queue and are consumed or explicitly rejected under that queue's identity. Endpoint name/channel alone never retags an event. | Old queue/producer storage is reusable only after no-future-entry, in-flight callback return and consumer disposition/drain, plus closure of any event-derived accepted operation. New topology may coexist only with separately reserved old-generation retention. |
| **Shutdown manifest / close scope** — RootID + RootGeneration; ShutdownGeneration; ManifestRevision; LedgerRevision | Application lifecycle owner builds intent; Resource Coordinator owns accepted-set/ledger validation; each domain supplies its own closure evidence | Reserve close-only destinations and build the exact accepted-set manifest, including child, writer, reader, callback, retirement, disposal and transfer identities | One serialized validate-and-seal gate compares the exact RootGeneration, ShutdownGeneration, ManifestRevision, LedgerRevision and accepted set; only this commit seals ordinary admission for that root. | Any stale revision or referenced generation withholds the seal. After seal, no new child is rebound into the manifest; late evidence may close only the exact listed obligation. | Manifest/close-scope records are reusable only after every entry is Satisfied, Released or validly Transferred, exact ledger reconciliation is complete and no unresolved callback/reader/writer/consumer/disposal obligation remains. This does not settle process-exit policy. |
| **Persistent disposal ownership** — ResourceID + ResourceGeneration; DisposalOperationID; TransferID; persistent-owner generation | Persistent-resource owner accepts the transfer; Resource Coordinator reconciles exact-once ledger ownership | Reserve persistent record, disposal attempt/result and failure/quarantine capacity before root close; bind one TransferID to the same ResourceID/Generation and source/destination owners | Ownership changes at the coordinator's validated transfer commit after the persistent destination has accepted the exact identity and capacity. OutcomeUnknown is reconciled using the same TransferID. | Old-root disposal results remain valid only for the same persistent ResourceID/Generation and DisposalOperationID. A root successor cannot absorb or replace the obligation. | Persistent disposal records and bytes remain charged beyond root close until readers/callbacks are quiescent, disposal is definitive, writer/result obligations are closed and ledger reconciliation completes. Root-local compaction cannot reclaim the persistent identity. |

## 3. Reuse-gate classes and non-substitution rules

The following gates are independent and must be represented as separate evidence, even if a future implementation stores several facts in one composite record:

| Gate | What it authorizes | What it does not authorize |
|---|---|---|
| Successor prepared | Attempt the namespace's authority commit | New work, old storage release or physical slot reuse |
| Authority commit | New work against the successor namespace | Dropping accepted predecessor work or releasing predecessor storage |
| Admission seal | No new ordinary work in the sealed predecessor namespace | No-future platform callback entry or termination of already accepted work |
| Producer/callback fence | No future producer/callback entry under the exact source/registration identity | Return of already admitted callbacks or queue/audio-consumer drain |
| In-flight/consumer/reader drain | The corresponding use class has stopped referencing its old object | Worker side-effect closure, result reconciliation or disposal |
| Writer fence | The exact attempt can no longer write to its destination | Result consumption, retry closure or replay compaction |
| Result reconciliation | The terminal outcome is accounted once | Writer fencing, producer retry closure or resource disposal |
| Retry closure / safe compaction watermark | Old replay identity is no longer needed for retries | Physical resource disposal or callback-anchor reclamation |
| Disposal completion | The exact allocation is definitively disposed and its byte charge can be released | Release of unrelated lease, queue, callback or replay records |

A single status such as Done, Stopped, Closed, Empty or TimedOut cannot stand in for multiple gates. A gate may be shared in a composite record only if each fact retains its own identity, revision, producer and release predicate.

## 4. Cross-namespace transaction ordering

A multi-domain operation may coordinate several namespaces, but there is no universal generation counter or implicit global fence. The minimum logical order is:

1. Identify every affected namespace and its owner; bind each to its parent Root/Operation and exact predecessor generation.
2. Reserve the successor state **and** the predecessor-retention capacity needed while old work drains. Reserve every completion, failure, retirement and transfer destination before crossing a side-effect boundary.
3. Prepare candidates without making them authoritative. External callback registrations remain locally gated; render candidates remain unpublished; successor queue sets remain unrouted.
4. Validate every expected predecessor generation, operation identity, reservation provenance and exact ledger/domain revision.
5. Commit each authority change at its owning linearization point. If product semantics require one coherent multi-domain boundary, the owning transaction must validate all participants before exposing that boundary; it must not claim platform-level atomicity that has not been evidenced.
6. Reject stale new work before ledger mutation. Continue accepted old work only against its original destinations and identities.
7. Close old obligations using their own producer, callback, worker, writer, consumer, reader, retry, reconciliation and disposal evidence.
8. Reclaim/reuse each physical record or allocation only when its own gate is true. Replay compaction remains a separate contiguous-prefix decision.

If the required old/new coexistence capacity is unavailable, the operation is rejected or remains safely blocked before activation. It is not made feasible by overwriting old-generation storage.

### 4.1 Product-policy boundaries

- Four-layer Global Freeze retains one logical transaction boundary and four exact participant/source identities. Mixed-result semantics remain owner-gated by AC-AUD-028; this matrix does not choose all-or-nothing or successful-subset behavior.
- DEC-025 continues to distinguish embedded unsaved recording buffers from external library references. A file commit does not imply runtime/page/reader release.
- DEC-042 Freeze snapshots remain immutable and independent from ongoing recording and source readers; generation rollover does not change Freeze behavior.
- Multiple-open-document policy remains open. Root identity rules work for one or more roots without assuming a particular count.
- DEC-043 keeps active engineering Standalone-only. DEC-004/026 approved AU/VST3 product scope is preserved, but host-specific generation and callback mappings remain deferred.

## 5. Namespace exhaustion and safe failure

- Generation and sequence values never wrap or alias an extant or retired identity.
- The owner must detect inability to issue a unique successor before accepting the operation that requires it.
- Exhaustion rejects/defer new work and preserves all old obligations and storage. It does not silently reset the namespace, compact an unresolved prefix or reuse an old token.
- A future namespace-reinitialization scheme would require a separately reviewed proof that no producer, retry, worker, callback, reader, persisted manifest or external reference can present an old identity. No such scheme is selected here.
- Unknown fence, ambiguous transfer, stale revision or missing capacity leaves the exact old identity charged and, where necessary, quarantined.

## 6. Planned deterministic fixtures — not executed

These fixtures complement RES-GEN and the domain-specific callback/shutdown suites. They add no formal acceptance IDs and do not authorize Phase 5 execution.

| Fixture | Requirement / decision linkage | Stimulus | Required observable / oracle |
|---|---|---|---|
| RES-RLG-01 | GS-PRS-001…009; IF-03/11 | Candidate root is prepared while predecessor remains current; commit sees a changed predecessor revision | Successor is not activated; predecessor remains authoritative; candidate remains owned for safe abort/disposal |
| RES-RLG-02 | GS-PRS-001…009; GS-NFR-005/008 | Old-root child arrives after successor root commit | Rejected before dispatch/permit/ledger mutation; no rebinding to successor |
| RES-RLG-03 | GS-NFR-001/005/008; IF-09 | Producer epoch rolls while an old producer invocation is in flight | New submissions use successor epoch; old invocation remains tied to old queue/destination and cannot mutate successor |
| RES-RLG-04 | GS-NFR-001/005/008; Q-T17 | Producer/queue slot is offered for reuse before no-future-entry and in-flight-return evidence | Reuse denied; old queue/anchor capacity remains charged or quarantined |
| RES-RLG-05 | GS-NFR-001/005/008; IF-03/11 | Worker slot is reassigned after task completion but before side-effect closure/writer fence | Reuse denied; old AttemptID and completion destination remain addressable |
| RES-RLG-06 | GS-NFR-001/005/008; IF-01/11 | Completion result is consumed but its writer is not fenced | Destination generation cannot advance or be reused |
| RES-RLG-07 | GS-NFR-001/005/008; IF-01/11 | Writer is fenced but its terminal result is not consumed/reconciled | Destination remains unavailable; writer closure alone does not free result storage |
| RES-RLG-08 | GS-NFR-005/008; IF-01/11 | Old WriterFence arrives with a destination/attempt generation that matches a successor slot but not the old attempt | Stale fence is rejected before ledger mutation; successor capacity is unchanged |
| RES-RLG-09 | DEC-025/042; GS-SMG-001…021; IF-06/07 | Page slot is offered for reuse while one exact reader lease remains | Reuse denied; old PageGeneration and pinned-page charge remain |
| RES-RLG-10 | GS-NFR-005/008; GS-SMG-001…021 | Duplicate old lease release arrives after page-slot reuse | Only old lease is idempotently closed; successor page and other leases are unchanged |
| RES-RLG-11 | GS-ARC-006/007; GS-SMG-001…021; IF-05 | Render safe-point swap commits while an old voice/grain still references the displaced generation | New render authority is current; old pool remains retained until exact consumer/reference retirement |
| RES-RLG-12 | GS-ARC-006/007; Q-T17; IF-05 | Device callback is externally registered while its local admission gate is still sealed | Callback cannot dereference candidate payload before local activation; no platform guarantee is inferred |
| RES-RLG-13 | GS-ARC-006/007; Q-T17; IF-05 | Local callback seal commits but external no-future-entry/in-flight-return evidence is missing | Anchor/payload reuse is denied; exact old context remains charged/quarantined |
| RES-RLG-14 | GS-MID-001…008; DEC-039; IF-09 | Queue-set switch occurs while old producer can still enqueue | Old events remain old-generation and are drained/rejected there; no successor routing or queue overwrite |
| RES-RLG-15 | GS-PRS-001…009; IF-03/11 | Shutdown manifest's RootGeneration, ManifestRevision or LedgerRevision changes before validate-and-seal | Seal is withheld; accepted set is revalidated without rebinding identities |
| RES-RLG-16 | DEC-025/042; GS-PRS-001…009; IF-11 | Root-local shutdown/compaction begins while persistent transfer is OutcomeUnknown | Same TransferID and ResourceID/Generation remain retained; root cannot report clean closure |
| RES-RLG-17 | GS-NFR-005/008; IF-03/11 | Generation/sequence reaches exhaustion while an old identity is still retained | New identity issuance fails closed; no wrap, alias, reset or old-slot reuse |
| RES-RLG-18 | GS-ARC-006/007; GS-NFR-001/005/008; Q-T17 | One namespace rolls over while another namespace's old fence is unresolved | Only the named namespace changes authority; unrelated old obligations remain charged and cannot be treated as fenced |

**Shared oracle:** namespace owner and stable identity; exact predecessor/successor generation; parent Root/Operation; reservation and ledger/domain revisions; prepare/commit result and linearization point; old-message class; exact old/new destination, writer, lease, queue, anchor, resource and manifest identities; independent fence/drain/reconciliation predicates; byte and non-byte deltas; quarantine/retention state; physical reuse decision.

All 18 fixtures are planned only. No tests, benchmark, hardware test, process-memory measurement or Phase 5 execution is claimed.

## 7. Traceability and decision consistency

| Requirement / decision family | Obligation made explicit | Planned fixtures |
|---|---|---|
| GS-PRS-001…009; DEC-025; IF-03/06/11/12 | Root/document authority, accepted child set, persistent transfer and shutdown seal use independent namespace commits and exact revisions | RES-RLG-01/02/15/16 |
| GS-NFR-001/005/008; IF-01/03/11 | Worker attempt, writer capability, completion destination and replay identity have separate linearization and reuse gates | RES-RLG-05…08/17 |
| GS-SMG-001…021; DEC-025/028/042; IF-05/06/07 | Resource/page publication, reader lease and render-generation retirement cannot reuse storage before exact old references close | RES-RLG-09…11 |
| GS-ARC-006/007; Q-T17; IF-05/07 | Registration admission seal, platform no-future-entry, in-flight callback return, consumer drain and anchor/payload disposal remain separate | RES-RLG-12/13/18 |
| GS-MID-001…008; DEC-039; IF-09 | Producer epoch and QueueSetGeneration switch at the ingress/routing gate; old queue drains independently | RES-RLG-03/04/14 |
| DEC-042; AC-AUD-028 | Four Freeze participant identities remain separate; no mixed-result policy is inferred | No new policy fixture |
| DEC-004/026/043 | AU/VST3 product scope remains approved; active work remains Standalone-only | No host fixture added |

This matrix adds no product requirement, formal acceptance ID, API/ABI, numeric maximum or owner decision. DECISIONS_LOG is not modified. The documentary readiness snapshot remains 7/66 and R1 acceptance/release-gate traceability remains 124/124; no gate is closed.

## 8. Open evidence and explicit non-decisions

- Q-T01/Q-T03: framework/licensing, supported macOS target and selected executor remain open.
- Q-T07: measured CPU, memory, voice/grain and finite concurrency maxima remain open.
- Q-T15: exact persistence/container/migration/durability evidence remains open.
- Q-T16: decoder workspace and complete process-memory envelope remain open.
- Q-T17: platform device/callback/producer no-future-entry and in-flight-return evidence remains open.
- AC-AUD-028: mixed-result Global Freeze policy remains an owner decision.
- Multiple-open-document policy remains an owner decision.
- Generation/sequence width, token encoding, namespace reinitialization, callback fence, worker fence, allocator, synchronization primitive, API and record ABI remain unselected.
- Process exit with an externally reachable unresolved callback anchor remains open.

No source code, DSP, Plugin Shell, UI, AU/VST3 host research/implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or PR merge is authorized or performed by this document.
