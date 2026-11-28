

## 16. Cross-host AU save/restore failure fixtures

The protocol and evidence record are defined in [PHASE3_CROSS_HOST_AU_SAVE_RESTORE_FAILURE_EVIDENCE_PROTOCOL.md](PHASE3_CROSS_HOST_AU_SAVE_RESTORE_FAILURE_EVIDENCE_PROTOCOL.md).

| Fixture family | Stimulus | Required observable/assertion | Gate |
|---|---|---|---|
| AU-SR-01 | Successful document save/reopen | All required DEC-025 recording and DEC-042 Freeze chunks round-trip with matching identity and bytes | DEC-025 / DEC-042 |
| AU-SR-02 | AUv3 fullStateForDocument returns nil | Record host save outcome, project dirty state and reopen result; no assumed cancellation | Q-T15 / Q-P09 |
| AU-SR-03 | AUv2 ClassInfoFromDocument getter returns non-success OSStatus | Exact API result and host save outcome recorded separately | Q-T15 / Q-P09 |
| AU-SR-04 | Document restore getter fails while ClassInfo preset exists | Observe restore fallback; parameter-only fallback cannot pass document completeness | DEC-025 |
| AU-SR-05 | Document property not overridden | Observe fullState fallback and verify actual required-chunk completeness | Q-T15 |
| AU-SR-06 | Save As, autosave, recovery and project duplication | Independent result for each host workflow | Q-P09 |
| AU-SR-07 | Save while recording is active | One coherent capture token and retained committed frames | DEC-025 |
| AU-SR-08 | Persisted Freeze round-trip | Original immutable Source Snapshot generation/range and bytes retained | DEC-042 |
| AU-SR-09 | Repeated AUv2 state reads | Owned CF references released; nested Data materialization observed rather than inferred | GS-NFR-008 |
| AU-SR-10 | Corrupt/incomplete document payload | No false complete restore or stale-state success | DEC-025 / Q-T15 |

These are planned fixtures, not formal AC IDs, executed tests or pass results. Host prototypes remain separately gated; no benchmark or payload threshold is introduced.
