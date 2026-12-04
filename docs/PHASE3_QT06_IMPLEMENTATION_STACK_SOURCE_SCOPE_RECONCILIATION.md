# Phase 3 — Q-T06 Implementation-Stack Source Scope Reconciliation

**Date:** 2026-12-04  
**Status:** Source-scope evidence refinement; Q-T06 remains PARTIAL; D1→D2 remains BLOCKED.  
**Implementation pin:** PR #18 head `fb6ce0cd317aed1df29fefd83bae48582da872c4`, stacked on PRs #14–#17.  
**Authority:** DEC-017/018/043; R1 requirements GS-GRN-012/013/020 and GS-SMP-003; Q-T06 lifecycle contract and source-pinned candidate inventory.

## 1. Question answered

Does the current PR #14–#18 implementation stack contain an implemented immutable window/interpolation table family and source-level reader lifecycle that can satisfy Q-T06?

**Finding: not evidenced in this implementation stack.** The PR #14–#18 changed-file inventories and the exact PR #18 core source files inspected in this pass contain foundational value types, borrowed audio views, a borrowed process-call envelope and local frame/generation validation. They do not contain a granular window engine, sampler interpolation engine, coefficient/window table object, table publication path, table reader lease, or table retirement path.

This is a bounded statement about the inspected PR stack and files—not a repository-wide claim that no such symbol exists on any branch.

## 2. PR-stack changed-file inventory

The complete changed-file lists were retrieved for each PR:

| PR | Changed paths relevant to implementation | Q-T06 table/reader evidence |
|---|---|---|
| #14 | Build/CI, handoff/status/docs, build smoke test | None; no engine/table source |
| #15 | `include/granular/core/types.hpp`, core type tests, build/status docs | None; primitive value types only |
| #16 | `include/granular/core/audio_bus_view.hpp`, bus-view tests, build/status docs | None; non-owning channel spans |
| #17 | `include/granular/core/process_block_view.hpp`, process-view tests, build/status docs | None; borrowed process envelope |
| #18 | `include/granular/core/render_capacity.hpp`, updated process view, tests, CI and status docs | None; local frame/generation validation |

No changed path in this five-PR stack introduces a granular or sampler DSP implementation file, a window/interpolation coefficient asset, a table factory/cache, a table version owner, or a table-specific reader API.

## 3. Exact source symbols inspected at PR #18 head

| Path | Blob SHA | Positive evidence | Q-T06 limitation |
|---|---|---|---|
| `include/granular/core/types.hpp` | `4cd016f9ec11b7c0086884fd37d0a215e91ec3eb` | FrameCount, SampleOffset, Generation, LayerIndex, SampleRate representation | No table identity, version, owner or lease |
| `include/granular/core/audio_bus_view.hpp` | `0b186339afff6369d8abdfddb1f8c5e438fe18e0` | Non-owning mono/stereo spans and extent validation | Borrowed audio buffers are not immutable coefficient/window tables |
| `include/granular/core/process_block_view.hpp` | `3e3830f312251bc8a516ef68653704ab584068ca` | Process-call envelope over borrowed buses/context | No table acquisition, retention or release |
| `include/granular/core/render_capacity.hpp` | `411b3fe6240e0cddea424688c9fe700006a6998e` | Caller-declared frame maximum and exact generation predicate | No memory reservation, allocation identity or table capacity |
| `docs/IMPLEMENTATION_STATUS.md` | `7ab85c1237dac064b2802374c9df3888bd147aab` | Explicitly lists DSP engines and device integration as not implemented | Status record, not source-level implementation evidence |

The PR #18 branch is pinned by its PR metadata to head `fb6ce0cd317aed1df29fefd83bae48582da872c4`. Blob identities above identify the exact files read from that ref.

## 4. What can and cannot be concluded

### Established

- The current implementation line has reusable, framework-independent primitives for four-layer indexing, frame counts, generation identity, borrowed audio buses and process-call validation.
- RenderCapacity is a local descriptor. Its caller-supplied maximum is not tied by the API to a reservation, owned allocation extent, table object or retirement obligation.
- The process views explicitly borrow backing memory for the active process call; they do not establish long-lived reader retention.
- The inspected stack has not yet implemented the R1 Granular/Sampler engines, so the product-named window/interpolation families in the Q-T06 requirements cannot yet be mapped to runtime table objects or real reader call paths.

### Not established

- Whether PowAR/Raised Cosine windows are computed directly or table-backed in a future DSP implementation.
- Whether Linear/Cubic Hermite or Polyphase/Windowed-Sinc interpolation uses coefficient tables.
- Table families, extents, precision, version count, cache policy or sharing topology.
- Grain/voice/Sampler reader multiplicity, thread ownership, acquisition/release points or retirement fences.
- Any finite Q-T07 memory or record capacity.

Absence from this implementation stack must not be interpreted as deletion or deferral of the R1 product requirements.

## 5. Q-T06 handoff disposition

The correct current classification is:

- **Product semantics:** established by the R1 requirements.
- **Candidate table families:** identified in the Q-T06 source-pinned product inventory.
- **Runtime table representation:** not selected and not implemented in PR #14–#18.
- **Source-level readers and leases:** none evidenced in the inspected implementation stack.
- **Publication/retirement/quiescence:** not implemented in the inspected stack.
- **D1→D2:** BLOCKED; do not invent table or reader symbols to fill the matrix.

The next Q-T06 evidence step is triggered by an authorized engine/table implementation increment: inspect its exact commit for concrete table objects, allocation/materialization sites, publication, every payload dereference, reader ownership/release and non-RT reclamation. Until then, additional speculative table-family enumeration has low value.

## 6. Separate implementation governance blocker

PR #18 records an unresolved A0 versus Milestone A build-foundation decision. The recommendation to port RtGuard/warning/no-framework controls and then retire A0 is not an owner decision. This pass does not select either option, alter branches, synchronize stacks or authorize further implementation.

## 7. Product and scope consistency

- DEC-017/018 remain intact: four layers; Granular and Sampler are the R1 engines.
- GS-GRN-012/013/020 and GS-SMP-003 remain product requirements; this audit does not reduce or reinterpret them.
- DEC-043 remains Standalone-first. AU/VST3 product-format scope under DEC-004/026 is preserved; host engineering remains deferred.
- No DSP, Plugin Shell, AU/VST3 host implementation, benchmark, hardware test, Phase 5 execution, merge or readiness-gate closure is authorized or claimed.
- The Phase 3 documentary baseline remains 7/66 and 124/124 for the separate 168-row requirements baseline. This source-scope audit does not change either figure.

## 8. Conclusion

**Q-T06 remains PARTIAL.** The implementation stack currently provides process-boundary primitives, not table lifecycle machinery. The next valuable action is not another conceptual table inventory; it is to wait for/inspect an explicitly authorized engine increment when concrete table and reader symbols exist. In parallel, Q-T05/Q-T12/Q-T15 and the owner-controlled build-foundation decision remain independently actionable.
