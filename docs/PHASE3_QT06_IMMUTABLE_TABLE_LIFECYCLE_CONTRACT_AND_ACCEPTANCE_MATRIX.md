# Phase 3 — Q-T06 Immutable Table Lifecycle Contract and Acceptance Matrix

**Date:** 2026-12-04  
**Status:** D1 documentary contract refinement; NOT a D1→D2 handoff, implementation claim, test result or readiness closure.  
**Scope:** macOS Standalone R1 under DEC-043. AU/VST3 host engineering remains deferred.  
**Authority:** DEC-017/018/020/028/043; Q-T06/Q-T07; IF-02/03/04/11; D1 Candidate Domain Handoff Acceptance Ledger; D1 Candidate Domain Contract Consolidation; D1 Domain Resource Vector.

## 1. Purpose and boundary

The existing Q-T06 model says published tables are immutable, replacement creates a new version, and old versions remain alive while readers can access them. This document turns that statement into an identity-specific lifecycle and acceptance matrix.

It deliberately does not select table families, representation, table size, number of versions, reader count, allocator, publication primitive, synchronization primitive or scheduling policy. Those inputs remain evidence/owner work. A table version is not assumed to be a window table, wavetable, FFT table or any other particular family unless a controlling product/architecture source names it.

## 2. Identity model

Every candidate table record must distinguish:

- **TableFamilyID:** semantic family and owner-defined purpose.
- **TableVersionID:** non-reused identity for one immutable payload version.
- **BuildGeneration:** identity of the configuration/source snapshot from which the candidate was prepared.
- **PayloadResourceID + ResourceGeneration:** physical allocation identity used by the shared Resource Coordinator ledger.
- **PublicationGeneration:** generation at which the version becomes visible to consumers.
- **ReaderLeaseID:** unique lease tied to one TableVersionID and one reader class/owner.
- **RetirementID:** unique obligation for the displaced version and its disposal completion.

These identities are not interchangeable. A logical version may reference shared physical payload only when the sharing relationship and lifetime are explicit; shared bytes are charged once, while every independently retained reader/retirement obligation remains accounted.

## 3. Lifecycle state machine

| State | Entry predicate | Permitted next state | Forbidden inference |
|---|---|---|---|
| ABSENT | No candidate identity exists | BUILD_RESERVED | No allocation or reader exists |
| BUILD_RESERVED | Root envelope and required non-byte records admitted before materialization | BUILDING or ABORTING | Reservation is not materialized storage |
| BUILDING | Builder owns candidate writes; candidate is not visible to render readers | READY or ABORTING | Build completion does not publish |
| READY | Payload is complete, immutable, validated and tied to its build generation | PUBLICATION_RESERVED or ABORTING | READY does not imply active |
| PUBLICATION_RESERVED | Publication result and displaced-version retirement/completion capacity are reserved | ACTIVE or ABORTING | Publication cannot proceed by borrowing unreserved retirement capacity |
| ACTIVE | Publication outcome is reconciled and consumers may acquire version-specific leases | RETIRED | ACTIVE does not imply unbounded reader retention |
| RETIRED | New acquisitions for this version are denied; existing valid leases remain honored | RECLAIMABLE | Generation change or replacement alone does not free payload |
| RECLAIMABLE | All applicable readers/consumers are quiescent and retirement outcome is definitive | DISPOSAL_PENDING | Queue emptiness or builder completion is not a reader fence |
| DISPOSAL_PENDING | Non-RT disposal owns the exact payload identity and a pre-reserved completion destination | DISPOSED or QUARANTINED | Dispose request is not disposal completion |
| DISPOSED | Disposal completion reconciled for the exact ResourceID/generation | Terminal | No stale lease may reacquire the disposed version |
| ABORTING | Candidate never became active, or publication was definitively rejected | DISPOSED or QUARANTINED | A partially built candidate cannot replace the last valid active version |
| QUARANTINED | Outcome/fence is unknown or a required proof is missing | Terminal pending explicit recovery | Do not recycle identity/storage while an old writer/reader may still access it |

A version that is still ACTIVE may have multiple readers. A replacement creates a new ACTIVE version only after publication is valid; the displaced version becomes RETIRED and remains charged until its own release predicates pass.

## 4. Reader acquisition and release contract

A reader acquisition must bind to one exact TableVersionID and PublicationGeneration. It must not resolve a mutable "current table" pointer and later infer which version was read.

The architecture/test contract must establish:

1. Acquisition either succeeds against a published, non-retired version and records its lease before payload dereference, or fails without dereferencing the payload.
2. The lease remains live for the entire interval in which the reader may access the payload.
3. Lease release is identity-specific and exactly reconciled; duplicate release cannot underflow or release another reader's lease.
4. Retirement closes new acquisitions for the displaced version but does not revoke already-valid readers.
5. Reclamation requires the complete set of applicable reader classes to release, plus any separate consumer/publication fence required by the selected implementation.
6. An unknown acquisition/release outcome retains the lease/accounting record and fails closed; timeout, cancellation or generation increment is not proof of release.

Reader classes must be enumerated by actual consumers found in the controlling design/source (for example render/grain consumers only where explicitly specified). This document does not assume that every hypothetical consumer exists.

## 5. Replacement and overlap accounting

For replacement of version V_old by V_new, the symbolic peak must include, where distinct:

- V_old physical payload bytes;
- V_new candidate payload bytes;
- builder scratch/workspace and any moving-copy staging;
- V_old reader-lease records;
- V_new candidate/build/publication records;
- publication outcome and retirement/completion records;
- any non-byte builder/consumer slots required by the selected design.

Aliases do not duplicate physical bytes. Distinct old and new allocations coexist and are charged independently until V_old's release predicate is satisfied. Reader leases, completion records, builder jobs and retirement tickets are separate non-byte dimensions.

The required admission point is before the first candidate allocation or growth. The root transaction reserves the complete candidate + workspace + old/new overlap + completion/retirement envelope. Child build operations inherit that reservation. If a chunked builder needs an extension, the non-RT coordinator must admit it before the next allocation. Denial leaves V_old active and aborts the unpublished candidate.

No equation in this document supplies numeric maxima. Q-T07 requires owner-sourced finite maxima and pre-side-effect enforcement evidence.

## 6. Acceptance matrix (planned, not executed)

| ID | Scenario | Required oracle | Evidence still required |
|---|---|---|---|
| QT06-LC-01 | Build candidate while V_old is active | V_old remains the only published version until candidate is READY and publication is admitted | Builder ownership and publication boundary |
| QT06-LC-02 | Candidate build fails at each materialization stage | V_old remains usable; candidate allocations and reservations reconcile or quarantine | Failure injection and allocation identity ledger |
| QT06-LC-03 | Publication denied by any required capacity dimension | No publication side effect; V_old remains active; candidate is aborted/reconciled | Enforced pre-publication reservation |
| QT06-LC-04 | Reader acquires V_old immediately before replacement | Lease pins exact V_old; replacement cannot reclaim it | Linearizable acquire/retire boundary |
| QT06-LC-05 | Reader attempts acquisition after retirement seal | Acquisition fails before payload dereference | Retired-version admission seal |
| QT06-LC-06 | Multiple readers release in different orders | Each lease is reconciled once; reclamation waits for all applicable leases | Complete reader-class inventory and exact lease records |
| QT06-LC-07 | Duplicate/stale lease release | No counter underflow, identity aliasing or release of a newer generation | Non-reused lease identity and idempotent result |
| QT06-LC-08 | Reader stalls indefinitely | Old payload remains charged/retained; new work backpressures or follows an explicitly approved bounded policy | Finite lease capacity and stalled-reader disposition |
| QT06-LC-09 | Disposal completion is delayed or OutcomeUnknown | Payload and completion identity remain charged/quarantined | Non-RT disposer fence and completion reconciliation |
| QT06-LC-10 | Two or more replacements overlap | Distinct versions/allocations/leases are deduplicated and bounded by owner-sourced maxima | Maximum replacement overlap and admission enforcement |
| QT06-LC-11 | Stale build result arrives after a newer generation | Stale result is rejected before publication-ledger mutation | Build-generation fencing and replay/result identity |
| QT06-LC-12 | Shutdown while build, publication or readers are active | Ingress closes; all build/publication/reader/retirement obligations reconcile or quarantine | Shutdown manifest and producer/reader fences |

These IDs are local documentary scenario labels, not new product requirement IDs or executed RES fixtures. They must be mapped to the existing fixture catalog before any future test-plan consolidation; do not duplicate or renumber existing RES families.

## 7. D1 handoff fields — Q-T06 disposition

| Required field | Current disposition |
|---|---|
| Semantic owner | OPEN — table/registry owner must be named by the controlling ownership document |
| Table-family inventory | OPEN — no family list is inferred here |
| Stable identity/version grammar | Specified as required fields in §2; concrete grammar OPEN |
| Immutable/mutable boundary | Candidate contract specified: builder owns writes before READY; published payload immutable |
| Reader inventory | OPEN — must be sourced from actual consumers |
| Publication boundary | Contract specified; implementation primitive OPEN |
| Physical byte terms | Symbolic old + candidate + workspace/staging; actual per-family extents OPEN |
| Non-byte terms | Build jobs, leases, publication, retirement and completion records; finite maxima OPEN |
| Admission point | Required before first allocation/growth and before publication; implementation evidence OPEN |
| Release predicates | Identity-specific reader quiescence + definitive non-RT disposal completion; implementation evidence OPEN |
| Failure/stale/unknown outcomes | Fail-closed contract specified; concrete source/result mapping OPEN |
| Source revision and authority | Consolidation/vector/ledger are current design authorities; family-specific source pins and implementation evidence still required |

**Q-T06 remains PARTIAL — D1→D2 handoff blocked.** This document supplies a more precise candidate lifecycle contract; it does not fill the missing family/reader inventory or prove a finite bound.

## 8. Product-decision consistency and non-claims

- DEC-017/018: four independent layers and Granular/Sampler engines remain unchanged; no table family or engine-specific table is added by inference.
- DEC-020: live input, recording and Freeze scope remains unchanged.
- DEC-028: six-minute stereo 48 kHz source target remains a feasibility input, not a table/version/reader maximum.
- DEC-043: Standalone-first remains active. AU/VST3 formats remain in product scope, but host engineering is deferred.
- No public AU/VST3 parameter IDs, host lifecycle, DSP algorithm, Plugin Shell, allocator, queue, executor, lock-free primitive, numeric table size, version maximum or memory budget is selected.
- No benchmark, process-memory measurement, hardware test, Phase 5 execution, merge or branch synchronization is authorized or performed.

The documentary readiness snapshot remains 7/66 and R1 acceptance/release-gate traceability remains 124/124 for the existing 168-row Phase 3 baseline. This artifact closes no gate and does not adopt the separate PR #13 172-row proposal.
