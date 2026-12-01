# Phase 3 — Recovery-to-Release Predicate Consistency Audit

**Date:** 2026-12-01  
**Status:** Standalone documentary consistency audit and planned oracle; no implementation or test execution.  
**Scope:** macOS Standalone under DEC-043. AU/VST3 host-specific callback and worker predicates remain deferred.  
**Authority:** DEC-025, DEC-028, DEC-039, DEC-040, DEC-042, DEC-043; existing Cross-Domain Recovery Matrix, Callback Context Reclamation Protocol, Worker Boundary Inventory, and Executor/Callback Quiescence Evidence Gate.

## 1. Audit result

The existing documents are directionally consistent but use several similarly named closure concepts that must remain distinct in every recovery path. This audit establishes a common predicate vocabulary and a fail-closed release rule. It does not add a new product decision, select an API/primitive, or claim that any predicate has been demonstrated.

**Core rule:** a resource is reusable only when its own release predicate is true, all independently applicable reader/consumer/writer obligations are closed, and its terminal ownership transition has been reconciled exactly once. A recovery disposition is not itself release evidence.

## 2. Canonical predicate vocabulary

| Predicate | What it proves | What it does not prove |
|---|---|---|
| ExecutionTerminated | The exact attempt can no longer execute instructions | Side-effect closure, result publication, reader quiescence |
| SideEffectScopeClosed | The attempt can no longer create/change resources in its declared side-effect scope | Completion writer fenced or result consumed |
| CompletionWriterFenced | No old writer can modify the exact completion destination/generation | Coordinator consumed the result |
| ResultReconciled | The authoritative owner consumed one terminal outcome and reconciled ownership | Callback, audio consumer or independent reader quiescence |
| RetryClosed | No producer can retry/replay the operation identity or reuse its destination | Physical resource disposal |
| ExternalNoFutureEntry | The exact external callback registration generation cannot be invoked again | Earlier invocations have returned |
| AnchorInvocationDrain | All invocations that could touch the dispatch anchor have returned | Payload readers or audio consumer drained |
| PayloadAdmissionSealed | No new callback can acquire payload-use permission for the generation | Previously admitted users have released it |
| AdmittedPayloadUseDrain | All admitted callback payload users have released their permits | Independent audio consumer or source readers drained |
| AudioConsumerDrain | The render consumer no longer owns old-generation records/references | MIDI producer or unrelated source readers drained |
| SourceReaderQuiescence | Every independent generation-bound reader lease is released | Worker execution/result lifecycle closed |
| DeferredSideEffectClosure | Callback-created continuation is terminated/reconciled or transferred to a separately reserved child | Parent callback anchor reclaimed |
| DisposalCompletion | Non-RT disposal completed and its completion was consumed exactly once | Other aliases/readers have no remaining ownership |

No single Boolean, zero counter, timeout, cancellation acknowledgement, empty queue, generation increment, stop return or worker completion may stand in for this predicate set.

## 3. Recovery disposition to release obligations

| Recovery disposition | Retained ownership | Minimum release predicate bundle |
|---|---|---|
| REJECT_BEFORE_BOUNDARY | No published candidate; any pre-boundary reservation/permit records | Dispatch not started or exact attempt terminated; side-effect scope closed; permits/results reconciled; reservation released by its owner |
| PRESERVE_PREDECESSOR | Predecessor remains authoritative; candidate and its staging remain separately charged | Candidate execution terminated; candidate side effects closed; candidate readers quiescent; candidate disposal completed; completion/replay records reconciled |
| PARTIAL_RETAIN | Successfully committed participants and all unresolved participant obligations | Per-participant terminal result; exact ownership transfer; each displaced predecessor's own consumer/reader predicates; no aggregate release based on sibling success |
| OUTCOME_UNKNOWN | Both potentially committed destination and source/old ownership remain represented; no duplicate physical charge | Same operation identity resolved by authoritative receipt/reconciliation; retry closed; destination/source ownership made unambiguous; only then evaluate resource-specific disposal predicates |
| QUARANTINE | Exact uncertain resource, callback anchor/payload, writer, lease, or completion destination and its capacity charge | All predicates applicable to that object become evidenced; otherwise retain/quarantine indefinitely and backpressure admission |
| CLOSE_BLOCKED | Accepted set and every unresolved owner/obligation remain intact | Revalidate exact accepted set/revisions; atomically seal; close all applicable producer, worker, callback, consumer, reader, side-effect and disposal obligations; reconcile terminal records |

The bundle is conjunctive only for predicates applicable to the object being released. For example, a payload may become reclaimable before its independent dispatch anchor only when the anchor is separately retained and late entry is proven unable to dereference the payload. If anchor and payload are inseparable, the combined allocation remains retained until the external dispatch fence and anchor invocation drain are both established.

## 4. Object-specific release bundles

| Object / capacity dimension | Release authority | Required evidence before decrement/reuse |
|---|---|---|
| Physical payload allocation | Domain lifecycle owner, reconciled by Resource Coordinator | No active owner; all applicable callback-use, audio-consumer and source-reader leases quiescent; disposal completed; allocation identity/generation reconciled once |
| Dispatch Anchor | Callback-registration lifecycle owner | ExternalNoFutureEntry AND AnchorInvocationDrain; if inseparable from payload, payload obligations also closed |
| Worker attempt slot | Executor/worker lifecycle owner | ExecutionTerminated AND SideEffectScopeClosed; attempt result/unknown outcome reconciled; writer fenced where it can publish asynchronously |
| Completion destination | Completion owner/coordinator | CompletionWriterFenced AND ResultReconciled AND RetryClosed for the destination generation |
| Reader/lease record | Reader's domain owner | Exact reader released after final access; no inference from worker termination unless the same attempt is the only reader and this is evidenced |
| Retirement ticket | Resource Coordinator under canonical retirement identity | Old generation no longer reachable by any consumer/reader; disposal/transfer terminal outcome reconciled; ticket identity cannot be replayed |
| Replay/idempotency record | Replay namespace owner | Contiguous safe compaction prefix; all results consumed/reconciled; old writers and producers fenced; no OutcomeUnknown gap |
| Quarantine record/charge | Semantic owner of quarantined object | The underlying object's complete release bundle is satisfied; deleting the record alone never releases the object |

## 5. Cross-document consistency checks

The following constraints are mandatory when applying the recovery matrix:

1. **Callback anchor versus payload:** preserve the two-lifetime model. Payload admission sealing and admitted-use drain do not prove ExternalNoFutureEntry or AnchorInvocationDrain.
2. **Worker versus reader:** ExecutionTerminated does not imply SourceReaderQuiescence unless the attempt inventory proves that the attempt held the only relevant reader and released it after its final access.
3. **Producer versus consumer:** MIDI/device producer callback quiescence does not prove that the audio consumer has drained already-published records.
4. **Result versus writer:** ResultReconciled does not retroactively prove CompletionWriterFenced; the destination must be protected against a late writer before reuse.
5. **Cancellation versus termination:** cancellation is a request. A cancelled or timed-out attempt remains charged until execution and side effects are closed.
6. **Recovery versus capacity:** recovery, compensation, quarantine and completion capacity must already be reserved before the irreversible boundary; no recovery-time allocation may be assumed.
7. **Physical bytes versus records:** count physical payload once by canonical ResourceID+generation; independently account leases, permits, attempts, completion destinations, retirement tickets and quarantine records.
8. **Persistent transfer:** OutcomeUnknown transfer retains one physical-byte charge and both ownership claims until same-identity destination receipt and source-ledger reconciliation establish one owner.

## 6. Planned test-oracle additions

These are proposed fixture descriptions, not new acceptance IDs and not executed tests:

- Recovery disposition cannot release a payload while an independent reader lease remains.
- Sealed payload admission with an unfenced external callback retains the dispatch anchor.
- Worker termination with an unfenced completion writer retains the completion destination.
- Result consumption with an old producer still able to retry retains replay identity.
- MIDI producer quiescence with queued old-generation records retains consumer/queue capacity.
- OutcomeUnknown ownership transfer cannot double-charge physical bytes or release either claim prematurely.
- Quarantine record cannot be cleared while the underlying object's release bundle is incomplete.
- Shutdown cannot seal if accepted-set identity/revision changes during validation.
- Disposal completion replay cannot decrement the same allocation or retirement ticket twice.

## 7. Open evidence and owner gates

- Q-T07: finite enforced byte and non-byte maxima, including quarantine and recovery headroom, remain open.
- Q-T16: decoder-private workspace and active-call/handle lifecycle evidence remain open.
- Q-T17: selected Standalone API proof for no-future-entry and in-flight callback return remains open.
- Q-T15: durable commit/recovery semantics remain open.
- Q-T01/Q-T03: framework/executor and supported macOS target remain open.
- AC-AUD-028: Global Freeze mixed-result policy remains owner-gated; no successful-subset or all-or-nothing behavior is inferred.
- Multiple-open-document and process-exit policy with unresolved external callback anchors remain open.

## 8. Decision consistency and scope

DEC-025 continues to govern embedded unsaved recording buffers and external library-sample references. DEC-042 continues to govern Freeze source-snapshot behavior; this audit does not decide mixed-result preparation policy. DEC-043 keeps active execution Standalone-first. DEC-004/026 continue to approve AU/VST3 as product formats, but host-specific work remains deferred.

The documentary baseline remains 7/66 Standalone readiness criteria and 124/124 R1 traceability links. These are not changed by this audit and do not represent executed tests or engineering closure.

No source code, DSP, Plugin Shell, UI, AU/VST3 host implementation/research, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or merge is performed or authorized.
