# Phase 3 — Q-T06 Source-Pinned Table-Family and Reader Inventory

**Date:** 2026-12-04  
**Status:** D1 evidence refinement; Q-T06 remains PARTIAL and D1→D2 remains BLOCKED.  
**Scope:** DEC-043 macOS Standalone R1. No AU/VST3 host work, implementation, DSP, benchmark or hardware test.

## 1. Purpose and evidence rule

This inventory reconciles the current Q-T06 lifecycle contract against the pinned product/requirement sources. It distinguishes (a) product-named signal-processing concepts, (b) a possible implementation as an immutable table, and (c) actual source-code table objects. A product feature is not proof that a lookup table exists. No implementation table, coefficient layout, precision, size, version count or reader is invented.

### Pinned source set

| Authority | Path | Blob SHA | Use |
|---|---|---|---|
| Product requirements | `docs/GRANULAR_SYNTH_REQUIREMENTS.md` | `198afc9c508ebb0b3cd70ea2d84a4aa90b47e502` | R1 window/interpolation requirements and engine scope |
| Product decisions | `docs/DECISIONS_LOG.md` | `967a29083b3760f34bb5e46d15dcb659d4c2194e` | Approved engine/layer/product-format decisions |
| D1 domain consolidation | `docs/PHASE3_D1_CANDIDATE_DOMAIN_CONTRACT_CONSOLIDATION.md` | `afb420728a180913221165e19d8e108f792b86b0` | Q-T06 semantic owner and required evidence |
| D1 resource vector | `docs/PHASE3_D1_DOMAIN_RESOURCE_VECTOR_SYMBOLIC_INSTANTIATION.md` | `2b377becbfc23b5cc65f2df0bdacae498f21a0f8` | Byte/non-byte dimensions and release predicates |
| Q-T06 lifecycle contract | `docs/PHASE3_QT06_IMMUTABLE_TABLE_LIFECYCLE_CONTRACT_AND_ACCEPTANCE_MATRIX.md` | `d4902e3d0e1cb401e5de359dc28a728e2440f0d5` | Identity, reader and retirement contract |

These are per-file blob pins from the inspected Phase 3 branch. They are not asserted to be one atomic commit snapshot.

## 2. Product-named candidate families

| Candidate semantic family | Product evidence | Is an immutable runtime table established? | Potential reader classes | D1 disposition |
|---|---|---|---|---|
| Granular window-shape data: PowAR (sides/tilt/curve) and Raised Cosine (tilt/curve/AM) | GS-GRN-012; window changes must not click on already-playing grains (GS-GRN-013) | **No.** The requirement specifies window families/behavior, not a table representation. Could be computed, parameterized, or table-backed. | Active grain/window evaluation only if a table-backed implementation is later evidenced; exact readers unknown | Product family named; representation and source symbols OPEN |
| Granular interpolation support: Linear and higher-quality mode, at least cubic Hermite | GS-GRN-020 | **No.** Interpolation modes are required; coefficient/lookup tables are not. | Active granular sample readers only if an implementation uses shared immutable coefficients; exact readers unknown | Algorithm requirement named; table existence OPEN |
| Sampler high-quality polyphase/windowed-sinc interpolation | GS-SMP-003 | **No.** The requirement names an interpolation option, not a coefficient-table object or its lifecycle. | Active Sampler readers only if a table-backed implementation is evidenced; exact readers unknown | Algorithm requirement named; table existence OPEN |
| Spectral FFT/window resources | Spectral engine is L3; spectral FFT requirements are deferred from R1 | Not an R1 Q-T06 table family. Do not include in R1 capacity or handoff inventory. | Not applicable to R1 inventory | Excluded from R1; retain as later-phase reference only |

**Important:** GS-GRN-013's no-click behavior is a transition/crossfade acceptance obligation. It does not prove that the window is table-backed, nor does it establish a table-version count.

## 3. Reader inventory — evidence-bounded result

The current sources establish only a conceptual reader boundary: active grains may evaluate the selected window/interpolation behavior, and Sampler playback may use its selected interpolation behavior. They do not identify concrete C++ reader symbols, thread ownership, reader multiplicity, acquisition points, release points or fences.

Therefore the reader inventory is:

- **Confirmed source-level reader symbols:** none established by the inspected documents.
- **Candidate semantic consumers:** active granular grain evaluation; active Sampler playback, conditional on table-backed representation.
- **Unproven and not to be assumed:** UI readers, background preview readers, analysis/FFT readers, cross-layer shared readers, per-voice caches, precomputed coefficient banks.
- **Required evidence for each real reader:** source symbol and call path; owner/thread; exact TableFamilyID + TableVersionID acquisition; payload-dereference interval; lease release; retirement fence; test oracle.

The Q-T06 contract's ReaderLease model remains a proposed safety contract, not evidence that such leases currently exist in code.

## 4. Symbolic accounting consequences

For each family that later proves table-backed, account separately for:

1. Active immutable payload bytes by ResourceID + ResourceGeneration.
2. Candidate payload and build workspace before publication.
3. Old + new payload overlap during replacement.
4. Build job and publication-result records.
5. Reader leases by exact version and reader identity.
6. Retirement/disposal/completion records.
7. Any cross-layer shared payload: physical bytes once, independent reader obligations separately.

No table extent, coefficient precision, number of windows, interpolation quality count beyond the product-named modes, maximum retained versions, reader maximum or memory budget is supplied by the pinned sources. Q-T07 remains OPEN.

## 5. Required source-level acquisition before Q-T06 can pass

| Evidence item | Required artifact | Current status |
|---|---|---|
| Concrete table objects | Repository source symbols/types and allocation sites for every table-backed family | OPEN — not established by product docs |
| Family completeness | Search-backed inventory of all table/resource declarations and call sites, including negative scope for non-R1 engines | OPEN |
| Reader completeness | Call-path map from each table payload to every consumer and thread | OPEN |
| Publication | Exact initialization/replacement/publication source and safe-point boundary | OPEN |
| Reclamation | Exact lease/acquire/release or equivalent quiescence mechanism and non-RT disposal completion | OPEN |
| Finite maxima | Enforced maximum bytes, versions, readers and non-byte records with authoritative source | OPEN — Q-T07/owner evidence |
| Acceptance | Existing RES fixture IDs mapped to the 12 QT06-LC scenarios; no duplicate fixture family | OPEN |

If source inspection finds no table-backed implementation yet, record “not implemented/not present in inspected source scope” with the exact search scope and revision; do not convert that into a product-feature deletion or architecture approval.

## 6. Product-decision consistency

- DEC-017/018 remain authoritative: four independent layers; Granular and Sampler are the R1 engines. Granular Slice and Spectral remain deferred.
- GS-GRN-012/013 and GS-GRN-020 remain R1 requirements; GS-SMP-003 remains an R1 Sampler requirement.
- DEC-043 remains Standalone-first. DEC-004/026 product-format scope is preserved, while AU/VST3 host engineering remains deferred.
- No interpolation algorithm beyond the stated requirement, table representation, numeric capacity, DSP behavior or public host parameter ID is selected.
- No readiness gate is closed. Existing 7/66 documentary readiness and 124/124 R1 traceability for the 168-row baseline are unchanged.

## 7. Q-T06 disposition

**PARTIAL — D1→D2 BLOCKED.** This pass establishes the product-named candidate families and explicitly limits what the documents prove. It does not establish actual table objects or a complete reader inventory. The next evidence-producing action must be a source-tree symbol/call-site inventory at an exact implementation commit, not another conceptual lifecycle document.
