# Phase 3 Reservation-Enforced Materialization Audit

**Version:** 0.2 — permit lifecycle and replay-safe accounting contract (2026-11-29)  
**Status:** Proposed architecture contract; no allocator API, decoder, codec, framework, numeric memory budget or implementation is approved.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 host work remains deferred and is not reopened by this audit.  
**Authority:** DEC-025/028/042/043; GS-SMG-001…021; GS-PRS-001…009; GS-NFR-001/005/008; IF-03/05/06/07/11.  
**Related contracts:** Resource Coordinator Admission Transaction Audit; Memory Admission and Render Capacity Audit; Standalone Audio Rate, Decode and Resource Admission Audit; Sample and State Lifecycle; Threading and Ownership; Standalone Admission Concurrency Envelope.

## 1. Finding and purpose

The Resource Coordinator already requires an upper-bound reservation before preparation and says that actual use above the reservation must be rejected before publication. That statement is safe only if materialization itself is prevented from exceeding the reservation. A post-allocation size check is too late to enforce a hard memory envelope: the process may already have allocated the excess while decoding, copying, growing a buffer or migrating state.

This audit makes the missing enforcement boundary explicit. Every project-owned allocation or capacity increase must be covered by an already admitted root transaction and a bounded materialization permit **before** the allocation occurs. Estimate-to-actual reconciliation remains necessary, but it is not a substitute for pre-allocation enforcement.

The contract is intended to prevent:
- a decoder or serializer from allocating beyond the coordinator's reserved envelope and checking only afterward;
- a growing buffer or moving reallocation from temporarily exceeding the peak reservation;
- compressed or malformed state lengths from causing unbounded output allocation;
- partial candidates from being published after a permit or allocation failure;
- render/MIDI callbacks from allocating, growing, freeing or synchronously consulting the coordinator.

## 2. Terms

- **Root reservation:** the complete byte and non-byte capacity envelope admitted for one root transaction.
- **Materialization permit:** a bounded authorization to materialize a specified portion of an existing root reservation. It is not a second reservation and must not be charged twice.
- **Materialized allocation:** an owned block with a stable accounting identity and measured/known byte extent.
- **Transient peak:** old + new + staging/workspace bytes that coexist during growth, conversion, decode or migration.
- **Opaque backend workspace:** memory allocated internally by a platform/library API that is not directly controlled by the project. It must be bounded by reliable API evidence or recorded as unknown; it is not silently treated as zero.

The names above describe logical contract concepts, not approved public types or ABI.

## 3. Normative materialization invariant

For every project-owned allocation or capacity increase:

1. A root transaction must already own the applicable reservation and resource-vector capacity.
2. The requested allocation extent, alignment/guard overhead and any known allocator bookkeeping allowance must fit a permit derived from that reservation.
3. The permit is consumed or converted to a materialized-allocation record as part of the same transaction identity; it does not add a second ledger charge.
4. If the request does not fit, the non-RT owner must obtain a reservation extension **before** allocating, or abort the candidate.
5. No allocation is allowed to rely on a future estimate reconciliation, an unreserved global headroom check, or a best-effort post-allocation correction.

The core accounting invariant is:

`MaterializedBytes(transaction) + UnmaterializedCommittedBytes(transaction) <= AdmittedBytes(transaction)`

This is evaluated per resource category and allocation identity with checked wide arithmetic. Transferring bytes from reserved to materialized changes their state, not the total committed charge. Shared immutable payloads are counted once by physical identity; copies and separately materialized staging are distinct allocations.

## 4. Materialization protocol

### 4.1 Preflight and root admission

- Inspect source metadata and declared lengths off the render thread.
- Validate frame/channel counts, chunk lengths, codec identifiers and all multiplication/addition before converting to `size_t` or an API-specific count type.
- Prefer an exact reservation when the size is knowable. Otherwise reserve a documented upper bound that covers output, alignment/guard space and known transient workspace.
- Admit the complete root transaction against the shared ledger before decode/copy/migration begins.
- Child decode, conversion and render-preparation jobs inherit the root reservation. They do not receive independent spendable budgets for the same bytes.

### 4.2 Permit before each allocation or growth

- Before allocating a block, the non-RT owner obtains a permit covering its full materialized extent and any known overhead.
- A permit identifies the parent transaction, category, intended allocation identity, maximum extent and generation. The exact record layout remains an implementation choice.
- When a worker discovers that more capacity is needed, it pauses at a safe non-RT boundary and requests an extension from the coordinator before allocating the additional bytes.
- If extension is denied, the worker stops producing output, disposes the unpublished candidate through its owner and reports preparation failure. It must not borrow another subsystem's headroom.
- Chunked decode/copy is acceptable only when each chunk is bounded and covered before materialization. A loop that appends until EOF without a bounded output ceiling is not admissible.

### 4.3 Growth and reallocation peak

- Do not assume a reallocation API grows in place.
- If growth may move a block, the old block remains charged while the new block is materialized. The reservation must cover the old + new transient peak, plus any separate conversion/staging workspace.
- If the implementation later proves a bounded in-place growth guarantee, it may use a smaller envelope only with evidence for that allocator/API and target.
- A replacement buffer is not published until its full contents and metadata are valid. On failure, the prior active object remains authoritative.

### 4.4 Decoder and platform-owned workspace

The project-owned decoded output, conversion buffers and staging allocations must use permits. A platform decoder may also allocate private internal workspace. Unless its maximum is documented and included, or later measured under separate authorization, that workspace remains an explicit unknown.

Consequences:
- AudioToolbox availability for WAV/AIFF/FLAC does not prove a bounded internal workspace for every file variant.
- Q-T16 cannot be marked closed solely because the output payload size is known.
- No total process-RSS or hard process-memory-bound claim is valid while material backend workspace is unknown.
- A fallback decoder is not selected by this audit; the existing Q-T16 fixture/evidence gate controls that decision.

### 4.5 State restore and untrusted lengths

- Validate container/chunk lengths, frame counts, channel counts, codec declarations and checked expanded-size arithmetic before allocating candidate payloads.
- Never trust compressed input length as an upper bound for decoded output.
- Decode or migrate through bounded chunks only if the decoder can enforce a maximum output extent and report progress/failure without unbounded buffering.
- If a required payload cannot be decoded within an admitted envelope, reject the restore candidate and preserve the current runtime and valid unsaved recording/Freeze data.
- Do not silently omit DEC-025 recording payloads or DEC-042 Freeze snapshots to make a candidate fit.

## 5. Failure and release semantics

| Condition | Required behavior |
|---|---|
| Permit unavailable before allocation | Do not allocate; request extension or abort the unpublished candidate |
| Allocation fails after a valid permit | Dispose already materialized candidate blocks off RT; retain their charge until disposal completes |
| Actual extent differs but remains within permit | Reconcile to the exact materialized identity; release only genuinely unused reservation |
| Worker discovers an extent above its permit | Stop before the next allocation; obtain extension or abort |
| An API has already materialized bytes beyond the permit | Treat as an admission-contract violation, not an ordinary rejection; never publish; record the overshoot and dispose off RT |
| Moving growth requires old + new simultaneously | Reserve the transient peak before allocating the replacement |
| Decoder/backend workspace is opaque | Keep the uncertainty explicit; do not claim a complete process-memory bound or close Q-T16 |
| Candidate is cancelled/superseded | Invalidate publication, dispose all materialized candidate blocks, wait for non-RT readers to quiesce, then release the reservation |

Admission failure, preparation failure, publication failure, persistence failure and retirement completion remain distinct status boundaries under the Resource Coordinator contract.

## 6. Real-time and ownership boundary

- All permit acquisition, reservation extension, allocation, growth, decode, migration, disposal and ledger reconciliation occur off the audio render callback and MIDI/device callbacks.
- Render consumes only fully prepared immutable objects and fixed-capacity storage belonging to the active generation.
- Render never performs a last-reference decrement that can trigger destruction, never frees an unpublished candidate and never waits for a permit or reservation extension.
- A callback-size/configuration change requires a separately prepared generation; this audit does not authorize in-callback resizing.
- UI receives bounded status/value snapshots, not allocation handles or raw runtime pointers.

## 7. Planned validation fixtures — not executed

| Fixture | Scenario | Required oracle |
|---|---|---|
| RES-MAT-01 | Exact-size sample allocation | Complete extent and known overhead are admitted before the first allocation; materialized bytes replace, not duplicate, the reservation charge |
| RES-MAT-02 | Variable-size/chunked decode | Every output chunk has a permit before materialization; cumulative output never exceeds the root envelope |
| RES-MAT-03 | Decoder requests more output than currently permitted | Extension is requested before the next allocation; denial aborts without publishing and preserves the active sample |
| RES-MAT-04 | Buffer growth may move the allocation | Peak accounting includes old + new + separate staging until the old block is disposed |
| RES-MAT-05 | Mid-decode allocation failure or cancellation | Partial candidate blocks remain charged until off-RT disposal; stale completion cannot publish |
| RES-MAT-06 | Platform decoder uses opaque internal workspace | Unknown workspace is recorded as an evidence gap; no complete process-memory-bound claim or Q-T16 closure is made |
| RES-MAT-07 | Corrupt/compressed project chunk declares an excessive expanded size | Checked arithmetic and bounded output reject the candidate before oversized materialization; prior runtime and required payloads remain intact |
| RES-MAT-08 | Allocation/growth attempt is injected into render or MIDI callback context | Guard reports a violation; no coordinator call, allocation, resize, free or blocking wait occurs in callback context |

These are planned fixtures, not formal AC IDs, executed tests or benchmark authorization.

## 8. Traceability and disposition

| Requirement / decision | Contract contribution |
|---|---|
| GS-NFR-001 | Callback contexts never allocate, resize, free or wait for admission |
| GS-NFR-005 | Capacity exhaustion and oversized candidates fail before publication with deterministic ownership |
| GS-NFR-008 | Reserved, materialized, transient and retiring bytes reconcile against one peak ledger |
| GS-SMG-001…006 | Decoded sample output and replacement generations are admitted before materialization |
| GS-SMG-007…021; DEC-042 | Recording/Freeze payloads and copies retain separate allocation/lease accounting |
| GS-PRS-001…009; DEC-025 | State restore validates required payload extents and never silently omits embedded recordings |

The contract strengthens SG-05, SG-07 and SG-10 but closes none of them. Q-T07/Q-T15/Q-T16 and the finite concurrency maxima remain open. DECISIONS_LOG is not changed; DEC-025/042/043 remain authoritative. No allocator, decoder fallback, codec, numeric budget, framework, product behavior or implementation is selected.

## 9. Explicit non-claims

No code, DSP, Plugin Shell, UI, AU/VST3 host research or implementation, benchmark, hardware test, Phase 5 execution, process-memory measurement, allocator selection or PR merge was performed or authorized by this audit.


## 10. Permit lifecycle and idempotent accounting — 2026-11-29

The [Materialization Permit Lifecycle and Idempotent Accounting Audit](PHASE3_MATERIALIZATION_PERMIT_LIFECYCLE_AND_IDEMPOTENT_ACCOUNTING_AUDIT.md) closes the lifecycle gap left by the pre-allocation rule:

- A permit authorizes one physical allocation identity or one bounded chunk; it is single-use and generation-bound.
- Issue, claim, materialization result, no-allocation failure, extension, cancellation and disposal/release carry stable operation identities. Identical retries return the recorded result; conflicting or stale replays cannot spend or release capacity again.
- The permit maximum remains charged while a claimed allocator call is in flight or its outcome is unknown. Only a definitive no-block result returns the unused extent to the root.
- Materialization converts the permit maximum to the actual allocation record; it does not release the allocation or add a second charge. Allocation disposal is a separate lifecycle that ends only after reader quiescence and confirmed non-RT disposal/reuse.
- Permit/allocation/completion record capacity is reserved before claim, so a successful allocator call can always be represented without callback-time or emergency bookkeeping allocation.
- Cancellation of a claimed attempt is not revocation. Published allocations use ordinary retirement; unpublished candidates use Aborting → DisposalPending → Released.

RES-MAT-09…17 are planned only. The contract does not select a token ABI, allocator, synchronization primitive, queue, retry timeout or numeric capacity. No readiness gate is closed.

