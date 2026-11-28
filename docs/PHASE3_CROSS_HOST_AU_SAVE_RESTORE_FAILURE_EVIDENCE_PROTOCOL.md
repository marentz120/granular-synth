# Phase 3 Cross-Host AU Save/Restore Failure Evidence Protocol

**Version:** 0.1 — host-observable AU save/restore failure protocol, 2026-11-28  
**Status:** Documentation and future test protocol only. No host prototype or test execution.  
**Authority:** DEC-025, DEC-042, IF-12, Q-T15, Q-P09 and the AU State Failure Signalling audit.  
**Scope:** AU instances in Logic Pro, Ableton Live and REAPER. Bitwig is tracked as a VST3 host and is intentionally outside this AU-only matrix.

## 1. Purpose

This protocol converts the current AU API and host-documentation findings into a reproducible evidence procedure for the unresolved question: can each target AU host preserve a complete DEC-025 document state, and how does it expose save or restore failure?

The protocol is not a claim that any host has been tested. It is not authorization to build a host prototype, inject failures, run a benchmark or change product behavior.

## 2. Evidence classes

Every statement and result must carry one of these classes:

| Class | Meaning | What it can establish |
|---|---|---|
| API | Normative Apple API contract | Property type, bridge target, return type, documented fallback |
| Host documentation | Public host manual or support document | Documented user workflow and stated persistence behavior |
| Observed host | Reproducible result from a pinned host build and AU component | Actual callback path, host-visible failure, project round-trip and payload integrity |
| Unknown | No adequate evidence | Must remain open; do not infer from another class |

This run adds API and host-documentation evidence only. There are no Observed host results.

## 3. Non-negotiable DEC-025 / DEC-042 invariants

1. A successful DAW document-state payload contains every required unsaved recording buffer and every required persisted Freeze payload.
2. Each Freeze payload retains the approved immutable Source Snapshot identity, source generation and frame range. It is not recaptured from the live recording ring during save.
3. Existing library samples remain external references with relink/collect behavior; this protocol does not embed the whole library.
4. Active MIDI note identities, AU member-channel leases and transient render state are not serialized as persistent document state.
5. Missing, stale, truncated, corrupt or unretained required audio is not a successful document state.
6. A parameter-only preset fallback is not a complete document restore when required recording or Freeze chunks are absent.
7. DEC-025 cannot be weakened to accommodate a host's undocumented or inadequate failure behavior.

## 4. AU API facts and boundaries

### 4.1 Document state versus user preset

- AUAudioUnit.fullState is a persistable dictionary used for user presets and may be used by hosts for documents.
- AUAudioUnit.fullStateForDocument is the document-specific dictionary property. Apple states that subclasses which do not implement it interface through fullState instead.
- The adapter must make the document/preset distinction explicit. It must not accidentally report a preset-only dictionary as a complete DEC-025 document state.
- These properties do not specify a maximum payload size, a host save deadline or a universal callback thread.

### 4.2 AUv3 and AUv2 failure surfaces

- AUv3 dictionary getters are nullable and do not expose a separate OSStatus, throws or NSError return in their property signature.
- AUv3 nil-to-AUv2 bridge mapping and host save behavior are undocumented in the reviewed API material.
- AUv2 AudioUnitGetProperty returns OSStatus. This establishes an API-level result, not host-level rollback or save cancellation.
- ClassInfoFromDocument-to-ClassInfo fallback is documented for document restore when the document property errors or is not implemented. It is not a save-time rollback rule.
- An AUv2 CF object returned by AudioUnitGetProperty is an owned reference and must be released. This does not establish whether nested audio Data is deeply copied.

## 5. Host evidence matrix — current documentary status

| Host / format | Publicly documented persistence fact | Save failure behavior | Restore fallback behavior | Current status |
|---|---|---|---|---|
| Logic Pro / AU | Plug-in settings are stored with the project and recalled on reopen; user settings can also be saved separately | Not documented for AUv3 nil or AUv2 non-success OSStatus | Not established for DEC-025 payloads | API + host documentation only |
| Ableton Live / AU | Live supports AU; the manual documents per-instance parameter-panel assignments saved with the Set and a separate AU preset workflow; this does not prove arbitrary opaque plug-in state payload round-trip | Not documented for AUv3 nil, AUv2 OSStatus or incomplete opaque audio payload | Not established for required document chunks | API + host documentation only |
| REAPER / AU | The user guide documents FX workflows and project persistence generally; reviewed VST compatibility controls are not proof of AU failure semantics | Not documented for AU getter failure or required binary payload truncation | Not established for required document chunks | API + host documentation only |
| Bitwig / VST3 | Not an AU target in this protocol; project plugin-state storage is documented separately | Out of scope here | Out of scope here | VST3 follow-up protocol |

No row is certified. Public documentation that a plug-in setting is saved does not prove that arbitrary large recording/Freeze payloads are accepted or that a failed getter aborts project save.

## 6. Controlled fixture payload

The future authorized test fixture should contain:

- A document-kind marker distinct from a preset-kind marker.
- Four different per-layer parameter sentinels, so wrong-instance or stale-state restoration is detectable.
- Every unsaved per-layer recording buffer and the unsaved stereo master recording required by the scenario.
- One persisted Freeze payload per applicable layer, all carrying their original approved Source Snapshot generation/range.
- A manifest enumerating required chunk IDs, chunk roles, byte lengths and source identity metadata.
- External library sample references that must remain references, not silently become embedded audio.
- No active MIDI note IDs, AU member-channel lease IDs or transient render pointers.

Use exact byte comparison after decode for fixture payload verification. A test-only digest may be recorded for convenience, but this protocol does not select the product checksum algorithm or serialization format.

Use representative payload sizes derived from actual product capture scenarios when a prototype is later authorized. Do not invent a maximum supported size or present a size sweep as a benchmark.

## 7. Evidence procedure

### A. Pin the environment

Record host name and exact version/build, macOS version/build, CPU architecture, AU component subtype and version, AUv3 versus bridged AUv2 path, project format, plugin instance count and test-fixture revision. Do not combine results from different host builds.

### B. Successful document round-trip

1. Create a new project and instantiate one AU instance.
2. Load the controlled fixture with distinct layer sentinels, required unsaved recording chunks and Freeze source identities.
3. Save the project, close it, reopen it and restore the instance.
4. Capture the document-state container kind and required-chunk manifest before and after the round-trip.
5. Compare every required chunk's identity, byte length, exact decoded bytes and Freeze source generation/range.
6. Record missing, duplicated, substituted or stale chunks as failures, even if ordinary parameters appear correct.

### C. AUv3 nil failure path

In a future authorized prototype only, make the document getter return nil while a prior valid project state exists and the current fixture has changed.

Record separately:
- Whether the host displays a save error.
- Whether the project is marked dirty or saved.
- Whether the on-disk project changed.
- Whether autosave or Save As follows a different path.
- Whether the host retries, falls back or silently retains the previous state.
- What is restored after close/reopen.

Do not infer that nil means save cancellation.

### D. AUv2 OSStatus failure path

In a future authorized prototype only, return a documented non-success result from the ClassInfoFromDocument getter.

Record the exact result, host-visible save outcome, project-file change and reopened state. Do not choose a status constant in this protocol and do not infer rollback from the existence of OSStatus.

### E. Document restore fallback

Make ClassInfoFromDocument unavailable or failing while ClassInfo contains a valid preset-kind payload.

Observe whether the host invokes the documented fallback. Then verify the restored container kind and required-chunk manifest. If required DEC-025 chunks are absent, the result is an incomplete document restore, not a pass.

### F. Preset/document separation

Save a user preset and a DAW document separately. Verify that preset scope is not silently substituted for document scope. The user-preset inclusion of recordings/Freeze remains open under Q-T15; this protocol does not decide it.

### G. Capture freshness and active recording

Run the successful round-trip fixture while recording is active. Record the one coherent capture-boundary token, per-source generation and committed-frame watermark. Verify the saved payload matches that boundary and does not contain post-boundary mutable data or omit required committed frames.

### H. Ownership and repeated access

For AUv2, repeat state reads and release every returned CF object according to the Get ownership rule. Record actual nested Data materialization/copy behavior only when observed. No deep-copy multiplier is assumed.

### I. Workflow variants

Record separate outcomes for ordinary Save, Save As, autosave/recovery, project close/reopen, project duplication and user-preset save/load. A pass in one workflow does not imply a pass in another.

## 8. Acceptance oracles

| Oracle | Pass condition | Failure classification |
|---|---|---|
| AU-DOC-01 complete save | Host reports a completed save and reopened document contains every required chunk with matching identity and bytes | DEC-025 compatibility failure if any required payload is missing/stale |
| AU-DOC-02 truthful failure | An injected getter failure is not silently represented as a newly completed state containing incomplete data | Host failure-signalling limitation if host reports success with incomplete state |
| AU-DOC-03 restore fallback | Any ClassInfo fallback is accepted only if the restored container satisfies the document-kind and required-chunk manifest | Incomplete document restore |
| AU-DOC-04 freshness | All required sources correspond to one coherent capture-boundary token | Torn/stale snapshot |
| AU-DOC-05 Freeze identity | Freeze bytes and original Source Snapshot generation/range survive unchanged | DEC-042 persistence failure |
| AU-DOC-06 preset isolation | Preset behavior is recorded separately and never counted as document-state evidence | Scope confusion |
| AU-DOC-07 ownership | Every owned CF reference is released; observed payload copies are accounted for | Ownership or memory-accounting defect |

A host that cannot preserve the required payload and offers no reliable failure path is a compatibility blocker. Do not solve this by omitting required audio, returning a stale snapshot or treating a preset fallback as a document success. Any alternative persistence mechanism would require separate architecture and owner review.

## 9. Required evidence record

Every observed case must include:

- Case identifier and fixture revision.
- Host/version/build, macOS version/build, architecture and AU bridge path.
- Project workflow (Save, Save As, autosave, reopen, preset).
- API surface invoked and observed callback thread/overlap.
- Getter result (dictionary present/nil or exact OSStatus), with no inferred mapping.
- Host-visible result and project dirty/on-disk state.
- Before/after container kind and required-chunk inventory.
- Per-chunk identity, byte length, exact-byte comparison and Freeze source identity.
- Restore fallback path, if any.
- CF ownership observations.
- Evidence class, reproducibility notes and unresolved ambiguity.

Do not record callback duration as a performance claim; this protocol is not a benchmark.

## 10. Planned Phase 5 fixture families

| Family | Host action | Assertion | Gate |
|---|---|---|---|
| AU-SR-01 | Successful document save/reopen | Complete required-chunk round-trip | DEC-025 / Q-P09 |
| AU-SR-02 | AUv3 document getter returns nil | Record host save outcome; no assumed cancellation | Q-T15 / Q-P09 |
| AU-SR-03 | AUv2 ClassInfoFromDocument getter returns non-success OSStatus | Exact status and host save outcome are separate observations | Q-T15 / Q-P09 |
| AU-SR-04 | Document restore property fails while ClassInfo preset exists | Fallback cannot pass without required document chunks | DEC-025 |
| AU-SR-05 | Base implementation uses fullState for document state | Verify actual payload completeness; do not infer from property fallback | Q-T15 |
| AU-SR-06 | Save As/autosave/project duplicate | Each workflow has independent evidence | Q-P09 |
| AU-SR-07 | Save during active recording | Coherent watermark and retained bytes | DEC-025 |
| AU-SR-08 | Persisted Freeze across save/reopen | Original Source Snapshot identity/range retained | DEC-042 |
| AU-SR-09 | Repeated AUv2 state reads | Owned CF references released; copies observed, not guessed | GS-NFR-008 |
| AU-SR-10 | Corrupt or incomplete document payload | No false complete restore | DEC-025 / Q-T15 |

These are planned fixtures, not formal AC IDs, executed tests or passing results.

## 11. Current result and unresolved gates

- API facts: documented as listed in §4.
- Logic/Live/REAPER host failure outcomes: unknown; no prototype was run.
- AUv3 nil bridge mapping: unknown.
- AUv2 save rollback behavior: unknown.
- Document restore fallback in each host: not observed.
- Maximum payload, host deadline and callback thread: unknown.
- User-preset payload scope: open under Q-T15.
- AR-06 active-voice restore behavior: remains a separate owner decision.

No host certification, status constant, maximum payload, codec, checksum algorithm, migration window or product decision is selected.

## 12. References

- [Apple — AUAudioUnit.fullState](https://developer.apple.com/documentation/audiotoolbox/auaudiounit/fullstate)
- [Apple — AUAudioUnit.fullStateForDocument](https://developer.apple.com/documentation/audiotoolbox/auaudiounit/fullstatefordocument)
- [Apple — AudioUnitGetProperty](https://developer.apple.com/documentation/audiotoolbox/audiounitgetproperty%28_%3A_%3A_%3A_%3A_%3A_%3A%29)
- [Apple — kAudioUnitProperty_ClassInfoFromDocument](https://developer.apple.com/documentation/audiotoolbox/kaudiounitproperty_classinfofromdocument)
- [Apple Technical Note TN2157 — Audio Unit presets](https://developer.apple.com/library/archive/technotes/tn2157/_index.html)
- [Apple Support — Work with plug-in settings in Logic Pro](https://support.apple.com/en-mt/guide/logicpro/lgcp4dcb0092/mac)
- [Ableton Live 12 Manual — Using Plug-Ins](https://www.ableton.com/en/live-manual/12/using-plug-ins/)
- [REAPER User Guide 7.86](https://dlx.reaper.fm/userguide/html/)
- [Bitwig User Guide — Working with projects](https://www.bitwig.com/userguide/latest/working_with_projects_and_exporting/)

**Completion boundary:** documentation/research/test protocol only. No AU host prototype, DSP, Plugin Shell, benchmark, Phase 5 execution or PR merge is performed or authorized by this document.
