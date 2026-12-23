import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "scripts"))
from evaluate_exact_sha_gate import evaluate


def valid_evidence():
    return {
        "current_head_sha": "sha-a",
        "builder_commit_sha": "sha-a",
        "authorization_active": True,
        "base_branch_authorized": True,
        "approved_reviewer_ids": ["claude-reviewer"],
        "builder_identity": "codex-builder",
        "review": {
            "reviewer_id": "claude-reviewer",
            "head_sha": "sha-a",
            "state": "APPROVED",
            "read_only_during_review": True,
            "findings": [],
        },
        "required_checks": [
            {"head_sha": "sha-a", "status": "completed", "conclusion": "success"}
        ],
        "allowed_paths": ["scripts/*.py", "tests/coordinator/*.py"],
        "changed_files": ["scripts/coordinator_state_machine.py"],
    }


class ExactShaGateTests(unittest.TestCase):
    def test_accepts_complete_exact_sha_evidence(self):
        self.assertTrue(evaluate(valid_evidence())["passed"])

    def test_rejects_stale_builder_sha(self):
        data = valid_evidence()
        data["builder_commit_sha"] = "sha-old"
        self.assertIn("Builder SHA", " ".join(evaluate(data)["errors"]))

    def test_rejects_ci_on_different_sha(self):
        data = valid_evidence()
        data["required_checks"][0]["head_sha"] = "sha-old"
        self.assertFalse(evaluate(data)["passed"])

    def test_rejects_missing_or_untrusted_reviewer(self):
        data = valid_evidence()
        data["review"]["reviewer_id"] = "unknown"
        self.assertIn("allowlist", " ".join(evaluate(data)["errors"]))

    def test_rejects_self_review(self):
        data = valid_evidence()
        data["review"]["reviewer_id"] = "codex-builder"
        data["approved_reviewer_ids"] = ["codex-builder"]
        self.assertIn("self-review", " ".join(evaluate(data)["errors"]))

    def test_rejects_reviewer_without_read_only_provenance(self):
        data = valid_evidence()
        data["review"]["read_only_during_review"] = False
        self.assertIn("read-only", " ".join(evaluate(data)["errors"]))

    def test_rejects_unresolved_high_finding(self):
        data = valid_evidence()
        data["review"]["findings"] = [{"severity": "High", "resolved": False}]
        self.assertIn("Critical/High", " ".join(evaluate(data)["errors"]))

    def test_rejects_out_of_scope_or_forbidden_paths(self):
        data = valid_evidence()
        data["changed_files"] = ["src/dsp/engine.cpp"]
        self.assertFalse(evaluate(data)["passed"])

    def test_rejects_missing_active_authorization(self):
        data = valid_evidence()
        data["authorization_active"] = False
        self.assertIn("authorization", " ".join(evaluate(data)["errors"]))


if __name__ == "__main__":
    unittest.main()
