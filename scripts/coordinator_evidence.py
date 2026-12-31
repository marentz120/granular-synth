#!/usr/bin/env python3
"""Append-only, hash-chained lifecycle evidence. This module never dispatches work."""
from __future__ import annotations

import hashlib
import json
import re
from datetime import datetime, timezone
from pathlib import Path

_SHA = re.compile(r"^[0-9a-f]{40}$")
_GENESIS = "0" * 64
_REQUIRED = {
    "task_id", "prior_state", "new_state", "head_sha", "actor",
    "actor_source", "timestamp", "policy_decision", "ci_evidence",
    "review_evidence",
}


class EvidenceError(ValueError):
    pass


def _canonical(record: dict) -> bytes:
    return json.dumps(record, sort_keys=True, separators=(",", ":"), ensure_ascii=False).encode("utf-8")


def _validate(record: dict) -> None:
    if not isinstance(record, dict):
        raise EvidenceError("evidence record must be an object")
    missing = _REQUIRED - record.keys()
    if missing:
        raise EvidenceError("missing fields: " + ", ".join(sorted(missing)))
    for key in ("task_id", "prior_state", "new_state", "actor", "actor_source", "policy_decision"):
        if not isinstance(record[key], str) or not record[key].strip():
            raise EvidenceError(f"{key} must be a non-empty string")
    if not isinstance(record["head_sha"], str) or not _SHA.fullmatch(record["head_sha"]):
        raise EvidenceError("head_sha must be a full 40-character commit SHA")
    try:
        parsed = datetime.fromisoformat(record["timestamp"].replace("Z", "+00:00"))
    except (TypeError, ValueError, AttributeError) as exc:
        raise EvidenceError("timestamp must be ISO-8601") from exc
    if parsed.tzinfo is None:
        raise EvidenceError("timestamp must include a timezone")
    if not isinstance(record["ci_evidence"], (dict, list)) or not isinstance(record["review_evidence"], (dict, list)):
        raise EvidenceError("CI and review evidence must be JSON objects or arrays")


def _read(path: Path) -> list[dict]:
    if not path.exists():
        return []
    records = []
    previous = _GENESIS
    for number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        if not line.strip():
            raise EvidenceError(f"blank line at record {number}")
        try:
            item = json.loads(line)
        except json.JSONDecodeError as exc:
            raise EvidenceError(f"invalid JSON at record {number}") from exc
        digest = item.pop("record_hash", None)
        if item.get("previous_hash") != previous:
            raise EvidenceError(f"broken hash chain at record {number}")
        expected = hashlib.sha256(previous.encode("ascii") + _canonical(item)).hexdigest()
        if digest != expected:
            raise EvidenceError(f"record hash mismatch at record {number}")
        _validate(item)
        item["record_hash"] = digest
        records.append(item)
        previous = digest
    return records


def append_evidence(path: str | Path, record: dict) -> dict:
    """Append one immutable record; refuses malformed or tampered existing history."""
    target = Path(path)
    _validate(record)
    records = _read(target)
    previous = records[-1]["record_hash"] if records else _GENESIS
    payload = dict(record)
    payload["previous_hash"] = previous
    digest = hashlib.sha256(previous.encode("ascii") + _canonical(payload)).hexdigest()
    stored = dict(payload, record_hash=digest)
    target.parent.mkdir(parents=True, exist_ok=True)
    with target.open("a", encoding="utf-8", newline="\n") as stream:
        stream.write(json.dumps(stored, sort_keys=True, separators=(",", ":"), ensure_ascii=False) + "\n")
    return stored


def read_evidence(path: str | Path) -> list[dict]:
    """Read and verify the complete append-only chain."""
    return _read(Path(path))


def make_transition_record(*, task_id: str, prior_state: str, new_state: str,
                           head_sha: str, actor: str, actor_source: str,
                           policy_decision: str, ci_evidence=None,
                           review_evidence=None, timestamp=None) -> dict:
    return {
        "task_id": task_id,
        "prior_state": prior_state,
        "new_state": new_state,
        "head_sha": head_sha,
        "actor": actor,
        "actor_source": actor_source,
        "timestamp": timestamp or datetime.now(timezone.utc).isoformat(),
        "policy_decision": policy_decision,
        "ci_evidence": ci_evidence if ci_evidence is not None else {},
        "review_evidence": review_evidence if review_evidence is not None else {},
    }
