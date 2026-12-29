import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "scripts"))
from coordinator_evidence import EvidenceError, append_evidence, make_transition_record, read_evidence
from coordinator_status import classify


SHA = "a" * 40


class EvidenceTests(unittest.TestCase):
    def record(self, **overrides):
        data = make_transition_record(task_id="GS-0067", prior_state="DRAFT",
            new_state="AUTHORIZATION_CHECK", head_sha=SHA, actor="github-user",
            actor_source="github-api", policy_decision="allow", timestamp="2026-12-28T10:00:00+00:00")
        data.update(overrides)
        return data

    def test_append_and_verify_hash_chain(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "audit.jsonl"
            append_evidence(path, self.record())
            append_evidence(path, self.record(prior_state="AUTHORIZATION_CHECK", new_state="BLOCKED"))
            records = read_evidence(path)
            self.assertEqual(len(records), 2)
            self.assertEqual(records[1]["previous_hash"], records[0]["record_hash"])

    def test_rejects_missing_or_invalid_sha(self):
        with tempfile.TemporaryDirectory() as directory:
            with self.assertRaises(EvidenceError):
                append_evidence(Path(directory) / "audit.jsonl", self.record(head_sha="short"))

    def test_detects_tampering(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "audit.jsonl"
            append_evidence(path, self.record())
            path.write_text(path.read_text().replace('"new_state":"AUTHORIZATION_CHECK"', '"new_state":"GATE_PASSED"'))
            with self.assertRaises(EvidenceError):
                read_evidence(path)


class StatusTests(unittest.TestCase):
    def task(self):
        return {"task_id": "GS-0067", "pr_state": "open", "head_sha": SHA,
            "base_branch": "approved-base", "expected_base_branch": "approved-base",
            "changed_files": ["scripts/coordinator_status.py"],
            "allowed_paths": ["scripts/**"],
            "authorization_active": True, "dispatch_enabled": False, "critical_high_findings": 0,
            "builder_identity": "codex:builder-1",
 "builder_identity_ids": ["codex:builder-1"], "builder_identity_verified": True,
            "required_checks": ["coordinator-ci"],
            "checks": [{"name": "coordinator-ci", "head_sha": SHA, "status": "completed", "conclusion": "success"}],
            "reviews": [{"head_sha": SHA, "state": "APPROVED", "independent": True,
                         "read_only": True, "identity_verified": True,
                         "reviewer_identity": "claude:reviewer-1"}]}

    def test_unapproved_base_branch_blocks(self):
        task = self.task()
        task["base_branch"] = "main"
        self.assertEqual(classify(task)["status"], "BLOCKED")

    def test_out_of_scope_changed_file_blocks(self):
        task = self.task()
        task["changed_files"].append("src/audio/voice.cpp")
        self.assertEqual(classify(task)["status"], "BLOCKED")

    def test_missing_changed_file_evidence_fails_closed(self):
        task = self.task()
        task["changed_files"] = []
        self.assertEqual(classify(task)["status"], "MISSING")

    def test_complete_exact_head_evidence_passes(self):
        self.assertEqual(classify(self.task())["status"], "PASSED")

    def test_stale_ci_is_not_pass(self):
        task = self.task()
        task["checks"][0]["head_sha"] = "b" * 40
        self.assertEqual(classify(task)["status"], "STALE")

    def test_pending_ci_is_pending(self):
        task = self.task()
        task["checks"][0]["status"] = "in_progress"
        self.assertEqual(classify(task)["status"], "PENDING")

    def test_failed_ci_fails(self):
        task = self.task()
        task["checks"][0]["conclusion"] = "failure"
        self.assertEqual(classify(task)["status"], "FAILED")

    def test_missing_reviewer_provenance_blocks(self):
        task = self.task()
        task["reviews"][0]["identity_verified"] = False
        self.assertEqual(classify(task)["status"], "BLOCKED")

    def test_reviewer_rejection_fails(self):
        task = self.task()
        task["reviews"][0]["state"] = "CHANGES_REQUESTED"
        self.assertEqual(classify(task)["status"], "FAILED")

    def test_authorization_blocks(self):
        task = self.task()
        task["authorization_active"] = False
        self.assertEqual(classify(task)["status"], "BLOCKED")


    def test_missing_required_check_blocks_even_when_another_check_passes(self):
        task = self.task()
        task["required_checks"].append("release-ci")
        self.assertEqual(classify(task)["status"], "MISSING")

    def test_all_declared_required_checks_must_pass(self):
        task = self.task()
        task["required_checks"].append("release-ci")
        task["checks"].append({
            "name": "release-ci", "head_sha": SHA,
            "status": "completed", "conclusion": "failure",
        })
        self.assertEqual(classify(task)["status"], "FAILED")

    def test_duplicate_required_check_names_are_rejected(self):
        task = self.task()
        task["required_checks"].append("coordinator-ci")
        self.assertEqual(classify(task)["status"], "MISSING")

    def test_skipped_or_neutral_required_check_cannot_pass(self):
        for conclusion in ("skipped", "neutral"):
            with self.subTest(conclusion=conclusion):
                task = self.task()
                task["checks"][0]["conclusion"] = conclusion
                self.assertEqual(classify(task)["status"], "FAILED")

    def test_unverified_builder_identity_blocks(self):
        task = self.task()
        task["builder_identity_verified"] = False
        self.assertEqual(classify(task)["status"], "BLOCKED")

    def test_reviewer_must_be_distinct_from_builder(self):
        task = self.task()
        task["reviews"][0]["reviewer_identity"] = task["builder_identity"]
        self.assertEqual(classify(task)["status"], "BLOCKED")

    def test_authorization_requires_boolean_true(self):
        task = self.task()
        task["authorization_active"] = "true"
        self.assertEqual(classify(task)["status"], "BLOCKED")

    def test_malformed_check_entry_fails_closed(self):
        task = self.task()
        task["checks"][0] = "success"
        self.assertEqual(classify(task)["status"], "MISSING")

    def test_malformed_sha_fails_closed(self):
        task = self.task()
        task["head_sha"] = "g" * 40
        self.assertEqual(classify(task)["status"], "MISSING")

    def test_unresolved_high_findings_fail_closed(self):
        task = self.task()
        task["critical_high_findings"] = 1
        self.assertEqual(classify(task)["status"], "BLOCKED")

    def test_dispatch_is_always_disabled(self):
        task = self.task()
        task["dispatch_enabled"] = True
        self.assertEqual(classify(task)["status"], "BLOCKED")


if __name__ == "__main__":
    unittest.main()
