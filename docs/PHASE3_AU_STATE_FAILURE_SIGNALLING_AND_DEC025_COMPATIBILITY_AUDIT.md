

> **DEC-043 execution-scope notice (2026-11-30):** This document is retained as historical/future-format reference only. AU/VST3 host-specific research, prototypes, implementation, tests and certification are deferred until the owner approves the Standalone readiness gate. Do not treat the planned host fixtures or open host-evidence rows here as active Standalone Phase 3 work. DEC-004/DEC-026 product-format scope remains approved and unchanged.

## 11. Cross-host AU save/restore failure evidence protocol

The reproducible host-observation procedure is now specified in [PHASE3_CROSS_HOST_AU_SAVE_RESTORE_FAILURE_EVIDENCE_PROTOCOL.md](PHASE3_CROSS_HOST_AU_SAVE_RESTORE_FAILURE_EVIDENCE_PROTOCOL.md).

Documentary evidence is deliberately separated from observed host behavior:

- Logic Pro documents that plug-in settings are stored with the project and recalled on reopen. This does not establish AU getter-failure handling or large DEC-025 payload round-trip.
- Ableton Live documents AU support and per-instance parameter-panel assignments saved with the Set, plus a separate AU preset workflow. This does not establish arbitrary opaque AU state payload round-trip, nil/OSStatus failure propagation or complete embedded recording/Freeze payload acceptance.
- The reviewed REAPER User Guide documents FX workflows and VST compatibility options; it does not establish AU state-getter failure behavior or DEC-025 binary payload semantics.
- No host has an Observed-host evidence result in this audit.

The protocol defines a document-kind fixture, required-chunk manifest, exact-byte round-trip oracle, AUv3 nil path, AUv2 OSStatus path, restore-only ClassInfo fallback, active-recording freshness, Freeze identity, CF ownership and separate Save/Save As/autosave/preset workflows.

A host-visible success with missing/stale required chunks is a DEC-025 compatibility blocker. Do not infer save cancellation from nil/OSStatus, do not treat a preset fallback as document success, and do not weaken DEC-025.

No host prototype, status constant, payload limit, checksum algorithm, host certification or product decision is introduced. Q-T15/Q-P09 remain open; AR-06 is unchanged.
