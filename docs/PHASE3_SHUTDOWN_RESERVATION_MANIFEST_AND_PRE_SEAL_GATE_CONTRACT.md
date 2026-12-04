# Phase 3 Shutdown Reservation Manifest and Pre-Seal Gate Contract

**Version:** 0.1 — proposed Standalone control-plane contract (2026-11-29)  
**Status:** Proposed; requires architecture/evidence review. No implementation, public status ABI, numeric capacity or process-exit policy is approved.  
**Execution scope:** macOS Standalone only under DEC-043. AU/VST3 host shutdown behavior remains deferred.  
**Authority:** DEC-025/028/039/040/042/043; GS-ARC-006/007; GS-MID-001…008; GS-PRS-001…009; GS-SMG-001…021; GS-NFR-001/005/008; IF-01/03/05/06/07/09/11.  
**Normative dependencies:** [Close-Scope Capacity Inventory and Pre-Reservation Proof](PHASE3_CLOSE_SCOPE_CAPACITY_INVENTORY_AND_PRE_RESERVATION_PROOF.md), [Standalone Shutdown Dependency Graph](PHASE3_STANDALONE_SHUTDOWN_DEPENDENCY_GRAPH_AND_STATUS_PROPAGATION.md), [Resource Coordinator Admission Transaction Audit](PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md), and [Threading and Ownership](THREADING_AND_OWNERSHIP_SPECIFICATION.md).

## 1. Finding and proof boundary

The close-scope inventory defines *what* must already be reserved before shutdown crosses SD-02. The remaining gap is a canonical, generation-bound record and a race-free gate that proves those reservations still exist at the exact point ordinary admission is sealed.

This document defines a **Shutdown Reservation Manifest (SRM)** as a read-only inventory of already-owned capacity identities plus explicitly incremental close-only reservations. It is not a second ledger, a new source of capacity, or permission to allocate after the seal.

The contract is conditional on the existing Resource Coordinator being the serialized non-real-time admission authority. It does not select a lock, queue, atomic primitive, persistence encoding, hash algorithm, executor, API or UI behavior. It does not assign numeric maxima or prove liveness.

## 2. Manifest identity and storage ownership

One manifest is scoped to one exact closing document/runtime root:

`SRM_ID = (shutdown_id, root_id, root_generation, manifest_generation)`

- `shutdown_id` identifies the idempotent shutdown attempt.
- `root_id/root_generation` identify the document/runtime whose accepted work and resources are being closed.
- `manifest_generation` is monotonic and non-reused for that root; wrap/reuse is not permitted.
- Repeated intent for the same shutdown/root generation resolves to the same manifest identity. A different root generation cannot mutate or inherit its entries.

Manifest storage must itself be covered by the existing root/control reservation before the root becomes externally active. It may be represented inside an existing root control record or by a separately pre-reserved bounded record; no physical layout is selected. It must not be allocated for the first time after SD-02. The simultaneous-root maximum remains `N_close_roots = OPEN`.

The manifest is a projection of ownership and reservation provenance. It must reference canonical ledger identities rather than copy or double-charge their capacity.

## 3. Required manifest contents

### 3.1 Header

Each manifest contains:

| Field | Required meaning |
|---|---|
| `schema_version` | Version of the documentary manifest contract |
| `manifest_id` | Immutable SRM identity above |
| `root_generation` | Exact document/runtime generation |
| `accepted_set_revision` | Revision of the frozen candidate accepted-work inventory |
| `ledger_revision` | Resource Coordinator accounting revision observed during validation |
| `intent_branch` | Explicit Save, Discard, Cancel or Unresolved state; no branch is inferred |
| `policy_refs` | Applicable approved decisions and unresolved owner gates |
| `manifest_state` | Prepared, Validated, Sealed, Draining, Reconciled, Blocked or Quarantined |
| `owner_status_refs` | References to domain-owned evidence/status, not coordinator-manufactured facts |

The exact serialized representation and digest/signature mechanism remain open.

### 3.2 Obligation entry

Every accepted task, exposed source, reader, capture/persistence action, publication, retirement, disposal or persistent-owner transfer that can remain live across shutdown is represented by an obligation entry.

| Field | Required meaning |
|---|---|
| `obligation_id` | Stable identity within the manifest |
| `domain_owner` | Component that can prove the terminal predicate |
| `shutdown_node` | Applicable SD-00…SD-16 node/boundary |
| `resource_identity/generation` | Exact resource identity; address/slot reuse is not identity |
| `obligation_kind` | Job, final writer, callback anchor, queue consumer, reader lease, capture, persistence, retirement, disposal, quarantine or transfer |
| `capacity_dimension` | Canonical pool/dimension, including bytes where applicable |
| `reservation_refs` | Existing ledger reservation identities that cover the obligation |
| `coverage_class` | Existing root/job/registration/reader/publication reservation, close-only incremental reservation, or proven in-place identity transfer |
| `reserved_extent` | Units/bytes already committed to this exact identity |
| `required_extent` | Maximum units/bytes required by the declared path |
| `overlap_set_ref` | Feasible simultaneous-live set used for the capacity inequality |
| `predecessor_ids` | Required evidence/obligation predecessors |
| `terminal_predicate` | Exact owner-reported condition that closes the obligation |
| `failure_retention` | Existing record or pre-reserved quarantine identity that retains charges on failure/unknown outcome |
| `evidence_ref` | Generation-bound evidence reference; no result is inferred from timeout or queue emptiness |
| `entry_state` | Reserved, Pending, Satisfied, Transferred, Quarantined or Released |

### 3.3 Accepted-work and closure inventories

The manifest contains two related but distinct inventories:

1. **Accepted-set inventory:** every admitted root/child, job/attempt, permit claim, replay identity, nested side-effect scope and final writer that existed at the accepted-set revision. Each is linked to its original reservation and completion destination. The manifest cannot silently omit a child or re-admit it as close-only work.
2. **Reachable-closure inventory:** every already-exposed callback/source registration, reader, recorder, Freeze participant, Save/persistence root, published generation, retirement/disposal path and persistent-owner transfer that may need action after the seal. It includes the required failure/quarantine disposition for each boundary.

The two inventories must not be collapsed: accepted work retains its original reservations, while only genuinely incremental teardown jobs/results use close-only reservations.

## 4. Coverage and accounting rules

1. Each canonical capacity identity is charged once at a time. An entry references the existing reservation; it does not create another charge.
2. A lifecycle record may cover multiple sequential states only when the same immutable identity remains alive and no second observer needs a simultaneous record.
3. If producer, consumer, collector or coordinator records coexist, each distinct record is represented and charged.
4. Physical bytes are deduplicated only by the same immutable allocation identity. Reader leases, completion records and retirement tickets remain independent non-byte dimensions.
5. `reserved_extent >= required_extent` must hold for each entry and for every feasible simultaneous-live overlap set, not merely for an average or one shutdown path.
6. A missing, expired, transferred-away, quarantined or generation-mismatched reservation does not count as available capacity.
7. An obligation with unknown maximum or an unbounded reachable child path cannot pass the gate. It remains OPEN and blocks the relevant boundary.
8. Close-only reservations are a subset of existing global pools. They cannot be added to a second spendable budget or borrowed by ordinary admission after the seal.

## 5. Pre-seal gate protocol

### 5.1 Build and validate

The non-RT lifecycle coordinator requests a manifest for the exact root generation. Resource Coordinator builds it from the accepted-set revision, live reservation identities and domain-owner closure reports. Building the manifest must not allocate new teardown capacity or manufacture a callback fence, reader release, worker termination, Freeze outcome or disposal result.

Validation fails if any of the following is true:

- the root, shutdown or manifest generation is stale, reused or inconsistent;
- an accepted root/child/attempt/writer is absent, duplicated or has no original reservation/result path;
- an exposed registration, reader, recorder, Freeze/Save operation, publication or live allocation has no declared closure path;
- a required capacity identity is absent, exhausted, already committed elsewhere or generation-mismatched;
- the same reservation is charged twice without a proven in-place transfer;
- any feasible overlap inequality is deficient;
- a failure path lacks existing lifecycle retention or pre-reserved quarantine capacity;
- an owner-gated product/persistence policy is needed to enumerate the closure path but has not been decided;
- the accepted-set or ledger revision changed during preparation.

### 5.2 Atomic validate-and-seal

A separate `validate()` followed later by `seal()` is unsafe: admission or reservation state could change between the two operations.

The required abstract operation is one serialized, linearizable Resource Coordinator transition:

1. verify the exact root/shutdown/manifest identity;
2. verify the accepted-set revision and every reservation reference against the current ledger revision;
3. verify all obligation and overlap inequalities;
4. verify the explicit Save/Discard/Cancel branch and all required owner-gate predicates;
5. freeze the accepted set and close ordinary admission for that root generation at the same linearization point;
6. publish `Sealed` with the exact revisions and evidence references used.

If any relevant revision changes before the linearization point, validation is repeated before sealing. If capacity or evidence is missing, the transition returns Blocked/Deferred and **does not seal**. The current valid runtime and all existing reservations remain authoritative. No late reservation, fallback allocation or post-seal repair is allowed.

The abstract atomicity requirement does not choose a mutex, actor, command queue, CAS loop or other implementation primitive.

### 5.3 Explicit user-intent and owner gates

- `Cancel` before SD-02 leaves ordinary admission unsealed and the active generation authoritative, consistent with the existing shutdown graph.
- `Save` requires the exact snapshot/staging/reader/worker/completion envelope before SD-02. A serializer start or success flag does not replace verified commit evidence.
- `Discard` must be explicit and bound to the exact root generation; the manifest cannot infer it from failure or timeout.
- A pending global Freeze retains the four participant identities and the unresolved AC-AUD-028 policy reference. The manifest must not choose successful-subset or all-or-nothing semantics. If the closure cannot be represented without that owner decision, the relevant pre-seal gate remains Blocked.
- No post-seal Cancel/reopen behavior or process-exit policy is introduced here.

## 6. Post-seal immutability and reconciliation

After `Sealed`, the manifest header, accepted-set inventory, closure inventory, reservation references and required extents are immutable. Only monotonic evidence and entry-state transitions for the same identities may advance.

An unexpected post-seal child/side effect is not appended as if it had been pre-reserved. The owning existing lifecycle record retains the unexpected obligation and its charges; the root is marked Blocked/Quarantined and cannot become clean. If no safe existing record can represent it, the pre-reserved failure-retention rule must already cover it; no new record may be allocated on RT or improvised after the seal.

Reconciliation is exact-once:

- Satisfied entries retain their reservation until the owning release/transfer predicate is actually true.
- Transferred entries identify the destination persistent owner and its pre-reserved identity/completion path before the source root releases its charge.
- Quarantined entries retain the last confirmed evidence and every unresolved byte/non-byte charge.
- Duplicate/stale evidence is rejected before ledger mutation.
- `Reconciled` requires every entry to be Satisfied, Released or validly Transferred with no unresolved writer, reader, callback, child, permit, replay, retirement, disposal or completion destination.
- `CleanShutdownEligible` additionally requires the aggregate shutdown graph's owner predicates and exact ledger reconciliation. A task-queue-empty snapshot is insufficient.

## 7. Status ownership

| Status/evidence | Owner |
|---|---|
| Manifest identity, accepted-set revision, reservation provenance, capacity comparison and ledger reconciliation | Resource Coordinator |
| Save/Discard/Cancel intent and document generation | Document/application lifecycle owner |
| Audio/MIDI/device source stop, no-future-entry and callback return | Exact source/registration owner |
| Audio/MIDI consumer drain and queue disposition | Consumer owner |
| Recording watermark and Freeze participant terminal outcomes | Recorder/Freeze owners |
| Save snapshot, required payload integrity, commit and reader release | Persistence owner |
| Worker termination, side-effect closure, final-writer fence and result consumption | Executor/operation owner |
| Retirement eligibility and disposal result | Domain owner/retirement collector |
| Aggregate shutdown disposition | Application lifecycle coordinator, derived only from owner evidence |

Resource Coordinator can report missing reservations or accounting mismatch; it cannot assert another owner's terminal predicate.

## 8. Planned deterministic fixtures — not executed

These fixtures are design-only. They add no formal R1 acceptance IDs and are not authorization to run Phase 5.

| Fixture | Scenario | Required oracle |
|---|---|---|
| RES-MAN-01 | Repeated shutdown intent for the same root generation | Same SRM identity and reservation references; no duplicate manifest slot, root close or ledger decrement |
| RES-MAN-02 | One accepted child/attempt/final writer is omitted | Accepted-set comparison fails; SD-02 does not seal |
| RES-MAN-03 | One reservation reference appears in two simultaneous obligations | Duplicate charge is rejected unless the exact in-place identity-transfer proof applies |
| RES-MAN-04 | Ledger/accepted-set revision changes between build and seal | Atomic gate detects stale revision and revalidates before sealing; no TOCTOU window |
| RES-MAN-05 | Close-only job/result/quarantine capacity is saturated | Earliest responsible pre-seal boundary is blocked; no fallback allocation or unbounded bypass |
| RES-MAN-06 | Save is selected but staging/reader/serializer/result reservation is missing | Manifest is Blocked; no SD-02 seal and no implicit Discard |
| RES-MAN-07 | Callback registration lacks anchor, in-flight or failure-retention capacity | Registration/activation is rejected before external visibility |
| RES-MAN-08 | Published generation lacks retirement/disposal completion provenance | Publication gate fails before swap; shutdown cannot manufacture a ticket |
| RES-MAN-09 | Pending global Freeze needs the unresolved AC-AUD-028 policy | No mixed-result semantics are inferred; dependent gate remains Blocked |
| RES-MAN-10 | Unexpected nested work appears after SD-02 | No new child is admitted; existing owner record retains/quarantines it and clean status is denied |
| RES-MAN-11 | One domain completes while another is quarantined | Completed domain reconciles once; aggregate remains non-clean with exact unresolved charges |
| RES-MAN-12 | Duplicate or stale owner evidence is replayed | Exact-once reconciliation; stale generation cannot release or mutate a newer reservation |

Shared oracle: exact shutdown/root/manifest/resource identity, generation, accepted-set and ledger revisions, owner, reservation provenance, feasible overlap set, required/reserved extent, predecessor evidence and unresolved charges. Assert atomic validate-and-seal, no double charging, no post-seal allocation/child admission, no implicit user-intent change, no timeout-based release and no clean status while any required entry is pending/quarantined.

## 9. Traceability and decision consistency

| Requirement / decision family | Manifest responsibility | Planned fixtures |
|---|---|---|
| GS-NFR-001/005/008; IF-01/03/11 | Complete accepted-set inventory, atomic seal, exact-once capacity/accounting and stale-revision rejection | RES-MAN-01…05, RES-MAN-10/12 |
| GS-ARC-006/007; GS-MID-001…008; IF-07/09 | Registration/anchor/consumer/quarantine provenance before external activation | RES-MAN-07 |
| GS-SMG-007…021; DEC-042; IF-05/06/07 | Recording/Freeze participant and reader closure, without inferring AC-AUD-028 | RES-MAN-09/11 |
| GS-PRS-001…009; DEC-025; IF-03/06/11 | Explicit Save/Discard/Cancel branch, snapshot/staging/commit and root-generation identity | RES-MAN-01/02/06/10 |
| GS-ARC-006/007; GS-NFR-001/008 | Pre-publication retirement and pre-dispatch disposal reservation provenance | RES-MAN-03/08 |
| DEC-043 | Standalone-only active work; no AU/VST3 host shutdown contract | No host fixture added |

This refines existing R1 architecture mappings. It adds no requirement, acceptance ID or readiness-gate closure.

## 10. Open evidence and explicit non-decisions

- `N_close_roots`, all per-domain maxima, overlap-set maxima and close-only record/byte extents remain OPEN.
- The accepted-set and ledger revision representation is not implemented; no serialization/digest algorithm or public manifest ABI is selected.
- Framework, executor, queue, allocator, synchronization primitive and exact atomic implementation remain open under Q-T01/Q-T03.
- Q-T07 measured CPU/memory/grain capacity is not authorized by this document.
- Q-T15 container/codec/migration/durability, Q-T16 decoder workspace and Q-T17 device callback fence remain open.
- AC-AUD-028 and multiple-open-document policy remain owner-gated.
- Process-exit behavior with an externally reachable unresolved callback anchor remains open.

DEC-025/028/039/040/042/043 and `DECISIONS_LOG.md` are unchanged. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124 until independently re-audited. No gate is closed.

No source code, DSP, Plugin Shell, UI, AU/VST3 host work, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or PR merge is authorized or performed.


## 11. Generation rollover interaction — 2026-11-30

Companion proof: [Generation Rollover and Stale-Message Rejection Proof](PHASE3_GENERATION_ROLLOVER_AND_STALE_MESSAGE_REJECTION_PROOF.md).

- The manifest records exact RootID/RootGeneration, ShutdownGeneration, accepted canonical operation identities, ManifestRevision and LedgerRevision. It is not rebound when any referenced generation or revision changes.
- A successor root or runtime does not satisfy old-root shutdown obligations. Late old completions, leases, callback anchors and disposal identities remain attached to their original owners until reconciled or explicitly transferred.
- Persistent ResourceID/Generation and DisposalOperationID must be transferred to the persistent namespace before root-local replay compaction; the same TransferID is used for ambiguous acknowledgement.
- The validate-and-seal point remains atomic. A stale predecessor/manifest/ledger revision withholds the seal; no check-then-seal gap or post-seal replacement identity is allowed.
- An unresolved externally reachable callback anchor remains an explicit process-exit evidence/policy gate.

RES-GEN-14/16 complement RES-MAN fixtures; both sets are planned only. No process-exit policy or callback API guarantee is inferred.

## 12. Per-namespace rollover and persistent-close identity — 2026-11-30
The [Per-Namespace Rollover Linearization and Reuse-Gate Matrix](PHASE3_PER_NAMESPACE_ROLLOVER_LINEARIZATION_AND_REUSE_GATE_MATRIX.md) refines the shutdown manifest and persistent transfer gates.

- The root's validate-and-seal commit is the authority point for closing new root admission; it does not close worker, producer, callback, reader or disposal namespaces by implication.
- ManifestRevision and LedgerRevision are revalidated with RootGeneration and the exact accepted set. A stale snapshot withholds the seal and cannot rebind entries.
- Every late old result/release closes only its exact listed identity. Persistent ResourceID/Generation and DisposalOperationID transfer under the same pre-reserved TransferID before root-local replay compaction.
- Manifest/close-scope record reuse waits for every entry to be Satisfied, Released or validly Transferred, with exact ledger reconciliation and no unresolved old-generation obligations.
- An externally reachable callback anchor with missing no-future-entry or in-flight-return evidence remains an explicit process-exit policy/evidence gate.

RES-RLG-15/16 complement RES-MAN and RES-GEN fixtures. No process-exit policy, callback fence or new close-scope pool is selected.
