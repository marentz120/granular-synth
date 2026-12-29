import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "scripts"))
from coordinator_state_machine import (
    Evidence, State, TransitionError, invalidate_for_new_head, transition,
)


class CoordinatorStateMachineTests(unittest.TestCase):
    def test_authorization_required_before_builder_ready(self):
        with self.assertRaisesRegex(TransitionError, "authorization"):
            transition(State.AUTHORIZATION_CHECK, State.READY_FOR_BUILDER)

    def test_valid_authorization_allows_builder_ready(self):
        self.assertEqual(
            transition(State.AUTHORIZATION_CHECK, State.READY_FOR_BUILDER,
                       Evidence(authorization_active=True)),
            State.READY_FOR_BUILDER,
        )

    def test_builder_requires_commit_evidence(self):
        with self.assertRaisesRegex(TransitionError, "commit SHA"):
            transition(State.BUILDING, State.BUILT)

    def test_builder_commit_must_match_current_head(self):
        with self.assertRaisesRegex(TransitionError, "current exact HEAD"):
            transition(
                State.BUILDING,
                State.BUILT,
                Evidence(builder_commit_sha="sha-a"),
                current_head_sha="sha-b",
            )

    def test_ci_must_match_current_head(self):
        with self.assertRaisesRegex(TransitionError, "exact HEAD SHA"):
            transition(State.CI_PENDING, State.REVIEW_PENDING,
                       Evidence(ci_passed_sha="sha-a"), current_head_sha="sha-b")

    def test_review_must_match_current_head_and_be_independent_read_only(self):
        ev = Evidence(review_approved_sha="sha-a", reviewer_independent=True,
                      reviewer_read_only=False, exact_sha_gate_passed=True)
        with self.assertRaisesRegex(TransitionError, "independent and read-only"):
            transition(State.REVIEW_PENDING, State.GATE_PASSED, ev,
                       current_head_sha="sha-a")

    def test_gate_pass_requires_all_evidence(self):
        ev = Evidence(review_approved_sha="sha-a", reviewer_independent=True,
                      reviewer_read_only=True, exact_sha_gate_passed=True)
        self.assertEqual(
            transition(State.REVIEW_PENDING, State.GATE_PASSED, ev,
                       current_head_sha="sha-a"),
            State.GATE_PASSED,
        )

    def test_new_head_invalidates_review_and_gate(self):
        self.assertEqual(
            invalidate_for_new_head("sha-a", "sha-b", State.GATE_PASSED),
            State.BUILDING,
        )

    def test_new_head_invalidates_all_post_build_states(self):
        for state in (
            State.BUILT,
            State.CI_PENDING,
            State.REVIEW_PENDING,
            State.GATE_PASSED,
            State.OWNER_DECISION_REQUIRED,
        ):
            with self.subTest(state=state):
                self.assertEqual(
                    invalidate_for_new_head("sha-a", "sha-b", state),
                    State.BUILDING,
                )

    def test_same_head_preserves_state(self):
        self.assertEqual(
            invalidate_for_new_head("sha-a", "sha-a", State.GATE_PASSED),
            State.GATE_PASSED,
        )

    def test_illegal_transition_is_rejected(self):
        with self.assertRaises(TransitionError):
            transition(State.DRAFT, State.GATE_PASSED)


if __name__ == "__main__":
    unittest.main()
