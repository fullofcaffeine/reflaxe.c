"""Replay real commits of this repository through the waiting-work check.

From 2026-08-15 work was committed locally and did not reach the remote main
branch. These tests ask what the check would have said then.
They need the old commits, so each test skips alone when a clone lacks one of
its commits. They are slower than `test_waiting_work.py` and run with the
whole `test/governance` folder, not with `npm run test:waiting-work`.
"""

from __future__ import annotations

import json
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from git_fixture import git_fixture_environment  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
MAIN = "bf307540e7d63298cb24981e6daa731a4b7feae9"  # origin/main from 2026-08-15
STACK = "e3622b430166571f6c659387e3bc044c577b8c33"  # that work, merged 2026-12-25
PULL_REQUEST = "codex/integrate-compiler-caxecraft-20261003"


class HistoryReplayTests(unittest.TestCase):
    def run_command(self, *command: str):
        return subprocess.run(
            command, cwd=ROOT, env=git_fixture_environment(), capture_output=True,
            text=True, timeout=120,
        )  # fmt: skip

    def need(self, *commits: str) -> None:
        for commit in commits:
            if self.run_command("git", "cat-file", "-e", commit + "^{commit}").returncode:
                self.skipTest(f"this clone does not have commit {commit}")

    def replay(self, commit: str, branch: str):
        self.need(MAIN, commit)
        with tempfile.TemporaryDirectory(prefix="hxc-waiting-work-") as directory:
            config = json.loads((ROOT / "docs/specs/waiting-work.json").read_text("utf-8"))
            config.update(integrationRef=MAIN)
            path = Path(directory) / "waiting-work.json"
            path.write_text(json.dumps(config), encoding="utf-8")
            return self.run_command(
                sys.executable, str(ROOT / "scripts/ci/check_waiting_work.py"),
                "--replay-commit", commit, "--branch", branch, "--config", str(path),
            )  # fmt: skip

    def last_before(self, date: str, kind: str) -> str:
        self.need(MAIN, STACK)
        return self.run_command(
            "git", "rev-list", "--first-parent", kind, "-1", "--before=" + date,
            STACK, "^" + MAIN,
        ).stdout.strip()  # fmt: skip

    def test_the_first_unpushed_commit_passes(self) -> None:
        result = self.replay("cca9498b", "main")
        self.assertEqual(result.returncode, 0, result.stdout)

    def test_the_state_of_2026_08_31_is_refused(self) -> None:
        result = self.replay(self.last_before("2026-08-31T23:59:59Z", "--no-merges"), "main")
        self.assertEqual(result.returncode, 1, result.stdout)
        self.assertIn("since 2026-08-1", result.stdout)

    def test_a_clean_merge_above_the_limit_is_refused(self) -> None:
        commit = self.last_before("2026-12-23T23:59:59Z", "--merges")
        result = self.replay(commit, PULL_REQUEST)
        self.assertEqual(result.returncode, 1, result.stdout)
        self.assertIn("REFUSED: this merge", result.stdout)

    def test_the_readme_fix_on_its_work_branch_passes(self) -> None:
        result = self.replay("5316e499", "work/haxe_c-readme-logo")
        self.assertEqual(result.returncode, 0, result.stdout)

    def test_a_commit_of_generated_files_only_is_silent(self) -> None:
        result = self.replay("498a9b5b", PULL_REQUEST)
        self.assertEqual((result.returncode, result.stdout), (0, ""))


if __name__ == "__main__":
    unittest.main()
