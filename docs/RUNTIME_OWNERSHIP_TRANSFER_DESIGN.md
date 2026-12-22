# Runtime Ownership Transfer — DEC-065 Implementation Design

**Status:** Approved implementation boundary; initial primitive implementation in progress  
**Owner approval:** Adam, 2026-12-18  
**Implementation branch:** `implementation/audio-runtime-ownership-transfer-v0`  
**Base:** `implementation/audio-runtime-lifecycle-v0` at `01ea62a3538e833af4c1064e639f4bf6fcd9ef4b`

## 1. Decision

Use two independent fixed-capacity SPSC ownership-transfer channels for the initial single-render-thread architecture:

1. **Publication channel:** one non-render producer (Control is the sole publisher after Loader preparation completes) transfers a fully prepared generation handle to Render.
2. **Retirement channel:** Render is the sole producer and Housekeeping is the sole consumer; Render transfers a generation only after it has stopped reading it.

The channel is a compile-time-capacity ring buffer. The implementation is capacity-parameterized; no production capacity, admission limit, memory budget or overflow policy is selected by this increment.

## 2. Alternatives considered

| Mechanism | Assessment | Decision |
|---|---|---|
| Mutex-protected queue | Producer/consumer contention can block Render; violates the non-waiting render contract | Reject |
| Atomic shared ownership / reference counting | Last-owner destruction may occur on Render; atomic operations are not universally lock-free and lifetime policy is implicit | Defer |
| Hazard pointers / epoch reclamation | Adds reader registration, reclamation scans and a more complex shutdown protocol; unnecessary for the initial single-reader topology | Defer |
| Fixed-capacity SPSC ring | Bounded O(1) operations, explicit one-producer/one-consumer topology, ownership moves without allocating queue storage | Select |

SPSC is valid only while each channel has exactly one producer and one consumer. Control and Loader must funnel publication through one producer context. The initial design does not support multiple producers or multiple render consumers.

## 3. Memory-order contract

- Producer writes a slot before publishing the write index with **release**.
- Consumer observes the write index with **acquire** before reading the slot.
- Consumer clears the moved-from slot before publishing the read index with **release**.
- Producer observes the read index with **acquire** before reusing a slot.
- Each side reads its own index with **relaxed** ordering.
- `std::atomic<std::size_t>::is_always_lock_free` is required at compile time.

The queue uses one sentinel slot, so a template parameter `Capacity` represents the exact usable entry count. Ring indices remain in a bounded range and do not rely on monotonically wrapping counters.

## 4. Ownership and render-path contract

- `try_push` moves ownership only after it has established that a slot is available. If full, the caller retains the handle.
- `try_pop` transfers ownership to the consumer and clears the moved-from queue slot before making it reusable.
- Queue storage is fixed at construction; queue operations perform no dynamic allocation.
- The queue is generic over a nothrow-movable, nothrow-destructible handle. For render-path use, the handle's move constructor and moved-from destructor must themselves be non-allocating and non-blocking. A raw payload or arbitrary value type is not automatically RT-safe.
- Render must never discard an owning handle or allow its last owner to be destroyed there.
- If retirement transfer is full, Render must retain the old active handle and defer activation; it must not block, allocate, destroy, or overwrite the active handle. The exact production capacity and resulting admission/fallback policy remain a separate decision.
- Destroy the queue only after both contexts stop and it is drained. Destruction of a non-empty queue may invoke handle deleters and is therefore a non-RT shutdown operation.

This primitive does not yet implement the complete Render activation coordinator, generation admission policy, shutdown controller, or resource accounting.

## 5. Initial implementation and verification scope

The first code slice adds:
- `SpscTransferQueue<T, Capacity>` in the framework-independent core.
- Exact-capacity/full behavior and producer ownership preservation tests.
- FIFO move-only ownership transfer tests.
- Concurrent single-producer/single-consumer stress test.
- A test-only `RtGuard` fixture verifies queue operations trigger no selected global `new`/`delete` instrumentation while guarded; this is not a complete RT-safety proof.
- Compile-time requirement for always-lock-free `size_t` atomics.
- Debug/Release CI coverage.

The tests use small capacities only as test fixtures. They do not select a production queue capacity or prove hardware audio behavior.

## 6. Explicit exclusions

No DSP, audio callback, CoreAudio/CoreMIDI, framework, device integration, multiple render threads, production resource budget, sample/voice/grain limits, queue overflow policy, or real-time-safety claim is included.

## 7. Next integration steps

1. Add a render-side coordinator that keeps the active handle until retirement enqueue succeeds.
2. Define a bounded pending-candidate policy and stale-generation rejection.
3. Implement Housekeeping reclamation and shutdown drain after render stop is acknowledged.
4. Add failure injection, ThreadSanitizer/race tests, and render-context instrumentation.
5. Select production capacities only after SG-05/Q-T07 resource admission and measured workload evidence.
