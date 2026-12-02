# Phase 3 — Admission, Materialization and Record-Capacity Cross-Document Consistency Audit

**Date:** 2026-12-02  
**Status:** Documentary consistency audit only. No contract is approved, implemented or verified by this document.  
**Execution scope:** macOS Standalone under DEC-043. AU/VST3 host engineering and host research remain deferred.  
**Reviewed branch:** `phase3/architecture-completion-audit`  
**Authority:** `DECISIONS_LOG.md`, especially DEC-017/018/020/025/028/040/042/043; the four source documents and blob identities below.

## 1. Purpose and reviewed sources

This audit checks whether the root-admission, pre-allocation permit, permit-lifecycle and finite-record-capacity documents express one coherent obligation model. It does not introduce a new runtime type, allocator, queue, synchronization primitive, capacity, API/ABI or acceptance ID.

| Source | Reviewed blob SHA | Role |
|---|---|---|
| `PHASE3_ADMISSION_CONTRACT_DEPENDENCY_AND_INTERFACE_SPECIFICATION.md` | `1416c1e765e30187dec3e738b447abb7d3fbe54a` | Cross-domain transaction order, receipts, fences and release predicates |
| `PHASE3_RESERVATION_ENFORCED_MATERIALIZATION_AUDIT.md` | `1d9804fa81092a4f8db2e543416cbfcd363f6a1a` | Permit-before-allocation and byte conservation |
| `PHASE3_MATERIALIZATION_PERMIT_LIFECYCLE_AND_IDEMPOTENT_ACCOUNTING_AUDIT.md` | `fbff62e401bd54c8a288c1300ea2d029ca414710` | Single-use permit state machine, replay identity and allocation lifetime |
| `PHASE3_BOUNDED_PERMIT_AND_COMPLETION_RECORD_CAPACITY_PROOF.md` | `c3457ae3b9904142ac772475299b15aa194e1176` | Symbolic record-slot maxima and safe slot coexistence/transfer |

A blob SHA pins file content, not a commit-wide snapshot, owner approval or implementation evidence. The four files were fetched from the same named branch during this audit; this table is a per-file provenance record.

## 2. Consistency result

**No direct semantic contradiction was found in the reviewed portions.** The documents can be read as a single ordered protocol:

1. Establish non-reusable root and operation identities.
2. Atomically admit the complete root/child overlap envelope, including terminal and recovery obligations.
3. Issue a single-use child permit by partitioning an existing root charge; do not charge the same bytes twice.
4. Reserve the permit, allocation/accounting representation and terminal outcome capacity before claim.
5. Validate domain-local state and destination capacity before the first side effect.
6. Claim once; keep the maximum extent and associated record capacity charged while allocation may be in flight or its outcome is unknown.
7. Reconcile a definitive result to the preassigned allocation identity and actual extent.
8. Keep permit terminalization separate from physical allocation disposal.
9. Dispose/reuse only after the applicable reader/callback/worker fences and domain release predicate are proven.
10. Close the root only after all children, replay obligations and transferred persistent-owner obligations are reconciled.

This ordering agrees with the cross-domain specification's distinction between admission, local admission, first side effect, outcome reconciliation, independent fences and release.

## 3. Cross-document invariant matrix

| Invariant | Root/interface specification | Materialization audit | Permit lifecycle | Capacity proof | Audit disposition |
|---|---|---|---|---|---|
| Root reservation precedes child work | Explicit ordered root envelope | Root must already own reservation | Permit issued only against live root | Root record/envelope retained | Consistent |
| Permit is not a second byte charge | Child capability partitions root envelope | Permit converts committed-unmaterialized bytes | Materialization converts permit maximum to allocation extent | Slot capacity is separate from byte ledger | Consistent; keep byte and slot ledgers distinct |
| No allocation before permit | Local admission precedes first side effect | Permit required before each allocation/growth | Claim is single-use | Claim requires pre-reserved accounting/outcome capacity | Consistent |
| Unknown outcome retains obligations | OutcomeUnknown retains possibly-live obligations | No post-hoc correction | Full permit maximum remains charged | In-flight/unknown retains all required slots | Consistent |
| Permit completion is not disposal | Independent release predicates | Allocation disposal follows reader quiescence | Permit terminalization and allocation lifetime are separate | Allocation record persists through disposal | Consistent |
| Replay cannot double-spend/release | Stable operation identity | Root identity retained | Idempotent transitions and generation binding | Replay records reclaimed only after proof | Consistent |
| Callback remains non-blocking | No RT wait/allocation/destruction/I/O | Coordinator consulted off RT | Record lifecycle is bounded non-RT work | Record capacity must exist before claim | Consistent as a proposed contract; no implementation evidence |
| Finite maxima are not assumed | Q-T07 and executor gates remain open | Numeric budgets remain open | No sequence/window maxima selected | Conditional proof; maxima OPEN | Consistent; no finite-capacity claim established |

## 4. Clarifications to preserve in future edits

These are editorial guardrails, not new decisions:

- **Two ledgers, one physical accounting model:** byte extents and non-byte record slots are distinct capacity dimensions. The backing bytes of pools/tables/queues are still charged once by physical allocation identity. Do not add a permit's byte extent twice when it is converted into a materialized allocation.
- **Permit slot versus allocation slot:** an in-place slot transfer is conditional, not the default. Until the coexistence proof for the exact state transition is satisfied, reserve both representations where they may coexist.
- **Completion capacity versus completion visibility:** reserving a destination proves that an outcome can be represented; it does not prove that a worker has stopped writing or that the consumer has observed the result. Writer fencing and result consumption remain separate predicates.
- **Cancellation versus no-allocation evidence:** cancellation of a claimed attempt does not prove that no block was created. Only a definitive no-block result may return the unused permit extent.
- **Queue empty versus producer quiescent:** an empty queue is not proof that a producer can no longer publish. Producer closure, callback return, consumer drain and reader quiescence remain independent where applicable.
- **Generation identity versus ordering:** generation equality/fencing must not be silently replaced by numeric greater-than comparisons or by wraparound assumptions.

## 5. Remaining proof gaps (not contradictions)

1. **Finite maxima:** root concurrency, per-domain child operations, in-flight attempts, outcome records, replay retention, disposal records and persistent-owner obligations remain symbolic. Q-T07 and the capacity proof's conditional inputs remain open.
2. **Writer-fence evidence:** the documents define what must be fenced, but no selected worker/executor topology or concrete completion-writer fence is established.
3. **Opaque decoder workspace:** project-owned allocations can be permit-enforced; opaque backend workspace still requires reliable API evidence or an explicit unknown disposition. It cannot be treated as zero.
4. **Root-to-persistent-owner handoff:** live allocations may outlive the root, but the exact finite persistent-owner envelope and transfer proof remain open.
5. **Global Freeze mixed result:** DEC-042 product semantics remain authoritative; AC-AUD-028 still gates the mixed preparation/commit policy. This audit does not choose successful-subset, all-or-nothing or deferral.
6. **Multiple documents:** root/document concurrency limits and ordering remain owner-gated. No numeric root count is inferred.
7. **Verification:** RES-MAT/RES-REPLAY/RES-COEX and related fixtures remain planned. No tests, stress runs, memory measurements or benchmarks were executed.

## 6. Product and execution-boundary reconciliation

- DEC-017/018: four independent R1 layers; Granular + Sampler only. No scope expansion.
- DEC-020/025/028/040/042: live input, embedded unsaved recording/Freeze state, six-minute stereo sample target subject to feasibility, mono-input centering and approved Freeze semantics remain unchanged.
- DEC-043: macOS Standalone is the active execution scope.
- DEC-004/026: AU and VST3 remain approved product formats, but this audit does not activate host research, host APIs, AU/VST3 implementation or cross-host testing.
- No DSP, Plugin Shell, framework lock-in, numeric resource budget, benchmark, hardware test, Phase 5 execution, merge or readiness-gate closure is authorized or claimed.

## 7. Next action

The highest-value next documentary step is a **finite-input dependency ledger** for Q-T07/SG-05/SG-07/SG-10: enumerate every symbolic maximum used by the root, child, permit, replay, attempt, completion, allocation, retirement and persistent-owner proofs; identify its authority class (P/A/C/M/O), enforcing point, and prerequisite. Keep every value OPEN until its required source exists. Do not convert the ledger into guessed constants or a benchmark plan.

**Disposition:** cross-document semantics are consistent at the reviewed revisions; finite-capacity, liveness, writer-fence and implementation proofs remain OPEN. No readiness criterion is closed.
