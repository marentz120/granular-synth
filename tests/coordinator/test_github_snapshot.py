import json
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "scripts"))

from coordinator_evidence import read_evidence
from github_snapshot import _get_all_pages, normalize_snapshot, render_step_summary, write_evidence_bundle


HEAD = "a" * 40


def task_manifest():
    return {
        "task_id": "GS-0068",
        "base_branch": "architecture/coordinator-bridge-design-v0",
        "scope": ["scripts/**"],
        "authorization": {"decision_id": "DEC-077"},
        "required_checks": ["Validate task contract (non-dispatching)"],
    }


def github_fixtures():
    return {
        "repository": "marentz120/granular-synth",
        "pr_number": 68,
        "task": task_manifest(),
        "pr": {
            "state": "open",
            "head": {"sha": HEAD},
            "base": {"ref": "architecture/coordinator-bridge-design-v0", "sha": "b" * 40},
        },
        "reviews": [
            {
                "commit_id": HEAD,
                "state": "APPROVED",
                "submitted_at": "2026-12-29T10:00:00Z",
                "user": {"id": 202, "login": "reviewer-account"},
            }
        ],
        "check_runs": [
            {
                "name": "Validate task contract (non-dispatching)",
                "head_sha": HEAD,
                "status": "completed",
                "conclusion": "success",
                "completed_at": "2026-12-29T10:00:00Z",
                "details_url": "https://github.com/example/checks/1",
            }
        ],
        "commits": [{"author": {"id": 101, "login": "builder-account"}}],
        "changed_files": [{"filename": "scripts/coordinator_status.py"}],
        "main_sha": "c" * 40,
        "decisions_log": "",
        "identity_policy": {},
    }


class GitHubSnapshotTests(unittest.TestCase):
    def test_rest_list_pagination_collects_every_page(self):
        calls = []

        def get_json(url):
            calls.append(url)
            if "page=1" in url:
                return [{"id": 1}, {"id": 2}]
            if "page=2" in url:
                return [{"id": 3}]
            raise AssertionError(f"unexpected page request: {url}")

        records = _get_all_pages(get_json, "https://api.github.com/example", page_size=2)
        self.assertEqual([item["id"] for item in records], [1, 2, 3])
        self.assertEqual(len(calls), 2)

    def test_check_run_pagination_uses_total_count(self):
        calls = []

        def get_json(url):
            calls.append(url)
            if "page=1" in url:
                return {"total_count": 3, "check_runs": [{"id": 1}, {"id": 2}]}
            if "page=2" in url:
                return {"total_count": 3, "check_runs": [{"id": 3}]}
            raise AssertionError(f"unexpected page request: {url}")

        records = _get_all_pages(
            get_json,
            "https://api.github.com/example/check-runs",
            page_size=2,
            collection_key="check_runs",
        )
        self.assertEqual([item["id"] for item in records], [1, 2, 3])
        self.assertEqual(len(calls), 2)

    def test_check_run_pagination_rejects_missing_total_count(self):
        with self.assertRaisesRegex(RuntimeError, "total_count"):
            _get_all_pages(
                lambda url: {"check_runs": []},
                "https://api.github.com/example/check-runs",
                page_size=2,
                collection_key="check_runs",
            )

    def test_raw_github_review_does_not_imply_trusted_identity_or_read_only(self):
        report = normalize_snapshot(**github_fixtures())
        snapshot = report["snapshot"]
        self.assertFalse(snapshot["authorization_active"])
        self.assertFalse(snapshot["builder_identity_verified"])
        self.assertFalse(snapshot["reviews"][0]["identity_verified"])
        self.assertFalse(snapshot["reviews"][0]["read_only"])
        self.assertEqual(report["projection"]["status"], "BLOCKED")
        self.assertFalse(report["dispatch_enabled"])

    def test_owner_allowlist_is_read_from_explicit_main_decision_text(self):
        fixtures = github_fixtures()
        fixtures["decisions_log"] = (
            "### DEC-077 - Coordinator authorization\n"
            "**Status:** Approved\n"
            "Approved for bounded internal engineering.\n"
        )
        fixtures["identity_policy"] = {
            "builder_github_ids": ["101"],
            "reviewer_github_ids": ["202"],
            "read_only_reviewer_github_ids": ["202"],
        }
        report = normalize_snapshot(**fixtures)
        self.assertTrue(report["snapshot"]["authorization_active"])
        self.assertTrue(report["snapshot"]["builder_identity_verified"])
        self.assertTrue(report["snapshot"]["reviews"][0]["identity_verified"])
        self.assertTrue(report["snapshot"]["reviews"][0]["read_only"])
        # GitHub API reviews alone do not attest a complete Critical/High findings count.
        self.assertIsNone(report["snapshot"]["critical_high_findings"])
        self.assertEqual(report["projection"]["status"], "BLOCKED")

    def test_review_on_old_head_is_not_current(self):
        fixtures = github_fixtures()
        fixtures["reviews"][0]["commit_id"] = "d" * 40
        fixtures["decisions_log"] = (
            "### DEC-077 - Coordinator authorization\n"
            "**Status:** Approved\n"
        )
        fixtures["identity_policy"] = {
            "builder_github_ids": ["101"],
            "reviewer_github_ids": ["202"],
            "read_only_reviewer_github_ids": ["202"],
        }
        report = normalize_snapshot(**fixtures)
        self.assertEqual(report["snapshot"]["reviews"][0]["head_sha"], "d" * 40)
        self.assertEqual(report["projection"]["status"], "STALE")

    def test_actions_summary_contains_status_and_snapshot_digest(self):
        report = normalize_snapshot(**github_fixtures())
        summary = render_step_summary(report)
        self.assertIn("Coordinator — authoritative GitHub snapshot", summary)
        self.assertIn(f"`{HEAD}`", summary)
        self.assertIn("Snapshot SHA-256:", summary)
        self.assertIn("Dispatch enabled: `false`", summary)

    def test_snapshot_and_hash_chained_audit_are_persisted(self):
        report = normalize_snapshot(**github_fixtures())
        with tempfile.TemporaryDirectory() as directory:
            snapshot_path = Path(directory) / "snapshot.json"
            audit_path = Path(directory) / "audit.jsonl"
            record = write_evidence_bundle(report, snapshot_path, audit_path)

            stored_snapshot = json.loads(snapshot_path.read_text(encoding="utf-8"))
            records = read_evidence(audit_path)

        self.assertEqual(stored_snapshot["head_sha"], HEAD)
        self.assertEqual(len(records), 1)
        self.assertEqual(records[0]["head_sha"], HEAD)
        self.assertEqual(records[0]["new_state"], "BLOCKED")
        self.assertEqual(records[0]["record_hash"], record["record_hash"])
        self.assertEqual(records[0]["actor_source"], "github-api-read-only")

    def _trusted_gate_fixtures(self):
        fixtures = github_fixtures()
        fixtures["decisions_log"] = (
            "### DEC-077 - Coordinator authorization\n"
            "**Status:** Approved\n"
        )
        fixtures["identity_policy"] = {
            "builder_github_ids": ["101"],
            "reviewer_github_ids": ["202"],
            "read_only_reviewer_github_ids": ["202"],
        }
        return fixtures

    def test_wrong_base_branch_blocks_live_projection(self):
        fixtures = self._trusted_gate_fixtures()
        fixtures["pr"]["base"]["ref"] = "main"
        report = normalize_snapshot(**fixtures)
        self.assertEqual(report["projection"]["status"], "BLOCKED")
        self.assertTrue(any("base branch" in reason for reason in report["projection"]["reasons"]))

    def test_out_of_scope_changed_file_blocks_live_projection(self):
        fixtures = self._trusted_gate_fixtures()
        fixtures["changed_files"].append({"filename": "src/audio/render.cpp"})
        report = normalize_snapshot(**fixtures)
        self.assertEqual(report["projection"]["status"], "BLOCKED")
        self.assertTrue(any("outside authorized scope" in reason for reason in report["projection"]["reasons"]))

    def test_snapshot_includes_changed_files_and_exact_base(self):
        report = normalize_snapshot(**github_fixtures())
        self.assertEqual(report["head_sha"], HEAD)
        self.assertEqual(report["base_branch"], "architecture/coordinator-bridge-design-v0")
        self.assertEqual(report["changed_files"], ["scripts/coordinator_status.py"])
        self.assertEqual(report["main_sha"], "c" * 40)


if __name__ == "__main__":
    unittest.main()
