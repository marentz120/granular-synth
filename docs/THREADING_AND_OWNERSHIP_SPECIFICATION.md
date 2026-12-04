# Threading and Ownership Specification

**Version:** 1.0 — materialization permit ownership and replay safety clarified (2026-11-29)  
**Status:** Proposed; requires architecture approval. No implementation is authorized.  
**Authority:** REQ-AUD-001…003, GS-NFR-001/005/006, DEC-020/025, Q-T08/Q-T09.

## 1. Core invariants

1. The audio callback has bounded work and never performs file/network I/O, allocation/deallocation, blocking waits, mutex acquisition, logging, UI calls or unbounded system calls.
2. Every object read by the audio thread is fully constructed before publication and remains alive until the audio thread has relinquished it.
3. Destruction of objects that may have been observed by the audio thread occurs only on a non-RT thread after explicit retirement.
4. Cross-thread communication has a documented producer, consumer, capacity, ownership transfer and overflow policy.
5. No correctness property depends on the UI polling at a particular rate.
6. Audio output remains deterministic for identical engine state, input, MIDI/event stream, sample rate and render mode.

## 2. Thread inventory

| Thread/context | Responsibilities | Ownership and prohibitions |
|---|---|---|
| Audio render (host/CoreAudio) | Render all four layers, voices, sequencer events, modulation, FX and output; consume bounded commands; publish snapshots | Sole writer of live DSP runtime during processing. No blocking, allocation, destruction, file I/O, logging or UI calls. |
| Message/UI | UI, controller mapping editor, preset selection, parameter gestures, state preparation | May allocate and perform UI work; never waits for audio completion. |
| Loader/analysis | Decode samples, validate files, prepare sample buffers, peaks and optional analysis; build immutable structural objects | Never mutates objects currently used by audio. |
| Housekeeping/state I/O | Save/load, disk writes, WAV export, state compression, deferred destruction, telemetry aggregation | Never blocks or runs on audio callback. |
| MIDI/device callback | Receive device MIDI and timestamp/translate events into bounded event handoff | No UI work, file I/O or blocking. If host delivers MIDI on audio callback, process within the audio event budget. |
| Optional RT workers | Parallel rendering only if later enabled and joined to host audio workgroup | Disabled for initial R1 unless profiling proves necessary; no independent scheduling assumptions. |

A host may call lifecycle and state methods on threads other than the UI thread. Adapters must marshal work to the correct non-RT executor and must not assume callback thread identity unless the API guarantees it.

## 3. Communication topology

### 3.1 Audio commands

The existing proposal uses an SPSC command queue, but UI, loader and housekeeping are independent potential producers. A single SPSC queue cannot safely accept multiple concurrent producers.

**Proposal:** use one bounded SPSC queue per producer domain, each with one clearly designated producer and the audio thread as consumer:
- UI/message → audio
- loader → audio
- MIDI/device → audio, only if events are not delivered directly in the host's process block
- housekeeping → audio only if a real use case exists

The audio callback drains queues in a fixed, documented order and processes at most a configured number of commands per block. Commands carry fully prepared immutable objects or bounded value payloads. They never contain callbacks, heap work or deferred work for the audio thread to perform.

Queue capacities must be fixed at initialization and selected from measured worst-case producer bursts. They must not grow dynamically.

#### 3.1.1 Standalone MIDI ingress — producer identity before queue choice

The logical label `MIDI/device → audio` does not prove that there is one producer. The Standalone MIDI lifecycle model supports endpoint identity and connection generations, while the product policy for concurrently active/merged endpoints remains open. Queue topology must therefore be based on independently concurrent callback producers, not on the broad MIDI domain name.

- Define a **producer stream** as one callback execution context that is serialized with respect to itself. A device endpoint is not automatically a producer stream unless the selected platform API guarantees that its callbacks are serialized.
- Use one preallocated bounded SPSC queue per producer stream only when the platform/API contract or a serialized adapter proves there is exactly one producer at a time and the audio thread is the sole consumer.
- Independent endpoint callback streams must not write into the same SPSC queue. Give each independently concurrent stream its own SPSC queue and let the audio thread consume them, subject to a bounded per-block drain budget.
- If callbacks for one endpoint may execute concurrently, an SPSC queue is invalid for that endpoint. The implementation must either use a separately reviewed bounded multi-producer primitive or establish non-blocking serialization before the SPSC boundary. It must not add a callback-time mutex, wait or unbounded retry loop. If the selected API's producer guarantee is unknown, queue selection remains blocked pending evidence.
- Establish and preallocate the active queue set during device/configuration preparation, not from a MIDI callback. Do not infer a maximum endpoint count or silently merge endpoints; the existing endpoint-role/merge policy remains open.
- Every queued event carries endpoint identity, connection generation and source-local sequence. A reconnect starts a new generation; queued events from an old generation are rejected before routing.
- Drain each source queue within a declared finite per-block budget. Preserve source-local order, then merge by normalized event time using a stable source-order key. The key must not depend on callback arrival race, pointer value or container iteration. This clarification does not select the still-open musical precedence policy for simultaneous events from different sources.
- Track overflow per producer stream. Saturation of one source must not corrupt another source's queue or block either callback. Note/event loss remains observable and follows the existing bounded recovery contract; the reserved Panic/All Sound Off path must not be starved.

This is a queue-safety contract, not a decision to accept multiple controllers, select a platform MIDI API, set endpoint/queue capacities or choose cross-source same-offset precedence.

### 3.1.2 MIDI ingress storage and reservation lifecycle

The producer-stream topology in §3.1.1 has a corresponding fixed-memory admission obligation. Queue boundedness is not established merely by choosing SPSC/MPSC; the number of simultaneously admitted producer streams, each queue's slot capacity and the complete slot stride must all have finite, accounted values.

- Define one fixed queue reservation per proven producer stream. The reservation includes every event slot plus queue indices/sequences, generation metadata and overflow counters owned by that queue.
- The event slot stride is the aligned size of the complete normalized event record. It includes all fields needed after the callback returns; no platform packet pointer or borrowed variable-length payload may escape.
- If a future event type requires variable-length data, use a separately bounded preallocated payload pool with its own admission and retirement accounting. Never let one event make the queue's memory requirement unbounded.
- Count a reserved Panic/All Sound Off slot exactly once: either as part of the queue's declared slot capacity or as a separate reserved allocation. Count any continuous-control coalescing mailbox and endpoint parser state only if separately allocated.
- Before registering/enabling a producer callback, the non-RT resource coordinator must reserve and initialize the complete candidate queue set. If reservation fails, do not partially activate the stream; keep the candidate unavailable and report the failure.
- Reconnect/topology replacement is generation-safe. If old and new queue sets coexist, both are included in peak memory until the old producer is quiescent and the audio consumer can no longer access the old records. Retire/free queue storage only off RT.
- All byte calculations use checked wide arithmetic before conversion to `size_t`. Queue capacities never grow in MIDI or audio callbacks.
- The number of producer streams is not necessarily the number of endpoints. A finite total reservation requires a documented endpoint/producer limit and API concurrency evidence. Neither is selected by this specification; keep the total numeric bound OPEN.

See `PHASE3_MEMORY_ADMISSION_AND_RENDER_CAPACITY_AUDIT.md` §14 for the symbolic ledger equations and MIDI-MEM-01…04 fixtures. This is a storage/ownership contract, not a platform API or multi-endpoint product decision.

### 3.2 Overflow policy

| Message class | Proposed behavior when queue is full |
|---|---|
| Continuous parameter update | Coalesce latest value by parameter ID in a bounded atomic mailbox; do not enqueue an unbounded stream. |
| Meter/UI snapshot | Overwrite latest snapshot; stale UI data may be skipped. |
| MIDI note/event | Never silently drop without accounting. Define bounded event capacity and explicit overflow counter/panic recovery; host block events take precedence over lower-priority UI commands. |
| Structural replacement (sample/FX/patch) | Keep the newest prepared request in a non-RT pending slot or reject with visible status; do not destroy active object or block audio. |
| Stop/panic/all-sound-off | Reserved high-priority path with guaranteed bounded delivery; must not be starved by ordinary commands. |
| Recording data | Fixed ring buffer; on exhaustion stop capture safely, preserve valid captured audio and report overrun. |

Final queue capacities and exact overflow thresholds require profiling and Phase 5 acceptance criteria. This document defines policy classes, not numeric capacities.

### 3.3 DSP-to-UI snapshots

Audio writes fixed-size snapshot buffers containing meters, playheads, record positions, CPU counters and state flags. UI reads snapshots at its own cadence. Snapshot data is observational only; the UI never mutates live DSP objects through a snapshot.

Use a proven triple-buffer or sequence-counter implementation with explicit memory-ordering tests. Avoid unbounded variable-size snapshot payloads.

## 4. Object ownership and lifetime

- **Immutable assets:** decoded sample buffers and analysis products are immutable after publication. Loader owns construction; engine receives a handle through a structural command.
- **Runtime graph:** audio thread owns the active runtime graph during processing. Structural replacement is built off-thread, then swapped at a safe block boundary.
- **Retirement:** the audio thread places retired handles into a bounded retirement queue. A non-RT collector destroys them. The audio thread must never release the final reference.
- **Queue full during retirement:** the audio thread must have a non-blocking fallback that retains the retired pointer in a preallocated bounded retirement slot/list. It must never delete it or block. Capacity and maximum number of simultaneous retirements must be proven.
- **Recording buffers:** audio thread owns write position and capture state; readers receive bounded immutable/atomic views with documented guard distance. File export reads a stable snapshot or a copied region off-thread.
- **Parameter registry:** immutable after initialization; runtime values are atomically published or audio-thread-owned according to the parameter class.
- **UI state:** UI owns presentation state. It sends commands/parameter gestures; it does not hold raw pointers into voice, grain or FX internals.

### 4.1 Rolling-buffer readers and Freeze source retention

A committed-frame boundary establishes which audio is valid; it does **not** guarantee that a rolling ring will keep those frames unchanged while an off-thread reader copies them. A reader must never access a region that the audio writer may concurrently overwrite.

Proposed contract for Freeze, state capture and export from a rolling source:
1. At the capture boundary, the audio thread publishes a bounded descriptor containing source generation, first frame, committed frame count and the requested region. It does not copy audio or wait for a reader.
2. Before an off-thread copy starts, a pre-reserved retention lease must protect the selected pages/region from overwrite for the entire read. The mechanism may use preallocated page pinning, segment rotation or an equivalent bounded design; the exact mechanism remains open.
3. The independently armed recorder continues writing into a separate writable region. The audio thread never writes into leased pages and never waits for lease release.
4. If the lease or required spare capacity cannot be reserved, Freeze preparation fails before the source switch. The previous source and recorder state remain unchanged, and a visible failure is reported. Do not fall back to an unsafe concurrent copy.
5. The non-RT reader validates the source generation and committed range, copies to an immutable destination, then releases the lease. Retired pages are reusable only after release.

A global Freeze request is one bounded transaction, not four independently published layer commands. The non-RT coordinator prepares four per-layer outcomes and publishes one transaction payload. At one audio safe point, all ready layer snapshots switch together; layers whose preparation failed remain on their prior source. Per-layer outcomes and partial global failure are observable. If the transaction itself cannot be published, no layer switches. **Owner-review item:** this proposal interprets DEC-042's visible partial failure as allowing ready layers to switch together while failed layers remain unchanged. DEC-042 does not explicitly resolve whether global Freeze should instead be all-or-nothing; this interpretation remains proposed and must be approved before implementation.

Avoid general-purpose shared_ptr destruction on the audio thread. If reference counting is used, its final-release behavior must be controlled and tested.

### 4.2 Replacement generations and retirement saturation

- Each replaceable asset slot has a monotonically increasing request generation assigned by its non-RT coordinator. The audio thread accepts only the currently authorized generation; a late completion from an older request is rejected and retired by its non-RT owner.
- Publication is an ownership-transfer point: before successful bounded-queue publication, the producer owns the prepared payload; after publication, the command/engine ownership contract owns it. Queue-full or command rejection must not leak or prematurely destroy the payload.
- Active voices/grains/sampler heads must retain a stable asset lifetime token independent of the slot's current handle. Replacing the slot does not invalidate readers already using the previous asset.
- The audio thread must not depend on a reference-count decrement being the final release. Final destruction is explicitly deferred to housekeeping.
- Retirement queue full is not permission to overwrite an older retirement entry. The fallback storage is bounded and preallocated; if all retirement capacity is occupied, admission of further structural replacements must be stopped/rejected before another swap can create an unretirable object. The exact handshake that applies backpressure to non-RT producers, fallback capacity and worst-case proof remain open engineering details.
- Every asset lifecycle transition exposes a non-RT status/generation so UI and state capture can distinguish requested, prepared, pending, active, superseded, rejected and retired. Status reporting must not expose raw runtime pointers.



## 5. Structural update protocol

1. Non-RT producer validates request and builds all required objects.
2. Producer checks that the destination queue/pending slot can accept the request.
3. A command is published with release semantics.
4. Audio consumes the command at a documented safe point and performs only bounded pointer/state swaps and precomputed fades.
5. Old objects are retired to the non-RT collector.
6. Producer receives completion/failure through a bounded status channel or snapshot; it does not wait synchronously.

A new sample must not replace the active sample until the new buffer is ready. A failed load leaves the previous sample active. FX/patch graph changes must have defined tail and crossfade behavior.

## 5.1 State capture and restore transactions

- A state-capture request is coordinated off the audio thread and produces an immutable snapshot descriptor with a monotonically increasing state generation. Each recording/Freeze payload is tied to its source generation and committed-frame range.
- A rolling recording reader must hold a bounded retention lease or read from a pre-reserved immutable staging copy. A committed-frame count alone is not permission to read while the writer may wrap and overwrite the region.
- The audio thread may publish bounded descriptors and advance ownership at a safe point; it never copies large audio payloads, waits for the serializer, performs compression, checksums, file I/O or allocates staging memory.
- The serializer owns immutable snapshot handles until every required embedded chunk has been written and verified or the save transaction has failed. A failed/cancelled save releases leases and staging through the non-RT owner path; it must not alter the active recording.
- Restore preparation is off-thread and owns all decoded candidate assets until a complete validated restore command is successfully published. The audio thread performs only the bounded safe-point graph/state handoff; failed preparation or publication leaves the active runtime unchanged.
- A partially prepared restore must never be exposed as a successful project state. Missing external references may be represented as explicit relink-required placeholders; corrupt required embedded audio must surface recovery status, not silent substitution.
- The exact host callback strategy (prebuilt snapshot versus bounded callback-time capture) is adapter-specific and must obey the host's documented contract. No callback may wait for disk I/O or global audio quiescence.

## 6. Parameter and event ordering

For each render block, define and test a deterministic order:
1. Read host transport/process context and host automation values.
2. Merge timestamped MIDI events and internal sequencer events by sample offset and deterministic tie-break rule.
3. Apply structural commands only at approved block/safe points.
4. Update parameter smoothing and modulation values.
5. Render voices/engines, layer FX, layer outputs and master mix.
6. Publish snapshots and retire objects.

The exact ordering of host automation, MIDI mapping, sequencer overrides and modulation must be specified per parameter class. This proposed order is a starting point; no event may be applied at an imprecise offset if the requirement promises sample-accurate timing.

## 6.1 Event-time execution contract — refinement

The following constraints refine §6 without selecting a product-level precedence policy that remains open:

1. **Block-relative time:** every timestamped event is represented by a validated sample offset in the half-open interval `[0, frameCount)`. Events outside the current block are rejected or retained by the adapter according to the host contract; they are never silently clamped to a different musical time.
2. **Stable merge:** host MIDI, host automation, device MIDI and sequencer events are merged by sample offset. Preserve source-local order for events with the same offset. Cross-source same-offset ordering must use an explicit deterministic tie-break field; the field must not depend on pointer address, thread arrival race or container iteration order.
3. **No invented precedence:** the ordering between simultaneous host automation, MIDI-mapped writes, sequencer parameter locks and UI-originated parameter changes is parameter-class-specific and remains an open design decision. The engine must not let whichever producer happens to enqueue last become an accidental precedence rule.
4. **Segmented render:** when a parameter/event requires sample-accurate application, render the block in bounded segments ending at the next event offset, apply the event at that exact boundary, then continue. If an event class is intentionally block-rate or control-rate, its declared update class must say so and acceptance criteria must not claim sample accuracy.
5. **Base value versus modulation:** base parameter writes and modulation contributions are distinct inputs to parameter evaluation. Apply the approved shared-per-layer macro base and per-voice modulation semantics (DEC-031); do not let a per-voice contribution overwrite the shared base value.
6. **Structural work:** sample/patch/FX graph replacement remains a safe-point structural command, not an ordinary sample-offset parameter event. Its transition must be bounded and its retirement remains non-RT.
7. **Overload:** event capacity and per-block work are finite. Preserve host-provided event order and account for every rejected/dropped event; panic/All Sound Off uses its reserved bounded path. Numeric capacity and exact recovery remain Phase 5 measurement/acceptance work.

| Event/source | Required time handling | Precedence status |
|---|---|---|
| Host automation | Preserve host-provided sample offset where exposed; otherwise apply at declared block/control boundary | Source-specific interaction with other writers remains open |
| Host MIDI / MPE | Preserve event offset and source-local order; retain note identity/zone context | Same-offset cross-source tie-break must be explicit |
| Internal sequencer | Generate deterministic offsets from shared transport and pattern timing; preserve step/event ordering | Parameter-lock interaction with host automation/MIDI remains open |
| Device MIDI | Copy into a bounded queue belonging to a proven single-producer callback stream; carry endpoint identity, connection generation and source-local sequence | Preserve source-local order; use a stable source-order key for merge; do not use callback arrival race. Producer serialization/API guarantee and cross-source precedence require evidence/review |
| Modulation | Evaluate from current base values and source state at the declared update class; per-voice sources remain voice-scoped under DEC-031 | Modulation sum/order and smoothing are parameter-class rules, not event queue arrival order |
| UI gestures | Publish bounded parameter updates; continuous values may coalesce only under the documented parameter policy | Never silently outrank sample-accurate host/sequencer events |

**Implementation gate:** before implementation, define the deterministic same-offset tie-break and per-parameter writer precedence matrix, then test block-boundary offsets (0 and final valid sample), simultaneous note-on/note-off, automation plus MIDI, parameter-lock plus automation, and variable block sizes. Do not infer these policies from the illustrative processing sequence in §6.

## 7. Reset and lifecycle behavior

The architecture must define bounded behavior for:
- prepare/release and repeated prepare calls;
- sample-rate and maximum-block-size changes;
- variable block sizes and zero-length callbacks where permitted;
- transport stop/start and host seek;
- plugin bypass and offline render;
- device loss/reconnect in Standalone;
- state restore while audio is stopped or active;
- shutdown with pending commands, recordings or retired objects.

No destructor that may run on an RT thread may perform blocking cleanup. Shutdown may use a non-RT quiescence protocol once the host has stopped processing.

## 8. Real-time verification

Required instrumentation/tests:
- allocation and deallocation detection on RT thread;
- lock acquisition and blocking-call detection where practical;
- queue overflow/underflow counters;
- concurrent MIDI producer-stream stress, SPSC single-producer proof, per-source overflow isolation and stale-generation rejection;
- maximum command count and callback execution time;
- retirement queue saturation tests;
- rolling-ring wrap while a Freeze/state snapshot lease is held, including lease exhaustion and safe rejection;
- global Freeze transaction publication under queue saturation and mixed per-layer preparation outcomes;
- randomized producer stress with deterministic audio output;
- ThreadSanitizer for non-RT concurrency tests where compatible;
- RealtimeSanitizer evaluation (Q-T09), without treating tool absence as permission to omit RT tests;
- 60-minute stress render and long-duration recording soak in Phase 7.

## 9. Open decisions and implementation gates

- Final queue capacities and maximum per-block work: Phase 5, after workload definition and profiling.
- Optional RT worker model: defer activation until R1 profiling (Q-T08).
- Exact lock-free primitive implementations and memory orders: engineering design review before implementation.
- Audio callback event capacity and overflow recovery: architecture + Phase 5 test threshold.
- Whether the host can call a given lifecycle method on a non-message thread: verify per SDK/format.

**Status:** This proposal establishes the ownership and bounded-communication contract needed before implementation. It does not set measured resource values or authorize code.

## 10. AU/VST3 callback execution and reconfiguration constraints

This section refines the generic thread model using official format documentation. It does not choose a framework or authorize host-shell code.

### 10.1 AU execution

- The host caches the AU render block before realtime rendering. Treat the resulting render invocation as the RT boundary; no adapter operation inside it may allocate, block, log or perform I/O.
- The host sets maximumFramesToRender before render-resource allocation and cannot change it while resources remain allocated. Preallocate for that maximum. A changed maximum or bus format requires a controlled deallocation/reconfiguration/allocation lifecycle; do not resize callback storage in internalRenderBlock.
- AU scheduleParameterBlock may be called from any thread, including an RT render thread. The wrapper must preserve the event timing while placing the normalized event into bounded storage. Do not connect this multi-context entry point directly to an SPSC queue unless a single-producer guarantee is established by the adapter.
- A failed AU input pull invalidates the current input data. Publish an explicit unavailable-input state for that call; never attempt to read stale or null sample memory.
- Host transport and MPE capabilities are queried through AU APIs but may not be available or valid in every host. Context absence is data, not a reason to invent a clock or MIDI capability.

### 10.2 VST3 execution

- VST3 process() and setProcessing() may execute on the audio thread. Both paths must be bounded and allocation-free.
- setupProcessing() establishes sample rate and maximum block size while the processor is inactive. Steinberg documents that these values cannot change while the component is active. Reconfiguration must stop processing, deactivate, prepare/setup the new configuration, reactivate and restart using generation checks.
- A VST3 process call may be issued with no audio buffers to flush parameters (numInputs = 0, numOutputs = 0). The adapter must classify this separately from an audio block, apply the permitted parameter/event updates, and avoid touching absent bus arrays or advancing audio/transport by an invented frame count.
- The host may omit trailing inactive buses from the per-call arrays. Use numInputs/numOutputs before indexing. For a bus entry that is present, honor its negotiated channel count; inactive channel sample pointers may be null. Do not equate declared-bus count, active-bus count and current array length.
- VST3 process context is optional. Request required fields through IProcessContextRequirements when using the applicable SDK; validate the returned context flags for each call.
- In offline VST3 operation, state callbacks may occur on the same thread as processing. Immutable snapshot/restore preparation remains required; do not assume state callbacks always arrive on a UI thread or that offline mode makes mutable shared-state access safe.

### 10.3 Cross-format concurrency consequences

- A format callback may have a different producer/thread topology than the generic UI/loader queues. Document every adapter ingress separately before selecting SPSC/MPSC/mailbox primitives.
- The normalized process context must include an explicit process kind and per-call bus-entry validity, not just frame count and nullable pointers.
- Sample-rate, maximum-block-size, bus-arrangement and render-capacity changes are lifecycle transactions. Prepare new resources off the render thread, advance the lifecycle generation, and publish only after the old configuration is no longer active under the host contract.
- State callbacks may be concurrent with realtime rendering in one format/context and sequential on the processing thread in another. Use immutable generation-consistent snapshots and host-specific callback rules; never solve this by blocking the render thread.

These constraints are API-derived. Exact host behavior, callback sequences and live-input/output exposure still require the authorized host matrix; no host prototype or benchmark was run.

### 10.4 Render-capacity generation and scratch ownership

Each prepared render configuration has one immutable capacity descriptor for the lifetime of that generation:

- `maxFramesPerBlock` (`B`);
- negotiated input bus/channel arrangement;
- negotiated output bus/channel arrangement;
- sample rate and any sample/work format that changes storage shape;
- monotonically increasing lifecycle generation.

AU derives `B` from host-set `maximumFramesToRender` before render-resource allocation. VST3 derives `B` from `ProcessSetup::maxSamplesPerBlock` while inactive. Standalone derives it from the configured device callback maximum. For an actual audio render of `N` frames, validate `N <= B` before touching scratch. No callback may resize, allocate, free or shrink a workspace.

A callback that exceeds `B` is a bounded adapter/configuration failure. It must not index beyond the prepared capacity or attempt recovery by allocating. The exact AU/VST3/device error mapping is adapter-specific and remains a validation item. A VST3 parameter-flush call with no audio buses is not an audio render: it may apply the permitted bounded parameter/event work, but it does not consume audio scratch or advance audio/transport.

**Ownership split:**
- Host input/output buffers are borrowed only for the current callback and are never retained by the engine.
- Engine-owned scratch and per-layer working planes are allocated/reserved off-thread before the generation becomes active.
- The implementation's resource ledger counts only actual owned/staged copies, not every borrowed bus view.
- A read-only physical input bus may back multiple logical per-layer source views. Such fan-out does not create four copies unless an explicit staging/conversion operation materializes them.
- Optional output buses may be absent/inactive. Their absence does not authorize allocation of replacement buffers during render; the engine follows the prepared internal routing and primary-master rules.

For float32 scratch, a conditional full-copy scenario of five stereo output buses is `40 × B` bytes; one additional stereo input staging copy is `8 × B`. These are planning equations, not required allocation topology. Use checked wide byte arithmetic and verify every allocation fits `size_t` before reservation/allocation. Float32 sample width and a 32-bit per-block frame-count type do not imply a 32-bit process. Q-T03 remains open; the current macOS architecture investigation is x86_64/arm64, with no 32-bit macOS target approved or implied.

Reconfiguration is a lifecycle transaction:
1. The adapter stops/deactivates or quiesces the old configuration according to the host/device API.
2. A non-RT owner constructs and admits the complete next generation.
3. A failed preparation leaves the prior generation intact where host lifecycle permits; otherwise the component remains in a defined inactive/error state.
4. The new generation is published only when its complete resources and routing map are ready.
5. Old scratch/graph resources are retired only after the host can no longer invoke a callback referencing them; destruction occurs off RT.

A lower actual frame count does not shrink capacity during render. A changed maximum, sample rate or bus arrangement is not a per-block event; it requires the documented host/device lifecycle. See `PHASE3_MEMORY_ADMISSION_AND_RENDER_CAPACITY_AUDIT.md` for byte formulas and planned boundary/reconfiguration tests.



## 11. Cross-format event, automation and transport ingress

The adapter boundary must account for the different producer and callback shapes of AU and VST3. The normalized contract is detailed in `PHASE3_CROSS_FORMAT_EVENT_TRANSPORT_PARITY_AUDIT.md`.

### 11.1 Borrowed host data

- AU render-event lists and VST3 `IEventList`, `IParameterChanges`, parameter queues and `ProcessContext` are callback-scoped host data. Read and translate them during the permitted callback; do not retain their pointers, interface objects or references after return.
- Copy only bounded values required by the shared core into preallocated storage. Preserve source identity, source-local order, sample timing, bus/channel identity and note identity where present.
- VST3 event lists and parameter queues are distinct input collections. Merge them with sequencer/device events by sample time without assuming that collection iteration order defines cross-source precedence.

### 11.2 Producer topology

- AU `scheduleParameterBlock` is documented as callable from any thread, including a realtime render thread. It is not inherently a single-producer ingress. An SPSC queue is valid only if the adapter proves a single producer; otherwise use a bounded design with a documented producer topology.
- Device MIDI is timestamped/copied into bounded owned records. Thread arrival order is never musical order.
- Host callback data already delivered for the current block should be consumed directly through the bounded adapter path rather than copied through an unnecessary asynchronous queue.

### 11.3 Event batches and automation curves

- Discrete events use validated block-relative sample offsets. Preserve order within one source.
- Different sources at the same sample offset are grouped into a timestamp batch. Do not use producer arrival, pointer identity or container order as a tie-break.
- AU parameter ramps and VST3 per-parameter automation queues are curve inputs, not ordinary step events. Preserve ramp duration, linear segments, implicit prior values and the VST3 previous-block anchor at relative position -1.
- The -1 automation anchor is signed continuity metadata, not a current-block event and not a queue index. It must not enter the unsigned discrete-event offset path.
- Same-parameter collisions across host automation, MIDI mapping, sequencer locks and UI remain blocked by AR-01. No winner is selected here.

### 11.4 Transport snapshot and process kind

- Cache AU host musical-context and transport-state callbacks before rendering. Their success and field availability are independent; the render path must not invent missing values.
- For VST3, request required ProcessContext fields through `IProcessContextRequirements` during setup and validate each per-call state flag. A null context or unset field flag is unavailable data.
- Publish one immutable field-valid transport snapshot per audio block. All four layers and the central sequencer consume that snapshot.
- A VST3 parameter-flush call with no audio buses is a control-only ingress. It must not touch render scratch, advance sequencer/transport time or increment rendered-frame counters.
- Cycle/loop discontinuity within a block is host-dependent. Do not assume all hosts split at the loop boundary; report insufficient intra-block timing unless host evidence proves otherwise.

No new queue capacity, event-drop policy, transport fallback policy, note-retrigger policy or cross-source precedence is approved by this section.


## 11. MPE note-identity state and bounded lifecycle

The MPE identity audit adds stateful note routing to the existing bounded event model.

### 11.1 Ownership

- The render domain owns the active SourceNoteIdentity table, AU member-channel groups, VST3 channelized-MPE member-channel groups, VST3 Note Expression host-note lookup and layer-local NoteInstanceId associations. The channelized and noteId paths remain distinct ingress identities.
- Host adapters copy callback-borrowed event fields into bounded records. They do not retain AU/VST3 event pointers or mutate the render-owned note map from an arbitrary host callback thread.
- AU MIDI scheduling may enter from multiple producer contexts. Its ingress must follow the documented producer topology; identity assignment occurs only when the ordered event is consumed by the render domain.
- UI/controller metadata for VST3 Note Expression types is queried outside render. The render path consumes only pre-resolved type IDs and normalized values.

### 11.2 Bounded operations

- Note lookup, source-to-layer fan-out, member-channel expression broadcast and identity retirement must have bounded worst-case work.
- Active-note lists, identity slots and channel-group membership storage are preallocated. No dynamic map insertion, heap allocation, blocking lock, logging or final destruction is allowed in render.
- Handles include a generation so a stale note/expression event cannot resolve to a newly reused identity-table slot.
- Channel-lease generations prevent a released AU voice from following expression on a later reuse of the same member channel.
- Capacity exhaustion is counted. It must not silently downgrade per-note expression to channel-wide pitch bend. Numeric capacity and exact overload recovery remain Phase 5 engineering gates.

### 11.3 Lifecycle ordering

- Note On allocates a source identity before layer fan-out; each receiving layer allocates its own NoteInstanceId.
- Per-note expression resolves the source identity and updates all associated live layer voices exactly once.
- VST3 Note Off moves the identity to released state but does not retire it while a release voice can still receive Note Expression.
- AU Note Off ends the member-channel association for that source note under the candidate protocol model. Snapshot the last expression onto its release voice before a channel can be reused; same-pitch matching and sustain interaction remain open under AR-03.
- Voice completion retires the layer-local NoteInstanceId. The source identity is retired only when no format-specific expression target remains.
- Panic and All Sound Off clear active mappings using bounded operations; they never wait for a worker.

See PHASE3_MPE_NOTE_IDENTITY_AND_LIFECYCLE_AUDIT.md. This section defines ownership and RT constraints, not numeric capacities or a final Note Off matching policy.

## 12. MPE fixture execution and observation boundaries

The detailed scenario catalogue is PHASE3_MPE_EVENT_NORMALIZATION_AND_LIFECYCLE_FIXTURES.md. Its execution model preserves the ownership rules in §§10–11:

- Host callbacks copy only bounded event fields. AU/VST3 event pointers, SDK interfaces and callback-owned lists are never retained.
- The render domain solely owns active SourceNoteIdentity records, channelized-MPE groups, VST3 Note Expression lookup and layer-local NoteInstanceId associations.
- AU scheduling and other multi-producer ingress publish copied records through the documented bounded topology; they do not mutate render-owned identity maps.
- Test observers consume immutable snapshots at explicit block boundaries, not live mutable tables.
- Identity lookup, generation validation, channel-group broadcast, DEC-034 fan-out and retirement use preallocated bounded storage. No allocation, deallocation, lock wait, logging or final destruction is allowed on render.
- Saturation fixtures verify counted exhaustion without identity alias or silent expression-scope changes. Exact capacity and recovery remain Phase 5/AR-02 gates.
- Panic and All Sound Off cleanup is bounded and does not wait for a worker. All Notes Off remains a distinct lifecycle operation.
- Offline shared-core fixtures do not certify host delivery. Host-specific raw event traces require a separately authorized prototype.

No queue capacity, identity-table size, overload priority, lock-free algorithm or host callback behavior is frozen here.

## 13. Reset, restore and generation ownership — 2026-11-28

- RuntimeStateEpoch changes only when a complete persistent state restore commits.
- IngressNamespaceGeneration changes for one AU cable, VST3 event bus, Standalone MIDI input or negotiated MPE zone.
- RenderConfigurationGeneration changes with sample rate, maximum block, bus arrangement or render workspace.

Do not collapse these into one counter. Stale records are rejected before identity lookup.

Host callbacks/non-RT coordinators publish bounded ResetRequest/RestoreTransaction records; they never clear render-owned maps directly. Render owns active identity tables, ingress leases and voice associations. CC 121 changes controller state only; CC 123 requests release and may be held by sustain; CC 120 is scoped sound termination; Panic is a separate reserved recovery path. Equivalent resets may be coalesced only when scope and semantics match.

Parse, validate, migrate, prepare assets/recordings and reserve memory off RT. Candidate state is immutable before publication; publish one transaction at a safe point. Failed restore leaves prior runtime/identity state authoritative. After commit, old identity handles cannot bind into the new epoch. VST3 controller synchronization follows processor-first component-state order.

VST3 setProcessing(false) may run on UI or processing thread and must remain light, lock-free and allocation-free. AU reset caller-thread behavior remains host validation. Retire old graph/assets off RT only after all readers/voices/grains release them.

Restore admission counts old graph + candidate graph + embedded recording/Freeze chunks + staging + pending retirement. Generation wrap must never alias a live handle; quiesce/reinitialize off RT or reject admission. See PHASE3_MPE_RESET_STATE_RESTORE_AND_HOST_LIFECYCLE_AUDIT.md. AR-06 remains open.


## 14. State container stream and migration ownership — 2026-11-28

- The state-capture coordinator owns the immutable, generation-consistent snapshot and its recording/Freeze retention leases. The serializer owns those immutable handles until all required chunks are emitted and verified or the save fails.
- The audio/render domain publishes only bounded capture descriptors and performs the documented safe-point handoff. It never serializes JSON, computes whole-payload digests, compresses audio, reads/writes host streams, performs file I/O or allocates state staging.
- Manifest construction, schema migration, checksum calculation, compression/decompression, chunk staging and restore preparation are non-render operations. They still require bounded memory admission and cancellation/failure ownership.
- Host state callbacks must be treated according to the actual host contract, not assumed to be a generic background thread. VST3 documents state interfaces as UI-thread operations, but offline-host behavior must not be assumed to be equivalent to a live UI callback; existing offline-processing caveats remain in force. If a host invokes state handling on a processing thread, no unbounded capture, compression, large allocation or audio-thread acknowledgement wait is permitted.
- The host adapter writes/reads the canonical container through the host-owned transport. For VST3 IBStream, every transfer uses a bounded int32-sized request and checks the reported byte count; short transfer, error and zero progress terminate the operation safely. For AU, the adapter validates the actual dictionary/Data materialization behavior and does not assume streaming or an unlimited payload.
- A host-owned stream is not a file transaction owned by the plug-in. The serializer cannot promise rename, fsync, rollback or preservation of the previous DAW project. The completion marker makes a partial container detectable; host-level durability is separately evidenced per host.
- The standalone file owner may use a temporary-file/replace transaction, but only on the non-RT file worker. The previous valid file remains authoritative until final replacement succeeds.
- Schema migration is deterministic and off-render. It operates on a validated metadata representation, preserves the original source state, and prepares a complete candidate before publication. A migration failure never mutates the active runtime.
- Restore publication remains one bounded safe-point transaction. The old runtime is retained until the render domain has relinquished it; retirement and final destruction remain non-RT. AR-06 still governs the audible handling of old voices and is not resolved by this section.

No transfer-slice size, callback deadline, queue capacity, maximum state size, codec, checksum algorithm or host threading guarantee is frozen here. See PHASE3_STATE_CONTAINER_AND_MIGRATION_AUDIT.md.

## 15. State I/O scheduling and capture watermark — 2026-11-28

- The recorder publishes a bounded commit record for each completed block/page, including source generation and committed-frame watermark. A capture descriptor identifies only fully committed ranges; it never reads an in-flight writer region.
- The capture coordinator owns generation validation and retention-lease acquisition. The serializer owns immutable handles until all required reads/transfers finish or fail.
- A host callback never waits for the render thread, disk I/O, global quiescence or an unbounded worker acknowledgement. Prefer a prebuilt immutable snapshot; a callback-time capture is allowed only where the actual host contract permits bounded non-render work.
- A prepared descriptor must match the latest committed-watermark publication observed at the capture boundary. A stale descriptor must not be returned as a successful DEC-025 document save.
- Required recording and Freeze chunks are acquired as one document-state transaction. Partial lease acquisition rolls back off-render; no incomplete snapshot is published.
- The recorder continues into separately reserved writable capacity while pages are leased. It never waits for lease release and never overwrites a leased page. If retention plus writable headroom cannot be guaranteed, capture fails without stopping or mutating the recording.
- Save jobs, capture descriptors and in-flight leases are bounded. Queue/admission saturation returns a bounded failure; it does not create an unbounded backlog.
- Cancellation does not release a lease until the serializer/copy reader confirms quiescence. Final release and destruction remain non-render.
- Save, Freeze, sample replacement and restore share one physical-allocation/retention ledger. Concurrent jobs are admitted against their aggregate peak, not independent feature budgets.

See `PHASE3_STATE_IO_SCHEDULING_AND_PEAK_MEMORY_ADMISSION_AUDIT.md` for the transaction state machine, host-specific scheduling, accounting model and Phase 5 fixtures. No queue capacity, lock-free primitive, callback deadline or numeric memory limit is selected here.


## 16. State callback concurrency and coherent capture publication — 2026-11-28

The [Cross-Host State Callback & Snapshot Freshness Evidence Matrix](PHASE3_CROSS_HOST_STATE_CALLBACK_AND_SNAPSHOT_FRESHNESS_EVIDENCE_MATRIX.md) refines the state-callback ownership boundary.

- VST3 component `getState/setState` are UI-thread operations in the normal realtime threading model and are permitted while the component is Processing. Do not infer that `process` has stopped; it may continue concurrently.
- VST3 offline get/set-state may run on the process thread according to supplemental Steinberg developer guidance. Do not synchronously wait for a worker or perform an unbounded capture on that path.
- AU state-property callback thread and render overlap are not specified by the reviewed public API. Treat them as unknown until host traces exist.
- A state callback reads one immutable capture descriptor. It never walks a mutable recording ring, reads an in-flight writer page, clears render-owned state, or acquires a blocking lock.
- The descriptor's capture boundary is a coherent vector containing RuntimeStateEpoch, a publication sequence, and the source generation/committed-frame watermark for every required recording and Freeze payload. Do not assemble it from unsynchronized independent source reads.
- If the prepared descriptor does not match the capture-boundary token, it is stale. Do not return it as successful DEC-025 state. A bounded refresh is allowed only if the callback context permits it and required leases are already obtainable without render acknowledgement.
- AU's optional dictionary property has no documented explicit getter error result. Returning nil is not assumed to abort a host save; this remains a compatibility test. VST3 `tresult` is checked, but host rollback behavior remains unverified.
- Restore parsing and candidate preparation remain separate from render-owned objects. Publish one complete candidate at the existing safe point; retire old state off-render after all readers release it.

No queue capacity, lock-free primitive, capture-token ABI, retry count, callback deadline or host thread guarantee is selected. AR-06 and Q-T15 remain open.


## 17. AU state getter result and CF-object ownership — 2026-11-28

- AUv3 **fullState** / **fullStateForDocument** expose nullable dictionary properties with no separate getter error result in their signatures. Their AUv2 bridge mapping for nil is not documented; do not assume nil aborts a host save.
- AUv2 **AudioUnitGetProperty** returns OSStatus. A successful Core Foundation object result is an owned reference that the caller must release. Ownership of that reference is distinct from ownership or copying of nested immutable Data backing.
- The non-render state adapter owns the returned state object through serialization/transfer and releases it on a non-render owner. Do not move potentially non-bounded CF object destruction onto the render callback.
- Apple's ClassInfoFromDocument fallback to ClassInfo is a restore rule. It does not authorize a save worker to substitute a preset snapshot for required DEC-025 document payloads.
- Any dictionary/Data materialization and actual copies are charged to aggregate state-I/O memory admission only when they are plug-in-owned/observed. Unknown host-internal copies remain an evidence gap.
- The getter callback context remains host-specific and unverified. No lock, callback deadline, OSStatus constant or copy factor is selected.

See **PHASE3_AU_STATE_FAILURE_SIGNALLING_AND_DEC025_COMPATIBILITY_AUDIT.md**.


## 18. VST3 state callback failure and ownership boundary — 2026-11-28

- IComponent getState/setState are UI-thread annotated and may be called while the component is Processing. This does not stop process or grant direct access to mutable render-owned state. IEditController state calls are UI-thread/Connected.
- Supplemental Steinberg guidance permits offline component state calls on the process thread in some offline contexts. Treat this as a host/mode evidence gate, not a universal guarantee.
- State callbacks consume or produce immutable, generation-consistent component/controller snapshots. No render-thread lock, wait, allocation, deallocation, disk I/O, compression, whole-payload digest or worker acknowledgement wait is allowed.
- The component state is authoritative for audio/product state. Controller state is a separate projection tied to the same component generation; it cannot overwrite component state or echo duplicate parameter edits to the host.
- Every IBStream operation records tresult, requested and actual counts, and checked int64 positions. Positive short transfers are progress; zero progress before the declared extent terminates. No unbounded retry or spin is permitted.
- Because the host stream callback is synchronous, a worker cannot finish writing after return. A fresh prepared container may be produced before callback entry, but the callback's IBStream transfer remains synchronous.
- If state handling occurs on the process thread, any host stream operation that cannot be shown to meet the execution contract is a compatibility blocker; never solve it with a render-thread lock or wait.
- Component restore validates a complete candidate and admission before publication; failed restore leaves the prior runtime authoritative. Old graph/asset retirement remains non-render.

See PHASE3_VST3_STATE_FAILURE_PROPAGATION_EVIDENCE_PROTOCOL.md. No queue capacity, callback deadline, transfer slice, tresult mapping or numeric memory budget is selected.


## 19. VST3 non-parameter dirty-state notification — 2026-11-28

`IComponentHandler2::setDirty` is an optional host callback annotated UI-thread & Connected. It reports non-parameter persistent state changes; it is not an Audio Thread service.

- Audio/recording/Freeze producers publish only a bounded generation record. No producer calls the host handler directly.
- The edit controller owns the connected host-handler reference, checks optional IComponentHandler2 support, and drains/coalesces pending generations from a known UI-thread context.
- No host call is permitted after disconnect/release. A missing extension or non-success tresult is recorded while the local persisted-state generation remains pending.
- A successful component getState captures a generation but is not a host project-commit acknowledgement. If a newer generation appears during/after capture, retain it and schedule a post-callback dirty reassertion on the valid UI-thread path.
- Do not call setDirty(false) merely because getState returned success. No project-save commit callback is currently identified.
- Offline state callbacks that share the process thread must not call setDirty. If no valid UI-thread dispatch is available, the host/mode is a compatibility blocker, not permission to call from render.

The mailbox must have bounded storage and explicit producer/consumer ownership. Queue capacity, atomic primitive, dispatcher/framework, retry policy and callback scheduling are not selected. No allocation, lock, wait, logging or host callback is introduced into render.

See **PHASE3_VST3_DIRTY_STATE_NOTIFICATION_AND_SAVE_TRIGGER_AUDIT.md**.

## 20. Cross-domain Resource Coordinator ownership — 2026-11-29

The cross-domain reservation contract is specified in [PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md](PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md).

- One serialized non-RT ledger authority linearizes admission requests from loader, state-I/O, recording, Freeze, MIDI-device and device-configuration owners. The authority may be a coordinator context or serialized service; no OS thread or synchronization primitive is selected.
- The coordinator owns reservation records and accounting identity, not decoded samples, recording payloads, snapshots, render graphs or queue storage. The domain preparer owns an unpublished candidate until successful bounded publication.
- The audio thread and MIDI/device callbacks never call the coordinator, acquire its lock, wait for admission, mutate ledger state, allocate, resize or free. They consume only fully prepared bounded commands and immutable generation-tagged payloads.
- A reservation remains charged through Reserved, Preparing, Prepared and PublishPending. Safe-point publication transfers lifecycle ownership without adding a second charge. Active/retiring bytes remain charged until all readers/callbacks/serializers release them and non-RT disposal completes.
- Cancellation, supersession, stale-generation rejection and publication failure dispose unpublished candidates before reservation release. A published object requires a later safe-point transition and ordinary retirement; it cannot be freed by cancellation.
- Retirement capacity must be available or structural replacement must be rejected before a swap can create an unretirable object. No final destruction is performed on render.

- Rolling-source readers use generation-bound lease tokens for exact page/segment/frame ranges. Multiple readers of one page generation consume separate bounded lease records but do not duplicate the page's physical-byte or pinned-page charge; the page remains protected until the final valid reader token is released.
- The recorder writes only into separately reserved writable pages while leases are held. Lease cancellation is pending until the reader is quiescent and its owned staging is disposed; stale/duplicate releases cannot free a reused page generation.
- Every structural swap reserves a retirement credit for the displaced generation before publication. The audio thread transfers the old handle only into that reserved bounded destination; no credit means no swap. The non-RT collector releases the credit only after all reader classes quiesce and destruction/reuse completes.
- Admission, preparation, publication, retirement and persistence status have separate authorities. The coordinator reports ledger/admission outcomes; domain owners report preparation/persistence; the runtime completion path reports publication; the collector reports retirement. All completion paths are bounded and render never waits or destroys.

RES-ADM-01…18 are planned validation fixtures, not executed tests. AC-AUD-028 remains an owner gate and is not resolved by this ownership contract.

## 21. Bounded reader/producer inventory and completion capacity — 2026-11-29

See [PHASE3_BOUNDED_RETIREMENT_AND_COMPLETION_CAPACITY_PROOF.md](PHASE3_BOUNDED_RETIREMENT_AND_COMPLETION_CAPACITY_PROOF.md) for the full Standalone inventory and symbolic proof.

- Retirement-capable publication owners are loader/sample replacement, structural graph/FX updates, device/render reconfiguration, MIDI topology/reconnect, state restore, Freeze source switch and any recording or grain/voice-pool generation replacement that actually displaces a distinct object.
- Reader classes that can delay reclamation are active voices/grains/Sampler heads; in-flight render callbacks; MIDI producer callbacks and the audio MIDI consumer; Freeze/capture/copy readers; state serializers/export workers; and any loader/analysis worker that retains an already-published handle. Optional RT workers are disabled for initial R1. UI must not retain raw runtime pointers.
- One distinct old allocation/object generation consumes one retirement ticket regardless of alias count or reader count. Each independent reader/lease consumes its own bounded reader record and must release it against the exact generation.
- Define finite enforced A_d and U_d for each credit-bearing domain; reserve ticket destinations up to the unique R_max bound before publication. Also reserve S_max structural-command, P_max publication-result, J_max preparation and L_max reader/release capacity before the corresponding asynchronous boundary.
- A reader/collector stall retains the ticket and causes non-RT admission backpressure. Audio render never waits, allocates, destroys or overwrites an outstanding handoff/completion record.

The reader, callback, worker and transaction maxima are not yet evidenced. RES-ADM-19…25 remain planned only; this section does not choose a queue primitive, concurrency count or synchronization algorithm.

## 22. Standalone admission concurrency and root/child ownership — 2026-11-29

The concurrency envelope is detailed in [PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md](PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md).

- One root transaction owns the admission ID, generation, complete resource envelope and terminal completion owner. Child workers inherit that reservation; they do not open independent spendable budgets for the same payload.
- A_d counts outstanding admitted transactions through preparation, publication, active use and retirement, not only executing worker threads.
- Required overlap must be preserved: recording with Freeze/save, old sample readers during replacement, old render callbacks during device reconfiguration, and old MIDI producers/consumer during reconnect.
- The render callback never queries the ledger, waits for admission, allocates, resizes, frees or destroys. It only performs bounded ownership transfer into destinations reserved before publication.
- A superseded candidate cannot publish, but its reservation remains until its owner disposes materialized resources and all relevant readers are quiescent.
- Global Freeze is one root transaction with four layer participants at one logical boundary; AC-AUD-028 remains the owner gate for mixed preparation.

No new thread, callback, queue primitive, concurrency maximum or synchronization algorithm is selected. RES-ADM-26…35 remain planned fixtures.


## 23. Reservation permits and allocation ownership — 2026-11-29

The [Reservation-Enforced Materialization Audit](PHASE3_RESERVATION_ENFORCED_MATERIALIZATION_AUDIT.md) makes the allocation boundary explicit:

- The root transaction owner obtains admission before preparation. Child workers inherit the root reservation and request bounded sub-allocation permits; they do not open independent budgets for the same payload.
- Permit acquisition/extension, allocation, decode, migration, growth, disposal and ledger reconciliation belong to non-RT owners.
- Every project-owned allocation/growth is covered before it occurs. A post-allocation size check cannot make an overshoot safe.
- Moving growth retains the old allocation while the new block/workspace is materialized; all coexisting bytes remain charged until disposal.
- A permit denial or allocation failure aborts only the unpublished candidate. Materialized partial blocks stay charged until their owner disposes them; the active generation remains authoritative.
- Platform/library-private workspace is recorded as unknown unless bounded by evidence; it is not assumed to be zero.
- Audio render and MIDI/device callbacks never request permits, extend reservations, allocate, resize, free or wait for resource admission.

RES-MAT-01…08 are planned only. No allocator, queue, decoder or synchronization primitive is selected.


## 24. Materialization permit claim and release ownership — 2026-11-29

See [Materialization Permit Lifecycle and Idempotent Accounting Audit](PHASE3_MATERIALIZATION_PERMIT_LIFECYCLE_AND_IDEMPOTENT_ACCOUNTING_AUDIT.md) and Resource Coordinator §3.2.2.

- The non-RT coordinator issues a generation-bound single-use permit for one physical allocation identity/chunk. Child workers receive disjoint permits carved from the same root envelope; they do not share an independently spendable counter.
- The permit record, allocation/accounting record and terminal completion capacity are reserved before claim. A worker must obtain a successful claim for one attempt ID before entering the allocator.
- A lost claim/result acknowledgement is retried with the same operation identity. The same request returns its recorded state; a different attempt or conflicting payload is rejected. No worker invents a new attempt after an ambiguous result.
- While allocation is in flight or OutcomeUnknown, the full permit maximum remains charged. Cancellation is only a request; it cannot revoke a claimed permit or imply that the allocator created no block.
- A definitive no-block result returns the unused extent once. A successful result transfers the charge to a distinct allocation record. Permit completion does not release memory.
- Unpublished allocations are disposed by their non-RT owner; published allocations retire through the reserved safe-point/collector path. Final release follows reader quiescence and confirmed disposal/reuse.
- Duplicate/stale release messages are idempotent and generation-checked. Address reuse is not allocation identity. Conflicting completion data retains the conservative charge for reconciliation.
- Render and MIDI/device callbacks never issue/claim/retry/revoke permits, cancel workers, reconcile ledger state, allocate, free, wait or acknowledge disposal.

RES-MAT-09…17 are planned only. No lock/atomic primitive, queue topology, worker model, timeout or concrete token representation is selected.



## 25. Permit-record and completion ownership — 2026-11-29

The bounded permit-record proof is defined in [PHASE3_BOUNDED_PERMIT_AND_COMPLETION_RECORD_CAPACITY_PROOF.md](PHASE3_BOUNDED_PERMIT_AND_COMPLETION_RECORD_CAPACITY_PROOF.md).

- The serialized non-RT coordinator owns root, permit, idempotency, attempt and allocation-accounting record state.
- Each asynchronous worker/collector boundary receives a pre-reserved result destination before dispatch. The worker writes only its owned result; the coordinator consumes and reconciles it.
- OutcomeUnknown retains its permit, attempt, allocation reservation and completion destination. A timeout or cancellation request cannot free them.
- The non-RT coordinator/owner performs replay compaction only after all relevant producers/workers are fenced and terminal outcomes are consumed.
- The allocation record transfers from the claimed permit reservation into Candidate/Active/Retiring/DisposalPending ownership and is not reclaimed at root close.
- If any record/completion pool is full, reject/defer before dispatch or publication. No callback waits, allocates a fallback record, overwrites another result or performs ledger mutation.

RES-MAT-18…27 are planned only. No lock/atomic primitive, queue topology, worker count, replay timeout or concrete record layout is selected.


## 26. Capacity evidence, boundary enforcement and RT ownership — 2026-11-29

The [Capacity Evidence and Enforcement Matrix](PHASE3_CAPACITY_EVIDENCE_AND_ENFORCEMENT_MATRIX.md) identifies the owner and enforcement boundary for root/child admission, decoder permits, state restore, recording/Freeze leases, device callbacks, MIDI producers, voice/grain pools and retirement/completion records.

- Every capacity check and ledger mutation occurs on the owning non-RT admission/service context before the operation crosses its asynchronous or callback-activation boundary.
- Reader/lease limits are enforced before a snapshot/reader is published; callback/producer limits before registration or activation; worker/attempt/permit/completion limits before dispatch or claim; pool limits at deterministic render admission using already allocated storage.
- Audio render and MIDI/device callbacks never query the coordinator, reserve/claim a record, allocate a fallback slot, wait for admission, compact replay state, block for quiescence or free an object.
- If a limit is full, the non-RT owner rejects/defer work and retains the old generation/valid runtime. A stalled reader keeps its lease and retirement credit; it does not justify early reclamation.

A_d is the canonical admitted-root maximum. All maxima remain OPEN until their source and enforcement configuration are evidenced. RES-CAP-01…10 are planned only.


## 27. Replay compaction ownership and stale-writer fencing — 2026-11-29

See [PHASE3_REPLAY_COMPACTION_AND_GENERATION_FENCING_AUDIT.md](PHASE3_REPLAY_COMPACTION_AND_GENERATION_FENCING_AUDIT.md).

- Sequence assignment, replay lookup, payload comparison, acknowledgement, watermark advancement, epoch retirement and compaction belong to the serialized non-RT coordinator/owner.
- A worker receives an immutable operation identity and pre-reserved completion destination; it cannot mint a new identity after an ambiguous acknowledgement.
- A completion slot cannot be reused while an old writer can still touch it. Cancellation is not a worker fence, and OutcomeUnknown blocks compaction.
- A stale sequence/epoch is rejected before it can mutate a permit, allocation, byte ledger or newer generation.
- Render, MIDI and device callbacks never consult replay state, assign sequence numbers, compact, wait for acknowledgement/fencing, allocate fallback records or free.

RES-REPLAY-01…09 are planned only. No worker topology, synchronization primitive, sequence representation or capacity is selected.


## 28. Worker termination, writer fencing and completion ownership — 2026-11-29

See [PHASE3_REPLAY_NAMESPACE_CAPACITY_AND_WORKER_TERMINATION_PROOF.md](PHASE3_REPLAY_NAMESPACE_CAPACITY_AND_WORKER_TERMINATION_PROOF.md).

- A dispatched attempt receives one immutable operation/attempt identity, permit/allocation identity and pre-reserved generation-bound completion destination.
- Execution termination, side-effect closure, terminal-result publication, writer fencing and result consumption are separately tracked. Do not collapse them into one completion flag without a selected executor guarantee proving equivalence.
- Completion storage is reusable only after the exact old writer is fenced and the coordinator has consumed/reconciled the result. Producer retry closure is a further, separate prerequisite for replay compaction.
- Cancellation is a request, not termination or fencing. Timeout, visible result, result consumption, queue emptiness or generation change alone cannot prove that an old writer/continuation is gone.
- A valid fence must cover all accepted tasks and deferred callbacks for the exact attempt/epoch. Otherwise the attempt and destination remain charged/quarantined.
- Join/drain/fence work is non-RT. Audio render, MIDI and device callbacks never wait, join, cancel, allocate fallback completion storage or reclaim worker-owned state.

RES-WORK-01…10 are planned only. Executor model, synchronization primitive and capacities remain OPEN.


## 29. Standalone worker-boundary inventory and callback quiescence — 2026-11-29

The domain-by-domain inventory is maintained in [PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md](PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md).

- Treat loader/decode, optional analysis, restore/migration, save/serialization, Freeze/export copy, device-configuration preparation and retirement/disposal as separately accountable non-RT attempt classes where they can execute independently. This does not require a dedicated thread per class.
- Treat MIDI/device callbacks as producer streams and the audio callback as a real-time consumer; neither is a worker that may join, drain, cancel, wait for admission or reconcile completion.
- A device-configuration builder's task termination does not prove the old render callback is quiescent. A MIDI unregister request does not prove an old callback has returned unless the selected API guarantees it.
- Every worker attempt has a root-inherited reservation, immutable attempt identity, side-effect scope and pre-reserved completion destination. Source readers hold independent leases. Completion, reader and callback-quiescence evidence remain separate.
- Application close/shutdown seals admission and dispatch on a non-RT lifecycle path. It cannot equate process exit, cancellation or executor idleness with save success, task termination or disposal.

RES-FENCE-01…13 are planned only. Executor/API semantics and all worker/producer/reader/callback maxima remain OPEN; no implementation or test is authorized.

## 30. Executor close/drain and callback-entry quiescence — 2026-11-29

The normative evidence register is [PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md](PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md).

- Seal admission before draining. Every accepted task, nested/deferred continuation, callback registration and reader lease must already have a bounded identity and owner.
- Cancellation is cooperative. Execution termination, side-effect closure, completion-writer fencing and coordinator result consumption remain separate unless the selected executor contract proves otherwise.
- A callback generation is reclaimable only after no new invocation can enter its context and every invocation that entered earlier has returned. Generation invalidation alone is not a memory fence.
- Core Audio stop/destroy, Core MIDI disconnect/dispose, property-listener removal and AudioConverter disposal are not treated as universal in-flight drains based on the reviewed public references.
- Producer callback quiescence, audio-consumer queue drain and source-reader quiescence are independent. Old queue/configuration/sample/converter state remains charged until all applicable barriers are proven.
- Join/drain/fence work is non-RT. Audio render, MIDI and device callbacks never wait, join, cancel, drain, block for quiescence or free callback-owned context.
- A simple in-flight counter is insufficient unless the protocol also closes callback entry and proves the final zero cannot race a new invocation. No atomic layout, hazard scheme, queue primitive or executor is selected.

RES-QUIESCE-01…15 are planned only. Executor/API semantics and callback/worker/reader maxima remain OPEN.
## 31. Callback-context reclamation and dispatch-anchor lifetime — 2026-11-29

Normative proposal: [Callback Context Reclamation Protocol and Test Oracle](PHASE3_CALLBACK_CONTEXT_RECLAMATION_PROTOCOL_AND_TEST_ORACLE.md).

- Distinguish the externally registered **Dispatch Anchor** from the reclaimable **Payload Context**. A late callback may still need a live anchor to reject itself after payload admission is sealed; it must not dereference the payload without a successful generation-bound use permit.
- Callback acquire versus payload-admission seal must be linearizable: either the invocation is admitted and counted before the seal, or it is denied and performs no payload access. A zero in-flight observation while admission remains open is not stable.
- Keep anchor invocation drain, admitted payload-use drain, external no-future-entry evidence, audio-consumer drain, independent source-reader quiescence and deferred-side-effect closure as separate facts.
- Payload reclamation requires sealed admission, all admitted uses released, applicable consumer/reader obligations drained, and side effects closed/transferred. Anchor reclamation additionally requires exact external no-future-entry evidence and all anchor invocations returned.
- If the selected API cannot fence future callback entry, retain/quarantine the anchor. If anchor and payload cannot be separated safely, retain the combined object.
- Callback entry/rejection/release remains bounded and non-blocking: no wait/join/drain, allocation/free, coordinator/ledger access, or unbounded retry. Any post-seal fallback is domain-specific and must be approved before sealing.
- Callback-created asynchronous work receives its own pre-reserved child identity, completion destination and payload/reader ownership; callback return does not close the child.

RES-CTX-01…14 are planned only. No callback primitive, layout, API, fallback behavior or numeric capacity is selected; no Phase 5 test is authorized or executed.


## 32. Per-domain callback admission, seal and reclamation — 2026-11-29

Normative proposal: [Per-Domain Callback Admission and Seal Boundary Matrix](PHASE3_PER_DOMAIN_CALLBACK_ADMISSION_AND_SEAL_BOUNDARY_MATRIX.md).

- **Core Audio IOProc:** stop request, registration destruction, no-future-entry, in-flight return, audio-consumer drain and source-reader release are separate. Keep the old anchor and render generation charged until the exact applicable barriers are proven.
- **Core Audio property listener:** listener removal does not automatically drain a block already queued/executing. A queue barrier is conditional on proving no later enqueue for the exact listener generation and draining the exact registered queue.
- **Core MIDI receive:** disconnect/dispose does not prove callback return or serialization. Producer callback quiescence, in-flight return and audio-consumer queue drain are independent; no SPSC assumption is made without single-producer evidence.
- **AudioConverter:** outer decoder-worker termination does not prove active conversion-call closure. Converter, input callback context and supplied buffers remain alive until the enclosing call and all callback/source-buffer readers are closed.
- Payload admission may be sealed before source stop only if a bounded, domain-approved fallback is established. Otherwise the seal boundary remains open pending selected API semantics and product review.
- All drain, queue barrier, join, dispose and ledger work is non-RT. Callback entry/rejection/release remains bounded and non-blocking. Missing or unknown fence evidence retains/quarantines the affected anchor/payload and its capacity charge.

RES-DOMAIN-01…12 are planned only. No callback API, queue, synchronization primitive, fallback, worker model or numeric capacity is selected.


## 33. Callback failure, timeout and quarantine ownership — 2026-11-29

Normative proposal: [Callback Failure, Timeout and Quarantine Recovery State Machine](PHASE3_CALLBACK_FAILURE_TIMEOUT_AND_QUARANTINE_RECOVERY_STATE_MACHINE.md).

- Every independently reclaimable anchor, payload, queue generation, reader, worker attempt, active conversion call, allocation and completion destination retains its own generation-bound lifecycle. One failed barrier does not collapse or release the other obligations.
- A deadline expiry changes the affected pending obligation to Quarantined; it does not imply callback return, worker termination, external no-future-entry, reader/consumer drain, active-call closure or disposal.
- A quarantined identity preserves its last confirmed evidence and all unresolved charges. Late evidence is accepted only for that exact identity; conflicting, stale or duplicate results cannot affect a replacement generation.
- Recovery and any retry are non-RT and owner-controlled. Repeat a stop/dispose/worker operation only when its exact contract proves repetition safe and idempotent; no automatic retry loop or timeout-based free is allowed.
- Quarantine metadata/retention is reserved before registration, dispatch, activation or publication. If required capacity is unavailable, reject/defer before the boundary. Never allocate fallback quarantine storage, overwrite a live record or recycle its generation from Audio/MIDI/device callbacks.
- A quarantined Payload Context may retire separately only if a distinct live Dispatch Anchor can safely reject late entry and all payload-specific reader/consumer/side-effect obligations have closed. Otherwise retain the combined object.
- Shutdown seals new admission and drains each domain independently. An unresolved externally reachable anchor/context remains alive; process-exit behavior when a platform fence is unavailable remains an open lifecycle decision.
- Render, MIDI and device callbacks never wait, join, drain, retry, log unboundedly, allocate/free, reconcile the ledger or perform recovery.

RES-QUAR-01…12 are planned only. No executor, API, retry policy, timeout, fallback, status ABI or numeric capacity is selected.


## 34. Standalone shutdown dependency and ownership graph — 2026-11-29

Normative proposal: [PHASE3_STANDALONE_SHUTDOWN_DEPENDENCY_GRAPH_AND_STATUS_PROPAGATION.md](PHASE3_STANDALONE_SHUTDOWN_DEPENDENCY_GRAPH_AND_STATUS_PROPAGATION.md).

- Shutdown is coordinated on a non-RT lifecycle path. Audio render, MIDI receive and device callbacks never coordinate shutdown, wait/join/drain, allocate fallback records, access the Resource Coordinator, perform file I/O or free callback-owned state.
- Ordinary user-originated admission is sealed by generation. Pre-accepted roots/children and their deferred side effects remain owned until terminal outcome, writer fence and result consumption. Teardown-only work is allowed only from bounded pre-reserved close-scope capacity.
- Source stop, external no-future-entry, in-flight callback return, render/queue consumer drain, source-reader release, worker termination, completion-writer fencing and disposal are distinct barriers. No one status substitutes for another.
- Recording finalization publishes an exact committed-frame watermark. Save/Discard/Cancel remains an explicit persistence branch; DEC-025/042 payloads and reader leases are preserved. A save commit is not inferred from serializer completion.
- Each domain reports its own generation-bound status and unresolved obligations. The application coordinator derives aggregate disposition but cannot manufacture a fence or reader release.
- A quarantined domain blocks clean-shutdown eligibility without invalidating independent completed domains. Late evidence is accepted only for the same identity; ledger/result reconciliation is exact-once.
- If a platform callback anchor remains externally reachable, retain it and its charge. Process-exit/unload behavior remains open; no force-free or RT cleanup is allowed.

No executor, API, queue, synchronization primitive, numeric capacity, timeout or process-exit policy is selected. RES-SHUT-01…18 are planned only.


## 35. Close-scope reservation and shutdown ownership — 2026-11-29

Normative proposal: [Close-Scope Capacity Inventory and Pre-Reservation Proof](PHASE3_CLOSE_SCOPE_CAPACITY_INVENTORY_AND_PRE_RESERVATION_PROOF.md).

- The application lifecycle coordinator owns one immutable shutdown identity per closing document/runtime generation and a bounded status vector; the maximum simultaneous closing-root count remains OPEN.
- Resource Coordinator owns the admission seal, accepted-set snapshot, reservation provenance and exact-once ledger reconciliation. It does not manufacture callback fences, worker termination, reader release or disposal evidence.
- Domain owners reserve teardown obligations at their own earlier boundary: callback/anchor/quarantine before registration; reader/release before reader exposure; recorder finalization before recording; Freeze participant/snapshot capacity before preparation; Save staging/readers/jobs before Save and before shutdown seal when Save is selected; retirement before publication; disposal result before dispatch.
- Pre-seal accepted work retains its original J_d/X_d/Cw_d/replay/permit reservations. It is not re-admitted through a close-only lane.
- Close-only jobs/results use only separately pre-reserved J_close,d/C_close_done,d capacity. A lifecycle record may transfer in place into Quarantined only if its identity/lifetime safely spans both states; otherwise quarantine storage is separately reserved.
- Callbacks remain non-RT: no close-scope admission, fallback allocation, wait/join/drain, ledger access, file I/O or disposal from Audio/MIDI/device callback contexts.

RES-CLOSE-01…12 are planned only. No executor, queue, synchronization primitive, numeric maximum, timeout or process-exit behavior is selected.


## 36. Shutdown reservation manifest and pre-seal ownership — 2026-11-29

Normative proposal: [Shutdown Reservation Manifest and Pre-Seal Gate Contract](PHASE3_SHUTDOWN_RESERVATION_MANIFEST_AND_PRE_SEAL_GATE_CONTRACT.md).

- The application/document lifecycle owner supplies explicit Save/Discard/Cancel intent and the exact root generation. Resource Coordinator owns the accepted-set snapshot, reservation provenance, manifest validation and atomic ordinary-admission seal.
- Manifest control storage is covered by the existing root/control reservation before the root is active; no shutdown-time allocation is assumed. The manifest references canonical reservation IDs and does not duplicate ledger charges.
- Domain owners provide the closure inventory and terminal predicates for their own callbacks, consumers, readers, recording/Freeze, persistence, workers and disposal. Coordinator validation cannot manufacture those facts.
- Validation and SD-02 sealing share one serialized linearization point over the accepted-set and ledger revisions. A revision race requires revalidation before seal; a separate check-then-seal sequence is not safe.
- After seal, header/accepted-set/closure/reservation references are immutable. Only monotonic same-generation evidence and state transitions are accepted. Unexpected nested work remains charged/quarantined on an existing owner record and blocks clean shutdown.
- Audio/MIDI/device callbacks never build, validate, mutate or reconcile the manifest; they perform no allocation, wait, ledger access, join/drain or shutdown recovery.

RES-MAN-01…12 are planned only. No status ABI, storage layout, serialization, synchronization primitive, executor or numeric capacity is selected.

## 37. Reservation-to-ledger ownership transfer — 2026-11-29

Normative proposal: [Reservation-to-Ledger Reconciliation and Ownership Transfer Proof](PHASE3_RESERVATION_TO_LEDGER_RECONCILIATION_AND_OWNERSHIP_TRANSFER_PROOF.md).

- Resource Coordinator serializes reservation/ledger state changes on a non-RT owner. Domain owners remain authoritative for worker termination, callback no-future-entry/return, consumer drain, reader quiescence, persistence commit and disposal evidence.
- A transfer carries immutable resource/root generation, source/destination owner, reservation provenance, TransferID and ledger revision. Pointer/address reuse is not evidence of identity.
- Prepare reserves destination non-byte record and future disposal/completion capacity while the source remains authoritative. Commit changes ownership at one serialized linearization point; physical allocation bytes remain charged once.
- Distinct source/destination metadata records both consume capacity while coexisting. In-place transfer is permitted only with a proof that record lifetime and capacity class safely span both states.
- An unknown commit acknowledgement retains all unresolved record/byte charges and is reconciled with the same TransferID. No callback, render thread, MIDI producer or device callback initiates, retries, waits for or reconciles a transfer.
- Allocation bytes, reader leases, callback anchors/payloads, worker attempts/completion destinations, retirement tickets and disposal completions have independent release predicates. Root close cannot absorb or erase those obligations.
- Persistent ownership is established before root-local allocation/disposal identity is released. Quarantine preserves the last confirmed owner and all unresolved charges.

No implementation, transfer ABI, numeric capacity, crash-durability claim or synchronization primitive is selected.

## 38. Standalone domain-owner authority and transfer boundaries — 2026-11-29

Normative matrix: [Per-Domain Ownership Transfer and Persistent Resource Lifecycle Matrix](PHASE3_PER_DOMAIN_OWNERSHIP_TRANSFER_AND_PERSISTENT_RESOURCE_LIFECYCLE_MATRIX.md).

- The Resource Coordinator owns serialized ledger mutation; it does not own the truth of domain completion. Sample/recording/Freeze, Save/Restore, device/render, MIDI producer/consumer and persistent-store owners publish their own evidence.
- Ownership changes use Prepare → Validate → serialized Commit → Acknowledge/Reconcile with one TransferID. Before Commit the source remains authoritative; after Commit the destination is authoritative, while old metadata can remain charged until its own references end.
- Render callbacks, MIDI receive blocks and device callbacks never initiate or reconcile a transfer and never access the coordinator ledger. They cannot allocate, wait, join, drain, free or perform persistence.
- Worker termination, writer fence, callback external no-future-entry, in-flight callback return, reader quiescence, queue consumer drain, file commit, retirement eligibility and disposal completion are distinct evidence classes.
- A candidate failure preserves the current runtime/source file. A superseded candidate remains charged until its worker/reader side effects close and disposal completes.
- Persistent ownership of a kept recording, Freeze payload or project asset is committed before root-local capacity is released. External library references remain references until Collect creates and verifies a distinct copy.
- No owner transfer may collapse the separate physical-byte, reader-lease, callback-anchor, producer-queue, worker/completion, retirement, disposal or quarantine capacities.
- No synchronization primitive, executor, owner ABI, numeric maximum or crash-recovery semantics is selected.

## 39. Cross-domain wait-for and progress invariants — 2026-11-29

Normative analysis: [Cross-Domain Wait-For Ordering and Deadlock Analysis](PHASE3_CROSS_DOMAIN_WAIT_FOR_ORDERING_AND_DEADLOCK_ANALYSIS.md).

- Prerequisite dependencies are not synchronous waits. Every cross-domain wait must identify the actor, execution context and resources retained while waiting; implementation review must inspect wait-for strongly connected components and bounded-pool capacity deadlock separately.
- Never retain coordinator serialization, a worker slot, completion destination, reader lease, queue slot, callback anchor or retirement record while waiting for an operation whose progress requires that same resource to be released.
- No audio/render, MIDI receive or device callback waits, joins, drains, allocates fallback completion storage or calls the coordinator synchronously.
- A worker does not block an occupied bounded executor slot waiting for child work on the same exhausted pool. Completion destinations and all materialization/retirement/failure paths are reserved before dispatch or publication.
- Save captures a stable committed generation while recording may continue; Freeze uses its reserved source snapshot/lease while recording continues independently; independent readers release their own leases. No cross-domain stop is invented.
- Device callback fences, MIDI producer return, audio-consumer drain, worker termination, writer fencing, reader quiescence, file commit and disposal remain separate evidence. One domain cannot wait while holding a resource needed to produce another domain's evidence.
- Shutdown uses the existing pre-seal manifest and reserved close-scope lane. After seal, no ordinary admission/extension is assumed; missing capacity fails closed and unresolved work remains quarantined.
- RES-WFG-01…16 are planned only. No lock order, executor, scheduler fairness, numeric maximum or liveness claim is selected; AC-AUD-028 and multiple-open-document policy remain open.

## 40. Bounded completion channels, status propagation and starvation — 2026-11-29

Normative proposal: [Bounded Completion Channels, Status Propagation and Starvation Analysis](PHASE3_BOUNDED_COMPLETION_CHANNELS_STATUS_PROPAGATION_AND_STARVATION_ANALYSIS.md).

- Terminal outcomes are immutable, exact-identity records; domain status is a revisioned projection; coordinator reconciliation is a separate exact-once ledger fact; diagnostics are non-authoritative and may be lossy.
- Every accepted attempt reserves terminal, writer/replay, status/lifecycle, reconciliation and failure-retention destinations before dispatch/activation. Terminal results are never coalesced; only a newer status snapshot for the same immutable identity may replace an older snapshot.
- Terminal consumption and writer fencing may arrive in either order. The destination remains charged until both required facts are established; neither result visibility nor writer fence alone permits reuse.
- Status facets keep execution, side-effect closure, terminal publication/consumption, writer fence, readers/consumers, persistence, ledger reconciliation and retention separate. A revision gap requires an authoritative non-RT snapshot; UI polling is not a correctness condition.
- Capacity exhaustion rejects new work before its boundary. An unexpected post-acceptance destination failure is an invariant violation: retain/quarantine the exact identity, never overwrite, allocate fallback or release on timeout.
- A bounded service/fairness argument is distinct from reservation safety. No domain may starve another domain's finite accepted terminal/reconciliation work; status traffic cannot consume terminal/control reservations. The selected scheduler/fairness policy and numeric maxima remain OPEN.
- Real-time callbacks do not allocate, wait, retry, log, touch the coordinator or create completion storage; only explicitly pre-reserved non-blocking evidence may cross their boundary.

RES-COMP-01…16 are planned fixtures only. No queue, executor, scheduler, fairness policy, synchronization primitive, numeric capacity or liveness claim is selected.

## 41. Completion-record slot ownership and shared-pool transfer — 2026-11-30

Normative proposal: [Completion Record Lifetime Coexistence and Shared-Pool Transfer Proof](PHASE3_COMPLETION_RECORD_LIFETIME_COEXISTENCE_AND_SHARED_POOL_TRANSFER_PROOF.md).

- Logical obligations and physical slots have separate identities. Slot reuse requires a new non-aliasing SlotGeneration; an address or index is not a lifetime token.
- Composite records require disjoint fields and field-level writer/consumer ownership. A producer may not overwrite another live fact merely because both facts share a root or operation ID.
- In-place transfer is allowed only after the prior consumer has relinquished the old representation, all old writers are fenced, retry closure is proved or a replay tombstone is retained, and the new role was reserved before the boundary.
- A worker execution slot may be released on exact execution-termination evidence while its Cw destination remains retained. Result publication does not prove worker fencing.
- Callback anchor, payload, source-reader lease and audio-consumer drain remain distinct where their lifetimes differ. RT callbacks do not allocate, wait, acquire coordinator serialization, or perform record-pool fallback.
- If a composite/transfer memory-order or field-ownership proof is unavailable, reserve separate slots and fail closed on saturation.

RES-COEX-01…18 are planned only. No lock-free algorithm, atomic ordering, queue topology, slot ABI or numeric maximum is selected.

## 42. Global reservation-vector ownership and feasible-state admission — 2026-11-30

Normative proof: [Feasible-State Capacity Enumeration and Global Reservation Vector Proof](PHASE3_FEASIBLE_STATE_CAPACITY_ENUMERATION_AND_GLOBAL_RESERVATION_VECTOR_PROOF.md).

- One serialized non-RT Resource Coordinator owns the global vector and its ledger revision. Domain owners own their payloads, reader/producer lifetimes, terminal semantics and exact release evidence.
- Root admission expands only the feasible overlap set. Child operations inherit the root reservation unless they create a distinct allocation or non-byte capacity claim; they do not reserve the same headroom a second time.
- Physical bytes are deduplicated by ResourceID/allocation generation. Independent reader leases, producer streams, callback anchors, queue slots, worker attempts, completion/replay records, retirement and disposal identities remain separate dimensions unless an exact composite/in-place proof applies.
- A shared pool is sized against maximum simultaneous occupied slots over feasible states, not the sum of mutually exclusive isolated maxima and not the largest isolated class maximum.
- All dimensions are reserved atomically before their boundary. If any dimension is full/unknown, reject before dispatch/materialization/activation/publication; no partial charge, cross-domain pool theft or fallback allocation.
- Coordinator serialization is never held while waiting for workers, callbacks, readers, consumers, platform APIs, file I/O or disposal. Real-time callbacks do not compute, mutate or wait on the vector.
- Q-T16 opaque workspace, callback/producer maxima, executor fences and service fairness remain evidence gates. No liveness or process-memory-bound claim is made.

RES-GVEC-01…18 are planned only; no lock-free algorithm, executor, queue topology, numeric capacity or gate closure is selected.


## 43. Pre-boundary admission, local enforcement and RT prohibition — 2026-11-30

Normative crosswalk: [Pre-Boundary Enforcement Contract Audit](PHASE3_PRE_BOUNDARY_ENFORCEMENT_CONTRACT_AUDIT.md).

- Non-RT owners classify and validate an operation, reserve the complete global vector, reserve bounded local destinations, then materialize/dispatch/register/publish. No side effect may create an unrepresented obligation.
- The Resource Coordinator owns shared ledger serialization; domain owners own the exact local admission check at the boundary. Neither may substitute for the other's authority.
- Audio/render admission checks only already prepared fixed-pool/generation capacity. MIDI/device callbacks use only pre-reserved queue/anchor/use capacity. They never call the coordinator, allocate fallback records, block, wait, log, join, drain or free.
- Reader leases precede range/pointer exposure; producer queue/anchor reservations precede callback enable; worker/job/attempt/result/writer-fence reservations precede dispatch; command/publication/retirement reservations precede enqueue/swap; disposal result/persistent identity precedes dispatch.
- A missing or unknown capacity dimension rejects before the boundary. An unexpected post-acceptance destination failure retains the exact record and charge in quarantine; timeout, queue-empty or cancellation is not release evidence.
- Writer fencing, worker termination, external callback no-future-entry, in-flight callback return, consumer drain, source-reader quiescence, persistence commit and disposal completion remain independent.

RES-PRE-01…14 are planned only. No executor, lock order, atomic primitive, callback algorithm, numeric maximum or liveness guarantee is selected.

## 44. Cross-domain identity and generation ownership — 2026-11-30

Normative crosswalk: [Cross-Domain Reservation Identity Propagation Audit](PHASE3_CROSS_DOMAIN_RESERVATION_IDENTITY_PROPAGATION_AUDIT.md).

- Every asynchronous child carries its canonical operation identity and exact RootID/RootGeneration; retries preserve the original tuple and payload digest.
- A worker receives one immutable AttemptID/WorkerSlotGeneration, its side-effect scope, optional permit/allocation identity, and one pre-reserved CompletionDestinationID/DestinationGeneration plus WriterGeneration. It cannot redirect writes to a later destination generation.
- Execution termination, side-effect closure, terminal-result publication, writer fencing, result consumption and producer retry closure remain independent facts.
- A reader carries its own LeaseID/ReaderGeneration and exact source/page generations. Reader completion cannot release a different lease or a reused page.
- MIDI producer epoch, queue-set generation, device callback registration generation, stable anchor and payload generation are separate; incrementing one does not fence the others.
- Resource publication preserves ResourceID/ResourceGeneration while changing lifecycle ownership. Retirement tickets and disposal operations bind to that exact generation.
- A root may relinquish only root-local records after all surviving resource/worker/lease/callback obligations have been reconciled or transferred with the same TransferID and persistent identity.
- Shutdown manifest entries are references to accepted canonical identities, not alternate owners or replacement IDs.

No pointer, queue index, endpoint label, timeout or generic “done” bit is a generation fence. RES-IDP-01…18 are planned only; no executor or platform fence is selected.


## 45. Generation rollover, stale work and independent quiescence — 2026-11-30

Normative crosswalk: [Generation Rollover and Stale-Message Rejection Proof](PHASE3_GENERATION_ROLLOVER_AND_STALE_MESSAGE_REJECTION_PROOF.md).

- Successor reservation/preparation precedes activation; one namespace-specific linearization point changes authority. Preparation, generation increment and publication intent are not activation evidence.
- New operations from a retired generation are rejected before side effects. Late reports from already accepted work may close only their original operation/destination/attempt; they cannot mutate successor state.
- Root, producer, worker-slot, writer, completion-destination, resource/page, reader, runtime/render, registration/payload, queue-set and shutdown generations remain independent.
- Admission seal, producer no-future-entry, in-flight callback return, consumer drain, worker termination, side-effect closure, WriterFenced, ResultConsumed/Reconciled, ProducerRetryClosed, reader quiescence and disposal completion are separate facts.
- Old destination/page/queue/anchor/payload/resource storage remains owned and charged until every applicable fence is proven. No address/slot reuse or generic Done bit substitutes for identity validation.
- Callback generation checks are local and bounded. Stale callbacks are denied before payload dereference; callbacks admitted before a seal complete against the old context. No callback waits for coordinator or non-RT cleanup.
- Sequence/epoch wrap and reuse are forbidden; a namespace that cannot issue a unique successor fails closed. Concrete width and rollover implementation remain open.

RES-GEN-01…16 are planned only. No executor, synchronization primitive, callback algorithm, platform fence or liveness claim is selected.

## 46. Per-namespace linearization and physical-reuse ownership — 2026-11-30
The [Per-Namespace Rollover Linearization and Reuse-Gate Matrix](PHASE3_PER_NAMESPACE_ROLLOVER_LINEARIZATION_AND_REUSE_GATE_MATRIX.md) assigns authority and reuse to the owning execution domain rather than a global generation counter.

- Root/document and replay/producer admission changes are serialized by their owning non-RT lifecycle/admission gates.
- Worker-slot assignment is committed before execution; reassignment waits for execution termination, side-effect closure, exact writer fencing and result reconciliation/consumption.
- Completion destination and writer capability are separate identities. Result visibility, task completion or timeout does not permit destination reuse.
- Runtime/render activation occurs at the owning audio safe-point; old render storage remains retained until consumer and voice/grain references are gone.
- Callback local admission seal/activation is distinct from platform no-future-entry and in-flight callback return. Callback code performs only pre-admitted bounded checks and never waits, allocates, frees, logs or calls the coordinator.
- MIDI QueueSetGeneration changes at the ingress/routing authority gate; old producer callback and consumer-drain evidence remain separate.
- Shutdown validate-and-seal and persistent ownership transfer are non-RT serialized commits. They do not release unresolved callbacks, readers, writers or disposal obligations.

No primitive, memory order, executor topology, callback API guarantee or liveness bound is selected. RES-RLG-01…18 are planned only.


## 47. Cross-namespace transaction execution and partial-recovery ownership — 2026-11-30

Normative companion: [Cross-Namespace Transaction Commit, Partial Activation & Recovery Proof](PHASE3_CROSS_NAMESPACE_TRANSACTION_COMMIT_AND_PARTIAL_ACTIVATION_RECOVERY_PROOF.md).

- Transaction preparation and participant commits are non-real-time owner operations. The Resource Coordinator serializes ledger admission/reconciliation but does not hold its serialization resource while waiting for workers, callbacks, readers, platform APIs, file I/O or participant completion.
- Each participant owns its candidate until its own commit linearizes. A transaction aggregate cannot transfer every candidate or predecessor allocation by implication.
- Participant completion carries exact TransactionID/ParticipantID, namespace generation, attempt/writer identity and pre-reserved destination. Duplicate reports are idempotent; stale or conflicting reports cannot overwrite a successor or a prior authoritative receipt.
- For dependency-ordered commits, a dependent participant is not activated until every declared prerequisite has a valid commit receipt. After partial activation, committed owners retain their state; recovery is forward-only, separately reserved compensation, or quarantine.
- A timeout/lost acknowledgement is OutcomeUnknown. The same identities remain retained; no worker slot, completion destination, callback anchor, queue, reader lease or candidate memory is reused on elapsed time alone.
- Audio/device/MIDI callbacks never wait for the transaction, coordinator, worker or another namespace. They observe only pre-published bounded state; callback admission, producer return, consumer drain and reader quiescence remain independent.
- Shutdown accounts every accepted transaction and participant. Safe independent drains may continue, but no clean-shutdown eligibility is inferred while any applicable participant remains pending, OutcomeUnknown or quarantined.

No executor, scheduling topology, lock, atomic primitive, compensation algorithm or liveness bound is selected. RES-XACT-01…18 are planned only.

## 48. Cross-domain transaction dependency and failure-cut ownership — 2026-11-30

Normative companion: [Cross-Domain Transaction Dependency Graph and Failure-Cut Analysis](PHASE3_CROSS_DOMAIN_TRANSACTION_DEPENDENCY_GRAPH_AND_FAILURE_CUT_ANALYSIS.md).

- Prerequisite DAG edges, synchronous wait-for edges, ownership/retention edges and completion-delivery edges are different relations; a failure cut is not automatically a deadlock.
- The transaction owner freezes the participant/dependency set and class at admission. Each semantic owner retains its own commit point and resource lifecycle; the Resource Coordinator remains the shared reservation/ledger authority only.
- A failed participant blocks its declared dependent closure. Unrelated work may proceed only where both resource ownership and authority dependencies are proven disjoint.
- Before first visibility, all candidate/predecessor coexistence, terminal/reconciliation, abort/disposal, quarantine and policy-required recovery capacity is reserved. No failure path allocates an unbounded record.
- After partial Class C activation, committed participants remain authoritative. Forward recovery must be declared; compensation is a separately admitted operation; otherwise the affected closure remains quarantined.
- OutcomeUnknown retains the same transaction, participant, external-effect and generation identities. Timeout or cancellation does not close a writer, callback, producer, reader or consumer obligation.
- Callback and render contexts never traverse the DAG, synchronously wait for participants, acquire coordinator serialization, allocate, free, log, reconcile or compensate.
- Shutdown accounts the exact participant vector; unresolved/OutcomeUnknown/quarantined obligations prevent clean status while safe independent drains may continue.

No executor, scheduler, lock order, atomic primitive, compensation policy or liveness bound is selected. RES-CUT-01…18 are planned only.

 
## 49. Failure-cut recovery ownership and evidence provenance — 2026-11-30

Normative companion: [Failure-Cut Evidence Provenance and Recovery-Capacity Matrix](PHASE3_FAILURE_CUT_EVIDENCE_PROVENANCE_AND_RECOVERY_CAPACITY_MATRIX.md).

- The transaction owner freezes source provenance, participant/dependency set, generations, expected domain/ledger revisions, reservation identity, terminal destination and post-cut disposition before dispatch.
- Domain owners supply prepare/commit/fence/release evidence; the Resource Coordinator alone reconciles the shared ledger. Status cannot substitute for an owner receipt.
- FC-1/FC-2 cleanup waits for exact writer/reader/consumer evidence. FC-3 preserves committed authority and blocks dependent closure. FC-4 retains same identities/charges. FC-5 retains old anchors/payloads/pages/queues until independent fences. FC-6 withholds clean status while accepted obligations remain unresolved.
- Audio/device/MIDI callback contexts never allocate recovery metadata, reserve capacity, traverse the graph, wait, compensate, reconcile or release memory.
- Timeout is not reclamation evidence. Quarantine preserves ownership/capacity and is not successful completion.

RES-FCE-01…16 are planned only. No scheduler, primitive, executor topology, liveness bound or recovery implementation is selected.

## 50. Per-operation failure-cut and incremental recovery-vector ownership — 2026-11-30

Normative companion: [Per-Operation Failure-Cut Reachability and Incremental Recovery-Vector Audit](PHASE3_PER_OPERATION_FAILURE_CUT_REACHABILITY_AND_INCREMENTAL_RECOVERY_VECTOR_AUDIT.md).

- The operation owner freezes the transaction class, participant set, generation/revision tuple and recovery disposition before the first irreversible boundary. Domain owners retain semantic commit, fence and release authority; the Resource Coordinator remains the sole shared-ledger authority.
- Restore remains a Class A single runtime publication; Save remains Class D with its durable commit semantics gated by Q-T15; device, MIDI and recording retain their Class C participant/ownership boundaries; Global Freeze remains Class B and owner-gated; shutdown is an accepted-set close graph; persistent transfer is a durable ownership handoff.
- Incremental recovery capacity is identity-aware. A ResourceID/allocation generation is charged once; independent reader leases, worker attempts, terminal destinations, callback/producer anchors, queue slots, retirement tickets and disposal identities remain separate.
- Child jobs and attempts inherit the already admitted root envelope. They may not independently spend the same global headroom. Any extension is admitted atomically before further materialization.
- After a cut, callbacks never allocate recovery records, acquire coordinator serialization, traverse a dependency graph, wait, reconcile or compensate. They observe bounded pre-published state only.
- Writer closure, producer callback return, callback no-future-entry, audio/queue consumer drain, reader quiescence, result reconciliation and disposal completion remain independent predicates.
- Shutdown manifests reference existing canonical reservations; unresolved accepted obligations prevent clean status. Partial drains are not partial activation and do not authorize cross-owner release.

RES-OPFC-01…18 are planned only. No executor, scheduler, synchronization primitive, recovery algorithm, finite capacity or liveness guarantee is selected.


## 51. Feasible-state × failure-cut cross-domain ownership — 2026-11-30

Normative companion: [Feasible-State × Failure-Cut Cross-Product Coverage Audit](PHASE3_FEASIBLE_STATE_FAILURE_CUT_CROSS_PRODUCT_COVERAGE_AUDIT.md).

- A state/cut transition never transfers semantic ownership merely because another domain reached Prepare, Commit, timeout or a terminal status. Each domain retains its own authority, generation and release predicate.
- The Resource Coordinator remains the sole serialized non-RT shared-ledger authority. It evaluates the identity union for the whole feasible-state bundle; callbacks never synchronously request admission or mutate the ledger.
- Device callback anchors/in-flight returns and MIDI producer anchors/consumer drain are separate. Reader leases, pinned pages and writable-page headroom are separate. Worker execution termination, side-effect closure, writer fencing and result consumption remain separate.
- On cross-domain partial activation, committed participants remain authoritative and dependent closure remains blocked. Recovery is pre-reserved forward recovery, separately admitted compensation or quarantine; no callback performs recovery work.
- Shutdown captures the exact accepted transaction/participant set and references existing reservations. Unresolved fences, leases, writers, consumers, reconciliation or disposal prevent clean status.
- RES-FSC-01…18 are planned only. They add no scheduler, lock, atomic primitive, executor topology or liveness guarantee.

DEC-043 remains Standalone-first; AU/VST3 host-specific engineering remains deferred. No Phase 5 execution is authorized.

## 52. Conditional-cell activation, callback ownership and evidence gates — 2026-11-30

The [Conditional Cell Prerequisite and Evidence-Gate Matrix](PHASE3_CONDITIONAL_CELL_PREREQUISITE_AND_EVIDENCE_GATE_MATRIX.md) is the activation contract for the 39 conditional state/cut subcases.

- A C-cell test may be instantiated only after its overlap, accepted participant set, revision race or ambiguous-result precondition is explicitly present.
- Model fault injection must preserve canonical operation/participant/resource IDs and generations. A synthetic OutcomeUnknown does not imply an OS callback, writer or durable file actually committed.
- Device/MIDI producer anchors, in-flight callback returns, audio-consumer drain, source-reader leases and worker termination remain separate ownership obligations. Q-T17 evidence is required before claiming a platform fence.
- Save/Restore/Collect/persistent transfer outcomes require Q-T15 evidence; decoder-private workspace and active-call closure require Q-T16; finite queue/reader/worker/callback/retirement maxima require Q-T07.
- For FS-09 Global Freeze, retain all four participant identities and aggregate state, but do not publish or test a policy-dependent mixed result until AC-AUD-028 is resolved.
- Missing prerequisites are Not Applicable, not Passed. No conditional key changes and no Phase 5 execution is authorized.


## 53. Conditional claim-owner receipts and independent release predicates — 2026-11-30

Normative crosswalk: [Conditional Claim Oracle Ownership and Release-Predicate Crosswalk](PHASE3_CONDITIONAL_CLAIM_ORACLE_OWNERSHIP_AND_RELEASE_PREDICATE_CROSSWALK.md).

- The operation/transaction owner freezes the participant set; each semantic domain owner supplies its own state, commit, fence and release receipt. The Resource Coordinator remains ledger authority only.
- Candidate/worker, writer, completion destination, reader lease, callback anchor, callback payload, MIDI producer/queue, audio consumer, durable destination, quarantine and persistent disposal lifetimes remain independent.
- Release is identity- and generation-specific. Completion destination requires WriterFenced plus ResultConsumed/Reconciled; replay storage separately requires retry closure/contiguous watermark. Callback anchor requires external no-future-entry plus invocation return; payload additionally requires admitted-use and consumer/reader closure.
- Reader lease release does not release backing physical bytes while the allocation remains owned. Pinned-page, writable-page, lease-record and physical-byte dimensions remain distinct.
- Quarantine is released only by the original obligation owner's exact closure evidence; capacity pressure, timeout, queue-empty or test teardown cannot release it.
- No executor, synchronization primitive, callback API guarantee, numeric maximum or implementation is selected. All fixtures remain planned only.


## 54. Evidence artifacts for thread, callback and reclamation claims — 2026-11-30

Normative index: [Claim Evidence Artifact Manifest](PHASE3_CLAIM_EVIDENCE_ARTIFACT_MANIFEST_AND_CLOSURE_CHECKLIST.md).

- Worker claims pin executor/API version, attempt identity, side-effect scope, terminal producer, writer fence, result consumer and retry closure.
- Callback reclamation claims pin RegistrationID/Generation, external no-future-entry, all admitted invocation returns, payload-use drain, audio-consumer drain, source-reader quiescence and non-RT disposal.
- Anchor, payload, producer queue, completion destination, reader lease and physical allocation remain separate lifetimes/capacity dimensions. A zero counter before admission is sealed, stop/unregister or queue-empty is not a reuse proof.
- Evidence pins source/API/OS/SDK and owner receipt; unknown fences retain the old identity and charge/quarantine.
- EVID creates no executor, synchronization primitive, atomic layout, callback algorithm or numeric maximum.

No implementation, test or readiness closure is authorized.


## 55. Evidence source authority and revision pinning for ownership fences — 2026-11-30

Normative source map: [Evidence Artifact Source, Authority & Revision Crosswalk](PHASE3_EVIDENCE_ARTIFACT_SOURCE_AUTHORITY_AND_REVISION_CROSSWALK.md).

- Each ownership/fence claim pins the current repository source commit/blob SHA and, for external APIs, the exact symbol, OS/SDK, source capture and documented scope.
- Stop, unregister, disconnect, dispose, cancellation, queue barriers and generation rollover remain distinct from external no-future-entry, in-flight invocation return, consumer drain, reader quiescence, writer fencing, result reconciliation and retry closure.
- A platform source that documents only stop/unregister/dispose is insufficient to claim E-A callback drain. Unknown obligations retain their original identity and capacity/quarantine charge.
- Source identity does not replace authority: domain owners provide semantic receipts; the Resource Coordinator supplies shared-ledger reconciliation; platform evidence supplies only documented API semantics.
- No callback primitive, atomic layout, executor, synchronization algorithm, numeric maximum or implementation is selected.

No implementation, test or readiness closure is authorized.


## 56. Global vector component ownership and release separation — 2026-11-30

Normative audit: [Global Vector Component Completeness and No-Double-Count Audit](PHASE3_GLOBAL_VECTOR_COMPONENT_COMPLETENESS_AND_NO_DOUBLE_COUNT_AUDIT.md).

- The complete vector is a non-RT admission/ledger model. No callback, audio consumer, MIDI receive callback or real-time render path computes it, waits for the coordinator, allocates fallback records or frees storage.
- The Resource Coordinator owns atomic shared-ledger admission and exact identity reconciliation only. Domain owners retain authority for terminal outcome, writer fencing, reader quiescence, callback/producer closure, consumer drain, persistence and disposal receipts.
- S/P/J, W/X/Cw, PM/I/G/A_live, Cmat/Cext/Ccancel/D, R_max/RetireDoneSlots and N/L remain distinct whenever their lifetimes coexist. Reuse requires the exact slot-generation transfer and release proof; timeout, queue-empty, cancellation or status advancement is not a substitute.
- Status/quarantine/close-scope and persistent outliving-root identities remain retained until their own owner-provided closure or transfer evidence. A root generation change does not release old obligations.
- Backing bytes for all metadata are charged once in B_known; B_opaque remains an unresolved external evidence component. No finite maxima or liveness/fairness claim is added.
