#!/usr/bin/env python3
"""Read-only GitHub PR/CI/review snapshot for the non-dispatching coordinator."""
from __future__ import annotations

import argparse
import base64
import hashlib
import json
import os
import re
import sys
import urllib.error
import urllib.request
from datetime import datetime, timezone
from pathlib import Path

from coordinator_evidence import append_evidence, make_transition_record
from coordinator_status import classify


API_ROOT = "https://api.github.com"


def _api_get(url: str, token: str, *, optional: bool = False):
    if not token:
        raise RuntimeError("GITHUB_TOKEN is required; no credentials are read from files")
    request = urllib.request.Request(
        url,
        headers={
            "Accept": "application/vnd.github+json",
            "Authorization": f"Bearer {token}",
            "X-GitHub-Api-Version": "2022-11-28",
            "User-Agent": "granular-synth-coordinator-readonly",
        },
        method="GET",
    )
    try:
        with urllib.request.urlopen(request, timeout=20) as response:
            return json.loads(response.read().decode("utf-8"))
    except urllib.error.HTTPError as exc:
        if optional and exc.code == 404:
            return None
        raise RuntimeError(f"GitHub API GET failed ({exc.code}) for {url}") from exc
    except (urllib.error.URLError, TimeoutError, json.JSONDecodeError) as exc:
        raise RuntimeError(f"GitHub API request failed for {url}: {exc}") from exc


def _decode_contents(record) -> str:
    if not isinstance(record, dict):
        return ""
    encoded = record.get("content", "")
    if not encoded:
        return ""
    try:
        return base64.b64decode(encoded).decode("utf-8")
    except (ValueError, UnicodeDecodeError) as exc:
        raise RuntimeError("GitHub Contents API returned invalid base64 UTF-8") from exc


def _decision_is_active(decisions_log: str, decision_id: str) -> bool:
    pattern = re.compile(
        rf"(?ms)^###\s+{re.escape(decision_id)}(?:\s|$)(.*?)(?=^###\s+DEC-[0-9]+|\Z)"
    )
    match = pattern.search(decisions_log)
    if not match:
        return False
    return re.search(r"(?im)^\*\*Status:\*\*\s*Approved\b", match.group(1)) is not None


def _string_id(value) -> str:
    return str(value) if value is not None else ""


def _get_all_pages(get_json, url: str, *, page_size: int = 100,
                   collection_key: str | None = None) -> list:
    """Fetch a complete GitHub REST collection; fail rather than accept a truncated page set."""
    if not isinstance(page_size, int) or page_size < 1 or page_size > 100:
        raise ValueError("page_size must be between 1 and 100")
    separator = "&" if "?" in url else "?"
    results = []
    page = 1
    expected_total = None
    while True:
        payload = get_json(f"{url}{separator}per_page={page_size}&page={page}")
        if collection_key is None:
            if not isinstance(payload, list):
                raise RuntimeError("GitHub collection response must be an array")
            items = payload
        else:
            if not isinstance(payload, dict) or not isinstance(payload.get(collection_key), list):
                raise RuntimeError(f"GitHub collection response must contain {collection_key}")
            items = payload[collection_key]
            total = payload.get("total_count")
            if type(total) is not int or total < 0:
                raise RuntimeError("GitHub collection total_count is missing or malformed")
            if expected_total is not None and total != expected_total:
                raise RuntimeError("GitHub collection total_count changed during pagination")
            expected_total = total
        if len(items) > page_size:
            raise RuntimeError("GitHub collection page exceeds the requested page size")
        results.extend(items)
        if collection_key is not None:
            if len(results) >= expected_total:
                return results
        elif len(items) < page_size:
            return results
        page += 1


def normalize_snapshot(
    *,
    repository: str,
    pr_number: int,
    task: dict,
    pr: dict,
    reviews: list,
    check_runs: list,
    commits: list,
    changed_files: list,
    main_sha: str,
    decisions_log: str,
    identity_policy: dict | None = None,
) -> dict:
    """Convert authoritative GitHub API responses into a fail-closed status snapshot."""
    identity_policy = identity_policy if isinstance(identity_policy, dict) else {}
    head_sha = pr.get("head", {}).get("sha", "")
    decision_id = task.get("authorization", {}).get("decision_id", "")

    approved_builders = {
        _string_id(item) for item in identity_policy.get("builder_github_ids", [])
    }
    approved_reviewers = {
        _string_id(item) for item in identity_policy.get("reviewer_github_ids", [])
    }
    read_only_reviewers = {
        _string_id(item) for item in identity_policy.get("read_only_reviewer_github_ids", [])
    }

    builder_ids = sorted({
        _string_id(commit.get("author", {}).get("id"))
        for commit in commits
        if isinstance(commit, dict) and isinstance(commit.get("author"), dict)
        and commit.get("author", {}).get("id") is not None
    })
    builder_ids = [identity for identity in builder_ids if identity]
    builder_verified = bool(builder_ids) and all(
        identity in approved_builders for identity in builder_ids
    )
    builder_identity_ids = [f"github-user:{identity}" for identity in builder_ids]
    if not builder_identity_ids:
        builder_identity_ids = ["unverified-builder"]
    builder_identity = ",".join(builder_identity_ids)

    normalized_reviews = []
    for review in reviews:
        if not isinstance(review, dict):
            continue
        user = review.get("user") or {}
        reviewer_id = _string_id(user.get("id")) if isinstance(user, dict) else ""
        reviewer_identity = f"github-user:{reviewer_id}" if reviewer_id else ""
        builder_identity_set = set(builder_identity_ids)
        normalized_reviews.append({
            "head_sha": review.get("commit_id", ""),
            "state": review.get("state", ""),
            "reviewer_identity": reviewer_identity,
            "identity_verified": bool(reviewer_id and reviewer_id in approved_reviewers),
            "read_only": bool(reviewer_id and reviewer_id in read_only_reviewers),
            "independent": bool(reviewer_identity and reviewer_identity not in builder_identity_set),
            "submitted_at": review.get("submitted_at"),
        })

    normalized_checks = []
    for check in check_runs:
        if not isinstance(check, dict):
            continue
        normalized_checks.append({
            "name": check.get("name", "UNKNOWN"),
            "head_sha": check.get("head_sha", head_sha),
            "status": check.get("status", "unknown"),
            "conclusion": check.get("conclusion"),
            "completed_at": check.get("completed_at"),
            "details_url": check.get("details_url"),
        })

    snapshot = {
        "task_id": task.get("task_id", "UNKNOWN"),
        "pr_state": pr.get("state", "unknown"),
        "head_sha": head_sha,
        "base_branch": pr.get("base", {}).get("ref", ""),
        "expected_base_branch": task.get("base_branch", ""),
        "changed_files": [
            item.get("filename") for item in changed_files
            if isinstance(item, dict) and isinstance(item.get("filename"), str)
        ],
        "allowed_paths": task.get("scope", []),
        "authorization_active": _decision_is_active(decisions_log, decision_id),
        "dispatch_enabled": False,
        "builder_identity": builder_identity,
        "builder_identity_ids": builder_identity_ids,
        "builder_identity_verified": builder_verified,
        "required_checks": task.get("required_checks", []),
        "checks": normalized_checks,
        "reviews": normalized_reviews,
        # GitHub review records do not, by themselves, prove that structured findings
        # were fully enumerated. Keep this unknown until trusted review attestation exists.
        "critical_high_findings": None,
    }
    projection = classify(snapshot)
    return {
        "collected_at": datetime.now(timezone.utc).isoformat(),
        "source": "github-api-read-only",
        "repository": repository,
        "pr_number": pr_number,
        "task_id": task.get("task_id", "UNKNOWN"),
        "head_sha": head_sha,
        "base_branch": pr.get("base", {}).get("ref", ""),
        "base_sha": pr.get("base", {}).get("sha", ""),
        "main_sha": main_sha,
        "changed_files": [
            item.get("filename") for item in changed_files
            if isinstance(item, dict) and isinstance(item.get("filename"), str)
        ],
        "required_checks": task.get("required_checks", []),
        "authorization_decision_id": decision_id,
        "snapshot": snapshot,
        "projection": projection,
        "dispatch_enabled": False,
    }


def collect_snapshot(repository: str, pr_number: int, task_id: str, token: str,
                     request_json=None) -> dict:
    if not re.fullmatch(r"[A-Za-z0-9_.-]+/[A-Za-z0-9_.-]+", repository):
        raise ValueError("repository must be owner/name")
    if pr_number <= 0:
        raise ValueError("pull request number must be positive")
    task_path = Path(".github") / "agent-tasks" / f"{task_id}.json"
    try:
        task = json.loads(task_path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        raise RuntimeError(f"cannot load task manifest {task_path}: {exc}") from exc

    get_json = request_json or (lambda url, optional=False: _api_get(url, token, optional=optional))
    root = f"{API_ROOT}/repos/{repository}"
    pr = get_json(f"{root}/pulls/{pr_number}")
    if not isinstance(pr, dict):
        raise RuntimeError("GitHub PR response is missing or malformed")
    head_sha = pr.get("head", {}).get("sha")
    if not isinstance(head_sha, str) or not re.fullmatch(r"[0-9a-f]{40}", head_sha):
        raise RuntimeError("GitHub PR HEAD SHA is missing or malformed")

    reviews = _get_all_pages(get_json, f"{root}/pulls/{pr_number}/reviews")
    checks = _get_all_pages(
        get_json,
        f"{root}/commits/{head_sha}/check-runs",
        collection_key="check_runs",
    )
    commits = _get_all_pages(get_json, f"{root}/pulls/{pr_number}/commits")
    changed_files = _get_all_pages(get_json, f"{root}/pulls/{pr_number}/files")
    main_ref = get_json(f"{root}/git/ref/heads/main")
    decisions_record = get_json(
        f"{root}/contents/docs/DECISIONS_LOG.md?ref=main",
        optional=True,
    )
    identity_record = get_json(
        f"{root}/contents/.github/coordinator/identity-policy.json?ref=main",
        optional=True,
    )

    if (
        not isinstance(reviews, list)
        or not isinstance(checks, list)
        or not isinstance(commits, list)
        or not isinstance(changed_files, list)
    ):
        raise RuntimeError("GitHub PR, review, check or commit response has an unexpected shape")
    if not isinstance(main_ref, dict):
        raise RuntimeError("cannot verify current main ref")

    return normalize_snapshot(
        repository=repository,
        pr_number=pr_number,
        task=task,
        pr=pr,
        reviews=reviews,
        check_runs=checks,
        commits=commits,
        changed_files=changed_files,
        main_sha=main_ref.get("object", {}).get("sha", ""),
        decisions_log=_decode_contents(decisions_record),
        identity_policy=json.loads(_decode_contents(identity_record) or "{}"),
    )


def render_step_summary(report: dict) -> str:
    """Render a compact, immutable-per-run evidence view for the GitHub Actions summary."""
    canonical = json.dumps(report, sort_keys=True, separators=(",", ":"), ensure_ascii=False).encode("utf-8")
    digest = hashlib.sha256(canonical).hexdigest()
    projection = report["projection"]
    snapshot = report["snapshot"]
    rows = [
        "## Coordinator — authoritative GitHub snapshot",
        "",
        f"- Repository: `{report['repository']}`",
        f"- Pull request: #{report['pr_number']}",
        f"- Exact HEAD: `{report['head_sha']}`",
        f"- Base: `{report['base_branch']}`",
        f"- Main SHA: `{report['main_sha']}`",
        f"- Status: **{projection['status']}**",
        f"- Active authorization on main: `{snapshot['authorization_active']}`",
        f"- Builder provenance verified: `{snapshot['builder_identity_verified']}`",
        f"- CI records: {len(snapshot['checks'])}",
        f"- Review records: {len(snapshot['reviews'])}",
        f"- Dispatch enabled: `false`",
        "",
        "### Gate reasons",
    ]
    rows.extend(f"- {reason}" for reason in projection["reasons"])
    rows.extend(["", "### Exact-HEAD CI"])
    rows.extend(
        f"- {check['name']}: {check['status']} / {check.get('conclusion') or 'no conclusion'}"
        for check in snapshot["checks"]
    )
    rows.extend(["", "### Changed files"])
    rows.extend(f"- `{name}`" for name in report["changed_files"])
    rows.extend(["", f"Snapshot SHA-256: `{digest}`", ""])
    return "\n".join(rows)


def write_evidence_bundle(report: dict, snapshot_path: str | Path,
                         audit_path: str | Path) -> dict:
    """Persist one exact-HEAD snapshot and one hash-chained lifecycle evidence record."""
    snapshot_target = Path(snapshot_path)
    audit_target = Path(audit_path)
    snapshot_target.parent.mkdir(parents=True, exist_ok=True)
    snapshot_target.write_text(
        json.dumps(report, sort_keys=True, indent=2, ensure_ascii=False) + "\n",
        encoding="utf-8",
    )
    snapshot = report["snapshot"]
    record = make_transition_record(
        task_id=report["task_id"],
        prior_state="GITHUB_SNAPSHOT_COLLECTED",
        new_state=report["projection"]["status"],
        head_sha=report["head_sha"],
        actor="github-actions:coordinator-policy-validation",
        actor_source="github-api-read-only",
        policy_decision=report["projection"]["status"],
        ci_evidence=snapshot["checks"],
        review_evidence=snapshot["reviews"],
        timestamp=report["collected_at"],
    )
    return append_evidence(audit_target, record)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--repository", default=os.environ.get("GITHUB_REPOSITORY", ""))
    parser.add_argument("--pr", type=int, default=int(os.environ.get("PULL_REQUEST_NUMBER", "0")))
    parser.add_argument("--task", default=os.environ.get("TASK_ID", "GS-0068"))
    args = parser.parse_args()

    try:
        report = collect_snapshot(
            repository=args.repository,
            pr_number=args.pr,
            task_id=args.task,
            token=os.environ.get("GITHUB_TOKEN", ""),
        )
    except (RuntimeError, ValueError) as exc:
        print(f"SNAPSHOT_ERROR: {exc}", file=sys.stderr)
        return 1

    rendered = json.dumps(report, sort_keys=True, indent=2)
    print(rendered)
    snapshot_path = os.environ.get("COORDINATOR_SNAPSHOT_PATH")
    audit_path = os.environ.get("COORDINATOR_AUDIT_PATH")
    if snapshot_path or audit_path:
        if not snapshot_path or not audit_path:
            print("SNAPSHOT_ERROR: both evidence output paths must be configured", file=sys.stderr)
            return 1
        try:
            stored_record = write_evidence_bundle(report, snapshot_path, audit_path)
        except (OSError, ValueError) as exc:
            print(f"EVIDENCE_WRITE_ERROR: {exc}", file=sys.stderr)
            return 1
        print(f"EVIDENCE_RECORD_HASH={stored_record['record_hash']}")
    summary_path = os.environ.get("GITHUB_STEP_SUMMARY")
    if summary_path:
        with Path(summary_path).open("a", encoding="utf-8") as summary_file:
            summary_file.write(render_step_summary(report))
    print(f"COORDINATOR_STATUS={report['projection']['status']}")
    print("DISPATCH_ENABLED=false")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
