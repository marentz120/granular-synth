# Phase 3 — Q-T07 Workload-to-Interface and Release-Predicate Crosswalk

**Date:** 2026-12-04  
**Status:** Documentary reconciliation only. No implementation, test execution, benchmark, hardware test, numeric capacity selection or gate closure.  
**Scope:** macOS Standalone R1 under DEC-043.  
**Inputs (blob-pinned at the Phase 3 PR head inspected for this pass):**
- `PHASE3_QT07_WORKLOAD_TO_LEDGER_CAPACITY_WORKSHEET.md` — `0fc1a68ee8af5d14f0d48126fd0c9be93103b993`
- `PHASE3_RESOURCE_COORDINATOR_ADMISSION_TRANSACTION_AUDIT.md` — `ad4bd19d553b0f17b7f7e0e32c1d8c16745faf82`
- `PHASE3_INTERFACE_CONTRACTS.md` — `99d9386075b1ccbe735318248846f425c6c0f0d3`
- `THREADING_AND_OWNERSHIP_SPECIFICATION.md` — `0629a4c8f8ff15eb8cfa446f439e5ee67c2dff1c`
- `PHASE3_MEMORY_ADMISSION_AND_RENDER_CAPACITY_AUDIT.md` — `0adc7b11ac9b11f38a4d16b2814100de86b0ba57`

## 1. Purpose

The Q-T07 worksheet already enumerates seven peak-overlap workloads and their symbolic ledger inputs. This crosswalk connects each workload to the existing framework-independent contract sections and the independent release predicates that must eventually be evidenced. It closes a documentation navigation/traceability gap only; it does not prove that the contracts are implemented or finite.

## 2. Workload-to-contract crosswalk

| Worksheet row | Resource Coordinator | Interface Contracts | Threading / Ownership | Memory / render contract | Required independent release evidence |
|---|---|---|---|---|---|
| WL-01 — four six-minute layers | §§2.2–3.3, 4.1–4.3, 11, 31–33, 44 | §§3.6, 7.5–7.8, 7.24–7.25 | §§4.1, 4.2, 20–26, 42–43 | §§1–3, 22, 24 | Decode attempt termination + writer fence; per-layer source-reader quiescence; render-generation consumer drain; exact allocation disposal. Q-T16 opaque decoder workspace remains separate. |
| WL-02 — replacement with old readers | §§3.3–3.4, 4.1–4.2, 12, 25–26, 35–36 | §§7.3, 7.5–7.8, 7.19, 7.27–7.28 | §§4.1–4.2, 23–28, 44–46 | §§2, 22–24 | Candidate publication receipt; old-generation reader quiescence; worker/writer closure; retirement completion for the exact old ResourceID/generation. |
| WL-03 — per-layer/global Freeze | §§4.1–4.3, 6, 11, 37–41 | §§7.2–7.8, 7.20, 7.29–7.32 | §§4.1, 5, 20–26, 38, 47–51 | §§2–3, 22–24 | Snapshot identity/alias-or-copy accounting; four participant receipts at the DEC-042 logical boundary; source/voice readers and recording writer independently fenced; AC-AUD-028 remains owner-gated for mixed-result preparation. |
| WL-04 — recording plus save | §§3.1–3.3, 5, 11, 25–26, 37–41 | §§7.5–7.8, 7.19–7.20, 7.29–7.32 | §§5.1, 14–16, 37–38, 47–51 | §§2–3, 22–24 | Recording writer closure; serializer reader closure; durable destination receipt; embedded unsaved-buffer preservation under DEC-025. Q-T15 remains open. |
| WL-05 — restore beside active runtime | §§3, 5, 11, 25–26, 31–41 | §§7.5–7.8, 7.19–7.20, 7.29–7.32 | §§5.1, 13–16, 37–38, 47–51 | §§2–3, 22–24 | Candidate validation and atomic publication; old-runtime reader quiescence; decoder/worker writer fence; explicit multiple-open-document policy before claiming the overlap is supported. |
| WL-06 — cancellation / OutcomeUnknown | §§3.2.1–3.2.2, 3.4, 12–16, 28–30, 35–40 | §§3.3, 7.5–7.10, 7.15, 7.27–7.31 | §§23–28, 33, 45, 49–50 | §§22–24 | Same-identity outcome reconciliation; worker execution termination; side-effect-scope closure; final completion-writer fence; result consumption/retry closure. Timeout/cancel alone releases nothing. |
| WL-07 — shutdown with outstanding obligations | §§18–26, 28–30, 35–40 | §§7.12–7.23, 7.25–7.32 | §§29–40, 44–56 | §§22–24 | Producer ingress closure; callback no-future-entry and in-flight return; audio-consumer drain; source-reader quiescence; worker/writer fencing; persistent ownership transfer; exact disposal completion. |

## 3. Contract-field reconciliation

The existing contracts cover the necessary *categories* of obligations. The following are still evidence or enforcement gaps, not missing invented method names:

1. **WL-01 / Q-T16:** decoder-private workspace is explicitly `B_opaque`; it cannot be represented as zero or folded into a guessed project-owned allocation. A selected decoder/API and bounded workspace evidence are absent.
2. **WL-01 / Q-T07:** the six-minute payload arithmetic is known, but guard/alignment, analysis, runtime, conversion and overlap maxima are not. DEC-028 remains the acceptance target.
3. **WL-02:** source-reader lease semantics are specified, but no implementation evidence proves acquire/release, quiescence or exact-generation retirement.
4. **WL-03:** DEC-042's four-layer logical boundary is preserved. The mixed-result policy is not inferable; AC-AUD-028 remains owner-gated. No fallback is selected.
5. **WL-04:** DEC-025 defines the persistence boundary, not a container/codec, durability protocol or serializer peak. Q-T15 remains open.
6. **WL-05:** candidate restore and old-runtime coexistence are described, but the multiple-open-document policy is owner-gated; no claim of supported concurrency is made.
7. **WL-06:** cancellation, timeout, queue-empty and result visibility are correctly not treated as worker/writer fences. The selected executor's final-writer evidence is absent.
8. **WL-07:** shutdown has a reservation/manifest and staged closure model, but selected platform callback semantics, executor guarantees and finite persistent-disposal maxima remain absent.

## 4. No-double-count and ownership checks

- Physical bytes are keyed by exact ResourceID/allocation generation; aliases are charged once and copies separately.
- Reservation-to-materialization transfers one byte charge; it does not create a second charge.
- Root-covered child operations do not create a second root reservation. Incremental growth requires a new admission before the next materialization.
- Reader leases, pinned/writable pages, producer/callback anchors, in-flight invocations, queue slots, worker attempts, completion destinations, retirement tickets and disposal obligations remain distinct non-byte dimensions where lifetimes coexist.
- Resource Coordinator is shared-ledger authority, not semantic completion owner. Domain owners provide their own terminal, fence, durability, quiescence and disposal receipts.
- Callback/render paths never consult the global coordinator, allocate, wait, reconcile or reclaim.

## 5. Decision and scope consistency

- DEC-017 four layers, DEC-025 embedded unsaved recordings, DEC-028 six-minute stereo 48 kHz per layer and DEC-042 Source Snapshot Freeze remain unchanged.
- AC-AUD-028 mixed-result Freeze policy and multiple-open-document policy remain owner-gated; no option is inferred.
- DEC-043 keeps active engineering Standalone-first. DEC-004/026 AU/VST3 product-format scope is preserved, while host research and implementation remain deferred.
- Q-T03, Q-T07, Q-T15, Q-T16 and Q-T17 remain open. Q-P10/reference-machine approval is not measurement authorization.
- The existing worksheet's seven workloads are mapped; no new workload, fixture ID, Acceptance Criteria ID, API/ABI, numeric maximum or test result is created.

## 6. Disposition and next work

**Crosswalk status: DOCUMENTARY COMPLETE for WL-01…WL-07.** This means every row now has explicit contract-section navigation and separately stated release evidence. It does not mean any underlying capacity, implementation, platform, durability or liveness claim is verified.

Next useful work is a source-evidence pass over the *selected* Standalone decoder/executor/device APIs once Q-T03/Q-T16/Q-T17 choices and source versions exist. Until then, the correct state is OPEN / EVIDENCE MISSING; no substitute API or worker model should be guessed.

No code, DSP, Plugin Shell, AU/VST3 host work, benchmark, hardware test, process-memory measurement, Phase 5 execution, owner decision or PR merge was performed.
