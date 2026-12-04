# Phase 3 — Q-T17 Audio Support-Promise Receipt and Evidence Boundary

**Date:** 2026-12-02  
**Status:** Decision-preparation artifact only. No device, sample-rate, buffer-size, latency, OS or architecture promise is selected or approved.  
**Authority:** DEC-043 active Standalone scope; DEC-004/026 product-format scope; Q-T03, Q-T04, Q-T07, Q-T17; Standalone Gate Dependency & Owner-Decision Sequencing Matrix.

## 1. Purpose

Q-T17 is not merely a list of rates and buffer sizes that happened to work on a development machine. It defines the product's supported audio-device envelope. A validation candidate, API capability query, successful local run or CI runner image does not create a customer-facing support promise.

This receipt separates:
- the owner's product support promise;
- the technical negotiation contract;
- the device/API evidence matrix;
- separately authorized physical-device validation and measurement.

## 2. Owner receipt — leave blank until explicitly decided

| Field | Owner selection / evidence |
|---|---|
| Product scope | Standalone R1 only / other explicitly scoped target: ______ |
| Supported device classes | Built-in output / class-compliant USB / named interfaces / other: ______ |
| Supported sample-rate set | Exact approved values or explicit range: ______ |
| Supported buffer-size set | Exact approved values or negotiation rule: ______ |
| Input/output channel scope | ______ |
| Aggregate devices / multiple devices | Supported / unsupported / deferred: ______ |
| Device hot-plug and loss behavior | ______ |
| Device reconfiguration behavior | ______ |
| Minimum OS/architecture dependency | Must match approved Q-T03 receipt: ______ |
| Known exclusions | ______ |
| Owner, effective date, decision reference | ______ |

A valid receipt must identify Q-T17, selected outcomes, scope, exclusions, approving owner and effective date. Blank or ambiguous fields remain OPEN. The owner may explicitly defer the decision; deferral does not close dependent gates.

## 3. Technical invariants that do not choose the support promise

The following are contract requirements for later design/evidence, not numeric product selections:

1. Treat the device's negotiated sample rate, channel layout and actual callback frame count as runtime facts; do not assume the requested values were accepted.
2. Validate every newly negotiated configuration before publishing it to the active render generation.
3. A rejected or partially prepared configuration must leave the prior active configuration intact or enter an explicitly specified safe stopped state; it must not expose a partially initialized render context.
4. Bind prepared render capacity and all associated scratch/workspace allocations to the exact configuration identity and generation.
5. A device change does not authorize reclaiming the prior configuration until callback-entry closure, in-flight callback return, audio-consumer drain and any independent reader/worker obligations have their own evidence.
6. Do not perform decode, allocation, blocking waits or unbounded negotiation work on the render callback.
7. Physical I/O latency, callback period, algorithmic latency and end-to-end round-trip latency are separate quantities and must not be reported interchangeably.

## 4. Evidence matrix required after target and API selection

| Evidence dimension | Required record | Does not prove |
|---|---|---|
| Device identity | Manufacturer/model, connection, firmware/driver and OS build | Universal compatibility |
| Negotiation | Requested vs accepted rate, buffer, channels and format | Product support outside tested tuple |
| Callback envelope | Actual frame-count distribution and maximum observed under the authorized protocol | A finite enforced capacity by itself |
| Reconfiguration | Old/new generation overlap, failure path and recovery disposition | Safe reclamation without independent fences |
| Input/output | Channel mapping, format conversion and input availability | Live-input behavior on every device |
| Timing | Physical, callback, algorithmic and round-trip measurements separately labelled | A product latency guarantee without owner acceptance |
| Stability | Start/stop, unplug/replug, device loss and repeated configuration changes | Long-duration reliability unless separately tested |
| Resource envelope | Configuration-specific scratch, queue and retained-resource accounting | Q-T07 closure without enforced maxima |

Every evidence row must record source, exact device/OS/API/toolchain revision, method, outcome and limitations. Candidate fixtures and API documentation are documentary evidence, not executed hardware evidence.

## 5. Dependency and non-transitivity rules

- Q-T03 must define the minimum supported OS/architecture before target-specific platform evidence can close.
- Q-T17 approval does not select a framework or authorize a shell spike; Q-T01 remains separately gated by Q-P03, Q-L04 and owner approval.
- Q-T17 does not close Q-T04 sample-rate algorithm semantics or Q-T07 finite resource capacity.
- Q-P10 reference-machine approval identifies a later measurement configuration only. It does not authorize benchmark, hardware testing or process-memory measurement.
- A CI runner's macOS version is not the minimum deployment target.
- A successful device tuple is not a promise that every device supports every requested rate, buffer or channel layout.
- DEC-043 remains controlling: Standalone is the active engineering target; AU/VST3 host research and implementation remain deferred until the owner-approved Standalone readiness gate.

## 6. Required closure sequence

1. Obtain an explicit Q-T17 owner receipt, or record an explicit deferral.
2. Reconcile it with the approved Q-T03 target.
3. Select the applicable Standalone device API only after the relevant framework/API authorization.
4. Define negotiated-configuration and generation-transition contracts.
5. Produce a bounded configuration/resource model linked to Q-T07.
6. Obtain separate authorization before physical-device tests or measurements.
7. Close Q-T17 only with owner-approved support scope plus target-specific evidence; do not infer closure from design documents.

## 7. Current disposition

**Q-T17: OPEN.** No supported rate, buffer size, device family, channel count, latency target or compatibility guarantee is selected here. No benchmark, hardware test, process-memory measurement, implementation spike, DSP, Plugin Shell, AU/VST3 host work or Phase 5 execution is authorized or performed.

The next dependent documentary task is to reconcile the eventual owner receipt with Q-T03/Q-T04/Q-T07 and the device lifecycle contract without changing any approved product decision.
