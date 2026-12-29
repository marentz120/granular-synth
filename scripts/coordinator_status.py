#!/usr/bin/env python3
"""Deterministic, fail-closed status projection for canonical GitHub task snapshots."""
from __future__ import annotations

import fnmatch
import json
import re
import sys
from pathlib import Path

_SHA = re.compile(r"^[0-9a-f]{40}$")


def _result(task_id: str, status: str, reason: str) -> dict:
    return {"task_id": task_id, "status": status, "reasons": [reason]}


def classify(task: dict) -> dict:
    """Classify one normalized task/PR/check/review snapshot without guessing."""
    if not isinstance(task, dict):
        return _result("UNKNOWN", "MISSING", "task snapshot must be an object")

    required = {
        "task_id", "pr_state", "head_sha", "base_branch", "expected_base_branch",
        "changed_files", "allowed_paths", "checks", "reviews", "required_checks",
        "authorization_active", "builder_identity", "builder_identity_ids", "builder_identity_verified",
    }
    missing = sorted(required - task.keys())
    if missing:
        return _result(
            task.get("task_id", "UNKNOWN"),
            "MISSING",
            "missing fields: " + ", ".join(missing),
        )

    task_id = task["task_id"]
    if not isinstance(task_id, str) or not task_id.strip():
        return _result("UNKNOWN", "MISSING", "task_id must be a non-empty string")
    if task.get("dispatch_enabled") is not False:
        return _result(task_id, "BLOCKED", "dispatch must remain hard-disabled")
    if task["authorization_active"] is not True:
        return _result(task_id, "BLOCKED", "active authorization is absent or unverified")
    if task["pr_state"] != "open":
        return _result(task_id, "BLOCKED", "PR is not open")

    base_branch = task["base_branch"]
    expected_base_branch = task["expected_base_branch"]
    if not isinstance(base_branch, str) or not base_branch.strip():
        return _result(task_id, "MISSING", "PR base branch is missing")
    if not isinstance(expected_base_branch, str) or not expected_base_branch.strip():
        return _result(task_id, "MISSING", "authorized base branch is missing")
    if base_branch != expected_base_branch:
        return _result(task_id, "BLOCKED", "PR base branch differs from the task's authorized base")

    changed_files = task["changed_files"]
    allowed_paths = task["allowed_paths"]
    if (
        not isinstance(changed_files, list)
        or not changed_files
        or any(not isinstance(path, str) or not path.strip() for path in changed_files)
    ):
        return _result(task_id, "MISSING", "PR changed-file evidence is missing or malformed")
    if (
        not isinstance(allowed_paths, list)
        or not allowed_paths
        or any(not isinstance(pattern, str) or not pattern.strip() for pattern in allowed_paths)
    ):
        return _result(task_id, "MISSING", "authorized path scope is missing or malformed")
    outside_scope = [
        path for path in changed_files
        if not any(fnmatch.fnmatchcase(path, pattern) for pattern in allowed_paths)
    ]
    if outside_scope:
        return _result(
            task_id, "BLOCKED",
            "PR contains paths outside authorized scope: " + ", ".join(outside_scope),
        )

    head = task["head_sha"]
    if not isinstance(head, str) or not _SHA.fullmatch(head):
        return _result(task_id, "MISSING", "current PR HEAD SHA is missing or malformed")

    builder_identity = task["builder_identity"]
    builder_identity_ids = task["builder_identity_ids"]
    if not isinstance(builder_identity, str) or not builder_identity.strip():
        return _result(task_id, "BLOCKED", "Builder identity is missing or unverified")
    if (
        not isinstance(builder_identity_ids, list)
        or not builder_identity_ids
        or any(not isinstance(identity, str) or not identity.strip() for identity in builder_identity_ids)
    ):
        return _result(task_id, "BLOCKED", "Builder identity set is missing or malformed")
    if task["builder_identity_verified"] is not True:
        return _result(task_id, "BLOCKED", "Builder identity provenance is not verified")

    required_checks = task["required_checks"]
    if (
        not isinstance(required_checks, list)
        or not required_checks
        or any(not isinstance(name, str) or not name.strip() for name in required_checks)
        or len(set(required_checks)) != len(required_checks)
    ):
        return _result(task_id, "MISSING", "required CI check names are missing, malformed or duplicated")

    checks = task["checks"]
    if not isinstance(checks, list) or not checks:
        return _result(task_id, "MISSING", "CI check evidence is missing")
    if any(not isinstance(check, dict) for check in checks):
        return _result(task_id, "MISSING", "CI check records must be objects")
    if any(
        not isinstance(check.get("name"), str) or not check.get("name", "").strip()
        for check in checks
    ):
        return _result(task_id, "MISSING", "CI check names are missing or malformed")
    if any(check.get("head_sha") != head for check in checks):
        return _result(task_id, "STALE", "one or more CI checks do not match current HEAD")

    checks_by_name = {}
    for check in checks:
        checks_by_name.setdefault(check["name"], []).append(check)
    missing_checks = [name for name in required_checks if name not in checks_by_name]
    if missing_checks:
        return _result(
            task_id, "MISSING",
            "required CI checks are absent: " + ", ".join(missing_checks),
        )

    required_records = [
        check
        for name in required_checks
        for check in checks_by_name[name]
    ]
    if any(
        check.get("status") not in {"queued", "in_progress", "completed"}
        for check in required_records
    ):
        return _result(task_id, "MISSING", "required CI check status is unknown")
    if any(
        check.get("status") == "completed" and check.get("conclusion") != "success"
        for check in required_records
    ):
        return _result(task_id, "FAILED", "every required CI check must complete successfully")
    if any(check.get("status") != "completed" for check in required_records):
        return _result(task_id, "PENDING", "one or more required CI checks are still running")

    reviews = task["reviews"]
    if not isinstance(reviews, list) or not reviews:
        return _result(task_id, "MISSING", "independent review evidence is missing")
    if any(not isinstance(review, dict) for review in reviews):
        return _result(task_id, "MISSING", "review records must be objects")

    current = [review for review in reviews if review.get("head_sha") == head]
    if not current:
        return _result(task_id, "STALE", "no review is tied to current HEAD")
    if any(review.get("state") == "CHANGES_REQUESTED" for review in current):
        return _result(task_id, "FAILED", "review requested changes")

    valid = []
    for review in current:
        reviewer_identity = review.get("reviewer_identity")
        if (
            review.get("state") == "APPROVED"
            and review.get("independent") is True
            and review.get("read_only") is True
            and review.get("identity_verified") is True
            and isinstance(reviewer_identity, str)
            and reviewer_identity.strip()
            and reviewer_identity not in builder_identity_ids
        ):
            valid.append(review)
    if not valid:
        return _result(
            task_id,
            "BLOCKED",
            "reviewer identity must be verified, distinct from Builder, independent, read-only, and approved",
        )

    findings = task.get("critical_high_findings", 0)
    if type(findings) is not int or findings != 0:
        return _result(task_id, "BLOCKED", "unresolved Critical/High findings exist")
    return _result(task_id, "PASSED", "CI and independent review match current HEAD")


def render_report(snapshot: dict) -> str:
    if not isinstance(snapshot, dict):
        raise ValueError("snapshot must be an object")
    tasks = snapshot.get("tasks")
    if not isinstance(tasks, list):
        raise ValueError("snapshot.tasks must be an array")
    rows = [classify(task) for task in tasks]
    return json.dumps({"dispatch_enabled": False, "tasks": rows}, sort_keys=True, indent=2)


def main():
    try:
        print(render_report(json.loads(Path(sys.argv[1]).read_text(encoding="utf-8"))))
    except (OSError, ValueError, IndexError, json.JSONDecodeError) as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
