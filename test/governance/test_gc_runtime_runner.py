"""Protect the GC runner's isolated cold-render scheduling contract."""

from __future__ import annotations

import concurrent.futures
import importlib.util
import sys
import threading
import unittest
from pathlib import Path
from unittest.mock import patch


ROOT = Path(__file__).resolve().parents[2]
RUNNER = ROOT / "test/runtime/gc/run.py"


def load_runner():
    """Load the script as a module without invoking its command-line entry point."""
    specification = importlib.util.spec_from_file_location(
        "gc_runtime_runner_for_test", RUNNER
    )
    if specification is None or specification.loader is None:
        raise AssertionError("could not load the GC runtime runner")
    module = importlib.util.module_from_spec(specification)
    sys.modules[specification.name] = module
    specification.loader.exec_module(module)
    return module


class GcRuntimeRunnerTests(unittest.TestCase):
    """Keep independent determinism samples concurrent and deterministically ordered."""

    def test_cold_renders_overlap_and_keep_mode_order(self) -> None:
        runner = load_runner()
        both_started = threading.Barrier(2)

        def fake_render(root: Path, mode: str):
            both_started.wait(timeout=1)
            return root / mode

        with patch.object(runner, "render_all", side_effect=fake_render):
            with concurrent.futures.ThreadPoolExecutor(max_workers=2) as executor:
                first, second = (render.result() for render in runner.render_both_modes(executor, Path("root")))

        self.assertEqual(first, Path("root/auto"))
        self.assertEqual(second, Path("root/all"))

    def test_different_root_reports_name_the_setting_that_differs(self) -> None:
        runner = load_runner()
        first = runner.Render(Path("auto"), "same\n", [])
        runner.check_same_root_report(first, runner.Render(Path("all"), "same\n", []))
        for second in (
            runner.Render(Path("all"), "other\n", []),
            runner.Render(Path("all"), "same\n", [{"layout": "unity"}]),
        ):
            with self.assertRaisesRegex(runner.GcTestFailure, r"hxc_gc_root_frames is not set \(auto\) in the first and all in the second"):
                runner.check_same_root_report(first, second)

    def test_the_first_failure_in_the_fixed_order_is_reported(self) -> None:
        runner = load_runner()
        later_failed = threading.Event()

        def earlier() -> None:
            later_failed.wait(timeout=10)
            raise runner.GcTestFailure("earlier lane")

        def later() -> None:
            later_failed.set()
            raise runner.GcTestFailure("later lane")

        with self.assertRaisesRegex(runner.GcTestFailure, "earlier lane"), runner.Work() as work:
            work.add(earlier, later)
            work.finish()


if __name__ == "__main__":
    unittest.main()
