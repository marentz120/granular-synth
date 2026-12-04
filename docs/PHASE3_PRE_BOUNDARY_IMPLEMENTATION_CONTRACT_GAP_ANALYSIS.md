# Phase 3 — PRE-BND Implementation Contract Gap Analysis

**Status:** documentary contract analysis; no implementation or branch synchronization performed  
**Baseline:** repository state reviewed 2026-12-01; PR #6 documentation line and the separately stacked implementation PRs #14–#18  
**Authority:** DEC-043 Standalone-first; PRE-BND-01…14 canonical inventory; current approved product decisions remain in DECISIONS_LOG.md

## 1. Purpose and evidence boundary

This analysis translates the existing PRE-BND contracts into the narrowest contracts that can be supported by the implementation artifacts actually described in PRs #14–#18. It deliberately distinguishes:

- **Implemented narrow primitive:** a concrete value/view contract with reported tests.
- **Architectural contract only:** a requirement defined in Phase 3 documents but no corresponding executable admission mechanism evidenced in the inspected PR descriptions.
- **Owner/platform blocked:** the contract cannot be finalized without an unresolved decision or platform evidence.
- **Not in scope:** deferred host/DSP/worker functionality.

A PR description is evidence of the PR's stated contents and reported verification, not an independent reproduction of its tests. Linux-local results are not macOS, hardware, callback-safety or real-time evidence.

## 2. Existing implementation surface (as reported by PRs)

| PR | Concrete surface | Narrow claim supported | Explicitly not supported |
|---|---|---|---|
| #14 | C++20 CMake core target, headless CTest foundation | Build/test foundation on the reported Linux toolchains | Framework/deployment-target approval, device lifecycle, DSP, host APIs |
| #15 | FrameCount, SampleOffset, Generation, LayerIndex, SampleRate | Value representation and factory validation; four-layer index bound | Supported device/rate/buffer matrix, admission, parameter registry, resource budgets |
| #16 | BasicAudioBusView<float/const float>, mono/stereo layouts | Borrowed bus view and exact extent validation | Process callback, ownership beyond call, queue, allocation policy |
| #17 | ProcessBlockView, fixed four layer outputs/routes, borrowed physical input list and optional BlockContext | Coherent borrowed process-call envelope and extent validation | Callback implementation, event ordering, device integration, allocation/admission policy |
| #18 | RenderCapacity and ProcessBlockView capacity/generation checks | Inclusive frame-capacity check and exact generation equality at the process-block boundary | Global reservation, pool admission, callback registration/fencing, lifecycle reclamation |

PR #18 reports Debug/Release GCC and Clang tests, ASan/UBSan, clang-tidy and mutation checks on Linux. These remain claims from the PR description; they do not establish macOS/CoreAudio or hardware evidence. The macOS runner correction is a CI configuration change, not Q-T03 deployment-target approval.

## 3. Contract gap matrix

| PRE-BND | Existing narrow primitive | Missing contract needed for closure | Current classification |
|---|---|---|---|
| 01 Root/document creation | None in #14–#18 | Root ReservationID, atomic vector reservation, root slot claim, child-headroom accounting, close/transfer receipt | ARCHITECTURE-ONLY |
| 02 Decode/materialization | FrameCount/SampleRate/Generation value types | Single-use permit, bounded decoder workspace, allocation identity, chunk admission, decoder disposal and reader-quiescence proof | EVIDENCE-BLOCKED (Q-T16/Q-T07) |
| 03 Restore/migration | Value types and borrowed views only | Candidate reservation, old+new peak overlap, staging/opaque workspace bound, atomic publication and rollback/recovery receipts | ARCHITECTURE-ONLY; Q-T15/Q-T16 |
| 04 Save/export | Borrowed views only | Generation-bound reader lease, bounded snapshot/output destination, writer fencing, durable outcome reconciliation | DECISION/EVIDENCE-BLOCKED (Q-T15) |
| 05 Recording activation | ProcessBlockView is not a recording writer | Pinned/writable page reservation, writer/finalization records, completion destination and reader-aware release | ARCHITECTURE-ONLY; Q-T07 |
| 06 Global Freeze | Product capability and freeze semantics exist in decisions/specs | Four-participant pre-reservation, descriptor/command capacity, participant result reconciliation; mixed-result preparation remains separately gated | OWNER-BLOCKED (AC-AUD-028) plus implementation gap |
| 07 Structural publication | Generation and borrowed process envelope only | Bounded command/publication/retirement records, immutable payload ownership, consumer disposition and exact-generation reclamation | ARCHITECTURE-ONLY |
| 08 Worker/executor dispatch | No worker/executor implementation in #14–#18 | Job/attempt/completion reservation, termination and side-effect closure, result consumption/reconciliation | DEFERRED/BLOCKED; worker activation is outside active R1 scope |
| 09 Device/render activation | RenderCapacity and exact Generation validation (#18) | Callback anchor reservation, external registration fence, in-flight drain, generation overlap reservation and non-RT reclamation | PARTIAL-PRIMITIVE; Q-T17/Q-T01/Q-T03 |
| 10 MIDI producer/queue activation | LayerIndex/Generation values only | Producer anchor, bounded queue-set reservation, connect fence, callback drain and consumer-generation drain | ARCHITECTURE-ONLY; Q-T17 |
| 11 Voice/grain admission | FrameCount/LayerIndex/RenderCapacity | Preallocated voice/grain slot pools, per-slot claim, fixed scratch, bounded overload policy and capacity evidence | PARTIAL-PRIMITIVE; Q-T07 |
| 12 Retirement/disposal | No retirement/disposal mechanism in #14–#18 | Retirement ticket and completion reservation, non-RT disposal, writer/reader fencing, exact-once byte release | ARCHITECTURE-ONLY |
| 13 Callback-context registration/payload use | Generation value and equality predicate only | Stable callback anchor, linearizable payload admission, external no-future-entry fence, admitted-use drain and quarantine | EVIDENCE-BLOCKED (Q-T17) |
| 14 Shutdown seal/close-only dispatch | No shutdown manifest or close-only executor in #14–#18 | Accepted-operation snapshot/revision, serialized seal, bounded close-only work/results, callback/read/write drain and terminal reconciliation | ARCHITECTURE-ONLY; platform evidence required |

**Interpretation:** PRE-BND-09 and PRE-BND-11 have useful low-level primitives, not completed admission boundaries. No PRE-BND row is VERIFIED by the inspected implementation PRs.

## 4. Minimum contract vocabulary (no API selection)

The following terms are normative concepts for future interface review, not proposed C++ class or method names:

1. **Reservation receipt** — identifies the root/bundle, generation, ledger revision and complete set of charged dimensions.
2. **Local admission receipt** — proves that the domain accepted the exact reservation before its first side effect.
3. **Side-effect boundary** — the earliest allocation, publication, registration, activation, write, dispatch or externally visible mutation.
4. **Failure receipt** — records rejection before side effect, or preserves the same operation identity and charged destination when outcome is unknown.
5. **Release receipt** — identifies the domain-specific fence/drain/consumer/writer/disposal facts that permit each obligation to be reconciled.
6. **Evidence receipt** — pins source revision, target/configuration, deterministic fixture revision, oracle and observed result.

These receipts are evidence concepts only. This analysis does not select a serialization format, ABI, token width, allocator, lock-free primitive, executor, queue, callback fence or C++ API.

## 5. Cross-cutting invariants to carry into interface design

- Validation is not admission. A valid FrameCount, bus extent, Generation or RenderCapacity does not reserve memory, queue slots, jobs, callbacks or reclamation records.
- The global coordinator owns atomic shared-ledger reservation; the domain owns local semantic admission and release evidence.
- Every applicable dimension must be reserved as one bundle before the earliest side effect. Partial activation is not success.
- ResourceID accounts physical bytes once; leases, attempts, callback anchors, queue slots and completion destinations remain separate non-byte obligations.
- Generation equality rejects stale/mismatched work but does not prove callback quiescence, reader drain or safe physical reuse.
- RT callbacks must not call a global coordinator, allocate/free, wait/join, perform unbounded logging or reclaim storage.
- Unknown outcomes retain their reservation/destination until same-identity reconciliation or explicit quarantine.
- B_opaque is not zero; Q-T16 prevents a complete process-memory bound.
- A CI runner version is not a deployment target. Linux tests are not macOS/CoreAudio/hardware evidence.

## 6. AU/VST3 boundary

DEC-004/026 keep AU and VST3 in the approved product-format scope. DEC-043 keeps current Phase 3 execution Standalone-first. Therefore this contract analysis does not define AU component types, VST3 component/controller topology, bus arrangements, host state callbacks, numeric host parameter IDs, host certification or format-specific live-input behavior. Those interfaces remain deferred until the Standalone readiness gate and their applicable technical decisions are authorized. Standalone contracts should avoid embedding host-specific assumptions, but no future host ABI is selected here.

## 7. Build-foundation and branch synchronization boundary

The current evidence still identifies competing A0 and Milestone A/B build foundations. PR #18 recommends porting selected A0 safeguards into the Milestone A/B line before retiring A0, but the recommendation is not owner authorization. This document does not copy files, merge, rebase, cherry-pick, retarget PRs or alter branch ancestry. The implementation contracts above are evaluated against the separately stacked PR descriptions only.

## 8. Closure criteria

A PRE-BND row can advance beyond documentary/partial status only when all applicable items are present:

- exact implementation symbol and source commit on the owner-selected implementation line;
- complete reservation dimensions and immutable identity/revision;
- local claim proven before first side effect;
- deterministic negative-path oracle proving no side effect on rejection;
- outcome-unknown retention/reconciliation behavior;
- domain-specific release/fence predicate and exact-once accounting;
- fixture revision and actual result in the approved target/configuration;
- independent domain and platform evidence where required.

No test is authorized or claimed as executed by this document. Existing PR test reports retain their original scope.

## 9. Product and scope consistency

- DEC-017/018 preserve exactly four R1 layers and Granular/Sampler engines.
- DEC-020/025/042 preserve live-input/Freeze/recording and persistence product semantics; technical serialization and mixed-result policy are not inferred.
- DEC-043 preserves Standalone-first execution.
- DEC-057…060 and the PR #13 requirements reconciliation do not authorize DSP, host implementation, resource maxima or build-stack synchronization.
- Q-T01, Q-T03, Q-T07, Q-T12, Q-T15, Q-T16 and Q-T17 remain open as applicable; AC-AUD-028 and multiple-open-document policy remain owner-gated.
- Documentary readiness remains 7/66 and R1 traceability remains 124/124. No readiness gate is closed.

**Conclusion:** the current core stack provides sound low-level value/view/process-envelope primitives, including frame-capacity and generation validation. It does not yet provide the reservation/admission/retirement/callback/shutdown contracts required to close PRE-BND-01…14. No code, DSP, Plugin Shell, AU/VST3 host implementation, benchmark, hardware test, Phase 5 execution, merge or branch synchronization was performed.
