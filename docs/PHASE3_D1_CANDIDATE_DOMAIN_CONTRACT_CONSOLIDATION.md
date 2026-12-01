# Phase 3 D1 Candidate Domain Contract Consolidation

**Date:** 2026-12-01  
**Status:** Cross-domain design reconciliation only. No owner decision, public API, numeric capacity, implementation, test execution or readiness closure is approved.  
**Active scope:** macOS Standalone R1 under DEC-043. AU/VST3 host-specific engineering remains deferred; DEC-004/026 product-format scope is preserved.  
**Authority:** DEC-017/018/019/020/025/028/040/042/043; Q-T05/Q-T06/Q-T12/Q-T15; IF-02/03/05/06/07/11/12; the current Standalone sample/decode, parameter, persistence, memory-admission and Resource Coordinator documents.

## 1. Purpose

This document consolidates the four D1 candidate domains—sample asset/residency (Q-T05), immutable table/version lifecycle (Q-T06), parameter semantics (Q-T12), and project container/snapshot model (Q-T15)—at their shared boundaries.

It is a reconciliation layer, not a replacement for the domain specifications. Its purpose is to expose shared identities, simultaneous lifetimes, ownership transfers and evidence dependencies before their symbolic resource vectors are handed to Q-T07.

## 2. Approved product invariants that constrain all four domains

- Four independent layers, each selectable as Granular or Sampler; R1 engines are Granular and Sampler only (DEC-017/018).
- One central sequencer and shared transport (DEC-019).
- Per-layer live input, recording and Freeze are R1 capabilities (DEC-020); mono live input is centered for stereo processing (DEC-040).
- The six-minute stereo 48 kHz granular source target is a feasibility target, not a memory or concurrency cap (DEC-028).
- Unsaved recordings are required persisted content; ordinary library samples remain external references with relink/collect support (DEC-025).
- Freeze is an immutable source snapshot; recording continues independently (DEC-042).
- Standalone is the only active engineering target until its readiness gate is owner-approved (DEC-043). This does not remove AU/VST3 from approved product scope.

## 3. Domain contract consolidation

| Domain | Canonical semantic owner | Stable identity | Mutable/immutable boundary | Principal interfaces | Required evidence before closure |
|---|---|---|---|---|---|
| Q-T05 sample asset and residency | Asset Library / Sample Store owner | Asset identity + content digest; prepared ResourceID + ResourceGeneration | Library reference is persistent; decoded prepared sample is immutable after publication; active slot selection is mutable through a structural command | IF-05, IF-03, IF-11, IF-12 | Supported format/bit-depth matrix, source-rate metadata, bounded decode output and opaque decoder workspace disposition, pre-materialization permit, old-reader retirement |
| Q-T06 immutable table/version lifecycle | Table/registry owner for each immutable published table | Table identity + version/generation; readers hold explicit generation-scoped lease | Candidate built off render thread; published table immutable; replacement creates a new version; old version retained until all readers release | IF-02, IF-03, IF-04, IF-11 | Complete reader inventory, bounded version overlap, publication boundary, stale-generation rejection, exact reader-quiescence and retirement receipt |
| Q-T12 parameter semantics | Parameter Registry owner | Canonical semantic string ID + semantic version | Descriptor metadata immutable after registry construction; runtime values have explicit writer/ownership; structural actions remain commands | IF-02, IF-03, IF-04, IF-08, IF-09 | Owner-reviewed complete inventory, field-level source authority, ranges/defaults/units/mappings, eligibility and migration semantics; no numeric host IDs in active Standalone work |
| Q-T15 project container and snapshots | Project/State-I/O owner | Document generation + snapshot generation + chunk/resource identity | Snapshot is a stable captured view; candidate document is separate from active document; committed file is distinct from in-memory prepared state | IF-03, IF-05, IF-06, IF-07, IF-11, IF-12 | DEC-025/042 payload completeness, old+candidate+staging peak, bounded materialization, atomic-save protocol, durable commit and recovery evidence |

The Resource Coordinator is the sole shared-ledger authority. It does not become the semantic owner of samples, tables, parameters or project persistence. Each domain owner remains responsible for its own operation outcome, reader/writer fences, status and release receipt.

## 4. Shared lifecycle and identity rules

1. A root transaction owns one reservation envelope and generation. Child decode, table-build, parameter-restore and snapshot-copy work inherits that envelope; it must not charge the same physical bytes twice.
2. Every physical allocation is accounted once by exact ResourceID + ResourceGeneration. Aliases and references do not add payload bytes; independent reader leases, completion destinations, attempts and retirement records remain separate non-byte dimensions.
3. A prepared candidate is not active merely because construction completed. Publication requires the relevant pre-boundary claim, a valid generation and reserved retirement/completion capacity.
4. An immutable object remains retained while any valid reader/lease can access its generation. Generation increment, cancellation, queue emptiness or worker completion alone is not a release predicate.
5. A failed or partial candidate never replaces the last valid active sample, table, registry snapshot or project state.
6. Materialization permits convert reserved capacity into actual allocation identities; they are not a second reservation. Growth and moving replacement must account for old + new + staging/workspace coexistence before allocation.
7. A save snapshot must pin or copy a coherent document generation and all required recording/Freeze payloads. A successful serializer result is not a durable commit, and a durable file commit is not permission to release independent readers before their own fences.
8. Runtime parameter values and structural commands remain distinct. Loading an asset, changing an engine, Freeze, save, restore and device selection are not continuous parameter IDs.

## 5. Cross-domain overlap states that must feed the Q-T07 vector

| Overlap | Simultaneous obligations | Accounting rule |
|---|---|---|
| Sample replacement while old grains/voices render | Old prepared sample + new decode candidate + decode workspace + readers + retirement/completion | Count distinct old/new ResourceIDs; retain old generation until readers quiesce |
| Table/registry version replacement | Old immutable version + new candidate + readers of each version + publication/retirement records | Version count is not reader count; each has its own bounded lifetime |
| Project restore while current project renders | Current runtime + candidate document/recordings/Freeze payloads + decode/materialization workspace + old readers + new publication and recovery records | Restore is one root transaction; child allocations inherit its reservation |
| Save while recording continues | Captured committed range or retained pages + writer's writable pages + serializer staging + file temporary/commit state | Pinned pages, writable pages, leases and bytes are distinct dimensions |
| Global Freeze while save/recording is active | Immutable source snapshots + continuing recording + save readers + per-layer preparation outcomes + transaction completion | Four layer participants are product cardinality, not four concurrency maxima; AC-AUD-028 remains owner-gated |
| Parameter restore with project restore | Immutable registry identity + candidate runtime values + migration/compatibility results + structural publication | Descriptor metadata is not mutated by restore; unresolved IDs require explicit compatibility disposition |

These are required overlap scenarios, not selected concurrency maxima. No numeric bound follows from four layers, four Freeze participants, five recording targets or the six-minute source target.

## 6. Evidence ownership and unresolved gates

| Gate | What the D1 documents can establish now | What remains necessary |
|---|---|---|
| Q-T05 | Candidate asset identity, source-rate and immutable prepared-sample contract | Supported decoder/API matrix, bounded opaque workspace, finite residency/admission enforcement |
| Q-T06 | Immutable version and reader-lifetime model | Actual table families, maximum simultaneously retained versions/readers, implementation-level publication and reclamation proof |
| Q-T12 | Candidate semantic-ID and descriptor schema; inventory separation of stored values, derived values and commands | Owner review of complete semantics, unresolved ranges/defaults/units/eligibility, Sampler Position and final independent counts |
| Q-T15 | Required payload inventory and candidate single-file project direction | Exact format/codec/migration choice, filesystem durability evidence, crash/recovery validation and authorized implementation tests |
| Q-T07 | Symbolic cross-domain overlap and identity-aware byte/non-byte accounting | Finite enforced maxima, Q-P10/reference target, Q-T03/Q-T17 platform prerequisites and separate measurement authorization |
| AC-AUD-028 | Freeze snapshot and participant model | Owner choice for mixed per-layer preparation outcome |
| Multiple-open-document policy | Current application lifecycle dependency | Explicit owner policy; do not assume one or multiple open documents |

Evidence must retain source authority class, exact source revision, scope and claim-specific acceptance predicate. A specification, planned fixture, API reference or symbolic inequality is not proof of finite enforcement, durability, liveness or measured capacity.

## 7. Reconciliation findings and next closure order

- The four D1 domains are sufficiently specified to share a common identity/ownership vocabulary; they are not sufficiently evidenced to claim Q-T07 finite closure.
- Q-T05 and Q-T06 should first supply their concrete immutable-object and reader inventories. Q-T12 must finish semantic review without introducing numeric AU/VST3 host IDs. Q-T15 can continue its Standalone container and snapshot design in parallel.
- Their exact ResourceID, generation, lease, materialization, staging, completion and retirement obligations then feed the existing Global Reservation Vector and Capacity Dimension Ownership Register. Do not create a parallel ledger or a new pool.
- Q-T07 finite capacity remains downstream of platform/owner prerequisites and separate measurement authorization. No benchmark or process-memory measurement is authorized by this document.
- Q-T15 durable commit/recovery evidence remains separate from in-memory snapshot coherence and worker completion.

## 8. Explicit non-claims

This consolidation does not choose a decoder, codec, file format, framework, allocator, table representation, parameter grammar, synchronization primitive, queue, executor, numeric maximum or memory budget. It does not resolve AC-AUD-028 or multiple-open-document policy. It does not authorize production code, DSP, Plugin Shell, UI implementation, AU/VST3 host research or implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or merge.

The documentary readiness snapshot remains 7/66 and R1 acceptance/release-gate traceability remains 124/124; this document closes neither.
