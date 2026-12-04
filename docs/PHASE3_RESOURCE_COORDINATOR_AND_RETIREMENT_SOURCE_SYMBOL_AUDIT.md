# Phase 3 — Resource Coordinator and Retirement Source-Symbol Audit

**Date:** 2026-12-03  
**Status:** Bounded source audit of the current implementation stack; documentary only.  
**Implementation reference:** PR #18 head `fb6ce0cd317aed1df29fefd83bae48582da872c4` (stacked on PRs #14–#17).  
**Architecture authority:** DEC-017/020/025/028/040/042/043; PRE-BND-01…14; IF-01…IF-12; the Phase 3 Resource Coordinator, Memory Admission, Threading/Ownership and admission-dependency contracts.

## 1. Executive result

The inspected implementation stack exposes foundational value/view types and a local render-call validation boundary. In the exact source files inspected below, there is no Resource Coordinator, global reservation ledger, materialization-permit implementation, retirement queue/ticket implementation, reader-lease implementation, callback admission fence, or completion-writer fence.

This is a **bounded finding**, not a claim that no such symbol exists anywhere in every repository branch. It is based on:
- the declared PR #18 changed-file inventory;
- direct reads of the PR #18 head source files listed in §2;
- targeted path probes for likely coordinator/admission/retirement headers and tests, which returned NOT_FOUND;
- the implementation-status record, which describes the PR #14–#18 line as domain types, borrowed views, process-block envelope and render-capacity validation.

No absence claim is inferred from a partial inventory beyond that inspected boundary.

## 2. Exact source evidence

| Artifact | Blob SHA | Direct observation |
|---|---|---|
| `include/granular/core/types.hpp` | `4cd016f9ec11b7c0086884fd37d0a215e91ec3eb` | FrameCount, SampleOffset, Generation, LayerIndex and representation-only SampleRate |
| `include/granular/core/audio_bus_view.hpp` | `0b186339afff6369d8abdfddb1f8c5e438fe18e0` | Non-owning mono/stereo channel spans with frame-extent validation |
| `include/granular/core/render_capacity.hpp` | `411b3fe6240e0cddea424688c9fe700006a6998e` | Caller-supplied max frames + generation; zero rejected; inclusive frame predicate; exact generation equality |
| `include/granular/core/process_block_view.hpp` | `3e3830f312251bc8a516ef68653704ab584068ca` | Validates generation, frame capacity and bus extents; stores borrowed views/context |
| `tests/render_capacity_tests.cpp` | `8b0ec73d6f1e2928adf8630d2c664be8f07ed44b` | Local value/predicate boundary tests |
| `tests/process_block_view_tests.cpp` | `5376f5970d5fc22aa18bf4d23ccd4b6aff23b4c7` | Isolated invalid-envelope tests |
| `CMakeLists.txt` | `8636f34a44f830d2d295f593b469aca4e2a6a603` | Header-only INTERFACE core target and five headless test executables |
| `docs/IMPLEMENTATION_STATUS.md` | `7ab85c1237dac064b2802374c9df3888bd147aab` | Records the current implementation increments and explicitly lists device integration, DSP, persistence and AU/VST3 as not implemented |

The source observations above are pinned to PR #18's head. PR #18's body reports local Linux GCC/Clang, sanitizer, clang-tidy and mutation results; this audit does not rerun or independently certify those results. It does not convert them into macOS, device, callback or real-time-safety evidence.

## 3. Symbol-to-contract crosswalk

| Required contract / symbol family | Inspected evidence | Classification | Missing evidence boundary |
|---|---|---|---|
| Root transaction identity and generation | Plain `Generation{uint64_t}` value | Declared value only | Issuer, namespace, non-reuse while obligations remain, producer epoch and root lifecycle |
| Atomic multi-domain root reservation | No coordinator/ledger symbol in inspected files | Not present in inspected stack boundary | Atomic all-or-none reservation of bytes and non-byte records before child work |
| Child reservation capability | No permit/capability symbol in inspected files | Not present in inspected stack boundary | Root-bound, single-use identity; issue/claim/replay/outcome semantics |
| Pre-materialization allocation permit | No allocator/permit call in inspected files | Not present in inspected stack boundary | Permit acquired before each owned allocation/growth; variable decode chunk bounds |
| Reservation-to-allocation conservation | No allocation identity, extent ledger or reconciliation path | Not present in inspected stack boundary | Idempotent claim/materialize/failure/unknown/release accounting |
| Render capacity | `RenderCapacity::create`, `admits`, `is_current_for` | Implemented locally | No reservation identity, actual allocation extent, or prepared-resource binding |
| Process call envelope | `ProcessBlockView::create` | Implemented locally | Borrowed host/device views only; no ownership transfer or retention permission |
| Retirement credit/ticket | No retirement symbol or API in inspected files | Not present in inspected stack boundary | Reserve retirement/completion destination before publication |
| Reader retention lease | No reader/lease symbol in inspected files | Not present in inspected stack boundary | Generation-bound per-reader retention and release predicate |
| Callback admission anchor/seal | No callback registration or anchor symbol | Not present in inspected stack boundary | Linearizable admission closure and in-flight callback accounting |
| Audio consumer quiescence | No consumer acknowledgement/fence symbol | Not present in inspected stack boundary | Explicit consumer drain before payload retirement |
| Completion-writer fence | No completion writer/job result symbol | Not present in inspected stack boundary | Prove no late writer can touch reused result storage |
| Non-RT disposal | No disposal executor/queue or completion symbol | Not present in inspected stack boundary | Domain-authorized safe reclamation after independent fences |

## 4. Critical interpretation: RenderCapacity is not admission

The implementation supports three local facts:
1. A caller can construct a non-zero declared frame maximum associated with a generation.
2. A requested block can be rejected when its frame count exceeds that maximum or its generation differs.
3. The process-call view rejects inconsistent borrowed bus extents.

It does **not** establish that:
- the caller obtained the maximum from an admitted root transaction;
- scratch/workspace allocation was actually sized to that maximum;
- all candidate/active/retiring resources can coexist within a finite global envelope;
- a publication has pre-reserved retirement and completion capacity;
- old callbacks, audio consumers or source readers have quiesced;
- any object may safely be reclaimed.

The comment that capacity may correspond to scratch storage sized by the caller is descriptive, not an enforced binding. The current API accepts the scalar capacity and active generation independently of any resource owner or allocation identity.

Therefore the Phase 3 rule remains: **RenderCapacity is a local validation descriptor subordinate to an already admitted prepared configuration; it must not become admission authority.**

## 5. Test-evidence boundary

The inspected tests exercise local predicates and borrowed-view extent rejection. They do not exercise a global ledger, reservation saturation, permit replay, allocation reconciliation, publication rollback, retirement-credit exhaustion, stalled reader, callback admission race, completion-writer fencing or non-RT disposal.

The existing Phase 3 fixture families (RES-ADM, RES-MAT, RES-REPLAY, RES-WORK, RES-FENCE, RES-QUIESCE and RES-XACT) remain planned documentary fixtures unless a separate execution record identifies an exact test artifact, source revision, environment and result. No fixture is marked executed by this audit.

## 6. Build-foundation governance dependency

The current records identify two competing build/test foundations:
- A0 (PR #7, with a synchronization artifact in PR #10) includes the RtGuard allocation-guard harness, warning module and no-framework guard.
- Milestone A and the PR #14–#18 implementation line use the header-only `GranularSynth::Core` target and currently do not show that RtGuard harness in their inspected CMake/source inventory.

The implementation-status document says these foundations both own root build/CI files and cannot both land unchanged. It records an owner decision as required: either retire A0, or port its guard/warning/no-framework controls into the Milestone A line before retiring A0.

This audit does not choose between those options. It also does not infer that the RtGuard harness is safe to transplant without reviewing its implementation and adapting it to the selected build line.

## 7. Required next evidence sequence

1. Resolve the A0 versus Milestone A build-foundation ownership decision (owner-controlled; no default inferred).
2. On the selected line, inventory exact source files and symbols for the test-only RT allocation guard, warning policy and no-framework enforcement.
3. Define the source-level ownership boundary for the future Resource Coordinator without assigning it domain semantics.
4. Map each PRE-BND root/child boundary to an enforced pre-side-effect check, reserved destination and owner-specific release predicate.
5. Add source-backed tests only after a separate implementation task is authorized; do not treat planned RES-* fixtures as existing tests.
6. Keep all numeric capacities, worker/reader/callback maxima, allocator, queue primitive, executor and synchronization primitive open until their controlling gates are satisfied.

## 8. Product and scope consistency

- DEC-043 remains the active Standalone-first execution boundary.
- DEC-004/DEC-026 keep AU and VST3 in the approved product-format scope; AU/VST3 host engineering and host-specific research remain deferred until the Standalone readiness gate.
- The four-layer R1 topology remains fixed by DEC-017.
- DEC-025/042 persistence and Freeze product behavior is not redefined here; AC-AUD-028 remains owner-gated.
- Q-T01/Q-T03/Q-T07/Q-T12/Q-T15/Q-T16/Q-T17 and the relevant owner/legal gates remain open as documented.
- The 7/66 documentary readiness snapshot and 124/124 Phase 3 R1 acceptance/release-gate link count are unchanged. This source audit closes no readiness gate and does not claim tests passed.

No code, DSP, Plugin Shell, UI, AU/VST3 host implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution, merge, rebase or branch synchronization was performed.


## 9. PR #13 requirements-source reconciliation (same run)

A separate exact-ref read of `refs/pull/13/head` resolves part of the earlier 168-versus-172 ambiguity and also finds an internal stale summary:

| Artifact | Blob SHA | Result |
|---|---|---|
| PR #6 requirements baseline | `198afc9c508ebb0b3cd70ea2d84a4aa90b47e502` | 168 table rows; four CR-001 IDs absent |
| PR #13 requirements head | `16b20d678831690f4e7d43221250ff6699c005b6` | 172 table rows; 172 unique IDs; four CR-001 IDs present |
| PR #13 decisions log | `9da8dca45df604e93d24d418160da722d7c15a1d` | DEC-057…DEC-060 present |

A row-level parser over the requirement table found 172 unique requirement IDs. Normalizing the tier cell's annotated variants yields 128 R1, 27 L2, 9 L3 and 8 OPT. The four new IDs are each present and have R1 tier cells.

However, PR #13's requirements file still contains historical §6/Phase-2 prose that says the inventory is 168 and totals 124 R1. The same file later explicitly says DEC-058/CR-001 adds four R1 rows and brings the inventory to 172. Its closing Phase-2 note also says §6 remains based on 168. Therefore:
- PR #13's PR description's 172-row claim is supported by the actual requirement table, not merely by its description.
- The file's old v1.0 change summary and §6/§8-era prose are stale and conflict with the later CR-001 reconciliation note.
- PR #6 remains a distinct 168-row baseline; PR #13 has not been adopted into PR #6 by this audit.
- The Phase 3 124/124 traceability statement is scoped to the PR #6 baseline. It must not be relabelled 128/128 until the new four IDs are mapped through the Phase 3 acceptance, interface, API-symbol, validation and gate artifacts.

This is a documentation/source-lineage finding only. No requirement tier or decision was changed, and no merge/adoption was performed.
