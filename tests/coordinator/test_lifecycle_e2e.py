import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "scripts"))

from coordinator_evidence import append_evidence, make_transition_record, read_evidence
from coordinator_state_machine import (
    Evidence,
    State,
    TransitionError,
    invalidate_for_new_head,
    transition,
)
from coordinator_status import classify


HEAD = "a" * 40
NEW_HEAD = "b" * 40


class CoordinatorLifecycleE2ETests(unittest.TestCase):
    def _record(self, path, prior, target, head, decision):
        return append_evidence(
            path,
            make_transition_record(
                task_id="GS-0067",
                prior_state=prior.value,
                new_state=target.value,
                head_sha=head,
                actor="coordinator-test",
                actor_source="unit-test",
                policy_decision=decision,
                ci_evidence={},
                review_evidence={},
                timestamp="2026-12-29T10:00:00+00:00",
            ),
        )

    def test_lifecycle_audit_chain_and_head_invalidation(self):
        with tempfile.TemporaryDirectory() as directory:
            audit = Path(directory) / "coordinator-audit.jsonl"
            state = State.DRAFT

            def move(target, evidence=None, decision="allow"):
                nonlocal state
                previous = state
                state = transition(
                    state,
                    target,
                    evidence=evidence,
                    current_head_sha=HEAD,
                )
                self._record(audit, previous, state, HEAD, decision)

            move(State.AUTHORIZATION_CHECK)
            move(
                State.READY_FOR_BUILDER,
                Evidence(authorization_active=True),
            )
            move(State.BUILDING)
            move(
                State.BUILT,
                Evidence(builder_commit_sha=HEAD),
            )
            move(State.CI_PENDING)
            move(
                State.REVIEW_PENDING,
                Evidence(ci_passed_sha=HEAD),
            )
            move(
                State.GATE_PASSED,
                Evidence(
                    ci_passed_sha=HEAD,
                    review_approved_sha=HEAD,
                    reviewer_independent=True,
                    reviewer_read_only=True,
                    exact_sha_gate_passed=True,
                ),
            )

            records = read_evidence(audit)
            self.assertEqual(len(records), 7)
            self.assertEqual(records[-1]["new_state"], State.GATE_PASSED.value)
            self.assertEqual(records[-1]["head_sha"], HEAD)

            invalidated = invalidate_for_new_head(HEAD, NEW_HEAD, state)
            self.assertEqual(invalidated, State.BUILDING)
            with self.assertRaises(TransitionError):
                transition(
                    invalidated,
                    State.BUILT,
                    Evidence(builder_commit_sha=HEAD),
                    current_head_sha=NEW_HEAD,
                )
            self.assertEqual(
                transition(
                    invalidated,
                    State.BUILT,
                    Evidence(builder_commit_sha=NEW_HEAD),
                    current_head_sha=NEW_HEAD,
                ),
                State.BUILT,
            )
            self._record(
                audit,
                state,
                invalidated,
                NEW_HEAD,
                "invalidate_stale_ci_and_review",
            )

            final_records = read_evidence(audit)
            self.assertEqual(len(final_records), 8)
            self.assertEqual(
                final_records[-1]["previous_hash"],
                final_records[-2]["record_hash"],
            )
            self.assertEqual(final_records[-1]["head_sha"], NEW_HEAD)

            snapshot = {
                "task_id": "GS-0067",
                "pr_state": "open",
                "head_sha": NEW_HEAD,
                "base_branch": "architecture/coordinator-bridge-design-v0",
                "expected_base_branch": "architecture/coordinator-bridge-design-v0",
                "changed_files": ["scripts/coordinator_state_machine.py"],
                "allowed_paths": ["scripts/**"],
                "authorization_active": True,
                "dispatch_enabled": False,
                "builder_identity": "codex:builder-1",
 "builder_identity_ids": ["codex:builder-1"],
                "builder_identity_verified": True,
                "critical_high_findings": 0,
                "required_checks": ["coordinator-ci"],
                "checks": [
                    {"name": "coordinator-ci", "head_sha": HEAD,
                     "status": "completed", "conclusion": "success"}
                ],
                "reviews": [
                    {
                        "head_sha": HEAD,
                        "state": "APPROVED",
                        "independent": True,
                        "read_only": True,
                        "identity_verified": True,
                        "reviewer_identity": "claude:reviewer-1",
                    }
                ],
            }
            self.assertEqual(classify(snapshot)["status"], "STALE")

    def test_state_machine_rejects_review_from_previous_head(self):
        state = State.REVIEW_PENDING
        evidence = Evidence(
            review_approved_sha=HEAD,
            reviewer_independent=True,
            reviewer_read_only=True,
            exact_sha_gate_passed=True,
        )
        with self.assertRaises(TransitionError):
            transition(state, State.GATE_PASSED, evidence, current_head_sha=NEW_HEAD)


if __name__ == "__main__":
    unittest.main()
