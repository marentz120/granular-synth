# Phase 3 Capacity Evidence and Enforcement Matrix

**Version:** 0.1 — Standalone capacity-source and pre-boundary enforcement crosswalk (2026-11-29)  
**Status:** Architecture evidence matrix; every numeric maximum remains OPEN unless a row cites a closed source and a verified enforcement configuration.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 SDK, host-callback and host-persistence work remain deferred.  
**Authority:** DEC-017/019/020/025/028/039/040/042/043; Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17; GS-ARC-006/007; GS-MID-001…008; GS-SMG-001…021; GS-PRS-001…009; GS-NFR-001/005/008.  
**Related contracts:** Standalone Admission Concurrency Envelope; Bounded Retirement and Completion Capacity; Bounded Permit and Completion Record Capacity; Resource Coordinator; Reservation-Enforced Materialization; Threading and Ownership; Memory Admission and Render Capacity.

## 1. Purpose

The existing audits define symbolic maxima and local admission rules. This matrix connects each Standalone domain to four things that must be evidenced together:

1. **Source of the bound** — an approved product constraint, a selected platform/API guarantee, an explicit bounded configuration, or separately authorized measurement.
2. **Enforcement point** — the exact boundary where work is rejected before it creates an allocation, reader, callback, queue, worker or asynchronous obligation that cannot be represented.
3. **Failure behavior** — the state that remains authoritative when a capacity dimension is exhausted.
4. **Validation oracle** — a planned fixture that proves the boundary is enforced, rather than merely documenting a desired maximum.

This is a crosswalk, not a source of new limits. It does not select numeric capacities, platform APIs, framework, allocator, synchronization primitive, queue topology, worker count, codec, product policy or benchmark configuration.

## 2. Evidence classes and closure rule

| Class | Acceptable evidence | Example in this project | Insufficient by itself |
|---|---|---|---|
| **P — approved product constraint** | An explicit approved decision or R1 requirement | Four layer identities (DEC-017); one central sequencer (DEC-019); four global-Freeze participants (DEC-020/042); five logical recording targets (DEC-020); six-minute stereo 48 kHz source target (DEC-028) | Turning product cardinality into concurrent jobs, readers, sessions, callbacks or memory caps |
| **A — platform/API guarantee** | The selected Standalone API's documented and verified callback, lifecycle, format or quiescence guarantee on supported targets | Device callback overlap/stop semantics; MIDI producer serialization; decoder output and private-workspace bounds | Assuming CoreAudio, MIDI or AudioToolbox behavior before the API/contract is selected and checked |
| **C — bounded configuration** | An explicit finite implementation configuration enforced before work begins, with storage charged in the global ledger | Fixed worker slots, queue slots, reader/lease records, root-operation caps and preallocated pools | A UI limit, typical usage, currently active thread count or an unenforced constant |
| **M — authorized measurement** | Separately authorized, reproducible evidence on the declared reference machine and workload | Q-T07 voice/grain/CPU/RAM capacity; aggregate peak-memory evidence | An inferred value, an unapproved benchmark, or raw sample-payload arithmetic treated as a total process budget |
| **O — owner policy** | An explicit owner decision recorded in the decision log or approved source document | Multiple-open-document policy; AC-AUD-028 Global Freeze mixed-preparation outcome | A technical convenience, a successful-subset assumption, or an all-or-nothing assumption |

A finite maximum is closed only when its source is identified, its unit and lifetime are unambiguous, its enforcement point is implemented before the relevant boundary, its storage is included in the shared ledger, and its saturation path is covered by a validation oracle. A planned fixture or a documented proposal does not satisfy implementation or verification.

## 3. Domain capacity and enforcement matrix

| Domain | Capacity dimensions to close | Evidence source required | Enforcement point | Fail-closed behavior | Current blocker / planned fixture |
|---|---|---|---|---|---|
| **Root document/session transactions** | A_d; root slots; child-operation envelope; U_d displacement; root-close obligations | Approved document policy (including the unresolved multiple-open-document policy); Q-T15 lifecycle/persistence contract; bounded coordinator configuration | Root admission, before candidate document/runtime creation or child dispatch. Child decode/analysis/render preparation inherits the root reservation unless it owns a distinct allocation/capacity claim | Reject/defer the new root before work starts; keep the current valid document/runtime authoritative; no partial child reservations | Multiple-open-document policy is owner-gated; restore/migration job and child-operation maxima are not configured. RES-CAP-01 |
| **Sample, asset and decoder materialization** | A_d/U_d; J_d; PM_d/G_d; Cmat_d; A_live_max; project-owned `B_known`; separate opaque `B_opaque` | Q-T16 format/bit-depth fixtures and selected decoder/API guarantees; bounded chunk/output policy; Q-T07 only where aggregate runtime capacity is involved | Preflight file metadata and checked extents; obtain a permit before every project-owned allocation/chunk/growth; admit old + candidate + staging coexistence before replacement | Abort the candidate off RT; preserve the old active sample; never publish an overshoot; do not silently select an unapproved fallback decoder; do not treat `B_opaque` as zero or as a ResourceID-ledger charge | AudioToolbox private workspace and complete supported-format evidence remain open. RES-CAP-02 |
| **Project open, restore and migration** | A_d/U_d; child jobs; PM_d/G_d; Cmat_d; A_live_max; old + candidate + migration/staging peak | Q-T15 container/schema/migration and durability evidence; DEC-025/042 required payload inventory; bounded parser/chunk rules | Validate header/manifest/extent arithmetic before large allocation; reserve the complete root peak; permit each materialization; publish only after complete validation | Reject invalid or over-capacity candidate; retain the previous runtime and source project; no partial restore publication or silent required-payload omission | Container framing/codec/migration and multi-document policy remain open. RES-CAP-03 |
| **Recording pages and Freeze snapshots** | Session/job maxima; distinct pinned-page capacity; writable-page capacity; N_r/L_r reader/lease records; snapshot/copy bytes; U_d/R_max retirement obligations | DEC-025/042 payload and snapshot semantics; bounded page/range model; authorized workload evidence for numeric retention; O-class AC-AUD-028 decision for mixed Global Freeze results | Reserve the complete reader-lease set and writable-page headroom before publishing a snapshot descriptor; admit one Global Freeze root with four layer participants; keep recorder writes off leased pages | If any required lease or writable capacity is unavailable, publish no snapshot descriptor and roll back partial leases off RT; recording and prior snapshots remain valid. Do not infer mixed-result policy | Page/segment/session maxima remain open; AC-AUD-028 remains owner-gated. RES-CAP-04 and RES-CAP-10 |
| **Device and render generations** | A_d/U_d; callback reader N_r/L_r; S_d/P_d/J_d; render scratch and old/new generation bytes | Q-T01/Q-T03 selected Standalone platform/framework; Q-T17 supported rate/block matrix; selected API callback overlap and stop/quiescence guarantees | Admit candidate configuration and scratch before activation; enforce callback/reader registration bound; retain old generation until all callbacks/readers quiesce and non-RT retirement completes | Reject/defer reconfiguration before activation if the candidate or retirement path cannot be represented; keep old configuration authoritative; callback never waits or frees | Framework/device API, callback overlap and supported target matrix remain open. RES-CAP-05 |
| **MIDI producer topology and reconnect** | Producer-stream maximum; per-stream queue slots/stride/control metadata; A_d/U_d; producer reader and completion records | Selected MIDI API's callback-concurrency guarantee; explicit endpoint/stream admission policy; normalized event envelope and bounded payload | Reserve the entire candidate queue set before enabling its producer callbacks; one SPSC queue only where one producer execution context is proven serialized; retain old/candidate/retiring sets during reconnect | Keep the candidate stream unavailable on admission failure; do not merge endpoints or silently substitute another source; retire old storage only after producer quiescence and consumer drain/rejection | Endpoint count is not stream count; API and producer ceiling remain open. RES-CAP-06 |
| **Voice, grain and runtime pools** | Global pool slots; per-layer admission/fairness capacity; pool-generation U_d; reader/retirement records; associated sample/window references | Q-T07 fixed-pool architecture plus separately authorized reference-machine CPU/RAM/voice/grain evidence; Q-T08 single-render-thread planning boundary | Enforce pool and per-layer admission at the render-generation/note/grain admission boundary using already prepared fixed storage; no pool growth or ledger consultation on the callback | Apply only the already documented deterministic overload contract; reject/defer work within the bounded render budget and preserve valid active objects; no adaptive CPU-feedback policy is inferred | Numeric voices/grains/pool sizes and worst-case four-layer evidence remain open. RES-CAP-07 |
| **Permit, replay, retirement and completion metadata** | A_d; PM_d/I_d/W_d/G_d; Cmat_d/Cext_d/Ccancel_d/D_d; A_live_max; I_persist_max/D_persist_max; R_max/S_max/P_max/J_max/L_max; CompletionMax | Bounded Permit/Completion proof; Bounded Retirement proof; bounded producer/reader inventory; bounded operation sequence or safe compaction watermark plus generation fencing | Reserve record slots and backing bytes before permit issue/claim, every async boundary, publication and disposal dispatch; compact replay state only after all relevant producers/workers are fenced and terminal results consumed | Reject before issue/claim/dispatch/publication when any required slot is unavailable; retain OutcomeUnknown and live allocation charges; never drop/overwrite completion or release on timeout | Every maximum, record layout and safe compaction implementation remains open. RES-CAP-08 |
| **Cross-domain peak envelope** | Union of distinct live allocation IDs plus unmaterialized reservations; each non-byte capacity dimension; root/child no-double-count ownership | Required overlap scenarios in the concurrency envelope; actual bounded per-domain maxima from the rows above; global Resource Coordinator ledger | Atomic root/child admission against the one shared ledger, before any child allocation/reader/worker/callback activation; re-evaluate only by a bounded reservation extension before additional materialization | Reject the whole bundle or child extension without partial charges; keep old active state; never allow per-domain sub-ledgers to spend the same headroom | Required overlap set exists, but maxima and allowed scenario combinations are not yet closed. RES-CAP-09 |

## 4. Canonical symbol reconciliation

The concurrency-envelope audit defines **A_d** as the maximum simultaneously outstanding admitted root transactions in domain d, including Preparing, Prepared, PublishPending, Active and not-yet-Retired work.

The bounded permit proof's earlier **T_d** label described the same root-transaction maximum. This matrix normalizes the symbol to **A_d**: T_d is not an additional independent capacity dimension and must not be multiplied or added as a second pool. The permit proof is updated to use A_d in its definitions and inequalities.

Other symbols remain distinct:
- **U_d** counts distinct displaced old allocation/object generations per root after physical-allocation identity deduplication.
- **S_d/P_d/J_d** are per-root structural-command, publication-result and preparation-job maxima. **X_d/Cw_d** separately represent executing attempts and worker-completion destinations.
- **N_r/L_r** are reader-instance and per-reader lease-record maxima.
- **PM_d** is permit-record capacity; it is not **P_d**, which remains publication-result capacity.
- **A_live_max** counts materialized allocation records that may outlive their originating root.
- **I_persist_max** and **D_persist_max** cover replay and disposal-completion obligations that outlive the root.
- **R_max/S_max/P_max/J_max/L_max** remain the global retirement/command/publication/preparation/lease bounds.

## 5. Global admission and evidence algorithm

For each root transaction, the admission owner must produce a reviewable envelope before dispatch:

1. Identify the canonical domain, root ID/generation, owner and completion authority.
2. Declare A_d and U_d, plus the per-root command, publication, preparation, reader/lease, permit, attempt, allocation and completion maxima that the operation can consume.
3. Expand required overlap scenarios and identify distinct physical allocation IDs, reserved-but-not-materialized bytes and non-byte capacity tokens. Deduplicate shared immutable payloads by allocation identity; do not deduplicate independent lease records.
4. Include old + candidate + staging/workspace coexistence and any resources that outlive root close.
5. Reserve the complete vector atomically in the global coordinator. A child operation inherits the root envelope unless it introduces a distinct allocation or capacity claim.
6. Enforce each local cap before its boundary: root admission, child dispatch, permit issue/claim, reader registration, callback/producer activation, pool admission, publication or disposal dispatch.
7. On exhaustion, reject/defer before crossing that boundary and retain the previous valid generation. No callback waits, allocates fallback metadata, consults the coordinator or frees.
8. Record the evidence class, source revision, target configuration, enforcement location and planned/verified fixture for every closed value.

The envelope is finite only if every contributing maximum is finite and enforced. A bound on active worker threads is not a bound on admitted operations whose publication, readers or retirement are still outstanding.

## 6. Owner gates and non-claims

- **AC-AUD-028 remains OPEN.** This matrix requires complete resource admission for the four Global Freeze participants but does not choose successful-subset versus all-or-nothing publication after mixed preparation results. RES-CAP-10 is a guard fixture, not a policy decision.
- **Multiple-open-document policy remains OPEN.** No concurrent-document count is inferred.
- **Q-T07 remains an authorized-evidence gate.** No voice/grain cap, CPU target or total RAM budget is invented, and no benchmark is run.
- **Q-T15/Q-T16/Q-T17 and Q-T01/Q-T03 remain open** for their documented container, decoder, device and target evidence.
- DEC-004/026 product-format approval is not changed, but DEC-043 keeps AU/VST3 engineering and host research deferred until the Standalone readiness gate.
- Four layers, four Global Freeze participants, five logical recording targets and the six-minute sample target are product/workflow facts, not concurrency maxima.
- The 124/124 R1 acceptance/release-gate links are traceability coverage, not implementation or test evidence.

## 7. Planned validation fixtures — not executed

| Fixture | Scenario | Required oracle | Requirement / decision linkage |
|---|---|---|---|
| RES-CAP-01 | Root transaction and child-operation envelope reaches its enforced limit | New root/child is rejected before candidate creation/dispatch; current document/runtime and ledger remain unchanged | GS-PRS-001…009; GS-NFR-005/008 |
| RES-CAP-02 | Sample decode, chunk materialization or replacement reaches permit/decoder-workspace bound | No unpermitted project-owned allocation or publication occurs; old sample remains active; opaque decoder workspace is reported as unknown rather than zero | GS-SMG-001…021; GS-NFR-001/005/008; Q-T16 |
| RES-CAP-03 | Restore/migration peak cannot coexist with current runtime under the admitted envelope | Candidate is rejected before over-capacity materialization/publication; prior runtime and source project remain valid | GS-PRS-001…009; DEC-025/042 |
| RES-CAP-04 | Recording/Freeze capture cannot reserve all leases plus writable-page headroom | No partial snapshot descriptor is published; partial leases roll back off RT; recorder does not wait or overwrite leased pages | GS-SMG-001…021; DEC-025/042 |
| RES-CAP-05 | Device/render candidate overlaps an old in-flight callback generation | Old generation remains charged until proven quiescent; candidate activation is rejected if its complete envelope/retirement path cannot be reserved | GS-ARC-006/007; GS-NFR-001/005/008; Q-T17 |
| RES-CAP-06 | MIDI reconnect creates active, candidate and retiring producer-stream generations | Candidate callbacks are not enabled until the full queue set is admitted; concurrent producers never share an unproven SPSC queue | GS-MID-001…008; GS-NFR-001/005/008 |
| RES-CAP-07 | Voice/grain pool reaches its configured deterministic admission boundary | No allocation/growth or unbounded work occurs on render; overload follows the approved deterministic contract; numeric cap is sourced from authorized Q-T07 evidence | GS-ARC-006/007; GS-NFR-001/005/008; DEC-017/028 |
| RES-CAP-08 | Permit/replay/attempt/allocation/completion/retirement record pool saturates | The operation is rejected before its next async/publication boundary; no replayable result is evicted and no completion is lost | GS-NFR-001/005/008; GS-SMG-001…021; GS-PRS-001…009 |
| RES-CAP-09 | Required cross-domain overlap is admitted against the global peak vector | Distinct physical allocations are counted once; independent leases and non-byte capacities remain separate; next bundle is rejected atomically when any dimension is full | GS-ARC-006/007; GS-SMG-001…021; GS-PRS-001…009 |
| RES-CAP-10 | Global Freeze preparation produces mixed per-layer outcomes before AC-AUD-028 is approved | Architecture/test harness reports the unresolved owner gate and does not assert either successful-subset or all-or-nothing publication behavior | DEC-020/042; GS-SMG-021; AC-AUD-028 |

These fixtures are design artifacts only. They do not add R1 acceptance IDs, executed test results, benchmark authorization, hardware evidence or implementation evidence.

## 8. Disposition

This matrix closes the documentation crosswalk between symbolic capacities, evidence sources, enforcement points and fail-closed behavior. It does **not** close any numeric maximum or readiness gate. The next implementation-independent review should verify that every source document uses the same canonical A_d root-transaction symbol, every matrix row has one authoritative owner, and every capacity exhaustion path is represented in the global ledger and planned validation backlog.

No product decision, framework/API, allocator, synchronization primitive, numeric capacity, process-memory budget, benchmark or implementation is selected by this document.


## 9. Close-scope capacity crosswalk — 2026-11-29

The [Close-Scope Capacity Inventory and Pre-Reservation Proof](PHASE3_CLOSE_SCOPE_CAPACITY_INVENTORY_AND_PRE_RESERVATION_PROOF.md) extends this matrix from per-domain activation/publication boundaries to the SD-00…SD-16 shutdown path.

- Existing root/job/replay/permit/reader/callback/retirement/disposal reservations remain the canonical capacity for their original identities; close-scope is a reserved subset, not a second ledger.
- Shutdown control/status, close-only jobs/results, reader leases created by shutdown Save, quarantine identities, disposal dispatch and staging bytes are counted only where not already covered by a live root or lifecycle record.
- The enforcement point is always before the boundary that can create the obligation: root admission, worker dispatch, callback registration, reader exposure, recording/Freeze start, Save start, publication, disposal dispatch or root transfer.
- Saturation rejects/defer before that boundary. After crossing it, the existing identity and all charges remain live/quarantined; no emergency record or RT fallback is permitted.
- Capacity is evaluated over feasible concurrent sets from the shutdown DAG. No assumption is made that one app-level quit means one document generation.

RES-CLOSE-01…12 are planned fixtures only. This crosswalk assigns no numeric maximum and closes no readiness gate.

## 10. Completion producer/consumer and symbol-reconciliation crosswalk — 2026-11-30

The [Per-Domain Completion Producer/Consumer and Capacity Reconciliation Matrix](PHASE3_PER_DOMAIN_COMPLETION_PRODUCER_CONSUMER_AND_CAPACITY_RECONCILIATION_MATRIX.md) supplies the missing per-domain producer, first consumer, ledger consumer, status owner and independent-fence map.

The crosswalk retains A_d/J_d/X_d/Cw_d and the typed permit/disposal outcomes as the canonical admission/execution/worker-result dimensions; S_max/P_max, R_max/RetireDoneSlots and L_max remain command/publication/retirement/reader dimensions. Cap_term,d, Cap_recon,d, Cap_status,d and Cap_life,d are logical record classes reconciled against those existing identities, not additive pools by assumption. CompletionMax is the aggregate over feasible overlap sets. Any in-place record transfer requires a lifetime/no-coexistence proof.

No maximum is closed by this crosswalk. API/executor evidence, finite domain/reader/producer maxima, status/quarantine storage and coordinator service policy remain OPEN. RES-PCC-01…12 are planned only.

## 11. Shared-pool coexistence and slot-transfer evidence — 2026-11-30

The [Completion Record Lifetime Coexistence and Shared-Pool Transfer Proof](PHASE3_COMPLETION_RECORD_LIFETIME_COEXISTENCE_AND_SHARED_POOL_TRANSFER_PROOF.md) defines the evidence required before symbolic maxima can be reduced by physical slot sharing.

- Every feasible overlap state must admit a complete mapping from live logical obligations to pre-reserved physical slots or disjoint fields in a proven composite envelope.
- Pool capacity is the maximum simultaneous occupied-slot count over feasible states. It is neither the sum of all independent class maxima nor the largest class maximum in isolation.
- A shared slot requires schema/field capacity, exact slot-generation ownership, bounded writers/consumers, failure retention and a release predicate covering every represented obligation.
- In-place transfer requires old-role consumption, writer fencing, retry/replay closure, destination reservation and a single serialized commit. OutcomeUnknown retains conservative source/destination charges.
- Physical allocation bytes, metadata bytes, slot counts, execution slots, reader leases, callback anchors and replay identities remain separate accounting dimensions.

RES-COEX-01…18 are planned evidence fixtures only. All numeric maxima and implementation enforcement remain OPEN; no readiness gate is closed.

## 12. Feasible-state global vector crosswalk — 2026-11-30

The [Feasible-State Capacity Enumeration and Global Reservation Vector Proof](PHASE3_FEASIBLE_STATE_CAPACITY_ENUMERATION_AND_GLOBAL_RESERVATION_VECTOR_PROOF.md) supplies the system-level state set and reservation vector over the existing matrix dimensions.

- The global byte dimension uses distinct ResourceID/allocation-generation identities plus committed unmaterialized extents and known workspace (`B_known`); Q-T16 opaque decoder workspace is a separate unknown `B_opaque` component, not zero and not a project-owned ledger charge.
- The non-byte vector preserves A_d/U_d, S_d/P_d/J_d, N_r/L_r, permit/replay/attempt/allocation/typed outcomes, X_d/Cw_d/D_d, pinned/writable pages, producer/callback/queue, render-pool, retirement/disposal and lifecycle/quarantine dimensions.
- Cap_term/Cap_recon/Cap_status/Cap_life and CompletionMax are logical/derived views mapped to underlying physical records; they are not blindly added as extra pools.
- The feasible set combines required overlaps and all additional combinations permitted by the enforced policy. Only a pre-boundary enforceable rule can exclude a combination.
- The Resource Coordinator reserves the entire incremental vector atomically. Any exhausted or unbounded dimension rejects before the operation boundary with no partial charge.
- RES-GVEC-01…18 extend RES-CAP/RES-COEX and remain planned only. No numeric maximum, process-memory bound or readiness gate is closed.


## 13. Capacity dimension ownership and source closure — 2026-11-30

The [Capacity Dimension Ownership and Source Closure Register](PHASE3_CAPACITY_DIMENSION_OWNERSHIP_AND_SOURCE_CLOSURE_REGISTER.md) closes the remaining documentary ambiguity about who is authoritative for each capacity dimension without assigning a human owner or changing a product decision.

- Every dimension now has one primary domain contract owner, one shared admission authority (the Resource Coordinator), an evidence class, a pre-boundary enforcement owner and an independent release predicate.
- Domain owners remain authoritative for payload/lifecycle semantics; the Resource Coordinator alone owns global reservation and exact-once ledger reconciliation. Neither authority may substitute for the other's evidence.
- The register covers root/child transactions, sample/decoder materialization, restore/migration, recording/Freeze retention, device/render callbacks, MIDI producer streams, voice/grain pools, permit/replay/completion/retirement records, global feasible-state vectors, callback anchors/payloads, status/quarantine and persistent disposal.
- Each future closure must record exact source commit SHA, API/configuration or authorized measurement, unit/lifetime, enforcement location, ledger identity, saturation behavior, release proof and fixture result.
- RES-CAPOWN-01…12 are planned register-completeness fixtures only. No finite maximum or readiness gate is closed.

DECISIONS_LOG remains unchanged. Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17, AC-AUD-028 and multiple-open-document policy remain open. Documentary readiness remains 7/66 and R1 acceptance/release-gate traceability remains 124/124.


## 14. Pre-boundary enforcement contract audit — 2026-11-30

The [Pre-Boundary Enforcement Contract Audit](PHASE3_PRE_BOUNDARY_ENFORCEMENT_CONTRACT_AUDIT.md) turns the domain-level enforcement points in §3 into an ordered contract across the IF, coordinator, memory and threading specifications.

- A resource-bearing obligation must have its complete required global reservation and bounded terminal/failure destination before the first side effect that can create it.
- The order is: classify root/child → validate identity/extents → reserve the complete vector atomically → reserve local slots/leases/queues/completion/failure destinations → materialize/prepare under permits → cross the domain boundary → publish/activate at one generation-checked point → reconcile/release on independent evidence.
- The domain owner enforces its local bound; the Resource Coordinator remains the sole global ledger authority. A coordinator approval does not replace domain-side enforcement.
- The audit maps document roots, sample/decode, restore, save/readers, recording, Freeze, structural publication, worker dispatch, device callbacks, MIDI producers, render pools, retirement/disposal and shutdown sealing to PRE-BND-01…14.
- RES-PRE-01…14 are planned fixtures only. No implementation/API call, finite maximum or readiness gate is established.
- Opaque decoder workspace, callback/executor fences, all concurrency maxima, AC-AUD-028 and multiple-open-document policy remain OPEN.

DECISIONS_LOG is unchanged. DEC-004/026 product-format approval and DEC-043 Standalone-first execution remain intact.

 
## 15. Failure-cut evidence provenance and recovery-capacity closure — 2026-11-30

The [Failure-Cut Evidence Provenance and Recovery-Capacity Matrix](PHASE3_FAILURE_CUT_EVIDENCE_PROVENANCE_AND_RECOVERY_CAPACITY_MATRIX.md) binds FC-0…FC-6 to canonical evidence classes, reservation identities, ledger revisions, capacity dimensions and release predicates.

- Recovery capacity is a derived view over existing pools, not a new additive pool. Physical bytes are deduplicated by ResourceID/allocation generation; non-byte obligations retain their own identities.
- Every admitted transaction records source provenance, unit/lifetime, enforcement boundary, reservation identity, expected ledger/domain revision, terminal destination and declared post-cut disposition.
- RES-FCE-01…16 are planned only. Q-T16 opaque decoder workspace remains unknown; Q-T07/Q-T15/Q-T17, AC-AUD-028 and multiple-open-document policy remain open.

No numeric maximum, API, allocator, executor, recovery algorithm, benchmark or gate closure is selected.


## 9. Global vector semantic cross-check — 2026-11-30

The feasible-state reservation vector keeps `B_known` and Q-T16 `B_opaque` as separate byte components. `B_opaque` remains OPEN and prevents a complete process-memory-bound claim. The canonical asynchronous-record mapping is also explicit: `J_d` = preparation-job records, `X_d` = executing attempts, `Cw_d` = worker-completion destinations. No one dimension substitutes for another. No numeric bound or evidence closure is claimed.


## 16. Global vector component completeness and no-double-count reconciliation — 2026-11-30

Normative audit: [Global Vector Component Completeness and No-Double-Count Audit](PHASE3_GLOBAL_VECTOR_COMPONENT_COMPLETENESS_AND_NO_DOUBLE_COUNT_AUDIT.md).

- The vector schema now projects all source-register dimensions explicitly: A_d/U_d; S_d/P_d/J_d; N_r/L_r; PM_d/I_d/W_d/G_d/A_live/I_persist; Cmat/Cext/Ccancel/X/Cw/D and persistent variants; R_max/RetireDoneSlots; Cap_term/Cap_recon/Cap_status/Cap_life; recording pages; producer/callback/queue; render; close-scope/quarantine; and opaque bytes.
- The source/owner/enforcement/release rows in §3 remain authoritative. The Resource Coordinator owns the shared ledger; domain owners retain semantic and release authority.
- Aggregates and logical classes are not additional pools. A physical slot is shared only under the exact record coexistence/transfer proof; metadata backing bytes remain in B_known once.
- RES-GVEC-19…26 are planned only. No numeric capacity, API, measurement or gate closure is added.

Q-T07/Q-T16 and all finite maxima remain open. Documentary readiness remains 7/66; R1 traceability remains 124/124.
