"""Tests for the host-load rule and the pre-measurement settle wait.

The first hosted compile-time baseline produced no usable macOS numbers:
every macOS job started measuring one to two minutes after the runner booted,
at a one-minute load of 39 to 122 on 3 to 5 CPUs, so the profiler classed
every sample "contended" (haxe_c-wlap.25). The baseline workflow now waits,
for a bounded time, until the load meets the same rule the profilers use, and
records the wait. These tests pin that rule, the wait, and the workflow wiring
with a fake clock and fixed load samples, so they never sleep and do not
depend on the machine that runs them.
"""

from __future__ import annotations

import io
import sys
import unittest
from collections.abc import Iterator
from contextlib import redirect_stdout
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "examples/caxecraft"))

import host_load  # noqa: E402

WORKFLOW = ROOT / ".github/workflows/compile-baseline.yml"


class FakeClock:
    """A monotonic clock that advances only when the wait sleeps."""

    def __init__(self) -> None:
        self.now = 100.0
        self.sleeps: list[float] = []

    def time(self) -> float:
        return self.now

    def sleep(self, seconds: float) -> None:
        # A broken deadline would otherwise make the test hang forever,
        # because the fixed load samples repeat.
        if len(self.sleeps) >= 1000:
            raise AssertionError("the settle wait did not stop at its bound")
        self.sleeps.append(seconds)
        self.now += seconds


def loads(*values: float | None) -> Iterator[float | None]:
    """Yield the given load samples, then repeat the last one forever."""

    yield from values
    while True:
        yield values[-1]


class HostLoadRuleTest(unittest.TestCase):
    def test_rule_is_half_of_the_logical_cpus(self) -> None:
        self.assertEqual(host_load.REPRESENTATIVE_LOAD_RATIO, 0.5)
        self.assertEqual(host_load.host_condition((5.5, 6.0), 12), "representative")
        self.assertEqual(host_load.host_condition((5.5, 6.1), 12), "contended")
        self.assertEqual(host_load.host_condition((None, None), 12), "load-unavailable")

    def test_profilers_share_the_one_rule(self) -> None:
        """The profiler re-exports the rule instead of keeping a copy."""

        import profile_compiler
        import profile_incremental_edit

        for module in (profile_compiler, profile_incremental_edit):
            with self.subTest(module=module.__name__):
                self.assertIs(module.host_condition, host_load.host_condition)
                self.assertIs(module.load_average, host_load.load_average)


class SettleWaitTest(unittest.TestCase):
    def wait(self, samples: Iterator[float | None], *, cpus: int = 3,
             max_seconds: float = 900, poll_seconds: float = 15,
             ) -> tuple[host_load.SettleResult, FakeClock]:
        clock = FakeClock()
        self.progress: list[str] = []
        result = host_load.wait_until_representative(
            cpus,
            max_seconds=max_seconds,
            poll_seconds=poll_seconds,
            read_load=lambda: next(samples),
            clock=clock.time,
            sleep=clock.sleep,
            progress=self.progress.append,
        )
        return result, clock

    def test_a_quiet_host_does_not_wait(self) -> None:
        result, clock = self.wait(loads(1.2))
        self.assertEqual(result.outcome, "settled")
        self.assertEqual(result.waited_seconds, 0)
        self.assertEqual(result.start_load, 1.2)
        self.assertEqual(result.end_load, 1.2)
        self.assertEqual(result.threshold_load, 1.5)
        self.assertEqual(clock.sleeps, [])

    def test_waits_until_the_boot_load_settles(self) -> None:
        result, clock = self.wait(loads(39.0, 12.0, 4.0, 1.5))
        self.assertEqual(result.outcome, "settled")
        self.assertEqual(result.waited_seconds, 45)
        self.assertEqual(result.start_load, 39.0)
        self.assertEqual(result.end_load, 1.5)
        self.assertEqual(clock.sleeps, [15, 15, 15])
        self.assertEqual(len(self.progress), 4)
        self.assertIn("after 45 s", self.progress[-1])

    def test_stops_at_the_bound_without_sleeping_past_it(self) -> None:
        result, clock = self.wait(loads(80.0), max_seconds=40, poll_seconds=15)
        self.assertEqual(result.outcome, "timed-out")
        self.assertEqual(result.waited_seconds, 40)
        self.assertEqual(result.end_load, 80.0)
        self.assertEqual(clock.sleeps, [15, 15, 10])

    def test_the_reading_after_the_last_short_sleep_still_counts(self) -> None:
        result, clock = self.wait(loads(80.0, 80.0, 80.0, 1.0), max_seconds=40, poll_seconds=15)
        self.assertEqual(result.outcome, "settled")
        self.assertEqual(result.waited_seconds, 40)
        self.assertEqual(clock.sleeps, [15, 15, 10])

    def test_a_load_that_becomes_unreadable_stops_the_wait(self) -> None:
        result, clock = self.wait(loads(39.0, None))
        self.assertEqual(result.outcome, "load-unavailable")
        self.assertEqual(result.start_load, 39.0)
        self.assertIsNone(result.end_load)
        self.assertEqual(clock.sleeps, [15])

    def test_an_unreadable_load_does_not_wait(self) -> None:
        result, clock = self.wait(loads(None))
        self.assertEqual(result.outcome, "load-unavailable")
        self.assertIsNone(result.start_load)
        self.assertEqual(clock.sleeps, [])

    def test_report_lines_name_every_fact(self) -> None:
        result = host_load.SettleResult(
            outcome="settled", waited_seconds=45.0, start_load=39.0,
            end_load=1.5, threshold_load=1.5,
        )
        self.assertEqual(
            host_load.report_lines(result),
            [
                "settle_result=settled",
                "settle_wait_seconds=45",
                "settle_threshold_load=1.5",
                "settle_load_start=39.0",
                "settle_load_end=1.5",
            ],
        )

    def test_a_wait_shorter_than_one_second_reports_zero(self) -> None:
        result = host_load.SettleResult(
            outcome="timed-out", waited_seconds=0.0004, start_load=19.8,
            end_load=19.8, threshold_load=6.0,
        )
        self.assertIn("settle_wait_seconds=0", host_load.report_lines(result))

    def test_command_line_rejects_out_of_range_bounds(self) -> None:
        for arguments in (["--max-seconds", "-1"], ["--max-seconds", "3601"],
                          ["--poll-seconds", "0"], ["--poll-seconds", "301"]):
            with self.subTest(arguments=arguments), redirect_stdout(io.StringIO()):
                with self.assertRaises(SystemExit) as raised:
                    host_load.main(arguments)
                self.assertEqual(raised.exception.code, 2)


class WorkflowWiringTest(unittest.TestCase):
    def test_every_baseline_job_settles_before_it_records_and_measures(self) -> None:
        text = WORKFLOW.read_text(encoding="utf-8")
        record_steps = text.count("- name: Record runner facts before measuring")
        self.assertGreaterEqual(record_steps, 3)
        self.assertEqual(text.count("python3 examples/caxecraft/host_load.py"), record_steps)
        wait_line = 'settle="$(python3 examples/caxecraft/host_load.py --max-seconds 900)"'
        for step in text.split("- name: ")[1:]:
            if not step.startswith("Record runner facts before measuring"):
                continue
            lines = [line.strip() for line in step.splitlines()]
            # The wait is its own command, outside the { } block, so a failed
            # helper stops the step; it runs before the load is recorded.
            self.assertIn(wait_line, lines)
            block = lines.index("{")
            self.assertLess(lines.index(wait_line), block)
            self.assertLess(block, lines.index('echo "load_before=$(uptime)"'))
            self.assertLess(
                lines.index('echo "load_before=$(uptime)"'), lines.index('echo "$settle"')
            )


if __name__ == "__main__":
    unittest.main()
