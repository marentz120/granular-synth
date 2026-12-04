# Phase 3 — Q-T07 Workload-to-Ledger Capacity Worksheet

**Date:** 2026-12-02  
**Status:** Documentary workload mapping only. No benchmark, hardware test, numeric capacity selection, implementation or gate closure is authorized or claimed.  
**Scope:** macOS Standalone R1 under DEC-043.  
**Authority:** DEC-017, DEC-025, DEC-028, DEC-040, DEC-042, DEC-043; `PHASE3_DEC028_SAMPLE_DURATION_AND_MEMORY_FEASIBILITY_RECONCILIATION.md`; `PHASE3_FINITE_INPUT_DEPENDENCY_LEDGER.md`; Resource Coordinator, bounded retirement, materialization permit and worker-fence contracts.

## 1. Purpose and interpretation

This worksheet converts the already-defined peak-overlap workload into evidence obligations. It is not a capacity result. Each row must eventually be populated from an approved target, enforced configuration, selected API guarantees and separately authorized measurements/tests.

Disposition vocabulary:
- **Specified** — product behavior/cardinality is approved by a cited decision.
- **Contract proposed** — architecture describes the required safety behavior, but enforcement is not established.
- **Evidence missing** — source/API/implementation/test evidence is absent.
- **Owner-gated** — policy cannot be inferred from current decisions.
- **Not authorized** — measurement or execution is outside this PR's authorization.

No blank or unknown field may be treated as zero.

## 2. Workload-to-ledger matrix

| ID | Peak-overlap workload | Physical allocation identities to account | Reservation / permit categories | Independent fences / retained obligations | Capacity ledger inputs | Required observable evidence | Current disposition |
|---|---|---|---|---|---|---|---|
| WL-01 | Four independent six-minute stereo 48 kHz granular layers active | Four source payload identities; per-layer metadata, guards, analysis and runtime workspaces; aliases counted once, copies separately | Root source-load reservation; per-chunk decode permits; conversion/workspace reservation; publication and retirement credits | Per-layer source readers; render consumer; decode worker and completion writer | A_live_max, G_d, W_d, L_max, R_max, Cmat_d, Cw_d, decoder output/workspace, byte-stride overhead | Allocation-identity ledger reconciles payload and all non-payload bytes; admission rejects before allocation when envelope unavailable; six-minute product target remains intact | Product payload target Specified by DEC-028; aggregate feasibility Evidence missing; measurements Not authorized |
| WL-02 | Replace a sample while readers retain the old source | Old + candidate source identities coexist until old readers drain; candidate decode/SRC staging | Replacement root reservation includes candidate, workspace, publication result and retirement credit before first side effect | Old-generation source-reader quiescence; decode worker termination; completion-writer fence; render-consumer boundary | RootMax, A_d, G_d, W_d, L_max, R_max, P_max, Cmat_d, Cw_d | Old allocation remains charged until all relevant readers are quiescent; candidate failure leaves active source valid; no post-allocation unreserved growth | Contract proposed; concrete maxima and implementation Evidence missing |
| WL-03 | Per-layer and global Freeze while voices/grains continue and recording is independent | Immutable snapshot backing identities; shared aliases distinguished from materialized copies; rolling/live source; recording buffers; crossfade state | Freeze root reservation across four participants; snapshot materialization permits; completion and retirement capacity | Existing grain/voice readers; source snapshot readers; recording writer; publication consumer; worker completion writer | A_d, G_d, L_max, R_max, Cmat_d, Cw_d, writable pages, snapshot staging, persistent owner capacity | DEC-042 behavior preserved; all four layers reach one logical boundary; failure is safe/visible; no snapshot is reclaimed while a reader retains it | Freeze behavior Specified by DEC-042; mixed-result policy AC-AUD-028 Owner-gated; capacity Evidence missing |
| WL-04 | Recording plus save/autosave/recovery | Live recording pages, committed recording data, embedded state payload, serialization staging and recovery copy if present | Recording root reservation; save child operation; serialization chunk permits; completion records | Recording producer/writer; serializer reader; file completion and durable-commit boundary; any recovery reader | A_d, PM_d, G_d, L_max, W_d, Cw_d, Cext_d, writable pages, serialization staging, D_persist_max | DEC-025 unsaved-recording embedding preserved; save does not release recording ownership prematurely; failed save retains recoverable data | Persistence behavior Specified by DEC-025; codec/container/durability Q-T15 OPEN; capacity Evidence missing |
| WL-05 | Restore while current runtime remains active | Current runtime allocations + candidate restored state + migration/decoder workspace + publication/retirement overlap | Restore root reservation covers full candidate peak before decode/materialization; bounded child permits; publication/retirement credits | Current render/source readers; restore worker and completion writer; candidate validation; old-runtime reader quiescence | RootMax, A_d, W_d, G_d, L_max, R_max, Cmat_d, Cw_d, decoder workspace, state staging | Candidate failure leaves current runtime intact; old runtime remains charged until reader quiescence; no partial unreserved restore | Contract proposed; multiple-open-document policy Owner-gated; migration and decoder evidence missing |
| WL-06 | Decode cancellation or uncertain completion | Any allocation whose outcome is unknown; decoder-private workspace; partially materialized chunks; terminal/replay records | Permit and terminal-result capacity reserved before claim; cancellation/reconciliation record; root envelope retained while outcome unknown | Worker execution termination; side-effect-scope closure; final completion-writer fence; coordinator result consumption | W_d, X_d, G_d, Cmat_d, Ccancel_d, Cw_d, I_d, K_d, decoder workspace | Cancellation/timeout does not release charge; OutcomeUnknown remains quarantined; definitive result reconciles allocation identity exactly once | Contract proposed; selected decoder semantics and executor fence Evidence missing |
| WL-07 | Shutdown with outstanding readers/workers/producers | Active, candidate, retiring and persistent-owned allocations; callback anchors/payloads; outstanding completion and quarantine records | Shutdown manifest capacity; pre-reserved disposal/completion slots; persistent-owner transfer before root close | Separate producer ingress closure, callback quiescence, worker termination/writer fence, audio-consumer drain, source-reader quiescence | W_d, Cw_d, L_max, R_max, D_d, D_persist_max, I_persist_max, Ccancel_d, shutdown manifest capacity | No resource freed on timeout/queue-empty/generation change alone; unresolved obligations remain charged/quarantined; teardown is auditable | Contract proposed; API guarantees and finite maxima Evidence missing |

## 3. Accounting rules applied to every workload

1. **Physical identity, not logical reference count, determines bytes.** A shared immutable backing allocation is charged once; a copy receives a distinct identity and is charged independently.
2. **Peak coexistence is additive across overlapping lifetimes.** Old + candidate + workspace + staging + retirement overlap remains charged until each lifetime's release predicate is proven.
3. **Byte capacity and record capacity are separate.** Permit slots, allocation records, reader leases, replay entries, completion writers, retirement tickets and physical bytes cannot substitute for one another without an explicit safe slot-transfer proof.
4. **Reserve before first side effect.** Root reservation covers the complete operation envelope; every owned allocation/growth consumes a single-use permit before materialization.
5. **Unknown outcome retains capacity.** Cancellation, timeout, queue emptiness, callback unregister or generation change alone is not a reclamation fence.
6. **Independent quiescence dimensions stay independent.** Worker termination, completion-writer fencing, callback-producer quiescence, audio-consumer drain and source-reader quiescence require separate evidence where applicable.
7. **Unknown decoder-private workspace is not zero.** Q-T16 evidence or a separately approved measured envelope is required.
8. **No implied concurrency values.** Four layers, four Freeze participants and five recording targets do not establish worker, reader, callback or simultaneous-operation maxima.

## 4. Evidence package template

For each workload, the eventual evidence record must contain:

| Field | Required content |
|---|---|
| Target identity | Owner-approved Mac model/configuration and supported macOS target (Q-T03/Q-P10) |
| Configuration | Enforced maxima, sample representation, buffer/device configuration and relevant feature switches |
| Allocation inventory | Stable allocation identity, owner, byte extent, alignment/stride, lifetime and alias/copy relationship |
| Admission record | Root transaction, child operation, reservation envelope and permit claim before first side effect |
| Concurrency inventory | Independently bounded roots, workers, callbacks/producers, readers, writers, queues and completion records |
| Reclamation proof | Applicable producer/worker/callback/consumer/reader fences and disposal completion |
| Outcome | Observable accept/reject/defer behavior; active data preservation on rejection/failure |
| Provenance | Source revision, test/measurement authorization, tool/configuration, raw result and reviewer |
| Limitation | Unmeasured domains, opaque workspace, untested overlap and unresolved owner policy |

Until the owner authorizes measurement, the target, numeric budget and empirical result fields remain **OPEN / NOT AUTHORIZED**.

## 5. Decision and scope reconciliation

- DEC-028's six-minute stereo 48 kHz per-layer requirement remains the acceptance target; no downgrade is inferred.
- DEC-017's four-layer product cardinality remains distinct from simultaneous worker/reader/callback maxima.
- DEC-025's unsaved-recording persistence boundary remains in scope; Q-T15 container/codec/durability evidence remains open.
- DEC-042 Source Snapshot Freeze behavior remains unchanged. AC-AUD-028 mixed-result policy remains owner-gated.
- DEC-043 keeps execution Standalone-first. AU/VST3 host implementation and host research remain deferred; this worksheet does not create host work.
- Q-T03, Q-T07, Q-T16 and Q-T17 remain open. Q-P10 does not authorize a benchmark.
- The PR's no-benchmark, no-hardware-test, no-code, no-DSP, no-Plugin-Shell, no-Phase-5 and no-merge guardrails remain controlling.

## 6. Closure criteria for this worksheet

This worksheet is complete as a documentary mapping only. SG-05/Q-T07 must not be marked implemented or verified until:
- every applicable symbolic input has an authoritative source and enforced maximum;
- every workload has a complete physical-byte and non-byte capacity ledger;
- all release predicates have implementation/API evidence;
- owner-approved reference conditions exist;
- measurement/test execution is explicitly authorized and its evidence is retained;
- all seven workloads demonstrate safe rejection/backpressure and preservation behavior under the approved acceptance procedure.

## 7. Next task

Reconcile the workload rows with the concrete reservation and lifecycle interfaces already specified in the Resource Coordinator and Interface Contracts. Identify missing contract fields or release-predicate references by exact section; do not invent API signatures, numeric maxima, synchronization primitives or test outcomes.
