# Phase 3 Feasible-State Capacity Enumeration and Global Reservation Vector Proof

**Version:** 0.1 — feasible-state and global vector proof (2026-11-30)  
**Status:** Conditional architecture proof; finite maxima, allowed concurrency policy, platform/API evidence and implementation enforcement remain OPEN.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 host engineering remains deferred.  
**Authority:** DEC-017/019/020/025/028/039/040/042/043; Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17; AC-AUD-028; GS-ARC-006/007; GS-MID-001…008; GS-PRS-001…009; GS-SMG-001…021; GS-NFR-001/003/005/008; IF-01/03/05/06/07/09/11/12.  
**Related contracts:** Standalone Admission Concurrency Envelope; Capacity Evidence and Enforcement Matrix; Resource Coordinator; Bounded Retirement; Bounded Permit/Completion Capacity; Completion Record Coexistence; Per-Domain Completion Producer/Consumer Matrix; Memory Admission; Threading/Ownership.

## 1. Finding and proof boundary

The current architecture now defines (a) per-domain symbolic maxima, (b) required workflow overlaps, (c) reservation/permit and allocation lifetimes, (d) completion/reader/retirement record classes, and (e) conditional composite-record and in-place-transfer rules.

The remaining gap is a single, reviewable definition of the **feasible system states** over which the global byte and non-byte reservation envelope is evaluated. Summing every isolated class maximum is safe but can overstate the required envelope; taking only the largest isolated class maximum is unsafe because several obligations can coexist. A scenario list is also insufficient unless it states which scenarios may combine and which combinations are actually prevented by an enforceable admission rule.

This document defines:

1. a feasible-state set rather than an assumed Cartesian product;
2. one global reservation vector whose dimensions preserve byte, page, reader, callback/producer, execution, record and retirement distinctions;
3. the mapping from logical obligations to physical allocations/slots, including the existing shared-pool proof;
4. an atomic admission test against the current global ledger; and
5. the evidence required before any dimension can receive a finite numeric maximum.

This is a **conditional symbolic proof**, not a numeric capacity selection, process-memory bound, implementation proof or liveness proof. It closes no readiness gate.

## 2. Canonical accounting rules

### 2.1 Physical bytes

For a feasible state (s), define:

- (A(s)): the set of distinct, currently materialized project-owned allocation identities (active, candidate, retiring, staging and queue/control storage);
- (R(s)): committed but not yet materialized reservation extents;
- (W(s)): known separately allocated workspace not already represented in (A(s)) or (R(s)).

Then:

```text
B_known(s) = sum(bytes(a) for a in A(s)) + sum(extent(r) for r in R(s)) + sum(bytes(w) for w in W(s))
```

The sets are disjoint by accounting identity. A reservation that materializes is transferred from (R(s)) to (A(s)) under the same charge; it is not counted twice. A shared immutable asset is charged once by ResourceID/allocation generation, regardless of aliases. A copied snapshot, conversion buffer or moving-reallocation destination is a distinct allocation. Moving growth includes old + new + separate workspace until the old allocation is disposed.

Opaque decoder/library-private workspace is recorded separately as (B_{opaque}(s)); it is not a project-owned allocation charge in the Resource Coordinator ledger and is never silently set to zero. Because Q-T16 remains open, no finite bound for it is established. For process-memory reasoning, keep the two byte components explicit:

```text
B_total(s) = B_known(s) + B_opaque(s)
```

`B_known` is the coordinator-accounted sum of distinct project-owned allocations, committed reservations and known separately allocated workspace. `B_opaque` is an external evidence dimension for decoder/library-private workspace; its finite maximum must come from the selected decoder/API contract or separately authorized evidence. Until then `B_total` is unknown and no complete process-memory bound is claimed. Do not substitute `B_known` for `B_total`.

### 2.2 Non-byte dimensions

The global vector retains the existing canonical dimensions. They are not interchangeable and are not collapsed into a single scalar.

| Dimension | Canonical symbols / source | Counting rule |
|---|---|---|
| Root transactions and displacement | (A_d, U_d) | Count admitted root transactions and distinct old allocation/object generations; child operations inherit the root envelope unless they create a distinct allocation or capacity claim |
| Structural/publication/preparation | (S_d, P_d, J_d); aggregates (S_{max},P_{max},J_{max}) | Commands, publication results and queued/preparation jobs remain distinct unless the documented in-place transfer predicate is proved |
| Readers and leases | (N_r,L_r,L_{max}) | Count reader instances and independent generation-bound lease/release records; a shared page's bytes are not charged again, but independent leases are |
| Permit/replay/attempt/allocation records | (PM_d,I_d,W_d,G_d), (I_{persist\_max}), (A_{live\_max}) | Permit, replay, claimed-attempt and allocation-record lifetimes remain distinct where they coexist |
| Typed outcomes and execution | (Cmat_d,Cext_d,Ccancel_d,X_d,Cw_d,D_d), (D_{persist\_max}) | Materialization/extension/cancellation, execution, worker completion and disposal outcomes have independent release predicates |
| Retirement | (R_{max},RetireDoneSlots) | Distinct displaced allocation generations and their disposal-completion destinations; reader leases remain separate |
| Completion/status/lifecycle | (Cap_{term,d},Cap_{recon,d},Cap_{status,d},Cap_{life,d},CompletionMax) | Logical classes are mapped onto the canonical records above; they are not extra pools unless their lifetimes genuinely coexist in separate storage |
| Recording retention | pinned-page capacity, writable-page capacity | Separate page-retention and write-headroom dimensions; neither is a substitute for reader lease records |
| MIDI/device ingress | producer-stream maximum, in-flight callback/anchor obligations, queue-set slots | Producer streams, callback return, external no-future-entry, consumer backlog and queue storage remain distinct; endpoint count is not a stream maximum |
| Render resources | fixed voice/grain/render-pool slots and generation-retention capacity | Q-T07 evidence and configured deterministic admission are required; product layer count is not a pool maximum |
| Shutdown/quarantine | close-scope reservations and lifecycle/quarantine identities | Existing root/reader/retirement reservations are reused by identity; incremental close-only obligations are reserved separately before the pre-seal boundary |

The terms (S_{max},P_{max},J_{max},L_{max},R_{max}) and (CompletionMax) are aggregate views derived from their underlying identities. They are **not additional charges** on top of the per-domain terms. Likewise, (Cap_{term,d}) and (Cap_{recon,d}) are logical completion classes mapped to (Cw_d), typed outcomes or a proven receipt transfer; they are not blindly added to all of them.

Producer-stream and callback-anchor maxima are evidence dimensions in the current capacity/API registers. They must not be inferred from (N_r), a device endpoint count, worker count or queue depth unless the selected API and ownership contract prove that equivalence.

## 3. Feasible-state model

Let:

- F_required be the required workflow states below;
- F_admitted be the states reachable under the final, finite and enforced concurrency policy;
- F_unknown be combinations not yet excluded by an approved policy and an enforceable pre-boundary admission rule.

The proof set is:

```text
F = F_required union F_admitted union F_unknown
```

A combination is not removed from F merely because it is inconvenient or expected to be rare. It may be excluded only by a documented rule that rejects or serializes it **before** it can create a side effect, reader, callback activation, materialization or publication. A UI convention, timeout or informal expectation is not an admission constraint.

### 3.1 Required workflow states

| State | Simultaneously live obligations | Required vector dimensions | Governing boundary |
|---|---|---|---|
| FS-00 Stable runtime | Active sample/runtime/render allocations, fixed render pools, live recording pages and bounded ingress queues | (B_{known}), render slots, queue slots, producer/callback and reader dimensions | Steady-state configured maxima; Q-T07/Q-T17 remain open |
| FS-01 Recording + per-layer Freeze | Recording writer/pages, writable headroom, source reader/lease, immutable Freeze snapshot/staging and publication/retirement path | Bytes, pinned/writable pages, (N_r/L_r), (U_d/R_{max}), (P_d/Cw_d) | Reserve snapshot and all leases before descriptor publication; recording continues per DEC-042 |
| FS-02 Recording + Save | Recording writer advances while Save retains a committed watermark/generation and serializer staging | Bytes, reader/lease, job/execution/completion, persistence staging | Save reads its captured generation; writer and serializer capacities are independent |
| FS-03 Freeze snapshot + Save | Immutable Freeze payload and independent Save reader/lease coexist | Shared payload bytes once; separate reader/lease and serializer staging | Save completion cannot release the Freeze owner's lease |
| FS-04 Recording + Freeze + Save | FS-01, FS-02 and FS-03 overlap in one allowed workflow | Union of distinct bytes plus every independent page, lease, job, result and publication obligation | This combination must be represented unless an approved pre-boundary rule forbids it; no reader or page is double-counted |
| FS-05 Sample replacement + old readers | Active old sample, candidate sample, voices/grains/Sampler readers, analysis/decode work and retirement | Old + candidate bytes, (A_d/U_d), (J_d/X_d/Cw_d), (N_r/L_r), (R_{max}) | Candidate is rejected before materialization/publication if the complete peak cannot be reserved |
| FS-06 Device reconfiguration + old callback | Active and candidate render generations, old callback anchor/payload, in-flight callback and consumer/reader drain | Render/scratch bytes, callback/anchor, (N_r/L_r), (S_d/P_d/J_d), retirement/disposal | Builder completion does not release the old callback generation; Q-T17 fence evidence is required |
| FS-07 MIDI reconnect + old producer/consumer | Active, candidate and retiring queue sets; old producer callbacks; audio-consumer backlog | Queue bytes/slots, producer-stream and callback obligations, consumer backlog, completion/replay/lifecycle records | Candidate producer activation follows full reservation; producer return and consumer drain are independent |
| FS-08 Restore + current runtime | Current valid runtime plus one candidate restore root and its decode/migration child work | Old + candidate + staging/workspace bytes, root/child, permit/job/attempt/completion, retirement | Child work inherits the restore root; failed candidate is disposed before its charge is released |
| FS-09 Global Freeze | Four independently represented layer-participant outcomes plus one root aggregate and all snapshot/reader/retirement resources | Four participant cells, root result/status, snapshot bytes, leases, completion/lifecycle | Reserve the full four-participant envelope before preparation; AC-AUD-028 controls mixed-result publication policy, not whether the four outcomes must be represented |
| FS-10 Shutdown pre-seal | Frozen accepted root/child set, close-scope work, Save/recording/Freeze obligations selected for quit, callback/reader fences, retirement, disposal and quarantine | Existing root reservations plus only incremental close-scope bytes/slots, persistent transfer and lifecycle records | Atomic validate-and-seal; no late admission or unreserved teardown work |
| FS-11 Partial quarantine | One domain retains unresolved callback/worker/reader/disposal identities while independent domains continue valid bounded progress | Quarantine/lifecycle, retained bytes/leases/anchors, unaffected-domain completion and service capacity | Quarantine is not a global free; no other domain may steal retained capacity |
| FS-12 Persistent disposal after root close | A live allocation/disposal identity outlives its originating root and replay namespace | (A_{live\_max},I_{persist\_max},D_{persist\_max}), bytes and disposal completion | Persistent owner accepts the identity before root-local replay/ledger records are reclaimed |
| FS-13 Cross-domain admitted bundle | Any combination of FS-01…FS-12 that the selected admission policy permits concurrently | Component-wise union of all distinct allocation IDs and non-byte reservation identities | The global coordinator admits the whole bundle atomically; no independent per-domain budget may spend the same headroom |

FS-10 does not choose Save/Discard/Cancel behavior. It applies only after the existing user-selected close path is known. FS-11 does not authorize indefinite operation after a platform-safety failure; it defines accounting and isolation while the lifecycle owner follows the approved failure policy. FS-12 does not decide process-exit behavior.

### 3.2 Owner-gated states

- **AC-AUD-028:** the reservation envelope always represents four participant outcomes and the root aggregate. The owner decision determines mixed-result publication/rollback semantics only. This proof does not select either option.
- **Multiple open documents:** no second document is assumed. (N_{close\_roots}) and any multi-document overlap remain OPEN until the owner policy is explicit.
- **Process exit with an externally reachable callback anchor:** no capacity or release proof assumes that process termination is a safe reclamation fence.
- **DEC-025 persistence scope:** this vector does not extend DAW/plugin-state behavior into Standalone project behavior or vice versa.

## 4. Occupancy mapping and global vector

For each feasible state (s), let O(s) be the set of live logical obligations. For each non-byte pool (p), a mapping (M_p(s)) assigns those obligations to physical slots. By default, every independently live obligation consumes a separate slot. Multiple obligations may map to one slot only when the composite-record proof establishes disjoint fields, exact generation ownership, field-level writer/consumer rules and a release predicate covering every represented obligation.

```text
Occ_p(s) = number of distinct physical slots assigned by M_p(s)
```

For bytes, the mapping is by distinct ResourceID/allocation generation, not pointer alias or logical owner:

```text
B_known(s) = sum(bytes(a) for a in A(s)) + sum(extent(r) for r in R(s)) + sum(bytes(w) for w in W(s))
```

The complete feasible-state occupancy vector is a grouped tuple. Each term denotes the live occupancy of the named logical dimension in state s; the physical slot mapping M_p(s) may combine obligations only under the explicit coexistence/transfer proof.

V(s) = (
  B_known(s), B_opaque(s);
  A_d(s), U_d(s);
  S_d(s), P_d(s), J_d(s);
  N_r(s), L_r(s);
  PM_d(s), I_d(s), W_d(s), G_d(s), A_live(s), I_persist(s);
  Cmat_d(s), Cext_d(s), Ccancel_d(s), X_d(s), Cw_d(s), Cw_persist(s), D_d(s), D_persist(s);
  retirement_units(s), RetireDoneSlots(s);
  Cap_term,d(s), Cap_recon,d(s), Cap_status,d(s), Cap_life,d(s);
  pinned_pages(s), writable_pages(s);
  producer_streams(s), callback_anchors(s), in_flight_callbacks(s);
  queue_set_slots(s), event_queue_slots(s), consumer_backlog(s);
  voice_grain_slots(s), render_generation_retention(s);
  close_scope_manifest(s), quarantine_identities(s)
)

The vector preserves the component families in §2.2. A symbol may be a logical obligation mapped to a physical slot rather than a dedicated pool; absence of a dedicated pool does not remove the dimension from admission. Conversely, listing a logical class does not create an additive pool. The aggregate views RootMax, ReplayMax, S_max, P_max, J_max, L_max, R_max and CompletionMax are calculated from this occupancy set after exact identity and slot mapping; they are not appended as extra charges.

The component-wise envelope is safe but may over-reserve when different dimensions peak in mutually exclusive states. The Pareto frontier records those correlations; it does not authorize a pool to operate below any required state vector. An implementation may provision independent per-dimension maxima or a proven shared-pool mapping, but it may not use the largest isolated class maximum as a substitute for simultaneous occupancy.

For existing aggregate dimensions, retain the established derivations:

```text
R_max <= sum(A_d * U_d for each domain d)
```

```text
S_max = sum(A_d * S_d for each domain d)
P_max = sum(A_d * P_d for each domain d)
J_max = sum(A_d * J_d for each domain d)
L_max = sum(N_r * L_r for each reader class r)
```

```text
CompletionMax = max over s in F of the physical completion slots occupied by O(s), after proved sharing
```

Here (slots(o,s)) is evaluated after the proved composite/in-place mapping. CompletionMax is an aggregate occupancy result, not another pool to add to (Cw_{max}), (P_{max}), (RetireDoneSlots) or typed outcome slots.

## 5. Global admission and reservation algorithm

The Resource Coordinator's serialized non-RT authority evaluates every root bundle against one ledger:

1. **Identify:** record root ID/generation, domain owner, operation identities and the exact child set. A child inherits the root reservation unless it introduces a distinct allocation or capacity claim.
2. **Expand:** select the required feasible-state obligations and all additional overlaps permitted by the current enforced policy. Do not assume mutually exclusive scenarios without an enforceable pre-boundary rule.
3. **Deduplicate:** build the union of distinct ResourceID/allocation-generation bytes. Keep independent reader leases, producer streams, callback anchors, queue slots, worker attempts and completion obligations separate.
4. **Map:** apply only already-proved composite-record/in-place-transfer mappings. Unknown layout or lifetime means separate slots.
5. **Calculate:** compute the incremental byte and non-byte vector with checked arithmetic, including old + candidate + staging/workspace and all retained generations.
6. **Validate unknowns:** any unbounded or unknown dimension that can be consumed by the operation blocks admission or requires an explicit bounded backend contract. Q-T16 opaque workspace is not zero.
7. **Reserve atomically:** reserve the complete vector or reject it without partial charges. Permit records, terminal/replay/writer destinations, reader leases, retirement and disposal paths are reserved before their corresponding boundary.
8. **Materialize/transfer:** convert reserved bytes to actual ResourceID charges without double charging. Keep source and destination metadata simultaneously charged until a proven serialized transfer commit.
9. **Enforce:** reject/defer before root admission, child dispatch, permit claim, reader exposure, callback/producer activation, recording/Freeze start, publication or disposal dispatch when any dimension is full.
10. **Reconcile:** release each dimension only on its exact consumer, writer-fence, reader/consumer quiescence, persistence, disposal and ledger-reconciliation predicates. Timeout, cancellation, queue emptiness, UI status or process exit is not a substitute.

No callback or real-time consumer computes this vector, waits for the coordinator, allocates fallback storage or frees resources.

## 6. Saturation and fail-closed behavior

| Condition | Required result |
|---|---|
| One dimension is full while bytes remain | Reject/defer the entire bundle before its boundary; do not partially reserve |
| Bytes are full while metadata slots remain | Reject before materialization; do not borrow from another domain |
| Shared pool reaches the maximum feasible occupancy | Preserve every accepted obligation; reject the next operation; no overwrite or emergency allocation |
| Composite/in-place proof is incomplete | Use separate slots and reserve the coexistence peak |
| A worker/result/allocator outcome is unknown | Retain the exact source/destination charges and quarantine identity |
| Callback or reader fence is missing | Retain anchor/payload/lease/retirement capacity independently |
| One domain is quarantined | Preserve its charges; unrelated domains may progress only within their own already reserved capacities |
| A capacity maximum is not finite/enforced | The corresponding readiness evidence remains OPEN; no finite global-bound claim is made |

## 7. Evidence required for numeric closure

| Evidence | Required source | Current state |
|---|---|---|
| Finite (A_d,U_d,S_d,P_d,J_d) and root/child overlap policy | Approved concurrency configuration and Resource Coordinator enforcement | OPEN |
| Finite (N_r,L_r), pinned-page and writable-page maxima | Reader/page lifecycle owners and bounded recording model | OPEN |
| Producer-stream, callback-entry/anchor and consumer-backlog maxima | Q-T17 plus selected Core Audio/Core MIDI API guarantees and enforced endpoint/stream limits | OPEN |
| (PM_d,I_d,W_d,G_d,Cmat_d,Cext_d,Ccancel_d,X_d,Cw_d,D_d) | Bounded permit/replay/worker/typed-outcome configuration | OPEN |
| (R_{max},RetireDoneSlots,A_{live\_max},I_{persist\_max},D_{persist\_max}) | Bounded retirement, persistent owner and exact disposal lifecycle | OPEN |
| (Cap_{term,d},Cap_{recon,d},Cap_{status,d},Cap_{life,d},CompletionMax) mapping | Per-domain producer/consumer inventory plus concrete record layout/slot-generation proof | OPEN |
| Voice/grain/render-pool slots and per-layer policy | Q-T07 authorized workload evidence and fixed-pool admission contract | OPEN |
| Known process bytes and allocation overhead | Selected allocator/platform plus complete ResourceID and workspace inventory | OPEN |
| Opaque decoder/library workspace (`B_opaque`) | Q-T16 selected decoder/API contract and bounded configuration/evidence | OPEN — separate byte component; no total process-memory bound while unknown |
| Project container/migration/commit peak | Q-T15 persistence and crash/durability evidence | OPEN |
| Framework/macOS target and executor | Q-T01/Q-T03 | OPEN |
| Global Freeze mixed-result policy | AC-AUD-028 owner decision | OPEN |
| Multiple-document and process-exit policy | Owner-approved lifecycle policy | OPEN |

A finite global byte bound is not established while opaque workspace or any materialized allocation path can exceed its pre-reserved extent. A finite non-byte bound is not established while producer/reader/worker/operation maxima or pool enforcement are unknown. A capacity proof does not establish scheduler fairness or eventual completion; service/liveness evidence remains separate.

## 8. Planned validation fixtures — not executed

These extend existing RES-ADM, RES-CAP, RES-COEX, RES-CLOSE, RES-MAN, RES-WORK, RES-FENCE and RES-QUIESCE families. They add no formal AC IDs and are not authorized or executed by this document.

| Fixture | Stimulus | Required oracle |
|---|---|---|
| RES-GVEC-01 | Enumerate every admitted root/child domain and resource dimension | Every capacity-bearing obligation has one owner, identity, dimension, reservation point and release predicate |
| RES-GVEC-02 | Two layer aliases reference one immutable ResourceID | Physical bytes/retirement identity are counted once; independent reader leases remain distinct |
| RES-GVEC-03 | Candidate replacement performs moving growth with old + new + workspace | Peak byte vector includes all simultaneously live extents until old disposal |
| RES-GVEC-04 | Restore root dispatches decode/render child work | Child inherits root reservation; no duplicate charge and no unreserved materialization |
| RES-GVEC-05 | Recording + Freeze + Save overlap | Union vector includes writer, writable pages, snapshot, independent leases, serializer staging and completion paths |
| RES-GVEC-06 | Sample replacement overlaps old voices/grains/readers | Active/candidate/retiring bytes and reader/retirement capacities remain charged |
| RES-GVEC-07 | Device reconfiguration overlaps an old callback generation | Candidate, anchor, in-flight callback, consumer drain and retirement are independently represented |
| RES-GVEC-08 | MIDI reconnect overlaps old producer callbacks and consumer backlog | Active/candidate/retiring queue sets, producer streams, callback return and consumer drain are separately bounded |
| RES-GVEC-09 | Restore candidate overlaps the current runtime and migration staging | One root owns children; old runtime remains authoritative until complete candidate publication |
| RES-GVEC-10 | Global Freeze creates four participant outcomes and a root aggregate | All five logical result obligations are reserved; mixed-result policy is not inferred |
| RES-GVEC-11 | Shutdown reaches atomic pre-seal with accepted work and close-scope operations | Manifest covers the exact feasible set; only incremental close-scope identities are charged; no post-seal admission |
| RES-GVEC-12 | One domain enters Quarantine while another domain has accepted work | Quarantined charges are retained; unrelated progress cannot steal its slots or bytes |
| RES-GVEC-13 | Disposal identity survives root close/replay compaction | Persistent allocation/replay/disposal capacities remain charged until exact transfer/release |
| RES-GVEC-14 | Composite slot is used for two simultaneously live obligations | Disjoint fields, generation, writers, consumers and aggregate release predicate are proven |
| RES-GVEC-15 | Compare sum of isolated maxima, largest isolated maximum and feasible-state occupancy | Only the feasible-state mapping is accepted; neither unsafe max-only nor unjustified Cartesian sum is used |
| RES-GVEC-16 | Decoder-private workspace has no finite evidence | `B_opaque` remains a separate unknown byte component, is not folded into `B_known` or treated as zero; no total process-memory bound is claimed and dependent admission/readiness remains blocked |
| RES-GVEC-17 | Cross-domain bundle exhausts one non-byte dimension while other dimensions have headroom | Whole bundle is rejected atomically before its boundary; no partial charge or pool theft |
| RES-GVEC-18 | Multiple-document or mixed Global Freeze state is encountered while owner policy remains open | No undocumented state is assumed; the applicable owner gate remains explicit and no policy is inferred |


| RES-GVEC-19 | Root/displacement and structural pipeline completeness | A_d/U_d/S_d/P_d/J_d appear once; child inheritance and aggregate bounds are derived without duplicate root/command/job charges. |
| RES-GVEC-20 | Permit/replay/attempt/allocation completeness | PM_d/I_d/W_d/G_d/A_live_max/I_persist_max are represented; permit, replay, attempt and allocation identities are not conflated. |
| RES-GVEC-21 | Typed outcome and execution completeness | Cmat_d/Cext_d/Ccancel_d/X_d/Cw_d/D_d and persistent variants retain separate lifetimes and exact release predicates. |
| RES-GVEC-22 | Reader/retirement independence | N_r/L_r/R_max/RetireDoneSlots remain independently occupied when one retirement is delayed by multiple readers. |
| RES-GVEC-23 | Completion/status/lifecycle mapping | Cap_term/Cap_recon/Cap_status/Cap_life map to physical records; CompletionMax is derived and not added again. |
| RES-GVEC-24 | Recording and device/MIDI dimension completeness | Pinned/writable pages, producer streams, callback anchors/in-flight callbacks, queue sets, event slots and consumer backlog remain distinct. |
| RES-GVEC-25 | Render, shutdown, quarantine and persistent closure | Voice/grain and render-generation retention, close manifest, quarantine, I_persist_max and D_persist_max remain visible through root close. |
| RES-GVEC-26 | Byte/metadata/aggregate no-double-count | ResourceID bytes and record backing bytes are counted once; B_opaque stays separate; aggregate maxima and logical classes are not added as new pools. |

**Shared oracle:** root/domain/operation/generation identities; distinct ResourceID and extents; reserved/materialized byte transition; reader/lease/page identities; producer/callback/consumer identities; worker/attempt/completion/replay identities; physical slot and SlotGeneration; reservation provenance; feasible-state ID; ledger revision; exact-once transition count; and lifecycle/quarantine aggregate.

## 9. Integration, traceability and disposition

- Resource Coordinator: global vector calculation and atomic all-dimension admission; IF-01/03/05/06/07/09/11/12.
- Memory Admission: distinct ResourceID bytes, reserved extents, known workspace and independent non-byte dimensions; `B_opaque` remains a separate unresolved process-memory evidence component.
- Standalone Admission Concurrency Envelope: required state set, permitted combinations and explicit exclusions.
- Capacity Evidence Matrix: one row per vector dimension, source, enforcement point and fail-closed result.
- Completion/Shared-Pool Proof: logical-obligation-to-slot mapping and exact coexistence/transfer predicates.
- Threading/Ownership: coordinator non-RT ownership, no callback waits/allocations and independent fence/lease release.
- Architecture Traceability and Phase 5 backlog: RES-GVEC-01…18 as planned fixtures only.
- Standalone Readiness Gate: documentary evidence boundary only; no SG criterion is closed.

DECISIONS_LOG.md is not modified. DEC-017/019/020/025/028/039/040/042/043 remain authoritative. DEC-043 keeps active engineering work Standalone-only without changing approved R1 AU/VST3 product scope. AC-AUD-028 and multiple-open-document policy remain owner-gated. The documented readiness snapshot remains 7/66 and R1 acceptance/release-gate traceability remains 124/124.

No numeric maximum, byte budget, framework, decoder, device/MIDI API, allocator, queue, synchronization primitive, executor, scheduler, retry/timeout, record ABI or product policy is selected. No source code, DSP, Plugin Shell, UI, AU/VST3 host research/implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or PR merge was performed.


## 10. Feasible-state × failure-cut cross-product closure — 2026-11-30

Normative companion: [Feasible-State × Failure-Cut Cross-Product Coverage Audit](PHASE3_FEASIBLE_STATE_FAILURE_CUT_CROSS_PRODUCT_COVERAGE_AUDIT.md).

- The 14 existing feasible states FS-00…FS-13 are classified against FC-0…FC-6, producing 98 explicit state/cut cells. State definitions and global vector dimensions are unchanged.
- Reachable, conditional and not-a-distinct-state classifications are state-envelope judgments; they do not claim implementation, numeric sufficiency or a selected recovery algorithm.
- The cross-product adds no recovery pool. It evaluates each state/cut using identity-unioned ResourceID/allocation-generation bytes and the existing separate non-byte dimensions.
- High-risk overlaps include Recording+Freeze+Save, sample replacement+device/render, device callback+MIDI producer, Restore+Save, Global Freeze+recording+Save, shutdown+active readers/callbacks, and quarantine+persistent disposal.
- RES-FSC-01…18 are planned cross-product fixtures only. They supplement RES-GVEC and operation/cut families; they are not executed tests.
- Q-T07/Q-T16/Q-T17/Q-T15, AC-AUD-028, multiple-open-document policy and process-exit callback policy remain open. No state is excluded by an unapproved concurrency assumption.

No numeric capacity, pool, API, executor, synchronization primitive, recovery policy, benchmark, Phase 5 execution or readiness-gate closure is selected.


## 11. Cross-document byte and asynchronous-record semantic reconciliation — 2026-11-30

- `B_known` is the Resource Coordinator's project-owned byte ledger. `B_opaque` is a separate decoder/library-private workspace component under Q-T16; it is neither charged as a project-owned ResourceID nor assumed to be zero. `B_total = B_known + B_opaque` remains unknown until the opaque component has a finite authoritative bound.
- `J_d/J_max` count queued/dispatched preparation-job records through safe job closure. `X_d` counts executing attempts; `Cw_d` counts worker completion destinations retained through exact writer fencing and result consumption/reconciliation. These are independent dimensions and must not be substituted for one another.
- The bounded-retirement, concurrency-envelope, capacity-evidence and Memory Admission references are reconciled to these meanings. Existing fixture IDs are reused; RES-GVEC-16 now explicitly checks the separate `B_opaque` dimension.
- This is a terminology/accounting correction only. No maximum, pool, API, executor, owner policy or measurement is selected. Q-T07/Q-T16 and all finite maxima remain open; readiness remains 7/66 and R1 traceability 124/124. No tests, benchmark, implementation or Phase 5 execution was performed.


## 12. Global vector component completeness and no-double-count reconciliation — 2026-11-30

Normative audit: [Global Vector Component Completeness and No-Double-Count Audit](PHASE3_GLOBAL_VECTOR_COMPONENT_COMPLETENESS_AND_NO_DOUBLE_COUNT_AUDIT.md).

- The §4 projection now explicitly carries every independently exhaustible family already defined in §2.2 and the capacity/ownership source registers: roots/displacement, command/publication/jobs, readers/leases, permit/replay/attempt/allocation, typed outcomes/execution, retirement identity and completion destination, completion/status/lifecycle, recording pages, device/MIDI ingress, render retention, shutdown/quarantine and persistent outliving-root obligations.
- The previous scalar B_known formula under the vector heading was replaced by the grouped V(s) projection. Physical bytes remain deduplicated by ResourceID/allocation generation; record/queue/manifest backing bytes are included once in B_known while slot/lease/stream counts remain separate dimensions.
- RootMax, ReplayMax, S_max, P_max, J_max, L_max, R_max and CompletionMax remain derived views, not additive pools. Logical Cap_* classes are mapped to physical slots under the existing coexistence proof.
- Added RES-GVEC-19…26 as planned schema-completeness/no-double-count fixtures. No fixture was executed.
- B_opaque remains a separate unresolved Q-T16 evidence component; B_total remains unknown. Q-T07 and all finite maxima remain open. Readiness remains 7/66 and R1 traceability remains 124/124.

No API, allocator, executor, queue, synchronization primitive, numeric maximum, owner policy, measurement or implementation is selected. No Phase 5 execution, benchmark, DSP, Plugin Shell, AU/VST3 host work or merge was performed.
