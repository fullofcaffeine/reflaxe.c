"""Tests for the compiler profiler's per-method Eval profile mode.

haxe.c runs as macro code inside the Haxe interpreter (Eval). Haxe can time
every interpreted method when a build passes `-D times.eval`; the `--times`
table then lists each method's own (self) time and call count under
`macro > execution`. These tests pin how the profiler reads that table,
using fixed samples shaped like the pinned Haxe 5.0.0-preview.1 output, so
they need no Haxe build (haxe_c-wlap.3).
"""

from __future__ import annotations

import importlib.util
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def load_profiler():
    path = ROOT / "examples/caxecraft/profile_compiler.py"
    spec = importlib.util.spec_from_file_location("eval_profile_subject", path)
    if spec is None or spec.loader is None:
        raise RuntimeError(f"cannot load {path}")
    module = importlib.util.module_from_spec(spec)
    sys.modules[spec.name] = module
    try:
        spec.loader.exec_module(module)
    finally:
        del sys.modules[spec.name]
    return module


profiler = load_profiler()

# Shaped like a real `-D times.eval` table. Two details matter:
# - haxe.c's own phase timers ("hxc ...") nest under whichever method was
#   running when they started, with a negative parent percentage;
# - two classes can each own a method with the same name ("get").
EVAL_TABLE = """\
name                                    | time(s) |   % |  p% |      # | info
----------------------------------------------------------------------------
macro                                   |   2.000 |  80 |  80 | 900000 |
  execution                             |   1.500 |  60 |  75 | 800000 |
    compress                            |   0.400 |  16 |  27 |  22829 | reflaxe.c._CContentDigest.EvalSha256
      hxc target pipeline               |   1.350 |  54 | -3473 |      1 |
      hxc semantic lowering             |   0.840 |  34 | -2151 |      1 |
    get                                 |   0.300 |  12 |  20 | 500000 | reflaxe.c.ir.HxcIRValueTable
    lowerExpr                           |   0.250 |  10 |  17 |  40000 | reflaxe.c.lowering.FunctionBuilder
    get                                 |   0.200 |   8 |  13 | 250000 | haxe.ds.StringMap
  typing                                |   0.300 |  12 |  15 |   5000 |
parsing                                 |   0.500 |  20 |  20 |    386 |
----------------------------------------------------------------------------
total                                   |   2.500 | 100 | 100 | 900386 |
"""


def clock(scale: float = 1.0):
    return profiler.TimerClock(scale, "test", None, None)


class EvalMethodTableParsingTest(unittest.TestCase):
    def test_reads_only_the_direct_method_rows_of_macro_execution(self) -> None:
        table = profiler.parse_eval_method_table(EVAL_TABLE, clock())
        self.assertEqual(
            [(row.owner, row.method) for row in table.methods],
            [
                ("reflaxe.c._CContentDigest.EvalSha256", "compress"),
                ("reflaxe.c.ir.HxcIRValueTable", "get"),
                ("reflaxe.c.lowering.FunctionBuilder", "lowerExpr"),
                ("haxe.ds.StringMap", "get"),
            ],
        )
        self.assertEqual(table.methods[0].self_ms, 400.0)
        self.assertEqual(table.methods[1].calls, 500000)
        self.assertEqual(table.execution_ms, 1500.0)
        self.assertEqual(table.execution_calls, 800000)

    def test_hidden_remainder_is_execution_minus_the_listed_methods(self) -> None:
        table = profiler.parse_eval_method_table(EVAL_TABLE, clock())
        self.assertAlmostEqual(table.listed_self_ms, 1150.0)
        self.assertAlmostEqual(table.hidden_self_ms, 350.0)

    def test_the_macos_timer_scale_is_applied_to_every_time(self) -> None:
        table = profiler.parse_eval_method_table(EVAL_TABLE, clock(125 / 3))
        self.assertAlmostEqual(table.methods[0].self_ms, 400.0 * 125 / 3)
        self.assertAlmostEqual(table.execution_ms, 1500.0 * 125 / 3)
        self.assertAlmostEqual(table.row_threshold_ms, 10.0 * 125 / 3)

    def test_a_table_without_method_rows_means_times_eval_was_ignored(self) -> None:
        plain = "\n".join(
            line
            for line in EVAL_TABLE.splitlines()
            if "execution" not in line and "|" in line and "reflaxe" not in line
            and "haxe.ds" not in line and "hxc " not in line
        )
        with self.assertRaisesRegex(
            profiler.CompilerProfileFailure, "macro > execution"
        ):
            profiler.parse_eval_method_table(plain, clock())

    def test_diagnostics_on_stderr_fail_closed(self) -> None:
        with self.assertRaisesRegex(
            profiler.CompilerProfileFailure, "non-timing stderr"
        ):
            profiler.parse_eval_method_table(
                "src/Main.hx:3: Warning : something\n" + EVAL_TABLE, clock()
            )

    def test_a_missing_total_row_fails_closed(self) -> None:
        truncated = EVAL_TABLE.rsplit("total", 1)[0]
        with self.assertRaisesRegex(profiler.CompilerProfileFailure, "total"):
            profiler.parse_eval_method_table(truncated, clock())


class EvalMethodRankingTest(unittest.TestCase):
    def setUp(self) -> None:
        self.table = profiler.parse_eval_method_table(EVAL_TABLE, clock())

    def test_self_time_ranking_is_limited_and_deterministic(self) -> None:
        ranked = profiler.rank_eval_methods(self.table.methods, "self", top=2)
        self.assertEqual(
            [row.method for row in ranked], ["compress", "get"]
        )
        self.assertEqual(ranked[1].owner, "reflaxe.c.ir.HxcIRValueTable")

    def test_call_count_ranking_puts_the_busiest_method_first(self) -> None:
        ranked = profiler.rank_eval_methods(self.table.methods, "calls", top=3)
        self.assertEqual(
            [(row.owner, row.calls) for row in ranked],
            [
                ("reflaxe.c.ir.HxcIRValueTable", 500000),
                ("haxe.ds.StringMap", 250000),
                ("reflaxe.c.lowering.FunctionBuilder", 40000),
            ],
        )

    def test_equal_times_are_ordered_by_owner_and_method(self) -> None:
        rows = (
            profiler.EvalMethodRow("b.B", "run", 5.0, 5.0, 1),
            profiler.EvalMethodRow("a.A", "run", 5.0, 5.0, 1),
        )
        self.assertEqual(
            [row.owner for row in profiler.rank_eval_methods(rows, "self", top=5)],
            ["a.A", "b.B"],
        )

    def test_unknown_ranking_or_empty_limit_is_rejected(self) -> None:
        with self.assertRaises(profiler.CompilerProfileFailure):
            profiler.rank_eval_methods(self.table.methods, "name", top=5)
        with self.assertRaises(profiler.CompilerProfileFailure):
            profiler.rank_eval_methods(self.table.methods, "self", top=0)

    def test_the_printed_table_names_each_method_with_its_owner(self) -> None:
        text = profiler.format_eval_method_table(self.table, top=2)
        self.assertIn("reflaxe.c._CContentDigest.EvalSha256.compress", text)
        self.assertIn("reflaxe.c.ir.HxcIRValueTable.get", text)
        self.assertNotIn("haxe.ds.StringMap.get", text.split("by call count")[0])
        self.assertIn("by call count", text)
        self.assertIn("not listed", text)


class EvalMethodCommandLineTest(unittest.TestCase):
    def test_the_mode_is_opt_in_with_a_default_of_fifty_rows(self) -> None:
        self.assertFalse(profiler.parse_args([]).eval_methods)
        arguments = profiler.parse_args(["--eval-methods", "--workload", "playable"])
        self.assertTrue(arguments.eval_methods)
        self.assertEqual(arguments.top, 50)
        self.assertEqual(arguments.workload, "playable")


if __name__ == "__main__":
    unittest.main()
