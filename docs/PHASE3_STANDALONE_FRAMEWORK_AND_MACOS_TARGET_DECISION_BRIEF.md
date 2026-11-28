# Phase 3 Standalone Framework and macOS Target Decision Brief

**Version:** 0.1 — DEC-043-aligned standalone architecture recommendation (2026-11-28)  
**Status:** Technical recommendation for review; no framework, deployment target, CPU architecture, or implementation is approved.  
**Scope:** macOS Standalone R1 only. AU/VST3 SDK, component, bus, host, and plugin-persistence work is deferred by DEC-043 and is not used as a current acceptance gate.  
**Inputs:** DEC-043; `PHASE3_STANDALONE_FIRST_EXECUTION_SCOPE.md`; `PHASE3_STANDALONE_DEVICE_AND_APP_LIFECYCLE_AUDIT.md`; `PHASE3_STANDALONE_PROJECT_PERSISTENCE_AND_RECOVERY_AUDIT.md`; `PHASE3_STANDALONE_MIDI_DEVICE_AND_TRANSPORT_LIFECYCLE_AUDIT.md`; `PHASE3_MEMORY_ADMISSION_AND_RENDER_CAPACITY_AUDIT.md`; `DSP_ARCHITECTURE.md`; `OPEN_QUESTIONS.md` Q-T01/Q-T02/Q-T03/Q-L04/Q-P03.

## 1. Executive recommendation

For the active Standalone delivery path, retain **C++20 + JUCE 8 as the leading application-shell candidate**, with a strictly framework-independent C++ engine/domain core. Do not approve or lock JUCE yet.

This is a narrower recommendation than the historic “one framework, three shells” proposal: the current engineering target is one macOS desktop application. JUCE is attractive because its Standalone application layer can consolidate audio-device enumeration/selection, audio callback setup, MIDI device access, windowing and UI integration around the existing C++ engine. A native SwiftUI/AppKit shell with a C++ core is a credible alternative, but introduces a Swift/C++ boundary and requires explicit ownership of CoreAudio/CoreMIDI device lifecycle, callback bridging, UI state observation and packaging. That work is justified only if native macOS UX or platform integration is a decisive product requirement that outweighs the integration cost.

The recommendation is conditional on a minimal Standalone build spike, a clean audio/MIDI lifecycle proof, a reproducible test workflow, and a JUCE licence/EULA review. None of those validations has been performed by this document.

## 2. Decision boundary

| Decision area | Active R1 Standalone scope | Explicitly deferred |
|---|---|---|
| Application shell | macOS app lifecycle, windowing, menus, preferences, document open/save | AU/VST3 wrappers and host adapters |
| Audio | Device discovery/selection, device changes, callback configuration, input/output routing, safe shutdown | Host bus negotiation and DAW render callbacks |
| MIDI | Core MIDI device discovery/selection/reconnect and controller/clock ingress | Host MIDI event translation and plugin MIDI output |
| UI | Native desktop interaction and observation of immutable engine snapshots | Host editor lifecycle and host automation UI |
| State | Standalone project documents, presets/library references, recovery | AU/VST3 state streams and host dirty-state callbacks |
| Distribution | Developer ID signing/notarization and standalone packaging research | Plugin signing, validation and DAW certification |

DEC-004/DEC-026 remain the product-format decisions. DEC-043 changes execution order only; it does not remove AU/VST3 from the approved product scope.

## 3. Candidate comparison for the active target

| Candidate | Advantages for Standalone | Costs / risks | Assessment |
|---|---|---|---|
| **C++20 + JUCE 8 shell; framework-free core** | Single C++ toolchain; established audio-device and MIDI abstractions; integrated desktop UI; future AU/VST3 reuse remains possible without doing plugin work now | JUCE EULA tier and commercial fit; framework coupling must be actively prevented; JUCE app lifecycle still needs project-specific validation | **Leading candidate** |
| **Native AppKit/SwiftUI shell + C++ core** | Best access to macOS conventions, menus, document architecture, accessibility and native settings | Swift/C++ interop boundary; CoreAudio/CoreMIDI lifecycle and real-time bridge must be designed and tested; two-language debugging/build complexity | Viable fallback if native UX/platform integration proves decisive |
| **C++ + iPlug2** | C++-centric; audio application/plugin framework alternative | Current release/licence and Standalone device/MIDI workflows have not been verified to the same depth; smaller evidence base in this repository | Do not select without a focused evidence/build comparison |
| **Raw AppKit + CoreAudio/CoreMIDI + C++** | Maximum control and minimum framework dependency | Highest integration and maintenance burden; must implement window/UI infrastructure, device lifecycle, MIDI plumbing and packaging separately | Not recommended for R1 unless framework constraints require it |

No comparative prototype or benchmark has been run. This is a risk/fit assessment, not measured evidence.

## 4. Proposed logical architecture (framework-neutral boundary)

```
macOS Standalone App Shell (candidate: JUCE 8)
  ├─ App/document lifecycle coordinator
  ├─ Audio-device adapter ── device generations / prepared render config
  ├─ MIDI-device adapter  ── endpoint generations / bounded event ingress
  ├─ UI + preferences     ── commands in / immutable snapshots out
  └─ Project I/O service  ── versioned document / recovery / asset relink
                 │
          Engine Facade (framework-free C++)
                 │
       RT Render Core (single audio render thread for R1)
       ├─ transport / sequencer / MIDI event application
       ├─ four layer runtimes (Granular or Sampler)
       ├─ modulation / effects / routing
       └─ preallocated scratch and bounded event queues
                 │
       Non-RT services (framework-free domain contracts)
       ├─ sample decode / SRC / analysis
       ├─ recording + Freeze snapshot preparation
       ├─ save/load / migration / autosave / recovery
       └─ memory admission / deferred retirement
```

The framework may own platform-facing widgets and device enumeration, but it must not leak JUCE types into engine, DSP, state-domain or deterministic offline-test public headers. Platform callbacks must be translated into normalized project-owned value types before entering the engine boundary.

## 5. Non-negotiable boundary contracts

1. **Audio callback:** no allocation, deallocation, file I/O, blocking lock, UI call or synchronous device query. The callback consumes only a prepared render configuration and bounded events.
2. **Device reconfiguration:** prepare the new device/configuration off the audio thread; publish with a generation; retire old resources only after audio ownership has ended. Stale callbacks/events from older generations are ignored.
3. **Capacity:** preallocate scratch from the configured maximum callback block (B); each callback has (0 \le N \le B). Never resize in the callback. Over-capacity is a bounded configuration failure.
4. **MIDI:** device discovery and reconnect are non-RT; ingress is bounded; endpoint generations prevent stale events; note cleanup follows the MIDI lifecycle contract.
5. **UI:** UI reads immutable/atomic observation snapshots and sends commands; it never holds mutable pointers into live DSP state.
6. **Persistence:** project save/load and recovery are non-RT. A save captures a coherent generation-consistent snapshot; audio/recording buffers remain retained until the snapshot writer completes.
7. **Shutdown:** stop accepting new work, quiesce audio/MIDI callbacks, detach device resources, drain/retire owned objects safely, then release project/UI services. Never destroy callback-visible state while a callback can still access it.

These contracts refine existing lifecycle, persistence, MIDI and render-capacity audits; they do not claim implementation.

## 6. macOS target and CPU architecture recommendation

- Retain **Universal 2 (arm64 + x86_64)** as the current product requirement/candidate. Do not silently narrow to Apple Silicon only: the repository's R1 intent has consistently retained Intel compatibility.
- Retain **macOS 12+ only as a provisional deployment-target candidate**, not an approved support promise. The actual minimum must be selected together with the pinned JUCE release (if chosen), Xcode/SDK, required CoreAudio/CoreMIDI APIs, signing/notarization workflow and a clean-install test matrix.
- Define an explicit matrix before approval: minimum supported macOS on Intel; minimum supported macOS on Apple Silicon; current supported macOS on both architectures; audio-device change/sleep-wake/MIDI reconnect coverage on each.
- If supporting the oldest Intel/macOS combination materially raises cost or blocks required APIs, present the evidence and impact to the owner before changing the product requirement.

## 7. Framework and legal gate

Before selecting JUCE:
- Identify the intended licensee/entity and commercial distribution model under Q-P03.
- Review the current JUCE 8 EULA, revenue/funding calculation, affiliate/entity rules and applicable tier under Q-L04. A public pricing-page summary is not legal clearance.
- Pin an exact JUCE release/tag and verify its supported Xcode, SDK and deployment configuration.
- Confirm that required device enumeration, input/output selection, MIDI endpoint handling, device-loss notification and app/document lifecycle are available in the chosen release and behave as required.
- Build a minimal Standalone shell only after the owner authorizes the implementation spike; no production DSP or product UI is part of that spike.

## 8. Decision matrix and status

| Gate | Evidence needed | Current status |
|---|---|---|
| Q-T01 framework | Licence fit + minimal Standalone shell + device/MIDI lifecycle proof + reproducible build | OPEN — recommendation only |
| Q-T02 core independence | Header/API audit proving no framework types in core; headless test target | PROPOSED — architecture boundary defined, implementation unverified |
| Q-T03 macOS/CPU target | Pinned toolchain/API compatibility + clean-install Intel/Apple Silicon matrix | OPEN — macOS 12+/Universal 2 remains provisional |
| Audio lifecycle | Device change, loss, sleep/wake, shutdown and stale-generation fixtures | DESIGN EXISTS — tests not executed |
| MIDI lifecycle | Endpoint selection, disconnect/reconnect, stale packet and stuck-note fixtures | DESIGN EXISTS — hardware tests not executed |
| Persistence | Coherent snapshot, interrupted save, recovery, migration and asset relink fixtures | DESIGN EXISTS — tests not executed |
| Resource feasibility | Authorized M1 baseline stress/benchmark and memory admission measurements | OPEN — no numeric budget or benchmark |
| AU/VST3 | Resume only after Standalone readiness gate approved by owner | DEFERRED by DEC-043 |

## 9. Consequences and next engineering sequence

1. Keep JUCE 8 as the leading candidate, not a locked decision.
2. Close the JUCE licence/entity review and pin a candidate toolchain configuration.
3. Prepare an owner-reviewed, minimal Standalone-only build spike covering app launch/close, audio device enumeration/selection/reconfiguration, MIDI enumeration/reconnect, and clean shutdown.
4. Validate framework-free core boundaries and a headless deterministic render/test target.
5. Only after the spike is authorized and passes, decide Q-T01/Q-T03 and proceed to the Standalone readiness gate.
6. Keep numeric grain, CPU and memory budgets open until the authorized reference-machine measurements exist.

## 10. Explicit non-claims

This brief does not approve JUCE, macOS 12+, Universal 2, a specific Xcode/SDK, a numeric performance budget, a project file format, a CoreAudio/CoreMIDI implementation, or any AU/VST3 work. No source code, app shell, build, device test, benchmark or legal review was performed.

**Recommended disposition:** accept the logical architecture and the conditional JUCE-first investigation as the Phase 3 working recommendation; leave Q-T01 and Q-T03 open pending evidence and owner approval.
