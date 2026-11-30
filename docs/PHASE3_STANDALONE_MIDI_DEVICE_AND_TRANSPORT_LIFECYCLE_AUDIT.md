# Phase 3 Standalone MIDI Device, Clock and Transport Lifecycle Audit

**Version:** 0.3 — producer queue memory admission clarified (2026-11-29)  
**Status:** Architecture proposal and acceptance design only. No MIDI API, framework, device policy, timing tolerance, numeric capacity or implementation is approved. No hardware test executed.  
**Authority:** DEC-016/019/021/033/034/038/039/043; GS-MID-001…003/005…008; GS-SEQ-001…005/008…012; companion MIDI, Live Performance, Threading/Ownership, Interface Contracts and Standalone lifecycle specifications.

## 1. Purpose and active scope

DEC-043 makes the macOS Standalone application the only active engineering target until the owner-approved Standalone readiness gate. This audit defines the device and transport lifecycle for:
- class-compliant MIDI controller discovery, selection, connection and loss/reconnect;
- MIDI event ingress into the four-layer instrument and central sequencer;
- Standalone MIDI Clock ingress and clock-loss handling;
- arbitration among Internal BPM, external MIDI Clock and Ableton Link;
- controller-only live operation and its separation from one-time setup.

AU/VST3 host MIDI delivery, host transport callbacks, plugin MIDI output and host-specific MIDI/transport behavior remain deferred. This document does not select Core MIDI, Core Audio, JUCE or another framework.

## 2. Approved product behavior — not reopened here

| Authority | Product behavior preserved |
|---|---|
| DEC-016 / GS-MID-008 | Essential live-performance operations must be usable from a generic MIDI controller without keyboard/mouse |
| DEC-019 / GS-SEQ-001…005 | One central sequencer controls all four layers; shared transport; R1 synchronization includes Internal BPM, external MIDI Clock, Ableton Link and host transport in their applicable contexts |
| DEC-021 | Generic class-compliant MIDI controller is the R1 baseline; no named-controller template or MIDI feedback requirement |
| DEC-034 | If layers share a MIDI receive channel, all matching layers receive the event |
| DEC-038 | MPE per-note pitch bend range is 48 semitones |
| DEC-039 | MIDI Clock Start resets transport to start; Continue resumes; Stop halts at current position; after two expected beat intervals without pulses, clock-dependent progression stops at current position; Song Position Pointer is ignored in R1 |
| DEC-043 | Only Standalone device/clock work is active; plugin-host adapter work is deferred |

## 3. Ownership and lifecycle boundaries

| Domain | Owns | Must not own |
|---|---|---|
| MIDI device service | Enumerated endpoint identities, connection generation, user-selected endpoint, endpoint capabilities/status | Sequencer position or DSP state |
| MIDI ingress adapter | Converts platform packets to bounded engine-owned events with timestamps and source-local order | UI mapping state or transport authority |
| MIDI router | Channel filtering, MPE association, CC/NRPN parsing, Program Change and controller mapping dispatch | Device enumeration or clock master arbitration |
| Clock-source coordinator | Selected clock authority, source generation, lock/loss status and transition requests | Independent sequencer advancement |
| Transport authority | One canonical transport state and timeline for all four layers | Platform device discovery or UI rendering |
| Sequencer | Consumes canonical transport ticks/position and schedules central events | Creating a competing clock or per-layer transport |
| UI/controller mapping service | User-visible connection, mapping and source-selection controls | Direct mutation of audio-thread-owned structures |

All platform callbacks are adapters. They copy/translate data into bounded owned storage and publish status through non-RT snapshots. No device callback performs UI work, disk I/O, blocking waits or unbounded allocation.

## 4. MIDI endpoint lifecycle

Proposed endpoint states:
- `NoEndpointSelected`
- `EndpointSelected`
- `Connecting`
- `Connected`
- `Unavailable`
- `ReconnectingCandidate`
- `Disconnecting`
- `ConnectionFailed`

### 4.1 Device identity and selection

- Distinguish a physical endpoint's stable platform identity from its display name. Names can be duplicated or changed; they are not sufficient identity.
- Persist the user's selected endpoint identity as an application preference, not project musical content.
- On launch, resolve the saved identity against currently enumerated endpoints. If absent, report unavailable and leave the instrument usable without external MIDI.
- Do not silently select a different controller or MIDI clock source because the preferred endpoint disappeared.
- If the same endpoint returns with a new platform connection instance, treat it as a new connection generation and revalidate capabilities before accepting events.
- If multiple endpoints share a display name, present enough distinguishing information for explicit user selection; do not guess.
- MIDI input device choice and MIDI Clock source choice are related but distinct settings. A controller may send notes/CC without being the selected clock master, and the selected clock endpoint may be used only for clock/transport.

### 4.2 Disconnect and reconnect

On disconnect:
1. Invalidate the endpoint connection generation immediately.
2. Reject late packets/completions tagged with the previous generation.
3. Stop accepting new events from the lost endpoint.
4. Preserve patch, sequencer pattern, mappings, transport position and project state.
5. Resolve active notes originating from that endpoint safely: issue bounded note-release/all-sound-off cleanup according to the event ownership model; never leave stuck notes because their Note Off can no longer arrive.
6. If the endpoint is the selected MIDI Clock source, run the DEC-039 clock-loss path; do not free-run or switch to another source automatically.
7. Expose unavailable status and an explicit reconnect/select action.

On reconnect:
1. Re-enumerate and match the selected endpoint identity, not display name alone.
2. Establish a new connection generation.
3. Revalidate endpoint capabilities and event format.
4. Reset per-connection parser state (incomplete 14-bit CC pair, NRPN selector/data sequence, MPE note/member-channel tracking, running-status parser state if applicable).
5. Do not synthesize missing Note On, Note Off, CC, NRPN or clock events from the disconnected interval.
6. Resume controller ingress only for the newly active generation. If it is also the selected clock source, clock lock must be reacquired from fresh valid pulses; no implicit phase jump is permitted.

Exact active-note cleanup choice (normal release versus immediate All Sound Off) is a product/UX detail requiring explicit acceptance; the safe invariant is that notes cannot remain indefinitely stuck. No device loss may reset unrelated layers or clear project state.

## 5. MIDI event ingress and boundedness

### 5.1 Normalized event envelope

Each event entering the shared engine-owned MIDI domain carries:
- event kind and validated payload;
- source endpoint identity and connection generation;
- MIDI channel and, where applicable, MPE zone/member/note identity;
- monotonic capture timestamp or normalized render-time timestamp;
- source-local sequence number preserving packet order;
- validated block-relative sample offset when assigned to a render block;
- explicit origin (physical MIDI input, internal sequencer, or other declared source).

Do not retain platform packet pointers or endpoint callback memory after the callback returns. Events with stale connection generations are rejected and counted.

### 5.2 Parser state

- 7-bit CC, paired 14-bit CC and NRPN parser state is scoped to the source endpoint and channel as appropriate.
- Incomplete 14-bit pairs and partial NRPN sequences are never applied as complete parameter values.
- Endpoint loss/reconnect invalidates incomplete parser state; fragments must not be combined across connection generations.
- NRPN timeout/termination and 7-bit/14-bit precedence remain implementation details requiring bounded parser rules and Phase 5 acceptance. No timeout value is invented here.
- Program Change follows DEC-033: recall only an explicitly assigned slot in the active performance bank; unmapped values are ignored and never select an arbitrary library item.
- All Notes Off, All Sound Off and Reset Controllers follow GS-MID-006. Panic/All Sound Off must retain the reserved bounded delivery path in the threading contract.

### 5.3 Queue and overload policy

- MIDI ingress has a bounded producer/consumer topology and fixed preallocated capacity.
- Preserve source-local event order. Cross-source same-offset order uses the deterministic tie-break contract in Threading/Ownership §6.1; never depend on thread arrival race.
- Note events must not be silently dropped. Overflow increments observable counters and invokes a defined recovery path that prevents stuck notes; panic cannot be starved by ordinary events.
- Continuous CC/parameter updates may be coalesced only where the mapping semantics permit it; note, transport and Program Change events are not treated as interchangeable latest-value updates.
- Device callbacks never wait for the audio thread and the audio thread never waits for device callbacks.
- Capacities, maximum event burst and overflow thresholds remain open pending measurement; no numeric capacity is selected.

#### 5.3.1 Producer topology and queue selection

The phrase “MIDI ingress” is a logical domain, not a single-producer guarantee. The number of concurrently active controller endpoints and the endpoint-role merge policy remain open; this section does not decide either product behavior.

- Define a producer stream as one callback execution context proven to be serialized with respect to itself. Do not assume that one endpoint equals one producer unless the selected API guarantees serialized callbacks for that endpoint.
- Use a preallocated bounded SPSC queue for a producer stream only when the API contract or adapter proves one producer and the audio thread is the sole consumer.
- Give independently concurrent endpoint callback streams separate SPSC queues. Never let two concurrent callbacks write to one SPSC queue.
- If callbacks for the same endpoint can run concurrently, select a reviewed bounded MPSC ingress or establish non-blocking serialization before the SPSC boundary. A callback-time mutex, blocking wait or unbounded retry is prohibited. If producer concurrency is undocumented, mark the primitive choice OPEN until the API is selected and verified.
- Prepare the queue set outside callbacks as part of endpoint/configuration lifecycle. No queue allocation, resizing or topology mutation occurs in MIDI or audio callbacks.
- Each event retains endpoint identity, connection generation and source-local sequence. On reconnect, the new generation is distinct; events already queued from the previous generation are rejected before routing.
- The audio consumer drains each queue under a finite per-block budget and merges normalized events by time while preserving source-local order. A stable source-order key is required; callback arrival race is never a musical ordering rule. The actual cross-source same-offset precedence remains open under the existing event-ordering gate.
- Queue overflow accounting is per producer stream. One stream's saturation must not overwrite another stream's records or block its callback. Existing note-loss accounting, recovery and reserved Panic/All Sound Off behavior still apply.

This topology supports either a single selected endpoint or multiple explicitly enabled streams without choosing the product's endpoint merge policy, numeric queue capacity, platform API or cross-source precedence.

## 6. Standalone clock authority

### 6.1 Single-authority invariant

At any moment, exactly one source advances the canonical Standalone transport:
- Internal BPM;
- external MIDI Clock;
- Ableton Link.

The three sources may be available concurrently, but they must not concurrently advance the sequencer. All four layers and the central sequencer consume the same canonical transport generation and position. No layer owns an independent clock.

Plugin/DAW host transport is outside this active audit and remains deferred under DEC-043.

### 6.2 Source selection and transition

- The active source is explicit application/transport state and is visible to the user.
- A source-selection change is a control-plane request handled by the clock-source coordinator, not an audio callback side effect.
- The current authority remains active until the replacement is ready to become authoritative; never expose a half-switched transport.
- A new authority receives a new source generation. Late pulses, Link updates or scheduled work from a previous generation are rejected.
- A source switch must not reset or jump transport position unless the approved transport command explicitly requires it (MIDI Start is the DEC-039 reset command).
- Do not silently fall back from MIDI Clock to Internal BPM or Link on source loss. A future automatic fallback would require an explicit product decision and visible behavior.
- The exact policy for switching source while playing (preserve phase, stop-at-position, or quantized handoff) is not fixed by existing product decisions. Keep it an explicit Phase 4/owner decision; implementation must not choose implicitly.

### 6.3 Internal BPM

- Internal BPM is the active authority only when selected.
- Tempo changes are applied through the canonical transport at a declared boundary and propagate to all four layers and tempo-synced modulation/sequencer consumers.
- When Internal BPM is not selected, the displayed internal BPM value may remain editable as a stored preference, but it does not independently advance the sequencer.
- No internal free-run is permitted as a hidden fallback during MIDI Clock loss under DEC-039.

### 6.4 External MIDI Clock

- MIDI Clock is selected from one explicitly selected MIDI input endpoint.
- Standard MIDI Clock timing uses 24 clock pulses per quarter note. Pulse timestamps feed one clock estimator/phase tracker; individual layers do not estimate tempo independently.
- Start resets the shared transport to its start position; Continue resumes from the current position; Stop halts at the current position.
- Song Position Pointer is ignored in R1. It must not reposition the transport or silently seed a phase correction.
- A valid pulse stream updates the canonical tempo/phase estimate. The estimator must be bounded and robust to packet jitter, but its filter, lock criteria, tempo range and numeric jitter tolerances remain engineering/measurement gates.
- DEC-039 timeout is defined as two expected beat intervals without valid clock pulses. Since MIDI Clock emits 24 pulses per quarter note, the implementation can derive the expected pulse interval from the current valid estimate and detect the equivalent two-beat silence. Do not replace this with a guessed fixed millisecond timeout.
- On timeout, stop clock-dependent sequencer progression at the current position. Do not free-run, rewind, jump to bar start or switch authority automatically.
- A later pulse does not itself imply Start or Continue. Resume requires a valid transport command per DEC-039; clock lock and transport running state are distinct.
- Clock loss and clock reacquisition status are observable. The precise post-timeout Continue/Start semantics remain those in DEC-039.

### 6.5 Ableton Link

- Link is an alternative clock authority, not an additive clock layered on top of MIDI Clock or Internal BPM.
- Link tempo/beat/phase updates are normalized into the same canonical transport model.
- Link session availability/loss does not cause silent switching to another source.
- Link-specific start/stop/phase behavior and session participation policy require separate Standalone evidence and UX review; this audit does not invent them.
- Link is not allowed to override MIDI Start/Continue/Stop while MIDI Clock is the selected authority.

## 7. Transport state model

Proposed state is represented by independent dimensions rather than one boolean:

**Authority state**
- `InternalSelected`
- `MidiClockSelected`
- `LinkSelected`
- `NoExternalAuthorityAvailable` (status when selected external source is absent; not a fallback authority)

**Transport run state**
- `Stopped`
- `Running`
- `ClockLostAtPosition`

**External clock quality**
- `Unavailable`
- `Acquiring`
- `Locked`
- `Lost`

These dimensions avoid conflating "selected MIDI source", "clock pulses arriving", "transport running" and "sequencer progressing". A clock can be locked while transport is stopped; a MIDI endpoint can be connected while clock is absent; transport can be stopped at a preserved position after timeout.

### 7.1 Required transitions

| Current state / event | Required transition |
|---|---|
| Internal selected + Play | Internal authority advances canonical transport |
| MIDI Clock selected + Start | Set position to start; enter Running when the source command is accepted |
| MIDI Clock selected + Continue | Resume from preserved current position |
| MIDI Clock selected + Stop | Stop at current position |
| MIDI Clock selected + valid Clock pulses | Update clock estimate/phase; advance only while transport is Running |
| MIDI Clock selected + two expected beat intervals without pulses | Enter ClockLostAtPosition; stop progression and preserve position |
| MIDI Clock reconnects / pulses return without Start or Continue | Reacquire clock quality; remain stopped at preserved position |
| MIDI Clock selected endpoint disconnects | Mark source unavailable; execute DEC-039 loss behavior; do not switch authority |
| Link selected + Link session available | Link authority advances canonical transport according to validated Link semantics |
| Selected external source disappears | Preserve position; mark unavailable/lost; no silent fallback |
| Explicit authority switch | Generation-checked handoff under the unresolved switch-while-playing policy; no simultaneous advancement |

The phrase "Start resets transport to its start" is preserved exactly from DEC-039. Whether "start" means bar 1, pattern start or another canonical origin must follow the approved R1 transport model and must not be independently redefined by this adapter.

## 8. Controller-only performance and setup boundary

The device/clock architecture must not undermine DEC-016:
- A performer can start/stop the sequencer, select patterns/chains, edit events, control layer performance parameters, trigger Freeze and invoke Panic using generic MIDI mappings.
- Mapping recall and required mid-set mapping changes must remain accessible from controller-only operation as specified in LIVE_PERFORMANCE_SPECIFICATION.md.
- Device discovery, OS permission prompts, initial endpoint selection and detailed mapping construction may be setup-time tasks; once configured, the essential performance workflow cannot require keyboard/mouse.
- No R1 MIDI feedback, motorized-fader state sync or named-controller template is introduced.
- Loss of the controller during a set must be visible. It must not erase mappings or alter saved project state.

## 9. Project/preferences persistence boundary

- Persist selected MIDI endpoint identity, selected clock source and relevant device preferences in application preferences.
- Persist musical transport/project state only to the extent specified by the project model; do not serialize ephemeral endpoint handles, callback pointers, OS object references, connection generations or live clock lock state as portable project truth.
- A project opened on a Mac without the saved MIDI endpoint remains valid; the endpoint shows unavailable and the user can choose another explicitly.
- Controller mappings follow the approved global/per-preset mapping model in LIVE_PERFORMANCE_SPECIFICATION.md and preset/project state ownership. This audit does not change mapping scope.
- Reconnect never rewrites project content merely because a physical endpoint identity changed.

## 10. Failure and recovery invariants

1. MIDI endpoint loss never closes the project or resets unrelated layers.
2. Stale packets from old endpoint generations are rejected.
3. Active notes from a lost endpoint cannot remain stuck indefinitely.
4. Incomplete CC/NRPN/MPE parser state is cleared at disconnect/reconnect boundaries.
5. Exactly one clock authority advances the shared transport.
6. MIDI Clock timeout follows DEC-039 exactly; no free-run and no automatic fallback.
7. Clock reacquisition without Start/Continue does not restart transport.
8. SPP is ignored in R1.
9. All four layers share one canonical transport; no per-layer clock drift is introduced.
10. All callback/queue work is bounded; no blocking, file I/O or UI calls occur in MIDI ingress.
11. Controller-only essential operation remains possible after initial setup; connection loss is visible and recoverable.
12. Device and clock preferences are not confused with portable project musical content.

## 11. Standalone acceptance fixture design

Planning only; no tests or hardware runs executed. Numeric thresholds and endpoint matrix remain open.

| ID | Scenario | Required observable result |
|---|---|---|
| MIDI-DEV-01 | Launch with saved controller absent | App remains usable; endpoint is unavailable; no other device is auto-selected |
| MIDI-DEV-02 | Two devices have the same display name | User can distinguish endpoints; identity is not guessed from name |
| MIDI-DEV-03 | Selected controller disconnects during active notes | Old generation rejected; active notes safely released/silenced; no stuck voices |
| MIDI-DEV-04 | Controller reconnects as new connection instance | New generation and parser state; no stale packet accepted |
| MIDI-DEV-05 | Incomplete 14-bit CC/NRPN sequence at disconnect | Partial data discarded; no cross-generation value assembled |
| MIDI-DEV-06 | MIDI event burst exceeds ingress capacity | Bounded overload counter/recovery; no unbounded queue or silent stuck note |
| MIDI-DEV-07 | Two layers share a MIDI channel | Both layers receive the same eligible event per DEC-034 |
| MIDI-DEV-08 | MPE overlapping notes and member-channel reuse | Expression remains associated with the correct note; stale identity rejected |
| MIDI-DEV-09 | Unmapped Program Change value | No preset recall; current patch/pattern remain unchanged |
| MIDI-DEV-10 | Two independently active endpoint callbacks deliver concurrent bursts | Each proven producer stream has an independent bounded queue; source-local order is preserved; no concurrent writers share an SPSC queue |
| MIDI-DEV-11 | Same endpoint may invoke callbacks concurrently | Selected primitive is justified by API evidence; SPSC is rejected unless serialization is proven; no callback lock/wait |
| MIDI-DEV-12 | One producer queue saturates while another source remains active | Per-source overflow is observable and isolated; other queue remains valid; bounded recovery and reserved Panic path remain available |
| MIDI-DEV-13 | Disconnect/reconnect while old-generation events remain queued | Old-generation records are rejected; new-generation events cannot be confused with prior source sequence/state |
| MIDI-CLK-01 | MIDI Clock Start | Shared transport resets to start; all four layers use the same position |
| MIDI-CLK-02 | MIDI Clock Continue after Stop | Resume from preserved current position |
| MIDI-CLK-03 | MIDI Clock Stop mid-pattern | Progress halts at current position; no rewind |
| MIDI-CLK-04 | Clock pulses cease for less than two expected beat intervals | No premature timeout transition |
| MIDI-CLK-05 | Clock pulses absent for two expected beat intervals | Clock-dependent progression stops at current position; no free-run/fallback |
| MIDI-CLK-06 | Pulses return without Start/Continue | Clock quality may reacquire, but transport remains stopped |
| MIDI-CLK-07 | SPP received | Ignored; no position jump |
| MIDI-CLK-08 | Selected clock endpoint disconnects | Source marked unavailable; DEC-039 loss behavior; no automatic alternate source |
| MIDI-CLK-09 | Internal, MIDI Clock and Link all available | Only selected authority advances the sequencer |
| MIDI-CLK-10 | Explicit source switch while stopped | One new authority generation; no stale old-source event accepted |
| MIDI-CLK-11 | Attempt source switch while running | Behavior follows the explicit UX/owner policy; no implicit phase jump or dual clock |
| MIDI-CLK-12 | Tempo-synced LFOs and sequencer across four layers | All consume one canonical tempo/phase and remain aligned |
| MIDI-UX-01 | Run essential live workflow using generic controller only | All required operations in LIVE_PERFORMANCE_SPECIFICATION §1 are reachable without keyboard/mouse |
| MIDI-UX-02 | Disconnect/reconnect controller during performance | Visible status; mappings and project state preserved; no silent device substitution |

No numeric event capacity, endpoint-count limit, jitter tolerance, MIDI tempo range, NRPN timeout, clock-lock threshold, reconnect deadline or source-switch phase policy is approved by these fixtures. MIDI-DEV-10…13 are planned evidence fixtures, not executed tests.

## 12. Open decisions and evidence gates

| Gate | Required resolution/evidence | Must not be guessed |
|---|---|---|
| MIDI platform/API | Core MIDI/framework integration and endpoint identity semantics | Framework/API selection |
| Clock estimator | Pulse interval filtering, lock/loss qualification and jitter handling | Numeric thresholds or tempo range |
| Source arbitration UX | Switch-while-running behavior and phase handoff | Reset/continue/quantize policy |
| Ableton Link | Session lifecycle, start/stop and phase semantics | Unverified Link behavior |
| Note cleanup | Normal release versus immediate silence on endpoint loss | UX/product choice |
| MIDI parser | NRPN timeout, 14-bit pairing and precedence | Arbitrary timeout |
| Event admission | Queue capacity, burst envelope, overflow recovery | Numeric capacity |
| Device permission | macOS permission-denial and user guidance flow | OS behavior without selected implementation |
| Multiple endpoints | Whether multiple controller endpoints are merged or one active endpoint is selected per role | Hidden merge/focus policy |

## 13. Phase 3 exit contribution

This audit supplies the Standalone MIDI endpoint lifecycle, transport authority boundary, DEC-039 clock-loss behavior and controller-only acceptance inventory. It does not close Phase 3. The remaining source-switch UX and measured clock/event limits are explicit gates; implementation and hardware validation remain unauthorized.

AU/VST3 host MIDI and host transport work remains deferred under DEC-043 and is not a blocker for this Standalone audit.

#### 5.3.2 Queue storage, global admission and generation retirement

The fixed queue topology also consumes process memory and must participate in the same physical-memory ledger as samples, recording, Freeze, state I/O and render resources. See [PHASE3_MEMORY_ADMISSION_AND_RENDER_CAPACITY_AUDIT.md](PHASE3_MEMORY_ADMISSION_AND_RENDER_CAPACITY_AUDIT.md) §14.

For each proven producer stream, reserve fixed event slots and queue-control metadata before enabling its callback. The event-slot stride must include the complete normalized event envelope and alignment; callback-owned packet pointers or unbounded variable payloads are prohibited. If variable payload support is ever required, it needs a separate bounded preallocated pool and ledger entry.

The symbolic queue-set accounting is:

`M_queue_set = Σ_p (K_p × S_p + Q_p)`

where `K_p` is the fixed slot count, `S_p` the aligned complete event-slot stride, and `Q_p` the separately owned queue-control/generation/overflow metadata. Add separately allocated Panic recovery storage, coalescing mailboxes and parser state only when they are not already included in those counted blocks. The detailed terms and no-double-count rules are in memory audit §14.

Admission rules:
- The complete candidate queue set is reserved off callback before producer activation; partial topology publication is prohibited.
- Admission failure leaves the candidate stream unavailable and visible; existing active streams remain intact. No alternate endpoint is silently selected.
- If reconnect or topology replacement retains old and new allocations concurrently, the global ledger reserves both plus any retiring set until callbacks are quiescent and the audio consumer has relinquished the old records.
- Queue storage is released only off RT after producer quiescence and consumer retirement. No callback allocates, grows, resizes or frees queue storage.
- A finite aggregate reservation requires a finite producer-stream bound. Endpoint count, endpoint merge policy and API concurrency guarantees remain OPEN; no `P_max`, queue capacity or byte stride is invented.

Planned memory-admission fixtures (not executed): MIDI-MEM-01 ledger reconciliation/no double-counting; MIDI-MEM-02 admission rejection before callback activation; MIDI-MEM-03 active/candidate/retiring generation overlap; MIDI-MEM-04 checked arithmetic and narrowing rejection. These extend the existing 27 MIDI/device/transport fixtures to 31 planned fixtures.

## 14. MIDI producer topology in the Standalone concurrency envelope — 2026-11-29

The cross-domain register is in [PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md](PHASE3_STANDALONE_ADMISSION_CONCURRENCY_ENVELOPE_AUDIT.md).

- Endpoint count is not producer-stream count. Each SPSC queue requires one producer callback execution context proven serialized with respect to itself; concurrent callbacks require separate queues or a reviewed bounded multi-producer/serialization design.
- Reconnect may require active, candidate and retiring queue-set generations to coexist while old producer callbacks become quiescent and the audio consumer drains/rejects old-generation records.
- Queue-set bytes, per-stream slots/metadata, parser/recovery storage, producer quiescence and consumer drain are included in the same root admission envelope.
- The endpoint/stream ceiling, callback concurrency guarantee, A_midi/U_midi, queue capacities and transition-job maximum remain OPEN until the Standalone API is selected and its contract is verified.
- RES-ADM-32 is a planned cross-domain fixture; the existing MIDI-MEM-01…04 remain planned only. No API or hardware test is claimed.


## 15. MIDI callback-producer quiescence versus control-plane worker termination — 2026-11-29

See [PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md](PHASE3_WORKER_BOUNDARY_INVENTORY_AND_FENCE_EVIDENCE_MATRIX.md).

- Endpoint enumeration, connection setup, parser/queue-set preparation and reconnect orchestration are non-RT control-plane operations. MIDI packet callbacks are producer streams, not worker tasks.
- A control-plane task completing or an unregister request returning does not prove that an already-entered callback has returned. The selected API must provide a documented callback-drain/quiescence guarantee, or a reviewed adapter serialization protocol must establish it.
- The old queue generation remains charged until both the producer callback source is quiescent and the audio consumer has relinquished queued/visible records. Generation invalidation rejects stale events but does not itself make old queue storage reclaimable.
- No callback joins, waits for a worker, allocates a replacement queue, or performs queue-set retirement. Queue-set admission and retirement remain non-RT operations.

RES-FENCE-09 is planned only. Endpoint/producer-stream maxima, callback concurrency and unregister semantics remain OPEN; no MIDI API or hardware test is selected.

## 16. Core MIDI disconnect/dispose evidence and callback quiescence — 2026-11-29

See [PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md](PHASE3_STANDALONE_EXECUTOR_AND_CALLBACK_QUIESCENCE_EVIDENCE_GATE.md).

- MIDIInputPortCreateWithProtocol documents a receive block running on a separate high-priority Core MIDI thread. MIDIPortDisconnectSource closes the source-to-input connection; MIDIPortDispose disposes the port.
- The reviewed references do not state that disconnect or dispose waits for an already-entered receive block to return. Endpoint generation invalidation rejects stale events but does not prove callback-context or queue-storage lifetime safety.
- Keep the old receive-block context/refCon and queue generation charged until producer callback-entry closure and in-flight return are proven; then separately drain the audio consumer before queue storage is reclaimed.
- Endpoint count, producer-stream count and simultaneous in-flight callback count remain separate open dimensions. No endpoint serialization or multi-producer guarantee is inferred from the high-priority-thread statement.

RES-QUIESCE-10/11/14 are planned only. Core MIDI API selection, callback concurrency and numeric maxima remain open.

## 17. Per-domain MIDI receive callback seal boundary — 2026-11-29

Normative matrix: [Per-Domain Callback Admission and Seal Boundary Matrix](PHASE3_PER_DOMAIN_CALLBACK_ADMISSION_AND_SEAL_BOUNDARY_MATRIX.md).

- MIDIPortDisconnectSource and MIDIPortDispose are not treated as proof that an already-entered receive block returned.
- The documented high-priority thread does not prove per-endpoint callback serialization. Endpoint count, producer-stream count and simultaneous in-flight callback maximum remain separate.
- Old receive-block anchor/refCon and queue generation remain charged until exact no-future-entry and producer callback return are proven; the audio consumer then separately drains/rejects old-generation events before queue storage is reclaimed.
- Post-seal event rejection/drop behavior remains OPEN and must preserve DEC-016/021 controller-only behavior, DEC-034 channel fan-out and DEC-039 transport semantics.
- RES-DOMAIN-07…10 are planned only. No Core MIDI API, endpoint count, producer topology, numeric capacity or hardware behavior is selected.

## 18. MIDI endpoint, producer-epoch and queue ownership transfer — 2026-11-29

Normative cross-domain matrix: [Per-Domain Ownership Transfer and Persistent Resource Lifecycle Matrix](PHASE3_PER_DOMAIN_OWNERSHIP_TRANSFER_AND_PERSISTENT_RESOURCE_LIFECYCLE_MATRIX.md).

- Endpoint registration owns the receive anchor/refCon and producer epoch. Queue storage and transport-consumer state retain distinct identities and capacity classes.
- Disconnect/reconnect prepares a new endpoint/producer generation; it does not transfer or release the old generation. Old receive callbacks must be externally fenced and all already-entered callbacks must return before anchor/refCon reclamation.
- The audio/transport consumer separately drains or applies the still-open post-seal disposition policy to the old queue generation. Producer quiescence is not consumer drain, and consumer drain is not producer quiescence.
- Persistent controller mappings and endpoint preferences belong to document/settings state; transient queue slots and receive contexts are runtime resources and are not persisted as assets.
- Event disposition after a producer seal remains OPEN and must preserve DEC-016/021 controller-only operation, DEC-034 channel fan-out and DEC-039 transport semantics. No drop/replay policy or Core MIDI API is selected.
- RES-DOMOWN-11 is planned only; endpoint, producer, callback and queue maxima remain OPEN.

## 19. Operation-indexed MIDI reconnect failure-cut obligations — 2026-11-30

Normative companion: [Per-Operation Failure-Cut Reachability and Incremental Recovery-Vector Audit](PHASE3_PER_OPERATION_FAILURE_CUT_REACHABILITY_AND_INCREMENTAL_RECOVERY_VECTOR_AUDIT.md).

- MIDI reconnect admission covers the complete successor queue set, producer anchors/epochs, fixed event slots, queue metadata, bounded outcomes and consumer backlog before producer activation.
- A successor routing commit does not release the old producer anchor or queue. Old producer callback-entry closure/in-flight return and old consumer disposition/drain are independent predicates.
- FC-3 partial routing retains old and successor generations separately; old events are not retagged. FC-4 reconciles the same endpoint/operation identity. FC-5 disposes queue storage only off RT after both producer and consumer obligations close.
- During shutdown, the manifest references existing endpoint/producer/queue reservations; unresolved callback or consumer obligations prevent clean status.

RES-OPFC-08/09/13/14 are planned only. DEC-016/021/034/039 remain unchanged; Q-T17, endpoint/producer/callback maxima and post-seal event disposition remain OPEN. No Core MIDI API or hardware behavior is selected.
