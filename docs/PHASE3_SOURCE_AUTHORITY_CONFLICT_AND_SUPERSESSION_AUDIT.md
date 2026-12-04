# Phase 3 Source Authority Conflict & Supersession Audit

**Version:** 0.1 — repository reconciliation at PR #6 head `7ef7ce48faae235ab51d9d56b57c2d93088f71b4` (2026-11-30)  
**Status:** Documentation/source-authority audit only. No product or technical decision is approved or changed by this report.  
**Authority:** `DECISIONS_LOG.md` blob SHA `967a29083b3760f34bb5e46d15dcb659d4c2194e`, DEC-043, current Standalone Closure Dossier, Open Questions and the source documents listed in §8.

## 1. Purpose and authority order

This audit checks whether older or proposal-level DSP, framework, AU/VST3, Freeze, persistence and parameter documents could be misread as overriding approved product decisions or the current execution boundary.

Apply authority in this order:

1. **Approved product decisions** in `DECISIONS_LOG.md` govern product behavior and release scope.
2. **DEC-043** governs current work order: macOS Standalone only until the owner approves the Standalone readiness gate.
3. **Open technical/owner gates** in `OPEN_QUESTIONS.md` and the Standalone Closure Dossier remain unresolved until their stated evidence or explicit approval exists.
4. **Architecture decision registers and domain specifications** are proposals unless they explicitly cite an approved decision for the relevant product behavior.
5. **Historical host research and external API notes** establish only their documented evidence scope; they do not authorize implementation, host compatibility or product changes.

A source hash establishes which bytes were reviewed, not that the source has authority to settle every claim.

## 2. Classification vocabulary

- **Approved override / superseded proposal:** an earlier proposal is explicitly replaced by an approved DEC.
- **Approved product scope / deferred execution:** the product requirement remains approved, but work is postponed by DEC-043.
- **Active technical or owner gate:** no decision is implied; evidence or an explicit owner receipt is still required.
- **Stale reference / historical future-format proposal:** retain for history, but do not treat as an active work queue or current Standalone contract.
- **No conflict:** the documents describe different layers and can coexist.
- **Genuine conflict:** two currently authoritative statements cannot both be true. No new product-level genuine conflict was confirmed in this review.

## 3. Findings

| ID | Apparent conflict | Controlling authority | Classification | Reconciled disposition |
|---|---|---|---|---|
| SRC-01 | DEC-008 listed Granular Slice in R1; later engine documents still describe it. | DEC-017/018; DEC-008 is marked Superseded. | Approved override / superseded proposal | R1 has four independent layers, each Granular or Sampler. Granular Slice is L2; its architecture text is future-tier reference only. |
| SRC-02 | DEC-009 placed the full step sequencer in L2. | DEC-019 Approved. | Approved override / superseded proposal | The full central performance-oriented step sequencer is R1. DEC-009 remains historical. |
| SRC-03 | DEC-010 described plug-in live-input support as an unresolved proposal. | DEC-020 Approved; DEC-026 confirms AU/VST3 product formats. | Approved override / superseded proposal | Live input, Freeze and recording are R1 product capabilities across layers. Exact AU/VST3 component/bus behavior remains a later technical decision, not a product-scope question. |
| SRC-04 | “One core, three shells” and AU/VST3 references in DSP architecture can look like current implementation scope. | DEC-004/026 Approved; DEC-043 Approved. | Approved product scope / deferred execution | Shared engine and Standalone/AU/VST3 remain the product target. Only macOS Standalone is the active engineering workstream; plugin shells and host research are deferred. |
| SRC-05 | JUCE 8 is recommended in DSP architecture and the architecture register. | DEC-005 remains Proposed; Q-T01 and Q-L04/Q-P03 remain open. | Active technical/owner gate | JUCE is a leading Standalone candidate, not an approved framework. The old all-format comparison is future-format context; no framework, licence tier or legal entity is selected. |
| SRC-06 | macOS 12+ and Universal 2 appear as target language in older proposals. | Q-T03 and the Standalone Framework/macOS Brief. | Active technical/owner gate | Universal 2 remains the current R1 target requirement/candidate; macOS 12+ is provisional. No minimum OS, Xcode/SDK or deployment configuration is approved. |
| SRC-07 | DSP §5.6 and AU/VST3 audits propose `aumu`, `aufm`, VST3 input/output buses and host matrices. | DEC-020/026 product scope plus DEC-043 execution order. | Stale reference / historical future-format proposal | These are unselected technical candidates. No AU subtype, VST3 category/bus topology, host list or compatibility claim is approved; do not continue host research, prototype or tests before the Standalone gate is owner-approved. |
| SRC-08 | Freeze alternatives B/C/D and wording about partial global failure may look like unresolved product semantics. | DEC-042 Approved; AC-AUD-028 remains open. | Approved override plus active owner gate | Source Snapshot Freeze is approved. Alternatives are design history. The mixed-result preparation policy (successful subset vs all-or-nothing) is still an owner decision; “partial failure” does not choose either policy. |
| SRC-09 | DEC-025/042 payload rules and the proposed Standalone single-file project container may appear to compete. | DEC-025/042 Approved; Q-T15 open. | No conflict | Required unsaved recording buffers and Freeze snapshots are embedded; ordinary library samples remain external references with relink/collect. The single-file header/manifest/binary-chunk/footer layout is a recommendation only; JSON is a candidate manifest encoding. Exact schema, codec, limits, migration and durability remain open. |
| SRC-10 | Older parameter text requires a numeric host ID for every descriptor and proposes exposing all automatable parameters. | DEC-043; Q-T12; Standalone Parameter Registry Audit §1/§8; Parameter ID Specification §10. | Stale reference / deferred future-format proposal | The active Standalone semantic identity is the proposed canonical string ID. Numeric AU/VST3 IDs, host parameter trees, gestures and exposure policy are deferred. DSP §9.1/§9.4 wording requires an explicit scope note. |
| SRC-11 | Candidate parameter counts and modulation/MIDI classifications may be read as final totals. | Q-T12 and the Standalone Parameter Registry Audit. | Active owner/technical gate | The 219 numbered entries are 218 descriptor candidates plus one controller alias. They are not final unique, expanded, modulation-destination or MIDI-target counts. Owner review and complete semantic reconciliation remain required. |
| SRC-12 | Spectral and Granular Slice architecture sections may be read as R1 dependencies. | DEC-018 and DEC-041 Approved. | Approved override / deferred tier | Granular Slice remains L2; Spectral remains L3. Their research descriptions do not add R1 implementation or readiness obligations. |
| SRC-13 | Worker/threading proposals may imply R1 render workers. | Q-T08 disposition in Open Questions, Decision Register §9 and Closure Dossier. | Deferred reference | Initial R1 uses one audio render thread with a future partition seam only. Worker activation is deferred unless authorized reference-machine evidence demonstrates a need and the gate is explicitly reopened. |
| SRC-14 | Six-minute sample target and raw memory arithmetic may be read as a memory budget. | DEC-028 Approved; Q-T05/Q-T07/Q-T15 remain technical gates. | No conflict | Six minutes of stereo audio per layer at 48 kHz is a product target, not an RSS or aggregate-memory budget. R1 resident-buffer direction and later-tier long-file streaming do not establish a finite enforced capacity. |
| SRC-15 | Host persistence, dirty-state, MPE and cross-host callback protocols remain in the Phase 3 repository. | DEC-043; README scope banner; Standalone Closure Dossier. | Stale reference / deferred future-format proposal | Retain these documents as historical/future evidence plans. Their planned host fixtures are not active Standalone work, not executed tests and not a reason to resume AU/VST3 research. |
| SRC-16 | Q-T17 target-rate/buffer tables and older host-validation wording may look like a current DAW host matrix. | DEC-043 and Standalone Readiness Gate. | Active Standalone gate plus deferred host validation | Negotiated device-rate/buffer behavior is active for Standalone. Host-specific rate, bus and DAW validation is deferred until plugin work resumes. |

## 4. Freeze and persistence boundaries that must remain separate

- DEC-042 fixes **what Freeze means**: immutable Source Snapshot, four-layer/global logical boundary, continued transport/notes/modulation/FX and independent recording.
- AC-AUD-028 decides **how a mixed preparation result is committed**. It remains owner-gated and is not inferred from the product-level logical-boundary wording.
- DEC-025 fixes **which payload must persist**: unsaved recording buffers are embedded; ordinary library samples remain external references with relink/collect.
- DEC-042 adds the persisted Freeze snapshot and its metadata.
- Q-T15 decides **how Standalone documents encode, commit, migrate and recover that payload**. The current single-file proposal is not an approved byte-level format or durability guarantee.

## 5. Active vs deferred gate disposition

**Active Standalone technical/evidence work:** Q-T01/Q-T02/Q-T03/Q-T04/Q-T05/Q-T06/Q-T07/Q-T09/Q-T12/Q-T13/Q-T14/Q-T15/Q-T16/Q-T17, each with the exact owner/evidence qualifications in the Closure Dossier.

**Deferred outside the initial R1 Standalone gate:** Q-T08 worker activation; Q-T10/Q-T11 Spectral L3; Q-P06 AU/VST3 live-input component details; Q-P09 host certification and host-specific save/restore; AU/VST3 bus, component, host callback, dirty-state, MPE host mapping and cross-host persistence work; long-file Sampler streaming (L2).

**Owner decisions/receipts still required:** AC-AUD-028; multiple-open-document policy; Q-P10 reference-machine configuration; Q-T01 licence/entity approval; Q-T03 minimum macOS target; Q-T12 final parameter registry; and any owner choices explicitly listed in the Closure Dossier. This audit does not answer them.

## 6. Corrections applied in this audit

1. Qualify DSP architecture's “one core, three shells” as approved product target but not active plugin work.
2. Qualify JUCE and macOS target statements as candidates only.
3. Qualify DSP §5.6 AU/VST3 component/bus notes as historical future-format candidates.
4. Qualify DSP §9.1/§9.4 so Standalone string identity is not conflated with deferred numeric host IDs/exposure.
5. Replace the stale Phase 3 summary in Open Questions that grouped plugin integration and host certification into the active Standalone gate.
6. Added the DEC-043 historical-reference banner to all 14 AU/VST3/host-specific evidence documents listed in the repository inventory.
7. Add cross-links from the Decision Register, Evidence Crosswalk, Traceability, Readiness Gate, Closure Dossier, Phase 5 Backlog and documentation index.

No approved product behavior, requirement tier, API, ABI, numeric capacity, framework, deployment target or owner policy is changed.

## 7. Verification disposition

- Reviewed PR #6 at head `7ef7ce48faae235ab51d9d56b57c2d93088f71b4`.
- `DECISIONS_LOG.md` blob SHA remains `967a29083b3760f34bb5e46d15dcb659d4c2194e`; the file is not modified by this audit.
- DEC-004/017/018/019/020/025/026/028/041/042/043 remain authoritative and unchanged.
- Documentary readiness remains 7/66; R1 requirement-to-acceptance/release-gate traceability remains 124/124.
- No new requirement, Acceptance Criterion, fixture ID, EVID label or readiness criterion is created.
- No test, benchmark, hardware run, process-memory measurement, source code, DSP, Plugin Shell, UI, AU/VST3 host research/prototype/implementation, Phase 5 execution, release or merge is performed.

## 8. Pinned source snapshot

Repository snapshot: `marentz120/granular-synth`, branch `phase3/architecture-completion-audit`, PR #6 head `7ef7ce48faae235ab51d9d56b57c2d93088f71b4`.

| Source | Blob SHA |
|---|---|
| `DECISIONS_LOG.md` | `967a29083b3760f34bb5e46d15dcb659d4c2194e` |
| `DSP_ARCHITECTURE.md` | `7e3f950a9505168e71caf08859abd299fa4af699` |
| `OPEN_QUESTIONS.md` | `3144c454c877f4cb8decfad1c5e9ecefb30190a7` |
| `PHASE3_ARCHITECTURE_DECISION_REGISTER.md` | `f106a94673c9cbc4bc7ba49ce4644eba34a6fff3` |
| `FREEZE_BEHAVIOR_SPECIFICATION.md` | `d80406f08950207dee13e596d0ff9582fd6db197` |
| `PARAMETER_ID_SPECIFICATION.md` | `074f83bbff738a59b50be2c19460852ea033f7d4` |
| `PHASE3_AU_COMPONENT_STRATEGY_AUDIT.md` | `3fcf23ff4264c91bea1dca1c912e3da1df5c6351` |
| `PHASE3_VST3_HOST_CAPABILITY_MATRIX.md` | `e2633786742d4e7d43f3a42d098418cfb101e882` |
| `PHASE3_AU_VST3_HOST_PERSISTENCE_FEASIBILITY_AUDIT.md` | `cfd4b852fa7e1dad140906069476f1edf60792f8` |
| `PHASE3_VST3_DIRTY_STATE_NOTIFICATION_AND_SAVE_TRIGGER_AUDIT.md` | `9a5c903cc152bce1a3f42237c7f96d13a1d4f7a0` |
| `PHASE3_VST3_INSTRUMENT_COMPONENT_AUDIT.md` | `6e785b6f1caa05af0bbf1ed4f21af98b8adb08e2` |
| `PHASE3_VST3_STATE_FAILURE_PROPAGATION_EVIDENCE_PROTOCOL.md` | `35b3f66010f456f27e7ffad928d69226318a5602` |

The earlier `300dc81...` source-crosswalk baseline remains historical. This audit uses the current reviewed PR head above. A changed blob SHA is not by itself a semantic conflict.

## 9. Next task

**Standalone Gate Dependency & Owner-Decision Sequencing Matrix.** Map active Q-T/SG gates to prerequisite artifacts, decision authority, evidence acquisition path and dependency order. Separate autonomous documentary work from items that must stop for explicit owner/legal approval or separately authorized measurement. Do not select framework, deployment target, reference hardware, parameter semantics, Freeze mixed-result policy or project-container details by inference.
