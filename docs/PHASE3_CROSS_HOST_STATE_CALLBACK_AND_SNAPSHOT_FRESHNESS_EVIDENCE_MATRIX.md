

> **DEC-043 execution-scope notice (2026-11-30):** This document is retained as historical/future-format reference only. AU/VST3 host-specific research, prototypes, implementation, tests and certification are deferred until the owner approves the Standalone readiness gate. Do not treat the planned host fixtures or open host-evidence rows here as active Standalone Phase 3 work. DEC-004/DEC-026 product-format scope remains approved and unchanged.

## 12. AU save/restore failure protocol — host-observation boundary

See [PHASE3_CROSS_HOST_AU_SAVE_RESTORE_FAILURE_EVIDENCE_PROTOCOL.md](PHASE3_CROSS_HOST_AU_SAVE_RESTORE_FAILURE_EVIDENCE_PROTOCOL.md) for the controlled fixture, evidence record and acceptance oracles.

| Host / format | Documentary persistence evidence | AU save-failure behavior | AU document-restore fallback | Evidence class now |
|---|---|---|---|---|
| Logic Pro / AU | Plug-in settings saved with project and recalled on reopen | Unknown | Unknown for required DEC-025 chunks | API + host documentation |
| Ableton Live / AU | AU supported; configured parameter-panel assignments are per-instance and Set-saved; opaque state payload is not proven | Unknown | Unknown for required DEC-025 chunks | API + host documentation |
| REAPER / AU | General FX workflow documented; reviewed VST compatibility controls do not establish AU semantics | Unknown | Unknown for required DEC-025 chunks | API + host documentation |
| Bitwig / VST3 | Separate VST3 project-state evidence | Out of AU scope | Out of AU scope | Separate VST3 gate |

The future observation must record the getter result, host-visible Save outcome, project dirty/on-disk state, reopened container kind, required-chunk inventory and exact payload identity. Save failure and restore fallback are independent observations. No row is host-certified.

The protocol does not authorize a host prototype. It defines the evidence needed before Q-T15/Q-P09 can be closed.


## 13. VST3 state failure propagation — host-observation boundary

See [PHASE3_VST3_STATE_FAILURE_PROPAGATION_EVIDENCE_PROTOCOL.md](PHASE3_VST3_STATE_FAILURE_PROPAGATION_EVIDENCE_PROTOCOL.md) for the controlled fixture and acceptance oracles.

| Host / format | Documentary state evidence | Component/controller failure behavior | Evidence class now |
|---|---|---|---|
| Ableton Live / VST3 | Opaque per-instance plug-in state block documented | tresult handling, partial stream, rollback and required-audio round-trip unknown | API + host documentation |
| Bitwig Studio / VST3 | Project-associated plugin-states storage; hosting modes documented | Component/controller failure and stream buffering behavior unknown | API + host documentation |
| REAPER / VST3 | General project/FX state and VST3 workflows documented | tresult handling, partial stream, rollback and required-audio round-trip unknown | API + host documentation |
| Logic Pro / VST3 | Not an R1 VST3 target in the reviewed format scope | N/A; evaluate Logic under AU | N/A |

The observation must capture component getState/setState, controller getState/setComponentState/setState, every IBStream result/count/position, host-visible Save/Restore result, project dirty/on-disk state and reopened required-chunk hashes. No row is host-certified; no prototype is authorized by this matrix.



## 14. VST3 non-parameter dirty-state notification — 2026-11-28

| Host | IComponentHandler2 support | Dirty indication after recording/Freeze | Save before quit / reopen |
|---|---|---|---|
| Ableton Live | Unknown from reviewed public documentation | Not observed | Not observed |
| Bitwig Studio | Unknown from reviewed public documentation | Not observed | Not observed |
| REAPER | Unknown from reviewed public documentation | Not observed | Not observed |
| Logic Pro | N/A for VST3; evaluate under AU | N/A | N/A |

Steinberg documents `IComponentHandler2` as optional and `setDirty` as UI-thread & Connected. The host should save before quitting when the plug-in marks itself dirty, but this does not prove immediate save, project commit or support in any particular host. See **PHASE3_VST3_DIRTY_STATE_NOTIFICATION_AND_SAVE_TRIGGER_AUDIT.md**. No host observation or certification is added.
