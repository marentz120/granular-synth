# Phase 3 — EVID Acquisition Packet Readiness by Authority Class (P/A/C/M/O)

**Date:** 2026-12-01  
**Status:** Documentation-only acquisition protocol; no evidence is acquired or accepted by this document.  
**Scope:** Existing 30 EVID labels and their current claim/gate mappings only. This document creates no EVID labels, RES fixtures, Acceptance Criteria, readiness criteria, APIs, capacities or owner decisions.

## 1. Purpose and controlling rule

This packet standardizes how an evidence artifact is requested, captured, reviewed and either accepted for a narrowly scoped claim or rejected as insufficient. It operationalizes the existing P/A/C/M/O authority classes in the Evidence Artifact Source, Authority & Revision Crosswalk.

Authority class is a property of the claim being established, not a quality score for a file. One claim may require multiple independent packets. A single artifact may support more than one claim only when each claim's scope, authority and acceptance predicate are separately recorded.

**No substitution:** product intent (P) cannot prove API semantics (A); API documentation cannot prove enforcement (C); a symbolic model cannot prove a measured workload result (M); and a recommendation cannot prove owner/legal approval (O). A hash proves identity, not sufficiency or authority.

## 2. Canonical packet envelope

Every acquisition packet MUST contain the following fields. If a field is not applicable, record `N/A` with a reason; do not silently omit it.

| Field | Required content |
|---|---|
| PacketID | Stable local packet identifier; not a new EVID label |
| EVID / claim | Existing EVID label(s), Q-T/SG claim and exact proposition |
| AuthorityClass | P, A, C, M or O; list multiple classes as separate sub-packets |
| ScopeBoundary | What the artifact can and cannot establish |
| Producer / Attester | Person, organization or automated producer; role and authority basis |
| Reviewer | Independent reviewer and review date; disclose same-person limitations |
| SourceIdentity | Canonical URL/path, repository, branch/ref and exact source revision |
| ImmutableRevision | Git commit SHA + file blob SHA, or external artifact hash and immutable version |
| Environment | OS, architecture, SDK/API, hardware/device/driver, compiler/toolchain/configuration where relevant |
| AcquisitionMethod | Capture/reproduction procedure, tool/version and command or observation method |
| RawArtifact | Unmodified source capture, logs, traces, decision receipt or measurement output |
| ArtifactDigest | SHA-256 (or repository blob SHA) and byte length |
| AcceptancePredicate | Observable, claim-specific pass/reject conditions and required fields |
| Limitations | Missing scope, mutable-source caveats, assumptions and unresolved dependencies |
| Result | ACCEPTED_FOR_SCOPE, REJECTED, INCOMPLETE, BLOCKED or INCONCLUSIVE |
| ResultRationale | Explicit predicate-by-predicate assessment; no implicit PASS |
| LinkedDisposition | Existing EVID/Q-T/SG state before and after; state changes require controlling-gate update |
| Retention | Durable location, access control and retention/reproducibility information |

Packet IDs must not be confused with EVID, RES, REQ, AC, Q-T or SG identifiers. Re-acquisition creates a new packet revision/result attempt; it does not overwrite the historical artifact.

## 3. Authority-specific acquisition contracts

### 3.1 P — Product authority

**Use for:** approved product behavior, release tier, cardinality and intended user-visible semantics.

Required evidence:
- Exact approved decision/requirement source and immutable revision.
- Decision ID, status, date, approver/authority and exact approved wording.
- Explicit distinction between product target and engineering feasibility.
- Conflict/supersession check against DECISIONS_LOG and the source-conflict audit.

Accept only when the proposition is directly stated by an authoritative approved source and no later approved decision supersedes it. A product target (for example, sample duration) does not establish a memory budget, implementation or feasibility.

Reject drafts, benchmark observations, inferred preferences and unapproved proposals as approval evidence.

### 3.2 A — Platform/API authority

**Use for:** documented OS, SDK, framework, device, callback and codec/API semantics.

Required evidence:
- Exact API symbol and official source URL.
- OS/SDK version, architecture and deployment scope.
- Header/module or SDK revision where available; archive the relevant official documentation page because web documentation may be mutable.
- Relevant preconditions, threading restrictions, callback guarantees, error behavior and lifecycle semantics.
- A precise statement of what the source does *not* guarantee.

Accept only the semantics explicitly guaranteed for the pinned version and target. A stop/unregister/dispose call is not an in-flight callback drain unless the exact contract says so. Do not generalize guarantees across OS versions or APIs.

A-class documentation alone cannot establish that the application correctly enforces the API contract.

### 3.3 C — Configuration and enforcement authority

**Use for:** finite enforced bounds, admission rejection, resource ownership, callback fencing, queue/record capacity and release predicates.

Required evidence:
- Exact source/test commit and blob revisions.
- Configuration values, units, domain and lifetime.
- Canonical OperationID, ResourceID, Generation, ReservationID and LedgerRevision as applicable.
- Enforcement point and proof it precedes the first side effect/allocation.
- Saturation/overload behavior and failure oracle.
- Independent reader, writer, worker, callback-anchor/payload, producer, consumer, retirement and disposal fences relevant to the resource.
- Release receipt tied to the same identity and generation.

Accept only when the maximum is finite, enforced at the claimed boundary, fail-closed under saturation, and independently released under the documented predicate. A declaration, assertion, capacity estimate, type-level validation or post-allocation reconciliation is not enforcement evidence.

For memory, distinguish logical reservation, permit/record capacity, materialized bytes, opaque private workspace, retained readers and retirement/completion storage. Do not double-count one physical allocation, but do not collapse independent lifetimes.

### 3.4 M — Measurement authority

**Use for:** CPU, memory, render deadline, throughput, quality, device and workload measurements.

**Authorization prerequisite:** measurement is prohibited until the relevant owner authorization (including Q-P10 reference-machine approval where applicable) is recorded. This PR does not authorize benchmarks, hardware tests or process-memory measurements.

Required evidence after authorization:
- Owner authorization ID, exact scope and date.
- Reference machine, OS, architecture, device/driver, SDK/toolchain/build configuration.
- Exact workload, project/sample content, voice/grain/polyphony settings, duration, warm-up and repetitions.
- Measurement tool/version, instrumentation overhead and collection procedure.
- Raw output, timestamps, outliers, aggregation method and artifact digest.
- Reproducibility instructions and reviewer assessment.

Accept only results that match the authorized configuration and workload and preserve raw evidence. A measurement on another machine or configuration is contextual only, not a substitute. Never infer an aggregate memory budget from the product sample-duration target.

### 3.5 O — Owner/legal authority

**Use for:** explicit product-owner choices, support promises, policy decisions, reference-machine approval and legal/IP receipts.

Required evidence:
- Decision/receipt ID and exact question/choice.
- Exact option selected, scope, exclusions and effective date.
- Named approving authority and evidence of approval.
- Link to DECISIONS_LOG or designated controlled legal/owner record.
- Consequence and affected Q-T/SG/EVID claims.

Accept only explicit, attributable approval. Silence, prior recommendations, implementation convenience, comments without clear assent and inferred intent are not approval. Legal claims require qualified legal review; repository notes and vendor pages are not legal advice.

Owner-gated examples remain open until their own receipts exist, including AC-AUD-028, multiple-open-document policy, Q-T03 target promise, Q-T12 final registry approval and legal/IP.

## 4. Review workflow and state transitions

1. **Register:** identify the existing EVID and exact proposition; verify the required authority class in the source crosswalk.
2. **Pin:** capture source identity and immutable revisions before interpretation.
3. **Acquire:** collect the raw artifact under the applicable authority contract. Do not run a prohibited measurement or Phase 5 fixture.
4. **Validate provenance:** verify digest, producer, reviewer, scope and environment.
5. **Evaluate predicates:** record each acceptance predicate as MET, NOT_MET or UNKNOWN with a citation into the artifact.
6. **Classify:** use ACCEPTED_FOR_SCOPE only for the proposition actually established; otherwise REJECTED, INCOMPLETE, BLOCKED or INCONCLUSIVE.
7. **Reconcile:** update the controlling manifest/crosswalk/readiness source only if its explicit closure predicate is satisfied. Preserve prior result attempts.
8. **Review:** independent reviewer signs the disposition; owner/legal approval remains a distinct O packet.

A packet may be accepted while its parent claim remains blocked by another required authority class. Claim closure is conjunctive across all required evidence classes and independent lifecycle predicates.

## 5. Cross-authority acceptance matrix

| Claim family | Minimum authority combination | Non-substitutable condition |
|---|---|---|
| Product semantics | P; O where the decision is owner-gated | Approved decision, not inferred behavior |
| Platform lifecycle | A + C; O for support promise; M if performance claim is made | API guarantee and correct application enforcement are separate |
| Finite resource capacity | C; M for measured CPU/RSS/deadline claims; O for reference machine/measurement authorization | Symbolic bound is not finite enforcement; measurement is not enforcement |
| Decoder workspace | A + C; M for measured process footprint; O for target/support scope | Private workspace must be bounded or explicitly remain unknown |
| Persistence/durability | P/O for semantics and policy + C for commit/recovery enforcement + M only for authorized fault testing | Serializer completion is not durable commit |
| Callback/worker reclamation | A + C; M only for authorized timing characterization | External no-future-entry, admitted return, consumer drain and reader quiescence remain separate |
| Legal/IP | O with qualified legal review | Technical documentation cannot establish legal clearance |

This matrix is a review aid; the controlling per-EVID mapping remains the source-authority crosswalk and manifest.

## 6. Rejection and escalation rules

Reject or return a packet when:
- its source is mutable and no immutable capture/revision is retained;
- authority class does not match the proposition;
- producer lacks authority or reviewer independence is misrepresented;
- environment/version is missing for a platform or measurement claim;
- the artifact proves a weaker proposition than the claim wording;
- a failure path, saturation case or independent release fence is omitted;
- a model, planned fixture or source-code presence is represented as executed evidence;
- a measurement lacks explicit authorization;
- an owner/legal choice is inferred rather than recorded.

Escalate missing owner/legal choices to the owner without choosing a default. Escalate missing platform semantics to exact-version A-class research. Keep enforcement gaps open until C-class evidence exists. Keep measurements blocked until authorization.

## 7. Current application to the 30-label manifest

This protocol does not reclassify the 30 EVID labels or assert that any packet has been acquired. The manifest and source-authority crosswalk remain normative for label identity, authority assignment and current disposition.

Priority order for future acquisition planning:
1. Resolve prerequisite owner/legal receipts that unlock downstream target/framework decisions.
2. Pin platform target and exact API/SDK scope before A-class lifecycle acquisition.
3. Establish C-class enforcement evidence from the selected Standalone implementation stack only after stack authority is resolved.
4. Obtain explicit M-class authorization before any benchmark, hardware or process-memory measurement.
5. Reconcile every packet against its exact EVID claim and SG/Q-T closure predicate.

AU/VST3 remain approved product formats under DEC-004/026 but host-specific engineering/research remains deferred under DEC-043. This packet does not change that sequencing.

## 8. Consistency and non-authorization

- DECISIONS_LOG is not modified by this document.
- DEC-025 and DEC-042 persistence/Freeze semantics remain unchanged.
- DEC-043 Standalone-first sequencing remains unchanged.
- Documentary readiness remains 7/66; R1 traceability remains 124/124. Neither is advanced by templates.
- No EVID, RES, REQ, AC, Q-T or SG identifier is created or closed.
- No framework, macOS target, API, executor, synchronization primitive, numeric capacity, decoder, project container or owner policy is selected.
- No code, DSP, Plugin Shell, UI, AU/VST3 host research/implementation, benchmark, hardware test, process-memory measurement, Phase 5 execution, release or merge is performed or authorized.

## 9. Next task

**EVID packet-to-claim acceptance predicate instantiation audit.** Apply these templates to the existing 30 EVID labels by recording, for each, the exact proposition, required authority combination, prerequisite, acceptance predicate and blocker. This remains a documentary mapping exercise; do not create evidence or close claims by inference.
