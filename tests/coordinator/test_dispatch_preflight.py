import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "scripts"))
from dispatch_preflight import evaluate


def valid_config():
    return {
        "dispatch_enabled": False,
        "owner_approved_identity_allowlist_verified": True,
        "builder": {
            "identity": "codex-builder",
            "identity_verified": True,
            "execution_surface_verified": True,
            "permissions": ["contents:write:task-branch", "pull_requests:write"],
        },
        "reviewer": {
            "identity": "claude-reviewer",
            "identity_verified": True,
            "execution_surface_verified": True,
            "read_only_attested": True,
            "permissions": ["contents:read", "pull_requests:read"],
        },
        "runner": {"ephemeral": True, "isolated": True, "provenance_attested": True},
        "coordinator": {"permissions": ["issues:write", "pull_requests:read"]},
    }


class DispatchPreflightTests(unittest.TestCase):
    def test_accepts_complete_minimal_attestation_but_keeps_dispatch_off(self):
        result = evaluate(valid_config())
        self.assertTrue(result["ready_for_owner_review"], result["errors"])
        self.assertFalse(result["dispatch_enabled"])

    def test_rejects_dispatch_enablement(self):
        data = valid_config()
        data["dispatch_enabled"] = True
        self.assertIn("must remain false", " ".join(evaluate(data)["errors"]))

    def test_rejects_unverified_builder(self):
        data = valid_config()
        data["builder"]["identity_verified"] = False
        self.assertIn("Builder identity", " ".join(evaluate(data)["errors"]))

    def test_rejects_same_builder_and_reviewer_identity(self):
        data = valid_config()
        data["reviewer"]["identity"] = "codex-builder"
        self.assertIn("distinct", " ".join(evaluate(data)["errors"]))

    def test_rejects_reviewer_write_permission(self):
        data = valid_config()
        data["reviewer"]["permissions"].append("contents:write")
        self.assertIn("write or administrative", " ".join(evaluate(data)["errors"]))

    def test_rejects_builder_admin_permission(self):
        data = valid_config()
        data["builder"]["permissions"].append("administration:write")
        self.assertIn("prohibited broad", " ".join(evaluate(data)["errors"]))

    def test_rejects_non_ephemeral_runner(self):
        data = valid_config()
        data["runner"]["ephemeral"] = False
        self.assertIn("ephemeral and isolated", " ".join(evaluate(data)["errors"]))

    def test_rejects_missing_provenance(self):
        data = valid_config()
        data["runner"]["provenance_attested"] = False
        self.assertIn("provenance", " ".join(evaluate(data)["errors"]))

    def test_rejects_unverified_owner_allowlist(self):
        data = valid_config()
        data["owner_approved_identity_allowlist_verified"] = False
        self.assertIn("allowlist", " ".join(evaluate(data)["errors"]))


if __name__ == "__main__":
    unittest.main()
