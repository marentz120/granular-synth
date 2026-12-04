# Phase 3 — Configuration-to-Allocation Binding and Render Generation Audit

**Date:** 2026-12-03  
**Status:** documentary contract refinement; no implementation changed  
**Implementation source:** PR #18, `implementation/render-capacity` @ `fb6ce0cd317aed1df29fefd83bae48582da872c4`  
**Inspected source blobs:**  
- `include/granular/core/render_capacity.hpp` — `411b3fe6240e0cddea424688c9fe700006a6998e`  
- `include/granular/core/process_block_view.hpp` — `3e3830f312251bc8a516ef68653704ab584068ca`  
**Architecture authority:** DEC-017/020/025/028/040/042/043; Resource Coordinator, Reservation-Enforced Materialization, Memory Admission, Threading/Ownership and PRE-BND contracts.

## 1. Result

The current implementation binds a caller-supplied `FrameCount` maximum to a `Generation` value. `ProcessBlockView::create` checks exact generation equality, inclusive frame admission and bus extents before returning borrowed views.

It does **not** bind that descriptor to concrete engine-owned storage. In the inspected source there is no allocation identity, actual byte extent, reservation receipt, materialization permit, prepared-configuration owner, or proof that scratch/workspace storage was sized for the declared frame maximum.

This audit defines the missing documentary relationship without selecting a C++ API, allocator, synchronization primitive, numeric capacity or generation policy. It does not authorize implementation work.

## 2. Evidence boundary and source observations

| Observed element | What is established | What is not established |
|---|---|---|
| `RenderCapacity::create(max_frames, generation)` | Rejects zero frames and stores caller values | No proof that any storage exists or matches the declaration |
| `RenderCapacity::admits(frames)` | Inclusive scalar frame bound | No byte, channel, sample-format or workspace bound |
| `is_current_for(active_generation)` | Exact equality predicate | No generation issuer, uniqueness domain, rollover or reuse fence |
| `ProcessBlockView::create(...)` | Validates generation, frame count and bus extents | No configuration publication, callback activation or resource admission |
| Borrowed bus/context members | Call-scoped non-owning views | No ownership or lifetime extension for engine-owned scratch |
| PR #18 tests | Narrow value/view validation is reported | No allocation-binding, admission, callback-fence or reclamation oracle |

The source comment that scratch storage was prepared for the supplied maximum is an assumption about the caller, not executable evidence of correspondence.

## 3. Required binding relation

For every prepared render configuration, the architecture must be able to establish this relation:

`PreparedConfiguration → ReservationReceipt → MaterializedAllocationSet → RenderCapacity → ActiveGeneration`

The relation is valid only when all arrows are backed by identity and evidence:

1. **Prepared configuration identity** identifies one immutable candidate configuration and its generation namespace.
2. **Reservation receipt** identifies the root transaction, ledger revision and complete byte/non-byte envelope admitted before materialization.
3. **Materialized allocation set** identifies each engine-owned allocation by physical ResourceID/allocation generation, actual extent and role. Aliases to the same physical allocation are counted once; independent leases and records remain separate.
4. **RenderCapacity** is derived from that prepared configuration only after the required backing extents are established and reconciled. It remains a local per-call validator, not an admission authority.
5. **Active generation** is published only at the authorized configuration boundary. The predecessor remains charged until its independent readers, callbacks and completion writers satisfy their release predicates.

This is a conceptual evidence relation, not a proposed public type or ABI.

## 4. Binding evidence matrix

| Binding | Required evidence | Reject / retain behavior if absent |
|---|---|---|
| Configuration → reservation | Root identity, generation, ledger revision, full reserved vector | Do not admit or dispatch the candidate |
| Reservation → allocation | Permit identity, pre-materialization claim, ResourceID, actual extent, outcome | Do not allocate without permit; OutcomeUnknown retains charge |
| Allocation → workspace role | Role, channel topology, sample representation, alignment, frame extent and lifetime | Do not infer bytes from frame count alone |
| Allocation set → RenderCapacity | Proof each required backing extent covers the declared maximum and belongs to the same prepared configuration | Do not expose a capacity descriptor |
| RenderCapacity → ProcessBlockView | Exact generation match, inclusive frame check and exact bus extents | Reject the process envelope without side effects |
| Candidate → active configuration | Single publication point and generation check; full retirement/completion capacity already reserved | Keep prior active configuration |
| Old active → reclamation | Independent source-reader, callback-producer, audio-consumer and completion-writer fences, followed by non-RT disposal receipt | Retain/quarantine old allocations and their ledger charges |

## 5. Byte and non-byte accounting

The binding proof must not collapse different accounting dimensions:

- **Bytes:** actual engine-owned sample, scratch, conversion, crossfade and workspace allocations, deduplicated by physical allocation identity.
- **Frame extent:** the maximum number of frames accepted by a render call; it is not itself a byte count.
- **Topology:** channels, planes, sample representation, alignment, guard regions and metadata needed to calculate each allocation's extent.
- **Non-byte capacity:** permits, root/child slots, jobs, attempts, completion destinations, reader leases, callback anchors, producer streams, queue slots, retirement and disposal records.
- **Opaque external workspace:** Q-T16 decoder/library workspace remains unknown (`B_opaque`), not zero and not silently represented as a project-owned allocation.

Borrowed host/device bus payloads represented by `AudioBusView` are not engine-owned allocations merely because they appear in the process envelope. Any future engine-owned staging or conversion buffer must be separately admitted and identified.

## 6. Reconfiguration and lifetime cases

The following cases must preserve the same binding invariant:

- **Initial activation:** reserve the candidate's complete envelope before any owned allocation or callback registration.
- **Buffer-size change:** create a new prepared configuration; prove its scratch extents before exposing its RenderCapacity.
- **Sample-rate or device change:** do not infer that equal frame counts imply equal workspace requirements. Keep the old generation charged while callbacks may still reference it.
- **Candidate rejection:** release only reservations for which no side effect occurred, with a definitive failure receipt.
- **OutcomeUnknown:** retain the permit/allocation destination until same-identity reconciliation or explicit quarantine.
- **Successful swap:** publish one generation; retain predecessor allocations until all independent release predicates are satisfied.
- **Shutdown:** no emergency reclamation; unresolved callbacks/readers/writers keep their resources and capacity charged.

No device policy or sample-rate/buffer-size matrix is chosen here; Q-T03/Q-T17 remain open.

## 7. Planned deterministic evidence fixtures

These are proposed fixtures only, not executed tests or new R1 acceptance IDs.

| Fixture | Setup / fault | Required oracle |
|---|---|---|
| CFG-ALLOC-01 | Declared max exceeds actual scratch extent | Prepared configuration cannot expose RenderCapacity |
| CFG-ALLOC-02 | Allocation has correct extent but belongs to another generation | Binding rejected before publication |
| CFG-ALLOC-03 | Permit is absent or stale at allocation boundary | No allocation side effect; prior active configuration unchanged |
| CFG-ALLOC-04 | Allocation succeeds but reconciliation result is lost | Charge and identity remain retained; no duplicate charge on retry |
| CFG-ALLOC-05 | Device/buffer reconfiguration overlaps old callback | Candidate is not activated unless full overlap and retirement vector is reserved |
| CFG-ALLOC-06 | New generation is active while old reader remains | Old allocation remains charged and unreclaimed |
| CFG-ALLOC-07 | RenderCapacity matches generation but required allocation is missing | Process descriptor is not considered evidence of configuration admission |
| CFG-ALLOC-08 | Two views alias one physical allocation | Bytes counted once; independent leases remain separately counted |

Each eventual result must pin source commit, fixture revision, target/configuration, reservation/allocation identities, expected oracle and actual result. No benchmark or hardware run is authorized by this audit.

## 8. PRE-BND and readiness disposition

- PRE-BND-09 remains **PARTIAL-PRIMITIVE** for local frame-capacity/process-view validation only.
- PRE-BND-11 remains **PARTIAL-PRIMITIVE** for frame-envelope validation only; voice/grain slot admission is absent.
- PRE-BND-01…08, PRE-BND-10 and PRE-BND-12…14 retain their existing classifications in the implementation reality audit.
- No PRE-BND row becomes VERIFIED.
- No EVID item is promoted to Verified.
- Q-T07, Q-T16 and Q-T17 remain open; Q-T03 remains open.
- The A0 versus Milestone A/B foundation and branch synchronization remain owner/workflow blocked. This document does not merge, rebase, cherry-pick or transfer files between PR branches.
- Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124; this refinement closes no gate.

## 9. Product and scope consistency

- DEC-017's four independent layers and Granular/Sampler R1 engine scope are unchanged.
- DEC-020 live input/Freeze/recording capabilities are not reinterpreted.
- DEC-025 persistence semantics are unchanged.
- DEC-028's six-minute stereo 48 kHz per-layer target remains a feasibility requirement, not a numeric memory budget.
- DEC-040 mono-input routing semantics are unchanged.
- DEC-042 Source Snapshot Freeze semantics are unchanged; AC-AUD-028 remains owner-gated.
- DEC-043 Standalone-first remains controlling. AU/VST3 remain approved product formats, but host engineering/research and host IDs remain deferred.

**Conclusion:** the missing contract is not another frame-count check. It is an evidence-backed identity chain from admitted configuration, through actual owned allocation extents, to the local RenderCapacity descriptor and the active generation. Until that chain exists, PR #18's useful local validation must not be described as resource admission or prepared-storage proof.

No code, DSP, Plugin Shell, UI, AU/VST3 host work, benchmark, hardware test, process-memory measurement, Phase 5 execution, merge or branch synchronization was performed.
