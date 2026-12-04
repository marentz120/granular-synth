# Standalone-First Execution Scope

**Status:** Owner-directed execution priority, approved 2026-11-28  
**Applies to:** Current Phase 3 completion and all subsequent near-term planning  
**Does not supersede:** Approved R1 product-format decisions DEC-004 and DEC-026

## Decision

Prioritize the macOS Standalone application as the sole active delivery and engineering target for the current workstream. AU and VST3 work is deferred until the Standalone application has reached an owner-approved completion/readiness gate.

This is a sequencing decision, not a deletion of AU/VST3 from the approved product scope. DEC-004 and DEC-026 remain historically and product-scope authoritative unless the owner explicitly changes them. Do not silently rewrite those decisions.

## Active scope

- Standalone macOS application lifecycle, application shell planning, device/audio I/O, internal transport and MIDI Clock, live input, recording, Freeze, sample/library workflows, project/document persistence, and recovery.
- Shared engine, DSP, parameter, threading/ownership, memory-admission and signal-flow architecture where it directly supports the Standalone product.
- Standalone user workflows and UI/UX requirements, including controller-only live operation.
- Standalone-specific acceptance criteria, test design and release-readiness gates.

## Deferred scope

Until the Standalone gate is explicitly cleared, do not spend effort on:
- VST3 SDK/API research, component/controller implementation, VST3 host capability matrices or host-specific dirty-state behavior.
- AU SDK/API research, AU component strategy, AU host save/restore behavior or host-specific dirty-state behavior.
- Logic Pro, Ableton Live, Bitwig or REAPER plugin-host compatibility investigations.
- Plugin packaging, plugin validation tools, AU validation, plugin host prototypes or cross-format parity work.

Existing AU/VST3 documents remain in the repository as historical research/reference. They are not current work queues and must not be treated as active Phase 3 blockers for the Standalone-first path.

## Architecture guardrails

- Keep the shared engine and domain contracts sufficiently format-neutral where this is already useful, but do not add abstraction or complexity solely for future plugin adapters.
- Do not remove or reinterpret approved product behavior in DEC-025 or DEC-042.
- Standalone project/document save and restore must preserve unsaved recordings and Freeze snapshots according to DEC-025/DEC-042; do not substitute plugin-state assumptions.
- Identify the Standalone persistence owner, document format boundary, device lifecycle and failure/recovery behavior as first-class architecture concerns.
- Framework selection, numeric resource budgets, and production implementation remain separately gated by existing owner/engineering approvals.

## Phase 3 work-order change

The next architecture work should close Standalone-specific gaps first:
1. Standalone application/process lifecycle and macOS deployment assumptions.
2. Audio device configuration, device loss/reconnect, sample-rate and buffer-size reconfiguration.
3. Project/document model, versioned persistence container, atomic save, autosave/recovery and asset collect/relink.
4. Standalone transport authority, MIDI Clock input and controller connectivity.
5. Recording/Freeze persistence and bounded memory admission under DEC-025/DEC-042.
6. Standalone UI workflow and accessibility/controller-only acceptance mapping.
7. Standalone-specific traceability and Phase 5 test-design links.

No production code, DSP implementation, UI implementation, benchmark or Phase 5 test execution is authorized by this sequencing decision alone.
