#!/usr/bin/env python3
"""Validate coordinator task manifests without dispatching external agents."""
import json
import re
import sys
from pathlib import Path

ROOT = Path(".github/agent-tasks")
REQUIRED = {
    "task_id", "title", "authorization", "objective", "scope", "exclusions",
    "acceptance_criteria", "required_checks", "review_policy", "stop_conditions"
}
DECISION = re.compile(r"^DEC-[0-9]{3,}$")
TASK_ID = re.compile(r"^GS-[0-9]{4,}$")


def fail(message: str) -> None:
    print(f"ERROR: {message}", file=sys.stderr)
    raise SystemExit(1)


def nonempty_strings(value, label, minimum=1):
    if not isinstance(value, list) or len(value) < minimum:
        fail(f"{label} must be an array with at least {minimum} item(s)")
    if any(not isinstance(item, str) or not item.strip() for item in value):
        fail(f"{label} must contain only non-empty strings")


def main() -> None:
    schema_path = ROOT / "schema.json"
    if not schema_path.is_file():
        fail("missing .github/agent-tasks/schema.json")
    schema = json.loads(schema_path.read_text(encoding="utf-8"))
    if schema.get("properties", {}).get("dispatch_enabled", {}).get("const") is not False:
        fail("dispatch_enabled must remain hard-coded false")

    manifests = sorted(p for p in ROOT.glob("*.json") if p.name != "schema.json")
    for path in manifests:
        try:
            data = json.loads(path.read_text(encoding="utf-8"))
        except json.JSONDecodeError as exc:
            fail(f"{path}: invalid JSON: {exc}")
        missing = REQUIRED - data.keys()
        if missing:
            fail(f"{path}: missing required fields: {', '.join(sorted(missing))}")
        if set(data) - (REQUIRED | {"dependencies", "dispatch_enabled"}):
            fail(f"{path}: unknown fields present")
        if not TASK_ID.fullmatch(str(data["task_id"])):
            fail(f"{path}: task_id must match GS-####")
        if not isinstance(data["title"], str) or not 8 <= len(data["title"]) <= 120:
            fail(f"{path}: title must be 8-120 characters")
        auth = data["authorization"]
        if not isinstance(auth, dict) or not DECISION.fullmatch(str(auth.get("decision_id", ""))):
            fail(f"{path}: authorization.decision_id must be a DEC-NNN reference")
        if not isinstance(auth.get("source_ref"), str) or not auth["source_ref"].strip():
            fail(f"{path}: authorization.source_ref is required")
        if not isinstance(data["objective"], str) or len(data["objective"]) < 20:
            fail(f"{path}: objective must be at least 20 characters")
        for field in ("scope", "exclusions", "acceptance_criteria", "required_checks", "stop_conditions"):
            nonempty_strings(data[field], f"{path}: {field}")
        review = data["review_policy"]
        if review != {"independent": True, "read_only": True, "exact_head_sha": True}:
            fail(f"{path}: review_policy must require independent, read-only, exact-head review")
        if data.get("dispatch_enabled", False) is not False:
            fail(f"{path}: external dispatch must remain disabled")
        if "dependencies" in data:
            nonempty_strings(data["dependencies"], f"{path}: dependencies", minimum=0)
        print(f"VALID: {path} ({data['task_id']})")
    print(f"Validated {len(manifests)} task manifest(s); no external agent was dispatched.")


if __name__ == "__main__":
    main()
