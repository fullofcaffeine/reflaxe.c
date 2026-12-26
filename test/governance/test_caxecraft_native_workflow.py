"""Check which native game each hosted job runs and when its evidence is uploaded."""
from __future__ import annotations

import json
import os
from pathlib import Path
import re
import runpy
import shlex
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
WORKFLOW = ROOT / ".github/workflows/governance.yml"


def steps() -> list[tuple[str, str]]:
    text = WORKFLOW.read_text(encoding="utf-8")
    return re.findall(r"^      - name: ([^\n]+)\n(.*?)(?=^      - name:|\Z)", text, re.M | re.S)


class NativeWorkflowContract(unittest.TestCase):
    def test_headless_pilot_and_upload_cannot_skip_one_compiler(self) -> None:
        workflow = WORKFLOW.read_text(encoding="utf-8")
        check = runpy.run_path(str(ROOT / "scripts/ci/check_ci_policy.py"))["check_headless_pilot_upload"]
        problems: list[str] = []
        check(workflow, problems)
        self.assertEqual(problems, [])
        for contract in ("--sanitizers ", "name: caxecraft-sanitized-pilot-${{ matrix.name }}"):
            with self.subTest(contract=contract):
                name, = [name for name, body in steps() if contract in body]
                label = f"      - name: {name}\n"
                clang_only = workflow.replace(label, label + "        if: matrix.name == 'linux-clang'\n", 1)
                problems = []
                check(clang_only, problems)
                self.assertTrue(any("both headless compilers" in problem for problem in problems))

    def test_headless_pilots_run_beside_the_renderer_comparison(self) -> None:
        """The comparison fills most of one job, so the pilots need their own part."""
        workflow = WORKFLOW.read_text(encoding="utf-8")
        check = runpy.run_path(str(ROOT / "scripts/ci/check_ci_policy.py"))["check_headless_pilot_upload"]
        gcc_pilots = "- name: linux-gcc\n            cc: gcc\n            cxx: g++\n            part: pilots\n"
        self.assertIn(gcc_pilots, workflow)
        problems: list[str] = []
        check(workflow.replace(gcc_pilots, "", 1), problems)
        self.assertTrue(any("linux-gcc pilots part" in problem for problem in problems))

        # A failing comparison must not cancel the same compiler's pilots part.
        first_entry = ("      matrix:\n        include:\n          - name: linux-gcc\n"
                       "            cc: gcc\n            cxx: g++\n            part: renderer-comparison\n")
        independent = "    strategy:\n      fail-fast: false\n" + first_entry
        self.assertIn(independent, workflow)
        problems = []
        check(workflow.replace(independent, "    strategy:\n      fail-fast: true\n" + first_entry, 1), problems)
        self.assertTrue(any("fail-fast: false" in problem for problem in problems), problems)

        for contract, part, expected in (
            ("python3 examples/caxecraft/benchmark_renderer.py ", "pilots", "renderer comparison"),
            ("--pilot adventure-journey ", "renderer-comparison", "reloadable journey"),
            ("--sanitizers ", "renderer-comparison", "sanitizer pilot"),
            ("name: caxecraft-sanitized-pilot-${{ matrix.name }}", "renderer-comparison", "sanitizer pilot"),
            ("name: caxecraft-renderer-observation-${{ matrix.name }}", "renderer-comparison",
             "caxecraft-renderer-observation evidence"),
            ("name: caxecraft-renderer-observer-projects-${{ matrix.name }}", "renderer-comparison",
             "caxecraft-renderer-observer-projects evidence"),
        ):
            with self.subTest(contract=contract):
                (name, body), = [(name, body) for name, body in steps() if contract in body]
                moved = body.replace(re.search(r"matrix\.part == '[a-z-]+'", body)[0],
                                     f"matrix.part == '{part}'", 1)
                problems = []
                check(workflow.replace(f"      - name: {name}\n{body}", f"      - name: {name}\n{moved}", 1),
                      problems)
                self.assertTrue(any(expected in problem for problem in problems), problems)

    @unittest.skipIf(os.name == "nt", "executes the POSIX-only native workflow branches")
    def test_macos_reuses_generation_but_linux_keeps_pilot_inputs(self) -> None:
        selected = [(name, body) for name, body in steps() if name in (
            "Compile cold Caxecraft and link at O0",
            "Link Caxecraft at O2 and run the Linux desktop pilot",
        )]
        self.assertEqual(len(selected), 2)
        for platform in ("macos", "linux"):
            with self.subTest(platform=platform), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                log = root / "commands.jsonl"
                # Run the actual workflow shell with command observers. No compiler
                # or display server runs; independent assertions inspect its argv.
                python = root / "python3"
                python.write_text(
                    f'#!{sys.executable}\nimport json, os, pathlib, sys\n'
                    'with open(os.environ["COMMAND_LOG"], "a") as stream:\n'
                    '    stream.write(json.dumps(sys.argv[1:]) + "\\n")\n'
                    'count = len(open(os.environ["COMMAND_LOG"]).readlines())\n'
                    'output = pathlib.Path(sys.argv[sys.argv.index("--output-root") + 1])\n'
                    'pointer = output / os.environ["POINTER"]\n'
                    'pointer.parent.mkdir(parents=True, exist_ok=True)\n'
                    'if "--compile-only" in sys.argv or count == int(os.environ["RECOMPILE_AT"]):\n'
                    '    pointer.write_text(str(count))\n'
                )
                python.chmod(0o755)
                xvfb = root / "xvfb-run"
                xvfb.write_text('#!/bin/sh\nshift\nshift\nexec "$@"\n')
                xvfb.chmod(0o755)
                env = {**os.environ, "PATH": str(root) + os.pathsep + os.environ["PATH"],
                       "RUNNER_TEMP": str(root), "COMMAND_LOG": str(log), "RECOMPILE_AT": "0",
                       "POINTER": f"variants/{platform}-split-interactive/hxc-play-current-generation.json"}
                scripts = []
                for _, body in selected:
                    script = body.split("        run: |\n", 1)[1]
                    script = "\n".join(line[10:] for line in script.splitlines() if line.startswith("          "))
                    for key, value in (("platform", platform), ("cc", "clang"), ("cxx", "clang++")):
                        script = script.replace("${{ matrix." + key + " }}", value)
                    scripts.append(["bash", "-euo", "pipefail", "-c", script])
                    subprocess.run(scripts[-1], env=env, check=True, timeout=15)
                commands = [json.loads(line) for line in log.read_text().splitlines()]
                self.assertEqual(len(commands), 3)
                self.assertIn("--compile-only", commands[0])
                # One compile needs no compile server; a fresh process skips its evidence.
                self.assertEqual(commands[0][commands[0].index("--haxe-server") + 1], "off")
                self.assertIn("--build-only", commands[1])
                self.assertEqual(commands[1][commands[1].index("--optimization") + 1], "0")
                self.assertEqual(commands[2][commands[2].index("--optimization") + 1], "2")
                roots = [command[command.index("--output-root") + 1] for command in commands]
                self.assertEqual(roots[0], roots[1])
                if platform == "macos":
                    self.assertIn("--build-only", commands[2])
                    self.assertNotIn("--pilot", commands[2])
                    self.assertEqual(roots[0], roots[2])
                else:
                    self.assertEqual(commands[2][commands[2].index("--pilot") + 1], "resize-layout")
                    self.assertNotIn("--build-only", commands[2])
                    self.assertNotEqual(roots[0], roots[2])
                self.assertFalse(any("--haxe-timeout-seconds" in command for command in commands))
                # A link step that quietly compiled again must fail its own step.
                for step, command in ((0, 2), (1, 3)) if platform == "macos" else ((0, 2),):
                    log.unlink()
                    codes = [
                        subprocess.run(script, env={**env, "RECOMPILE_AT": str(command)},
                                       capture_output=True, timeout=15).returncode
                        for script in scripts[:step + 1]
                    ]
                    self.assertEqual([code != 0 for code in codes], [False] * step + [True])

    def test_windows_retains_compiler_log_outside_output_even_on_failure(self) -> None:
        all_steps = steps()
        bodies = dict(all_steps)
        compile_name = "Compile Windows Caxecraft with explicit unsupported package capability"
        upload_name = "Preserve Windows Caxecraft compiler evidence"
        compile_step = bodies[compile_name]
        self.assertIn("if: matrix.platform == 'windows'", compile_step)
        self.assertIn("shell: bash", compile_step)
        script = compile_step.split("        run: |\n", 1)[1]
        command = shlex.split(script.replace("\\\n", ""))
        self.assertEqual(command, [
            "python3", "examples/caxecraft/play.py", "--compile-only",
            "--output-root", "$RUNNER_TEMP/caxecraft-playable-c",
            "--compiler-log", "$RUNNER_TEMP/caxecraft-windows-compiler.jsonl",
        ])
        output = Path(command[command.index("--output-root") + 1])
        log = Path(command[command.index("--compiler-log") + 1])
        self.assertNotEqual(log, output)
        self.assertNotIn(output, log.parents)
        upload = bodies[upload_name]
        self.assertIn("if: always() && matrix.platform == 'windows'", upload)
        self.assertIn("uses: actions/upload-artifact@ea165f8d65b6e75b540449e92b4886f43607fa02", upload)
        self.assertIn("name: caxecraft-compiler-${{ matrix.name }}", upload)
        self.assertIn("path: ${{ runner.temp }}/caxecraft-windows-compiler.jsonl\n", upload)
        self.assertIn("if-no-files-found: warn", upload)
        self.assertIn("retention-days: 14", upload)
        names = [name for name, _ in all_steps]
        self.assertEqual(names.index(upload_name), names.index(compile_name) + 1)

    def test_native_evidence_is_captured_before_each_overwrite(self) -> None:
        all_steps = steps()
        names = [name for name, _ in all_steps]
        order = [names.index(name) for name in (
            "Compile cold Caxecraft and link at O0",
            "Preserve macOS Caxecraft O0 native evidence",
            "Link Caxecraft at O2 and run the Linux desktop pilot",
            "Preserve macOS Caxecraft O2 native evidence",
        )]
        self.assertEqual(order, sorted(order))
        for optimization in (0, 2):
            body = dict(all_steps)[f"Preserve macOS Caxecraft O{optimization} native evidence"]
            self.assertIn("if: matrix.platform == 'macos'", body)
            self.assertIn(f"name: caxecraft-native-o{optimization}-${{{{ matrix.name }}}}", body)
            self.assertIn("if-no-files-found: error", body)
            for evidence in ("bin", "generations", "hxc-play-current-generation.json", "native-cache/**/metadata.json"):
                self.assertIn("/variants/macos-split-interactive/" + evidence + "\n", body)
            self.assertNotIn("hxc-play-build-state.json", body)


if __name__ == "__main__":
    unittest.main()
