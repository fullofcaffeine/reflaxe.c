#!/usr/bin/env python3
"""Warn, and at a limit refuse, when too much finished work waits outside main.

Why: from 2026-08-15 to 2026-12-23 the remote main branch did not move, and
finished work grew into one pull request with about 142,000 hand-written
lines. Its checks failed for a while, nobody asked for the merge when they
were green, and nothing showed the size. This check shows the size at every
commit and merge, and stops the growth at a limit.

Model: "waiting work" is the hand-written lines that a branch has and
`origin/main` does not. Generated files do not count: the expected roots of
`docs/specs/fixture-taxonomy.json`, and `.beads/issues.jsonl`. A `work/...`
branch holds one task or one slice of a pull request; every other branch is
shared, and finished work joins it.

Rule, for each commit or merge:
1. No hand-written added line, or a merge that only brings main in: allowed
   in silence. The way that makes the pile smaller is never blocked.
2. On a `work/...` branch: a warning at most, about that branch's own lines.
3. On a shared branch: a warning from `warnLines` or `warnDays`, a refusal
   from `refuseLines` or `refuseDays` (`docs/specs/waiting-work.json`). The
   age starts again when a merge brings main in.

Limits: local Git only, so it trusts the local `origin/main` and says how old
the last fetch is. Git runs no hook before a fast-forward, so the post-merge
hook can only report one afterwards: join finished work with
`git merge --no-ff`. Git runs none of these hooks for a cherry-pick or a
clean revert, so those are not checked. Merging main in starts the age again
even when lines still wait; only the line limit holds then. A moved file
counts as new lines. `--no-verify` skips every hook. A broken read never
blocks: the check then says "not checked".

Exit codes: 0 allowed, 1 refused, 2 invalid file or arguments (never in a hook).
"""

from __future__ import annotations

import argparse
import datetime
import json
import os
import subprocess
import sys
import time
from pathlib import Path

CONFIG_PATH = "docs/specs/waiting-work.json"
TAXONOMY_PATH = "docs/specs/fixture-taxonomy.json"
LIMIT_KEYS = ("warnLines", "warnDays", "refuseLines", "refuseDays")
CONFIG_KEYS = ("schemaVersion", "purpose", "integrationRef", "limits")
PREFIX = "[waiting-work] "
DAY = 86400
MAIN_MERGES_READ = 25  # how many merges the age rule inspects at most


class Repository:
    """Read-only Git access for one checkout; a failed call returns None."""

    def __init__(self, top: str) -> None:
        self.top = top
        self.excluded = [".beads/issues.jsonl"]
        try:
            taxonomy = json.loads(Path(top, TAXONOMY_PATH).read_text(encoding="utf-8"))
            for suite in taxonomy["snapshotPolicy"]["managedSuites"]:
                self.excluded.extend(str(root) for root in suite["expectedRoots"])
        except (OSError, ValueError, KeyError, TypeError):
            pass  # without the taxonomy only the Beads export is left out

    def git(self, *arguments: str) -> str | None:
        result = subprocess.run(
            ["git", "-C", self.top, *arguments],
            check=False,
            capture_output=True,
            text=True,
            timeout=30,
        )
        return result.stdout.strip() if result.returncode == 0 else None

    def commit(self, revision: str) -> str | None:
        return self.git("rev-parse", "-q", "--verify", revision + "^{commit}")

    def is_ancestor(self, older: str, newer: str) -> bool:
        return self.git("merge-base", "--is-ancestor", older, newer) is not None

    def merge_base(self, left: str, right: str) -> str:
        base = self.git("merge-base", left, right)
        if not base:
            raise LookupError(f"{left[:12]} and {right[:12]} share no history")
        return base

    def added(self, *diff_arguments: str) -> int:
        """Count added hand-written lines; Git skips the generated roots itself."""
        output = self.git(
            "diff", "--numstat", "--no-renames", *diff_arguments, "--", ".",
            *[":(top,exclude,literal)" + root for root in self.excluded],
        )  # fmt: skip
        counts = [line.split("\t", 1)[0] for line in (output or "").splitlines()]
        return sum(int(count) for count in counts if count.isdigit())

    def waiting_since(self, tip: str, main: str) -> int | None:
        """When did the oldest work that still waits join `tip`? None: never.

        Only the branch's own line of commits counts (`--first-parent`): a
        merged task was not finished until it joined. The walk stops at the
        newest merge that brought main in. Work that landed as a different
        commit, such as a cherry-picked slice, would otherwise keep its age.
        """
        output = self.git(
            "log", "--first-parent", "--format=%ct %P", tip, "--not", main
        )
        oldest, merges = None, 0
        for line in (output or "").splitlines():
            stamp, *parents = line.split()
            others = parents[1:]
            if others and merges < MAIN_MERGES_READ:
                merges += 1
                if any(self.is_ancestor(parent, main) for parent in others):
                    break
            oldest = int(stamp)
        return oldest


def validation_errors(config: object) -> list[str]:
    """Return every reason why the tracked file is not usable."""
    if not isinstance(config, dict):
        return ["the file must hold one JSON object"]
    errors: list[str] = []
    if not config.get("integrationRef") or config.get("schemaVersion") != 1:
        errors.append("schemaVersion must be 1 and integrationRef must name main")
    limits = config.get("limits")
    if not isinstance(limits, dict) or sorted(limits) != sorted(LIMIT_KEYS):
        errors.append("limits must hold exactly: " + ", ".join(LIMIT_KEYS))
    elif not all(type(limits[key]) is int and limits[key] > 0 for key in LIMIT_KEYS):
        errors.append("each limit must be a whole number above zero")
    if set(config) - set(CONFIG_KEYS):
        errors.append("the file has unknown fields; it holds no exceptions")
    return errors


def days_text(days: int) -> str:
    return "1 day" if days == 1 else f"{days} days"


class Change:
    """What joins the branch: a staged commit, a merge, or a replayed commit."""

    head = ""  # the branch tip before the change
    branch: str | None = None  # None for a detached checkout
    merged: str | None = None  # the commit that a merge brings in
    result: str | None = None  # a commit that holds the result; None: the index
    fast_forward = False  # it already happened; Git ran no hook before it
    pushed = False  # a fast-forward to commits that the branch's remote has
    now = 0

    def to_result(self, start: str) -> tuple[str, ...]:
        """The `git diff` arguments that compare `start` with the result."""
        return ("--cached", start) if self.result is None else (start, self.result)


def evaluate(repo: Repository, config: dict, change: Change) -> tuple[bool, list[str]]:
    """Decide one change. Returns (refused, the lines to print)."""
    limits, main_name = config["limits"], config["integrationRef"]
    main = repo.commit(main_name)
    if main is None:
        return False, [f"not checked: {main_name} is not known here. Run git fetch."]
    head, branch, is_merge = change.head, change.branch, change.merged is not None
    act = "this merge" if is_merge else "this commit"
    if is_merge and repo.is_ancestor(change.merged, main):
        return False, []  # the merge only brings main in
    # The cheapest question first: a commit of generated files only ends here.
    brought = repo.added(*change.to_result(head))
    if brought == 0 and not is_merge:
        return False, []
    limit_text = f"{limits['refuseLines']:,} lines or {days_text(limits['refuseDays'])}"

    def report(lines: int, since: int | None, where: str) -> tuple[str, int]:
        since = change.now if since is None else since
        age = max(0, (change.now - since) // DAY)
        day = datetime.datetime.fromtimestamp(since, datetime.timezone.utc)
        return (
            f"{lines:,} hand-written lines wait on {where} since {day:%Y-%m-%d} "
            f"({days_text(age)}): {main_name} does not have them."
        ), age

    if branch is None or branch.startswith("work/"):
        # Git does not record where a task branch started. The nearest shared
        # branch is the one that lacks the fewest commits of this branch.
        names = repo.git("for-each-ref", "--format=%(refname:short)", "refs/heads")
        nearest: tuple[int, str] = (10**9, main_name)
        for name in [*(names or "").splitlines(), main_name]:
            if name.startswith("work/") or name == branch:
                continue
            missing = repo.git("rev-list", "--count", head, "--not", name)
            if missing is not None and int(missing) < nearest[0]:
                nearest = (int(missing), name)
        start = repo.merge_base(head, nearest[1])
        own = repo.added(start, head) + brought
        text, age = report(
            own, repo.waiting_since(head, start), branch or "this detached checkout"
        )
        if own < limits["warnLines"] and age < limits["warnDays"]:
            return False, []
        return False, [
            text + f" Measured from {nearest[1]}.",
            "Warning only: a work/ branch is never refused, so a review fix on "
            "an old slice always passes. Next step: have it reviewed and merged "
            "while it is small.",
        ]

    # The pile before and after. A pile is measured from a floor on main. A
    # merge can bring a newer main with it; the result is then measured from
    # the newer floor, or the lines that main has would count as waiting.
    head_floor = repo.merge_base(main, head)
    result_floor = head_floor
    if is_merge:
        merged_floor = repo.merge_base(main, change.merged)
        if repo.is_ancestor(head_floor, merged_floor):
            result_floor = merged_floor

    before = repo.added(head_floor, head)
    after = before + brought
    if is_merge:
        after = repo.added(*change.to_result(result_floor))
    growth = after - before
    if growth <= 0:
        return False, []  # nothing hand-written joins: never in the way

    since = None
    if before > 0:
        since = repo.waiting_since(head, main)
    text, age = report(after, since, branch)
    over = after >= limits["refuseLines"] or age >= limits["refuseDays"]
    if not over and after < limits["warnLines"] and age < limits["warnDays"]:
        return False, []

    lines = [text + f" {act.capitalize()} adds {growth:,}."]
    if over and change.fast_forward:
        undo = (
            " To undo it, only if you just made this merge and committed "
            f"nothing after it: `git reset --keep {head}`."
        )
        lines.append(
            f"NOT STOPPED: this was a fast-forward, and Git runs no hook before "
            f"one. It is above the limit of {limit_text} and a merge commit "
            "would have been refused. Join finished work with `git merge --no-ff`."
            + ("" if change.pushed else undo)
        )
    elif over:
        lines.append(
            f"REFUSED: {act} puts the pile at or above the limit of {limit_text}. "
            + (
                "The merge is not committed: run `git merge --abort`."
                if is_merge
                else "Nothing was committed."
            )
        )
    else:
        lines.append(f"Warning only. The limit is {limit_text}.")
    lines.append(
        f"Next step: cut the oldest finished part of {branch} into a work/ "
        f"branch from {main_name} and open a small pull request for it."
    )
    if over:
        lines.append(
            f"Still allowed: a commit on a work/ branch, a new branch from "
            f"{main_name}, and a merge of {main_name} into this branch."
        )
    return over and not change.fast_forward, lines


def read_change(repo: Repository, options: argparse.Namespace) -> Change | None:
    """Describe the change that Git is about to make, or just made."""
    change = Change()
    change.now = int(time.time())
    if options.replay_commit:
        commit = repo.commit(options.replay_commit)
        parents = (repo.git("rev-list", "--parents", "-1", commit or "") or "").split()
        if len(parents) < 2:
            raise LookupError("the commit to replay, or its parent, is not here")
        change.head, change.result, change.branch = parents[1], commit, options.branch
        change.merged = parents[2] if len(parents) > 2 else None
        change.now = int(repo.git("log", "-1", "--format=%ct", commit))
        return change
    head = repo.commit("HEAD")
    if head is None:
        return None  # the first commit of a repository
    change.head = head
    change.branch = repo.git("symbolic-ref", "--short", "-q", "HEAD")
    if options.hook == "post-merge":
        # After a fast-forward the merged commit is the new HEAD itself. After
        # a merge commit it is not, and pre-merge-commit already checked that.
        before = repo.commit("ORIG_HEAD")
        if "GITHEAD_" + head not in os.environ or before in (None, head):
            return None
        change.head, change.merged, change.result = before, head, head
        change.fast_forward = True
        remote = repo.commit(f"refs/remotes/origin/{change.branch}")
        change.pushed = remote is not None and repo.is_ancestor(head, remote)
        return change
    # Before a clean merge Git has not written MERGE_HEAD yet. It names each
    # merged commit in a GITHEAD_<commit> environment variable instead. A
    # merge that stopped on a conflict ends with `git commit`: MERGE_HEAD.
    named = [key[8:] for key in os.environ if key.startswith("GITHEAD_")]
    if options.hook == "pre-merge-commit" and named:
        change.merged = repo.commit(named[0])
    else:
        change.merged = repo.commit("MERGE_HEAD")
    return change


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description=(__doc__ or "").split("\n")[0])
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument("--hook", choices=("pre-commit", "pre-merge-commit", "post-merge"))
    mode.add_argument("--replay-commit", metavar="COMMIT")
    mode.add_argument("--validate", action="store_true")
    parser.add_argument("--branch", help="the branch name for a replay")
    parser.add_argument("--config", help="read this file instead of " + CONFIG_PATH)
    options = parser.parse_args(argv)
    try:
        top = subprocess.run(
            ["git", "rev-parse", "--show-toplevel"],
            check=True, capture_output=True, text=True, timeout=30,
        ).stdout.strip()  # fmt: skip
        repo = Repository(top)
        path = Path(options.config) if options.config else Path(top, CONFIG_PATH)
        config = json.loads(path.read_text(encoding="utf-8"))
        errors = validation_errors(config)
        if options.validate:
            for error in errors:
                print(f"{PREFIX}{path}: {error}")
            return 2 if errors else 0
        if errors:
            raise ValueError(f"{path} is not valid: " + "; ".join(errors))
        change = read_change(repo, options)
        refused, lines = evaluate(repo, config, change) if change else (False, [])
        if lines and not options.replay_commit:
            common = repo.git("rev-parse", "--git-common-dir") or ".git"
            fetched = Path(top, common, "FETCH_HEAD")  # an absolute `common` wins
            if not fetched.exists():
                lines.append("The time of the last fetch is not known.")
            elif change.now - fetched.stat().st_mtime >= DAY:
                days = int(change.now - fetched.stat().st_mtime) // DAY
                lines.append(
                    f"{config['integrationRef']} was last fetched {days_text(days)} "
                    "ago, so these numbers can be too high. Run git fetch origin."
                )
    except Exception as error:  # noqa: BLE001 - a broken read must never block
        if options.validate or options.replay_commit:
            print(f"{PREFIX}{type(error).__name__}: {error}")
            return 2
        print(f"{PREFIX}not checked: {type(error).__name__}: {error}")
        return 0
    for line in lines:
        print(PREFIX + line)
    return 1 if refused else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
