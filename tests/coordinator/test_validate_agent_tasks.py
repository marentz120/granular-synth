import json
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

SCRIPT = Path(__file__).resolve().parents[2] / "scripts" / "validate_agent_tasks.py"

SCHEMA = {
    "type": "object",
    "additionalProperties": False,
    "properties": {"dispatch_enabled": {"const": False}},
}

def manifest(task_id="GS-0001"):
    return {
        "task_id": task_id,
        "title": "Validate coordinator task",
        "base_branch": "approved-base",
        "authorization": {
            "decision_id": "DEC-077",
            "source_ref": "https://github.com/example/repository/pull/1",
        },
        "objective": "Validate a bounded coordinator task before any execution.",
        "scope": ["scripts/validate_agent_tasks.py"],
        "exclusions": ["No external agent dispatch"],
        "acceptance_criteria": ["Invalid task data must fail validation"],
        "required_checks": ["python3 -m unittest"],
        "review_policy": {
            "independent": True,
            "read_only": True,
            "exact_head_sha": True,
        },
        "stop_conditions": ["Stop when authorization is missing"],
        "dispatch_enabled": False,
    }

class CoordinatorTaskValidatorTests(unittest.TestCase):
    def run_validator(self, schema=SCHEMA, manifests=None, malformed=None):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory) / ".github" / "agent-tasks"
            root.mkdir(parents=True)
            (root / "schema.json").write_text(json.dumps(schema), encoding="utf-8")
            for name, data in (manifests or {}).items():
                (root / name).write_text(
                    malformed if name == "malformed.json" else json.dumps(data),
                    encoding="utf-8",
                )
            return subprocess.run(
                [sys.executable, str(SCRIPT)],
                cwd=directory,
                text=True,
                capture_output=True,
                check=False,
            )

    def test_accepts_valid_non_dispatching_manifest(self):
        result = self.run_validator(manifests={"task.json": manifest()})
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn("external dispatch remains disabled", result.stdout)

    def test_rejects_empty_authorized_base_branch(self):
        task = manifest()
        task["base_branch"] = "   "
        result = self.run_validator(manifests={"task.json": task})
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("base_branch", result.stderr)

    def test_rejects_empty_task_manifest_directory(self):
        result = self.run_validator(manifests={})
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("no task manifests found", result.stderr)

    def test_rejects_schema_that_enables_dispatch(self):
        schema = {
            **SCHEMA,
            "properties": {"dispatch_enabled": {"const": True}},
        }
        result = self.run_validator(schema=schema)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("hard-code dispatch_enabled to false", result.stderr)

    def test_rejects_manifest_that_enables_dispatch(self):
        task = manifest()
        task["dispatch_enabled"] = True
        result = self.run_validator(manifests={"task.json": task})
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("dispatch must remain disabled", result.stderr)

    def test_rejects_unknown_manifest_fields(self):
        task = manifest()
        task["runner_command"] = "untrusted"
        result = self.run_validator(manifests={"task.json": task})
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("unknown fields", result.stderr)

    def test_rejects_non_independent_review_policy(self):
        task = manifest()
        task["review_policy"]["read_only"] = False
        result = self.run_validator(manifests={"task.json": task})
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("independent, read-only, exact-head", result.stderr)

    def test_rejects_duplicate_task_ids(self):
        result = self.run_validator(manifests={
            "one.json": manifest("GS-0001"),
            "two.json": manifest("GS-0001"),
        })
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("duplicate task_id", result.stderr)

    def test_rejects_malformed_json(self):
        result = self.run_validator(
            manifests={"malformed.json": {}},
            malformed="{not-json",
        )
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("invalid JSON", result.stderr)

    def test_rejects_missing_authorization_source(self):
        task = manifest()
        del task["authorization"]["source_ref"]
        result = self.run_validator(manifests={"task.json": task})
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("requires decision_id and source_ref", result.stderr)

if __name__ == "__main__":
    unittest.main()
