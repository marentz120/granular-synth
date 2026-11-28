# CR-001 ChatGPT Product Review — Exact Source Reconciliation

**Status:** Product decisions reviewed against the exact CR-001 source and current repository baseline. This document is a review and proposed disposition; it does not apply changes to canonical requirements, authorize implementation, or close technical gates.
**Source:** `CR-001_MARKET_INSIGHTS.md` supplied by the owner on 2026-11-28; repository baseline `phase4/ui-ux-specification`.
**Review branch:** `docs/market-research-product-review`
**Review basis:** Exact CR §§1–7 plus current `GRANULAR_SYNTH_REQUIREMENTS.md`, `OPEN_QUESTIONS.md`, `PRODUCT_VISION.md`, `UI_UX_SPECIFICATION.md`, `TESTING_STRATEGY.md`, `DEVELOPMENT_ROADMAP.md`, and `PHASE5_DECISION_CLOSURE_REGISTER.md`.

## Executive disposition

**D1 — ACCEPT.** Adopt the positioning **“Deep granular sound. Immediate creative control.”** and five product pillars: Depth, Sound Quality, Visibility, Workflow, Playability. This sharpens the existing product vision without changing approved R1 scope.

**D2 — ACCEPT WITH BOUNDARIES.** Factory content is an R1 launch requirement across the five use-case categories below. Do not set a preset count, production budget, sample licensing policy, or staffing commitment yet. Q-P14 can be closed for product coverage only; its ownership, production and licensing details remain Phase 8 work.

**D3 — DEFER GS-GRN-023 TO L2.** Keep anti-aliased upward transposition at its existing L2 tier. Do not promote it to R1 based on an assumed “small CPU cost” or estimated 2× memory. Reconsider only after a defined reference Mac, representative source set, quality metric and Phase 3/5 benchmark. Q-T07 and Q-P10 remain open.

**D4 — ACCEPT AS AMENDED, NOT AS A BLIND SET.** Dispositions for all ten proposed requirement changes are in §2. Several need wording changes, technical gates, or new IDs. The proposed GS-UI-007 ID collides with an existing approved requirement and must not be reused.

**D5 — ACCEPT AS A TRIAGE HEURISTIC ONLY, WITH AMENDMENTS.** The proposed 0–3 score may help compare discretionary backlog items, but it is not an objective Phase 2 prioritisation formula and Phase 2 is already complete. Apply prospectively to future scope choices, disclose scoring rationale/confidence, and never allow a high score to override mandatory R1 scope, dependencies, safety, legal gates or technical feasibility.

## 1. Positioning and pillars

### Positioning

> **Deep granular sound. Immediate creative control.**

The longer statement in CR §2.1 is directionally sound, but should not be adopted verbatim as a set of guaranteed claims. “A great sound within seconds,” “every grain visible,” “alias-free,” “always on,” and “no fighting the interface” are outcomes to design and validate, not currently proven performance facts.

### Five pillars — accepted

1. **Depth:** serious granular and sampler sound-design capability.
2. **Sound Quality:** quality-first sound and clean behavior; avoid claiming mathematically alias-free output.
3. **Visibility:** real-time visualization that faithfully explains grain activity and source relationship.
4. **Workflow:** short, discoverable path from source to useful sound; undo and browsing where appropriate.
5. **Playability:** reliable hands-on control, MIDI integration and live-performance workflow.

The pillars are decision criteria, not a mandate that every feature maximize all five.

## 2. Exact disposition of the ten proposed requirement changes

| CR proposal | Disposition | Required correction / boundary |
|---|---|---|
| MOD GS-MID-003 — richer per-mapping modes and ghost marker | **ACCEPT PRODUCT BEHAVIOR; AMEND TECHNICAL SCOPE** | Preserve absolute, pickup and relative control behavior per mapping. Support common relative-encoder encodings only after a compatibility contract is defined. The UI may show pickup state/current software value; a physical-position ghost marker is conditional on controller data and must not imply MIDI feedback to hardware. DEC-021 excludes R1 MIDI feedback, not local UI indication. Q-T12 remains open: “any automatable parameter” must not silently settle the canonical parameter exposure model. |
| MOD GS-GRN-020 — HQ default | **ACCEPT QUALITY PRINCIPLE; DEFER MODE/CPU CONTRACT** | New patches should default to the approved high-quality Granular interpolation choice once Q-T14 is closed. Do not hard-code cubic Hermite as the selected implementation/default in requirements until Q-T14 and benchmark validation are approved. Retain Linear as Draft/Classic only if the UI/product language is clear. “Full polyphony” must be tested against a named reference machine and defined load, not asserted generically. |
| TIER GS-GRN-023 — anti-aliased upward transposition | **KEEP L2** | Existing repository tier is L2. No R1 promotion now. “Band-limited source / mip-maps” are implementation options, not product requirements. Revisit after Q-P10 reference hardware and Q-T07 grain budget/benchmark are resolved. |
| MOD GS-UI-001 — grain visualization, all grains, 30 fps, snapshot | **ACCEPT CORE VISUALIZATION; AMEND** | Require a clear live visualization of grain position and duration/size, with amplitude or intensity where useful and pan optional. It must remain truthful and legible at density. Permit aggregation/LOD under load; do not require one UI/GPU object per grain. 30 fps is a candidate target, not a hard R1 promise. “Lock-free snapshot” is an architecture proposal and belongs in Phase 3 interface/RT contracts, not the product requirement wording. Existing UI architecture principle that UI reads snapshots remains applicable. |
| MOD GS-UI-004 — detailed tooltips | **ACCEPT** | Tooltips should explain purpose, range/units and current value where meaningful. Do not force hover-only discovery: keyboard, accessibility and touch/trackpad behavior must remain usable. Avoid duplicating live values if the control already exposes them clearly. |
| NEW GS-UI-007 — fast first sound | **ACCEPT OUTCOME; REJECT PROPOSED ID** | **ID COLLISION:** current requirements already use GS-UI-007 for the R1 MIDI Learn/mapping system, narrowed by DEC-021. Do not overwrite or reuse it. Allocate a new unused UI ID (recommended next available: GS-UI-008 or later after checking the complete inventory); renumber the Performance View proposal accordingly. Product outcome: dropping a supported sample onto an empty layer should produce an immediately audible, controllable starting point without requiring a menu visit. “Musical” must be operationally defined for usability testing. |
| NEW GS-UI-008 — Performance View | **ACCEPT AS R1 UX PRIORITY; ID MUST BE RENumbered** | Because GS-UI-007 is occupied, this cannot retain the proposed ID if Fast First Sound is also added. Assign the next available unique ID after inventory check. Treat as a view/workspace over the same patch, engine and state—not a second engine or parallel state model. “Detachable” and plugin extra-window behavior are implementation/host-dependent; require a resizable/full-screen performance layout in the shared UI, with plugin-specific limitations documented. |
| NEW GS-CNT-001 — factory library coverage | **ACCEPT R1 PRODUCT SCOPE WITH AMENDMENT** | Required tagged coverage: (a) pads/textures, (b) rhythmic/tempo-synced grains, (c) tonal/playable instruments, (d) sliced drums/beat manipulation using R1-supported workflows, and (e) live-input granular/performance. “Sliced drums” must not imply the deferred Granular Slice engine; use Sampler/Granular-supported workflows in R1. Keep ≥30% with both reverb and delay OFF as a proposed measurable content-quality criterion, subject to preset-library audit. Exact count, authoring capacity, sample provenance/licensing and owners remain open. |
| NEW GS-NFR-014 — publish performance figures | **ACCEPT TRANSPARENCY REQUIREMENT; AMEND PASS CONDITION** | Each release should publish reproducible, measured performance figures: test machine/OS, sample rate, buffer, test patch/load, voice/grain settings, CPU/dropout method and observed limits. Do not require figures to be “≥ benchmark per-voice limits” until a comparable benchmark and protocol exist. This is a reporting requirement, not a minimum grain-count promise. Q-P10 and Q-T07 remain open prerequisites for a stable reference profile. |
| NEW GS-GRN-024 — per-grain boundary modes | **DO NOT ADD TO R1; DEFER / REWORK** | CR says “pending Q-P19”, but current Q-P19 is already answered by DEC-015 and concerns primary use case; it is not a valid dependency for this feature. The proposal overlaps the approved Scan/One-Shot/Kill semantics in DEC-044/045/047 and GS-GRN-009. Do not add until a distinct product behavior is specified and reconciled with those decisions. Keep as L2 research candidate, not an approved requirement. |

### ID correction is mandatory

The repository's current `GRANULAR_SYNTH_REQUIREMENTS.md` already defines:
- `GS-UI-007`: R1 MIDI Learn / mapping system; DEC-021 explicitly excludes hardware MIDI feedback from R1.

Therefore the CR's proposed new `GS-UI-007` for Fast First Sound is invalid. The proposed `GS-UI-008` for Performance View also needs to be checked/renumbered as part of a single ID allocation pass. No duplicate IDs may be introduced.

## 3. Acceptance-test review (AT-MR-01…07)

| Test | Disposition | Conditions before it becomes a release gate |
|---|---|---|
| AT-MR-01 — MIDI pickup/relative/absolute | **KEEP, REWRITE DETAILS** | Test all three mapping modes, preset/layer changes, pickup crossing, relative encoder directions and supported encodings. “Exactly one step” is undefined until step size/relative protocol is specified. Absolute jump must be documented and intentional. |
| AT-MR-02 — interpolation/alias products | **KEEP AS ENGINEERING INVESTIGATION** | Define alias metric, frequency sweep, source, pitch range, windowing, render rate and reproducibility. Set threshold only after baseline measurement. Compare Linear/HQ and any anti-aliasing mode separately. |
| AT-MR-03 — visualization under maximum load | **KEEP AS TECHNICAL VALIDATION; DEFER NUMBERS** | 30 fps remains a candidate target. Define reference hardware, worst-case scene, UI measurement method, audio-dropout oracle and RT-safety tooling. Renderer must not access or block the audio thread; exact snapshot architecture is Phase 3. |
| AT-MR-04 — first sound in 10 seconds | **KEEP AS USABILITY STUDY, NOT RELEASE GATE YET** | Define participant profile, prior granular experience, sample, task wording, start/stop timing, “musical result” rubric and sample size. 4/5 is a pilot threshold, not statistical proof. |
| AT-MR-05 — factory content | **ACCEPT AS R1 CONTENT AUDIT** | Verify tags for all five categories and the ≥30% FX-off criterion. Define denominator (all factory presets in R1 shipping library) and what counts as both Reverb and Delay OFF. |
| AT-MR-06 — published performance figures | **ACCEPT REPORTING CHECK; REWRITE COMPARISON** | Pass if a reproducible report is published with machine/configuration and measured workload/limits. Do not compare against GR-MEGA per-voice limits unless workloads and definitions are comparable. |
| AT-MR-07 — blind listening panel | **KEEP AS PHASE 7 RESEARCH, NOT BINARY RELEASE GATE** | Predefine source material, loudness matching, listeners, rating scale, randomization and analysis. Use results to identify harsh/sizzly artifacts; do not infer non-inferiority from an informal panel. |

The seven tests are a useful validation backlog. They are not yet a complete executable acceptance suite, and no test has been run by this review.

## 4. UX principles (§5) — disposition

1. **Show, don't hide — ACCEPT**, with density/LOD and legibility behavior defined.
2. **One action to sound — ACCEPT**, as a user outcome; define supported sample formats and failure/empty states.
3. **No jumps — ACCEPT**, consistent with controller pickup behavior. Distinguish unintended jumps from intentionally selected Absolute mode.
4. **Everything explains itself — ACCEPT WITH ACCESSIBILITY AMENDMENT**; do not rely solely on hover.
5. **Depth on demand — ACCEPT.**
6. **Same instrument everywhere — ACCEPT AS PRODUCT PRINCIPLE**, while acknowledging host-specific differences such as plugin window constraints; same underlying state/behavior is the target, not necessarily identical window affordances.

## 5. Process scoring (§6) — amended use

The proposed score is:

`Benchmark parity (0–3) + Market evidence (0–3) + Pillar fit (0–3) − Cost/Risk (0–3)`

Use it only as a lightweight comparison aid for discretionary future backlog items. Add:
- Evidence confidence/quality (so weak comment counts do not look equivalent to validated user research).
- Strategic necessity / mandatory dependency flag.
- Explicit scoring rationale and owner.
- A rule that legal, safety, architecture, release-tier and feasibility gates override the score.

Do not use it to re-open or re-rank the already-approved Phase 2 R1 inventory. Research refreshes at phase gates and the Phase 7 beta feedback loop are reasonable process proposals, but source quality and research method should be recorded.

## 6. Q-P14 disposition

Close only the **product coverage** portion of Q-P14: R1 factory content must demonstrate the five categories in §2. Keep these items open:
- Who authors and curates the content.
- Preset count and production schedule.
- Sample/preset provenance, rights and licensing.
- Quality review and tagging ownership.
- Resource/cost estimate.

This does not authorize sourcing copyrighted samples or committing external spend.

## 7. Repository consistency findings

1. The current requirements inventory has `GS-UI-007` assigned to MIDI Learn/mapping. The CR's new ID collides and must be corrected before any requirement-file edit.
2. `GS-GRN-023` is already L2; CR §3.1 presents R1/L2 as a future decision, but the repository has already assigned L2. Keep L2 pending benchmark evidence.
3. `Q-P19` is answered by DEC-015 and is not an open dependency for GS-GRN-024.
4. `Q-T14` (Granular interpolation default) is still PROPOSED, and `Q-T07` / `Q-P10` remain open. CR cannot turn the cubic-Hermite candidate or estimated CPU/memory costs into approved technical facts.
5. `Q-T12` remains PROPOSED. The wording “any automatable parameter” in GS-MID-003 must not pre-empt canonical parameter exposure and eligibility decisions.
6. Existing requirements already state UI reads state snapshots only. CR's lock-free snapshot path is a Phase 3 architecture/real-time contract, not a new user-visible requirement.
7. The existing R1 library and engine scope must be respected: Granular Slice is deferred. Factory content must not imply that engine is part of R1.

## 8. Required follow-through

After owner approval of the exact disposition:
1. Update `PRODUCT_VISION.md` with the approved positioning/pillars.
2. Update `DECISIONS_LOG.md` with D1, D2 and amended product-level decisions, including Q-P14's bounded closure.
3. Update `GRANULAR_SYNTH_REQUIREMENTS.md` with corrected unique IDs, product wording and market-source traceability; preserve existing GS-UI-007.
4. Update Phase 4 UX documents for grain visualization, Fast First Sound, Performance View, tooltip/accessibility and controller pickup.
5. Update `TESTING_STRATEGY.md` with AT-MR tests marked proposed and with prerequisites; do not invent missing numeric thresholds.
6. Update `OPEN_QUESTIONS.md` and `PHASE5_DECISION_CLOSURE_REGISTER.md` only for genuinely closed product questions; retain technical gates.
7. Keep all changes documentation-only until a separate implementation authorization.

**Boundary:** This review does not modify canonical requirements, choose a DSP algorithm/framework, approve architecture, run tests/benchmarks, authorize code, merge a PR or release the product.
