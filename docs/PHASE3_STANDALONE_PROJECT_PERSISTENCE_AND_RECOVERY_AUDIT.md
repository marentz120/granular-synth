# Phase 3 Standalone Project Persistence and Recovery Audit

**Version:** 0.1 — Standalone-first persistence architecture, 2026-11-28  
**Status:** Architecture proposal and validation design only. No file format, framework, filesystem durability claim, numeric limit, implementation or test execution is approved.  
**Authority:** DEC-025/042/043; companion `SAMPLE_AND_STATE_LIFECYCLE_SPECIFICATION.md`, `PHASE3_STANDALONE_DEVICE_AND_APP_LIFECYCLE_AUDIT.md`, `PHASE3_INTERFACE_CONTRACTS.md`, `PHASE3_API_AND_SIGNAL_FLOW_SPECIFICATION.md` and approved R1 product specification.

## 1. Purpose and scope

This audit closes the Standalone-specific persistence design gap left by the generic sample/state lifecycle specification. The macOS Standalone project is the active persistence boundary under DEC-043. AU/VST3 state callbacks, host stream behavior, host save triggers and host-specific dirty-state notification are explicitly out of scope until the Standalone readiness gate.

The design must preserve the approved product rules:
- **DEC-025:** every unsaved recording buffer required by the project is persisted with the document; ordinary library samples remain external references and support relink/collect.
- **DEC-042:** Freeze is a Source Snapshot Freeze; its immutable source snapshot and required metadata persist with the document. Recording continues independently.
- A failed, partial, stale or reduced payload is never reported as a successful save.
- Device loss, application termination and save failure do not silently discard the open document or valid captured content.

This audit recommends a coherent project transaction model. It does not approve an exact byte-level container, codec, maximum project size, autosave cadence, backup count or crash-durability guarantee.

## 2. Persistence inventory and ownership

| Data | Persistence class | Project owner | Required behavior |
|---|---|---|---|
| Patch, layers, engine selection and parameter values | Structured document state | Project document | Versioned and migrated deterministically |
| Sequencer patterns, chains, performance sets and project musical configuration | Structured document state | Project document | Round-trip without relying on current device availability |
| Unsaved layer/master recording buffers | Required embedded audio chunks | Project document | Include all committed frames represented by the captured generation |
| Freeze source snapshots | Required embedded audio chunks + snapshot metadata | Project document | Preserve immutable source generation, range and layer association |
| Ordinary library samples | External asset references | Asset library; referenced by project | Stable identity/content hash, relink and collect |
| Waveform/analysis caches | Rebuildable derived data unless a product requirement says otherwise | Cache service | May be omitted and regenerated; never treated as authoritative audio |
| Physical input/output device selection | Application preference | Application preferences | Not portable project content; missing device must not invalidate project |
| OS handles, callback pointers, runtime voices, render scratch, active note identities | Ephemeral runtime state | Runtime services | Never serialized |

**Invariant:** the project file contains all information needed to reconstruct the saved musical/document state and every DEC-025/DEC-042 required audio payload, while external library assets remain explicitly resolvable dependencies.

### 2.1 Embedded audio manifest

Each required embedded audio chunk needs a manifest record containing, at minimum:
- stable chunk identity and semantic role (recording or Freeze snapshot);
- owning layer or master recorder;
- source/recording generation and committed frame range;
- sample rate, channel count, sample representation and frame count;
- stored and decoded byte lengths;
- required/optional flag and integrity digest;
- relationship to the document generation and, for Freeze, the frozen source generation/range.

The manifest must be sufficient to reject missing, duplicate, truncated, out-of-range or mismatched required chunks before runtime publication. Do not infer chunk meaning from filename or ordering.

## 3. Project container recommendation

### 3.1 Candidate comparison

| Candidate | Strengths | Risks / costs | Assessment |
|---|---|---|---|
| Single project file with versioned header, manifest and binary chunks | One user-visible artifact; straightforward Save As, backup, copy and atomic-replacement workflow; all required audio can be verified as one document | Large rewrites on save; temporary peak disk space; exact framing and recovery protocol must be specified | **Recommended R1 direction** |
| Directory/package containing manifest and separate audio files | Easier partial asset replacement and potentially lower rewrite cost | Folder-level atomic replacement is more complex; users can move/delete internal files; backup/sync tools may observe partial package updates | Defer unless measured project-size/save-time evidence requires it |
| Database-backed project | Transactional updates and indexed metadata | More moving parts, migration/repair complexity, user-facing portability and backup behavior need separate design | Not justified for R1 without evidence |

**Recommendation:** use one self-contained project file as the R1 user-facing document, internally framed as a versioned header + UTF-8 manifest + binary payload chunks + completion footer. This aligns with the existing Q-T15 candidate without adopting any AU/VST3 stream assumptions. The exact extension, magic bytes, byte order, field widths, manifest encoding details, digest algorithm and compression remain engineering decisions.

Do not base64-encode audio into the manifest. Keep structured metadata and binary payload extents distinct. A future format change requires a versioned migration path; do not silently reinterpret unknown required features.

### 3.2 Container validity

A project candidate is valid only when:
1. Header and declared container version are recognized.
2. Manifest length and every chunk extent are within the actual file bounds using checked wide arithmetic.
3. Required feature flags and schema version are supported.
4. Every required chunk is present exactly once and matches its declared length and integrity metadata.
5. Audio metadata is internally consistent with decoded payload length and frame/channel/sample representation.
6. A valid completion footer is present and agrees with the manifest/container generation.

A missing footer, short write, truncated chunk, digest mismatch or unsupported required feature means **incomplete/invalid candidate**. It must not be loaded as a reduced-success project.

## 4. Save transaction

### 4.1 Generations

Maintain distinct monotonic identifiers:
- `DocumentGeneration`: latest persistent in-memory document mutation.
- `SnapshotGeneration`: immutable coherent snapshot selected for a save.
- `CommittedSaveGeneration`: latest generation whose complete candidate has been verified and committed to the destination.
- `PendingSaveGeneration`: newest document generation not yet committed.
- Per-recorder `RecordingGeneration` and committed-frame watermark.
- Per-layer `FreezeSnapshotGeneration` and source-generation/range tuple.

A save of generation N may succeed while the document advances to N+1. In that case N is committed, but the document remains dirty because N+1 is pending. A save must never clear dirty state by comparing only a boolean or by assuming the current document still equals the captured snapshot.

Transient UI meters, playhead motion and ordinary transport progression are not automatically persistent mutations. Persistent musical edits, parameter changes, committed recording frames, recording metadata changes, Freeze commits/thaws that alter saved source state, and asset relink/collect changes advance the document generation according to the product-state ownership contract. Exact mutation classification must be reconciled with the parameter registry and UI workflow before implementation.

### 4.2 Snapshot capture

1. Request a snapshot generation from the document coordinator.
2. Capture structured document state as an immutable snapshot; do not serialize mutable UI or DSP objects directly.
3. For each active/committed recorder, capture a source generation and latest fully committed frame watermark. Exclude an in-flight partial audio block.
4. For every rolling recording buffer, acquire a bounded retention lease or prepare an immutable copy before an off-thread serializer reads it. A watermark alone does not prevent ring-wrap overwrite.
5. Include all required DEC-025 recording chunks and DEC-042 Freeze chunks in the same document snapshot transaction.
6. If any required chunk cannot be retained or validated, fail the snapshot; do not omit it and do not mark the document clean.
7. Release leases and staging memory only after all serializer/copy readers have stopped, including cancellation and failure paths.

Snapshot acquisition must not block the render callback, allocate/free memory there, perform file I/O there or wait for a disk worker. Recording continues in its separate writable region while a stable snapshot is retained, as required by the existing lifecycle contract.

### 4.3 Disk commit

Recommended transaction:
1. Validate destination and available storage estimate off-thread. Treat free-space estimates as advisory; handle later write failure.
2. Create a uniquely named temporary candidate in the same directory/volume as the destination, so the eventual replacement can use the platform's same-volume replacement semantics.
3. Write header, manifest and all chunks; write the completion footer last.
4. Flush and close using the selected macOS filesystem durability sequence. The exact calls and guarantee must be verified for the chosen implementation and supported filesystems.
5. Re-open the candidate and run the complete container-validity checks from §3.2.
6. Replace the previous project using a platform-supported atomic replacement operation. Never delete the old project first.
7. Only after replacement succeeds, advance `CommittedSaveGeneration` and report Save success.
8. Retain or clean up prior versions/recovery artifacts according to an explicit retention policy; cleanup must never race the only known-good project.

If any step before replacement fails, preserve the previous project and leave the document dirty. If replacement outcome is ambiguous (for example, process interruption around the commit boundary), next launch must inspect and validate all candidates rather than guessing from filenames or timestamps alone.

**Durability wording:** atomic namespace replacement and durable persistence across sudden power loss are different guarantees. Do not claim power-loss durability until file flush, directory metadata flush and filesystem behavior are verified on the supported macOS/filesystem matrix.

## 5. Autosave and recovery

### 5.1 Autosave policy

Autosave uses the same snapshot and container-validation rules as explicit Save. It is not allowed to create a weaker payload or bypass DEC-025/042. Autosave cadence, trigger policy, retention count and storage quota are intentionally open until workload and UX requirements are defined.

Candidate policy to evaluate:
- periodic autosave while the document is dirty;
- event-driven autosave after meaningful structural operations (e.g. committed recording/Freeze) when resource conditions permit;
- no autosave attempt may stall audio or delay a real-time callback;
- autosave writes a distinct recovery candidate and never silently replaces the last explicit-save file.

### 5.2 Recovery discovery

At launch, inspect known recovery locations and classify candidates:
- last explicit project save;
- complete, verified autosave/recovery candidates;
- incomplete temporary writes;
- corrupt candidates;
- candidates with unsupported future schema/features.

Present only validated candidates as restorable options, with timestamp, generation and integrity status. Incomplete/corrupt candidates may be reported for diagnostics but must not be offered as valid restores. Never silently overwrite the explicit save with a recovered candidate.

After the user selects a recovery candidate, restore it through the same preflight validation, asset resolution, peak-memory admission and generation-safe runtime publication as an ordinary open.

## 6. Open, restore and migration transaction

1. Read the header and bounded manifest before allocating large audio buffers.
2. Reject unsupported future schemas and unknown required features; ignore unknown optional fields only where the schema explicitly permits it.
3. Validate all chunk extents and integrity metadata before decoding/publishing.
4. Resolve external assets by stable identity/content hash. Missing files become explicit relink-required assets; a different hash requires user confirmation.
5. Reserve peak memory for decoded required payloads, current runtime coexistence, Freeze retention, recording buffers and migration/staging copies.
6. Decode and migrate off-thread into a candidate document/runtime. Migration is deterministic, ordered and metadata-first; audio conversion is a separate bounded operation.
7. Validate cross-references, layer ownership, frame ranges, sample metadata and required DEC-025/042 payload completeness.
8. Publish the complete candidate at a safe point as one new document/runtime generation.
9. Only after successful publication make the candidate current. If any validation, decode, admission or publication step fails, preserve the prior active document/runtime.

Do not attempt destructive best-effort migration, silent truncation, substitution of missing embedded audio with silence, or automatic downgrade to an older schema.

## 7. External assets, relink and collect

- Ordinary library samples remain external references; this audit does not change DEC-025.
- Store stable asset identity, content hash and original URI/path as metadata. A path is a locator, not identity.
- Relink first offers exact content-hash matches. If no exact match exists, require explicit user selection and confirmation for mismatched content.
- Collect copies referenced library assets to a user-selected project/package location, verifies copied content, and only then updates the project's references.
- Never mutate or move the original library source as a side effect of collect.
- A missing external sample is distinct from corruption of an embedded recording/Freeze chunk. Report and recover them differently.
- Rebuildable waveform/analysis caches may be omitted from the authoritative save and regenerated; failure to rebuild a cache must not corrupt or invalidate authoritative audio.

## 8. Failure matrix

| Failure | Required outcome |
|---|---|
| Disk full / write permission denied | Save fails visibly; old project remains; document remains dirty |
| Snapshot lease unavailable / ring-wrap risk | Snapshot fails before reading unstable frames; recording continues safely; no reduced payload |
| Required recording or Freeze chunk missing | Candidate invalid; no successful Save or Restore |
| Short write / process interruption | Missing completion footer or invalid extent rejects candidate |
| Digest mismatch / corrupt chunk | Candidate rejected or opened only through an explicit recovery policy that preserves required data; never silently replace audio |
| Unknown required schema feature | Reject safely; preserve source file unchanged |
| Missing external library sample | Open with explicit relink state; preserve all unrelated valid document state |
| Save N races with edit/recording N+1 | N may commit; N+1 remains dirty |
| Memory admission failure on open/restore | Reject candidate before publication; current document remains active |
| Crash around replacement | On next launch validate destination, temp and recovery candidates; never infer success from filename alone |
| Autosave fails | Keep explicit save authoritative; retain dirty state and report recovery/autosave issue |

## 9. Standalone acceptance fixture design

Planning only; no implementation or tests executed. These fixtures refine DOC-01…DOC-10 from the Standalone lifecycle audit.

| ID | Scenario | Observable pass condition |
|---|---|---|
| PERSIST-01 | Save project with active/committed layer and master recordings | All committed frames up to captured watermarks and required metadata round-trip |
| PERSIST-02 | Save while recording continues and ring wraps | Snapshot contains only the captured source generation/range; no overwritten or mixed-generation frames |
| PERSIST-03 | Save project with four Freeze snapshots and ongoing independent recording | All four frozen source snapshots persist; recording continues independently; no snapshot mutation |
| PERSIST-04 | Force failure before footer write | Candidate rejected; previous explicit save remains authoritative |
| PERSIST-05 | Force failure after footer but before replacement | Candidate may be recoverable only after full validation; previous destination remains intact until replacement |
| PERSIST-06 | Force failure at replacement boundary / relaunch | Recovery logic identifies valid destination/candidate generations without assuming which write won |
| PERSIST-07 | Save N while document advances to N+1 | N commits only as N; dirty indicator remains until N+1 commits |
| PERSIST-08 | Missing/corrupt required recording or Freeze chunk | Save/restore cannot claim full success or substitute silence |
| PERSIST-09 | Missing external library asset | Document opens with explicit relink state; embedded recordings and Freeze payload remain intact |
| PERSIST-10 | Collect external assets | Copied bytes verify before project references are updated; originals remain unchanged |
| PERSIST-11 | Open old supported schema | Deterministic migration succeeds without mutating source file; migrated candidate validates before publication |
| PERSIST-12 | Unknown future required feature | Restore rejects safely and leaves active document/source file unchanged |
| PERSIST-13 | Disk-full / permission failure during explicit Save or autosave | Last explicit save remains valid; dirty state and error are visible |
| PERSIST-14 | Memory admission fails during restore | Candidate rejected before publication; currently open document remains active |
| PERSIST-15 | Autosave candidate and explicit save both exist | User is offered validated recovery choice; explicit save is not silently overwritten |

No thresholds, maximum file size, autosave interval, retention count, compression ratio, save-time target or crash-durability claim is approved by these fixtures.

## 10. Open engineering decisions and evidence gates

| Gate | Required decision/evidence | Constraint |
|---|---|---|
| Q-T15 container framing | Exact header/manifest/chunk/footer layout, byte order, widths and digest | Choose only after parser bounds and migration model are specified |
| Audio encoding | PCM representation and optional lossless compression policy | No lossy encoding for required unsaved recording/Freeze content without a new product decision |
| Peak disk space | Worst-case temporary + current project + recovery/backup coexistence | Must be modeled from measured maximum project workload |
| Filesystem durability | Supported macOS filesystems and flush/replacement guarantees | No blanket power-loss guarantee without tests/evidence |
| Autosave | Cadence, triggers, retention and storage cap | Must not interfere with real-time work |
| Backup/version retention | Number, cleanup and user recovery UX | Never delete the only known-good project |
| Project extension/MIME | User-facing naming and document registration | Can be selected with packaging/UX design |
| Multi-document policy | Whether multiple projects can remain open | Existing lifecycle audit correctly leaves this undecided |
| Corruption recovery | Whether partial non-required data can be salvaged | Required DEC-025/042 audio must never be silently omitted |

Host-specific AU/VST3 callbacks, IBStream, host save triggers, plugin dirty-state APIs and host compatibility matrices remain deferred under DEC-043 and are not Standalone blockers.

## 11. Traceability to existing lifecycle contract

- DOC-01/02/06/10 in `PHASE3_STANDALONE_DEVICE_AND_APP_LIFECYCLE_AUDIT.md` are refined by PERSIST-08/09/14 and the restore transaction in §6.
- DOC-03/04/05/08 are refined by the save commit and generation rules in §4 and the recovery model in §5.
- DOC-09 is preserved: project persistence is independent of audio-device availability.
- DEC-025 and DEC-042 are preserved without weakening their required payload.
- IF-06/IF-07/IF-11/IF-12 validation obligations remain applicable; this document narrows the active delivery context to Standalone.

This document is a Phase 3 architecture proposal and acceptance-design artifact. It is not implementation authorization, a test report, a selected binary ABI or a final file-format decision.

## 12. Persistent ownership handoff across Save, Restore and Collect — 2026-11-29

Normative cross-domain matrix: [Per-Domain Ownership Transfer and Persistent Resource Lifecycle Matrix](PHASE3_PER_DOMAIN_OWNERSHIP_TRANSFER_AND_PERSISTENT_RESOURCE_LIFECYCLE_MATRIX.md).

- A Save root owns its immutable snapshot descriptor and staging candidate. The Project File Store becomes owner only after all required chunks are written, validated and the selected replacement transaction is verified. Runtime recording, Freeze and sample allocations retain their existing owners.
- Each serializer, copy and export reader holds an independent generation-bound lease. Save completion, cancellation or a later document generation does not release another reader or mark a newer generation clean.
- Restore/migration leaves the source file and current runtime authoritative while a root-owned candidate is decoded, migrated and validated. Only complete safe-point publication transfers the candidate to Active Project Runtime; failure disposes the candidate after child/reader quiescence and leaves the prior runtime/source file unchanged.
- Collect creates a separate candidate copy. The project reference changes only after copied content is verified; the original library source is not moved or mutated. Relink uses stable identity/content evidence, not path equality alone.
- A root closing with a retained recording/Freeze/project payload must commit its persistent-owner handoff before root-local allocation/disposal identity is released. File durability and crash-recovery semantics remain Q-T15.
- The Standalone persistence audit continues to require its document payload; this section does not broaden the DAW-specific DEC-025 wording or choose a container/codec.
- RES-DOMOWN-07/08/12…15 are planned fixtures only. No file format, migration ABI, durability guarantee or numeric peak-disk bound is selected.


## 13. Cross-namespace save/restore/collect transaction boundary — 2026-11-30

Normative companion: [Cross-Namespace Transaction Commit, Partial Activation & Recovery Proof](PHASE3_CROSS_NAMESPACE_TRANSACTION_COMMIT_AND_PARTIAL_ACTIVATION_RECOVERY_PROOF.md).

- Save/Autosave is a durable/external-commit transaction: immutable snapshot generation, independent serializer leases, staged candidate, required-payload verification, replacement outcome and dirty-generation reconciliation remain distinct participants.
- An ambiguous replacement acknowledgement is OutcomeUnknown. Recovery inspects/reconciles the same save identity and exact candidate/destination; it does not create a second logical save or mark a newer document generation clean.
- Restore/migration remains a single-authority atomic publication: the source file and current runtime remain authoritative until the complete candidate, required assets and migrated state validate and publish together. Partial decode/preparation is never active-project state.
- Collect keeps the original library source and project references unchanged until the copied candidate verifies; project-reference update is a separate exact commit. A partial copy remains a candidate, not a completed collect.
- Persistent ownership transfer retains the same TransferID/ResourceID/Generation across OutcomeUnknown and root close; root-local replay compaction cannot precede validated transfer.

This section does not select a container/codec, filesystem durability guarantee, maximum project size, recovery UX or host persistence behavior. Q-T15 remains open; AU/VST3 host state work remains deferred under DEC-043.
