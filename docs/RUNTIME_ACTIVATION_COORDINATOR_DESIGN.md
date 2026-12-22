# Runtime Activation Coordinator — Bounded Integration

**Execution basis:** DEC-065 plus the owner's 2026-12-18 standing instruction to proceed with meaningful implementation without per-step approval.  
**Scope reference:** DEC-066 proposal, implemented only within its stated boundaries.  
**Status:** Implementation and automated verification complete on PR head c09215e15f6c913e8e8f0ed330d7de1d61b7175a; independent technical review and governance disposition remain pending.

## 1. Responsibility split

- **Control** is the sole producer of Publication and calls `try_publish`.
- **Render** is the sole consumer of Publication during normal operation and the sole producer of Retirement.
- **Housekeeping** is the sole normal-context consumer of Retirement and performs resource destruction.
- The coordinator owns one active handle and at most one pending handle in fixed `std::optional` storage.
- The coordinator is framework-independent C++20. It does not create threads or own device/audio callback integration.

## 2. Render-boundary contract

Each `render_boundary()` call performs bounded work:
1. Check the stop-request atomic.
2. If no pending handle exists, attempt at most one Publication pop.
3. If no pending handle exists, return Idle.
4. If no active handle exists, activate the pending handle.
5. Otherwise, attempt exactly one Retirement push of the active handle.
6. If Retirement is full, preserve active and pending unchanged and return DeferredRetirementFull.
7. If Retirement accepts the old active handle, clear the moved-from active slot and move pending to active.

There is no loop, wait, allocation, I/O, logging, or resource destruction in the boundary method. The method is bounded to at most one publication pop and one retirement push.

## 3. Ownership invariants

- A failed Publication push leaves the candidate with Control.
- A successful Publication push transfers the candidate to the Publication queue.
- A successful Render pop transfers it to pending; activation transfers pending to active.
- A failed Retirement push leaves active unchanged.
- A successful Retirement push transfers the old active handle to the Retirement queue before the new handle becomes active.
- Handle move operations and moved-from destruction must be non-allocating and non-blocking for Render use. The template cannot prove this property for arbitrary handle types.
- Queue capacities in tests are fixtures only; no production capacity or resource budget is selected.

## 4. Shutdown protocol

1. Control closes admission and stops creating candidates.
2. Control stops/joins the Publication producer.
3. Control requests stop through the coordinator's lock-free request flag.
4. Render observes the request at a boundary, stops touching generation state, and publishes the stop acknowledgment with release ordering.
5. Control observes the acknowledgment with acquire ordering. Only then may teardown take active and pending handles.
6. After producer join and Render acknowledgment, teardown may become the sole Publication consumer and drain remaining candidates. This is a quiescent role handoff, never a live SPSC role change.
7. Housekeeping remains the Retirement consumer and drains that queue before coordinator destruction.

The API requires the caller to invoke `mark_publication_producer_stopped_after_join()` only after the producer has actually joined. The API cannot independently verify that an external thread was joined.

## 5. Atomic and real-time boundary

The coordinator requires always-lock-free `std::atomic<bool>` stop flags. The SPSC queues separately require always-lock-free `std::atomic<std::size_t>` indices.

The test-only RtGuard checks selected global `new`/`delete` instrumentation. It does not detect every allocator, lock, OS call, driver interaction, or unbounded operation. Passing this test is not a complete RT-safety proof and does not validate a hardware audio callback.

## 6. Verification coverage

The headless tests cover:
- Initial activation.
- Replacement only after successful retirement transfer.
- Full Retirement backpressure preserving active and pending handles.
- Deferred activation after Housekeeping drains a slot.
- Full Publication preserving producer ownership.
- Shutdown acknowledgment and transfer of active/pending handles after acknowledgment.
- Publication queue drain only after producer-stop declaration and Render acknowledgment.
- Selected allocation/deallocation guard around representative coordinator operations.
- Concurrent 50,000-generation stress across one Publication producer, one Render consumer, and one Retirement consumer.
- Per-generation destruction ledger verifies every generation is destroyed exactly once after quiescent shutdown.
- Linux ThreadSanitizer execution of both SPSC queue and activation coordinator concurrent tests.

## Verification — PR head 55c2090f4ae30fb06f151bf5ee8bc9ec7f21ff29

Workflow run [#253](https://github.com/marentz120/granular-synth/actions/runs/50354441223) completed successfully:
- macOS 15 Debug: configure, build, and CTest passed.
- macOS 15 Release: configure, build, and CTest passed.
- Ubuntu 24.04 ThreadSanitizer: build passed; both concurrent ownership tests passed (2/2) with no ThreadSanitizer report.
- The coordinator stress test completed 50,000 ownership transfers and verified exactly-once destruction for every generation.

Remaining gates: independent technical review and governance disposition. ThreadSanitizer and selected RtGuard coverage do not establish complete real-time safety or validate a hardware audio callback. No merge or release is authorized.
