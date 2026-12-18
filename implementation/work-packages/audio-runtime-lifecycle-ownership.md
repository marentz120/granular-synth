# Audio Runtime Lifecycle & Ownership — Work Package

**Status:** Partially authorized under DEC-064/065; this remains the architecture and acceptance baseline.  
**Date:** 2026-12-18  
**Target:** GRANULAR SYNTH R1, macOS Standalone, framework-independent C++ core  
**Planning branch:** `planning/audio-runtime-lifecycle-ownership`  
**Baseline evidence:** PR #28 CI passed on macOS 15 Debug and Release, including the consolidated foundation and lifecycle state-model source. PR #25 and PR #28 remain open and unmerged. PR #29 is the separate DEC-065 ownership-transfer implementation.

## 1. Purpose

Define the first runtime increment after the Milestone A/B core foundation: the lifecycle and ownership rules that let a future audio renderer consume prepared state without allocating, blocking, performing I/O, or destroying its last-owned resources on the render thread.

This package deliberately does **not** implement DSP, an audio callback, CoreAudio, a framework adapter, a grain scheduler, a sampler, a voice allocator, effects, MIDI, persistence, or a UI. It is a bounded engineering hand-off, not a claim that Phase 3 is closed.

## 2. Authority and constraints

This package follows the current repository baseline:

- DEC-043: active execution boundary is macOS Standalone; this does not remove approved future AU/VST3 product scope.
- DEC-061/062: establish the consolidated C++20 foundation, safeguards and CI baseline. DEC-064 and DEC-065 explicitly extend implementation authority for the bounded lifecycle model and first ownership-transfer increment.
- DEC-063: Phase 3 analysis-document production is frozen; authoritative architecture and closure status remain in the consolidated dossier and DSP architecture.
- PR #25: foundation only; no runtime feature is implemented there. PR #28 adds the lifecycle state model; PR #29 adds the first bounded ownership-transfer primitive.
- SG-00…SG-11 remain open. A proposed contract or planned fixture is not approval, implementation or verification.

**Authorization boundary:** DEC-064 authorizes only the value-only lifecycle state model. DEC-065 authorizes only the initial fixed-capacity, compile-time-parameterized SPSC ownership-transfer primitive for the single-render-thread topology. The remaining runtime integration is still gated. Neither decision approves Q-T01/Q-T03/Q-T07/Q-T12/Q-T15/Q-T16/Q-T17, AC-AUD-028, framework selection, device APIs, production queue capacities, numeric resource budgets, or public parameter/persistence contracts.

## 3. Scope

### Included in this work package

1. Runtime generation lifecycle: prepare, publish, active, retire, reclaim.
2. Ownership boundaries between control/message, loader, render and housekeeping execution contexts.
3. Safe handoff of fully prepared immutable runtime state to the render context.
4. Retirement protocol that prevents destruction while the render context may still reference an object.
5. Shutdown ordering and failure behavior at the lifecycle boundary.
6. Deterministic, headless test fixtures for each explicitly authorized lifecycle and ownership increment.

### Explicitly excluded

- Any production audio processing or callback.
- CoreAudio/CoreMIDI, JUCE, AppKit, SwiftUI or other platform/framework integration.
- Production queue capacities, memory limits, grain/voice counts, CPU budgets or latency promises. The SPSC primitive accepts a compile-time capacity parameter; no production value is selected.
- Final command schema, public API names, parameter IDs, state serialization format or project container schema.
- Sample decoding, SRC, Freeze capture semantics, recording, MIDI ingress, effects, sequencer or UI behavior.
- Parallel render workers; the current architecture direction is a single render thread for initial R1, subject to the Q-T08 disposition and later profiling.

## 4. Runtime roles and ownership

| Role | Owns / performs | Must not do |
|---|---|---|
| Control / message context | Accept user intent; construct a complete candidate runtime; submit a bounded structural-change request; observe lifecycle results | Mutate objects currently read by the render context |
| Loader context | Prepare external assets and derived data off the render context; return completed immutable resources | Publish partially initialized resources |
| Render context (future RT) | Consume the active generation; apply bounded commands at defined boundaries; publish small status snapshots; relinquish retired handles | Allocate/deallocate, lock/wait, perform file/network I/O, log, decode, resize containers, or destroy the last reference |
| Housekeeping context | Reclaim retired resources; perform non-RT cleanup and deferred destruction | Reclaim an object before render relinquishment is proven |

The initial R1 direction is a single render thread. Worker threads are not part of this increment.

### Ownership invariant

At every point, each prepared runtime object has one explicit ownership state and a documented owner. A pointer/reference visible to the render context remains alive and immutable for the entire interval in which it may be read. Destruction is permitted only after the render context has explicitly relinquished that generation and the reclamation context has acquired responsibility.

## 5. Generation lifecycle contract

A runtime generation is a monotonically distinguishable identity for one fully prepared render configuration. The existing core `Generation` value type is a representation primitive; this package does not change its semantics or prescribe wraparound policy.

| State | Meaning | Permitted transition |
|---|---|---|
| Building | Candidate is being constructed off the render context | Ready or Failed |
| Ready | Candidate is complete, validated and immutable | Published or Cancelled |
| Published | Candidate is queued/announced for activation at a defined render boundary | Active or Superseded |
| Active | Render context may read this generation | Retiring |
| Retiring | Render context has switched away and has relinquished its use | Reclaimable |
| Reclaimable | No render-side reference can remain | Reclaimed |
| Reclaimed | Resources destroyed off the render context | Terminal |
| Failed / Cancelled / Superseded | Candidate will never become active | Reclaimed after all non-RT owners release it |

Rules:

1. A generation is not publishable until all required resources and metadata are prepared and validated.
2. Published state is immutable. Changes create a new candidate generation rather than mutating active render data in place.
3. Activation occurs only at a defined render boundary; the exact callback/block boundary policy is an implementation detail to approve with the render contract.
4. The old active generation becomes Retiring only after the render context has stopped accessing it.
5. The render context transfers retirement responsibility through a bounded, non-blocking handoff. It does not run destructors for the retired graph.
6. If a handoff cannot be accepted, the render context must not block or destroy the object. The exact overload/fallback policy and capacity are unresolved and must be designed with Q-T07/resource admission.
7. A stale or superseded candidate must never overwrite a newer active generation. Generation comparison and publication ordering must be tested.
8. Cancellation is allowed only while the candidate is not active. Active generations leave through the retirement protocol.

## 6. Structural-change transaction

The intended transaction is:

1. **Request:** control context receives a structural change request.
2. **Prepare:** control/loader contexts build the complete candidate graph and all required immutable assets.
3. **Validate:** verify generation identity, internal references, capacity declarations and readiness. No partial graph is visible to render.
4. **Publish:** transfer ownership through a bounded command channel; the render context observes the command only at a defined boundary.
5. **Activate:** render context atomically changes which generation it reads. No allocation, lock, I/O or unbounded traversal is allowed.
6. **Retire:** old generation is marked no-longer-readable by render and handed off.
7. **Reclaim:** housekeeping destroys old resources after the relinquishment condition is satisfied.

This package does not prescribe a particular SPSC implementation, queue size, atomic memory order, epoch scheme, hazard-pointer scheme, or reference-counting strategy. Those are design choices requiring a concrete bounded proof and tests; the render context must never be made responsible for waiting for reclamation.

## 7. Shutdown and failure behavior

Shutdown must be a control-plane operation, not an abrupt destruction of objects potentially visible to render.

Required sequence to implement and verify:

1. Stop accepting new structural-change requests.
2. Request a controlled render stop using the eventual host/device contract.
3. Prove the render context has stopped accessing its active generation.
4. Transfer active and pending generations to non-RT ownership.
5. Drain or explicitly cancel pending preparation work.
6. Reclaim all resources on non-RT contexts.
7. Confirm no outstanding generation, command or deferred-destruction item remains before final core teardown.

Failure cases:

- Candidate preparation fails: active generation remains unchanged; candidate is reclaimed off-render.
- Candidate is superseded before activation: it is never made active and is reclaimed off-render.
- Device/render stops during publication: no candidate may be assumed active without an acknowledged activation state.
- Retirement handoff is full/unavailable: render remains non-blocking; resource retention/fallback must follow a separately approved bounded policy.
- Shutdown races with preparation: no late completion may publish after shutdown has closed publication.
- Generation mismatch/stale command: reject deterministically without dereferencing stale runtime state.
- Repeated prepare/publish/retire cycles: no unbounded resource accumulation; bounded admission and measurable reclamation are prerequisites.

This work package does not decide what happens to recording, Freeze payloads, unsaved documents or MIDI transport during application shutdown; those remain under SG-01/SG-06/SG-07 and their respective decisions.

## 8. Interface boundaries (conceptual, not final API)

The implementation should expose narrow, framework-free concepts equivalent to:

- **RuntimeBuilder:** creates a complete candidate away from render.
- **PreparedRuntime:** immutable, generation-tagged candidate with explicit ownership.
- **PublicationChannel:** bounded handoff of prepared candidates/commands to render.
- **RenderRuntimeSlot:** render-owned reference to the currently active generation.
- **RetirementChannel:** bounded handoff of relinquished generations to housekeeping.
- **RuntimeReclaimer:** non-RT destruction and accounting.
- **RuntimeSnapshot:** small, read-only status for diagnostics/tests; not a route for UI code to touch DSP objects.

These names are explanatory labels only. They are not approved public class names or ABI/API commitments.

## 9. Real-time invariants

Every future render-path function in this increment must satisfy:

- No heap allocation or deallocation.
- No mutex acquisition, condition-variable wait, sleep or blocking queue operation.
- No file/network access, decoding, logging, formatting or UI/platform calls.
- No container growth, resizing, lazy initialization or first-use static initialization.
- Bounded work per render block; bounded command processing with a defined maximum.
- No destruction of the last-owned runtime resource on render.
- No mutation of immutable prepared runtime data.
- No dependence on an unbounded retry loop or scheduler fairness assumption.
- Explicit behavior for stale generations, full queues and shutdown races.

The current PR #25 RtGuard only instruments selected C++ new/delete paths. It is not sufficient evidence for these invariants. A later test increment must add appropriate thread-context instrumentation and targeted tests; it must not describe the existing guard as a complete RT-safety proof.

## 10. Test and acceptance plan

These are planned fixtures, not executed tests. Exact framework, fixture harness and supported hardware matrix remain subject to SG-11 approval.

| ID | Scenario | Required observable result |
|---|---|---|
| RLO-01 | Build candidate successfully | Candidate reaches Ready only after all resources validate |
| RLO-02 | Candidate preparation fails | Active generation remains unchanged; failed candidate is reclaimed off-render |
| RLO-03 | Publish and activate candidate | Activation occurs only at the declared render boundary |
| RLO-04 | Replace active generation repeatedly | No render access to a retired generation; no stale candidate becomes active |
| RLO-05 | Supersede pending candidate | Superseded candidate never activates and is reclaimed |
| RLO-06 | Generation mismatch | Stale command is rejected deterministically and safely |
| RLO-07 | Retirement channel pressure | Render path never blocks, allocates or destroys the resource as a fallback |
| RLO-08 | Shutdown with active generation | Render relinquishes before reclamation; teardown leaves no outstanding ownership |
| RLO-09 | Shutdown while candidate builds | Late candidate cannot publish; it is reclaimed off-render |
| RLO-10 | Repeated lifecycle stress | No leaks, double frees, use-after-free or unbounded retained generations |
| RLO-11 | Render-path allocation/deallocation instrumentation | No guarded allocation/deallocation occurs in render context |
| RLO-12 | Bounded command processing | Work per block has a tested upper bound; excess work is deferred/rejected per approved policy |
| RLO-13 | Thread sanitizer / race-oriented tests | No data races in publication, activation, retirement or shutdown paths |
| RLO-14 | Deterministic replay | Same ordered commands and initial generation produce the same lifecycle transitions |
| RLO-15 | Failure injection at every transition | No partial publication, double ownership or premature reclamation |

Acceptance requires all applicable fixtures to pass in Debug and Release on the approved toolchain, plus evidence that every render-path operation is bounded. A green unit-test suite alone does not prove device behavior, real-time safety or hardware performance.

## 11. Dependencies and unresolved decisions

| Dependency | Why it matters here | Required disposition |
|---|---|---|
| PR #25 | Supplies the current core value/view/build foundation | macOS 15 Debug and Release green; seven CTest results inspected; technical review complete |
| SG-00 | Owner authorization for next implementation phase | Explicit owner receipt recorded |
| SG-01 | Application/document lifecycle | Define how document close/quit coordinates with active/pending generations |
| SG-02 | Device lifecycle | Define stop/reconfigure/reconnect coordination and device generation relationship |
| SG-03 / Q-T04 / Q-T17 | Render capacity and sample-rate contract | Approve actual device matrix and prove capacity/rate transitions |
| SG-05 / Q-T07 / AC-AUD-028 | Resource admission and mixed global-Freeze preparation | Set valid demand, pool/memory bounds, fairness/reclamation and Freeze preparation policy |
| SG-08 / Q-T12 | Parameter descriptors and structural-vs-value changes | Complete and approve parameter metadata/identity semantics before runtime parameter integration |
| SG-11 | Reproducible test evidence | Approve test harness, toolchain and reference matrix |
| Q-T01 / Q-T03 | Framework and supported platform baseline | Resolve before shell/device integration; this package remains framework-free |

## 12. Implementation sequence and current disposition

1. **Lifecycle state types and transition validation:** implemented in PR #28; Debug/Release CI passed.
2. **Deterministic lifecycle tests:** implemented in PR #28.
3. **Bounded ownership-transfer primitive:** implemented as the first DEC-065 slice in PR #29; CI and independent review are pending.
4. **Render-side activation/relinquishment:** not yet implemented; must preserve the active handle if retirement transfer cannot accept it.
5. **Non-RT reclamation and shutdown coordination:** not yet implemented; teardown must follow acknowledged render stop.
6. **Concurrency, failure-injection, stress and render-path instrumentation:** initial SPSC stress test is in PR #29; broader race/failure/RT-context evidence remains open.
7. **Production memory accounting, queue capacities and admission policy:** remain gated by Q-T07/SG-05 and measured workload evidence.

Each step should be a small commit and independently reviewable. No new dependency or framework should be introduced.

## 13. Definition of Done for this work package

- [x] Scope and exclusions documented.
- [x] Execution roles and ownership invariant defined.
- [x] Generation lifecycle and legal transitions defined.
- [x] Structural-change transaction defined.
- [x] Shutdown and failure cases enumerated.
- [x] Real-time invariants and evidence limitations stated.
- [x] Fifteen acceptance fixtures specified.
- [x] Dependencies and authorization gates mapped.
- [x] Owner approves the bounded DEC-064/065 increments; broader runtime integration remains gated.
- [x] Foundation and lifecycle source pass macOS 15 Debug/Release CI on PR #28 head.
- [ ] PR #29 ownership-transfer CI and independent review complete.
- [ ] Render activation, retirement integration, Housekeeping reclamation and shutdown coordination implemented and verified.

**Completion statement:** This package remains the architecture/acceptance baseline. The lifecycle state model is implemented and CI-verified; the initial SPSC transfer primitive is implemented with CI pending. A complete runtime, audio callback, hardware audio behavior and full real-time-safety proof are not yet implemented or verified.
