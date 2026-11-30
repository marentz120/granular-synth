# Phase 3 Global Vector Component Completeness and No-Double-Count Audit

**Date:** 2026-11-30  
**Status:** Documentary schema correction and cross-document reconciliation; all finite maxima and implementation enforcement remain OPEN.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 host engineering remains deferred.  
**Authority:** DEC-017/019/020/025/028/039/040/042/043; Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17; AC-AUD-028; the Feasible-State Global Reservation Vector, Capacity Evidence Matrix, Capacity Dimension Ownership Register, Resource Coordinator, Memory Admission, Threading/Ownership, bounded permit/retirement and completion-record proofs.

## 1. Finding and boundary

The existing global-vector proof correctly distinguishes project-owned bytes from opaque decoder workspace and correctly separates preparation jobs, executing attempts and worker-completion destinations. Its canonical-dimension table in §2.2 is broader than the concrete tuple shown in §4, however.

The previous V(s) projection exposed only a compact set of coarse labels. It did not explicitly project several independently exhaustible dimensions already defined by the source contracts: root/displacement, structural/publication, permit/replay/claimed-attempt/allocation, typed outcomes, separate retirement identity and retirement-completion capacity, status/reconciliation/lifecycle records, close-scope/quarantine, and persistent outliving-root obligations. It also showed a scalar B_known(s) formula under the heading “occupancy vector”, which was a malformed projection rather than a vector.

This is a **documentation completeness defect**, not evidence that a runtime implementation currently under-reserves. No implementation or numeric capacity is asserted here. The correction makes the vector schema auditable against the canonical symbol owners and makes every potential sharing relationship conditional on an explicit slot-transfer proof.

## 2. Corrected canonical vector

For a feasible state s, occ_x(s) means the number of live identities in dimension x at that state. The complete logical occupancy projection is grouped as follows:

- **Bytes:** B_known(s), B_opaque(s).
- **Root and displacement:** A_d, U_d.
- **Structural and preparation:** S_d, P_d, J_d.
- **Readers:** N_r, L_r.
- **Permit/replay/allocation:** PM_d, I_d, W_d, G_d, A_live_max, I_persist_max.
- **Typed outcomes and execution:** Cmat_d, Cext_d, Ccancel_d, X_d, Cw_d/Cw_persist_max, D_d/D_persist_max.
- **Retirement:** R_max, RetireDoneSlots.
- **Completion/status/lifecycle:** Cap_term,d, Cap_recon,d, Cap_status,d, Cap_life,d, and the derived CompletionMax.
- **Recording:** pinned-page capacity and writable-page capacity.
- **Device/MIDI ingress:** producer-stream maximum, callback-anchor maximum, in-flight callback maximum, queue-set slots, event-queue slots and consumer backlog.
- **Render:** fixed voice/grain slots and render-generation retention identities/slots.
- **Shutdown and quarantine:** close-scope manifest reservations and exact lifecycle/quarantine identities.
- **Persistent ownership:** allocation, replay and disposal obligations that outlive the originating root.

The concrete state vector must retain one occupancy component for every applicable item above. The symbols are not interchangeable. A component may be represented by a shared physical slot only after the Completion Record Coexistence proof establishes the exact identity, disjoint fields, generation, writer/consumer protocol, lifetime and aggregate release predicate.

The following are derived views or inequalities, not additional pools to add to the vector:

- RootMax = Σ A_d; a separate RootSlots pool must cover this occupancy if root records have separate storage.
- S_max, P_max, J_max, L_max and R_max are aggregate bounds derived from their domain/identity sets.
- ReplayMax is derived from root-local replay identities plus I_persist_max.
- CompletionMax is the maximum simultaneous physical occupancy after proved sharing; it is not added to Cw_max, P_max, RetireDoneSlots or typed outcomes.
- A_live_max counts allocation records, not payload bytes. The corresponding physical extents are charged once in B_known.
- U_d is a per-root displacement bound; R_max is the union of distinct retirement identities. Reader leases remain independent.
- Cap_term, Cap_recon, Cap_status and Cap_life are logical ownership classes. They map to the physical records above and become separate slots only when their lifetimes coexist and no transfer/composite proof applies.

## 3. Component-to-source and release crosswalk

| Component family | Canonical symbols | Primary source/owner | No-substitution rule |
|---|---|---|---|
| Project-owned bytes | B_known | Resource Coordinator ledger; payload semantics remain with each domain | Count distinct ResourceID + allocation generation, reservations and separately allocated known workspace once. Reserved-to-materialized transfer preserves one charge. |
| Opaque bytes | B_opaque | Q-T16 decoder/API evidence owner | Not a project-owned ResourceID, not a permit charge, and never zero by omission. B_total = B_known + B_opaque remains unknown until bounded evidence exists. |
| Root/displacement | A_d, U_d | Application/document lifecycle and each domain owner | Child work inherits its root; U_d counts displaced generations, not readers. |
| Command/job pipeline | S_d, P_d, J_d | Structural producer/consumer and preparation-domain owners | Structural commands, publication results and queued/dispatched jobs remain distinct absent a proved same-slot transition. |
| Reader/lease | N_r, L_r | Source, serializer, capture and consumer owners | Reader instances and lease/release records are separate; one reader may own multiple leases. |
| Permit/replay/attempt/allocation | PM_d, I_d, W_d, G_d, A_live_max, I_persist_max | Resource Coordinator for accounting; domain owns allocation and replay semantics | Permit is not publication result; replay tombstone is not terminal result; pre-reserved and materialized allocation records coexist unless exact transfer is proved. |
| Typed outcomes/execution | Cmat_d, Cext_d, Ccancel_d, X_d, Cw_d, D_d, persistent variants | Materializer, executor/worker, completion consumer and disposal owner | Claimed attempt, executing attempt, worker completion destination and disposal completion have independent release predicates. |
| Retirement | R_max, RetireDoneSlots | Runtime owner and non-RT retirement collector | Retirement identity, its completion destination and reader leases are distinct unless a ticket-as-destination proof covers all fields and lifetimes. |
| Completion/status/lifecycle | Cap_term,d, Cap_recon,d, Cap_status,d, Cap_life,d, CompletionMax | Domain owns terminal semantics/status; coordinator owns exact-once reconciliation | Terminal outcome is immutable; status may coalesce only for the same identity/revision; quarantine facts cannot be overwritten by a status snapshot. |
| Recording retention | pinned pages, writable pages | Recording/Freeze owner | Page capacity and writable headroom are not byte totals or reader-lease counts. Backing bytes still appear once in B_known. |
| Device/MIDI ingress | producer streams, callback anchors/in-flight callbacks, queue sets/event slots/backlog | Device and MIDI registration/consumer owners | Endpoint count, producer-stream count, callback concurrency, queue-set count and event backlog are not substitutes for one another. |
| Render | voice/grain slots, render-generation retention | Render owner; Resource Coordinator for shared admission | Product layer count is not voice/grain capacity. Generation retention is mapped to its exact allocation/reader/retirement identities; it is not an extra pool without separate storage. |
| Shutdown/quarantine/persistent | close-scope manifest, lifecycle/quarantine, A_live_max, I_persist_max, D_persist_max | Shutdown, domain and persistent-owner authorities | Root close does not release outliving allocation/replay/disposal obligations. A close manifest or quarantine record is separately charged only if it is separate physical storage. |

## 4. No-double-count invariants

1. **One physical byte charge:** each project-owned allocation extent is counted once by ResourceID and allocation generation. Aliases do not multiply bytes; copies, conversion buffers, serializer staging and moving-reallocation destinations do.
2. **Reservation continuity:** a committed reservation becomes a materialized allocation charge without a second charge. Old and new extents coexist during moving growth until disposal.
3. **Opaque separation:** B_opaque is visible in the evidence vector but is not silently inserted into the coordinator's project-owned ledger. No total process-memory bound is claimed while it is unknown.
4. **Metadata bytes versus slot counts:** the backing bytes of records, queues, anchors, pages and manifests are included once in B_known; their non-byte slot/lease/stream counts remain separate capacity constraints.
5. **Root versus child:** a child operation consumes the admitted root envelope unless it creates a distinct allocation or independently admitted capacity claim. Do not count it as another root.
6. **Displacement versus readers:** one shared allocation generation contributes one retirement identity; each independent reader/lease remains separately represented.
7. **Command pipeline:** S_d, P_d and J_d are distinct. J_d is not X_d or Cw_d.
8. **Worker pipeline:** claimed attempts W_d, executing attempts X_d and retained completion destinations Cw_d are distinct whenever lifetimes coexist. Worker termination releases execution capacity only; WriterFenced plus ResultConsumed/Reconciled releases the completion destination.
9. **Permit/replay/outcome:** PM_d is not P_d; I_d is not a completion result; Cmat_d, Cext_d, Ccancel_d and D_d are not collapsed unless a typed in-place transition is proved.
10. **Allocation records:** G_d pre-reserved allocation-record slots and A_live_max materialized allocation records coexist unless the exact permit-to-allocation record transfer is proven. Allocation-record count is not payload bytes.
11. **Retirement:** R_max, RetireDoneSlots and L_max remain distinct. A retirement ticket can serve as its completion destination only under the existing ticket/collector/consumer proof.
12. **Completion/status:** Cap_term, Cap_recon, Cap_status and Cap_life are logical classes mapped to physical records. CompletionMax is derived after mapping, never an additive charge.
13. **Recording:** pinned pages, writable pages, lease records and physical bytes are independent dimensions.
14. **Device/MIDI:** producer streams, callback anchors, in-flight invocations, queue-set generations, event slots and consumer backlog are independent unless a selected API/ownership contract proves equivalence.
15. **Render:** voice/grain slots and render-generation retention are distinct from bytes and layer cardinality; the generation's bytes/readers/retirement are still charged by their own identities.
16. **Shutdown/persistence:** close-scope manifest, quarantine and persistent owner records are retained until their own closure/transfer predicates. Root-local replay compaction cannot erase a persistent disposal identity.
17. **Aggregate views:** RootMax, ReplayMax, S_max, P_max, J_max, L_max, R_max and CompletionMax are derived views. Do not add them on top of the underlying domain/identity pools.
18. **No telemetry substitution:** lossy diagnostic telemetry is not terminal, fence, reconciliation, status or quarantine capacity.

## 5. Concrete corrections made

- Replaced the scalar formula previously shown under “feasible-state occupancy vector” with an explicit grouped vector projection.
- Expanded the V(s) schema to expose all independently exhaustible canonical component families already present in §2.2 and the owner/source registers.
- Made the two retirement dimensions explicit: distinct retirement identities and reserved retirement-completion destinations.
- Made terminal, reconciliation, status and lifecycle/quarantine classes visible while retaining their logical-to-physical mapping and no-additive-pool rule.
- Added explicit close-scope and persistent outliving-root components.
- Kept render-generation retention and queue-set generations visible without declaring new pools where the existing identity/slot mapping already represents them.

## 6. Planned validation fixtures — not executed

The existing RES-GVEC-01…18 overlap and byte-accounting fixtures remain unchanged. The following additions test schema completeness and dimension independence; they are design fixtures only.

| Fixture | Purpose | Required oracle |
|---|---|---|
| RES-GVEC-19 | Root/displacement and structural pipeline completeness | A_d/U_d/S_d/P_d/J_d appear once; child inheritance and aggregate bounds are derived without duplicate root/command/job charges. |
| RES-GVEC-20 | Permit/replay/attempt/allocation completeness | PM_d/I_d/W_d/G_d/A_live_max/I_persist_max are represented; permit, replay, attempt and allocation identities are not conflated. |
| RES-GVEC-21 | Typed outcome and execution completeness | Cmat_d/Cext_d/Ccancel_d/X_d/Cw_d/D_d and persistent variants retain separate lifetimes and exact release predicates. |
| RES-GVEC-22 | Reader/retirement independence | N_r/L_r/R_max/RetireDoneSlots remain independently occupied when one retirement is delayed by multiple readers. |
| RES-GVEC-23 | Completion/status/lifecycle mapping | Cap_term/Cap_recon/Cap_status/Cap_life map to physical records; CompletionMax is derived and not added again. |
| RES-GVEC-24 | Recording and device/MIDI dimension completeness | Pinned/writable pages, producer streams, callback anchors/in-flight callbacks, queue sets, event slots and consumer backlog remain distinct. |
| RES-GVEC-25 | Render, shutdown, quarantine and persistent closure | Voice/grain and render-generation retention, close manifest, quarantine, I_persist_max and D_persist_max remain visible through root close. |
| RES-GVEC-26 | Byte/metadata/aggregate no-double-count | ResourceID bytes and record backing bytes are counted once; B_opaque stays separate; aggregate maxima and logical classes are not added as new pools. |

**Shared oracle:** exact domain/root/child/operation/generation and ResourceID identities; reservation and ledger revisions; per-dimension occupancy; physical slot and SlotGeneration; logical-to-physical mapping; writer/consumer/fence/lease/transfer receipts; and a component-wise comparison against the canonical vector schema.

## 7. Cross-document disposition

- The Feasible-State Global Reservation Vector owns the feasible-state set and the canonical vector projection.
- The Capacity Dimension Ownership Register owns one semantic domain owner and release authority per dimension.
- The Capacity Evidence Matrix owns the source, enforcement point and fail-closed behavior for each dimension.
- The Resource Coordinator owns the shared ledger and atomic global reservation, not every domain's semantic completion.
- Memory Admission owns physical byte accounting; Threading/Ownership preserves non-RT authority and independent release evidence.
- The Completion Record Coexistence proof controls any physical slot sharing or in-place transfer.
- The Phase 5 backlog receives RES-GVEC-19…26 as planned only.

DECISIONS_LOG is not modified. DEC-025/042/043 and the Standalone-first execution boundary remain unchanged. AC-AUD-028, multiple-open-document policy, Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17, all finite maxima and all platform/owner evidence remain open. Documentary readiness remains 7/66 and R1 traceability remains 124/124.

## 8. Explicit non-claims

This audit does not select numeric capacities, a framework, decoder, API, allocator, queue, executor, synchronization primitive, record ABI, retry/timeout policy or owner decision. It does not establish process-memory, CPU, liveness or fairness bounds. It does not authorize measurement, benchmark, hardware testing, Phase 5 execution, DSP, Plugin Shell, AU/VST3 host engineering, release or merge.
