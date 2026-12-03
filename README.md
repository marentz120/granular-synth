# GRANULAR SYNTH Requirements

**Status:** Draft; subject to product-owner and architecture review.

## 1. Product targets
- REQ-PLAT-001: Target macOS.
- REQ-PLAT-002: Provide a standalone application.
- REQ-PLAT-003: AU and VST3 are proposed plug-in formats, pending technical validation.

## 2. Audio engine requirements
- REQ-AUD-001: Audio processing must be real-time safe.
- REQ-AUD-002: The audio callback must avoid blocking I/O, unpredictable waits, and routine heap allocation.
- REQ-AUD-003: Engine resource limits and overload behavior must be explicit and testable.
- REQ-AUD-004: Parameter changes must avoid audible zipper noise and discontinuities where applicable.
- REQ-AUD-005: Output must remain stable at supported sample rates and buffer sizes, to be specified during architecture and QA planning.

## 3. Instrument requirements — pending reference analysis
Detailed requirements for granular synthesis, sample management, layers, voices, modulation, sequencing, effects, MIDI, presets, and alternate engines will be derived from the GR-MEGA manual and owner decisions. Do not assume parity or numeric limits before verification.

## 4. Quality attributes
- QA-001: Prevent audio dropouts, clicks, and denormal-related performance problems.
- QA-002: Make DSP components independently testable.
- QA-003: Preserve consistent parameter meaning across standalone and plug-in builds.
- QA-004: Provide reproducible builds and automated tests.
- QA-005: Measure CPU, memory, latency, and voice/grain capacity under defined test conditions.

## 5. Requirement traceability
Each detailed requirement must have a unique ID, source/evidence classification, priority, rationale, dependencies, and acceptance criteria.


### Phase 3 immutable SG-00 source baseline

- `PHASE3_IMMUTABLE_SOURCE_BASELINE_PACKET_SG00.md` pins PR #6 head `1516c44871fffe51470306fce72dad8b17671ec0` and the exact blob SHAs of the controlling product, decision, gate, traceability, evidence, interface and closure sources read at that commit.
- The exact-head workflow query returned no `pull_request` runs and the combined commit-status query returned no entries at review time; no CI result is inferred.
- The packet records 124 as the sum of the 14 requirement-area inventory counts and 30 distinct named EVID labels; neither is represented as executed tests or closed claims.
- DEC-043 Standalone-first remains active; AU/VST3 product scope is preserved while host-specific engineering/research remains deferred. No implementation, benchmark, hardware test, Phase 5 execution or merge is authorized.


### Phase 3 SG-00 exact-head follow-up

- `docs/PHASE3_SG00_EXACT_HEAD_REFERENTIAL_INTEGRITY_AND_REVISION_AUDIT.md` records the exact PR #6 head `279d8844dd6e0600c0dcf99058b1e628ed40ded2`, current controlling source blob SHAs, the 14-area/124-row inventory arithmetic, and the limits of what that mapping proves.
- The earlier SG-00 packet remains a historical immutable snapshot at `1516c44871fffe51470306fce72dad8b17671ec0`; the follow-up does not rewrite history or claim a row-by-row pass.
- DEC-004 product-format approval remains compatible with DEC-043 Standalone-first sequencing. AU/VST3 host engineering remains deferred. No implementation, benchmark, hardware test, merge or readiness closure is claimed.
