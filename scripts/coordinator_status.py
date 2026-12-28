#!/usr/bin/env python3
"""Deterministic, fail-closed status projection for canonical GitHub task snapshots."""
from __future__ import annotations

import json
import sys
from pathlib import Path

VALID_CHECK = {"queued", "in_progress", "completed"}
VALID_CONCLUSION = {"success", "failure", "cancelled", "timed_out", "action_required", "skipped", "neutral"}


def classify(task: dict) -> dict:
    """Classify one normalized task/PR/check/review snapshot without guessing."""
    required = {"task_id", "pr_state", "head_sha", "checks", "reviews", "authorization_active"}
    missing = sorted(required - task.keys())
    if missing:
        return {"task_id": task.get("task_id", "UNKNOWN"), "status": "MISSING", "reasons": ["missing fields: " + ", ".join(missing)]}
    reasons = []
    status = "PENDING"
    if task.get("dispatch_enabled") is not False:
        return {"task_id": task["task_id"], "status": "BLOCKED", "reasons": ["dispatch must remain hard-disabled"]}
    if not task["authorization_active"]:
        return {"task_id": task["task_id"], "status": "BLOCKED", "reasons": ["active authorization is absent"]}
    if task["pr_state"] != "open":
        return {"task_id": task["task_id"], "status": "BLOCKED", "reasons": ["PR is not open"]}
    head = task["head_sha"]
    if not isinstance(head, str) or len(head) != 40:
        return {"task_id": task["task_id"], "status": "MISSING", "reasons": ["current PR HEAD SHA is missing or malformed"]}

    checks = task["checks"]
    if not isinstance(checks, list) or not checks:
        return {"task_id": task["task_id"], "status": "MISSING", "reasons": ["CI check evidence is missing"]}
    stale = [c for c in checks if c.get("head_sha") != head]
    if stale:
        return {"task_id": task["task_id"], "status": "STALE", "reasons": ["one or more CI checks do not match current HEAD"]}
    if any(c.get("status") not in VALID_CHECK for c in checks):
        return {"task_id": task["task_id"], "status": "MISSING", "reasons": ["CI check status is unknown"]}
    failed = [c for c in checks if c.get("status") == "completed" and c.get("conclusion") not in VALID_CONCLUSION]
    if failed or any(c.get("status") == "completed" and c.get("conclusion") not in {"success", "skipped", "neutral"} for c in checks):
        return {"task_id": task["task_id"], "status": "FAILED", "reasons": ["one or more CI checks failed or were cancelled"]}
    if any(c.get("status") != "completed" for c in checks):
        return {"task_id": task["task_id"], "status": "PENDING", "reasons": ["CI is still running"]}

    reviews = task["reviews"]
    if not isinstance(reviews, list) or not reviews:
        return {"task_id": task["task_id"], "status": "MISSING", "reasons": ["independent review evidence is missing"]}
    current = [r for r in reviews if r.get("head_sha") == head]
    if not current:
        return {"task_id": task["task_id"], "status": "STALE", "reasons": ["no review is tied to current HEAD"]}
    valid = [r for r in current if r.get("state") == "APPROVED" and r.get("independent") is True and r.get("read_only") is True and r.get("identity_verified") is True]
    if not valid:
        if any(r.get("state") == "CHANGES_REQUESTED" for r in current):
            return {"task_id": task["task_id"], "status": "FAILED", "reasons": ["review requested changes"]}
        return {"task_id": task["task_id"], "status": "BLOCKED", "reasons": ["reviewer identity, independence, read-only provenance, or approval is unverified"]}
    if task.get("critical_high_findings", 0) != 0:
        return {"task_id": task["task_id"], "status": "BLOCKED", "reasons": ["unresolved Critical/High findings exist"]}
    return {"task_id": task["task_id"], "status": "PASSED", "reasons": ["CI and independent review match current HEAD"]}


def render_report(snapshot: dict) -> str:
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
