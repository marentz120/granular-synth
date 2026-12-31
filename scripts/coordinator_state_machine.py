#!/usr/bin/env python3
"""Fail-closed coordinator lifecycle state machine; this module never dispatches work."""
from dataclasses import dataclass
from enum import Enum


class State(str, Enum):
    DRAFT = "DRAFT"
    AUTHORIZATION_CHECK = "AUTHORIZATION_CHECK"
    READY_FOR_BUILDER = "READY_FOR_BUILDER"
    BUILDING = "BUILDING"
    BUILT = "BUILT"
    CI_PENDING = "CI_PENDING"
    REVIEW_PENDING = "REVIEW_PENDING"
    GATE_PASSED = "GATE_PASSED"
    OWNER_DECISION_REQUIRED = "OWNER_DECISION_REQUIRED"
    BLOCKED = "BLOCKED"
    CLOSED = "CLOSED"


TERMINAL = {State.CLOSED}
TRANSITIONS = {
    State.DRAFT: {State.AUTHORIZATION_CHECK, State.BLOCKED},
    State.AUTHORIZATION_CHECK: {State.READY_FOR_BUILDER, State.BLOCKED},
    State.READY_FOR_BUILDER: {State.BUILDING, State.BLOCKED},
    State.BUILDING: {State.BUILT, State.BLOCKED},
    State.BUILT: {State.CI_PENDING, State.BUILDING, State.BLOCKED},
    State.CI_PENDING: {State.REVIEW_PENDING, State.BUILDING, State.BLOCKED},
    State.REVIEW_PENDING: {State.GATE_PASSED, State.BUILDING, State.BLOCKED},
    State.GATE_PASSED: {State.OWNER_DECISION_REQUIRED, State.BUILDING, State.BLOCKED},
    State.OWNER_DECISION_REQUIRED: {State.CLOSED, State.BUILDING, State.BLOCKED},
    State.BLOCKED: {State.AUTHORIZATION_CHECK, State.CLOSED},
    State.CLOSED: set(),
}


class TransitionError(ValueError):
    pass


@dataclass(frozen=True)
class Evidence:
    authorization_active: bool = False
    builder_commit_sha: str = ""
    ci_passed_sha: str = ""
    review_approved_sha: str = ""
    reviewer_independent: bool = False
    reviewer_read_only: bool = False
    exact_sha_gate_passed: bool = False
    owner_disposition_recorded: bool = False


def transition(current, target, evidence=None, current_head_sha=""):
    """Validate one transition. No side effects and no external dispatch."""
    current, target = State(current), State(target)
    evidence = evidence or Evidence()
    if target not in TRANSITIONS[current]:
        raise TransitionError(f"illegal transition: {current.value} -> {target.value}")
    if target == State.READY_FOR_BUILDER and not evidence.authorization_active:
        raise TransitionError("active owner authorization is required")
    if target == State.BUILT:
        if not current_head_sha or evidence.builder_commit_sha != current_head_sha:
            raise TransitionError("Builder commit SHA must match the current exact HEAD")
    if target == State.REVIEW_PENDING:
        if not current_head_sha or evidence.ci_passed_sha != current_head_sha:
            raise TransitionError("CI must pass on the current exact HEAD SHA")
    if target == State.GATE_PASSED:
        if not current_head_sha or evidence.review_approved_sha != current_head_sha:
            raise TransitionError("review approval must match the current exact HEAD SHA")
        if not evidence.reviewer_independent or not evidence.reviewer_read_only:
            raise TransitionError("reviewer must be independent and read-only")
        if not evidence.exact_sha_gate_passed:
            raise TransitionError("exact-SHA gate evidence is required")
    if target == State.CLOSED and current == State.OWNER_DECISION_REQUIRED:
        if not evidence.owner_disposition_recorded:
            raise TransitionError("recorded owner disposition is required")
    return target


def invalidate_for_new_head(previous_head_sha, new_head_sha, current_state):
    """A changed HEAD invalidates prior CI/review/gate evidence."""
    state = State(current_state)
    if previous_head_sha != new_head_sha and state in {
        State.BUILT,
        State.CI_PENDING,
        State.REVIEW_PENDING,
        State.GATE_PASSED,
        State.OWNER_DECISION_REQUIRED,
    }:
        # The new commit needs fresh Builder provenance before CI can be trusted.
        return State.BUILDING
    return state
