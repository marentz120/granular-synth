# Phase 3 Admission Contract Dependency & Interface Specification

**Version:** 0.1 — Standalone admission contract decomposition (2026-12-01)  
**Status:** Proposed engineering specification; not an approved public API/ABI or implementation authorization.  
**Scope:** macOS Standalone under DEC-043. AU/VST3 adapter-specific admission remains deferred; shared-engine concepts are recorded only where they do not depend on host SDK behavior.

## 1. Purpose and authority

This document turns the existing PRE-BND-01…14 boundary inventory and IF-01…IF-12 cross-module contracts into a dependency-ordered contract model. It does not introduce a new product decision, numeric capacity, allocator, queue primitive, executor, synchronization primitive or C++ signature.

Authority order:
1. Approved product decisions in `DECISIONS_LOG.md` and `R1_PRODUCT_SPECIFICATION.md`.
2. Existing domain contracts and their owner-specific lifecycle proofs.
3. This document as a cross-domain decomposition proposal.
4. Candidate symbol names, examples and planned fixtures remain non-normative until separately reviewed.

The Resource Coordinator is the sole shared reservation/ledger authority. It does not become the semantic owner of sample, device, MIDI, persistence, render or shutdown behavior. Each domain remains responsible for its local pre-boundary admission and its own evidence/release predicates.

## 2. Contract dependency graph

The required order for a root transaction is:

1. **Identity established** — root generation, operation identity and domain namespace are valid and non-reusable while obligations remain.
2. **Root envelope admitted** — the coordinator atomically reserves the complete feasible root/child overlap envelope, including abort/recovery and terminal paths.
3. **Child capability issued** — a child operation receives a generation-bound, single-use capability/permit from the root envelope; this transfers/partitions an existing charge and does not charge the same bytes twice.
4. **Local admission accepted** — the domain validates its own state, ownership, destination capacity and preconditions before its first externally observable side effect.
5. **Side effect begins** — materialization, publication, callback exposure, file transfer or other irreversible/externally visible work may begin only after steps 1–4.
6. **Outcome reconciled** — success, definitive failure or OutcomeUnknown is recorded against the original identity and reserved destination. OutcomeUnknown retains all possibly-live obligations.
7. **Independent fences satisfied** — worker/writer completion, producer closure, callback return, consumer drain, reader quiescence and durable commit are evaluated separately where applicable.
8. **Release committed** — each resource identity is released only by its own domain-authorized predicate; root close is allowed only after all child identities and replay obligations are reconciled.

A later step cannot retroactively satisfy an earlier admission requirement. In particular, post-allocation byte reconciliation is not pre-materialization admission; queue emptiness is not producer quiescence; generation rollover is not old-obligation closure; result visibility is not writer fencing.

## 3. Contract record and receipt semantics

Every operation crossing a PRE-BND boundary must be describable by this record (field names are conceptual, not ABI):

| Field | Required meaning |
|---|---|
| RootIdentity | Non-reusable root/document transaction identity and generation |
| OperationIdentity | Domain namespace + producer/worker epoch + monotonic sequence + operation kind + payload digest, as applicable |
| ReservationIdentity | Exact coordinator ledger identity and revision |
| CapabilityIdentity | Single-use child permit/lease/slot identity derived from the root reservation |
| DomainOwner | Semantic owner authorized to accept/reject local admission |
| FirstSideEffect | Named boundary after which rollback may require forward recovery or quarantine |
| Outcome | Success, definitive failure, or OutcomeUnknown; never infer failure from timeout/cancellation alone |
| FenceSet | Only the independent worker/writer/producer/callback/consumer/reader/durability fences applicable to this operation |
| ReleasePredicate | Identity-specific condition for each resource class |
| EvidenceReference | Source contract, platform/API guarantee, enforced configuration or separately authorized measurement |

The conceptual receipts are evidence records, not necessarily runtime objects:
- **Reservation receipt:** coordinator proves exact root/child capacity was charged once.
- **Local-admission receipt:** domain owner proves its state and local capacity checks passed before FirstSideEffect.
- **Outcome receipt:** terminal outcome is reconciled to the original identity and reserved completion destination.
- **Fence receipt:** applicable producer/writer/worker/callback/consumer/reader obligations are independently closed.
- **Release receipt:** domain owner proves the exact resource identity is reusable/disposable.

No receipt may be synthesized from a weaker observation (for example, timeout, cancellation request, empty queue, generation increment or successful callback return when an in-flight writer can still exist).

## 4. Dependency classes and ownership

| Contract class | Coordinator responsibility | Domain responsibility | Must precede |
|---|---|---|---|
| Root admission | Atomic global envelope reservation and ledger revision | Declare feasible overlap demand and root scope | Any child operation |
| Child permit / lease | Issue/claim/reconcile bounded identity within root charge | Validate target resource and use exactly once | Allocation, read retention or dispatch |
| Materialization | Reserve/transfer byte and record capacity without double charge | Bound each allocation/chunk and report actual identity | First allocation/growth |
| Publication | Reserve command/result/retirement capacity | Prepare immutable candidate and validate generation | Safe-point visibility |
| Execution | Reserve job, execution and completion destination | Close side-effect scope and publish terminal outcome | Worker dispatch |
| Callback / producer exposure | Reserve stable anchor/payload/queue capacity | Seal admission and prove callback/producer quiescence | External registration or payload reclamation |
| Retirement / disposal | Reserve retirement and completion capacity | Prove readers/consumers quiescent and perform non-RT destruction | Physical reuse |
| Persistence | Reserve snapshot/staging/destination capacity | Prove complete DEC-025/042 payload and durable commit semantics | Successful save/restore publication |
| Shutdown | Reserve manifest/quarantine/terminal capacity | Close ingress, reconcile obligations and reclaim off RT | Final process teardown |

## 5. Mapping to existing PRE-BND boundaries and IF contracts

| PRE-BND | Principal IF | Admission dependency | Release/fence dependency |
|---|---|---|---|
| 01 Root/document creation | IF-03, IF-11 | Root identity + atomic root envelope | Child reconciliation + root-close predicate |
| 02 Sample decode/materialize | IF-05 | Child materialization permit before each allocation/chunk | Decoder writer fence + asset readers quiescent + non-RT disposal |
| 03 Restore/migration | IF-03, IF-05, IF-11 | Candidate/staging reservation and complete candidate validation | Candidate publication outcome + old-generation retirement |
| 04 Save/export | IF-06, IF-11 | Stable snapshot/reader leases and bounded staging before transfer | Reader release separate from durable destination commit |
| 05 Recording | IF-06 | Preallocated writable pages and bounded writer/completion identity | Writer closed + committed extent reconciled; retained readers separately fenced |
| 06 Global Freeze | IF-06, IF-07 | Four-participant reservation and source-retention leases before preparation/publication | One logical safe-point publication; mixed preparation remains AC-AUD-028 owner-gated |
| 07 Structural publication | IF-03 | Command, publication result and retirement credits before enqueue/swap | Audio consumer acknowledgement plus retirement completion |
| 08 Worker dispatch | IF-03, IF-05, IF-11 | Job, execution and completion destination all reserved before dispatch | Worker side-effect closure, writer fence and result consumption as separate predicates |
| 09 Device/render generation | IF-01, IF-10 | Prepared capacity/bus generation and callback anchor before exposure | Callback entry seal, in-flight return and audio-consumer drain |
| 10 MIDI producer/queue | IF-08, IF-09 | Producer epoch, bounded ingress/queue slots and panic path before connection | Producer callback quiescence and consumer drain; reconnect does not close old epoch |
| 11 Voice/grain admission | IF-01, IF-02, IF-09, IF-10 | Fixed pool slot/cost reservation before activation | Voice/grain terminal lifecycle and safe-point/non-RT reclamation |
| 12 Retirement/disposal | IF-03, IF-05, IF-06 | Retirement ticket + completion destination before displacement | Exact reader/consumer quiescence and disposal completion |
| 13 Callback-context reclamation | IF-01, IF-08, IF-09 | Stable dispatch anchor and payload capacity before registration | Admission seal + admitted callback drain + applicable consumer drain |
| 14 Shutdown/quarantine | IF-03, IF-11 | Close manifest, terminal destinations and quarantine capacity before teardown | All producer/worker/writer/callback/reader obligations reconciled or retained in quarantine |

This mapping is a contract dependency map, not a claim that any boundary is implemented or verified.

### PRE-BND-08 scope boundary — non-RT dispatch only

The generic worker-dispatch contract in PRE-BND-08 applies to bounded non-real-time jobs owned by an approved Standalone operation (such as decode preparation, state-I/O, analysis, housekeeping or deferred disposal). It is not an authorization for parallel audio-render workers. The Threading and Ownership Specification keeps optional RT workers disabled for initial R1 unless profiling and a separate approval justify them. Consequently, the audio callback never submits jobs, waits/joins, allocates job records or accesses the global reservation coordinator. Any future RT-worker proposal requires a separate scope decision and independent host-workgroup, deadline, synchronization and liveness evidence. Existing RES-WORK fixtures specify evidence needs only; they do not authorize an executor implementation.

## 6. Atomicity and failure rules

- Root reservation must be atomic across all dimensions required by the instantiated feasible overlap set. Partial reservation cannot authorize partial execution.
- Child operations partition or transfer root-reserved capacity. They do not independently re-charge the same physical bytes or shared identity.
- A failed local admission has no first side effect and returns/reconciles its capability exactly once.
- If an external side effect may have occurred but its outcome is unknown, retain the operation identity, completion destination and all potentially live resources; reconcile or quarantine rather than retry with a new identity.
- Cancellation is a request, not proof of termination or permit revocation.
- Publication failure before visibility leaves the predecessor authoritative. After visibility, recovery must use the same transaction identity and a pre-reserved forward-recovery/quarantine path.
- No real-time callback waits for coordinator/worker completion, performs allocation/destruction, or invokes UI/file I/O.

## 7. Open evidence and decision gates

The following remain open and must not be replaced by assumed values:
- Q-T01/Q-T03: framework/licensing and minimum macOS/Universal target.
- Q-T07: finite enforced CPU/memory/grain/reader/worker/callback capacities and measured evidence.
- Q-T12: final parameter semantics and owner approval.
- Q-T15: exact container/codec/migration and durability evidence.
- Q-T16: decoder format support and opaque workspace bound.
- Q-T17: device/sample-rate/buffer support and callback lifecycle evidence.
- AC-AUD-028: Global Freeze mixed-preparation policy.
- Multiple-open-document policy and AR-01/AR-02 ordering semantics.
- Executor topology, worker termination/fence evidence and service/fairness proof.

DEC-043 remains the active Standalone execution boundary. DEC-004/026 still approve AU/VST3 as product formats; this document does not activate their host-specific work. DEC-017/018/020/025/042 remain unchanged.

## 8. Verification plan (planned, not executed)

The future verification matrix should exercise:
1. Atomic root reservation under each declared feasible overlap set.
2. Child permit single-use, replay, cancellation and OutcomeUnknown behavior.
3. Allocation failure before first side effect and chunk-growth extension before next allocation.
4. Publication saturation with predecessor preservation and pre-reserved retirement.
5. Worker completion visibility without writer-fence evidence.
6. Callback seal races and independent consumer/reader drain.
7. Root close with unresolved child/replay/persistent identities.
8. Cross-domain failure cuts and quarantine capacity exhaustion.

Existing RES-* fixture families remain the source of planned test coordinates. This document creates no new acceptance IDs or fixture IDs and reports no executed tests.

## 9. Change control and status

This specification adds no product behavior, public API/ABI, C++ class signature, allocator, queue type, lock, executor, timeout, numeric capacity or benchmark result. It is a proposed architecture refinement for review.

**Status:** Documented proposal only. No PRE-BND boundary is promoted to IMPLEMENTED or VERIFIED by this document.
