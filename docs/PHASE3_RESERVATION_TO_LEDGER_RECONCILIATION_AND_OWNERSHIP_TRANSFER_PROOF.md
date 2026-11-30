# Phase 3 Reservation-to-Ledger Reconciliation and Ownership Transfer Proof

**Version:** 0.1 — cross-lifecycle transfer contract (2026-11-29)  
**Status:** Proposed architecture contract; conditional proof only. No implementation, numeric capacity, token ABI, allocator, executor, queue, synchronization primitive or persistence format is approved.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 host engineering remains deferred.  
**Authority:** DEC-025/028/042/043; GS-NFR-001/005/008; GS-PRS-001…009; GS-SMG-001…021; IF-01/03/05/06/07/09/11.  
**Related contracts:** Resource Coordinator Admission Transaction Audit; Materialization Permit Lifecycle and Idempotent Accounting Audit; Reservation-Enforced Materialization Audit; Bounded Permit and Completion Record Capacity Proof; Shutdown Reservation Manifest and Pre-Seal Gate Contract; Threading and Ownership; Interface Contracts.

## 1. Finding and proof boundary

The existing contracts already require exact-once ledger reconciliation, pre-reserved destination capacity and persistent-owner transfer before a root reservation closes. They also define local permit, allocation, reader, callback, worker, retirement and disposal lifecycles.

The remaining cross-document risk is that the word *transfer* can describe several materially different operations:

- moving a physical allocation's accounting identity from a root-local owner to a persistent owner;
- converting a reserved permit envelope into a materialized allocation;
- changing an allocation's lifecycle state at publication or retirement;
- handing a completion result from its final writer to the coordinator;
- releasing a reader lease after quiescence;
- retaining an unresolved lifecycle in quarantine.

These operations do not have interchangeable evidence or accounting effects. In particular, a metadata-owner handoff must not create a second physical-byte charge, while a distinct destination record that coexists with the source record must consume its own non-byte capacity.

This document supplies one conditional reconciliation model and a transition matrix across those existing contracts. It does not prove finite numeric maxima, executor liveness, platform callback fences, process-exit safety or crash durability. It adds no product behavior, requirement ID or readiness-gate closure.

## 1.1 Cross-domain identity crosswalk

Use the [Cross-Domain Reservation Identity Propagation Audit](PHASE3_CROSS_DOMAIN_RESERVATION_IDENTITY_PROPAGATION_AUDIT.md) for the 14-boundary parent/generation map and terminology reconciliation. In particular, the writable result destination and the attempt's writer capability are separate identities; see §2.1 below.

## 2. Canonical identities and accounting dimensions

### 2.1 Identity tuple

Every ownership transition is bound to immutable identities, not addresses or reusable array slots:

| Identity | Purpose |
|---|---|
| `RootID + RootGeneration` | Parent transaction and stale-root rejection |
| `ReservationID + ReservationGeneration` | One bounded byte/non-byte reservation |
| `ResourceID + ResourceGeneration` | One physical allocation or independently owned resource |
| `OperationID + AttemptID` | One asynchronous operation and its single claimed attempt |
| `LeaseID + ReaderGeneration` | One reader's independent retention obligation |
| `CompletionDestinationID + DestinationGeneration` | One bounded writable terminal-result destination; reusable only after its exact writer is fenced and the result is consumed/reconciled |
| `AttemptID + WriterGeneration` | One attempt's writer capability for its assigned destination; fenced independently from destination identity |
| `TransferID` | Idempotency identity for one proposed owner handoff |
| `LedgerRevision` | Serialized accounting state against which a transition is validated |

The tuple is a logical contract, not a selected public ABI or concrete in-memory structure. Reusing an address, slot, sequence or object handle does not reuse a prior identity.

### 2.2 Keep accounting dimensions separate

For each physical `ResourceID`, its bytes are charged exactly once while reserved/materialized/active/retiring/quarantined/persistent. A state or owner change does not create another copy.

For each non-byte capacity class, every simultaneously live record/slot is charged independently. A destination record may be pre-reserved while the source record remains authoritative; both metadata slots count during that overlap unless a safe in-place record transfer is explicitly proven.

Reader leases, callback registrations/anchors, worker attempts, completion destinations, replay records, retirement tickets, disposal completions and manifest-control storage are distinct capacity dimensions. They are not aliases for physical bytes and cannot be silently coalesced.

Shared immutable payloads count once by physical allocation identity. A view/alias/lease is not another physical allocation; a copied payload, staging buffer or moving-reallocation workspace is.

### 2.3 Conservation invariants

For one root/category, the existing permit contract's conservation rule remains authoritative:

`Committed = UnissuedRootRemainder + InFlightPermitMaximum + LiveMaterializedAllocationBytes + OtherCommittedReservations`

A successful materialization converts the permit maximum into actual allocation bytes plus genuinely unused remainder; it does not add a second byte charge. An unknown result retains the full conservative charge.

For each non-byte capacity class `k`:

`Capacity_k = Free_k + Reserved_k + Live_k + RetiringOrQuarantined_k + Persistent_k`

Each live identity appears in exactly one owner/state term for that class, except that a separately reserved destination slot is counted as an additional slot while source and destination records coexist. The same physical bytes still appear only once.

A transfer is accounting-neutral for physical bytes. It may change the non-byte record count only at a proven in-place transition; otherwise source and destination record capacity coexist until commit/acknowledgement is reconciled.

## 3. Cross-lifecycle transition matrix

| Boundary | Required precondition and evidence | Ledger effect | Release/next-owner rule |
|---|---|---|---|
| Root reservation → child operation | Root generation valid; child identity and any incremental physical/non-byte demand admitted atomically | Child inherits covered root capacity; only distinct incremental claims add charge | Child closes only after its own writer/result/reader/permit obligations reconcile |
| Root reservation → materialization permit | Permit, allocation-record and terminal-completion capacity reserved before issue | Permit maximum is a sub-allocation of the root envelope; no second byte pool | Unissued root remainder remains unavailable to unrelated work |
| Issued permit → claimed attempt | Exact one-time claim; immutable attempt/allocation identity; writer destination already reserved | Permit maximum remains charged; attempt and completion records remain charged | Cancellation cannot revoke a claimed permit |
| Claimed attempt → materialized allocation | Authoritative same-generation result, exact allocation identity, actual extent within maximum, result consumed/reconciled | Replace permit maximum with actual allocation bytes; return only unused extent once; allocation record becomes live | Allocation enters Candidate/Prepared ownership and remains charged |
| Claimed attempt → OutcomeUnknown | No authoritative no-allocation or materialization result | Retain full permit maximum and all required attempt/result records | No retry, release or publication until same-identity reconciliation |
| Candidate → Active | Complete payload and generation accepted at the defined publication boundary | Same `ResourceID` and physical-byte charge; lifecycle owner/state changes only | Publication does not release the allocation or any reader lease |
| Active → Retiring | Retirement/handoff credit was reserved before publication could displace the old generation | Same allocation bytes remain charged; retirement record is charged | Readers, callbacks, serializers and consumers release independently |
| Retiring → DisposalPending | Exact retirement predicate true; disposal attempt and terminal completion capacity reserved before dispatch | Allocation remains charged; disposal/collector records are charged | No dispatch without a bounded result destination |
| DisposalPending → Released | Final writer fenced, result consumed, disposal outcome authoritative, no reader/consumer/side-effect remains | Physical bytes and associated capacity are released exactly once | Duplicate/stale disposal evidence cannot decrement a later generation |
| Root-local allocation → Persistent owner | Destination persistent allocation/disposal identity and completion capacity reserved; exact `ResourceID` and generation match | One serialized owner handoff; physical bytes remain charged once; root-local ownership ends only at commit | Persistent owner retains bytes/identity until confirmed disposal |
| Reader lease → Released | Exact reader generation proves no further access; lease owner reports terminal release | Lease/retention capacity decremented once; physical allocation charge is unchanged unless allocation itself separately becomes releasable | A reader lease is not absorbed into an allocation transfer |
| Callback registration/anchor → Retired | External no-future-entry and all admitted callback invocations returned; applicable payload/consumer/reader drains complete | Anchor/registration record may release; payload allocation follows its own lifecycle | Stop/unregister/disconnect success alone is not sufficient |
| Worker completion destination → Reusable | Exact final writer fenced and coordinator has consumed/reconciled the terminal result | Completion slot becomes free once; allocation/permit charge follows its separate state | Producer retry closure is additionally required before replay compaction |
| Live lifecycle → Quarantined | Failure/unknown evidence; same lifecycle record spans quarantine, or a quarantine slot was pre-reserved | All unresolved bytes and non-byte charges remain; no success/release credit | Late evidence may advance only the same immutable identity |
| Manifest obligation → Reconciled | Every entry is Satisfied, Released or validly Transferred; no unresolved child/writer/reader/permit/replay/retirement/disposal/result remains | Manifest status changes; the manifest is a projection, not a second resource ledger | Clean shutdown still requires all domain-owner predicates |

## 4. Ownership-transfer protocol

A transfer of an existing resource is a serialized, generation-bound protocol. It is not a pointer assignment and not a second allocation.

### 4.1 Prepare

The source owner names the exact `ResourceID`, generation, current owner and source reservation. The destination owner reserves its required non-byte record/slot and any persistent disposal/completion capacity before accepting the handoff.

The source remains authoritative and fully charged. Physical bytes are not charged twice. If source and destination metadata records must coexist, both record slots are charged.

### 4.2 Validate

The coordinator verifies:

- source owner and destination owner are valid for the same immutable resource generation;
- the transfer ID has not been used with conflicting fields;
- the source reservation still covers the resource and has not already transferred/released;
- destination record and future disposal/completion capacity are reserved;
- the transfer does not include an unquiesced reader, callback, worker writer or side effect that belongs to a separate lifecycle;
- the current ledger revision and all referenced reservation identities are still current.

A missing maximum, stale generation, conflicting transfer ID or unresolved source obligation blocks the handoff.

### 4.3 Commit

At one serialized linearization point, the coordinator records the same resource identity under the destination owner, marks the source ownership as Transferred, and preserves the single physical-byte charge.

The source root may release only the source-local reservation/record that is proven no longer needed after commit. The destination's persistent allocation/disposal identity remains charged until its own terminal disposal.

A record may be transferred in place only if its storage lifetime, capacity class and ownership semantics safely span both states and no observer requires both records to coexist. Otherwise the destination slot is separately reserved before commit.

### 4.4 Acknowledge and recover

The transfer result is idempotent by `TransferID`. A repeated identical request returns the recorded outcome; conflicting reuse is rejected before ledger mutation.

If the caller cannot determine whether commit occurred, the state is `OutcomeUnknown`: preserve the conservative source/destination record capacity and the one physical-byte charge, quarantine the handoff, and query/reconcile the same `TransferID`. Do not issue a new transfer ID, free either owner or repeat the physical-byte charge.

Before commit, an explicit abort may release only the destination's unused reservation; the source remains authoritative. After commit, reversal requires a new ordinary transfer with its own identity and evidence. A timeout is not proof that commit failed.

## 5. Class-specific non-substitution rules

- **Permit vs allocation:** a permit authorizes materialization; it is not the materialized allocation. The permit record may become terminal while the allocation record continues.
- **Allocation vs reader lease:** allocation bytes and reader retention are separate. Releasing a lease does not free bytes; transferring allocation ownership does not prove readers have stopped.
- **Callback anchor vs payload:** an externally reachable dispatch anchor and its payload have separate reclamation predicates. Payload ownership cannot be transferred/released while a callback may dereference it.
- **Worker attempt vs completion destination:** execution termination, side-effect closure, writer fencing, result consumption and producer retry closure remain separate facts.
- **Retirement ticket vs disposal completion:** eligibility to retire is not proof of disposal. Disposal completion capacity is reserved before dispatch.
- **Quarantine vs release:** quarantine preserves obligations and charges; it is not a terminal state or a new unbounded pool.
- **Manifest vs ledger:** the shutdown manifest references canonical reservations and owner evidence; it does not duplicate their bytes or capacity.

## 6. Root-close and clean-shutdown conditions

A root may close only when:

1. ordinary admission is sealed for the exact root/shutdown generation through the atomic pre-seal gate;
2. the accepted root/child/attempt/writer set is frozen and every accepted operation is terminally reconciled;
3. every claimed permit has a definitive outcome and no child can issue or extend new work;
4. every live allocation that outlives the root has a committed persistent-owner/disposal identity and bounded completion path;
5. every reader lease, callback anchor/payload obligation, worker writer, replay result, retirement ticket and disposal result is released or validly transferred under its own predicate;
6. all source and destination record slots are reconciled exactly once, with no unknown transfer outcome;
7. the root's remaining unissued reservation is released only after the coordinator proves no permitted child/extension can still consume it.

`CleanShutdownEligible` additionally requires the application lifecycle coordinator to receive all applicable domain-owner terminal evidence. An empty queue, zero worker snapshot, timeout, manifest-only status or root-record deletion is insufficient.

## 7. Failure and accounting matrix

| Failure | Required disposition |
|---|---|
| Destination capacity unavailable before transfer | Reject/defer before ownership changes; source remains authoritative |
| Source/destination generation mismatch | Reject before ledger mutation; preserve existing charges |
| Duplicate identical transfer | Return recorded outcome; no second charge/decrement |
| Conflicting transfer ID reuse | Reject/quarantine; preserve conservative accounting |
| Commit acknowledgement lost | OutcomeUnknown; retain both required metadata slots and one physical-byte charge until same-ID reconciliation |
| Root close races with transfer | Serialize; either transfer commits before close validation or root close remains blocked |
| Reader/Callback still active | Block allocation release; retain its independent lease/anchor/payload charge |
| Disposal result unknown | Keep allocation and completion capacity charged; no timeout release |
| Quarantine record pool full | Reject/defer before crossing the operation boundary; no fallback allocation |
| Stale completion from prior generation | Reject before ledger mutation; cannot affect a reused slot/address |

## 8. Planned deterministic fixtures — not executed

These fixtures add no formal R1 acceptance IDs and are not authorization to execute Phase 5.

| Fixture | Scenario | Required oracle |
|---|---|---|
| RES-XFER-01 | Permit maximum converts to a smaller materialized allocation | Actual bytes plus returned unused extent equal the original maximum; no second byte charge |
| RES-XFER-02 | Same materialization result is delivered twice | One allocation identity and one ledger mutation |
| RES-XFER-03 | Conflicting actual extent arrives for the same attempt | Conservative charge retained; no publication or last-writer-wins |
| RES-XFER-04 | Candidate publishes as Active | Same allocation identity/bytes; no duplicate physical charge |
| RES-XFER-05 | Publication displaces an old generation without retirement credit | Publication is rejected before swap; old generation remains authoritative |
| RES-XFER-06 | Reader lease remains while allocation owner changes | Lease remains independently charged; allocation bytes are charged once |
| RES-XFER-07 | Disposal is requested without a reserved terminal destination | Dispatch is rejected; allocation remains charged |
| RES-XFER-08 | Root closes while a live allocation lacks persistent-owner capacity | Root close is blocked; source root remains owner |
| RES-XFER-09 | Root close races with a persistent-owner transfer | Serialized outcome: transfer commits first or root close remains blocked |
| RES-XFER-10 | Transfer commit succeeds but acknowledgement is lost | Same TransferID reconciles OutcomeUnknown; no second transfer or byte charge |
| RES-XFER-11 | Old-generation transfer/completion arrives after slot reuse | Rejected before ledger mutation; new generation remains unchanged |
| RES-XFER-12 | Source and destination records coexist during handoff | Both non-byte slots are charged; physical allocation bytes are charged once |
| RES-XFER-13 | Callback anchor is incorrectly treated as an allocation lease | Anchor/payload/reader predicates remain separate; no premature release |
| RES-XFER-14 | Quarantine begins during a partially prepared transfer | Same-generation obligations and all unresolved charges remain; clean shutdown is denied |

Shared oracle: immutable resource/root/transfer/attempt/lease/completion identities, generation, source/destination owner, reservation provenance, ledger revision, physical extent, non-byte slot class, predecessor evidence and exact-once transition count. Assert byte conservation, per-class record conservation, no stale-generation mutation, no timeout release, no callback/RT ledger access and no clean shutdown with unresolved obligations.

## 9. Traceability and decision consistency

| Requirement / decision | Contract contribution | Planned fixtures |
|---|---|---|
| GS-NFR-001/005/008; IF-01/03/11 | Serialized exact-once ledger transitions, stale identity rejection and bounded destination records | RES-XFER-01…05, 09…12 |
| GS-SMG-001…021; DEC-028/042; IF-05/06/07 | Allocation, reader, recording/Freeze and retirement identities remain independently charged | RES-XFER-04…07, 13 |
| GS-PRS-001…009; DEC-025; IF-03/06/11 | Root-close and persistent-owner handoff preserve unsaved state/allocation obligations | RES-XFER-08…11, 14 |
| DEC-043 | Active work remains Standalone-only; no AU/VST3 host transfer contract is added | No host fixture |

This is a refinement of existing requirement mappings. It creates no new product behavior, formal acceptance ID, numeric capacity or readiness-gate closure.

## 10. Open evidence and explicit non-decisions

- Concrete reservation/record layouts, transfer-token ABI, revision/digest representation and synchronization primitive remain open under Q-T01/Q-T03.
- All byte and non-byte maxima remain OPEN; this conditional conservation model is not a finite-capacity or liveness proof.
- Q-T07 measured CPU/memory/grain capacity is not authorized here.
- Q-T15 persistence format/durability and recovery semantics remain open; this document does not claim crash-atomic transfer across process failure.
- Q-T16 decoder-private workspace and Q-T17 device callback fencing remain open.
- AC-AUD-028 and multiple-open-document policy remain owner-gated. No successful-subset/all-or-nothing Freeze policy or document-concurrency maximum is inferred.
- AU/VST3 host engineering remains deferred under DEC-043; product format scope under DEC-004/026 is unchanged.

DEC-025/028/042/043 and `DECISIONS_LOG.md` remain unchanged. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124 pending independent re-audit. No gate is closed.

No source code, DSP, Plugin Shell, UI, AU/VST3 host research/implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or PR merge was performed.
