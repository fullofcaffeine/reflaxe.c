"""Tests for the waiting-work check (scripts/ci/check_waiting_work.py).

"Waiting work" is hand-written work that a branch has and origin/main does
not. Each test builds a small throwaway repository with this repository's own
hook files, then runs the real `git commit` or `git merge`, so the test sees
what a contributor sees. `test_waiting_work_history.py` replays real commits.
"""

from __future__ import annotations

import json
import os
import shutil
import subprocess
import sys
import tempfile
import time
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))

from git_fixture import git_fixture_environment  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
SCRIPT = "scripts/ci/check_waiting_work.py"
CONFIG = "docs/specs/waiting-work.json"
LIMITS = {"warnLines": 1000, "warnDays": 3, "refuseLines": 4000, "refuseDays": 7}
COPIED = (
    SCRIPT,
    "scripts/hooks/pre-merge-commit",
    "scripts/hooks/post-merge",
    ".beads/hooks/pre-merge-commit",
    ".beads/hooks/post-merge",
)


class Fixture:
    """One throwaway repository; its `origin/main` is a plain local ref."""

    def __init__(self, test: unittest.TestCase) -> None:
        self.directory = Path(tempfile.mkdtemp(prefix="hxc-waiting-work-"))
        test.addCleanup(shutil.rmtree, self.directory, True)
        self.environment = git_fixture_environment()
        for key in [key for key in self.environment if key.startswith("GITHEAD_")]:
            del self.environment[key]
        self.environment.update(
            GIT_AUTHOR_NAME="Fixture",
            GIT_AUTHOR_EMAIL="fixture@example.invalid",
            GIT_COMMITTER_NAME="Fixture",
            GIT_COMMITTER_EMAIL="fixture@example.invalid",
            GIT_CONFIG_GLOBAL=os.devnull,
            GIT_CONFIG_SYSTEM=os.devnull,
            PATH=f"{self.directory / 'bin'}{os.pathsep}{self.environment['PATH']}",
        )
        self.git("init", "-q", "-b", "main")
        for relative in COPIED:
            self.write(relative, (ROOT / relative).read_text(encoding="utf-8"))
        # The real pre-commit hook also runs slow gates; this is its one call.
        self.write(
            ".beads/hooks/pre-commit",
            f'#!/bin/sh\nexec python3 "{SCRIPT}" --hook pre-commit\n',
        )
        self.write("bin/bd", "#!/bin/sh\nexit 0\n")  # the Beads part of post-merge
        for path in self.directory.glob(".beads/hooks/*"):
            path.chmod(0o755)
        for relative in ("bin/bd", "scripts/hooks/pre-merge-commit", "scripts/hooks/post-merge"):
            (self.directory / relative).chmod(0o755)
        # Untracked, so that they add no line to the work that a test measures.
        self.write(".git/info/exclude", f".beads/\nscripts/\nbin/\n{CONFIG}\n")
        self.write(".git/FETCH_HEAD", "")
        self.git("config", "core.hooksPath", ".beads/hooks")
        taxonomy = {"snapshotPolicy": {"managedSuites": [{"expectedRoots": ["gen"]}]}}
        self.write("docs/specs/fixture-taxonomy.json", json.dumps(taxonomy))
        self.configure()
        self.lines("README.md", 1)
        self.commit("start", ago=40)
        self.land()

    def git(self, *arguments: str, ago: float = 0, check: bool = True):
        stamp = f"{int(time.time() - ago * 86400)} +0000"
        return subprocess.run(
            ["git", *arguments],
            cwd=self.directory,
            env={**self.environment, "GIT_AUTHOR_DATE": stamp, "GIT_COMMITTER_DATE": stamp},
            check=check,
            capture_output=True,
            text=True,
            timeout=60,
        )

    def write(self, relative: str, text: str) -> None:
        path = self.directory / relative
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8")

    def lines(self, relative: str, count: int) -> None:  # stage distinct lines
        self.write(relative, "".join(f"{relative} {n}\n" for n in range(count)))
        self.git("add", "-A")

    def configure(self) -> None:
        config = {"schemaVersion": 1, "integrationRef": "origin/main", "limits": LIMITS}
        self.write(CONFIG, json.dumps(config))

    def commit(self, message: str, ago: float = 0) -> str:
        """Commit as preparation, without the hooks."""
        self.git("commit", "-q", "--no-verify", "-m", message, ago=ago)
        return self.head()

    def head(self) -> str:
        return self.git("rev-parse", "HEAD").stdout.strip()

    def land(self, revision: str = "HEAD") -> None:
        """Pretend that `revision` reached the remote main branch."""
        self.git("update-ref", "refs/remotes/origin/main", revision)

    def branch(self, name: str, start: str = "HEAD") -> None:
        self.git("checkout", "-q", "-B", name, start)

    def pile(self, name: str, count: int, ago: float = 1) -> str:
        """A shared branch from main that already holds `count` waiting lines."""
        self.branch(name, "origin/main")
        self.lines(f"src/{name.replace('/', '-')}.txt", count)
        return self.commit("already here", ago=ago)

    def try_commit(self):
        result = self.git("commit", "-m", "change", check=False)
        return result.returncode, result.stdout + result.stderr

    def try_merge(self, *arguments: str):
        result = self.git("merge", "--no-edit", *arguments, check=False)
        return result.returncode, result.stdout + result.stderr


class WaitingWorkTests(unittest.TestCase):
    def setUp(self) -> None:
        self.repo = Fixture(self)

    def test_small_work_is_silent_and_a_warning_starts_at_1000_lines(self) -> None:
        self.repo.pile("team/game", 900)
        self.repo.lines("src/a.txt", 50)
        code, output = self.repo.try_commit()
        self.assertEqual((code, "[waiting-work]" in output), (0, False), output)
        self.repo.lines("src/b.txt", 50)
        code, output = self.repo.try_commit()
        self.assertEqual(code, 0, output)
        self.assertIn("1,000 hand-written lines wait on team/game", output)
        self.assertIn("Warning only", output)

    def test_a_commit_is_refused_at_4000_lines_with_a_next_step_that_works(self) -> None:
        before = self.repo.pile("team/game", 3000)
        self.repo.lines("src/b.txt", 1000)
        code, output = self.repo.try_commit()
        self.assertNotEqual(code, 0, output)
        self.assertIn("REFUSED: this commit", output)
        self.assertIn("Nothing was committed", output)
        self.assertIn("into a work/ branch from origin/main", output)
        self.assertNotIn("pull request for team/game", output)
        self.assertEqual(self.repo.head(), before)

    def test_a_small_pile_is_refused_when_it_is_seven_days_old(self) -> None:
        self.repo.pile("team/game", 20, ago=8)
        self.repo.lines("src/b.txt", 5)
        code, output = self.repo.try_commit()
        self.assertNotEqual(code, 0, output)
        self.assertIn("(8 days)", output)

    def test_generated_files_alone_are_silent_above_the_limit(self) -> None:
        self.repo.pile("team/game", 5000, ago=30)
        self.repo.lines("gen/program.c", 20000)
        self.repo.lines(".beads/issues.jsonl", 500)
        code, output = self.repo.try_commit()
        self.assertEqual((code, "[waiting-work]" in output), (0, False), output)

    def test_a_real_merge_of_main_is_allowed_above_the_limit(self) -> None:
        self.repo.pile("team/game", 9000, ago=30)
        self.repo.land(self.repo.pile("elsewhere", 2000))
        self.repo.git("checkout", "-q", "team/game")
        code, output = self.repo.try_merge("origin/main")
        self.assertEqual((code, "[waiting-work]" in output), (0, False), output)
        self.assertEqual(len(self.repo.git("rev-list", "--parents", "-1", "HEAD").stdout.split()), 3)

    def test_a_real_merge_of_finished_work_is_refused_above_the_limit(self) -> None:
        before = self.repo.pile("team/game", 3500)
        self.repo.branch("work/task-1")
        self.repo.lines("src/task.txt", 600)
        self.repo.commit("task")
        self.repo.branch("team/game", before)
        code, output = self.repo.try_merge("--no-ff", "work/task-1")
        self.assertNotEqual(code, 0, output)
        self.assertIn("This merge adds 600", output)
        self.assertIn("REFUSED: this merge", output)
        self.assertIn("git merge --abort", output)
        self.assertNotIn("Nothing was", output)
        self.assertEqual(self.repo.head(), before)

    def test_a_fast_forward_cannot_be_refused_but_is_reported_loudly(self) -> None:
        before = self.repo.pile("team/game", 3500)
        self.repo.branch("work/task-1")
        self.repo.lines("src/task.txt", 600)
        self.repo.commit("task")
        self.repo.git("checkout", "-q", "team/game")
        code, output = self.repo.try_merge("--ff-only", "work/task-1")
        self.assertEqual(code, 0, output)
        self.assertIn("NOT STOPPED: this was a fast-forward", output)
        self.assertIn("git merge --no-ff", output)
        self.assertIn("only if you just made this merge", output)
        self.assertIn(f"git reset --keep {before}", output)

    def test_a_fast_forward_onto_a_merge_commit_is_reported_too(self) -> None:
        game = self.repo.pile("team/game", 3500)
        self.repo.branch("work/task-1")
        self.repo.lines("src/task.txt", 600)
        self.repo.commit("task")
        self.repo.branch("work/joined", game)
        self.repo.git("merge", "-q", "--no-verify", "--no-ff", "-m", "join", "work/task-1")
        self.repo.git("checkout", "-q", "team/game")
        code, output = self.repo.try_merge("--ff-only", "work/joined")
        self.assertEqual(code, 0, output)
        self.assertIn("NOT STOPPED: this was a fast-forward", output)

    def test_a_pull_of_pushed_work_gets_no_undo_advice(self) -> None:
        self.repo.pile("team/game", 3500)
        self.repo.lines("src/pushed.txt", 600)
        pushed = self.repo.commit("pushed by someone else")
        self.repo.git("update-ref", "refs/remotes/origin/team/game", pushed)
        self.repo.git("reset", "-q", "--hard", "HEAD~1")
        code, output = self.repo.try_merge("--ff-only", "origin/team/game")
        self.assertIn("NOT STOPPED", output)
        self.assertNotIn("git reset", output)

    def test_a_task_that_already_merged_a_newer_main_adds_only_its_own_lines(self) -> None:
        game = self.repo.pile("team/game", 100)
        self.repo.land(self.repo.pile("elsewhere", 9000))
        self.repo.branch("work/task-2", game)
        self.repo.git("merge", "-q", "--no-verify", "--no-ff", "-m", "main in", "origin/main")
        self.repo.lines("src/task.txt", 40)
        self.repo.commit("task")
        self.repo.git("checkout", "-q", "team/game")
        code, output = self.repo.try_merge("--no-ff", "work/task-2")
        self.assertEqual((code, "[waiting-work]" in output), (0, False), output)

    def test_lines_that_others_landed_on_main_do_not_count_after_a_merge_of_main(self) -> None:
        self.repo.pile("team/game", 2000)
        self.repo.land(self.repo.pile("elsewhere", 9000))
        self.repo.git("checkout", "-q", "team/game")
        code, output = self.repo.try_merge("--no-ff", "origin/main")
        self.assertEqual((code, "[waiting-work]" in output), (0, False), output)
        self.repo.lines("src/small.txt", 10)
        code, output = self.repo.try_commit()
        self.assertEqual(code, 0, output)
        self.assertIn("2,010 hand-written lines wait on team/game", output)

    def test_a_new_branch_from_main_is_allowed_beside_a_large_pile(self) -> None:
        self.repo.pile("team/game", 9000, ago=30)
        self.repo.branch("docs/readme", "origin/main")
        self.repo.lines("README.md", 30)
        code, output = self.repo.try_commit()
        self.assertEqual((code, "[waiting-work]" in output), (0, False), output)

    def test_the_age_starts_again_when_old_work_landed_as_another_commit(self) -> None:
        self.repo.pile("team/game", 9000, ago=20)
        self.repo.branch("work/slice", "origin/main")
        self.repo.git("cherry-pick", "--no-commit", "team/game")
        self.repo.land(self.repo.commit("the same lines as a new commit"))
        self.repo.git("checkout", "-q", "team/game")
        self.repo.git("merge", "-q", "--no-verify", "--no-ff", "-m", "main in", "origin/main")
        for name in ("src/first.txt", "src/second.txt"):
            self.repo.lines(name, 5)
            code, output = self.repo.try_commit()
            self.assertEqual((code, "[waiting-work]" in output), (0, False), output)

    def test_a_work_branch_is_only_warned_about_its_own_lines(self) -> None:
        self.repo.pile("team/game", 50000, ago=30)
        self.repo.branch("work/task-9")
        self.repo.lines("src/task.txt", 4500)
        code, output = self.repo.try_commit()
        self.assertEqual(code, 0, output)
        self.assertIn("4,500 hand-written lines wait on work/task-9", output)
        self.assertIn("Measured from team/game", output)
        self.assertNotIn("50,000", output)

    def test_a_review_fix_on_an_old_slice_passes(self) -> None:
        self.repo.pile("work/slice-1", 800, ago=20)
        self.repo.lines("src/fix.txt", 3)
        code, output = self.repo.try_commit()
        self.assertEqual(code, 0, output)
        self.assertIn("a work/ branch is never refused", output)

    def test_a_broken_read_never_blocks(self) -> None:
        self.repo.pile("team/game", 9000, ago=30)
        self.repo.lines("src/b.txt", 5)
        slow_git = (
            "import subprocess, sys, runpy\n"
            "real = subprocess.run\n"
            "def run(command, **options):\n"
            "    if 'diff' in command:\n"
            "        raise subprocess.TimeoutExpired(command, 30)\n"
            "    return real(command, **options)\n"
            "subprocess.run = run\n"
            f"sys.argv = ['{SCRIPT}', '--hook', 'pre-commit']\n"
            f"runpy.run_path('{SCRIPT}', run_name='__main__')\n"
        )
        result = subprocess.run(
            [sys.executable, "-c", slow_git], cwd=self.repo.directory,
            env=self.repo.environment, capture_output=True, text=True, timeout=60,
        )  # fmt: skip
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        self.assertIn("not checked: TimeoutExpired", result.stdout)
        self.repo.write(CONFIG, "{")
        code, output = self.repo.try_commit()
        self.assertEqual(code, 0, output)
        self.assertIn("not checked", output)
        self.repo.configure()
        self.repo.git("update-ref", "-d", "refs/remotes/origin/main")
        self.repo.lines("src/c.txt", 5)
        code, output = self.repo.try_commit()
        self.assertEqual(code, 0, output)
        self.assertIn("origin/main is not known here", output)

    def test_an_old_fetch_is_reported_with_its_age(self) -> None:
        self.repo.pile("team/game", 1500)
        os.utime(self.repo.directory / ".git/FETCH_HEAD", (0, time.time() - 5.5 * 86400))
        self.repo.lines("src/b.txt", 5)
        self.assertIn("origin/main was last fetched 5 days ago", self.repo.try_commit()[1])


class TrackedFileTests(unittest.TestCase):
    def validate(self, *arguments: str):
        return subprocess.run(
            [sys.executable, str(ROOT / SCRIPT), "--validate", *arguments],
            cwd=ROOT, env=git_fixture_environment(), capture_output=True, text=True,
            timeout=60,
        )  # fmt: skip

    def test_the_tracked_file_is_valid_and_holds_the_accepted_limits(self) -> None:
        result = self.validate()
        self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
        tracked = json.loads((ROOT / CONFIG).read_text(encoding="utf-8"))
        self.assertEqual(tracked["limits"], LIMITS)

    def test_a_file_with_an_exception_list_is_invalid(self) -> None:
        with tempfile.TemporaryDirectory(prefix="hxc-waiting-work-") as directory:
            path = Path(directory) / "waiting-work.json"
            data = json.loads((ROOT / CONFIG).read_text(encoding="utf-8"))
            data["entries"] = [{"id": "x", "reason": "y"}]
            path.write_text(json.dumps(data), encoding="utf-8")
            result = self.validate("--config", str(path))
        self.assertEqual(result.returncode, 2, result.stdout)
        self.assertIn("unknown fields", result.stdout)

    def test_the_hook_files_call_the_check_outside_the_beads_section(self) -> None:
        def read(relative: str) -> str:
            return (ROOT / relative).read_text(encoding="utf-8")

        pre_commit = read("scripts/hooks/pre-commit")
        self.assertLess(pre_commit.index(SCRIPT.rsplit("/", 1)[1]), pre_commit.index("export-passive.sh"))
        self.assertNotIn("BEADS INTEGRATION", read(".beads/hooks/pre-merge-commit"))
        post_merge = read(".beads/hooks/post-merge")
        self.assertLess(post_merge.index("scripts/hooks/post-merge"), post_merge.index("BEGIN BEADS"))


if __name__ == "__main__":
    unittest.main()
