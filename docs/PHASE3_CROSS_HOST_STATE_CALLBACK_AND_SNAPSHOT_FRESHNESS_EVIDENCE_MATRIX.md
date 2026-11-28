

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
