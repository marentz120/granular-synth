# Phase 3 RenderCapacity Implementation-to-Contract Evidence Crosswalk

**Date:** 2026-12-02  
**Status:** Documentary reconciliation of PR #18 against the active Standalone admission and memory contracts.  
**Source implementation:** PR #18, head `fb6ce0cd317aed1df29fefd83bae48582da872c4`.  
**Source files:** `include/granular/core/render_capacity.hpp` (blob `411b3fe6240e0cddea424688c9fe700006a6998e`), `include/granular/core/process_block_view.hpp` (blob `3e3830f312251bc8a516ef68653704ab584068ca`), `tests/render_capacity_tests.cpp` (blob `8b0ec73d6f1e2928adf8630d2c664be8f07ed44b`).  
**Authority:** DEC-017/020/025/028/040/042/043 and the active Phase 3 Resource Coordinator / Memory Admission contracts.  
**Scope:** Documentation only. No code, DSP, Plugin Shell, host adapter, benchmark, hardware test or Phase 5 work.

## 1. Executive result

PR #18 supplies a useful **local render-call validation primitive**:

- a non-zero declared maximum frame count;
- an associated generation identity;
- inclusive frame-count admission (`frames <= max_frames`);
- exact generation equality;
- ProcessBlockView validation before exposing its borrowed bus envelope.

It does **not** implement or prove the Phase 3 global memory-admission contract. In particular, a `RenderCapacity` value is not a reservation token, does not identify an allocation, does not prove that scratch storage was sized to the declared maximum, and does not account for concurrent candidate/active/retiring resources.

The correct evidence classification is therefore:

- **Implemented in PR #18:** scalar frame-capacity and generation predicates; process-block envelope checks.
- **Tested as reported by PR #18:** value/predicate boundaries and independent invalid-envelope cases in the listed local Linux toolchains.
- **Not established:** reservation enforcement, materialization permits, byte accounting, scratch ownership/size correspondence, callback quiescence, reader leases, safe reclamation, or platform verification.

No Phase 3 readiness gate is closed by this crosswalk.

## 2. Source-level observations

### 2.1 RenderCapacity

The source factory rejects only `max_frames == 0`. For a non-zero value it stores `FrameCount` and `Generation`. `admits()` compares frame counts inclusively; `is_current_for()` compares generation by exact equality.

The type is trivially copyable and its methods are constexpr/noexcept. The source comments correctly avoid imposing generation ordering or rollover semantics.

**Important boundary:** the type accepts the maximum as caller-supplied input. It contains no allocator, buffer extent, reservation identity, byte count, configuration owner, or proof that a corresponding prepared resource set exists.

### 2.2 ProcessBlockView

Creation checks, in order:

1. capacity generation equals the supplied active generation;
2. requested frames fit the declared capacity;
3. main output, each layer output, each physical input and each logical layer input has the exact requested frame extent.

It then stores non-owning views and a borrowed context pointer. The implementation adds no allocation, locking or I/O.

The view validates the shape of the current call. Its borrowed-lifetime contract remains scoped to the active process call; it does not extend bus or context lifetime.

### 2.3 Tests and reported verification

The PR adds compile-time and runtime checks for zero/non-zero capacity, inclusive boundaries, oversized values, exact/older/newer generation equality, integer extremes and value equality. Process-block tests isolate individual invalid fields and cover output/input extent mismatches.

PR #18 reports GCC/Clang Debug and Release, ASan/UBSan and clang-tidy results on Linux, plus nine killed mutations. These are PR-reported local results, not independently rerun in this documentation task. The PR explicitly states that earlier macOS checks were cancelled due to an unsupported runner label; changing the workflow runner to macOS 15 is not deployment-target approval or proof of a successful run.

## 3. Contract crosswalk

| Phase 3 contract | Evidence in PR #18 | Classification | Remaining proof |
|---|---|---|---|
| Prepared render maximum exists | Caller supplies non-zero `FrameCount` | Partial | Tie value to the exact prepared resource/configuration transaction |
| Active configuration identity | Exact `Generation` equality | Implemented locally | Owner of generation issuance, rollover, stale-work fencing and reuse |
| Per-call frame bound | `frames <= max_frames` | Implemented locally | Adapter-specific over-capacity disposition and safe output behavior |
| Bus extent consistency | Exact frame extents for all exposed views | Implemented locally | Host/device negotiation and lifetime evidence |
| Scratch storage sized for capacity | Comment describes caller-prepared storage | Not established | Allocation identity, actual extent and configuration-to-buffer binding |
| Global physical-byte reservation | No ledger interaction | Absent | Resource Coordinator atomic bundle admission |
| Pre-materialization permit | No permit or allocation operation | Absent | Root-generation-bound permit before every owned allocation/growth |
| Reservation-to-materialization conservation | No allocation identity or reconciliation | Absent | Idempotent claim/materialize/failure/release evidence |
| Candidate/active/retiring overlap | No lifecycle accounting | Absent | Feasible-overlap capacity vector and retirement/completion reservations |
| Reader lease / callback quiescence | No reader or callback accounting | Absent | Independent source-reader, callback-producer and audio-consumer fences |
| Safe reclamation / shutdown | No ownership or disposal API | Absent | Release predicates, completion-writer fencing and shutdown evidence |

## 4. Required integration rule

Treat `RenderCapacity` as a **local validation descriptor subordinate to an already admitted prepared configuration**. It must not become the admission authority.

Before a future implementation can claim that a render configuration is admitted:

1. the non-RT root transaction must reserve the complete incremental byte and non-byte envelope;
2. each owned scratch/workspace allocation must obtain its materialization permit before allocation;
3. the resulting allocation identity and actual extent must reconcile against that reservation without double charging;
4. the prepared render descriptor must be bound to that exact configuration/resource generation;
5. publication must retain predecessor resources and all required retirement/completion capacity until readers and callbacks are independently quiescent;
6. only then may the active configuration expose a matching RenderCapacity to the process-call validator.

A scalar generation match is necessary for rejecting a stale process envelope, but is not proof that the old generation has no outstanding obligations. Likewise, a frame-count fit is not proof that the declared capacity's backing storage exists or is globally affordable.

## 5. Capacity accounting clarification

The existing Memory Admission audit distinguishes borrowed host/device buses from engine-owned scratch. PR #18's ProcessBlockView contains borrowed views and does not allocate staging storage. Therefore:

- do not charge borrowed bus payloads as engine-owned allocations merely because they are represented by views;
- do charge any future engine-owned staging, conversion, per-layer working plane, crossfade buffer or workspace by allocation identity;
- do not infer scratch bytes from `max_frames` alone; the channel topology, sample representation, alignment, metadata and algorithm-specific workspaces are separate dimensions;
- use checked wide byte arithmetic and platform-size validation before materialization;
- keep byte capacity distinct from non-byte limits such as reader leases, queue slots and retirement/completion records.

This preserves the existing five-stereo-output product topology and live-input flexibility without declaring a fixed host/device channel maximum.

## 6. Traceability disposition

This crosswalk is an implementation-evidence supplement, not a new product requirement or acceptance criterion. It does not change the canonical 168-row requirement inventory, the 124/124 R1 documentary acceptance/release-gate links, or the 7/66 Standalone documentary checklist snapshot.

Suggested evidence references for later closure:

- render-call local validation: PR #18 source and tests;
- configuration-to-storage binding: future implementation evidence, currently absent;
- global admission/materialization: Resource Coordinator and materialization-permit evidence, currently proposed only;
- callback/reader retirement: Threading/Ownership and quiescence evidence, currently proposed only;
- macOS target and API behavior: Q-T03/Q-T17 owner/platform evidence, still open.

No EVID item is promoted to Verified by this document.

## 7. Product-decision consistency

- DEC-017's four-layer topology is unchanged.
- DEC-020 live external audio source capability is unchanged.
- DEC-025 persistence of unsaved recordings and Freeze snapshots is unchanged.
- DEC-028's six-minute stereo 48 kHz float32 source remains a feasibility target, not a new memory budget.
- DEC-040 mono-to-stereo behavior is unchanged.
- DEC-042 Global Freeze semantics are unchanged; AC-AUD-028 remains owner-gated.
- DEC-043 macOS Standalone remains the active execution scope. AU/VST3 host implementation and host research remain deferred.

## 8. Next evidence task

The next highest-value task is a **configuration-to-allocation binding audit**: identify the future owner of prepared scratch/workspace allocations, the exact point at which their actual extents are established, and the immutable identity that binds those extents to RenderCapacity and the active generation. This can be specified without selecting an allocator, synchronization primitive, framework, numeric capacity or product policy.

