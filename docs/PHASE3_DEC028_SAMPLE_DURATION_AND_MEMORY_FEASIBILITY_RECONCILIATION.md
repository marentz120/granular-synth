# Phase 3 — DEC-028 Sample-Duration Requirement and Memory-Feasibility Reconciliation

**Date:** 2026-12-02  
**Status:** Documentation-only reconciliation; no product decision, numeric process-memory budget, implementation or verification is created by this document.  
**Authority:** DEC-017, DEC-025, DEC-028, DEC-040, DEC-042, DEC-043; `SAMPLE_AND_STATE_LIFECYCLE_SPECIFICATION.md`; `PHASE3_MEMORY_ADMISSION_AND_RENDER_CAPACITY_AUDIT.md`; `PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md`; `PHASE3_STANDALONE_ARCHITECTURE_READINESS_GATE.md`.

## 1. Finding

The approved product requirement and the engineering feasibility gate must remain separate:

- DEC-028 approves an R1 granular sample-duration capability of **at least six minutes of stereo audio per layer at 48 kHz**.
- Engineering has not yet demonstrated that the complete R1 workload fits a safe, measured process-memory and CPU envelope on an approved reference configuration.
- Lack of feasibility evidence does not silently amend DEC-028 into a lower duration, nor does DEC-028 authorize unbounded allocation or a fixed memory budget.

The phrase “target subject to measured feasibility” in lifecycle documentation describes an unresolved verification gate, not a product-tier downgrade. Until the owner explicitly changes DEC-028, the six-minute requirement remains the acceptance target; SG-05/Q-T07 remains open.

## 2. Arithmetic baseline (payload only)

For interleaved or planar float32 stereo payload, the raw sample payload is independent of layout:

`48000 frames/s × 360 s × 2 channels × 4 bytes = 138,240,000 bytes`

| Scenario | Raw audio payload |
|---|---:|
| One six-minute stereo layer | 138,240,000 bytes (138.24 MB decimal) |
| Four independent layers | 552,960,000 bytes (552.96 MB decimal) |
| Four source payloads plus four equally sized full-copy snapshots | 1,105,920,000 bytes (1,105.92 MB decimal) |

These figures exclude guard frames, alignment, metadata, analysis, voice/grain state, effects, recording headroom, transient decode/SRC buffers, serialization staging, allocator overhead, UI data, runtime/framework memory and all other process allocations. The full-copy snapshot case is a stress scenario, not a claim that every Freeze operation must duplicate every source. Immutable sharing/aliasing and the approved DEC-042 snapshot semantics must be accounted by physical allocation identity.

## 3. Required accounting boundary

The capacity proof must cover peak coexistence, not only steady-state sample payload:

1. Existing active source allocations and any readers retaining them.
2. Candidate decode output and conversion workspace before publication.
3. Active and pending replacements that may coexist.
4. Freeze snapshot preparation and retained source/snapshot lifetimes.
5. Live and committed recording buffers, including DEC-025 state embedding.
6. Save/restore serialization staging and recovery copies.
7. Analysis products and all engine-owned transient workspaces.
8. Retirement backlog, leases, completion records and reserved disposal capacity.

A borrowed host/device buffer or read-only alias is not a new owned payload. A materialized copy is. Logical lease/retention capacity and physical bytes are separate dimensions. Root reservation must cover the complete peak bundle before first side effect; every project-owned allocation/growth requires a permit within that reservation. OutcomeUnknown, pending readers, or unproven callback/worker quiescence retain the charge.

## 4. DEC-028 acceptance versus SG-05 evidence

| Claim | Authority / evidence | Current disposition |
|---|---|---|
| Six-minute stereo 48 kHz per-layer R1 capability | DEC-028 | Approved product requirement |
| Four independent layers | DEC-017 | Approved product cardinality |
| Freeze snapshot behavior and global logical boundary | DEC-042 | Approved behavior; capacity remains engineering work |
| Unsaved recording buffers embedded in plugin state | DEC-025 | Approved persistence boundary; encoding/peak staging open |
| Safe aggregate memory admission | Memory Admission + Resource Coordinator proposals | Documented proposal; not implemented or verified |
| Actual safe process-memory budget and concurrency maxima | Q-T07, SG-05 | OPEN; requires approved reference target and authorized measurements |
| Six-minute load/replace/Freeze/record/save/restore overlap | Required acceptance workload derived from the above | Not yet demonstrated |

## 5. Required closure evidence (no benchmark authorized)

Before SG-05 can be considered implemented or verified, the evidence package must identify:

- The approved reference machine/OS configuration and the scope of each measurement.
- The actual sample representation, decoder output and worst-case conversion/guard overhead.
- Enforced maxima for concurrent roots, workers, readers, callbacks, pending replacements, recording/Freeze operations and retirement/completion records.
- A single aggregate ledger covering physical bytes plus distinct non-byte capacities, with checked arithmetic and pre-materialization permits.
- Peak-overlap cases: four six-minute layers; replacement while old readers remain; per-layer/global Freeze; recording plus save; restore while current runtime remains active; cancellation/unknown outcomes; shutdown with outstanding readers/workers.
- Evidence that overload rejects/defer operations before unsafe allocation while preserving valid active samples and captured unsaved data.
- A traceable acceptance result for the full six-minute requirement, without silently truncating, evicting in-use assets or changing the product requirement.

This document does not authorize those measurements or tests. Q-T07 and the PR's no-benchmark restriction remain controlling until explicit owner authorization.

## 6. Decision and scope guardrails

- No change to DEC-028, DEC-017, DEC-025, DEC-042 or DEC-043.
- No numeric process-memory budget, warning threshold, sample format, allocator, concurrency maximum, decoder workspace assumption or Freeze-copy optimization is selected here.
- No reduction of the six-minute requirement is inferred from current feasibility gaps.
- Standalone-first remains the active execution order. AU/VST3 implementation and host research remain deferred under DEC-043, without removing their approved R1 product scope under DEC-004/026.
- No source code, DSP, Plugin Shell, benchmark, hardware test, Phase 5 execution or PR merge.

## 7. Next evidence task

Prepare a Q-T07 workload-to-ledger worksheet that maps every peak-overlap scenario above to (a) physical allocation identities, (b) reservation/permit categories, (c) reader/worker/callback fences, (d) bounded completion/retirement capacity and (e) required observable evidence. Keep all numeric maxima OPEN until owner-approved reference conditions and explicitly authorized measurements exist.
