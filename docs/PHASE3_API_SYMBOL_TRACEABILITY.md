

## 18. Cross-host AU save/restore evidence traceability

| Requirement / decision | Candidate operation or evidence record | Required observable contract | Gate |
|---|---|---|---|
| DEC-025 | **AUDocumentRoundTripOracle.compareRequiredChunks** | Complete document-kind manifest and exact required recording payload bytes after reopen | AU-SR-01 / Q-P09 |
| DEC-025 | **AUHostSaveFailureRecord.captureGetterAndHostOutcome** | AUv3 nil or AUv2 OSStatus remains separate from host-visible save result and on-disk state | AU-SR-02/03 / Q-T15 |
| DEC-025 | **AUDocumentRestoreFallbackOracle.validateContainerKind** | ClassInfo fallback passes only when required document chunks are present | AU-SR-04/05 |
| DEC-025 / DEC-042 | **AUFreezePayloadIdentityOracle.compareSourceRange** | Original Source Snapshot generation/range and bytes survive document round-trip | AU-SR-08 |
| GS-NFR-008 | **AUCFStateOwnershipRecord.trackOwnedReferences** | Every owned CF object is released; actual nested payload materialization is recorded | AU-SR-09 |
| Q-P09 | **AUHostWorkflowEvidence.pinEnvironmentAndWorkflow** | Exact host/build/OS/architecture, AU path, Save/Save As/autosave/preset workflow and reopen outcome | AU-SR-06 |
| DEC-025 | **AUCaptureBoundaryEvidence.compareTokenAndWatermarks** | All required recording/Freeze sources map to one coherent capture token | AU-SR-07 |

These are candidate evidence operations, not production API or ABI commitments. The 124-row R1 inventory and 124/124 acceptance/release-gate links (121 direct AC rows + 3 release-gate-only NFRs) are unchanged; no AC IDs or formal test IDs are created.


## 19. Cross-host VST3 state failure evidence traceability

| Requirement / decision | Candidate operation or evidence record | Required observable contract | Gate |
|---|---|---|---|
| DEC-025 / DEC-042 | **VST3ComponentStateRoundTripOracle.compareRequiredChunks** | Component stream contains every required recording/Freeze chunk with exact identity and bytes after reopen | VST3-SR-01/14 |
| Q-T15 | **VST3StreamProgressRecord.captureReadWriteSeekTell** | Per-call tresult, requested/actual bytes and checked int64 positions; no false completion | VST3-SR-02/05…09 |
| DEC-025 | **VST3ComponentRestoreTransaction.validateAndPublish** | Complete validated candidate only; failed stream/integrity/admission preserves prior runtime | VST3-SR-04/13 |
| Q-P09 | **VST3HostSaveFailureRecord.captureComponentControllerAndHostOutcome** | Component and controller callback results remain separate from host-visible save/reopen result | VST3-SR-02/03/14 |
| Q-T15 / Q-P09 | **VST3ControllerMirrorRecord.compareComponentGeneration** | Controller mirrors same component generation without duplicate host parameter writes | VST3-SR-10/11 |
| GS-NFR-001 | **VST3StateCallbackContextRecord.captureModeAndThread** | Realtime/offline callback context and render overlap are observed; no render wait/unbounded work | VST3-SR-12 |

These are candidate evidence operations, not production API/ABI commitments. The 124-row R1 inventory and 124/124 acceptance/release-gate links (121 direct AC rows + 3 release-gate-only NFRs) are unchanged; no AC IDs are created.



## 20. VST3 non-parameter dirty-state notification traceability

| Requirement / decision | Candidate operation or evidence record | Required observable contract | Gate |
|---|---|---|---|
| DEC-025 | **VST3DirtyGenerationRecord.advanceOnPersistedMutation** | Committed recording/structural document changes advance generation; transient render observations do not | VST3-DS-01/03 |
| DEC-025 / DEC-042 | **VST3DirtySnapshotRaceOracle.compareLiveAndSnapshotGeneration** | Newer recording/Freeze generation survives a getState snapshot and is reasserted after callback | VST3-DS-07 |
| GS-NFR-001 | **VST3DirtyNotificationContextRecord.captureThreadAndConnection** | setDirty occurs only UI-thread & Connected; no render/offline process call | VST3-DS-02/08/09 |
| Q-P09 | **VST3ComponentHandler2CapabilityRecord.captureInterfaceAndResult** | Optional interface presence/absence and raw setDirty tresult recorded per host/build | VST3-DS-05/06 |
| Q-P09 / DEC-025 | **VST3HostDirtySaveRoundTripOracle.compareDirtySaveAndReopen** | Project dirty indication, save invocation, on-disk result and exact required payload round-trip separated | VST3-DS-10/11 |

These are candidate evidence operations, not production API/ABI commitments. The 124-row R1 inventory and 124/124 acceptance/release-gate links (121 direct AC rows + 3 release-gate-only NFRs) are unchanged; no AC IDs are created.
