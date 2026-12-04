# Phase 3 Global Vector to Pre-Boundary Admission Coverage Matrix

**Date:** 2026-12-01  
**Status:** Documentary coverage audit; no implementation or finite-capacity claim.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 host work remains deferred by the active Standalone-first execution boundary.  
**Authority:** DEC-017/019/020/025/028/039/040/042/043; Q-T01/Q-T03/Q-T07/Q-T15/Q-T16/Q-T17; the canonical Global Vector audit and Capacity Evidence & Enforcement Matrix.

## 1. Audit result and important limitation

The canonical sources describe domain admission boundaries and the complete logical occupancy families, but this audit did **not** find a single authoritative inventory containing exactly 14 named PRE-BND operations. The prior task note's “14 operations” is therefore treated as an unverified count, not as a source of identifiers. No PRE-BND IDs are invented here.

This matrix maps the source-defined admission boundaries to the global-vector dimensions they must reserve. It distinguishes (a) a documented architectural boundary, (b) a required enforcement obligation, and (c) proof that enforcement exists. The current evidence supports (a) and design-level (b), not (c). All rows remain unimplemented/unverified unless a source explicitly says otherwise.

## 2. Admission invariant

For an operation with request set R and feasible state s, admission is all-or-none across every dimension the operation can consume:

- Evaluate checked size/extent arithmetic and identity/generation before side effects.
- Reserve every required logical slot and known physical byte extent against one serialized aggregate ledger.
- Include coexistence peaks (old + candidate + staging + retirement) where lifetimes overlap.
- Do not admit a child operation outside its root envelope unless it has a separately admitted claim.
- Reject/defer before allocation, publication, callback enablement, reader acquisition, worker dispatch or irreversible persistence side effect.
- On partial reservation failure, roll back all provisional charges; do not publish a partially prepared candidate.
- Preserve the previous authoritative generation on rejection.
- A reservation-to-materialization transition transfers the same accounting identity; it is not a second charge.
- Opaque third-party workspace remains B_opaque. Unknown is not zero and is not a coordinator-owned ResourceID.
- A successful admission decision is not evidence that the platform API, decoder or durability behavior is bounded.

## 3. Boundary coverage matrix

| Boundary / operation family | Required vector dimensions (non-exhaustive; apply only when consumed) | Must reserve before | Rejection / rollback invariant | Source-defined evidence family | Current status |
|---|---|---|---|---|---|
| Root document/session admission | A_d, U_d, S_d/P_d/J_d as applicable, B_known, persistent obligations | Candidate root/runtime creation or child dispatch | Reject new root; current document/runtime remains authoritative; no orphan child work | RES-CAP-01; owner policy for multiple open documents; Q-T15 | Policy and finite maxima open |
| Sample/asset decode and materialization | J_d, PM_d/G_d, Cmat_d, A_live_max, B_known; B_opaque separately | First project-owned allocation, chunk growth or candidate replacement | Abort candidate off RT; preserve old sample; no fallback decoder without approval | RES-CAP-02; Q-T16; Q-T07 | Decoder bounds and opaque workspace open |
| Project open/restore/migration | A_d/U_d, child jobs, PM_d/G_d, Cmat_d, A_live_max, B_known, persistent allocation/disposal | Parser-driven large allocation or materialization | Validate manifest/extents first; reject candidate atomically; no partial restore publication | RES-CAP-03; Q-T15; DEC-025/042 | Container/schema/migration open |
| Recording and Freeze snapshot | session/job slots, pinned and writable pages, N_r/L_r, B_known, U_d/R_max, completion/status as applicable | Snapshot descriptor publication and range/lease acquisition | All required leases/headroom or none; rollback partial leases off RT; preserve recording/prior snapshot | RES-CAP-04/10; DEC-020/025/042; AC-AUD-028 | Page/session maxima and mixed-result owner policy open |
| Device/render generation prepare and publish | A_d/U_d, N_r/L_r, S_d/P_d/J_d, render voice/grain slots, generation retention, B_known | Candidate config activation and callback registration | Keep old generation authoritative; reject candidate if admission/retirement cannot be represented | RES-CAP-05; Q-T01/03/17 | API overlap/quiescence and capacity open |
| MIDI producer/queue-set enablement | producer streams, callback anchors/in-flight callbacks, queue-set/event slots, consumer backlog, A_d/U_d, B_known | Enabling a new producer callback or publishing a candidate queue set | Candidate stays disabled on failure; retain old set until producer quiescence and consumer disposition | Capacity Evidence Matrix MIDI row; DEC-021/039; Q-T17 | Producer concurrency/API ceiling open |
| Structural command/publication | S_d, P_d, J_d, PM_d, G_d, Cmat/Cext/Ccancel, X_d/Cw_d, R_max/RetireDoneSlots, N_r/L_r | Queue insertion, claim, materialization and safe-point publication (each distinct boundary) | No partial charge; preserve prior published generation; keep claimed/unknown outcome charged until reconciled | Bounded permit/completion and retirement proofs; RES-PRE/RES-MAT families | Symbolic contract documented; implementation proof open |
| Worker dispatch and completion | J_d, W_d, X_d, Cw_d, D_d, status/reconciliation/lifecycle slots, B_known | Dispatch and before any completion-producing attempt | Do not dispatch without execution and completion capacity; worker exit alone does not release completion destination | Conditional-cell execution descriptor and release-predicate crosswalk | Contract documented; runtime enforcement unproven |
| Persistence save/export/commit | reader/lease slots, staging B_known, writer/completion destinations, persistent allocation/disposal, status/lifecycle | Snapshot acquisition, serialization staging and commit publication | Preserve source snapshot; no partial durable success; retain destination until writer fenced and result consumed/reconciled | RES-CAP persistence row; Q-T15; DEC-025/042 | Schema/codec/durability evidence open |
| Shutdown/close/quarantine | close-scope manifest, lifecycle/quarantine identities, callback anchors/in-flight, readers/leases, retirement and persistent disposal | Close admission and before destroying any owner/anchor | Stop new admission; retain every outstanding identity until its own fence/quiescence/disposal predicate | Threading & Ownership; resource coordinator; shutdown/retirement proofs | Exact platform quiescence and full closure proof open |

## 4. Cross-cutting vector-to-boundary rules

1. **Bytes and slots are different dimensions.** Record/queue/anchor metadata bytes are charged once in B_known; their independently exhaustible slot counts remain separate.
2. **B_opaque is not a permit substitute.** The coordinator can reserve known project-owned storage but cannot claim a complete process-memory bound while decoder/private workspace is unbounded.
3. **Root and child are not automatically additive.** Child work inherits the root envelope unless it creates a separately owned allocation/capacity claim.
4. **Old/new coexistence is explicit.** Reconfiguration, sample replacement, Freeze, restore and save must reserve every simultaneously live generation and staging extent.
5. **Logical outcomes remain distinct.** Claimed attempt, executing attempt, worker completion destination, terminal outcome, reconciliation, status and disposal completion have separate lifetimes unless a source-level same-slot proof establishes otherwise.
6. **Retirement is not immediate release.** Publication does not release old bytes, reader leases or retirement completion capacity. Release requires the owning domain's complete predicate.
7. **Callbacks are not inferred quiescent from unregister/stop.** API selection and platform evidence must prove no future entry and return of in-flight calls.
8. **Failure is fail-closed at the boundary.** A dimension exhaustion must prevent the first unrepresented side effect, not merely report telemetry afterward.

## 5. Coverage gaps requiring repository evidence (not owner decisions yet)

- A canonical, enumerated PRE-BND operation inventory with stable IDs and source locations was not located. The “14” count must not be used as a denominator until that inventory is found or authored by the document owner.
- Several rows have domain-level admission requirements but no exact function/API enforcement symbol because implementation is intentionally not yet specified.
- No numeric maxima can be closed from this matrix. Q-T07, Q-T16, Q-T17 and the owner-gated policies remain prerequisites.
- No test was run and no runtime enforcement is claimed. Existing RES-* entries are design/fixture identifiers only unless separately recorded as executed evidence.

## 6. Reconciliation against approved decisions

- Four independent R1 layers and Granular/Sampler only remain unchanged (DEC-017/018).
- Central sequencer and event behavior remain unchanged (DEC-019).
- Live input, recording and Freeze remain product requirements; mixed Global Freeze preparation behavior is not inferred (DEC-020/042, AC-AUD-028).
- Embedded unsaved recording state and external library-sample references remain the persistence product boundary (DEC-025).
- AU/VST3 remain approved product formats (DEC-004/026), but this matrix is Standalone-only under DEC-043.
- No framework, macOS deployment target, capacity number, codec, queue topology or owner policy is selected.

## 7. Next engineering-documentation action

Locate and reconcile the exact PRE-BND symbols and their source definitions across the Resource Coordinator, reservation-enforced materialization, bounded permit/completion, retirement and domain admission documents. Once the canonical inventory is identified, replace the family-level rows with a one-to-one symbol-to-vector-to-oracle matrix. Do not claim “14/14” coverage until the source inventory proves the denominator.

## 9. Canonical PRE-BND inventory reconciliation — 2026-12-01

**Correction to §1, §5 and §7:** the earlier statement that no canonical 14-operation inventory was found is superseded. The authoritative inventory is §4 of [PHASE3_PRE_BOUNDARY_ENFORCEMENT_CONTRACT_AUDIT.md](PHASE3_PRE_BOUNDARY_ENFORCEMENT_CONTRACT_AUDIT.md), which defines PRE-BND-01…PRE-BND-14. The count is source-grounded. The inventory describes abstract side-effect boundaries, not implemented C++ symbols or verified runtime enforcement.

### 9.1 One-to-one boundary crosswalk

| ID | Canonical boundary / primary local enforcement owner | Minimum vector families to reserve before boundary (conditional on use) | Oracle / source evidence | Current proof state |
|---|---|---|---|---|
| PRE-BND-01 | Root/document creation — application/document lifecycle owner | A_d, U_d, child S_d/P_d/J_d, root-close/status/lifecycle and known candidate bytes | RES-CAP-01; RES-ADM-01/02; multiple-document owner policy; Q-T15 | Contract defined; root maximum and policy open |
| PRE-BND-02 | Sample decode/materialization — asset/decode owner, permit claim immediately before each allocation/chunk/growth | Root-inherited B_known, PM_d/G_d, Cmat_d, J_d/X_d/Cw_d, replay and failure/quarantine; B_opaque separate | RES-CAP-02; RES-MAT-01…27; Q-T16/Q-T07 | Permit contract documented; decoder-private workspace and maxima open |
| PRE-BND-03 | Restore/migration — project/state-I/O owner before parser expansion/materialization | A_d/U_d, old+candidate+staging B_known, PM_d/G_d, Cmat_d, jobs/results, persistent allocation/disposal | RES-CAP-03; Q-T15; DEC-025/042 | Schema/codec/migration and finite peak evidence open |
| PRE-BND-04 | Save/export/recovery reader exposure — state-I/O owner before source-range exposure | N_r/L_r, exact page/source generations, staging B_known, J_d/X_d/Cw_d, writer/result/replay and file-commit status | RES-ADM-13…18; Q-T15; DEC-025/042 | Lease contract documented; durability and maxima open |
| PRE-BND-05 | Recording writer/session activation — recorder owner before activation/next page use | Session/writer slots, pinned-page and writable-page capacities, B_known, terminal/failure/quarantine destinations | RES-CAP-04; DEC-020/025; GS-SMG-007…021 | Contract documented; page/session maxima open |
| PRE-BND-06 | Freeze lease/descriptor/publication — Freeze coordinator before descriptor exposure | One root transaction; four participant records; N_r/L_r; snapshot and writable-page B_known; S_d/P_d/R_max and completion/status | RES-CAP-10; DEC-042; AC-AUD-028 | Resource admission contract documented; mixed-result policy owner-gated |
| PRE-BND-07 | Structural replacement — structural-command producer before enqueue/publication | S_d/P_d, immutable payload B_known, PM_d/G_d where materialized, X_d/Cw_d, R_max/RetireDoneSlots, reader leases | RES-ADM-07/08/16/21; IF-03/05 | Contract documented; finite queues/credits and runtime enforcement open |
| PRE-BND-08 | Worker/executor dispatch — non-RT dispatcher before submit/enqueue | J_d/X_d/Cw_d, side-effect scope, replay identity, writer/result/reconciliation and failure/quarantine capacity | RES-WORK-01…10; bounded permit/completion proof | Executor topology/fence and all finite maxima open |
| PRE-BND-09 | Device/render callback registration or generation activation — device lifecycle owner | Anchor/in-flight/payload-use capacity, render scratch/pool B_known, N_r/L_r, generation and retirement/completion capacity | RES-CAP-05; RES-QUIESCE-08/09; Q-T01/Q-T03/Q-T17 | Selected API, callback concurrency and quiescence evidence open |
| PRE-BND-10 | MIDI producer callback/queue-set enable — MIDI endpoint owner | Producer streams, anchors/in-flight callbacks, queue/event slots and bytes, consumer drain and old/candidate generation overlap | RES-CAP-06; MIDI-MEM-01…04; RES-QUIESCE-10/11; IF-09 | API serialization, producer maximum and queue topology open |
| PRE-BND-11 | Voice/grain slot admission — render owner using prepared fixed storage | Preallocated pool B_known, voice/grain slot maxima and generation retention; no callback-side coordinator reservation | RES-CAP-07; DEC-017/018/028; Q-T07 | Product cardinality known; numeric pool/CPU/fairness evidence open |
| PRE-BND-12 | Retirement/disposal dispatch — domain/collector owner before creating retirement/disposal obligation | R_max/RetireDoneSlots, disposal job/result, persistent identity, quarantine and required bytes | RES-ADM-19…25; bounded retirement proof; release-predicate crosswalk | Conditional proof only; finite maxima and disposal fence open |
| PRE-BND-13 | Callback-context registration/payload-use admission — registration owner before external registration and payload dereference | Stable anchor, invocation/use accounting, payload B_known, quarantine, applicable readers/consumers and completion | RES-CTX-01…14; RES-DOMAIN-01…12; RES-QUIESCE-07…15 | Seal/reclamation contract documented; selected API fence and maxima open |
| PRE-BND-14 | Shutdown admission seal/close-only dispatch — application lifecycle owner | Close manifest, close-only jobs/results, anchors/in-flight, readers/leases, retirement, persistent disposal and quarantine | RES-MAN-01…12; RES-CLOSE-01…12; shutdown dependency graph | Contract documented; complete platform quiescence and finite close envelope open |

The vector families above are a minimum conditional projection, not an instruction to charge every dimension on every operation. The owner must record not-applicable with a reason when a dimension cannot be consumed. Byte backing for metadata is counted once in B_known; independently exhaustible slots remain non-byte dimensions. B_opaque is never treated as zero.

### 9.2 What is and is not a canonical symbol

- **Canonical identifiers:** PRE-BND-01…14 are stable documentary boundary IDs defined by the Pre-Boundary Enforcement Contract Audit.
- **Not yet canonical/available:** concrete C++ method names, class symbols, allocator calls, queue operations and SDK entry points. No implementation has been selected, and inventing these names would falsely imply code exists.
- **Enforcement handoff record:** each future implementation evidence row must connect PRE-BND ID → domain owner → coordinator reservation identity/revision → local claim/permit/lease/queue/attempt identity → first side effect → failure destination → release predicate → fixture revision/result.
- **Authority split:** Resource Coordinator owns the shared ledger and atomic reservation only. The primary domain owner enforces the local claim at the actual boundary and supplies semantic release evidence.

### 9.3 Corrected audit conclusion

The documentary inventory is **14/14 IDs present in the canonical source and mapped here**. This is identifier/mapping coverage only—not implementation coverage, not finite-capacity closure, not test execution and not a Phase 3 readiness-gate closure. The previous inventory-not-found conclusion in §§1/5/7 is retained as historical audit context but is superseded by this reconciliation.

## 10. Verification record — canonical inventory reconciliation

- Source inventory read from PHASE3_PRE_BOUNDARY_ENFORCEMENT_CONTRACT_AUDIT.md §4: PRE-BND-01…PRE-BND-14.
- Crosswalk rows: 14; IDs unique and contiguous; each row has a domain enforcement owner, conditional vector families, oracle/source family and explicit open proof state.
- Resource Coordinator remains sole shared-ledger authority; domain owners retain local enforcement and semantic release ownership.
- DEC-043 Standalone-first remains in force. DEC-004/026 AU/VST3 product-format approval is not changed; host work remains deferred.
- DECISIONS_LOG was not modified. No fixture, acceptance, readiness or product decision was added; no test, benchmark, hardware measurement or implementation was performed.


## 11. Implementation reality cross-reference — 2026-12-01

The source-symbol inventory is now recorded in [Pre-Boundary Implementation Symbol & Evidence Reality Audit](PHASE3_PRE_BOUNDARY_IMPLEMENTATION_SYMBOL_AND_EVIDENCE_REALITY_AUDIT.md). PRE-BND-01…14 remain canonical documentary boundaries. The separate implementation stack through PR #18 supplies only a narrow `RenderCapacity` / `ProcessBlockView` sub-contract relevant to PRE-BND-09 and PRE-BND-11; it does not implement either full boundary. The previous historical inventory-not-found statement is superseded by §9.3 above. Source presence on the separate unmerged stack is not integration into PR #6. No PRE-BND row is VERIFIED.
