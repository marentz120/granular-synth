# Phase 3 — Conditional-Cell Execution Descriptor and Result Taxonomy

**Version:** 0.1 — test-design contract (2026-11-30)  
**Status:** Proposed documentation contract only. No executable harness, test implementation, platform guarantee, finite capacity, owner policy or readiness-gate closure is approved.  
**Scope:** macOS Standalone under DEC-043. AU/VST3 remain approved R1 product formats under DEC-004/026; host-specific execution descriptors and host engineering remain deferred.  
**Authority:** DEC-025/028/039/040/042/043; AC-AUD-028; Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17; SG-00…SG-11; IF-01/03/05/06/07/09/11/12.  
**Normative inputs:** [Conditional Cell Prerequisite and Evidence-Gate Matrix](PHASE3_CONDITIONAL_CELL_PREREQUISITE_AND_EVIDENCE_GATE_MATRIX.md), [State/Cut Cell-to-Oracle Traceability](PHASE3_STATE_CUT_CELL_TO_ORACLE_TRACEABILITY_AND_RESIDUAL_COVERAGE_AUDIT.md), [Phase 5 Test Design Backlog](PHASE5_TEST_DESIGN_BACKLOG.md), [Capacity Dimension Ownership and Source Closure Register](PHASE3_CAPACITY_DIMENSION_OWNERSHIP_AND_SOURCE_CLOSURE_REGISTER.md).

## 1. Purpose and boundary

The existing state/cut register has 98 documentary cells: 57 Reachable, 39 Conditional and 2 contract-based N/A. The 96 applicable R/C subcases already have stable keys of the form `RES-CELL-xx/FC-y`. The conditional-cell prerequisite matrix defines when each of the 39 C cells exists and which evidence gates constrain its claims.

This document defines a common **logical test descriptor** and **claim-level result taxonomy** so future test work can be prepared and reported consistently without confusing:
- a scenario that did not occur with a passing test;
- an unclosed external/owner gate with an executable model assertion;
- a design-ready fixture with an executed test;
- a model result with platform, durability, capacity, liveness or hardware evidence;
- a successful assertion with proof that all resources may be reclaimed.

**This is not a runtime interface, wire format, ABI, test harness implementation or authorization to execute Phase 5.** Field names below are documentation labels only. No serialization, language type, ID width, queue, executor, synchronization primitive or storage layout is selected.

## 2. Identity and descriptor granularity

1. Reuse the existing `RES-CELL-xx/FC-y` key for each cell-level scenario. Do not mint a second fixture or acceptance ID for the same cell.
2. Keep `RES-FSC-01…18` as separate composite-overlap fixtures; they are not aliases for individual cells.
3. A descriptor may contain multiple independently gated assertion claims. Each claim receives its own disposition/result record. Do not collapse a model-eligible claim and an owner/platform-blocked claim into one misleading scenario-level PASS.
4. Every actual execution attempt receives a new `ResultAttemptID`. Re-running a descriptor never overwrites a prior result. A retry of the *system operation under test* retains the original canonical operation identity as required by the architecture contracts; a test-run attempt identity is separate.
5. A child operation inherits its root reservation envelope unless the descriptor explicitly identifies a separately admitted extension. Do not double-charge inherited root capacity.
6. Every asynchronous identity is included only where applicable, but when present it is exact and generation-bound: RootID/RootGeneration, OperationID, TransactionID, ParticipantID, AttemptID, WriterGeneration, CompletionDestinationID/Generation, ResourceID/Generation, LeaseID/ReaderGeneration, ProducerEpoch, QueueSetGeneration, Registration/Anchor/Payload generation, TransferID and ManifestID.

## 3. Logical descriptor fields

| Field group | Required content | Validation rule |
|---|---|---|
| Descriptor header | Schema/document revision; existing cell key; state ID; failure-cut ID; R/C classification; source document references | Cell key and classification must match the canonical 14 × 7 matrix. No new formal acceptance ID. |
| Provenance | Source commit SHA; relevant source paths/sections; source blob revisions where available; backlog revision; decision references | Mutable branch names/URLs alone are insufficient for a closure claim. A result must identify the exact source commit it exercised. |
| Trigger predicate | Exact overlap, accepted operation set, revision race, partial commit, ambiguous outcome or shutdown condition needed to instantiate the cell | If false, the claim is Not Applicable for that run, never Passed. |
| Initial state | Domain states, authoritative predecessor/successor, accepted participants and ownership/retention facts | Must be sufficient to reproduce the trigger without relying on UI timing or an unstated policy. |
| Identity tuple | Applicable canonical operation/transaction/participant/resource identities and namespace generations | No pointer, slot index, endpoint label, timeout or generic “done” flag substitutes for identity/generation. |
| Revision tuple | Expected and observed domain revisions, ledger revision and any source watermark relevant to the cut | A stale revision is rejected before ledger/domain mutation; never rebind to a newer generation. |
| Gate set | SYN, CAP, PERSIST, DECODE, PLATFORM, OWNER, ROOT-OWNER and/or LIVE, with the exact claim each gate controls | A gate blocks only the claim it owns. One blocked platform claim does not suppress an independent deterministic model claim. |
| Validation scope | MODEL, CORE, PLATFORM, DURABILITY, CAPACITY, LIVENESS, HARDWARE or MEASUREMENT | Each claim declares its own scope. A lower-scope result cannot satisfy a higher-scope gate. |
| Fault injection | Named cut boundary, before/after linearization relation, injected event/result and deterministic schedule controls | Injection must not invent an impossible ordering or claim an OS/durable side effect that the model did not perform. |
| Reservation footprint | Canonical reservation/ledger references; identity-unioned ResourceID set; distinct non-byte record classes; expected saturation boundary | Physical bytes are charged once per ResourceID/allocation generation. Independent leases, anchors, queue slots, jobs, attempts, completion/reconciliation, retirement, disposal and quarantine remain distinct unless a coexistence proof says otherwise. |
| Oracle claims | Claim ID local to the descriptor; precondition; invariant; forbidden outcome; expected owner receipt; exact release/reuse predicate | Every assertion has one authoritative owner and a gate/scope. Status or UI text cannot substitute for an owner receipt. |
| Cleanup disposition | Retain, reconcile, transfer, retire, dispose or quarantine; exact identity and release evidence | Timeout, cancellation, queue-empty, stop/unregister, result visibility or test teardown alone never authorizes release. |
| Environment | Required OS/API/framework/device/format profile and known/unknown status | Unknown platform target/API is recorded as a blocker, not silently defaulted. |
| Determinism | Seed, event ordering, schedule trace, replay inputs and expected trace digest where applicable | The seed and schedule are evidence metadata, not product identity or a platform guarantee. |

### 3.1 Claim-level gates

A descriptor must split assertions whenever they require different evidence. Examples:
- A deterministic model can prove that a stale generation is rejected before ledger mutation; it cannot prove that Core Audio stops future callback entry.
- A core-level ownership test can prove that a reader lease is retained until an explicit release receipt; it cannot prove the selected decoder's private workspace maximum.
- A persistence model can prove same-identity reconciliation; it cannot prove crash durability or atomic file replacement.
- A symbolic capacity model can prove arithmetic conservation; it cannot establish a finite bound until every maximum has an approved source and enforced pre-boundary limit.

## 4. Claim-level result taxonomy

The canonical dispositions are:

| Status | Meaning | Permitted evidence |
|---|---|---|
| **NOT_APPLICABLE** | The descriptor's trigger predicate is false for this run, or the documented transaction contract makes this claim inapplicable | Record the evaluated predicate and reason. Never count as Passed or as coverage of a triggered scenario. |
| **BLOCKED** | The trigger exists, but one or more gates, prerequisites, selected environment details or evidence sources required by this claim are not closed | Name each blocking gate and missing artifact/decision. No execution result is implied. |
| **ELIGIBLE** | Trigger and all prerequisites for this claim are present; the required harness/environment and evidence authority are available; execution has not started | Readiness only. Not a test result and not a pass. |
| **RUNNING** | An eligible claim has begun under a recorded run/attempt identity | Must retain the exact descriptor revision, source commit, environment and schedule/seed. |
| **PASS** | The claim's oracle was evaluated by an actual execution at the declared scope and every required assertion held | The result closes only that claim at that exact scope and revision. |
| **FAIL** | A valid execution at the declared scope produced an oracle violation | Preserve trace, identities, revisions and retained-resource state. Do not repair the result by relabeling it Inconclusive. |
| **INCONCLUSIVE** | Execution occurred, but the harness, instrumentation, nondeterminism, missing receipt or environment drift prevented a defensible PASS/FAIL decision | Preserve partial evidence and unresolved obligations; create a new attempt for a rerun. |

### 4.1 Allowed transitions

- A claim is assessed as NOT_APPLICABLE, BLOCKED or ELIGIBLE from its trigger and gate evaluation.
- ELIGIBLE may transition to RUNNING only after the exact run environment and source revision are frozen.
- RUNNING terminates as PASS, FAIL or INCONCLUSIVE.
- BLOCKED may become ELIGIBLE only after the named prerequisite/evidence is supplied and revalidated.
- A false trigger may be recorded as NOT_APPLICABLE even if other claims in the same descriptor are ELIGIBLE.
- A completed result is immutable. A rerun creates a new ResultAttemptID and result record; it does not rewrite history.
- No direct transition from NOT_APPLICABLE, BLOCKED or ELIGIBLE to PASS is permitted.

## 5. Scope-specific evidence rules

| Validation scope | What a PASS may establish | What it cannot establish by itself |
|---|---|---|
| MODEL | Deterministic state transition, identity, revision, accounting and policy-neutral oracle behavior in the model | Production implementation, OS callback behavior, finite real capacity, durability or liveness |
| CORE | Framework-independent implementation behavior under the tested build/configuration | macOS/Core Audio/Core MIDI guarantees or hardware behavior |
| PLATFORM | The exact selected platform/API behavior observed under the pinned OS/API/target and test | Durability, untested device matrices, unmeasured memory maxima or owner policy |
| DURABILITY | The specified persistence/commit/recovery behavior under the recorded storage/failure model | Real-time callback safety or unmeasured process-memory capacity |
| CAPACITY | Enforced finite maxima and saturation behavior for the exact dimensions and configuration evidenced | Other dimensions, configurations or workload envelopes not covered |
| LIVENESS | Bounded service/fairness properties under an explicit scheduler/workload model | Safety of unrelated domains or an untested production executor |
| HARDWARE | Behavior on the named physical device/configuration and recorded environment | Generalization to all devices or OS versions |
| MEASUREMENT | Only the explicitly authorized measured quantity, workload and configuration | Unmeasured maxima or a universal product capacity |

A PASS at MODEL or CORE scope never closes Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17 unless the specific gate's own evidence requirements are independently met. MEASUREMENT remains unauthorized by this PR; no benchmark or process-memory measurement may be scheduled from a descriptor alone.

## 6. Worked descriptor examples

These examples are contract illustrations, not executable payloads or approved schemas.

### 6.1 FS-09 × FC-3 — Global Freeze mixed preparation

- **Existing key:** `RES-CELL-09/FC-3`; classification C.
- **Trigger:** all four approved Global Freeze participants are accepted and at least one participant's prepare/commit outcome differs from another's.
- **Policy-neutral MODEL claim:** retain all four participant identities, record each exact outcome, and prevent an aggregate success from being synthesized. This claim may become ELIGIBLE when the deterministic trigger is instantiated.
- **Policy-dependent aggregate claim:** successful-subset versus all-or-nothing disposition is BLOCKED by OWNER / AC-AUD-028. No result may choose either policy.
- **Forbidden shortcut:** do not infer policy from DEC-042's logical boundary or from a successful model run.

### 6.2 FS-06 × FC-6 — shutdown with an old device callback

- **Existing key:** `RES-CELL-06/FC-6`; classification C.
- **Trigger:** shutdown begins while an old registration/anchor, in-flight invocation or audio-consumer reference may remain.
- **MODEL claim:** retain the exact anchor/payload/resource identities and withhold clean status while the model's required predicates remain open.
- **PLATFORM claim:** proving external no-future-entry and in-flight callback return is BLOCKED until Q-T03/Q-T17 have selected and evidenced the exact API/target contract.
- **CAPACITY claim:** finite anchor/payload/consumer maxima are BLOCKED by Q-T07 until source, unit, lifetime and enforced bound are recorded.
- **Forbidden shortcut:** stop/destroy/timeout or a zero observed counter at one instant is not a universal callback-quiescence proof.

### 6.3 FS-02 × FC-4 — ambiguous Save durable acknowledgement

- **Existing key:** `RES-CELL-02/FC-4`; classification C.
- **Trigger:** the exact Save destination may have committed while its acknowledgement is absent/ambiguous.
- **MODEL claim:** reconcile the same Save/TransactionID, snapshot generation and destination; do not create a second Save or advance a newer watermark.
- **DURABILITY claim:** actual container/commit/crash-recovery semantics remain BLOCKED by Q-T15 until the selected format and durability evidence are approved.
- **CAPACITY claim:** finite terminal/reconciliation/staging maxima remain BLOCKED by Q-T07 until sourced and enforced.
- **Forbidden shortcut:** serializer return, footer construction, timeout or caller retry is not proof of durable commit.

## 7. Result record and provenance

Each executed claim result must retain, at minimum:

- ResultAttemptID and claim key;
- descriptor/cell key and descriptor revision;
- exact source commit SHA and relevant source blob revisions;
- test implementation commit/build identifier;
- validation scope and gate set evaluated;
- evaluated trigger/prerequisite outcomes;
- environment/API/device/configuration identity, including unknown fields;
- canonical operation/participant/resource identities and generations;
- expected/observed domain and ledger revisions;
- reservation and identity-unioned resource occupancy before/after;
- fault-injection point, seed and schedule/event trace;
- oracle outcome and authoritative owner receipts;
- independent writer/producer/callback/consumer/reader/disposal evidence;
- artifact references (logs, traces, crash/persistence artifacts) and their hashes;
- status, reason, timestamp and reviewer/approval authority where required.

If the result is BLOCKED or INCONCLUSIVE, retain the exact missing gate/evidence and unresolved identities. Do not replace an absent artifact with a narrative assertion.

## 8. Resource retention and test teardown

- The test harness is not a privileged owner and cannot release production/model resources merely because a test ended.
- Every teardown follows the same exact identity and release predicates as the system contract.
- OutcomeUnknown retains the same operation/participant/destination identities and charges until reconciled.
- A failed fence, missing receipt or uncertain writer/reader/callback/consumer state moves the affected obligation to retained/quarantined ownership; no timeout-based cleanup.
- Physical bytes are deduplicated by ResourceID/allocation generation. Non-byte records remain separately accounted unless an atomic in-place lifetime proof is documented.
- A test that cannot safely establish cleanup ends INCONCLUSIVE or FAIL according to the oracle and preserves the retained-resource evidence. It must not silently report a clean teardown.

## 9. Descriptor validation checklist

Before a claim may be ELIGIBLE, verify:

1. Existing cell key, state ID, cut ID and R/C/N/A classification match the canonical matrix.
2. The exact trigger predicate is explicit and can be evaluated.
3. All applicable canonical identities and generations are present; no identity is rebound across a generation.
4. Expected domain and ledger revisions are explicit.
5. Every assertion is split by evidence scope and owner.
6. All required gates are named; no owner/platform/durability/capacity gate is inferred closed.
7. Fault injection is tied to a feasible before/after-linearization point.
8. Root/child reservation inheritance is explicit; no double reservation is introduced.
9. Physical ResourceIDs are deduplicated; independent non-byte obligations remain distinct.
10. Every oracle has an authoritative owner receipt and exact forbidden outcomes.
11. Reclamation predicates are independent and explicit.
12. Environment/API/device unknowns remain visible.
13. Result provenance can pin exact source and test implementation revisions.
14. Teardown preserves unresolved/quarantined ownership.
15. The descriptor does not authorize benchmark, hardware testing, Phase 5 execution or implementation beyond the separately approved scope.

## 10. Coverage and current disposition

- The canonical 14-state × 7-cut matrix remains 98 cells: 57 R, 39 C and 2 N/A.
- The 39 conditional cells retain their existing `RES-CELL-xx/FC-y` keys and activation predicates.
- The 96 R/C cell subcases and 18 RES-FSC composite fixtures remain planned only.
- This descriptor contract adds **no new fixture IDs, formal acceptance IDs, product decisions or readiness criteria**.
- No claim has been executed. No PASS, FAIL, platform, durability, capacity, liveness, hardware or measurement evidence is asserted.
- Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124.
- AC-AUD-028 and multiple-open-document policy remain owner-gated. Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17 remain open as applicable.

## 11. Explicit non-authorization

This document does not authorize source code, DSP, Plugin Shell, UI, AU/VST3 host implementation or prototype, benchmark, process-memory measurement, hardware test, Phase 5 execution, release or PR merge. DEC-043 Standalone-first remains in force; host-specific AU/VST3 work remains deferred.
