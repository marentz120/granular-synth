#!/usr/bin/env python3
"""Dispatch readiness audit only. This tool can never enable or invoke dispatch."""
import json
import sys
from pathlib import Path


def evaluate(config):
    errors = []
    builder = config.get("builder", {})
    reviewer = config.get("reviewer", {})
    runner = config.get("runner", {})
    coordinator = config.get("coordinator", {})

    if config.get("dispatch_enabled") is not False:
        errors.append("dispatch_enabled must remain false in this preflight stage")
    if not builder.get("identity_verified") or not builder.get("execution_surface_verified"):
        errors.append("Builder identity and execution surface must be verified")
    if not reviewer.get("identity_verified") or not reviewer.get("execution_surface_verified"):
        errors.append("Reviewer identity and execution surface must be verified")
    if builder.get("identity") and builder.get("identity") == reviewer.get("identity"):
        errors.append("Builder and Reviewer identities must be distinct")
    if reviewer.get("read_only_attested") is not True:
        errors.append("Reviewer read-only permissions are not attested")
    if runner.get("ephemeral") is not True or runner.get("isolated") is not True:
        errors.append("runner must be ephemeral and isolated")
    if runner.get("provenance_attested") is not True:
        errors.append("runner execution provenance is not attested")

    builder_permissions = set(builder.get("permissions", []))
    reviewer_permissions = set(reviewer.get("permissions", []))
    coordinator_permissions = set(coordinator.get("permissions", []))
    if not {"contents:write:task-branch", "pull_requests:write"} <= builder_permissions:
        errors.append("Builder lacks bounded task-branch/PR permissions")
    if any((p in {"contents:write", "administration:write", "workflows:write", "secrets:read", "secrets:write"})
           for p in builder_permissions):
        errors.append("Builder has prohibited broad or administrative permissions")
    if not {"contents:read", "pull_requests:read"} <= reviewer_permissions:
        errors.append("Reviewer requires contents:read and pull_requests:read")
    if any(p.endswith(":write") or p.startswith(("administration:", "secrets:", "workflows:"))
           for p in reviewer_permissions):
        errors.append("Reviewer has write or administrative permissions")
    if any(p.startswith(("administration:", "secrets:", "workflows:", "contents:write"))
           for p in coordinator_permissions):
        errors.append("Coordinator has prohibited broad permissions")
    if config.get("owner_approved_identity_allowlist_verified") is not True:
        errors.append("owner-approved identity allowlist is not verified")
    return {"ready_for_owner_review": not errors, "dispatch_enabled": False, "errors": errors}


def main():
    if len(sys.argv) != 2:
        print("usage: dispatch_preflight.py attestation.json", file=sys.stderr)
        return 2
    try:
        config = json.loads(Path(sys.argv[1]).read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        print(f"invalid attestation: {exc}", file=sys.stderr)
        return 2
    if not isinstance(config, dict):
        print("attestation must be a JSON object", file=sys.stderr)
        return 2
    result = evaluate(config)
    print(json.dumps(result, indent=2))
    return 0 if result["ready_for_owner_review"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
