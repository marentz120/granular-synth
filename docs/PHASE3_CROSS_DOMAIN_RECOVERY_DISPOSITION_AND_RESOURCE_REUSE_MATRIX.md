# Phase 3 — Cross-Domain Recovery Disposition and Resource-Reuse Matrix

**Status:** Proposed architecture/test-design artifact. No implementation or recovery policy is approved by this document.  
**Scope:** DEC-043 macOS Standalone only.  
**Inputs:** Cross-domain transaction dependency/failure-cut analysis; per-operation failure-cut reachability audit; shutdown dependency graph; Resource Coordinator and Threading/Ownership contracts.

## 1. Purpose and interpretation

This matrix consolidates the already-defined failure cuts into a reviewer-facing disposition table. It does not add a transaction class, choose compensation, or claim deadlock freedom, liveness, finite capacity, durability, or callback quiescence.

A failure disposition is not a release predicate. A resource remains charged until its own identity-specific release predicate is evidenced. Aggregate status must preserve partial and unknown participant outcomes; it must not convert them to success.

## 2. Canonical dispositions

| Disposition | Meaning | Permitted consequence |
|---|---|---|
| REJECT_BEFORE_BOUNDARY | Required reservation, destination, prerequisite, or owner gate is absent before first side effect | Do not cross the boundary; no partial activation |
| PRESERVE_PREDECESSOR | Candidate preparation/commit fails before successor authority is established | Keep predecessor authoritative; retire candidate only after its own workers/readers are fenced |
| PARTIAL_RETAIN | One or more participant commits are authoritative while dependent participants are not | Preserve committed participant state; block dependent activation; retain all unresolved identities |
| OUTCOME_UNKNOWN | External side effect may have occurred but authoritative receipt/reconciliation is absent | Retry/reconcile only with the same transaction, participant, transfer and resource identities |
| QUARANTINE | Required fence, compensation destination, terminal receipt or capacity proof is unavailable | Keep affected resources and records charged; prohibit reuse |
| CLOSE_BLOCKED | Shutdown accepted-set/ledger revision changed, or any required close obligation remains unresolved | Withhold clean status; continue only independent, already-reserved drains |

These are architectural labels, not runtime enum/API commitments.

## 3. Operation disposition matrix

| Operation | Failure point / condition | Required disposition | Authority retained | Minimum reuse/release evidence |
|---|---|---|---|---|
| Restore | Candidate validation, decode or preparation fails before activation | PRESERVE_PREDECESSOR | Current runtime generation | Candidate worker/writer termination, side-effect closure, candidate reader/lease and allocation release |
| Save | Staging or serialization fails before durable commit | REJECT_BEFORE_BOUNDARY or PRESERVE_PREDECESSOR | Current project and unsaved recording state | Staging writer fenced; source readers independently quiescent; no durable-commit claim |
| Save | Commit may have happened but receipt is unknown | OUTCOME_UNKNOWN | Same Save/transaction identity | Same-identity durable outcome reconciliation; do not create a second commit identity |
| Device/render reconfiguration | Candidate device succeeds but dependent render activation fails | PARTIAL_RETAIN | Committed device participant; old render generation until its own fences | External callback no-future-entry, in-flight callback return, audio-consumer drain and source-reader quiescence as applicable |
| MIDI topology replacement | Successor queue preparation/reservation fails | PRESERVE_PREDECESSOR | Existing endpoint/producer/queue generation | Candidate callbacks never activated or are independently fenced; candidate queue records released off RT |
| MIDI topology replacement | New routing commits while old producer/consumer work remains | PARTIAL_RETAIN | Successor routing plus old generation's outstanding obligations | Old producer callback fence and consumer disposition; stale generation rejection |
| Recording / Freeze capture | Writer stops but side-effect closure or final watermark is unknown | QUARANTINE | Writer, pages, source snapshot and leases | Writer side-effect closure, final watermark, publication/reader acquisition and separate disposal predicates |
| Global Freeze | Any of four participant preparations fail or are OutcomeUnknown | OUTCOME_UNKNOWN / QUARANTINE | All four participant identities and reservations | Explicit owner-approved mixed-result policy plus participant-specific receipts and release predicates |
| Persistent ownership transfer | Destination may have committed; source acknowledgement is lost | OUTCOME_UNKNOWN | Same TransferID/ResourceID; one physical-byte charge | Same-identity destination receipt and source-ledger reconciliation; persistent disposal identity survives root close |
| Shutdown | Accepted set or ledger revision changes between manifest snapshot and seal | CLOSE_BLOCKED | Existing accepted set and all existing owners | Revalidate exact set/revisions and atomically validate-and-seal; no omitted/rebound entries |
| Shutdown | Callback, worker, reader or disposal obligation remains | CLOSE_BLOCKED / QUARANTINE | Exact unresolved owner identities | Independent applicable producer/writer/callback/consumer/reader fences and terminal reconciliation; no timeout-based release |

## 4. Cross-domain accounting rules

1. Count physical bytes by canonical ResourceID plus generation, not by the number of references or metadata records.
2. Count non-byte obligations independently: permits, attempts, completion destinations, producer epochs, reader leases, retirement tickets, status cells and quarantine records may coexist.
3. A transfer may temporarily retain source and destination metadata while the physical payload remains charged once.
4. Candidate and predecessor payloads both count when they physically coexist. Moving growth counts old + new + workspace until old storage is actually released.
5. Recovery, compensation and quarantine capacity must be reserved before the irreversible boundary. A post-failure allocation is not a valid recovery plan.
6. A terminal result, timeout, cancellation request, empty queue, stop return or generation increment is not by itself a worker/callback/reader fence.
7. A release predicate is evaluated by the semantic owner of that resource. Coordinator reconciliation does not substitute for platform callback evidence or reader quiescence.

## 5. Crosswalk to existing evidence

| Evidence family | Coverage in this matrix | Disposition |
|---|---|---|
| RES-CUT-01…18 | Transaction prerequisite and failure-cut classes | Existing planned fixtures; no new IDs |
| RES-OPFC-01…18 | Operation-local reachability and incremental recovery vectors | Existing planned fixtures; no new IDs |
| RES-FSC-01…18 / RES-CELL | Feasible-state cross-product and conditional cells | Existing planned fixtures; no new IDs |
| RES-SHUT-01…18 / RES-MAN-01…12 | Shutdown obligations, manifest and atomic pre-seal gate | Existing planned fixtures; no new IDs |
| RES-XFER / RES-DOMOWN | Exact-once ownership transfer and domain release authority | Existing planned fixtures; no new IDs |

No fixture is marked executed or passed by this consolidation.

## 6. Open gates and owner-controlled policy

- **AC-AUD-028:** Global Freeze mixed-result policy remains an explicit owner decision. This matrix does not infer all-or-nothing or successful-subset behavior.
- **Q-T07:** finite enforced byte/non-byte capacities, including recovery and quarantine maxima, remain open.
- **Q-T15:** durable Save/Restore commit and recovery semantics remain open.
- **Q-T16:** opaque decoder workspace and active-call lifecycle evidence remain open.
- **Q-T17:** selected platform callback no-future-entry and in-flight-return evidence remains open.
- **Q-T01/Q-T03:** framework/executor and supported macOS target remain open.
- Multiple-open-document and process-exit behavior with unresolved external callback anchors remain open.

## 7. Decision consistency and scope guardrails

DEC-025 remains authoritative for embedded unsaved recording buffers and external library-sample references. DEC-042 remains authoritative for Freeze product scope; this document does not redefine its transaction policy. DEC-043 keeps active execution Standalone-first. DEC-004/DEC-026 continue to approve AU and VST3 as product formats, but host implementation/research remains deferred from this active workstream.

The documentary baseline remains 7/66 Standalone readiness criteria and 124/124 R1 acceptance/release-gate traceability links. Neither number is changed or promoted by this matrix.

No product decision, numeric capacity, API/ABI, executor, scheduler, synchronization primitive, compensation algorithm, retry policy, fallback, process-exit policy or release rule is approved here.

No source code, DSP, Plugin Shell, UI, AU/VST3 host implementation/research, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or PR merge is performed or authorized.
