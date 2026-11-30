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

## 8. Verification record

- Documentation-only review against the current Phase 3 branch sources.
- Decision log was read and remains authoritative; no decision entry was changed.
- No DSP, Plugin Shell, AU/VST3 host implementation, benchmark, hardware measurement or Phase 5 execution.
