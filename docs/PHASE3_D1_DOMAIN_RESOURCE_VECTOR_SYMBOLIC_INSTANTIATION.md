# Phase 3 D1 Domain Resource Vector — Symbolic Instantiation

**Date:** 2026-12-01  
**Status:** Documentation-only symbolic crosswalk. No numeric maxima, owner policy, allocator, API, implementation, measurement or readiness closure is approved.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 host-specific work remains deferred.  
**Authority:** DEC-017/018/019/020/025/028/040/042/043; Q-T05/Q-T06/Q-T07/Q-T12/Q-T15; existing Resource Coordinator, Materialization Permit, Concurrency Envelope and Memory Admission audits.

## 1. Purpose and accounting rule

This document instantiates the existing Global Reservation Vector vocabulary for the four D1 domains. It does not create a second ledger or select values. Every row is an obligation to be supplied by the domain owner and admitted against the single Resource Coordinator ledger.

The vector has independent dimensions: physical bytes; non-byte slots/capacities; ownership records; and liveness evidence. A logical reference or alias does not add physical bytes. A copied payload does. A lease consumes a bounded record/retention dimension but does not duplicate the underlying payload bytes.

## 2. Domain vector crosswalk

| Domain | Physical-byte terms | Non-byte terms | Identity / generation key | Release predicates | Current blocker |
|---|---|---|---|---|---|
| Q-T05 Sample / Residency | decoded immutable payload; decode output staging; opaque decoder workspace; conversion copy if materialized; old+candidate overlap | decode jobs; materialization permits; asset/slot claims; voice/grain/Sampler reader leases; completion and retirement records | asset/content identity plus prepared ResourceID + generation | decode worker and producer callbacks closed; every reader lease released; aborted candidate disposal complete; old generation quiescent | supported format/bit-depth matrix, bounded decoder workspace, request granularity and finite residency/reader maxima |
| Q-T06 Immutable Tables | active and candidate table payloads; owned alignment/metadata; old+new version overlap | table-build jobs; publication records; per-reader leases; retirement/disposal records | table family + immutable version/generation | publication outcome reconciled; all old-generation readers quiescent; disposal complete | table-family inventory, maximum retained versions/readers and publication/reclamation proof |
| Q-T12 Parameter Registry | immutable descriptor storage; candidate registry/version storage; runtime-value snapshots or migration staging when separately materialized | descriptor count; runtime instance count; command queue slots; restore/migration jobs; publication and reader records | canonical semantic string ID + registry semantic version + document generation | registry readers quiescent; candidate restore outcome reconciled; old snapshot retired only after all readers release | owner-reviewed inventory, final independent counts, unresolved metadata/eligibility and migration semantics |
| Q-T15 Project / Snapshot | captured snapshot pages; embedded recording/Freeze payloads; serializer staging; temporary commit file; restore candidate; decode/materialization workspace; old+candidate overlap | root save/restore transactions; pinned-page leases; writable-page credits; chunk records; permits; completion, commit and recovery records | document generation + snapshot generation + chunk/resource identity | snapshot readers released; serializer workers closed; commit/recovery outcome known; restore readers quiescent; temporary/candidate disposal complete | exact container/codec/migration decision, bounded overlap maxima, durable commit and crash-recovery evidence |

## 3. Root-envelope conservation

Reserve the complete peak envelope before the first materialization side effect. Child operations inherit the root reservation; they may consume its unused allowance but must not reserve the same physical identity again.

For each distinct physical allocation identity, bytes are charged once across aliases and references. Distinct old and candidate allocations coexist and are both charged until the old allocation release predicates pass. Moving growth must reserve old + new + staging/workspace peak before allocating the replacement.

An estimate is a ceiling, not permission to exceed it. Any extension must be admitted by the non-RT coordinator before the next allocation. Denial aborts the unpublished candidate; it must not partially publish or silently borrow global headroom.

## 4. Cross-domain overlap obligations

| Scenario | Simultaneous vector obligations | Accounting constraint |
|---|---|---|
| Sample replacement during playback | old sample + decode candidate + workspace + reader leases + completion/retirement | deduplicate shared sample bytes; keep old generation charged until every reader releases |
| Table replacement during active grains | old and candidate table versions + readers for each + build/publication/retirement records | version count, reader count and bytes are separate dimensions |
| Project restore while current document renders | active document + restore candidate + embedded payloads + decode workspace + old readers + recovery/commit records | one root envelope; child materialization inherits it |
| Save while recording continues | captured/pinned pages + writable pages + serializer staging + temporary commit representation | pinned bytes, writable capacity and leases are not interchangeable |
| Parameter restore with project restore | active registry + candidate registry/runtime values + migration staging + publication records | descriptor metadata stays immutable; structural restore is not a continuous parameter update |
| Global Freeze overlapping save/recording | per-layer immutable snapshots + continuing recording + save readers + participant/completion records | four layers are product cardinality, not a concurrency cap; mixed-result behavior remains AC-AUD-028 owner-gated |

## 5. Symbolic closure equations and missing inputs

For each domain d, finite closure requires finite, owned and pre-enforced values for root concurrency A_d, displaced distinct generations U_d, structural records S_d, publication records P_d, preparation jobs J_d, execution attempts X_d and completion destinations Cw_d. Reader classes require finite N_r and lease multiplicity L_r.

The existing global model remains authoritative:
- R_max <= sum_d(A_d × U_d) for distinct retirement identities after deduplication.
- S_max = sum_d(A_d × S_d).
- P_max = sum_d(A_d × P_d).
- J_max = sum_d(A_d × J_d).
- L_max = sum_r(N_r × L_r).

These equations are conditional, not proof of finite capacity. They become finite only after every factor has an owner, a finite maximum and an enforcement point before admission. Physical byte maxima must additionally include each distinct allocation's peak coexistence, including opaque workspace and staging where applicable.

No value is inferred from four layers, five logical recording targets or the six-minute sample target. Those are product cardinalities/workflow inputs, not concurrency maxima or a process-memory budget.

## 6. Evidence required before Q-T07 can close

For every vector term, the evidence packet must identify: semantic owner; exact resource identity and generation; finite maximum and its source; pre-allocation/pre-publication enforcement point; fail-closed behavior; completion and release oracle; source revision and immutable artifact hash; and target/configuration scope.

A symbolic formula, planned fixture, API guarantee, or successful worker return does not establish enforcement, liveness, callback quiescence, durable commit or measured capacity. Measurement remains separately authorized and is not performed by this document.

## 7. Open decisions preserved

- Q-T03 platform/deployment target and Q-P10 reference machine remain open.
- Q-T05 decoder format/bit-depth compatibility and workspace bound remain open.
- Q-T06 table-family/version/reader maxima remain open.
- Q-T07 finite resource maxima and measurement evidence remain open.
- Q-T12 parameter grammar, metadata, eligibility and final counts remain owner-gated.
- Q-T15 container/codec/migration and durability contract remain open.
- Q-T17 device/callback lifecycle evidence remains open.
- AC-AUD-028 mixed global-Freeze preparation outcome remains owner-gated.
- Multiple-open-document policy remains unresolved.

## 8. Explicit non-claims

This crosswalk does not choose numeric capacities, a decoder, codec, file format, framework, allocator, queue, synchronization primitive, executor, thread count or owner policy. It does not authorize DSP, Plugin Shell, AU/VST3 host work, benchmark, process-memory measurement, Phase 5 execution, release or merge.

The documented readiness snapshot remains 7/66 and R1 acceptance/release-gate traceability remains 124/124. Neither metric is advanced by this document.