"""Tests for the compiler profiler's per-method Eval profile mode.

haxe.c runs as macro code inside the Haxe interpreter (Eval). Haxe can time
every interpreted method when a build passes `-D times.eval`; the `--times`
table then lists each method's own (self) time and call count under
`macro > execution`. These tests pin how the profiler reads that table,
using fixed samples taken from the pinned Haxe 5.0.0-preview.1, so they need
no Haxe build (haxe_c-wlap.3).
"""

from __future__ import annotations

import contextlib
import importlib.util
import io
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

# The real table of a runtime-free build with `-D times.eval` and without
# haxe.c's phase timing, from the pinned Haxe on macOS (raw Mach units).
REAL_TABLE = """\
name           | time(s) |   % |  p% |       # | info
------------------------------------------------
macro          |   0.636 |  88 |  88 | 1733618 |
  execution    |   0.281 |  39 |  44 | 1728457 |
    compress   |   0.084 |  12 |  30 |   22829 | reflaxe.c._CContentDigest.EvalSha256
  jit          |   0.026 |   4 |   4 |    5141 |
parsing        |   0.060 |   8 |   8 |     386 |
analyzer       |   0.011 |   2 |   2 |   23213 |
filters        |   0.010 |   1 |   1 |   25294 |
------------------------------------------------
total          |   0.723 | 100 | 100 | 1782515 |
"""

# Every row kind that Haxe's `kind_name` prints (evalContext.ml at the pinned
# revision), in the same layout: methods, two classes with a `get` method, a
# closure named after the method that called it, a macro call, the outermost
# "toplevel" call, and macro-argument evaluation, which Haxe names by the
# calling function's source file path. Method rows are always leaves.
ROW_KINDS_TABLE = f"""\
name                  | time(s) |   % |  p% |      # | info
-------------------------------------------------------------
macro                 |   2.000 |  80 |  80 | 900000 |
  execution           |   1.500 |  60 |  75 | 800000 |
    get               |   0.400 |  16 |  27 | 500000 | reflaxe.c.ir.HxcIRValueTable
    lowerExpr         |   0.300 |  12 |  20 |  40000 | reflaxe.c.lowering.FunctionBuilder
    localFunction1    |   0.200 |   8 |  13 |  30000 | reflaxe.c.lowering.FunctionBuilder.lowerExpr
    get               |   0.150 |   6 |  10 | 250000 | haxe.ds.StringMap
    hx                |   0.100 |   4 |   7 |     12 | {ROOT}/src/reflaxe/c/CompilerInit
    build             |   0.050 |   2 |   3 |     40 | Macro call: reflaxe.c.Builder
    toplevel          |   0.020 |   1 |   1 |      3 |
  typing              |   0.300 |  12 |  15 |   5000 |
parsing               |   0.500 |  20 |  20 |    386 |
-------------------------------------------------------------
total                 |   2.500 | 100 | 100 | 900386 |
"""

# A real runtime-free table with haxe.c's phase timing left on: its "hxc ..."
# spans nest under a method (their real parent is a hidden row with negative
# time), which breaks Eval's self-time accounting.
PHASE_TIMED_TABLE = """\
name                                             | time(s) |   % |  p% |       # | info
----------------------------------------------------------------------------------
macro                                            |   0.318 |  86 |  86 | 1828166 |
  execution                                      |   0.144 |  39 |  45 | 1822996 |
    compress                                     |   0.040 |  11 |  27 |   22829 | reflaxe.c._CContentDigest.EvalSha256
      hxc target pipeline                        |   0.135 |  36 | -3473 |       1 |
      hxc semantic lowering                      |   0.084 |  23 | -2151 |       1 |
parsing                                          |   0.041 |  11 |  11 |     386 |
----------------------------------------------------------------------------------
total                                            |   0.371 | 100 | 100 | 1877149 |
"""


def clock(scale: float = 1.0):
    return profiler.TimerClock(scale, "test", None, None)


def without(table: str, *needles: str) -> str:
    return "".join(
        line
        for line in table.splitlines(keepends=True)
        if not any(needle in line for needle in needles)
    )


class EvalMethodTableParsingTest(unittest.TestCase):
    def test_reads_the_method_rows_of_a_real_table(self) -> None:
        table = profiler.parse_eval_method_table(REAL_TABLE, clock())
        self.assertEqual(
            [(row.owner, row.method, row.calls) for row in table.methods],
            [("reflaxe.c._CContentDigest.EvalSha256", "compress", 22829)],
        )
        self.assertEqual(table.methods[0].self_ms, 84.0)
        self.assertEqual(table.execution_ms, 281.0)
        self.assertEqual(table.execution_calls, 1728457)

    def test_every_row_kind_keeps_its_owner_and_method(self) -> None:
        table = profiler.parse_eval_method_table(ROW_KINDS_TABLE, clock())
        self.assertEqual(
            [(row.owner, row.method) for row in table.methods],
            [
                ("reflaxe.c.ir.HxcIRValueTable", "get"),
                ("reflaxe.c.lowering.FunctionBuilder", "lowerExpr"),
                ("reflaxe.c.lowering.FunctionBuilder.lowerExpr", "localFunction1"),
                ("haxe.ds.StringMap", "get"),
                ("entrypoint", "src/reflaxe/c/CompilerInit.hx"),
                ("Macro call: reflaxe.c.Builder", "build"),
                ("", "toplevel"),
            ],
        )

    def test_a_source_path_outside_the_repository_is_reduced_to_its_name(self) -> None:
        outside = ROW_KINDS_TABLE.replace(
            f"{ROOT}/src/reflaxe/c/CompilerInit", "/opt/haxe/std/haxe/macro/Context"
        )
        table = profiler.parse_eval_method_table(outside, clock())
        self.assertIn(
            ("entrypoint", "outside the repository: Context.hx"),
            [(row.owner, row.method) for row in table.methods],
        )
        for row in table.methods:
            self.assertNotIn("/opt/", row.owner + row.method)

    def test_source_paths_are_read_from_the_build_folder_and_compared_resolved(self) -> None:
        identity = profiler.eval_row_identity
        # Haxe runs the build in examples/caxecraft, so `-cp src` files are
        # relative to that folder, not to the repository root.
        self.assertEqual(
            identity("src/caxecraft/app/Main", "hx"),
            ("entrypoint", "examples/caxecraft/src/caxecraft/app/Main.hx"),
        )
        self.assertEqual(
            identity(f"{ROOT}/examples/caxecraft/../../src/reflaxe/c/Foo", "hx"),
            ("entrypoint", "src/reflaxe/c/Foo.hx"),
        )
        self.assertEqual(
            identity("dir", "x\\File"),
            ("entrypoint", "examples/caxecraft/dir.x/File"),
        )
        self.assertEqual(
            identity("C:\\haxe\\std\\Context", "hx"),
            ("entrypoint", "outside the repository: Context.hx"),
        )
        self.assertEqual(
            identity("reflaxe.c.ir.HxcIRValueTable", "get"),
            ("reflaxe.c.ir.HxcIRValueTable", "get"),
        )

    def test_unlisted_remainder_is_execution_minus_the_listed_methods(self) -> None:
        table = profiler.parse_eval_method_table(ROW_KINDS_TABLE, clock())
        self.assertAlmostEqual(table.listed_self_ms, 1220.0)
        self.assertAlmostEqual(table.unlisted_self_ms, 280.0)

    def test_the_macos_timer_scale_is_applied_to_every_time(self) -> None:
        table = profiler.parse_eval_method_table(REAL_TABLE, clock(125 / 3))
        self.assertAlmostEqual(table.methods[0].self_ms, 84.0 * 125 / 3)
        self.assertAlmostEqual(table.execution_ms, 281.0 * 125 / 3)
        self.assertAlmostEqual(table.row_threshold_ms, 10.0 * 125 / 3)


class EvalMethodTableFailClosedTest(unittest.TestCase):
    def assertRejected(self, text: str, message: str) -> None:
        with self.assertRaisesRegex(profiler.CompilerProfileFailure, message):
            profiler.parse_eval_method_table(text, clock())

    def test_phase_timing_spans_under_a_method_are_rejected(self) -> None:
        self.assertRejected(PHASE_TIMED_TABLE, "reflaxe_c_phase_timing")

    def test_a_hidden_method_with_child_rows_is_rejected_the_same_way(self) -> None:
        self.assertRejected(
            without(PHASE_TIMED_TABLE, "compress"), "reflaxe_c_phase_timing"
        )

    def test_a_table_without_method_rows_means_times_eval_was_ignored(self) -> None:
        self.assertRejected(without(REAL_TABLE, "execution", "compress"), "times.eval")

    def test_listed_methods_cannot_exceed_execution(self) -> None:
        self.assertRejected(
            REAL_TABLE.replace("0.281 |  39 |  44", "0.050 |  39 |  44"),
            "more than",
        )

    def test_diagnostics_on_stderr_are_rejected(self) -> None:
        self.assertRejected(
            "src/Main.hx:3: Warning : something\n" + REAL_TABLE, "non-timing stderr"
        )

    def test_rows_before_the_header_are_rejected(self) -> None:
        stray = "macro          |   0.636 |  88 |  88 | 1733618 | \n"
        self.assertRejected(stray + REAL_TABLE, "before the table header")

    def test_a_second_table_is_rejected(self) -> None:
        self.assertRejected(REAL_TABLE + REAL_TABLE, "more than one")

    def test_a_missing_total_row_is_rejected(self) -> None:
        self.assertRejected(REAL_TABLE.rsplit("total", 1)[0], "total")


class EvalMethodRankingTest(unittest.TestCase):
    def setUp(self) -> None:
        self.table = profiler.parse_eval_method_table(ROW_KINDS_TABLE, clock())

    def test_self_time_ranking_is_limited_and_deterministic(self) -> None:
        ranked = profiler.rank_eval_methods(self.table.methods, "self", top=2)
        self.assertEqual(
            [row.qualified_name for row in ranked],
            [
                "reflaxe.c.ir.HxcIRValueTable.get",
                "reflaxe.c.lowering.FunctionBuilder.lowerExpr",
            ],
        )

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
        by_self_time = text.split("by call count")[0]
        self.assertIn("reflaxe.c.ir.HxcIRValueTable.get", by_self_time)
        self.assertNotIn("haxe.ds.StringMap.get", by_self_time)
        self.assertIn("by call count", text)
        self.assertIn("not listed", text)


class EvalMethodCommandLineTest(unittest.TestCase):
    def parse_quietly(self, arguments: list[str]):
        with contextlib.redirect_stderr(io.StringIO()):
            return profiler.parse_args(arguments)

    def test_the_mode_is_opt_in_with_a_default_of_fifty_rows(self) -> None:
        ordinary = profiler.parse_args([])
        self.assertFalse(ordinary.eval_methods)
        self.assertEqual((ordinary.runs, ordinary.transport), (5, "both"))
        arguments = profiler.parse_args(["--eval-methods", "--workload", "playable"])
        self.assertTrue(arguments.eval_methods)
        self.assertEqual(arguments.top, 50)
        self.assertEqual(arguments.workload, "playable")

    def test_options_of_the_other_mode_are_rejected(self) -> None:
        for arguments in (
            ["--eval-methods", "--runs", "3"],
            ["--eval-methods", "--transport", "cold"],
            ["--top", "10"],
        ):
            with self.subTest(arguments=arguments), self.assertRaises(SystemExit):
                self.parse_quietly(arguments)

    def test_eval_builds_leave_phase_timing_off(self) -> None:
        output = Path("/synthetic/output")
        timed = profiler.workload_arguments(output, "runtime-level-loader")
        untimed = profiler.workload_arguments(
            output, "runtime-level-loader", phase_timing=False
        )
        self.assertIn("reflaxe_c_phase_timing", timed)
        self.assertNotIn("reflaxe_c_phase_timing", untimed)
        self.assertIn("--times", untimed)


if __name__ == "__main__":
    unittest.main()
