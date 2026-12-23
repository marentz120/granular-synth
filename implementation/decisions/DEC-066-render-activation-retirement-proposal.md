# DEC-066 Proposal — Render Activation, Retirement and Shutdown Coordination

**Status:** Proposed for owner approval; design only, not implementation authority  
**Date:** 2026-12-18  
**Depends on:** DEC-064, DEC-065; PR #28 lifecycle model and PR #29 SPSC primitive  
**Target:** Framework-independent C++20 runtime core; one Render consumer

## 1. Decision requested

Approve a bounded coordinator that connects the DEC-065 publication and retirement SPSC channels, owns one active generation and at most one pending candidate on Render, and defines a quiescent shutdown handoff. This proposal does not add DSP, an audio callback, device APIs, framework integration, or production resource limits.

## 2. Recommended topology

- **Control → Render publication:** the sole non-Render producer publishes fully prepared immutable generation handles. Loader completes preparation off Render and hands the result to Control; Control alone publishes.
- **Render → Housekeeping retirement:** Render is the sole producer. Housekeeping is the sole consumer and performs destruction/reclamation.
- Render coordinator holds exactly one active handle and at most one pending candidate handle in fixed storage.
- Housekeeping is the only normal-context that destroys retired generation resources.

No producer/consumer role changes while either channel is active.

## 3. Render-boundary algorithm

At each defined structural-change boundary, perform a fixed, bounded number of operations:

1. If no pending candidate exists, attempt at most one non-blocking pop from Publication into the fixed pending slot.
2. If no pending candidate exists, retain the current active generation and return.
3. If no active generation exists, move pending into active and return.
4. Otherwise, attempt to enqueue the current active handle to Retirement.
5. If Retirement is full, retain both active and pending unchanged; do not activate, block, allocate, destroy, retry in a loop, or consume additional publication items.
6. Only after Retirement accepts the old active handle, move pending into the now-empty active slot.

This preserves the old active generation whenever retirement capacity is unavailable. A full Publication channel leaves candidate ownership with Control; Control may retry off Render. No Render-side retry loop is permitted.

## 4. Ownership invariants

- A generation is immutable after publication.
- Render reads only its active generation.
- A candidate remains owned by Control until Publication accepts it; then by the Publication channel; then by Render's pending slot; then by Render's active slot.
- The former active generation is transferred to Retirement before the new generation becomes active.
- A successful Retirement push transfers ownership; a failed push leaves the active handle untouched.
- No last-owner destruction, resource cleanup, allocation, lock, wait, I/O, logging, or unbounded work occurs on Render.
- Handle move operations and moved-from destructors used on Render must be proven non-allocating and non-blocking.

## 5. Shutdown protocol

1. Control closes publication admission and stops creating new candidates.
2. Control joins/stops Loader and the publication producer outside Render.
3. Control requests Render stop through a lock-free request flag.
4. Render acknowledges stop at a defined boundary, ceases all generation reads, and publishes a lock-free stopped acknowledgment.
5. Control waits outside Render for the acknowledgment; only after acknowledgment may teardown take ownership of Render's active and pending slots.
6. With Render stopped and Publication producer stopped, teardown may become the sole Publication consumer, drain remaining published candidates, and transfer/reclaim all remaining handles off Render. This is a quiescent role handoff, not a live SPSC role change.
7. Housekeeping drains Retirement and confirms all generation handles are reclaimed before queue/coordinator destruction.

The exact stop-flag API, acknowledgement memory ordering, and owner-transfer representation must be implemented and tested before any real callback integration. Atomics used on the RT path must have compile-time lock-free guarantees on the supported target.

## 6. Failure and backpressure behavior

| Condition | Required behavior |
|---|---|
| Candidate preparation fails | Candidate remains off Render; mark failure and reclaim off Render |
| Publication full | Control retains ownership and retries or supersedes off Render under a separately defined policy |
| Retirement full | Render retains active and pending; defer activation; no destruction or blocking |
| Render stop requested during pending activation | Finish only a safe bounded boundary operation, acknowledge stop, then teardown off Render |
| Stale/duplicate generation | Reject in Control using explicit generation identity rules; do not infer ordering from Generation equality |
| Shutdown while candidate queued | Stop producer, stop Render, then drain Publication after quiescence |
| Shutdown while retirement queue non-empty | Housekeeping drains and reclaims before queue destruction |

Generation currently exposes identity equality, not an ordering relation. This proposal therefore does not infer "newer" by comparing Generation values. FIFO order is the only ordering guaranteed by the channel; supersession policy remains in Control.

## 7. Boundedness and unresolved decisions

This increment may use compile-time test capacities to exercise full/empty behavior, but it does not choose production values. The following remain separate gates:
- Production Publication and Retirement capacities.
- Candidate admission, supersession, and overflow policy.
- Resource/memory budgets and Q-T07 / SG-05.
- Maximum generation size and load-time reservation.
- Audio callback, sample-rate/buffer contract, DSP and framework/device integration.
- Full real-time-safety proof beyond selected global new/delete instrumentation.

## 8. Acceptance tests required

- ACT-01: first activation with no current active generation.
- ACT-02: active A transitions to B only after A is accepted by Retirement.
- ACT-03: full Retirement preserves active A and pending B unchanged.
- ACT-04: after Housekeeping frees one slot, deferred B activates and A is retired exactly once.
- ACT-05: full Publication preserves candidate ownership in Control.
- ACT-06: no more than one publication pop and one retirement attempt per render boundary.
- ACT-07: candidate preparation failure never reaches Render.
- ACT-08: queued candidates are drained after producer stop and Render quiescence.
- ACT-09: active and pending handles are reclaimed only after Render stop acknowledgment.
- ACT-10: queue/coordinator destruction with no outstanding handles.
- ACT-11: repeated publish/activate/retire/reclaim cycles preserve FIFO and exactly-once ownership.
- ACT-12: failure injection at each handoff leaves exactly one owner.
- ACT-13: ThreadSanitizer stress for producer/consumer and shutdown handoff.
- ACT-14: instrumented Render-boundary tests detect no selected allocation/deallocation calls; explicitly not a complete RT proof.
- ACT-15: compile-time lock-free assertions for all RT-path atomics on macOS target.

## 9. Explicit exclusions

No DSP, audio callback, CoreAudio/CoreMIDI, JUCE or other framework, UI, parameter schema, sampler/granular engine, voice/grain scheduler, FX, MIDI, persistence, numeric resource budgets, or production RT-safety claim.

## 10. Owner approval

**Requested:** Approve DEC-066 exactly within this bounded coordinator, lifecycle, backpressure and shutdown scope. Any production capacity/admission policy, real audio callback, DSP, framework or device integration remains excluded and requires separate approval.
