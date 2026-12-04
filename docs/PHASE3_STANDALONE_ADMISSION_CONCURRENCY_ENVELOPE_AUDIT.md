# Phase 3 Standalone Admission Concurrency Envelope Audit

**Version:** 0.1 — symbolic concurrency envelope and required-overlap matrix (2026-11-29)  
**Status:** Architecture evidence map; numeric maxima, implementation choices and unresolved owner policies remain OPEN.  
**Scope:** macOS Standalone R1 only under DEC-043. AU/VST3 host callback and host-reader work remains deferred.  
**Authority:** DEC-017/019/020/025/028/039/040/042/043; Q-T07/Q-T08/Q-T17; GS-ARC-006/007; GS-MID-001…008; GS-SMG-001…021; GS-PRS-001…009; GS-NFR-001/003/005/008; IF-01/03/05/06/07/09/11.  
**Related contracts:** Resource Coordinator Admission Transaction Audit; Bounded Retirement and Completion Capacity Proof; Memory Admission and Render Capacity Audit; Threading and Ownership; Standalone Audio Rate/Decode/Resource Admission; Standalone Device/App Lifecycle; Standalone MIDI Lifecycle; State I/O Scheduling.

## 1. Finding and purpose

The Resource Coordinator and bounded-retirement documents define the symbolic maxima needed for safe admission (A_d, U_d, N_r, L_r, S_max, P_max, J_max). They do not yet distinguish three different questions consistently:

1. **Product cardinality:** how many layers, recording targets or logical participants exist by approved product definition.
2. **Required overlap:** which operations and old/new generations must coexist for an approved workflow or safe lifecycle transition.
3. **Enforced concurrency maximum:** how many root transactions, readers, workers or completion records may be outstanding at once.

This audit makes that distinction explicit and supplies the missing Standalone overlap matrix. It does not choose numeric limits or infer a product policy from implementation convenience.

The objective is a concurrency envelope that is enforceable before allocation/publication and can be used to instantiate the existing retirement and memory inequalities once the missing evidence is available.

## 2. Scope and binding guardrails

- DEC-043 makes macOS Standalone the only active engineering target for this workstream. AU/VST3 SDK, host callback, bus and host-persistence work is deferred until the owner-approved Standalone readiness gate.
- DEC-017 defines exactly four independent R1 layers. DEC-019 defines one central sequencer and shared transport.
- DEC-020 and DEC-042 require per-layer and global Freeze; DEC-042 specifies immutable source-snapshot semantics, continued playback/transport and independent recording.
- DEC-020 requires per-layer recording and stereo master-mix recording. The five logical recording targets (four layers plus master) are product cardinality, not proof that five recording sessions must or may run simultaneously.
- DEC-028 requires a six-minute stereo 48 kHz granular source target per layer. Its payload arithmetic is not a process-memory budget or a concurrency maximum.
- Q-T08 retains a single audio render thread for initial R1 planning; optional RT workers are not part of the active envelope. This does not prove the selected device API's callback-overlap behavior.
- The application lifecycle audit explicitly leaves multiple simultaneously open documents unresolved. No multi-document concurrency is assumed.
- AC-AUD-028 remains open for the outcome when global Freeze preparation has mixed per-layer results. This audit does not choose successful-subset or all-or-nothing publication behavior.

No product decision, framework, device/MIDI API, queue primitive, allocator, worker count, numeric cap or benchmark authorization is added here.

## 3. Envelope vocabulary

A **root transaction** is the unit admitted against the global ledger. It owns one transaction ID, one lifecycle generation, a complete peak-resource envelope and one authoritative completion owner.

A **child operation** is work performed as part of an already admitted root transaction (for example, sample decode and render preparation during document restore). A child inherits the parent's reservation unless it creates a separately owned physical allocation or independently outstanding capacity claim. It must not reserve the same bytes or slots a second time.

For each credit-bearing domain d:

- A_d — maximum simultaneously outstanding admitted root transactions in domain d. Count Preparing, Prepared, PublishPending, Active and not-yet-Retired work; do not count only currently executing workers.
- U_d — maximum distinct old allocation/object generations one root transaction can displace after physical-allocation identity deduplication.
- S_d, P_d, J_d — maximum structural-command, publication-result and preparation-job records left outstanding by one root transaction. X_d separately bounds executing attempts and Cw_d worker-completion destinations.
- N_r — maximum concurrent reader instances in reader class r.
- L_r — maximum independent lease/release records held by one reader instance.
- C_min(s) — required simultaneous coexistence for a documented scenario s. It is a lower-bound workflow obligation, not a selected upper concurrency cap.

The existing global bounds remain:

R_max = |union of distinct retirement identities across domains| <= sum_d(A_d × U_d)

S_max = sum_d(A_d × S_d)  
P_max = sum_d(A_d × P_d)  
J_max = sum_d(A_d × J_d)  
L_max = sum_r(N_r × L_r)

These bounds are finite only if every contributing maximum is finite, owned and enforced before the corresponding work is admitted.

## 4. Product cardinality is not concurrency

| Approved or documented fact | What it establishes | What it does **not** establish |
|---|---|---|
| Four independent layers (DEC-017) | Four layer identities and layer-scoped resource domains | Four simultaneous replacement jobs, four readers per generation or a voice/grain maximum |
| One central sequencer/shared transport (DEC-019) | One canonical transport authority for all layers | A thread count or a worker/queue capacity |
| Four per-layer Freeze targets plus one global action (DEC-020/042) | A global Freeze has four layer participants at one logical boundary | Four independent global transactions, a fifth Freeze target, or a mixed-preparation failure policy |
| Four per-layer recording targets plus stereo master recording (DEC-020) | Five logical recording destinations | Five simultaneous recording sessions or a maximum number of page generations |
| Six-minute stereo 48 kHz source target per layer (DEC-028) | A source-payload sizing input for the required scenario | A complete RAM budget, number of copies, or maximum concurrent loads |
| Initial single render thread; optional RT workers disabled (Q-T08) | No optional render-worker pool is included in this R1 envelope | A guarantee that the platform will never overlap device callbacks |
| UI does not retain raw runtime pointers (Threading/Ownership) | UI raw-pointer reader count is zero by contract | No UI-side snapshots, commands or immutable value copies |

## 5. Domain concurrency envelope register

All A_d, U_d, S_d, P_d and J_d values below remain OPEN until a finite maximum and enforcement point are evidenced. The table identifies the owner and the evidence needed; it deliberately does not assign a guessed value.

| Domain d | Root transaction and canonical owner | Displacement / reader concern | Evidence required to close A_d / U_d |
|---|---|---|---|
| Sample / asset | Asset service or loader submits a load/replacement transaction to the coordinator | Old immutable sample generations may remain referenced by voices, grains and Sampler heads; batch or restore replacement may displace more than one distinct asset | Define request granularity (single layer/asset vs batch), bounded loader-job admission, cancellation/supersession policy and maximum distinct assets per transaction |
| Runtime graph / FX / patch | Structural-update owner prepares and publishes a complete graph generation | A per-layer patch and a multi-layer/project replacement may displace different sets of graph/FX allocations | Define transaction scope, maximum outstanding structural updates, graph-generation ownership and exact displacement inventory |
| Device / render configuration | Device coordinator admits a complete candidate render generation | Active, candidate and retiring configurations/scratch may coexist; old callback readers delay retirement | Select and document the Standalone device API/framework, callback overlap guarantee, candidate coalescing/rejection policy and bounded configuration-job count |
| MIDI topology / reconnect | MIDI-device service admits a complete producer-queue topology generation | Old producer callbacks and the audio consumer may retain the old queue set while a candidate set is prepared | Select API, prove callback serialization per producer stream, define endpoint/stream ceiling, queue-set transition policy and bounded topology jobs |
| Project open / restore | Project service admits one complete candidate document/runtime transaction | Existing runtime must remain authoritative until candidate validation/publication succeeds; restore can displace multiple distinct runtime/sample/recording/Freeze generations | Define the candidate object graph and maximum displaced generations; keep multi-document behavior owner-gated; bound restore/migration jobs and child operations |
| Freeze | Freeze coordinator admits a per-layer operation or one global four-participant transaction | Immutable source snapshots, retained rolling pages, old source generations and copy readers may coexist | Define per-layer/global request overlap and per-operation object identities; retain AC-AUD-028 for mixed preparation; bound capture/copy jobs and lease multiplicity |
| Recording generation / page rotation | Recorder owns each writer and requests capacity before capture/page transition | Physical page bytes, distinct pinned pages, per-reader lease records and writable pages are separate dimensions; page rotation is not automatically a retirement unit | Define recording-session concurrency, page/segment count, maximum retained ranges/readers and writable-page reserve from the approved buffer model |
| Grain / voice / render pool | Render-generation preparation owner admits a fixed pool generation | Voices/grains can retain old sample/window/pool generations; one global pool is shared fairly across four layers | Close Q-T07 with authorized voice/grain/resource evidence; define pool-generation replacement and per-layer admission policy; do not infer a cap from theoretical grain demand |
| State save / export / copy readers | State-I/O service admits each independent serializer/copy/export job | Each independent reader holds its own generation-bound leases and staging until quiescence/disposal | Define worker/job ceiling, maximum source ranges and lease records per job, cancellation semantics and durable completion slots |
| Retirement / completion | Non-RT collector and boundary-specific completion owners | Tickets, handoff destinations, collector ownership and terminal completions remain occupied until disposal and acknowledgement | Select bounded storage topology, prove R_max/P_max/J_max/L_max capacity and define collector scheduling/ownership without RT waits |

### 5.1 Reader-class register

| Reader class | Maximum status | Required owner/evidence |
|---|---|---|
| Active voices, grains and Sampler heads | OPEN | Q-T07 and fixed-pool/voice lifecycle evidence; per-generation reference/lease bound |
| In-flight Standalone audio callbacks | OPEN | Selected API's callback-concurrency and stop/reconfigure quiescence contract |
| MIDI producer callback streams | OPEN | Selected MIDI API guarantees plus explicit stream/endpoint admission ceiling |
| Audio MIDI consumer | One logical consumer is the current queue contract; transition/drain bound OPEN | Render ownership, maximum queue-set generations and bounded drain |
| Freeze/capture/copy readers | OPEN | Freeze coordinator job cap, page/range model and lease records per capture |
| State serializer/export/copy workers | OPEN | State-I/O worker cap, source ranges per job and staging/lease accounting |
| Loader/analysis workers retaining published assets | OPEN | Bounded worker/job pool and explicit published-handle release |
| Optional RT workers | Zero in initial R1 envelope | Q-T08; any future activation requires a separately authorized redesign |
| UI raw runtime-pointer readers | Zero by contract | Preserve immutable snapshots/value-copy boundary |

A device label is not a producer-stream bound. A layer count is not a voice/grain bound. A worker currently running is not the same as an admitted operation whose publication or retirement is still outstanding.

## 6. Required simultaneous-overlap scenarios

The following overlaps must be represented in memory and capacity admission. They are not permission to add arbitrary worker concurrency.

| Scenario | Required coexistence | Why it is required | Admission consequence |
|---|---|---|---|
| OV-01 Recording + per-layer Freeze | Recorder continues while the layer's source snapshot is captured; retained pages/source and snapshot staging coexist | DEC-042 says independent recording continues during Freeze | Reserve writable-page headroom, required reader leases, snapshot staging and publication/retirement capacity before capture; recorder never writes into a leased page |
| OV-02 Recording + project save | Recording writer continues while a committed-frame watermark is serialized | Standalone persistence contract permits later recording/mutations while save generation N is in flight | Save leases only the captured generation/ranges; N+1 remains dirty if recording advances; writer and serializer reservations are distinct |
| OV-03 Freeze snapshot + project save | A save reader can retain the exact Freeze snapshot generation while a later document mutation occurs | DEC-025/042 require coherent persistence of unsaved recordings and Freeze snapshots; save generations are immutable | Independent readers hold independent lease records; save completion does not release a Freeze reader's lease |
| OV-04 Sample replacement + old runtime readers | Candidate sample preparation coexists with old sample data still used by active voices/grains/Sampler heads | Existing sample remains active until replacement is ready; old references retire only after quiescence | Count active + candidate + retiring physical allocations and the old generation's reader claims |
| OV-05 Device reconfiguration + old callback | Candidate render configuration is prepared while the current configuration remains authoritative; old callback readers may still exist during transition | Standalone device lifecycle requires complete generation-safe configuration and off-callback retirement | Reserve candidate scratch/configuration and retain old generation until callback quiescence; no callback resize/free/wait |
| OV-06 MIDI reconnect + old producer/consumer | Old producer callbacks and audio consumer may still own old queue-set records while a new queue set is prepared | MIDI lifecycle explicitly retains old queue storage until producer quiescence and consumer drain/rejection | Count active + candidate + retiring queue sets, per-stream storage and completion paths; never share an SPSC queue between concurrent writers |
| OV-07 Project restore + current runtime | Current runtime and complete candidate restore coexist until validation and safe-point publication | Restore failure must preserve the prior valid project/runtime | Reserve candidate payload, decode/migration staging and all distinct old-generation retirement capacity before publication; this is not approval for multiple open documents |
| OV-08 Global Freeze across four layers | Four layer participants are captured at one logical boundary as one global user action | DEC-042 | Treat as one root transaction with four layer participants; reserve its complete required capacity, but leave mixed-preparation outcome to AC-AUD-028 |

C_min(s) for each scenario is the minimum coexistence obligation. The global envelope must include any scenarios that the approved workflow allows to overlap (for example, a save can overlap recording and a Freeze mutation). It must not sum mutually exclusive scenarios as if they necessarily occur together, nor omit required overlaps because they are inconvenient for a per-feature budget.

## 7. Root/child transaction and no-double-count rules

1. A project restore that invokes sample decode, graph preparation and render preparation is one root restore transaction. Child work inherits the root reservation; separately allocated payloads are added by physical allocation ID, not re-reserved under an independent sample-load budget.
2. A save that reads a Freeze snapshot uses a reader lease for that exact snapshot generation. The snapshot's physical bytes are counted once; the save's serializer staging and independent lease record are counted separately.
3. A global Freeze is one root transaction with four layer participants. Do not count it as four independent global operations or as a fifth product target. Each distinct old allocation generation it displaces still needs its own retirement identity.
4. Four layer aliases to one immutable sample share one physical byte charge and one retirement identity for that allocation generation; independent reader claims remain separate.
5. A recording page already in the ring is not charged again as a copied payload when leased. Pinned-page capacity, each reader's lease record and separately reserved writable-page capacity remain distinct.
6. A superseded/cancelled candidate remains charged until its owner has disposed all materialized candidate resources and all readers are quiescent. Cancellation invalidates publication; it does not itself release bytes or retirement credits.
7. A publication may proceed only when the complete root transaction owns its required command, reader, retirement, handoff and terminal-completion destinations. If any envelope dimension is exhausted, reject/defer before publication and preserve the prior active generation.

## 8. Peak-envelope calculation

For each required or permitted overlap scenario s, let LiveAllocations(s) be the set of distinct physical allocation IDs that coexist (active, candidate, retiring, staging and separately allocated control storage). Let ReservedBytes(s) be reservations not yet materialized but still committed to the transaction.

PeakBytes(s) = sum of Bytes(id) for id in LiveAllocations(s) + sum of ReservedBytes(s)

For each non-byte capacity dimension k (grain slots, voice slots, queue slots, pinned pages, writable pages, lease records, retirement credits, structural commands, preparation jobs and completion records):

PeakCapacity_k(s) = sum of units for distinct live reservation identities in scenario s

The required envelope is the maximum over the scenario set after combining scenarios that can overlap:

PeakBytes_required = max over s in RequiredOverlapScenarios of PeakBytes(s)

PeakCapacity_k_required = max over s in RequiredOverlapScenarios of PeakCapacity_k(s)

The scenario set must include the required overlaps in §6 and any additional combination admitted by the final concurrency policy. Shared physical allocation IDs are deduplicated; independent leases and non-byte capacity tokens are not.

This is a calculation method, not a numeric process-memory budget. The six-minute source payload arithmetic in the Standalone audio audit remains a lower-level input only.

## 9. Evidence and enforcement required before numeric closure

For every domain and reader class, the implementation-readiness packet must record:

- the root transaction key and canonical admission owner;
- finite A_d, U_d, S_d, P_d, J_d, N_r and L_r values, with the source of each value;
- the exact point at which the maximum is enforced (request admission, worker slot, callback registration, reader registration, publication or lease acquisition);
- supersession/cancellation and saturation behavior;
- the exact physical allocation IDs and non-byte capacity tokens included in each required overlap scenario;
- a terminal completion owner and release event for every asynchronous boundary;
- whether the value comes from an approved product cardinality, a selected platform/API guarantee, a concrete bounded implementation configuration, or separately authorized measurement.

A maximum inferred only from a current UI layout, device label, number of active worker threads, typical user behavior or an unmeasured benchmark patch is not evidence.

Owner gates remain separate: multiple-open-document policy is unresolved in the device/app lifecycle audit; AC-AUD-028 remains unresolved for mixed global-Freeze preparation. Q-T07 numeric voice/grain/resource closure requires authorized reference-machine evidence. This document does not request or perform that evidence collection.

## 10. Planned validation fixtures — not executed

| Fixture | Scenario | Required oracle |
|---|---|---|
| RES-ADM-26 | Per-layer Freeze while recording continues on that layer | Recording remains independent; retained source/page leases and writable capacity coexist; no leased-page overwrite or RT wait |
| RES-ADM-27 | Project save captures generation N while recording advances to N+1 | Save records the committed-frame watermark for N; N+1 remains dirty; writer/serializer reservations and completion ownership remain distinct |
| RES-ADM-28 | Save reads a Freeze snapshot while a later Freeze/document mutation occurs | Exact snapshot generation remains valid until every reader releases; independent lease records prevent premature release |
| RES-ADM-29 | Global Freeze across four layer participants | One root transaction covers four participants at one logical boundary; no fifth target or mixed-preparation policy is inferred |
| RES-ADM-30 | Sample replacement while old voices/grains/Sampler heads retain the prior sample | Active + candidate + retiring allocations are charged; old data is not reclaimed before reader quiescence |
| RES-ADM-31 | Device reconfiguration while old render callback generation is still in flight | Complete candidate configuration is admitted; old generation remains valid until quiescence; no half-publish or callback resize/free |
| RES-ADM-32 | MIDI reconnect while old producer callbacks and the audio consumer still reference the old queue set | Active/candidate/retiring queue storage is counted; stale generations are rejected; no concurrent SPSC writers or lost completion |
| RES-ADM-33 | Restore candidate fails after preparation while the current runtime remains active | Candidate staging is disposed before reservation release; old runtime remains authoritative; no multi-document policy is assumed |
| RES-ADM-34 | Root restore transaction launches sample/decode/render child work while other domains request admission | One serialized ledger prevents double spending; child allocations inherit root reservation; aggregate peak remains within the declared envelope |
| RES-ADM-35 | Candidate is superseded while old readers/retirement work remain outstanding | Stale candidate cannot publish; its bytes and credits remain charged until disposal/quiescence; next admission is rejected/deferred at the enforced cap |

These are planning fixtures only. No code, software test, benchmark, hardware run or Phase 5 execution was performed.

## 11. Disposition and next evidence step

The Standalone concurrency model now distinguishes product cardinality, required lifecycle overlap and the still-open enforced maxima. It supplies an auditable domain/reader register, a required-overlap scenario set and a root/child no-double-count rule.

The next task is not to invent caps. It is to close each row with one of: an approved product constraint, a selected platform/API guarantee, an explicit bounded implementation configuration, or separately authorized measurement. Q-T07 and callback/producer maxima remain evidence gates. Multiple-document policy and AC-AUD-028 remain owner gates.

This audit closes no SG gate and does not change the 7/66 documentary readiness snapshot or 124/124 R1 traceability links. DEC-017/019/020/025/028/039/040/042/043 remain unchanged. No DSP, Plugin Shell, AU/VST3 host research/implementation, benchmark, hardware test, Phase 5 execution or PR merge is authorized.


## 12. Permit and completion-record concurrency envelope — 2026-11-29

The per-domain concurrency register must now include, in addition to A_d/U_d/S_d/P_d/J_d/N_r/L_r, the maximum simultaneously retained permit records (PM_d), idempotency/replay records (I_d), claimed attempts (W_d), pre-reserved allocation records (G_d), materialization/extension/cancellation outcomes (Cmat_d/Cext_d/Ccancel_d), and disposal operations (D_d), plus persistent-allocation replay records (I_persist_max) after root ownership transfer. PM_d is distinct from P_d, which remains the per-domain publication-result maximum in the bounded-retirement proof; publication P_max is unchanged.

A finite I_d requires a bounded distinct-operation count or a safe compaction watermark plus generation fencing. A finite W_d/C*_d requires an enforced worker and asynchronous-boundary cap. A_live_max and D_persist_max must include allocations/completions that outlive their originating root.

All new values remain OPEN. Four layers and four Global Freeze participants are product cardinality, not concurrency maxima. AC-AUD-028 and multiple-open-document policy remain owner-gated.


## 13. Capacity evidence and enforcement matrix — 2026-11-29

The [Capacity Evidence and Enforcement Matrix](PHASE3_CAPACITY_EVIDENCE_AND_ENFORCEMENT_MATRIX.md) is the cross-domain closure crosswalk for the maxima in §§3–5. It identifies whether each bound must come from approved product scope, a selected Standalone API guarantee, an enforced bounded configuration, authorized measurement or an owner policy; it also names the pre-boundary enforcement point and fail-closed outcome.

A_d is the canonical maximum for simultaneously admitted root transactions. Product cardinalities (four layers, four Global Freeze participants and five logical recording targets) remain distinct from concurrency maxima. No numeric value is assigned, no API/configuration is selected, and AC-AUD-028 plus multiple-open-document policy remain owner-gated.


## 14. Shutdown overlap and close-scope reservation envelope — 2026-11-29

The [Close-Scope Capacity Inventory and Pre-Reservation Proof](PHASE3_CLOSE_SCOPE_CAPACITY_INVENTORY_AND_PRE_RESERVATION_PROOF.md) adds the shutdown dependency graph to the feasible-overlap set used by this audit.

- Required overlaps include accepted pre-seal jobs with callback drain; recording finalization with Save and pending Freeze; Save/Freeze/export readers on shared immutable sources; device/MIDI source closure with queue consumers; and retirement/disposal with persistent-owner transfer.
- A shutdown-triggered Save is a distinct admitted root before SD-02; it is not assumed to obtain staging, reader or worker capacity after ordinary admission is sealed.
- Existing reservations are counted once by immutable identity. Distinct producer, consumer, collector and coordinator records count separately when they coexist.
- N_close_roots remains OPEN because multiple-open-document policy is owner-gated. No one-document multiplier is assumed.
- The global envelope must cover the maximum feasible concurrent obligation set, not the sum of every node in the partial-order graph.

RES-CLOSE-01…12 are planned only. A_d/U_d, J_d/X_d/Cw_d, reader/producer/callback maxima and all close-only maxima remain OPEN.

## 15. Feasible-state set and global reservation-vector reconciliation — 2026-11-30

The [Feasible-State Capacity Enumeration and Global Reservation Vector Proof](PHASE3_FEASIBLE_STATE_CAPACITY_ENUMERATION_AND_GLOBAL_RESERVATION_VECTOR_PROOF.md) formalizes the scenario set needed by §8.

- Required workflow states include Recording + Freeze, Recording + Save, Freeze + Save, their required three-way overlap, sample replacement with old readers, device reconfiguration with an old callback, MIDI reconnect with old producer/consumer, Restore with the current runtime, four-participant Global Freeze, pre-seal Shutdown, partial Quarantine and persistent disposal after root close.
- The feasible set is not the Cartesian product of every isolated scenario. A combination is removed only by an approved policy enforced before any relevant side effect/boundary; UI convention or expected rarity is insufficient.
- Until an exclusion is explicit and enforceable, the global coordinator treats the combination as feasible for admission or rejects/defer the new operation before its boundary.
- Root/child inheritance, ResourceID byte deduplication, independent leases/streams/callbacks and the shared-record slot mapping follow the existing canonical symbols. Aggregate maxima are derived views, not extra capacity pools.
- AC-AUD-028 still requires four participant outcomes plus the root aggregate; it does not determine the mixed-result publication policy. Multiple-open-document policy remains owner-gated; no second document is assumed.
- The Pareto frontier of feasible occupancy vectors preserves cross-dimension correlation; the component-wise envelope is a safe but potentially conservative provisioning bound.

RES-GVEC-01…18 are planned only. All finite maxima and implementation enforcement remain OPEN; no SG criterion is closed.


## 13. Job, execution and completion capacity semantics — 2026-11-30

The root envelope counts `J_d` as queued/dispatched preparation-job records through safe job closure. It does not absorb `X_d` executing-attempt slots or `Cw_d` retained worker-completion destinations. Those dimensions are independently reserved whenever their lifetimes coexist. This is a terminology alignment only; all maxima and executor evidence remain OPEN.
