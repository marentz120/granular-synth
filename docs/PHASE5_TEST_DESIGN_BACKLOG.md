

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


## 17. Cross-host VST3 state failure fixtures

The protocol and evidence record are defined in [PHASE3_VST3_STATE_FAILURE_PROPAGATION_EVIDENCE_PROTOCOL.md](PHASE3_VST3_STATE_FAILURE_PROPAGATION_EVIDENCE_PROTOCOL.md). The following are planned fixtures only; they are not formal AC IDs or executed tests.

| Fixture family | Stimulus | Required observable/assertion | Gate |
|---|---|---|---|
| VST3-SR-01 | Component getState success | Complete component container and required recording/Freeze chunks emitted | DEC-025/042 |
| VST3-SR-02 | Component getState write error after prefix | Non-success callback result; partial container never reported complete | Q-T15 |
| VST3-SR-03 | Controller getState failure after component success | Component/controller results and host save outcome recorded separately | Q-P09 |
| VST3-SR-04 | Truncated/corrupt component setState input | Candidate rejected; previous runtime preserved | DEC-025 |
| VST3-SR-05 | Positive short reads | Exact declared bytes reconstructed without omission/duplication | Q-T15 |
| VST3-SR-06 | Zero-progress read before declared end | Bounded termination; no spin; restore rejected | Q-T15 |
| VST3-SR-07 | Positive short writes | Exact bytes emitted over bounded calls | Q-T15 |
| VST3-SR-08 | Zero-progress or failing write | Non-success; partial output not reported complete | Q-T15 |
| VST3-SR-09 | Seek/tell failure, wrong position or int64 overflow | Stream operation rejected without offset alias | Q-T15 |
| VST3-SR-10 | Controller setComponentState/setState failure | Separate outcomes; no duplicate parameter echo or component mutation | Q-P09 |
| VST3-SR-11 | Component/controller generation mismatch | Controller cannot mirror a different component generation | Q-T15 |
| VST3-SR-12 | Offline state callback shares process thread | No lock/wait/unbounded work; context recorded | GS-NFR-001 |
| VST3-SR-13 | Memory admission rejects candidate | Previous runtime and required payloads remain authoritative | GS-NFR-001 |
| VST3-SR-14 | Save/reopen in Live, Bitwig and REAPER | Host result and exact required-payload round-trip captured | Q-P09 |

Host prototypes remain separately gated. No test execution, benchmark, error-code mapping or payload threshold is introduced.


## 17. Cross-host VST3 state failure fixtures

The protocol and evidence record are defined in [PHASE3_VST3_STATE_FAILURE_PROPAGATION_EVIDENCE_PROTOCOL.md](PHASE3_VST3_STATE_FAILURE_PROPAGATION_EVIDENCE_PROTOCOL.md). The following are planned fixtures only; they are not formal AC IDs or executed tests.

| Fixture family | Stimulus | Required observable/assertion | Gate |
|---|---|---|---|
| VST3-SR-01 | Component getState success | Complete component container and required recording/Freeze chunks emitted | DEC-025/042 |
| VST3-SR-02 | Component getState write error after prefix | Non-success callback result; partial container never reported complete | Q-T15 |
| VST3-SR-03 | Controller getState failure after component success | Component/controller results and host save outcome recorded separately | Q-P09 |
| VST3-SR-04 | Truncated/corrupt component setState input | Candidate rejected; previous runtime preserved | DEC-025 |
| VST3-SR-05 | Positive short reads | Exact declared bytes reconstructed without omission/duplication | Q-T15 |
| VST3-SR-06 | Zero-progress read before declared end | Bounded termination; no spin; restore rejected | Q-T15 |
| VST3-SR-07 | Positive short writes | Exact bytes emitted over bounded calls | Q-T15 |
| VST3-SR-08 | Zero-progress or failing write | Non-success; partial output not reported complete | Q-T15 |
| VST3-SR-09 | Seek/tell failure, wrong position or int64 overflow | Stream operation rejected without offset alias | Q-T15 |
| VST3-SR-10 | Controller setComponentState/setState failure | Separate outcomes; no duplicate parameter echo or component mutation | Q-P09 |
| VST3-SR-11 | Component/controller generation mismatch | Controller cannot mirror a different component generation | Q-T15 |
| VST3-SR-12 | Offline state callback shares process thread | No lock/wait/unbounded work; context recorded | GS-NFR-001 |
| VST3-SR-13 | Memory admission rejects candidate | Previous runtime and required payloads remain authoritative | GS-NFR-001 |
| VST3-SR-14 | Save/reopen in Live, Bitwig and REAPER | Host result and exact required-payload round-trip captured | Q-P09 |

Host prototypes remain separately gated. No test execution, benchmark, error-code mapping or payload threshold is introduced.
