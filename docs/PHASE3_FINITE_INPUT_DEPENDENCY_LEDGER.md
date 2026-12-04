# Phase 3 Finite-Input Dependency Ledger

**Date:** 2026-12-02  
**Status:** Documentary dependency ledger only. All numeric maxima remain OPEN unless an approved source and an enforced configuration are cited.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 host capacities and host callback domains are excluded.  
**Authority:** DECISIONS_LOG.md; Standalone Readiness Gate; Admission Contract; bounded permit/completion, replay and worker-fence proofs.

## 1. Purpose and rule

This ledger enumerates symbolic inputs required to turn the existing conditional capacity arguments into finite, enforceable bounds. It does not choose values, derive values from convenience, authorize measurement, or claim liveness.

Authority classes: **P** approved product constraint; **A** selected platform/API guarantee; **C** explicit enforced configuration; **M** separately authorized measurement; **O** owner decision. A value is usable only when its source, scope, enforcement point and evidence are recorded. A product cardinality is not automatically a concurrency maximum.

## 2. Finite-input register

| ID | Symbol / input | Capacity or proof consumer | Required source class | Enforcing / proving point | Prerequisite and current disposition |
|---|---|---|---|---|---|
| FI-01 | RootMax | Root transaction slots; global admission | C/O | Coordinator atomic root admission | Multiple-document policy and root concurrency configuration; OPEN |
| FI-02 | A_d | Per-domain simultaneous roots | C/O | Coordinator per-domain admission | Root ownership and overlap policy; OPEN |
| FI-03 | PM_d | PermitSlots | C | Permit issuance ledger | Per-root operation envelope and permit state inventory; OPEN |
| FI-04 | I_d | IdempotencySlots / ReplayMax | C | Replay ledger before operation acceptance | Bounded operation namespace/window and compaction proof; OPEN |
| FI-05 | W_d | AttemptSlots | C | Worker dispatch admission | Executor topology and maximum in-flight attempts; OPEN |
| FI-06 | G_d | PreReservedAllocationSlots | C | Permit issuance before claim | Maximum simultaneously outstanding materialization permits; OPEN |
| FI-07 | Cmat_d | MaterializationOutcomeSlots | C | Dispatch/claim admission | Completion lifetime and consumer service bound; OPEN |
| FI-08 | Cext_d | ExtensionOutcomeSlots | C | Extension request admission | Extension concurrency and result-consumption contract; OPEN |
| FI-09 | Ccancel_d | CancellationOutcomeSlots | C | Cancellation/revoke admission | Cancellation result lifecycle and replay retention; OPEN |
| FI-10 | D_d | Per-root disposal completion slots | C | Disposal dispatch admission | Maximum disposal overlap and completion consumption; OPEN |
| FI-11 | A_live_max | AllocationRecordSlots | C/P/M | Allocation identity ledger | Candidate/active/retiring overlap and approved resource envelope; OPEN |
| FI-12 | D_persist_max | Persistent disposal completion slots | C | Persistent owner admission | Root-to-persistent-owner handoff and bounded live-owner population; OPEN |
| FI-13 | I_persist_max | Persistent replay slots | C | Persistent disposal/release ledger | Non-reusable disposal identity and safe replay retirement; OPEN |
| FI-14 | CompletionMax | Shared completion pool, if used | C | All producers reserve before dispatch | Sum of coexisting completion classes or proved slot-transfer exclusion; OPEN |
| FI-15 | S_max | Structural command slots | C | Structural command admission | Maximum queued structural displacement/command envelope; OPEN |
| FI-16 | P_max | Publication result slots | C | Publication preparation | Maximum publication outcomes that can coexist; OPEN |
| FI-17 | J_max | Preparation job slots | C | Worker dispatch | Maximum queued plus executing preparation jobs; OPEN |
| FI-18 | R_max | Distinct retirement identities | C | Pre-publication retirement reservation | Maximum distinct displaced allocations before collection; OPEN |
| FI-19 | L_max | Reader/lease records | C | Reader lease acquisition | Maximum independent readers per generation and across domains; OPEN |
| FI-20 | X_d | Side-effect-scope records | C | Before worker dispatch | Maximum independently live side-effect scopes per domain; OPEN |
| FI-21 | Cw_d | Completion-writer obligations | C/A | Before dispatch; release after writer fence | Executor/API fence evidence and max concurrent writers; OPEN |
| FI-22 | B_{d,k} | Replay operation-window bound | C | Producer operation admission | Per-producer/domain operation burst envelope; OPEN |
| FI-23 | I_control_d | Reserved control/recovery replay identities | C | Replay namespace partition | Bounded panic/abort/recovery/control operations; OPEN |
| FI-24 | K_d | Replay retention/window | C | Replay ledger admission/compaction | Producer acknowledgement, retry closure and safe compaction watermark; OPEN |
| FI-25 | Producer slots/epochs | Producer identity and queue capacity | C/A | Endpoint registration and callback ingress | Maximum simultaneous producer streams and epoch retirement proof; OPEN |
| FI-26 | Callback concurrency | Stable anchor/payload in-flight count | A/C | Callback entry gate and admission seal | Selected API concurrency guarantees or enforced serialization; OPEN |
| FI-27 | Reader concurrency by source | Source retention lease capacity | C | Lease acquisition | Inventory of independent sample/state/recording/Freeze readers; OPEN |
| FI-28 | Decoder chunk/output maximum | Materialization permit extent | A/C | Before each decode chunk/allocation | Selected decoder API guarantees, bounded output strategy and opaque workspace disposition; OPEN |
| FI-29 | Decoder-private workspace | Total process memory envelope | A/M | Decoder API boundary / measured envelope | Q-T16 and separately authorized evidence; unknown is not zero; OPEN |
| FI-30 | Record stride/alignment/allocator overhead | Physical byte ledger for all metadata pools | A/C | Pool construction and byte-accounting audit | Concrete bounded layouts/allocator selected under approval; OPEN |
| FI-31 | Queue capacities and burst limits | MIDI ingress, commands, completions | C/A | Queue creation and producer admission | Selected APIs, maximum burst and overflow semantics; OPEN |
| FI-32 | Writable recording pages / snapshot staging | Recording, Freeze and persistence byte envelope | P/C/M/O | Root reservation and page admission | Approved recording/Freeze semantics plus bounded duration/overlap and memory evidence; OPEN |
| FI-33 | Device-generation overlap | Prepared + active + retiring render/device resources | A/C | Device configuration admission | Q-T17, API lifecycle evidence and maximum transition overlap; OPEN |
| FI-34 | Shutdown manifest/quarantine capacity | Final teardown and unresolved obligations | C | Shutdown admission before ingress closure | Complete producer/worker/reader inventory and maximum outstanding identities; OPEN |
| FI-35 | Persistent-owner live allocation maximum | Allocations surviving root close | C/O | Ownership transfer before root close | Owner topology, lifetime and admission policy; OPEN |

## 3. Dependency ordering

The ledger inputs cannot be resolved independently. Required order:

1. **Owner/product policy:** multiple-open-document policy; AC-AUD-028 mixed Global Freeze result; approved recording/Freeze semantics; Q-T03 supported macOS target; Q-T16 decoder direction; Q-T17 device lifecycle policy.
2. **Platform/API evidence:** callback concurrency/stop semantics, decoder workspace and output bounds, device and MIDI callback fencing, filesystem durability and selected API lifecycle guarantees.
3. **Domain inventory:** roots, child operations, readers, producers, workers, side-effect scopes, queue classes, completion writers and persistent owners.
4. **Enforced configuration:** finite per-domain maxima and queue/pool limits, with rejection/backpressure behavior at the admission point.
5. **Authorized measurement:** only after explicit authorization, derive CPU/memory/grain limits and validate the approved reference target. This ledger does not authorize a benchmark.
6. **Capacity derivation:** apply the source proofs' inequalities using only finite inputs; account for overlapping lifetimes and physical backing bytes once by allocation identity.
7. **Verification:** execute only separately approved fixtures/tests and retain source, target, configuration and result evidence.

## 4. Non-substitution rules

- Worker count does not bound callback producers, readers, queued jobs or completion writers.
- Queue capacity does not prove producer quiescence or bound an external callback's in-flight count.
- Root transaction count does not by itself bound child operations per root.
- Stable operation IDs do not bound replay-result storage; a bounded window and safe compaction/fencing are required.
- Permit byte extent and record-slot capacity are distinct dimensions; neither substitutes for the other.
- A symbolic maximum is not finite until the admission point enforces it.
- Unknown decoder-private workspace cannot be entered as zero.
- Root close does not imply disposal of resources transferred to persistent ownership.
- A timeout, cancellation request, empty queue or generation increment is not a writer/producer/reader fence.
- Measurement-derived values require explicit authorization and must not be inferred from this planning document.

## 5. Readiness and decision reconciliation

This ledger supports SG-05, SG-07, SG-10 and SG-11 dependency planning. It does not close any criterion. Q-T07 remains open because numeric CPU/memory/grain limits and authorized evidence are absent. Q-T16 and Q-T17 remain open for decoder and device/API evidence. Multiple-document policy and AC-AUD-028 remain owner-gated. DEC-043 remains Standalone-first; AU/VST3 host engineering remains deferred.

The existing 124/124 R1 links remain documentary traceability, not executed tests. The recorded 7/66 Standalone documentary checklist remains unchanged. No numeric capacity, allocator, executor, queue primitive, synchronization primitive, timeout, benchmark or hardware test is selected or performed.

## 6. Next action

The next useful step is to take the first dependency layer only: reconcile the owner-gated policy inputs against the existing Owner Receipt Packet and Closure Dossier, and mark each receipt as missing, decision-ready or actually received from its authoritative source. Do not infer an owner response from a prepared packet.
