#!/usr/bin/env python3
"""Fail-closed validation for non-dispatching coordinator task manifests."""
import json
import re
import sys
from pathlib import Path

ROOT = Path(".github/agent-tasks")
REQUIRED = {
    "task_id", "title", "base_branch", "authorization", "objective", "scope", "exclusions",
    "acceptance_criteria", "required_checks", "review_policy", "stop_conditions",
}
OPTIONAL = {"dependencies", "dispatch_enabled"}
TASK_ID = re.compile(r"^GS-[0-9]{4,}$")
DECISION_ID = re.compile(r"^DEC-[0-9]{3,}$")
REVIEW_POLICY = {
    "independent": True,
    "read_only": True,
    "exact_head_sha": True,
}


class ValidationError(Exception):
    """Raised when repository-controlled task data violates policy."""


def require(condition, message):
    if not condition:
        raise ValidationError(message)


def nonempty_string(value, label, minimum=1, maximum=None):
    require(isinstance(value, str), f"{label} must be a string")
    require(len(value.strip()) >= minimum, f"{label} must be at least {minimum} characters")
    if maximum is not None:
        require(len(value) <= maximum, f"{label} must be at most {maximum} characters")


def string_array(value, label, minimum_items=1, minimum_string_length=1):
    require(isinstance(value, list), f"{label} must be an array")
    require(len(value) >= minimum_items, f"{label} must contain at least {minimum_items} item(s)")
    for index, item in enumerate(value):
        nonempty_string(item, f"{label}[{index}]", minimum=minimum_string_length)


def load_json(path):
    try:
        return json.loads(path.read_text(encoding="utf-8"))
    except OSError as exc:
        raise ValidationError(f"cannot read {path}: {exc}") from exc
    except json.JSONDecodeError as exc:
        raise ValidationError(f"{path}: invalid JSON: {exc}") from exc


def validate_schema(schema):
    require(isinstance(schema, dict), "task schema must be a JSON object")
    properties = schema.get("properties")
    require(isinstance(properties, dict), "task schema properties must be an object")
    dispatch = properties.get("dispatch_enabled")
    require(
        isinstance(dispatch, dict) and dispatch.get("const") is False,
        "schema must hard-code dispatch_enabled to false",
    )
    require(schema.get("additionalProperties") is False,
            "task schema must reject additional properties")


def validate_manifest(path, data):
    require(isinstance(data, dict), f"{path}: manifest must be a JSON object")
    missing = REQUIRED - data.keys()
    require(not missing, f"{path}: missing required fields: {', '.join(sorted(missing))}")
    unknown = data.keys() - (REQUIRED | OPTIONAL)
    require(not unknown, f"{path}: unknown fields: {', '.join(sorted(unknown))}")

    task_id = data["task_id"]
    nonempty_string(task_id, f"{path}: task_id")
    require(TASK_ID.fullmatch(task_id) is not None,
            f"{path}: task_id must match GS-####")

    nonempty_string(data["title"], f"{path}: title", minimum=8, maximum=120)
    nonempty_string(data["base_branch"], f"{path}: base_branch")
    nonempty_string(data["objective"], f"{path}: objective", minimum=20)

    authorization = data["authorization"]
    require(isinstance(authorization, dict), f"{path}: authorization must be an object")
    require(
        authorization.keys() <= {"decision_id", "source_ref", "owner_approval_record"},
        f"{path}: authorization contains unknown fields",
    )
    require({"decision_id", "source_ref"} <= authorization.keys(),
            f"{path}: authorization requires decision_id and source_ref")
    decision_id = authorization["decision_id"]
    nonempty_string(decision_id, f"{path}: authorization.decision_id")
    require(DECISION_ID.fullmatch(decision_id) is not None,
            f"{path}: authorization.decision_id must match DEC-NNN")
    nonempty_string(authorization["source_ref"], f"{path}: authorization.source_ref")
    if "owner_approval_record" in authorization:
        nonempty_string(authorization["owner_approval_record"],
                        f"{path}: authorization.owner_approval_record")

    for field in ("scope", "exclusions", "acceptance_criteria", "required_checks", "stop_conditions"):
        min_length = 8 if field == "acceptance_criteria" else 1
        string_array(data[field], f"{path}: {field}", minimum_string_length=min_length)

    review = data["review_policy"]
    require(review == REVIEW_POLICY,
            f"{path}: review_policy must require independent, read-only, exact-head review")

    if "dependencies" in data:
        string_array(data["dependencies"], f"{path}: dependencies", minimum_items=0)

    require(data.get("dispatch_enabled", False) is False,
            f"{path}: external dispatch must remain disabled")
    return task_id


def main():
    try:
        schema_path = ROOT / "schema.json"
        require(schema_path.is_file(), "missing .github/agent-tasks/schema.json")
        validate_schema(load_json(schema_path))

        manifests = sorted(path for path in ROOT.glob("*.json") if path.name != "schema.json")
        require(bool(manifests), "no task manifests found; refusing an empty coordinator contract")
        seen_ids = set()
        for path in manifests:
            task_id = validate_manifest(path, load_json(path))
            require(task_id not in seen_ids, f"{path}: duplicate task_id {task_id}")
            seen_ids.add(task_id)
            print(f"VALID: {path} ({task_id})")

        print(f"Validated {len(manifests)} task manifest(s); external dispatch remains disabled.")
    except ValidationError as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
