# Phase 3 Pre-Boundary Enforcement Contract Audit

**Version:** 0.1 — Standalone pre-boundary contract audit (2026-11-30)  
**Status:** Proposed architecture contract and documentary audit. No API signature, implementation, finite capacity, platform guarantee or verification result is approved by this document.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 host engineering and host research remain deferred.  
**Authority:** DEC-017/019/020/025/028/039/040/042/043; IF-01/03/05/06/07/08/09/11/12 where applicable; Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17; SG-01…SG-11.  
**Related evidence:** [Capacity Evidence and Enforcement Matrix](PHASE3_CAPACITY_EVIDENCE_AND_ENFORCEMENT_MATRIX.md), [Capacity Dimension Ownership and Source Closure Register](PHASE3_CAPACITY_DIMENSION_OWNERSHIP_AND_SOURCE_CLOSURE_REGISTER.md), [Resource Coordinator Admission Transaction Audit](PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md), [Interface Contracts](PHASE3_INTERFACE_CONTRACTS.md), [Threading and Ownership](THREADING_AND_OWNERSHIP_SPECIFICATION.md), [Memory Admission](PHASE3_MEMORY_ADMISSION_AND_RENDER_CAPACITY_AUDIT.md).

## 1. Purpose and audit finding

The existing capacity matrix already names domain-level enforcement points, and the ownership register assigns one primary domain contract owner plus the shared Resource Coordinator. This audit makes the boundary ordering explicit across those documents and the IF contracts.

The key rule is:

> A resource-bearing obligation must have its complete required reservation and bounded terminal/failure destination before the operation crosses the boundary that can create that obligation.

“Resource-bearing obligation” includes more than physical bytes: readers, callback invocations, producer streams, queue slots, worker attempts, replay identities, command/publication results, retirement tickets, disposal jobs, status/reconciliation records and quarantine retention.

A coordinator approval alone is not enough. The domain owner must enforce the local bound at the actual boundary. Conversely, a domain-local limit cannot spend shared physical or non-byte headroom without the serialized global reservation.

This document does not claim that any boundary is implemented or verified. It does not invent method names or a public ABI.

## 2. Boundary vocabulary

| Term | Meaning | Required evidence |
|---|---|---|
| Intent | A non-RT request describing the operation, root/generation, domain and expected resource claims | Stable operation identity and owner |
| Preflight | Validation that can be completed before the side effect: checked extents, source identity, generation, format and known size | Validated inputs; unknown quantities remain explicitly unknown |
| Reservation | Atomic commitment of the complete incremental byte and non-byte vector in the shared ledger | Reservation identity, ledger revision and no partial charge |
| Local admission | Domain-side check against an already reserved fixed-capacity structure or immutable configured bound | Exact local slot/lease/stream/pool claim |
| Side-effect boundary | The first action that creates an externally visible or independently progressing obligation | Evidence that all required reservations and terminal/failure destinations already exist |
| Publication/activation | The serialized point where a prepared candidate becomes active or an external producer/callback is enabled | Generation check, command/result/retirement capacity and one linearization point |
| Release | Removal of a charge or reuse of a slot after its independent lifetime has ended | Exact writer, callback, reader, consumer, replay, persistence or disposal evidence as applicable |

Reservation is not proof that a numeric maximum is valid. Every finite maximum still needs an admissible P/A/C/M/O source, a unit and lifetime, an enforced boundary and a validation oracle. Unknown/unbounded dimensions remain OPEN; they are not zero.

## 3. Canonical boundary sequence

The proposed order for resource-bearing operations is:

1. **Classify** the operation as a root or child. A child inherits its root envelope unless it introduces a distinct allocation or non-byte capacity claim.
2. **Validate identity and extents** off RT. Use checked wide arithmetic and checked conversion before allocation. Validate generation, source identity and all known input bounds.
3. **Reserve the complete incremental vector atomically** through the non-RT Resource Coordinator. Include old + candidate + staging/workspace coexistence, all independent leases/streams/slots, terminal/replay/writer, reconciliation, rollback/quarantine and any retirement/disposal path that the operation can create.
4. **Reserve local destinations** before the next side effect: worker/job/attempt slots, callback anchor and invocation capacity, producer queue set, reader lease records, command/publication slots, retirement credit and disposal/completion destinations.
5. **Materialize or prepare** only through generation-bound permits and bounded chunks. A claimed or OutcomeUnknown permit remains charged. A moving growth path accounts for old + new + workspace until disposal.
6. **Cross the side-effect boundary** only after the relevant global and local claims are valid. The domain owner enforces the local claim; callbacks never query the coordinator.
7. **Publish or activate** at one generation-checked linearization point. The destination runtime/owner is not authoritative before commit; the prior valid generation remains authoritative on rejection.
8. **Reconcile and release** each dimension independently. Terminal result consumption, writer fencing, callback quiescence, reader release, consumer drain, replay closure, file commit, retirement and disposal are not interchangeable facts.

If an operation does not need a particular dimension, it records that as not applicable with the reason; it must not silently omit a potentially live obligation.

## 4. Domain pre-boundary enforcement matrix

| Boundary ID | Operation and first side-effect boundary | Required reservation/local claim before crossing | Domain-side enforcement | Failure result and retained authority | Principal interfaces / evidence |
|---|---|---|---|---|---|
| PRE-BND-01 | New/open document: create candidate root/runtime or dispatch its first child | Root transaction, child envelope, old/current runtime coexistence, close-scope and terminal/status capacity | Application/document lifecycle service rejects before candidate creation or child dispatch | Current document/runtime remains authoritative; no partial root charge | IF-03/11/12 where applicable; SG-01; RES-CAP-01 |
| PRE-BND-02 | Sample load/decode: each project-owned allocation, chunk or growth | Root-inherited byte envelope, single-use permit, allocation/outcome records, worker/attempt/completion/replay and failure-retention capacity | Asset/decode owner claims a valid permit immediately before each allocation/growth | Candidate aborts off RT; old sample remains active; unknown decoder-private workspace stays OPEN, not zero | IF-05/03; Q-T16; RES-CAP-02, RES-MAT-01…27 |
| PRE-BND-03 | Restore/migration: parser expansion, each materialized chunk and candidate publication | Old + candidate + migration/staging peak, permits, reader/serializer leases, jobs/results and publication/retirement destinations | Project/state-I/O owner checks declared and expanded lengths before allocation and before every next chunk | Reject candidate before over-capacity materialization/publication; source project and prior runtime remain valid | IF-03/05/11/12 only as compatible; Q-T15; RES-CAP-03 |
| PRE-BND-04 | Save/export/recovery: expose a source range to a serializer/copy reader or begin staging | Exact generation-bound reader leases, staging bytes, job/attempt, writer/result/replay, file-commit status and cancellation/disposal path | State-I/O owner acquires all required leases atomically before reading and retains them through reader quiescence | No partial snapshot/read; source and committed frames remain valid; file commit remains distinct from runtime publication | IF-06/11; SG-07; RES-ADM-13…18 |
| PRE-BND-05 | Recording: activate a writer/session or expose writable capture pages | Session/writer capacity, preallocated capture storage, writable-page headroom, finalization result and failure/quarantine destination | Recorder rejects start or further admitted growth before writer activation/next page use | Existing valid recording remains readable; no overwrite of leased pages; no RT wait/allocation | IF-06; DEC-025; RES-CAP-04 |
| PRE-BND-06 | Freeze: grant source leases or publish a snapshot descriptor/command | One root transaction, all required layer participant records, complete reader leases, snapshot bytes, writable-page headroom, command/publication/retirement/completion capacity | Freeze coordinator admits the complete required set before descriptor exposure and one safe-point publication | On capacity failure, no descriptor/partial publication; AC-AUD-028 mixed-result policy is not inferred | IF-07/03/06; DEC-042; AC-AUD-028; RES-CAP-10 |
| PRE-BND-07 | Structural replacement: enqueue/publish a new sample, graph, FX or runtime generation | Prepared payload, command slot, publication result, one retirement credit per distinct displaced generation, readers and disposal completion | Producer rejects before command publication if any destination or retirement credit is absent | Old generation stays active; no overwrite of retirement/completion records | IF-03/05/10; RES-ADM-16/21 |
| PRE-BND-08 | Worker/executor: submit or enqueue a job that may progress independently | Job slot, attempt identity, side-effect scope, terminal result, writer-fence/replay identity, reconciliation and failure/quarantine destination | Non-RT dispatcher rejects before submit/enqueue; worker cannot create unreserved child work | No untracked execution; accepted work retains all charges through exact termination/fence/reconciliation | IF-03/05/06/07/09/11; RES-WORK-01…10 |
| PRE-BND-09 | Device/render: register or enable an external callback, or activate a new render generation | Stable dispatch anchor, bounded invocation/payload-use capacity, prepared scratch/bus generation, reader and retirement records, close/failure destination | Device lifecycle owner reserves before external registration/start and checks generation before activation | Candidate remains inactive; old generation stays authoritative and charged; no assumed stop/dispose fence | IF-01/03; Q-T01/Q-T03/Q-T17; RES-DOMAIN/QUIESCE |
| PRE-BND-10 | MIDI: enable a producer callback or activate a candidate queue set | Per-proven-stream queue slots/stride/metadata, producer/anchor/in-flight capacity, consumer drain and old/candidate/retiring overlap | MIDI endpoint owner reserves the complete queue set before callback enable; no SPSC assumption without producer-serialization evidence | Candidate stream remains unavailable; active stream remains intact; no endpoint-count substitution for producer count | IF-09/03; RES-CAP-06; MIDI-MEM-01…04 |
| PRE-BND-11 | Render note/grain admission: claim a fixed voice/grain slot or pool-generation reference | Pool bytes and slot maxima are prepared in the generation; per-layer deterministic slot/fairness rule is bounded | Audio/render owner performs only a bounded local check against preallocated storage; never calls coordinator or grows a pool | Reject/defer according to approved deterministic overload contract; active voices and storage remain valid | IF-01/10; DEC-017/028; Q-T07; RES-CAP-07 |
| PRE-BND-12 | Retirement/disposal: enqueue a displaced generation for collector disposal | Retirement ticket before publication; disposal job, persistent identity where needed, terminal completion and quarantine capacity before dispatch | Domain/collector owner rejects before creating a new retirement/disposal obligation if destination capacity is absent | Keep bytes and ticket charged; no callback-side destruction, timeout release or record overwrite | IF-03/05/06/07/09/11; RES-ADM-19…25 |
| PRE-BND-13 | Callback context: register external callback or admit a callback use of payload | Stable anchor and quarantine capacity before registration; preallocated in-flight/use accounting before payload dereference | Registration owner enforces external lifecycle; callback entry uses only the documented bounded anchor/use protocol | If no exact future-entry fence exists, anchor remains quarantined; payload remains until admitted uses/consumer/readers close | IF-01/05/06/07/09; RES-CTX/DOMAIN/QUIESCE |
| PRE-BND-14 | Shutdown: seal ordinary admission or dispatch close-only work | Manifest/control storage and every teardown obligation reserved before root activation/seal; separate close-only job/result lane | Application lifecycle owner supplies intent/root generation; coordinator validates accepted set and seals atomically | No ordinary post-seal admission; unresolved obligations remain charged/quarantined; no clean-shutdown claim | IF-03/05/06/07/09/11; RES-MAN-01…12, RES-CLOSE-01…12 |

The matrix identifies abstract architecture boundaries, not concrete C++ method names or SDK calls. A selected API/executor must later supply the exact operation and evidence for each row.

## 5. Cross-interface ordering rules

- **IF-03 structural command:** command capacity, immutable payload ownership, publication result and retirement credit are reserved before enqueue. Enqueue success is not activation; safe-point commit is a separate event.
- **IF-05 sample:** permit claim precedes every project-owned allocation/chunk/growth; publication waits for complete candidate validation and all required result/retirement destinations.
- **IF-06 recording/state:** reader lease grant precedes pointer/range exposure; writable pages are independent from pinned pages and lease-record capacity. A committed watermark proves valid frames, not lifetime.
- **IF-07 Freeze:** the four-layer product cardinality does not define job/reader/session maxima. Required resource claims precede descriptor publication. AC-AUD-028 remains the owner authority for mixed preparation results.
- **IF-09 MIDI:** queue-set reservation and producer/anchor admission precede callback enable. Queue empty is not producer quiescence or consumer drain.
- **IF-01 render:** prepared capacity and fixed pools are generation-owned; actual frame/slot bounds are checked locally. No coordinator call, allocation, fallback record or wait occurs on the callback.
- **IF-11 persistence:** host-state specifics remain deferred under DEC-043. Reuse only generic serialization principles that also appear in the Standalone project persistence contract; do not treat this audit as AU/VST3 work.
- **IF-12 harness:** a future harness may observe admission/rejection/fence/release transitions, but this document does not authorize test execution or a harness implementation.

## 6. Boundary failure and ownership rules

| Failure point | Required disposition | Forbidden shortcut |
|---|---|---|
| Preflight or checked arithmetic | Reject before reservation/materialization | Narrowing overflow, estimated size used as permit |
| Global reservation | Reject atomically without partial charge | Domain-local budget spends shared headroom |
| Local slot/lease/queue claim | Reject before exposure/activation | Allocate fallback metadata or block callback |
| Materialization/worker outcome unknown | Retain permit, allocation/job and replay charges; quarantine exact identity | Treat cancellation/timeout as no-allocation or termination |
| Publication rejected/stale | Keep prior generation authoritative; dispose candidate off RT | Publish partial candidate or release before disposal |
| Callback stop/unregister ambiguous | Retain anchor/payload/quarantine until exact fence and invocation return | Treat stop/dispose return or queue empty as quiescence |
| Reader/consumer stalled | Keep lease/ticket/bytes charged and backpressure future admissions | Reuse page, payload or slot early |
| Disposal dispatch/result unavailable | Do not dispatch unless destination was reserved; otherwise retain retirement obligation | Fire-and-forget disposal or free on callback |
| Shutdown seal revision race | Revalidate at the serialized seal point; if incomplete, do not seal | Check-then-seal across independent revisions |

## 7. Boundary coverage and open evidence

The existing documents now provide a coherent *documentary* chain for root admission, materialization, reader exposure, recording/Freeze, structural publication, worker dispatch, callback/producer activation, render-slot admission, disposal and shutdown sealing. This is not implementation coverage.

The following remain OPEN and prevent a finite/verified closure claim:

- Q-T01/Q-T03: selected framework, supported macOS target and executor/service topology.
- Q-T07: authorized voice/grain/CPU and aggregate memory evidence; no benchmark is authorized by this PR.
- Q-T15: exact project container, codec, migration and durability contract.
- Q-T16: decoder format coverage and opaque decoder-private workspace.
- Q-T17: supported device/rate/buffer matrix and exact callback lifecycle guarantees.
- AC-AUD-028: mixed-result Global Freeze policy.
- Multiple-open-document policy: root concurrency authority.
- Finite A_d/U_d, worker/attempt, reader/lease, callback/in-flight, MIDI producer/queue, completion/status/quarantine, retirement/disposal and persistent-owner maxima.
- Exact API/executor fence evidence, bounded service fairness and liveness.
- Concrete public API, allocator, record layout, synchronization primitive and failure-injection implementation.

No maximum is closed by this audit. A row can move from documented to decision-ready/approved/implemented/verified only with the source revision, target/configuration, exact enforcement artifact, fixture revision/result and required authority recorded in the capacity closure register.

## 8. Planned validation fixtures — not executed

| Fixture | Scenario | Required oracle | Requirement / decision linkage |
|---|---|---|---|
| RES-PRE-01 | Root limit reached before candidate document creation | No candidate/child work begins; current document and ledger remain unchanged | GS-PRS-001…009; SG-01 |
| RES-PRE-02 | Decode chunk/growth requested without a current permit | No allocator call occurs; old sample remains active; permit/identity accounting is unchanged | GS-SMG-001…021; Q-T16 |
| RES-PRE-03 | Restore expansion exceeds admitted root/child envelope | Candidate is rejected before the next allocation/publication; old runtime and source project remain valid | GS-PRS-001…009; DEC-025/042 |
| RES-PRE-04 | Serializer exposes a page/range before a valid reader lease | Exposure is rejected; no read begins; page generation remains charged | DEC-025/042; GS-SMG-007…021 |
| RES-PRE-05 | Recording start lacks writable-page/finalization capacity | Writer/session is not activated; valid prior capture remains readable | DEC-025; GS-SMG-007…021 |
| RES-PRE-06 | Freeze has incomplete required lease/participant capacity | No snapshot descriptor or safe-point command is published; AC-AUD-028 is not inferred | DEC-042; GS-SMG-021; AC-AUD-028 |
| RES-PRE-07 | Structural command is enqueued without publication/retirement destinations | Enqueue is rejected before the command becomes visible to the consumer | GS-SMG-003/004/020/021; IF-03 |
| RES-PRE-08 | Worker dispatch lacks terminal/writer/replay/failure destinations | Dispatcher does not submit the job; no untracked side effect begins | GS-NFR-001/005/008; RES-WORK |
| RES-PRE-09 | Device callback is registered before anchor/quarantine capacity | Registration/enable is not attempted; old device generation remains authoritative | GS-ARC-006/007; Q-T17 |
| RES-PRE-10 | MIDI producer callback is enabled before complete queue-set admission | Candidate producer remains disabled; existing streams and queues remain valid | GS-MID-001…008; IF-09 |
| RES-PRE-11 | Render note/grain path attempts pool growth or coordinator access | RT guard detects the forbidden path; fixed-pool admission remains bounded | GS-ARC-006/007; GS-NFR-001/005; Q-T07 |
| RES-PRE-12 | Disposal is dispatched without a reserved completion/persistent destination | Dispatch is rejected or obligation remains quarantined; allocation bytes are not released | GS-NFR-001/005/008; DEC-025/042 |
| RES-PRE-13 | Terminal/status/quarantine destination saturates after an operation is accepted | No live record is overwritten; accepted identity remains charged and visible as unresolved | GS-NFR-001/005/008; IF-03/11 |
| RES-PRE-14 | Shutdown manifest/ledger revision changes between validation and seal | Seal is not committed until revalidation at the same serialized linearization point | GS-PRS-001…009; GS-NFR-001/005/008 |

These are planned documentary oracles only. They do not add R1 acceptance IDs, authorize Phase 5 execution, hardware testing, benchmarking or implementation.

## 9. Disposition

This audit makes the pre-boundary ordering and domain-side enforcement obligations reviewable across the capacity, ownership, IF, threading and memory documents. It closes no numeric capacity, product decision, API/executor choice, readiness gate or implementation claim.

DECISIONS_LOG must remain unchanged by this audit. DEC-004/026 retain the approved AU/VST3 product scope; DEC-043 retains Standalone-first execution. AC-AUD-028 and multiple-open-document policy remain owner-gated.

No source code, DSP, Plugin Shell, UI, AU/VST3 host engineering, benchmark, hardware test, process-memory measurement or Phase 5 execution is performed or authorized.
