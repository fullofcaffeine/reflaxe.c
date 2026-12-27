#!/usr/bin/env python3
"""Prove that the task list copy stays out of ordinary commits.

`.beads/issues.jsonl` is a copy of the task database for reading in Git. The
commit hook used to write it into every commit. Two open pull requests then
changed the same lines of that file, and merging one made the other conflict,
although no source file conflicted.

The copy now travels in its own commit, made with `npm run beads:export`.
These tests run the real commit hook in throwaway repositories. A stand-in
`bd` prints a "database" file, and the slow guards of the hook are replaced by
stand-ins that only record that they ran.
"""

from __future__ import annotations

import json
import os
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path

from git_fixture import git_fixture_environment


ROOT = Path(__file__).resolve().parents[2]
EXPORT = ".beads/issues.jsonl"
COPIED = (
    ".beads/hooks/pre-commit",
    "scripts/hooks/pre-commit",
    "scripts/beads/export-passive.sh",
    "scripts/beads/check-version.sh",
)
STAND_INS = (
    "scripts/lint/local_path_guard_staged.sh",
    "scripts/lint/whitespace_guard.sh",
)
FAKE_BD = """#!/bin/sh
echo "$*" >> "$HXC_FIXTURE_ROOT/bd-calls"
case "$*" in
  --version) echo "bd version 1.1.2 (fixture)" ;;
  *"--readonly info --json") ;;
  *"--readonly export") cat "$HXC_FIXTURE_ROOT/database.jsonl" ;;
  "hooks run "*) ;;
  *) exit 91 ;;
esac
"""


def record(name: str) -> str:
    return json.dumps({"_type": "issue", "id": name}) + "\n"


class Fixture:
    """One throwaway repository whose commits run the real commit hook."""

    def __init__(self, test: unittest.TestCase) -> None:
        self.root = Path(tempfile.mkdtemp(prefix="hxc-beads-export-commit-"))
        test.addCleanup(shutil.rmtree, self.root, True)
        self.repository = self.root / "repository"
        self.database = self.root / "database.jsonl"
        self.environment = git_fixture_environment()
        self.environment.update(
            GIT_AUTHOR_NAME="Fixture",
            GIT_AUTHOR_EMAIL="fixture@example.invalid",
            GIT_COMMITTER_NAME="Fixture",
            GIT_COMMITTER_EMAIL="fixture@example.invalid",
            GIT_CONFIG_GLOBAL=os.devnull,
            GIT_CONFIG_SYSTEM=os.devnull,
            HXC_FIXTURE_ROOT=str(self.root),
            PATH=f"{self.root / 'tools'}{os.pathsep}{self.environment['PATH']}",
        )
        self.environment.pop("HXC_TEST_TIMEOUT_SCALE", None)
        self.repository.mkdir()
        self.git("init", "-q", "-b", "main")
        for relative in COPIED:
            self.write(relative, (ROOT / relative).read_text(encoding="utf-8"), executable=True)
        for relative in STAND_INS:
            self.write(relative, "#!/bin/sh\nexit 0\n", executable=True)
        # The secrets scan must still see every commit, also one of the copy.
        self.write(
            "scripts/security/run-gitleaks.sh",
            '#!/bin/sh\necho "$*: $(git diff --cached --name-only | tr "\\n" " ")" '
            '>> "$HXC_FIXTURE_ROOT/scan-calls"\n',
            executable=True,
        )
        self.write("scripts/ci/select_pre_commit_route.py", "print('focused')\n")
        for name in ("check_waiting_work", "check_license_policy"):
            self.write(f"scripts/ci/{name}.py", "")
        self.write("LICENSE", "fixture\n")
        tool = self.root / "tools/bd"
        tool.parent.mkdir()
        tool.write_text(FAKE_BD, encoding="utf-8")
        tool.chmod(0o755)
        # The hook files are not part of what a test commits.
        self.write(".git/info/exclude", ".beads/hooks/\nscripts/\nLICENSE\n")
        self.git("config", "core.hooksPath", ".beads/hooks")
        self.database.write_text(record("base"), encoding="utf-8")
        self.write(EXPORT, record("base"))
        self.write("notes/start.txt", "start\n")
        self.git("add", "-A")
        self.git("commit", "-q", "--no-verify", "-m", "start")

    def git(self, *arguments: str, check: bool = True) -> subprocess.CompletedProcess[str]:
        return subprocess.run(
            ["git", *arguments],
            cwd=self.repository,
            env=self.environment,
            check=check,
            capture_output=True,
            text=True,
            timeout=60,
        )

    def write(self, relative: str, text: str, *, executable: bool = False) -> None:
        path = self.repository / relative
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8")
        if executable:
            path.chmod(0o755)

    def add_task(self, name: str) -> None:
        """Change the task database, as `bd create` or `bd close` does."""
        with self.database.open("a", encoding="utf-8") as output:
            output.write(record(name))

    def source_change(self, name: str) -> None:
        self.write(f"notes/{name}.txt", f"{name}\n")
        self.git("add", f"notes/{name}.txt")

    def commit(self, message: str = "change") -> tuple[int, str]:
        result = self.git("commit", "-m", message, check=False)
        return result.returncode, result.stdout + result.stderr

    def export(self) -> subprocess.CompletedProcess[str]:
        """What `npm run beads:export` runs."""
        return subprocess.run(
            ["bash", "scripts/beads/export-passive.sh"],
            cwd=self.repository,
            env=self.environment,
            check=False,
            capture_output=True,
            text=True,
            timeout=60,
        )

    def committed_files(self, revision: str = "HEAD") -> list[str]:
        names = self.git("show", "--name-only", "--format=", revision).stdout
        return sorted(name for name in names.splitlines() if name)

    def read(self, relative: str) -> str:
        return (self.repository / relative).read_text(encoding="utf-8")

    def calls(self, name: str) -> list[str]:
        path = self.root / name
        return path.read_text(encoding="utf-8").splitlines() if path.exists() else []


class ExportCommitTests(unittest.TestCase):
    def setUp(self) -> None:
        self.repo = Fixture(self)

    def test_a_normal_commit_leaves_an_older_copy_and_the_index_alone(self) -> None:
        # The database is newer than the tracked copy, as in every worktree.
        self.repo.add_task("task-1")
        self.repo.source_change("one")
        code, output = self.repo.commit()
        self.assertEqual(code, 0, output)
        self.assertEqual(self.repo.committed_files(), ["notes/one.txt"])
        self.assertEqual(self.repo.read(EXPORT), record("base"))
        self.assertEqual(self.repo.git("status", "--porcelain").stdout, "")
        self.assertFalse([call for call in self.repo.calls("bd-calls") if "export" in call])

    def test_a_commit_that_mixes_the_copy_with_other_files_is_refused(self) -> None:
        self.repo.add_task("task-1")
        exported = self.repo.export()
        self.assertEqual(exported.returncode, 0, exported.stderr)
        self.assertIn("commit it alone", exported.stdout)
        self.repo.source_change("one")
        before = self.repo.git("rev-parse", "HEAD").stdout
        code, output = self.repo.commit()
        self.assertNotEqual(code, 0, output)
        self.assertIn(f"git restore --staged {EXPORT}", output)
        self.assertIn("npm run beads:export", output)
        self.assertEqual(self.repo.git("rev-parse", "HEAD").stdout, before)

    def test_a_renamed_copy_beside_another_file_is_refused(self) -> None:
        # Git would list only the new name of a renamed file; the guard asks
        # for both names, so the copy cannot leave a commit unseen.
        self.repo.git("mv", EXPORT, ".beads/renamed.jsonl")
        self.repo.source_change("one")
        code, output = self.repo.commit()
        self.assertNotEqual(code, 0, output)
        self.assertIn("REFUSED", output)

    def test_the_copy_alone_is_committed_and_scanned_for_secrets(self) -> None:
        self.repo.add_task("task-1")
        self.assertEqual(self.repo.export().returncode, 0)
        code, output = self.repo.commit("chore(beads): refresh the task list copy")
        self.assertEqual(code, 0, output)
        self.assertEqual(self.repo.committed_files(), [EXPORT])
        self.assertEqual(self.repo.read(EXPORT), record("base") + record("task-1"))
        self.assertEqual(self.repo.calls("scan-calls"), [f"--staged: {EXPORT} "])

    def test_a_merge_of_an_old_branch_that_carries_the_copy_still_works(self) -> None:
        # Branches made before this rule hold the copy beside their sources.
        self.repo.git("checkout", "-q", "-b", "old")
        self.repo.write(EXPORT, record("base") + record("old-task"))
        self.repo.source_change("old")
        self.repo.git("add", EXPORT)
        self.repo.git("commit", "-q", "--no-verify", "-m", "old style commit")
        self.repo.git("checkout", "-q", "main")
        self.repo.write(EXPORT, record("base") + record("main-task"))
        self.repo.git("add", EXPORT)
        self.repo.git("commit", "-q", "--no-verify", "-m", "copy on main")
        merge = self.repo.git("merge", "--no-ff", "old", check=False)
        self.assertNotEqual(merge.returncode, 0, "the fixture needs a conflict in the copy")
        self.repo.write(EXPORT, record("base") + record("main-task") + record("old-task"))
        self.repo.git("add", EXPORT)
        code, output = self.repo.commit("merge the old branch")
        self.assertEqual(code, 0, output)
        self.assertEqual(self.repo.committed_files("HEAD^2"), [EXPORT, "notes/old.txt"])

    def test_replays_of_old_commits_that_carry_the_copy_pass(self) -> None:
        # Each replay stops at a real conflict in the copy. The commit that
        # ends it runs the hook while Git's state file or folder exists.
        resolved = record("base") + record("main-task") + record("old-task")
        for name, start, state in (
            ("cherry-pick", ["cherry-pick", "old"], "CHERRY_PICK_HEAD"),
            ("revert", ["revert", "--no-edit", "old-on-main"], "REVERT_HEAD"),
            ("rebase", ["rebase", "main"], "rebase-merge"),
            ("rebase-apply", ["rebase", "--apply", "main"], "rebase-apply"),
        ):
            with self.subTest(name):
                repo = Fixture(self)
                repo.git("checkout", "-q", "-b", "old")
                repo.write(EXPORT, record("base") + record("old-task"))
                repo.source_change("old")
                repo.git("add", EXPORT)
                repo.git("commit", "-q", "--no-verify", "-m", "old style commit")
                repo.git("checkout", "-q", "main")
                if name == "revert":
                    repo.git("merge", "-q", "--ff-only", "old")
                    repo.git("tag", "old-on-main")
                    repo.write(EXPORT, record("base") + record("old-task") + record("main-task"))
                else:
                    repo.write(EXPORT, record("base") + record("main-task"))
                repo.git("add", EXPORT)
                repo.git("commit", "-q", "--no-verify", "-m", "copy on main")
                if name.startswith("rebase"):
                    repo.git("checkout", "-q", "old")
                stopped = repo.git(*start, check=False)
                self.assertNotEqual(stopped.returncode, 0, "the fixture needs a conflict")
                state_path = repo.git("rev-parse", "--git-path", state).stdout.strip()
                self.assertTrue((repo.repository / state_path).exists(), state)
                repo.write(EXPORT, record("base") + record("main-task") if name == "revert" else resolved)
                repo.git("add", EXPORT)
                staged = repo.git("diff", "--cached", "--name-only").stdout.split()
                self.assertEqual(sorted(staged), [EXPORT, "notes/old.txt"])
                code, output = repo.commit(f"finish the {name}")
                self.assertEqual(code, 0, output)
                self.assertIn("[pre-commit] OK", output)

    def test_two_branches_with_a_source_and_a_task_change_merge_without_conflict(self) -> None:
        # One database serves all branches, so the second branch sees both tasks.
        for name in ("a", "b"):
            self.repo.git("checkout", "-q", "-b", f"work/{name}", "main")
            self.repo.add_task(f"task-{name}")
            self.repo.source_change(name)
            code, output = self.repo.commit(f"change {name}")
            self.assertEqual(code, 0, output)
        self.repo.git("checkout", "-q", "main")
        for name in ("a", "b"):
            merge = self.repo.git("merge", "--no-ff", "--no-edit", f"work/{name}", check=False)
            self.assertEqual(merge.returncode, 0, merge.stdout + merge.stderr)
        self.assertEqual(self.repo.read(EXPORT), record("base"))
        # The copy then reaches main in its own commit and holds both tasks.
        self.assertEqual(self.repo.export().returncode, 0)
        code, output = self.repo.commit("chore(beads): refresh the task list copy")
        self.assertEqual(code, 0, output)
        self.assertEqual(self.repo.committed_files(), [EXPORT])
        self.assertEqual(self.repo.read(EXPORT), record("base") + record("task-a") + record("task-b"))


class ExportCommandTests(unittest.TestCase):
    def test_one_documented_command_owns_the_export(self) -> None:
        scripts = json.loads((ROOT / "package.json").read_text(encoding="utf-8"))["scripts"]
        self.assertEqual(scripts["beads:export"], "bash scripts/beads/export-passive.sh")
        hook = (ROOT / "scripts/hooks/pre-commit").read_text(encoding="utf-8")
        self.assertNotIn("export-passive.sh", hook)
        for name in ("AGENTS.md", "CONTRIBUTING.md", "docs/beads-toolchain.md"):
            self.assertIn("npm run beads:export", (ROOT / name).read_text(encoding="utf-8"), name)


if __name__ == "__main__":
    unittest.main()
