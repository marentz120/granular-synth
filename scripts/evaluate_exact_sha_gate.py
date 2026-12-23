#!/usr/bin/env python3
"""Exact-HEAD coordinator gate. Consumes evidence JSON; never merges or dispatches."""
import json
import sys
from pathlib import Path


FORBIDDEN_PREFIXES = (
    ".github/workflows/", "CLAUDE.md", "docs/DECISIONS_LOG.md",
    "CMakeLists.txt", "src/audio/", "src/dsp/",
)


def within_scope(path, patterns):
    from fnmatch import fnmatch
    return any(fnmatch(path, pattern) for pattern in patterns)


def evaluate(evidence):
    errors = []
    head = evidence.get("current_head_sha")
    builder_sha = evidence.get("builder_commit_sha")
    if not isinstance(head, str) or not head:
        errors.append("current_head_sha is missing")
    if builder_sha != head:
        errors.append("Builder SHA does not match current PR HEAD")

    checks = evidence.get("required_checks")
    if not isinstance(checks, list) or not checks:
        errors.append("required_checks must be a non-empty list")
    else:
        for item in checks:
            if not isinstance(item, dict) or item.get("head_sha") != head:
                errors.append("CI check is not bound to current HEAD SHA")
                continue
            if item.get("status") != "completed" or item.get("conclusion") != "success":
                errors.append("every required CI check must be completed successfully")

    review = evidence.get("review")
    allowlist = evidence.get("approved_reviewer_ids")
    if not isinstance(review, dict):
        errors.append("independent review evidence is missing")
    else:
        reviewer = review.get("reviewer_id")
        if not isinstance(allowlist, list) or reviewer not in allowlist:
            errors.append("reviewer identity is not on the owner-approved allowlist")
        if reviewer == evidence.get("builder_identity"):
            errors.append("self-review is prohibited")
        if review.get("head_sha") != head or review.get("state") != "APPROVED":
            errors.append("review must approve the exact current HEAD SHA")
        if review.get("read_only_during_review") is not True:
            errors.append("reviewer read-only provenance is not verified")
        findings = review.get("findings", [])
        if not isinstance(findings, list):
            errors.append("review findings must be a list")
        elif any(isinstance(f, dict) and f.get("severity") in {"Critical", "High"}
                 and f.get("resolved") is not True for f in findings):
            errors.append("unresolved Critical/High review findings remain")

    patterns = evidence.get("allowed_paths")
    changed = evidence.get("changed_files")
    if not isinstance(patterns, list) or not patterns or not isinstance(changed, list):
        errors.append("allowed_paths and changed_files must be non-empty lists")
    else:
        for path in changed:
            if not isinstance(path, str) or not within_scope(path, patterns):
                errors.append(f"changed file is outside approved scope: {path}")
            if isinstance(path, str) and path.startswith(FORBIDDEN_PREFIXES):
                errors.append(f"prohibited path changed: {path}")

    if evidence.get("authorization_active") is not True:
        errors.append("active authorization on main is not verified")
    if evidence.get("base_branch_authorized") is not True:
        errors.append("PR base branch authorization is not verified")
    return {"passed": not errors, "errors": errors, "head_sha": head}


def main():
    if len(sys.argv) != 2:
        print("usage: evaluate_exact_sha_gate.py evidence.json", file=sys.stderr)
        return 2
    try:
        evidence = json.loads(Path(sys.argv[1]).read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        print(f"invalid evidence: {exc}", file=sys.stderr)
        return 2
    if not isinstance(evidence, dict):
        print("evidence must be a JSON object", file=sys.stderr)
        return 2
    result = evaluate(evidence)
    print(json.dumps(result, indent=2))
    return 0 if result["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
