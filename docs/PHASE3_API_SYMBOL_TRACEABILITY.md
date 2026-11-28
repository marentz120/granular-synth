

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

These are candidate evidence operations, not production API or ABI commitments. The 124-row R1 inventory and 53/124 acceptance/release-gate baseline are unchanged; no AC IDs or formal test IDs are created.
