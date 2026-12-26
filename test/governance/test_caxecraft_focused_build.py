#!/usr/bin/env python3
"""Prove the parallel strict C build of the focused Caxecraft runner.

The runner compiles each generated file by itself, several at once, and then
links. These tests protect what must not depend on timing or on the number of
workers: the reported error, the flags of each file, the single time limit for
the complete build, and that no process stays behind.
"""

from __future__ import annotations

import importlib.util
import json
import os
import shutil
import subprocess
import sys
import tempfile
import time
import unittest
from pathlib import Path
from unittest import mock


ROOT = Path(__file__).resolve().parents[2]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from scripts.test import bounded_process  # noqa: E402


# Writes its own process ID and that of a child, then waits to be stopped.
TREE_PROGRAM = """
import os, subprocess, sys, time
child = subprocess.Popen([sys.executable, "-c", "import time; time.sleep(120)"])
with open(sys.argv[1] + ".new", "w") as output:
    output.write(f"{os.getpid()} {child.pid}")
os.replace(sys.argv[1] + ".new", sys.argv[1])
time.sleep(120)
"""
# Waits for a file, writes one error line, and exits with the given code.
FAIL_AFTER_PROGRAM = """
import os, sys, time
while not os.path.exists(sys.argv[1]):
    time.sleep(0.01)
time.sleep(float(sys.argv[2]))
sys.stderr.write(sys.argv[3])
sys.exit(int(sys.argv[4]))
"""


def python(program: str, *arguments: object) -> list[str]:
    return [sys.executable, "-c", program, *(str(argument) for argument in arguments)]


def is_active(pid: int) -> bool:
    """Return whether a process still runs; an ended, unreaped one does not."""

    result = subprocess.run(
        ["ps", "-o", "stat=", "-p", str(pid)], check=False, capture_output=True, text=True, timeout=10
    )
    state = result.stdout.strip()
    return bool(state) and not state.startswith("Z")


def system_compiler() -> str | None:
    """Return the C compiler for the one real build, or None when there is none.

    On macOS this is the system Clang where it exists, whatever PATH says. A
    commit can put a separate LLVM first on PATH. Its Clang makes the linker
    load LLVM's libLTO library, and on a busy Mac that link of five tiny files
    once took longer than the complete time limit of the build. This test
    checks the runner and not that library. Everywhere else, and on a Mac
    without the system Clang, the first clang or gcc on PATH is used.
    """

    system_clang = Path("/usr/bin/clang")
    if sys.platform == "darwin" and system_clang.is_file():
        return str(system_clang)
    return shutil.which("clang") or shutil.which("gcc")


class StageTests(unittest.TestCase):
    """Check the scheduler with real processes."""

    def setUp(self) -> None:
        temporary = tempfile.TemporaryDirectory(prefix="stage-tests-")
        self.addCleanup(temporary.cleanup)
        self.directory = Path(temporary.name)
        # The deadline tests need the exact limit, also on a busy computer.
        environment = mock.patch.dict(os.environ)
        environment.start()
        self.addCleanup(environment.stop)
        os.environ.pop(bounded_process.TIMEOUT_SCALE_ENV, None)

    def assert_stopped(self, *records: Path) -> None:
        for record in records:
            for pid in record.read_text().split():
                deadline = time.monotonic() + 10
                while is_active(int(pid)):
                    if time.monotonic() >= deadline:
                        self.fail(f"process {pid} is still active")
                    time.sleep(0.02)

    def test_results_keep_the_list_order_and_stages_wait(self) -> None:
        first_may_end = self.directory / "second-ended"
        compiled = self.directory / "compiled"
        results = bounded_process.run_stages(
            [
                [
                    python(FAIL_AFTER_PROGRAM, first_may_end, 0, "one", 0),
                    python("import sys; print('two'); open(sys.argv[1], 'w').close()", first_may_end),
                    python("import sys; open(sys.argv[1], 'w').close()", compiled),
                ],
                [python("import os, sys; print(os.path.exists(sys.argv[1]))", compiled)],
            ],
            timeout=60,
            workers=2,
        )
        self.assertEqual([result.returncode for result in results], [0, 0, 0, 0])
        self.assertEqual([results[0].stderr, results[1].stdout.strip(), results[3].stdout.strip()], ["one", "two", "True"])

    def test_the_earliest_file_owns_the_error(self) -> None:
        # The second command fails first on the clock. The first one, which is
        # already running, fails later and must still be the reported error.
        second_failed = self.directory / "second-failed"
        never = self.directory / "never"
        results = bounded_process.run_stages(
            [
                [
                    python(FAIL_AFTER_PROGRAM, second_failed, 0.3, "error in one", 3),
                    python("import sys; open(sys.argv[1], 'w').close(); sys.exit(4)", second_failed),
                    python("import sys; open(sys.argv[1], 'w').close()", never),
                ],
                [python("import sys; open(sys.argv[1], 'w').close()", never)],
            ],
            timeout=60,
            workers=2,
        )
        self.assertEqual([(result.returncode, result.stderr) for result in results], [(3, "error in one")])
        self.assertFalse(never.exists(), "a command started after the failure")

    def test_a_failure_stops_the_later_commands(self) -> None:
        tree = self.directory / "tree"
        started = time.monotonic()
        results = bounded_process.run_stages(
            [[python(FAIL_AFTER_PROGRAM, tree, 0, "broken", 5), python(TREE_PROGRAM, tree)]],
            timeout=100,
            workers=2,
        )
        self.assertEqual([(result.returncode, result.stderr) for result in results], [(5, "broken")])
        self.assertLess(time.monotonic() - started, 90)
        self.assert_stopped(tree)

    def test_one_limit_covers_the_complete_build(self) -> None:
        # Each command, and in the second case each stage, is far below the
        # limit. Only their sum exceeds it.
        commands = [python("import time; time.sleep(0.4)") for _ in range(12)]
        for name, stages in (("one stage", [commands]), ("many stages", [[command] for command in commands])):
            with self.subTest(name):
                with self.assertRaises(bounded_process.ProcessTreeTimeout) as caught:
                    bounded_process.run_stages(stages, phase="example build", timeout=3, workers=1)
                self.assertIn("example build timed out after 3 seconds", str(caught.exception))
                self.assertRegex(str(caught.exception), rf"\d of {len(stages[0])} commands in this stage had ended")

    def test_a_timeout_keeps_a_known_error_and_stops_all_trees(self) -> None:
        # The limit must expire after the tree is ready, on any computer. The
        # clock therefore jumps to the limit once the failure is known.
        tree = self.directory / "tree"
        original = bounded_process._RunningCommand.finish
        clock = {"jump": 0.0}

        def finish(running, command, return_code):
            clock["jump"] = 1000.0
            return original(running, command, return_code)

        real_clock = time.monotonic
        with mock.patch.object(bounded_process._RunningCommand, "finish", finish), \
             mock.patch.object(bounded_process.time, "monotonic", lambda: real_clock() + clock["jump"]):
            with self.assertRaises(bounded_process.ProcessTreeTimeout) as caught:
                bounded_process.run_stages(
                    [[python(TREE_PROGRAM, tree), python(FAIL_AFTER_PROGRAM, tree, 0, "known error", 6)]],
                    timeout=500,
                    workers=2,
                )
        self.assertEqual(caught.exception.stderr, "known error")
        self.assert_stopped(tree)

    def test_an_interruption_or_failed_start_stops_all_trees(self) -> None:
        real_sleep = time.sleep
        for name, last in (("interrupted", None), ("failed-start", [str(self.directory / "missing")])):
            with self.subTest(name):
                trees = [self.directory / f"{name}-{index}" for index in range(2)]
                commands = [python(TREE_PROGRAM, tree) for tree in trees]
                original_start = bounded_process._start_process_group

                def start(command, **arguments):
                    if command == last:
                        while not all(tree.exists() for tree in trees):
                            real_sleep(0.01)
                    return original_start(command, **arguments)

                interruptions = [KeyboardInterrupt] if last is None else []

                def sleep(seconds):
                    if interruptions and all(tree.exists() for tree in trees):
                        raise interruptions.pop()
                    real_sleep(seconds)

                with mock.patch.object(bounded_process, "_start_process_group", start), \
                     mock.patch.object(bounded_process.time, "sleep", sleep):
                    with self.assertRaises(KeyboardInterrupt if last is None else FileNotFoundError):
                        bounded_process.run_stages(
                            [[*commands, *([last] if last else [])]], timeout=100, workers=3
                        )
                self.assert_stopped(*trees)

    def test_the_worker_count_is_a_hard_limit(self) -> None:
        started: list[subprocess.Popen] = []
        most = 0
        original_start = bounded_process._start_process_group

        def start(command, **arguments):
            nonlocal most
            process = original_start(command, **arguments)
            started.append(process)
            most = max(most, sum(other.returncode is None for other in started))
            return process

        with mock.patch.object(bounded_process, "_start_process_group", start):
            bounded_process.run_stages([[python("pass") for _ in range(9)]], timeout=60, workers=3)
        self.assertEqual((len(started), most), (9, 3))
        with self.assertRaises(ValueError):
            bounded_process.run_stages([[python("pass")]], timeout=60, workers=0)
        for processors, expected in ((None, 1), (1, 1), (2, 2), (4, 4), (64, 4)):
            with mock.patch.object(bounded_process.os, "cpu_count", return_value=processors):
                self.assertEqual(bounded_process.parallel_command_count(), expected)


class FocusedBuildTests(unittest.TestCase):
    """Check which commands the runner gives to the scheduler."""

    def setUp(self) -> None:
        specification = importlib.util.spec_from_file_location(
            "focused_build_subject", ROOT / "examples/caxecraft/run_haxe_c_test.py"
        )
        self.subject = importlib.util.module_from_spec(specification)
        sys.modules[specification.name] = self.subject
        self.addCleanup(sys.modules.pop, specification.name)
        specification.loader.exec_module(self.subject)
        temporary = tempfile.TemporaryDirectory(prefix="focused-build-tests-")
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name).resolve()
        self.generated = self.root / "generated"
        # Two generated files share the name Part.c on purpose.
        self.sources = [
            self.write("generated/src/one/Part.c", "int one(void);\nint one(void) { return VALUE; }\n"),
            self.write("generated/src/two/Part.c", "int two(void);\nint two(void) { return VALUE; }\n"),
        ]
        # The generated main file uses the define too: without it, the build stops.
        self.write("generated/src/hxc/main.c", "int main(void) { return VALUE + 3; }\n")
        self.write("generated/hxc.manifest.json", json.dumps({"build": {"libraries": []}}))
        (self.generated / "include").mkdir()
        self.support = self.write("support.c", "int three(void);\nint three(void) { return VALUE; }\n")
        self.harness = self.write(
            "harness.c",
            "int one(void);\nint two(void);\nint three(void);\nint hxc_generated_main(void);\n"
            "int main(void) { return one() + two() + three() + hxc_generated_main(); }\n",
        )

    def write(self, name: str, text: str) -> Path:
        path = self.root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8")
        return path

    def build(self, compiler: str, name: str, *, sanitized: bool = False) -> Path:
        executable = self.root / name
        self.subject.compile_native(
            compiler, self.generated, self.sources, self.harness, executable,
            layout="split", sanitized=sanitized, runs_generated_main=True,
            support_sources=(self.support,), support_include_roots=(), native_defines=("VALUE=2",),
        )
        return executable

    def test_every_file_gets_the_same_flags_and_its_own_object(self) -> None:
        for sanitized in (False, True):
            with self.subTest(sanitized=sanitized), \
                 mock.patch.object(self.subject, "run_bounded_stages") as stages:
                stages.return_value = [subprocess.CompletedProcess([], 0, "", "")]
                executable = self.build("/synthetic/cc", f"app-{sanitized}", sanitized=sanitized)
                stages.assert_called_once()
                (compiles, links), = stages.call_args.args
                self.assertEqual(stages.call_args.kwargs["timeout"], 60)
                self.assertEqual(stages.call_args.kwargs["workers"], bounded_process.parallel_command_count())
                flags = ["/synthetic/cc", *self.subject.STRICT_FLAGS,
                         *(self.subject.SANITIZER_FLAGS if sanitized else ())]
                include = ["-I", str(self.generated / "include")]
                files = [*self.sources, self.support, self.harness]
                for command, source in zip(compiles[:-1], files, strict=True):
                    self.assertEqual(command[:-1], [*flags, "-DVALUE=2", *include, "-c", str(source), "-o"])
                self.assertEqual(compiles[-1][:-1], [
                    *flags, "-DVALUE=2", *include, "-Dmain=hxc_generated_main", "-Wno-missing-prototypes",
                    "-c", str(self.generated / "src/hxc/main.c"), "-o",
                ])
                objects = [command[-1] for command in compiles]
                self.assertEqual(len(set(objects)), len(objects))
                self.assertEqual(links, [[*flags, *objects, "-o", str(executable)]])

    def test_normal_and_sanitized_builds_do_not_share_objects(self) -> None:
        with mock.patch.object(self.subject, "run_bounded_stages") as stages:
            stages.return_value = [subprocess.CompletedProcess([], 0, "", "")]
            self.build("/synthetic/cc", "app")
            self.build("/synthetic/cc", "app-sanitized", sanitized=True)
        normal, sanitized = ({command[-1] for command in call.args[0][0]} for call in stages.call_args_list)
        self.assertFalse(normal & sanitized)

    @unittest.skipUnless(system_compiler(), "needs a C compiler")
    def test_a_real_build_runs_and_reports_the_first_broken_file(self) -> None:
        compiler = system_compiler()
        result = subprocess.run([str(self.build(compiler, "app"))], check=False, timeout=60)
        self.assertEqual(result.returncode, 2 + 2 + 2 + 5)
        for source in self.sources:
            source.write_text(source.read_text() + f"int broken_{source.parent.name}(void) {{ return 0; }}\n")
        with self.assertRaises(self.subject.HaxeCTestFailure) as caught:
            self.build(compiler, "broken")
        self.assertIn("strict native build failed with exit 1", str(caught.exception))
        self.assertIn("broken_one", str(caught.exception))
        self.assertNotIn("broken_two", str(caught.exception))


if __name__ == "__main__":
    unittest.main()
