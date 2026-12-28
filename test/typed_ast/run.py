#!/usr/bin/env python3
"""Compile-backed typed-AST normalization, inventory, order, and server probes."""

from __future__ import annotations

import concurrent.futures
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from collections.abc import Callable
from dataclasses import dataclass
from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from scripts.test.bounded_process import run as run_bounded_process  # noqa: E402
from scripts.test.haxe_server import available_port, wait_for_server  # noqa: E402

FIXTURES = Path(__file__).resolve().parent / "fixtures"
EXPECTED = Path(__file__).resolve().parent / "expected/typed-ast-inventory.json"
REPORT_PREFIX = "HXC_TYPED_AST_INVENTORY="
INCREMENTAL_REPORT_PREFIX = "HXC_INCREMENTAL_INPUT="
# Bounds shared by the incremental server checks and recorded in their reports.
# A request bound is further multiplied by HXC_TEST_TIMEOUT_SCALE in the
# bounded-process runner.
INCREMENTAL_REQUEST_SECONDS = 60
SERVER_START_SECONDS = 20
SERVER_STOP_SECONDS = 5
CONSTRUCTOR_REPORT_PREFIX = "HXC_CONSTRUCTOR_LOWERING="
CONTROL_FLOW_CACHE_REPORT_PREFIX = "HXC_CONTROL_FLOW_PLAN_CACHE="
BODY_FUNCTION_REPLAY_REPORT_PREFIX = "HXC_BODY_FUNCTION_REPLAY_CACHE="


class TypedAstProbeFailure(RuntimeError):
    pass


@dataclass(frozen=True)
class CompileResult:
    process: subprocess.CompletedProcess[str]
    payload: str
    report: dict[str, object]
    incremental_payload: str
    incremental_report: dict[str, object]
    hxcir: str | None = None
    generated_tree: dict[str, bytes] | None = None
    control_flow_cache_report: dict[str, object] | None = None
    body_function_replay_report: dict[str, object] | None = None
    replay_source: str | None = None


@dataclass(frozen=True)
class IncrementalCompileConfiguration:
    """Names every request option intentionally varied by the invalidation catalog."""

    defines: tuple[str, ...] = ()
    shadowing_class_paths: tuple[Path, ...] = ()
    # Initialization macros that run before `-lib reflaxe.c`, as a project
    # HXML can list them. Haxe runs `--macro` lines in order, so one of these
    # can arrange for a module to be typed before haxe.c's own callbacks run
    # (an "early-typed" module).
    early_macros: tuple[str, ...] = ()


@dataclass(frozen=True)
class BackendInvalidationCase:
    """Apply one semantic mutation and state the exact safe replay scope it permits."""

    label: str
    mutate: Callable[[Path, Path], None]
    configuration: IncrementalCompileConfiguration
    allowed_decisions: tuple[str, ...]
    # True rebuilds every function, False rebuilds changed function inputs, and
    # None permits a full hit because a refreshed non-function plan owns the edit.
    program_wide: bool | None
    hxcir_changes: bool
    requires_server_restart: bool
    # Runs against the warm output root before the warm request, for hazards
    # in the generated tree itself (a tampered, deleted, or foreign file).
    mutate_output: Callable[[Path], None] | None = None
    # Runs against the warm server before the warm build, for hazards such as
    # an editor diagnostics request that types modules without building.
    before_build: Callable[[str, Path, Path, IncrementalCompileConfiguration], None] | None = None
    # False for hazards that change no source: the warm tree must then equal
    # both its cold oracle and the previous warm tree.
    changes_generated_project: bool = True
    # Extra evidence that the case really set up its hazard, checked on the
    # warm result (for example, that a module was restored from the cache).
    verify_warm: Callable[[CompileResult, Path], None] | None = None
    # When set, the warm request must miss exactly this many functions, all
    # of them changed function inputs.
    exact_misses: int | None = None


def development_tool(name: str) -> str:
    local = ROOT / "node_modules/.bin" / name
    return str(local) if local.is_file() else name


def compile_fixture(
    fixture: str,
    *,
    reverse_modules: bool = False,
    connect: str | None = None,
    fixture_root: Path | None = None,
) -> CompileResult:
    selected_fixture_root = fixture_root or FIXTURES / fixture
    with tempfile.TemporaryDirectory(prefix=f"hxc-typed-ast-{fixture}-") as temporary:
        output = Path(temporary) / "generated"
        command = [development_tool("haxe")]
        if connect is not None:
            command.extend(["--connect", connect])
        command.extend(
            [
                "-cp",
                str(selected_fixture_root),
                "-lib",
                "reflaxe.c",
                "-D",
                "reflaxe_c_typed_ast_report",
                "-D",
                "reflaxe_c_incremental_input_report",
            ]
        )
        if reverse_modules:
            command.extend(["-D", "reflaxe_c_test_reverse_typed_modules"])
        command.extend(["-main", "Main", "--custom-target", f"c={output}"])

        environment = os.environ.copy()
        if connect is None:
            environment["HAXE_NO_SERVER"] = "1"
        else:
            environment.pop("HAXE_NO_SERVER", None)
        process = run_bounded_process(
            command,
            cwd=ROOT,
            env=environment,
            check=False,
            capture_output=True,
            text=True,
            timeout=30,
        )
        if process.returncode != 0 or not any(output.rglob("*.c")):
            raise TypedAstProbeFailure(
                f"{fixture} failed to emit its supported C project\n"
                f"stdout:\n{process.stdout}\nstderr:\n{process.stderr}"
            )

    typed_payload, typed_report = parse_report(
        process.stdout, REPORT_PREFIX, f"{fixture} typed-AST"
    )
    incremental_payload, incremental_report = parse_report(
        process.stdout, INCREMENTAL_REPORT_PREFIX, f"{fixture} incremental input"
    )
    return CompileResult(
        process,
        typed_payload,
        typed_report,
        incremental_payload,
        incremental_report,
    )


def parse_report(
    stdout: str, prefix: str, label: str
) -> tuple[str, dict[str, object]]:
    """Read one prefixed JSON report without accepting missing or duplicate data."""

    lines = [
        line[len(prefix) :]
        for line in stdout.splitlines()
        if line.startswith(prefix)
    ]
    if len(lines) != 1:
        raise TypedAstProbeFailure(
            f"{label} emitted {len(lines)} reports, expected exactly one\n"
            f"stdout:\n{stdout}"
        )
    try:
        report = json.loads(lines[0])
    except json.JSONDecodeError as error:
        raise TypedAstProbeFailure(
            f"{label} emitted invalid JSON: {error}"
        ) from error
    if not isinstance(report, dict):
        raise TypedAstProbeFailure(f"{label} report is not a JSON object")
    return lines[0], report


def count_map(report: dict[str, object], category: str) -> dict[str, int]:
    inventory = report.get("inventory")
    if not isinstance(inventory, dict) or not isinstance(inventory.get(category), list):
        raise TypedAstProbeFailure(f"inventory omitted {category}")
    result: dict[str, int] = {}
    for entry in inventory[category]:
        if (
            not isinstance(entry, dict)
            or not isinstance(entry.get("kind"), str)
            or not isinstance(entry.get("count"), int)
        ):
            raise TypedAstProbeFailure(f"invalid {category} entry: {entry!r}")
        result[entry["kind"]] = entry["count"]
    return result


def assert_fixture_classification(report: dict[str, object]) -> None:
    if report.get("schemaVersion") != 1 or report.get("status") != "normalized-typed-input-before-body-lowering":
        raise TypedAstProbeFailure("typed-AST report schema/status drifted")
    entry = report.get("entryPoint")
    if not isinstance(entry, dict) or entry.get("modulePath") != "Main" or entry.get("declarationPath") != "Main":
        raise TypedAstProbeFailure(f"entry point was not classified: {entry!r}")

    modules = report.get("modules")
    if not isinstance(modules, list):
        raise TypedAstProbeFailure("typed-AST report omitted modules")
    fixture_module = next(
        (module for module in modules if isinstance(module, dict) and module.get("path") == "FixtureTypes"),
        None,
    )
    if not isinstance(fixture_module, dict) or fixture_module.get("sourcePath") != "FixtureTypes.hx":
        raise TypedAstProbeFailure("logical fixture module/source ownership was not retained")
    declarations = fixture_module.get("declarations")
    if not isinstance(declarations, list):
        raise TypedAstProbeFailure("fixture module omitted declarations")

    by_name = {
        declaration.get("name"): declaration
        for declaration in declarations
        if isinstance(declaration, dict) and isinstance(declaration.get("name"), str)
    }
    required = {
        "FixtureTypes": ("class", "primary", False),
        "FixtureMarker": ("class", "secondary", False),
        "FixtureBox": ("class", "secondary", False),
        "FixtureNativeClock": ("class", "secondary", True),
        "FixtureState": ("enum", "secondary", False),
        "FixturePoint": ("typedef", "secondary", False),
        "FixtureCounter": ("abstract", "secondary", False),
    }
    for name, (kind, ownership, is_extern) in required.items():
        declaration = by_name.get(name)
        if not isinstance(declaration, dict):
            raise TypedAstProbeFailure(f"typed-AST adapter omitted {name}")
        if (
            declaration.get("kind") != kind
            or declaration.get("ownership") != ownership
            or declaration.get("ownerModulePath") != "FixtureTypes"
            or declaration.get("isExtern") is not is_extern
        ):
            raise TypedAstProbeFailure(f"typed-AST classification drifted for {name}: {declaration!r}")
    if by_name["FixtureMarker"].get("isInterface") is not True:
        raise TypedAstProbeFailure("interface status was not retained")

    declaration_kinds = count_map(report, "declarationKinds")
    expression_kinds = count_map(report, "expressionKinds")
    metadata_names = count_map(report, "metadataNames")
    for kind in ("class", "enum", "typedef", "abstract"):
        if declaration_kinds.get(kind, 0) == 0:
            raise TypedAstProbeFailure(f"declaration inventory omitted {kind}")
    # Haxe normalizes source-level `for` and anonymous literals before this
    # boundary. Assert the typed node kinds actually presented to the target.
    for kind in ("call", "switch", "while", "throw", "enum-parameter"):
        if expression_kinds.get(kind, 0) == 0:
            raise TypedAstProbeFailure(f"expression inventory omitted {kind}")
    if metadata_names.get(":typedAstFixture", 0) < len(required):
        raise TypedAstProbeFailure("metadata inventory omitted fixture declarations")

    expression_roots = report.get("expressionRoots")
    if not isinstance(expression_roots, list) or not any(
        isinstance(root, dict)
        and root.get("ownerDeclarationPath") == "FixtureBox"
        and root.get("fieldName") == "marker"
        and root.get("role") == "member"
        for root in expression_roots
    ):
        raise TypedAstProbeFailure("expression-root ownership inventory omitted FixtureBox.marker")

    payload = json.dumps(report, sort_keys=True)
    if str(ROOT) in payload:
        raise TypedAstProbeFailure("inventory leaked a host path")


def text_array(
    report: dict[str, object], field: str, *, label: str
) -> list[str]:
    """Validate one deterministic string-array field from a diagnostic report."""

    value = report.get(field)
    if not isinstance(value, list) or any(not isinstance(item, str) for item in value):
        raise TypedAstProbeFailure(f"{label} has an invalid {field} array")
    if value != sorted(set(value)):
        raise TypedAstProbeFailure(f"{label} {field} is not sorted and unique")
    return value


def assert_incremental_report(
    report: dict[str, object],
    *,
    mode: str,
    required_rebuilt: set[str],
    required_reused: set[str],
    forbidden_rebuilt: set[str],
    forbidden_reused: set[str],
    require_empty_reused: bool = False,
    required_non_classes: set[str] | None = None,
    exact_rebuilt: set[str] | None = None,
) -> None:
    """Check the bounded class evidence without treating it as backend reuse.

    `exact_rebuilt`, when given, is the exact set of program classes the report
    must list as rebuilt (typed since the last publication). A one-body edit
    must retype only the edited module and the modules that depend on it,
    directly or through another module; a missing or extra class fails
    (haxe_c-wlap.4).
    """

    label = f"{mode} incremental input report"
    if report.get("schemaVersion") != 2 or report.get("mode") != mode:
        raise TypedAstProbeFailure(f"{label} schema/mode drifted: {report!r}")
    actual_rebuilt = set(
        text_array(report, "rebuiltClassDeclarations", label=label)
    )
    actual_reused = set(
        text_array(report, "frontendReusedClassDeclarations", label=label)
    )
    if (
        not required_rebuilt.issubset(actual_rebuilt)
        or not required_reused.issubset(actual_reused)
        or forbidden_rebuilt.intersection(actual_rebuilt)
        or forbidden_reused.intersection(actual_reused)
        or actual_rebuilt.intersection(actual_reused)
        or require_empty_reused
        and actual_reused
    ):
        raise TypedAstProbeFailure(
            f"{label} class partition drifted: "
            f"rebuilt={sorted(actual_rebuilt)!r}, reused={sorted(actual_reused)!r}"
        )
    if exact_rebuilt is not None and actual_rebuilt != exact_rebuilt:
        raise TypedAstProbeFailure(
            f"{label} rebuilt classes grew or shrank: expected exactly "
            f"{sorted(exact_rebuilt)!r}, got {sorted(actual_rebuilt)!r}"
        )
    non_classes = set(
        text_array(
            report,
            "conservativelyReconsideredNonClassDeclarations",
            label=label,
        )
    )
    if required_non_classes is None:
        required_non_classes = {
            "FixtureCounter",
            "FixturePoint",
            "FixtureState",
        }
    if not required_non_classes.issubset(non_classes):
        raise TypedAstProbeFailure(
            f"{label} stopped conservatively carrying non-class declarations: "
            f"{sorted(non_classes)!r}"
        )
    unmatched = text_array(
        report, "unmatchedHaxeRebuiltClassPaths", label=label
    )
    if unmatched:
        raise TypedAstProbeFailure(
            f"{label} contained target-external rebuilt classes: {unmatched!r}"
        )
    payload = json.dumps(report, sort_keys=True)
    if str(ROOT) in payload:
        raise TypedAstProbeFailure(
            "incremental input inventory leaked a host path"
        )


def render_snapshot() -> CompileResult:
    forward = compile_fixture("rich")
    reverse = compile_fixture("rich", reverse_modules=True)
    repeated = compile_fixture("rich")
    if forward.payload != reverse.payload:
        raise TypedAstProbeFailure("normalized report changed when captured module order was reversed")
    if forward.payload != repeated.payload:
        raise TypedAstProbeFailure("two cold typed-AST inventory renders differed")
    assert_fixture_classification(forward.report)
    all_classes = {
        "FixtureBox",
        "FixtureMarker",
        "FixtureNativeClock",
        "FixtureTypes",
        "Main",
    }
    assert_incremental_report(
        forward.incremental_report,
        mode="cold-complete",
        required_rebuilt=all_classes,
        required_reused=set(),
        forbidden_rebuilt=set(),
        forbidden_reused=all_classes,
        require_empty_reused=True,
    )
    return forward


def check_expected_snapshot() -> None:
    actual = render_snapshot().report
    expected = json.loads(EXPECTED.read_text(encoding="utf-8"))
    if actual != expected:
        raise TypedAstProbeFailure(
            "typed-AST inventory snapshot drifted\n"
            f"expected:\n{json.dumps(expected, indent=2, sort_keys=True)}\n"
            f"actual:\n{json.dumps(actual, indent=2, sort_keys=True)}"
        )


def check_compiler_server_isolation() -> None:
    cold_isolation = compile_fixture("isolation")
    port = available_port()
    endpoint = str(port)
    environment = os.environ.copy()
    environment.pop("HAXE_NO_SERVER", None)
    server = subprocess.Popen(
        [development_tool("haxe"), "--wait", endpoint],
        cwd=ROOT,
        env=environment,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True,
    )
    try:
        wait_for_server(server, port, development_tool("haxe"), TypedAstProbeFailure, seconds=SERVER_START_SECONDS)
        rich = compile_fixture("rich", connect=endpoint)
        first_isolation = compile_fixture("isolation", connect=endpoint)
        repeated_isolation = compile_fixture("isolation", connect=endpoint)
        if rich.payload == first_isolation.payload:
            raise TypedAstProbeFailure("server isolation fixtures unexpectedly produced the same inventory")
        if cold_isolation.payload != first_isolation.payload or first_isolation.payload != repeated_isolation.payload:
            raise TypedAstProbeFailure("typed modules or mutable context leaked across compiler-server requests")
        isolation_modules = {
            module.get("path")
            for module in first_isolation.report.get("modules", [])
            if isinstance(module, dict)
        }
        if "FixtureTypes" in isolation_modules:
            raise TypedAstProbeFailure(f"compiler-server module ownership leaked: {sorted(isolation_modules)!r}")
        main_module = next(
            (
                module
                for module in first_isolation.report.get("modules", [])
                if isinstance(module, dict) and module.get("path") == "Main"
            ),
            None,
        )
        if not isinstance(main_module, dict):
            raise TypedAstProbeFailure("compiler-server isolation report omitted Main module")
        isolation_declarations = {
            declaration.get("name")
            for declaration in main_module.get("declarations", [])
            if isinstance(declaration, dict)
        }
        if isolation_declarations != {"Main", "IsolationOnly"}:
            raise TypedAstProbeFailure(
                f"compiler-server secondary declaration ownership drifted: {sorted(isolation_declarations)!r}"
            )
    finally:
        server.terminate()
        try:
            server.wait(timeout=5)
        except subprocess.TimeoutExpired:
            server.kill()
            server.wait(timeout=5)


def compile_successful_incremental_fixture(
    fixture_root: Path,
    *,
    connect: str | None,
    output: Path,
    disable_control_flow_cache: bool = False,
    configuration: IncrementalCompileConfiguration = IncrementalCompileConfiguration(),
) -> CompileResult:
    """Compile one successful fixture so Haxe may commit its frontend cache."""

    command = incremental_fixture_command(
        fixture_root,
        connect=connect,
        output=output,
        configuration=configuration,
    )
    if disable_control_flow_cache:
        command.extend(
            [
                "-D",
                "reflaxe_c_test_disable_control_flow_plan_cache",
                "-D",
                "reflaxe_c_test_disable_body_function_replay_cache",
            ]
        )
    return run_successful_incremental_command(
        command, connect=connect, output=output, fixture_root=fixture_root
    )


def incremental_fixture_command(
    fixture_root: Path,
    *,
    connect: str | None,
    output: Path,
    configuration: IncrementalCompileConfiguration,
) -> list[str]:
    """Return the exact Haxe arguments of one incremental-fixture request.

    Builds and editor diagnostics requests share this list, so a diagnostics
    request runs in the same server context as the build that follows it.
    """

    command = [development_tool("haxe")]
    if connect is not None:
        command.extend(["--connect", connect])
    command.extend(["-cp", str(fixture_root)])
    # Haxe prepends each `-cp` while parsing arguments, so a path listed after
    # the fixture is searched first. Keeping that otherwise surprising order in
    # one helper lets the shadowing test state its intent directly.
    for class_path in configuration.shadowing_class_paths:
        command.extend(["-cp", str(class_path)])
    for early_macro in configuration.early_macros:
        command.extend(["--macro", early_macro])
    command.extend([
        "-lib",
        "reflaxe.c",
        "-D",
        "hxc_runtime_diagnostics=off",
        "-D",
        "reflaxe_c_incremental_input_report",
        "-D",
        "reflaxe_c_constructor_lowering_report",
        "-D",
        "reflaxe_c_control_flow_plan_cache_report",
        "-D",
        "reflaxe_c_body_function_replay_cache_report",
        "-main",
        "Main",
        "--custom-target",
        f"c={output}",
    ])
    for define in configuration.defines:
        command.extend(["-D", define])
    return command


def run_successful_incremental_command(
    command: list[str], *, connect: str | None, output: Path, fixture_root: Path
) -> CompileResult:
    """Run one incremental-fixture build and read its generated tree and reports."""

    environment = os.environ.copy()
    if connect is None:
        environment["HAXE_NO_SERVER"] = "1"
    else:
        environment.pop("HAXE_NO_SERVER", None)
    process = run_bounded_process(
        command,
        cwd=ROOT,
        env=environment,
        check=False,
        capture_output=True,
        text=True,
        timeout=INCREMENTAL_REQUEST_SECONDS,
    )
    if process.returncode != 0:
        raise TypedAstProbeFailure(
            "successful incremental fixture failed\n"
            f"stdout:\n{process.stdout}\nstderr:\n{process.stderr}"
        )
    emitted = [
        path
        for path in output.rglob("*")
        if path.is_file() and path.name != "_GeneratedFiles.json"
    ]
    if not emitted:
        raise TypedAstProbeFailure(
            "successful incremental fixture emitted no C project"
        )
    incremental_payload, incremental_report = parse_report(
        process.stdout,
        INCREMENTAL_REPORT_PREFIX,
        "successful incremental fixture",
    )
    _, constructor_report = parse_report(
        process.stdout,
        CONSTRUCTOR_REPORT_PREFIX,
        "successful incremental HxcIR",
    )
    hxcir = constructor_report.get("hxcir")
    if not isinstance(hxcir, str) or not hxcir:
        raise TypedAstProbeFailure("successful incremental fixture omitted HxcIR")
    _, control_flow_cache_report = parse_report(
        process.stdout,
        CONTROL_FLOW_CACHE_REPORT_PREFIX,
        "successful incremental control-flow cache",
    )
    _, body_function_replay_report = parse_report(
        process.stdout,
        BODY_FUNCTION_REPLAY_REPORT_PREFIX,
        "successful incremental body-function replay cache",
    )
    return CompileResult(
        process,
        "",
        {},
        incremental_payload,
        incremental_report,
        hxcir,
        {
            path.relative_to(output).as_posix(): path.read_bytes()
            for path in sorted(output.rglob("*"))
            if path.is_file() and path.name != "_GeneratedFiles.json"
        },
        control_flow_cache_report,
        body_function_replay_report,
        (fixture_root / "ReplayFeatures.hx").read_text(encoding="utf-8"),
    )


def compile_failed_incremental_fixture(
    fixture_root: Path, *, connect: str | None, output: Path
) -> subprocess.CompletedProcess[str]:
    """Compile one unsupported mutation without accepting stale generated output."""

    command = [development_tool("haxe")]
    if connect is not None:
        command.extend(["--connect", connect])
    command.extend(
        [
            "-cp",
            str(fixture_root),
            "-lib",
            "reflaxe.c",
            "-D",
            "hxc_runtime_diagnostics=off",
            "-main",
            "Main",
            "--custom-target",
            f"c={output}",
        ]
    )
    environment = os.environ.copy()
    if connect is None:
        environment["HAXE_NO_SERVER"] = "1"
    else:
        environment.pop("HAXE_NO_SERVER", None)
    process = run_bounded_process(
        command,
        cwd=ROOT,
        env=environment,
        check=False,
        capture_output=True,
        text=True,
        timeout=60,
    )
    if process.returncode == 0 or "HXC1001" not in process.stderr:
        raise TypedAstProbeFailure(
            "unsupported named-record mutation did not fail with HXC1001\n"
            f"stdout:\n{process.stdout}\nstderr:\n{process.stderr}"
        )
    emitted = [
        path
        for path in output.rglob("*")
        if path.is_file() and path.name != "_GeneratedFiles.json"
    ]
    if emitted:
        raise TypedAstProbeFailure(
            "unsupported named-record mutation emitted production files: "
            + ", ".join(path.relative_to(output).as_posix() for path in emitted)
        )
    return process


def require_hxcir(result: CompileResult, label: str) -> str:
    """Return one successful request's semantic tree with an actionable failure."""

    if not isinstance(result.hxcir, str) or not result.hxcir:
        raise TypedAstProbeFailure(f"{label} omitted HxcIR")
    return result.hxcir


def require_generated_tree(result: CompileResult, label: str) -> dict[str, bytes]:
    """Return one successful request's immutable generated-file snapshot."""

    if not isinstance(result.generated_tree, dict) or not result.generated_tree:
        raise TypedAstProbeFailure(f"{label} omitted its generated project")
    return result.generated_tree


def assert_equivalent_incremental_result(
    expected: CompileResult, actual: CompileResult, label: str
) -> None:
    """Require semantic provenance and generated bytes to match exactly."""

    assert_replay_function_sources(expected, "expected result")
    assert_replay_function_sources(actual, label)
    if require_hxcir(expected, "expected result") != require_hxcir(actual, label):
        raise TypedAstProbeFailure(f"{label} HxcIR differed from its cold oracle")
    if require_generated_tree(
        expected, "expected result"
    ) != require_generated_tree(actual, label):
        raise TypedAstProbeFailure(
            f"{label} generated project differed from its cold oracle"
        )


def assert_replay_function_sources(result: CompileResult, label: str) -> None:
    """Keep declaration anchors broad while expression instructions stay exact."""

    hxcir = require_hxcir(result, label)
    if result.replay_source is None:
        raise TypedAstProbeFailure(f"{label} omitted its authored replay source")
    # Mutations can insert lines before these declarations. Derive the expected
    # positions from the frozen Haxe input, independently of the generated IR.
    lines = [line.strip() for line in result.replay_source.splitlines()]
    declaration_ranges = []
    for description, signature, expression in (
        ("one-expression generic function", "static function identity<T>(value:T):T", "return value;"),
        ("parenthesized binary method", "public function value(delta:Int):Int", "return (offset + delta);"),
    ):
        if lines.count(signature) != 1:
            raise TypedAstProbeFailure(f"{label} lost its unique {description} fixture")
        start_line = lines.index(signature) + 1
        if lines[start_line] != expression:
            raise TypedAstProbeFailure(f"{label} changed its {description} expression fixture")
        declaration_ranges.append((description, start_line, start_line + 1))
    for description, start_line, end_line in declaration_ranges:
        pattern = re.compile(
            rf'^\s+function .* @"ReplayFeatures\.hx":{start_line}:\d+-{end_line}:\d+$',
            re.MULTILINE,
        )
        if pattern.search(hxcir) is None:
            raise TypedAstProbeFailure(
                f"{label} {description} lost its complete declaration source"
            )
    binary_line = declaration_ranges[1][2]
    if re.search(
        rf'binary operation="haxe\.i32\.add".* @"ReplayFeatures\.hx":{binary_line}:\d+-{binary_line}:\d+$',
        hxcir,
        re.MULTILINE,
    ) is None:
        raise TypedAstProbeFailure(
            f"{label} parenthesized binary instruction lost its exact expression source"
        )


def require_control_flow_cache_report(
    result: CompileResult, label: str
) -> dict[str, object]:
    """Return one successful request's fail-closed cache evidence."""

    report = result.control_flow_cache_report
    if not isinstance(report, dict):
        raise TypedAstProbeFailure(
            f"{label} omitted its control-flow plan cache report"
        )
    return report


def assert_control_flow_cache(
    result: CompileResult,
    *,
    label: str,
    enabled: bool,
    hits: int,
    misses: int,
    retained_functions: int,
) -> None:
    """Check exact cache accounting instead of inferring reuse from elapsed time."""

    report = require_control_flow_cache_report(result, label)
    expected = {
        "enabled": enabled,
        "hits": hits,
        "misses": misses,
        "retainedFunctions": retained_functions,
    }
    for field, value in expected.items():
        if report.get(field) != value:
            raise TypedAstProbeFailure(
                f"{label} cache field {field} was {report.get(field)!r}, "
                f"expected {value!r}: {report!r}"
            )
    retained_key_units = report.get("retainedKeyCodeUnits")
    expected_positive_key_size = retained_functions > 0
    if not isinstance(retained_key_units, (int, float)) or (
        expected_positive_key_size and retained_key_units <= 0
    ) or (not expected_positive_key_size and retained_key_units != 0):
        raise TypedAstProbeFailure(
            f"{label} did not report a bounded retained key size: {report!r}"
        )


def control_flow_function_count(result: CompileResult, label: str) -> int:
    """Read the complete successful generation size from its first-request misses."""

    report = require_control_flow_cache_report(result, label)
    misses = report.get("misses")
    retained = report.get("retainedFunctions")
    if (
        report.get("enabled") is not True
        or not isinstance(misses, int)
        or misses <= 0
        or retained != misses
    ):
        raise TypedAstProbeFailure(
            f"{label} was not a complete cold cache generation: {report!r}"
        )
    return misses


def require_body_function_replay_report(
    result: CompileResult, label: str
) -> dict[str, object]:
    """Return one request's exact semantic-function replay accounting."""

    report = result.body_function_replay_report
    if not isinstance(report, dict):
        raise TypedAstProbeFailure(
            f"{label} omitted its body-function replay cache report"
        )
    return report


def assert_body_function_replay(
    result: CompileResult,
    *,
    label: str,
    enabled: bool,
    program_decision: str,
    program_revision_matched: bool,
    hits: int,
    misses: int,
    missing_function_misses: int,
    changed_function_input_misses: int,
    retained_functions: int,
) -> None:
    """Prove which complete HxcIR functions were replayed, rebuilt, and retained."""

    report = require_body_function_replay_report(result, label)
    expected = {
        "enabled": enabled,
        "programDecision": program_decision,
        "programRevisionMatched": program_revision_matched,
        "hits": hits,
        "misses": misses,
        "missingFunctionMisses": missing_function_misses,
        "changedFunctionInputMisses": changed_function_input_misses,
        "retainedFunctions": retained_functions,
    }
    for field, value in expected.items():
        if report.get(field) != value:
            raise TypedAstProbeFailure(
                f"{label} body-function replay field {field} was "
                f"{report.get(field)!r}, expected {value!r}: {report!r}"
            )
    source_plan_hits = report.get("frontendSourcePlanHits")
    source_plan_fallbacks = report.get("frontendSourcePlanFallbacks")
    if (
        not isinstance(source_plan_hits, int)
        or source_plan_hits <= 0
        or not isinstance(source_plan_fallbacks, int)
        or source_plan_fallbacks < 0
    ):
        raise TypedAstProbeFailure(
            f"{label} did not report bounded frontend source-plan reuse: {report!r}"
        )
    if enabled and source_plan_hits + source_plan_fallbacks != hits + misses:
        raise TypedAstProbeFailure(
            f"{label} source-plan accounting did not cover every resolved body: "
            f"{report!r}"
        )
    retained_input_units = report.get("retainedInputCodeUnits")
    retained_revision_units = report.get("retainedProgramRevisionCodeUnits")
    expect_retained_text = retained_functions > 0
    for field, value in (
        ("retainedInputCodeUnits", retained_input_units),
        ("retainedProgramRevisionCodeUnits", retained_revision_units),
    ):
        if not isinstance(value, (int, float)) or (
            expect_retained_text and value <= 0
        ) or (not expect_retained_text and value != 0):
            raise TypedAstProbeFailure(
                f"{label} reported an invalid bounded replay size for {field}: "
                f"{report!r}"
            )


def body_function_count(result: CompileResult, label: str) -> int:
    """Read the complete semantic-function generation size from a cold request."""

    report = require_body_function_replay_report(result, label)
    misses = report.get("misses")
    retained = report.get("retainedFunctions")
    if (
        report.get("enabled") is not True
        or report.get("programDecision") != "no-prior-generation"
        or report.get("programRevisionMatched") is not False
        or not isinstance(misses, int)
        or misses <= 0
        or retained != misses
        or report.get("missingFunctionMisses") != 0
        or report.get("changedFunctionInputMisses") != 0
    ):
        raise TypedAstProbeFailure(
            f"{label} was not a complete cold body-function generation: {report!r}"
        )
    return misses


def assert_worker_record_sources(
    result: CompileResult, expected_fields: dict[str, tuple[int, int, int, int]], label: str
) -> None:
    """Prove record fields point to the typedef, never its object-literal use."""

    hxcir = require_hxcir(result, label)
    module_start = hxcir.find('module "WorkerResult"')
    module_end = hxcir.find('end module "WorkerResult"', module_start)
    if module_start < 0 or module_end < 0:
        raise TypedAstProbeFailure(f"{label} omitted the WorkerResult HxcIR module")
    section = hxcir[module_start:module_end]
    fields: dict[str, tuple[int, int, int, int]] = {}
    pattern = re.compile(
        r'^\s+field "([^"]+)".* @"WorkerResult\.hx":'
        r"(\d+):(\d+)-(\d+):(\d+)$",
        re.MULTILINE,
    )
    for match in pattern.finditer(section):
        fields[match.group(1)] = (
            int(match.group(2)),
            int(match.group(3)),
            int(match.group(4)),
            int(match.group(5)),
        )
    if fields != expected_fields:
        raise TypedAstProbeFailure(
            f"{label} named-record declaration sources drifted: {fields!r}"
        )


def stop_server(server: subprocess.Popen[str]) -> None:
    """Stop exactly the Haxe server process created by this test."""

    server.terminate()
    try:
        server.wait(timeout=SERVER_STOP_SECONDS)
    except subprocess.TimeoutExpired:
        server.kill()
        server.wait(timeout=SERVER_STOP_SECONDS)


def replace_fixture_text(
    fixture_root: Path, relative_path: str, before: str, after: str
) -> None:
    """Apply one exact source mutation without accepting a stale or broad match."""

    path = fixture_root / relative_path
    source = path.read_text(encoding="utf-8")
    if source.count(before) != 1:
        raise TypedAstProbeFailure(
            f"{relative_path} expected one invalidation anchor, found "
            f"{source.count(before)}"
        )
    path.write_text(source.replace(before, after, 1), encoding="utf-8")


def assert_catalog_replay_scope(
    result: CompileResult, case: BackendInvalidationCase
) -> None:
    """Require one mutation to rebuild or reuse exactly its semantic owner."""

    report = require_body_function_replay_report(result, case.label)
    decision = report.get("programDecision")
    hits = report.get("hits")
    misses = report.get("misses")
    retained = report.get("retainedFunctions")
    changed_inputs = report.get("changedFunctionInputMisses")
    if (
        report.get("enabled") is not True
        or decision not in case.allowed_decisions
        or not isinstance(hits, int)
        or not isinstance(misses, int)
        or not isinstance(retained, int)
        or retained <= 0
        or hits + misses != retained
    ):
        raise TypedAstProbeFailure(
            f"{case.label} did not report a complete replay decision: {report!r}"
        )
    if case.program_wide:
        if (
            report.get("programRevisionMatched") is not False
            or hits != 0
            or misses != retained
            or report.get("missingFunctionMisses") != 0
            or changed_inputs != 0
        ):
            raise TypedAstProbeFailure(
                f"{case.label} reused functions across a changed shared program: "
                f"{report!r}"
            )
    elif case.program_wide is False and (
        report.get("programRevisionMatched") is not True
        or misses <= 0
        or not isinstance(changed_inputs, int)
        or changed_inputs <= 0
    ):
        raise TypedAstProbeFailure(
            f"{case.label} did not attribute its precise function-input miss: "
            f"{report!r}"
        )
    elif case.program_wide is None and (
        report.get("programRevisionMatched") is not True
        or hits != retained
        or misses != 0
        or report.get("missingFunctionMisses") != 0
        or changed_inputs != 0
    ):
        raise TypedAstProbeFailure(
            f"{case.label} rebuilt a semantic function owned by an unchanged "
            f"typed body and shared HxcIR program: {report!r}"
        )


def assert_cold_catalog_oracle(result: CompileResult, label: str) -> None:
    """Prove the comparison request constructed every semantic function afresh."""

    report = require_body_function_replay_report(result, f"cold {label}")
    misses = report.get("misses")
    if (
        report.get("enabled") is not True
        or report.get("programDecision") != "no-prior-generation"
        or report.get("programRevisionMatched") is not False
        or not isinstance(misses, int)
        or misses <= 0
        or report.get("hits") != 0
        or report.get("retainedFunctions") != misses
    ):
        raise TypedAstProbeFailure(
            f"cold {label} was not an authoritative fresh generation: {report!r}"
        )


def backend_invalidation_cases(
    shadow_root: Path,
) -> tuple[BackendInvalidationCase, ...]:
    """Return the ordered semantic mutation catalog used by one server process."""

    baseline = IncrementalCompileConfiguration()
    with_define = IncrementalCompileConfiguration(defines=("replay_extra",))
    with_shadow = IncrementalCompileConfiguration(
        defines=("replay_extra",), shadowing_class_paths=(shadow_root,)
    )
    # A project `--macro` line in front of `-lib reflaxe.c` types StableWorker
    # as early as Haxe 5 allows. On Haxe 4 a sibling target could type a module
    # inside an initialization macro, before Reflaxe registered its build hook,
    # and then kept stale output for it. Haxe 5 refuses typing during
    # initialization, so the earliest point is an after-initialization callback
    # (fixture EarlyTyping.hx). Haxe runs every initialization macro, haxe.c's
    # included, before any such callback, so Reflaxe's hook is already in place;
    # this case keeps that ordering covered.
    with_early_typed = IncrementalCompileConfiguration(
        defines=("replay_extra",),
        shadowing_class_paths=(shadow_root,),
        early_macros=('EarlyTyping.type("StableWorker")',),
    )

    def static_initializer(fixture: Path, _: Path) -> None:
        replace_fixture_text(
            fixture,
            "Main.hx",
            "public static var startupOffset:Int = 0;",
            "public static var startupOffset:Int = 1;",
        )

    def class_hierarchy(fixture: Path, _: Path) -> None:
        replace_fixture_text(
            fixture,
            "ReplayFeatures.hx",
            """/** Concrete override selected through the base-typed local in `score`. */
private class ReplayLeaf extends ReplayBase {
""",
            """/** Intermediate override that changes the reachable dispatch hierarchy. */
private class ReplayMiddle extends ReplayBase {
\t/** Add two before the concrete leaf refines the result. */
\tpublic override function value(delta:Int):Int
\t\treturn super.value(delta) + 2;
}

/** Concrete override selected through the base-typed local in `score`. */
private class ReplayLeaf extends ReplayMiddle {
""",
        )
        replace_fixture_text(
            fixture,
            "ReplayFeatures.hx",
            "return super.value(delta) + 10;",
            "return super.value(delta) + 8;",
        )

    def generic_specialization(fixture: Path, _: Path) -> None:
        replace_fixture_text(
            fixture,
            "ReplayFeatures.hx",
            """\t\tfinal worker:ReplayBase = new ReplayLeaf(seed);
\t\tReplayNative.magnitude(ReplayNative.zero);
\t\treturn switch identity(ReplayValue(worker.value(1))) {
\t\t\tcase ReplayValue(value): value + variant + ReplayDependency.value() + ReplayMacro.value();
""",
            """\t\tfinal worker:ReplayBase = new ReplayLeaf(seed);
\t\tfinal enabled = identity(true);
\t\tReplayNative.magnitude(ReplayNative.zero);
\t\treturn switch identity(ReplayValue(worker.value(1))) {
\t\t\tcase ReplayValue(value): value + (enabled ? 0 : 1) + variant + ReplayDependency.value() + ReplayMacro.value();
""",
        )

    def runtime_feature(fixture: Path, _: Path) -> None:
        replace_fixture_text(
            fixture,
            "ReplayFeatures.hx",
            """\t\tfinal enabled = identity(true);
\t\tReplayNative.magnitude(ReplayNative.zero);
\t\treturn switch identity(ReplayValue(worker.value(1))) {
""",
            """\t\tfinal enabled = identity(true);
\t\tfinal samples = [worker.value(1)];
\t\tReplayNative.magnitude(ReplayNative.zero);
\t\treturn switch identity(ReplayValue(samples[0])) {
""",
        )

    def binding_metadata(fixture: Path, _: Path) -> None:
        replace_fixture_text(
            fixture,
            "ReplayNative.hx",
            '@:c.name("abs")',
            '@:c.name("labs")',
        )

    def define_signature(_: Path, __: Path) -> None:
        # The configuration itself is the mutation. Its conditional is already
        # reachable in ReplayFeatures, so generated semantics must change.
        return

    def classpath_shadow(_: Path, shadow: Path) -> None:
        shadow.mkdir(parents=True, exist_ok=True)
        (shadow / "ReplayDependency.hx").write_text(
            """/**
\tShadows the fixture dependency only for the classpath invalidation case.
**/
class ReplayDependency {
\t/** Distinguish the selected earlier classpath in generated semantics. */
\tpublic static function value():Int
\t\treturn 1;
}
""",
            encoding="utf-8",
        )

    def renamed_module(fixture: Path, _: Path) -> None:
        original = fixture / "ReplayDependency.hx"
        renamed = fixture / "RenamedReplayDependency.hx"
        if not original.is_file() or renamed.exists():
            raise TypedAstProbeFailure(
                "module-rename case did not find one unambiguous source owner"
            )
        source = original.read_text(encoding="utf-8").replace(
            "class ReplayDependency", "class RenamedReplayDependency", 1
        )
        renamed.write_text(source, encoding="utf-8")
        original.unlink()
        replace_fixture_text(
            fixture,
            "ReplayFeatures.hx",
            "ReplayDependency.value()",
            "RenamedReplayDependency.value()",
        )

    def macro_dependency(fixture: Path, _: Path) -> None:
        replace_fixture_text(
            fixture,
            "replay-macro-value.txt",
            "0\n",
            "2\n",
        )

    return (
        BackendInvalidationCase(
            "static-initializer edit",
            static_initializer,
            baseline,
            ("matched",),
            False,
            True,
            False,
        ),
        BackendInvalidationCase(
            "class hierarchy and dispatch edit",
            class_hierarchy,
            baseline,
            ("program-changed",),
            True,
            True,
            False,
        ),
        BackendInvalidationCase(
            "generic specialization edit",
            generic_specialization,
            baseline,
            ("program-changed",),
            True,
            True,
            False,
        ),
        BackendInvalidationCase(
            "runtime feature edit",
            runtime_feature,
            baseline,
            ("program-changed",),
            True,
            True,
            False,
        ),
        BackendInvalidationCase(
            "typed C binding metadata edit",
            binding_metadata,
            baseline,
            ("matched",),
            None,
            False,
            False,
        ),
        BackendInvalidationCase(
            "define signature edit",
            define_signature,
            with_define,
            ("no-prior-generation",),
            True,
            True,
            False,
            verify_warm=require_cold_after_define_change,
        ),
        BackendInvalidationCase(
            "classpath shadow edit",
            classpath_shadow,
            with_shadow,
            ("no-prior-generation",),
            True,
            True,
            True,
        ),
        BackendInvalidationCase(
            "removed and renamed module edit",
            renamed_module,
            with_shadow,
            ("no-prior-generation",),
            True,
            True,
            True,
        ),
        BackendInvalidationCase(
            "declared macro dependency edit",
            macro_dependency,
            with_shadow,
            ("matched",),
            False,
            True,
            False,
        ),
        BackendInvalidationCase(
            "edit typed by an editor diagnostics request before the build",
            stable_worker_edit("6", "7"),
            with_shadow,
            ("matched",),
            False,
            True,
            False,
            before_build=request_incremental_diagnostics,
            verify_warm=require_token_catches_cached_retyping("StableWorker"),
        ),
        # The added `--macro` line changes no compiled semantics, so haxe.c may
        # keep replaying every function except the edited one.
        BackendInvalidationCase(
            "early-typed module configuration",
            stable_worker_edit("7", "8"),
            with_early_typed,
            ("matched",),
            False,
            True,
            False,
        ),
        BackendInvalidationCase(
            "early-typed module edit",
            stable_worker_edit("8", "9"),
            with_early_typed,
            ("matched",),
            False,
            True,
            False,
            verify_warm=require_rebuilt("StableWorker"),
        ),
        BackendInvalidationCase(
            "macro companion with copied metadata added",
            add_copied_metadata_modules,
            with_early_typed,
            ("program-changed",),
            True,
            True,
            False,
        ),
        # The companion is defined again with a new body; the shared program
        # is unchanged, so only that changed function may miss.
        BackendInvalidationCase(
            "edit of a host whose macro companion copies metadata",
            copied_metadata_host_edit,
            with_early_typed,
            ("matched",),
            False,
            True,
            False,
            exact_misses=1,
            verify_warm=require_rebuilt("HostCompanion"),
        ),
        BackendInvalidationCase(
            "generic function with an existing instance added",
            add_generic_tag_module,
            with_early_typed,
            ("program-changed",),
            True,
            True,
            False,
        ),
        # The set of instances is unchanged, so the shared program matches and
        # only the existing `tagged<Int>` instance may miss.
        BackendInvalidationCase(
            "edit of a generic function whose instance already exists",
            generic_tag_body_edit,
            with_early_typed,
            ("matched",),
            False,
            True,
            False,
            exact_misses=1,
            verify_warm=require_rebuilt("GenericTag"),
        ),
        # Dropping a module's last use must delete its generated files on a
        # warm request, as a fresh build never writes them; adding it back must
        # write them again (haxe_c-wlap.34).
        BackendInvalidationCase(
            "module added for the drop-and-restore cases",
            add_extra_worker,
            with_early_typed,
            ("program-changed",),
            True,
            True,
            False,
            verify_warm=require_extra_worker_output(True),
        ),
        # StableWorker restored from the cache shows that Reflaxe's warm
        # "cached rebuild" path ran, the path that used to skip deletion.
        BackendInvalidationCase(
            "module dropped from the program while its source stays",
            drop_extra_worker_call,
            with_early_typed,
            ("program-changed",),
            True,
            True,
            False,
            verify_warm=all_verified(
                require_frontend_reused("StableWorker"),
                require_extra_worker_output(False),
            ),
        ),
        BackendInvalidationCase(
            "dropped module used again",
            restore_extra_worker_call,
            with_early_typed,
            ("program-changed",),
            True,
            True,
            False,
            verify_warm=all_verified(
                require_frontend_reused("StableWorker"),
                require_extra_worker_output(True),
            ),
        ),
        BackendInvalidationCase(
            "hand-edited generated file",
            unchanged_source,
            with_early_typed,
            ("matched",),
            None,
            False,
            False,
            mutate_output=tamper_generated_source,
            changes_generated_project=False,
        ),
        BackendInvalidationCase(
            "deleted generated file",
            unchanged_source,
            with_early_typed,
            ("matched",),
            None,
            False,
            False,
            mutate_output=delete_generated_source,
            changes_generated_project=False,
        ),
    )


def require_frontend_reused(class_path: str) -> Callable[[CompileResult, Path], None]:
    """Require Haxe to have restored `class_path` from its server cache.

    After an editor diagnostics request has typed the edited module, the build
    finds it already in the cache. Without this check the case could pass as
    an ordinary edit while never creating the hazard it names.
    """

    def verify(result: CompileResult, _: Path) -> None:
        reused = text_array(
            result.incremental_report,
            "frontendReusedClassDeclarations",
            label="warm incremental input report",
        )
        if class_path not in reused:
            raise TypedAstProbeFailure(
                f"{class_path} was not restored from the server cache: {reused!r}"
            )

    return verify


def all_verified(
    *verifiers: Callable[[CompileResult, Path], None],
) -> Callable[[CompileResult, Path], None]:
    """Run several warm-result checks in order."""

    def verify(result: CompileResult, output: Path) -> None:
        for verifier in verifiers:
            verifier(result, output)

    return verify


EXTRA_WORKER_OUTPUTS = ("include/hxc/modules/ExtraWorker.h", "src/modules/ExtraWorker.c")


def require_extra_worker_output(present: bool) -> Callable[[CompileResult, Path], None]:
    """Check ExtraWorker's generated files and the warm ownership metadata.

    The drop-and-restore cases are meaningful only if the module really owns
    generated files, and only on Reflaxe's warm path; `wasCached: false` shows
    that haxe.c declared its output complete (haxe_c-wlap.34).
    """

    def verify(result: CompileResult, output: Path) -> None:
        tree = require_generated_tree(result, "warm drop-and-restore request")
        for relative in EXTRA_WORKER_OUTPUTS:
            if (relative in tree) is not present:
                state = "missing" if present else "still present"
                raise TypedAstProbeFailure(f"ExtraWorker output {relative} is {state}")
        manifest = json.loads((output / "_GeneratedFiles.json").read_text(encoding="utf-8"))
        if manifest.get("wasCached") is not False:
            raise TypedAstProbeFailure(
                f"warm ownership metadata reported wasCached={manifest.get('wasCached')!r}"
            )

    return verify


def require_token_catches_cached_retyping(
    class_path: str,
) -> Callable[[CompileResult, Path], None]:
    """Show both signals for a module that an unpublished request typed.

    An editor diagnostics request, or a build that failed after typing, typed
    `class_path` without publishing output. Haxe restored the module from its
    cache in this build, so Reflaxe's build hook did not see it again (proof
    that the hazard was set up). The typed-since-publication token still
    reports it, because its request never published (haxe_c-wlap.8).
    """

    def verify(result: CompileResult, _: Path) -> None:
        require_server_mode(result, "server-partial")
        label = "warm incremental input report"
        hooked = text_array(result.incremental_report, "haxeRebuiltClassPaths", label=label)
        rebuilt = text_array(result.incremental_report, "rebuiltClassDeclarations", label=label)
        if class_path in hooked:
            raise TypedAstProbeFailure(
                f"the diagnostics request did not leave {class_path} in Haxe's cache: {hooked!r}"
            )
        if class_path not in rebuilt:
            raise TypedAstProbeFailure(
                f"the typed-since-publication token missed {class_path}: {rebuilt!r}"
            )

    return verify


def require_server_mode(result: CompileResult, mode: str) -> None:
    """Require the incremental report's mode, so a check cannot pass vacuously.

    In `cold-complete` mode every class is reported rebuilt and the build-hook
    list is empty, so token checks would pass without consulting the token.
    """

    actual = result.incremental_report.get("mode")
    if actual != mode:
        raise TypedAstProbeFailure(f"incremental report mode was {actual!r}, expected {mode!r}")


def require_cold_after_define_change(result: CompileResult, _: Path) -> None:
    """A define change resets Reflaxe's persistent macro state.

    Haxe gives the macro context a new signature, so Reflaxe's published-token
    record starts afresh: the report is `cold-complete` and no class is reused.
    The token is not consulted here; this proves the safe reset instead.
    """

    require_server_mode(result, "cold-complete")
    reused = text_array(
        result.incremental_report,
        "frontendReusedClassDeclarations",
        label="warm incremental input report",
    )
    if reused:
        raise TypedAstProbeFailure(f"classes reused across a define change: {reused!r}")


def require_rebuilt(class_path: str) -> Callable[[CompileResult, Path], None]:
    """Require Haxe to report `class_path` as typed again in this request."""

    def verify(result: CompileResult, _: Path) -> None:
        require_server_mode(result, "server-partial")
        rebuilt = text_array(
            result.incremental_report,
            "rebuiltClassDeclarations",
            label="warm incremental input report",
        )
        if class_path not in rebuilt:
            raise TypedAstProbeFailure(
                f"{class_path} was not reported as typed again: {rebuilt!r}"
            )

    return verify


# A build macro on CopiedHost defines HostCompanion, copying every metadata
# entry of CopiedBase and returning a number read from CopiedHost's metadata.
# This mirrors a sibling target's case, where the copied entries carried that
# target's "typed in this request" mark from a cached type. The fixtures use compile-time
# `@:` metadata only: plain `@name` metadata is kept at run time as a Dynamic
# `__meta__` field, which haxe.c does not lower. Editing CopiedHost must rebuild the
# companion even though its metadata comes from an unchanged, cached type. A
# sibling target once kept the stale companion in exactly this shape.
# Modules that catalog mutations copy into the editable fixture. They live in
# their own directory so the shared incremental fixture used by other
# typed-AST checks stays unchanged.
FIXTURE_ADDITIONS = FIXTURES / "incremental_additions"
COPIED_METADATA_FILES = ("CopiedBase.hx", "CopiedHost.hx", "CopiedGen.hx")

MAIN_CALL_ANCHOR = "\t\tfinal result = ChangedWorker.snapshot();\n"


def add_main_call(fixture: Path, statement: str) -> None:
    replace_fixture_text(
        fixture, "Main.hx", MAIN_CALL_ANCHOR, MAIN_CALL_ANCHOR + statement
    )


def add_copied_metadata_modules(fixture: Path, _: Path) -> None:
    """Add the host, its macro, and the base whose metadata the companion copies."""

    for name in COPIED_METADATA_FILES:
        shutil.copyfile(FIXTURE_ADDITIONS / name, fixture / name)
    add_main_call(
        fixture, '\t\tif (CopiedHost.value() < 0)\n\t\t\tSys.println("copied metadata");\n'
    )


def copied_metadata_host_edit(fixture: Path, _: Path) -> None:
    replace_fixture_text(fixture, "CopiedHost.hx", "@:hostLabel(3)", "@:hostLabel(4)")


def add_generic_tag_module(fixture: Path, _: Path) -> None:
    shutil.copyfile(FIXTURE_ADDITIONS / "GenericTag.hx", fixture / "GenericTag.hx")
    add_main_call(
        fixture, '\t\tif (GenericTag.tagged(0) < 0)\n\t\t\tSys.println("generic tag");\n'
    )


EXTRA_WORKER_CALL = '\t\tif (ExtraWorker.value() < 0)\n\t\t\tSys.println("extra worker");\n'


def add_extra_worker(fixture: Path, _: Path) -> None:
    shutil.copyfile(FIXTURE_ADDITIONS / "ExtraWorker.hx", fixture / "ExtraWorker.hx")
    add_main_call(fixture, EXTRA_WORKER_CALL)


def drop_extra_worker_call(fixture: Path, _: Path) -> None:
    """Remove the only use of ExtraWorker; its source file stays on disk."""

    replace_fixture_text(
        fixture, "Main.hx", MAIN_CALL_ANCHOR + EXTRA_WORKER_CALL, MAIN_CALL_ANCHOR
    )


def restore_extra_worker_call(fixture: Path, _: Path) -> None:
    add_main_call(fixture, EXTRA_WORKER_CALL)


def generic_tag_body_edit(fixture: Path, _: Path) -> None:
    replace_fixture_text(fixture, "GenericTag.hx", "\t\treturn 1;\n", "\t\treturn 2;\n")


def stable_worker_edit(before: str, after: str) -> Callable[[Path, Path], None]:
    """Return a mutation that changes StableWorker's returned constant."""

    def mutate(fixture: Path, _: Path) -> None:
        replace_fixture_text(
            fixture, "StableWorker.hx", f"return {before};", f"return {after};"
        )

    return mutate


def unchanged_source(_: Path, __: Path) -> None:
    """Leave every source file alone; the case's hazard is in the output tree."""


def first_generated_source(output: Path) -> Path:
    sources = sorted((output / "src").rglob("*.c"))
    if not sources:
        raise TypedAstProbeFailure("warm output has no generated C source to disturb")
    return sources[0]


def tamper_generated_source(output: Path) -> None:
    """Append a hand edit to one generated file; the warm build must restore it."""

    target = first_generated_source(output)
    target.write_bytes(target.read_bytes() + b"/* hand edit */\n")


def delete_generated_source(output: Path) -> None:
    """Delete one generated file; the warm build must write it again."""

    first_generated_source(output).unlink()


def output_snapshot(output: Path) -> dict[str, bytes]:
    """Return every file below the output root, the ownership manifest included."""

    return {
        path.relative_to(output).as_posix(): path.read_bytes()
        for path in sorted(output.rglob("*"))
        if path.is_file()
    }


def run_incremental_request(command: list[str]) -> subprocess.CompletedProcess[str]:
    """Run one request against the warm server without raising on failure."""

    environment = os.environ.copy()
    environment.pop("HAXE_NO_SERVER", None)
    return run_bounded_process(
        command,
        cwd=ROOT,
        env=environment,
        check=False,
        capture_output=True,
        text=True,
        timeout=60,
    )


def ownership_files(output: Path) -> list[str]:
    """Return the sorted file list of one output root's ownership manifest."""

    manifest = json.loads((output / "_GeneratedFiles.json").read_text(encoding="utf-8"))
    files = manifest.get("filesGenerated")
    if not isinstance(files, list) or not all(isinstance(item, str) for item in files):
        raise TypedAstProbeFailure(f"ownership manifest in {output.name} has no file list")
    return sorted(files)


def request_incremental_diagnostics(
    endpoint: str,
    fixture: Path,
    output: Path,
    configuration: IncrementalCompileConfiguration,
) -> None:
    """Send the warm server an editor diagnostics request for the edited module.

    The request uses the build's exact arguments, so it types StableWorker in
    the same server context, without generating C. It must write nothing, and
    the build that follows must still include the edit.
    """

    before = output_snapshot(output)
    command = incremental_fixture_command(
        fixture, connect=endpoint, output=output, configuration=configuration
    )
    # The JSON-RPC form is what editors send. Unlike the older
    # `--display file@0@diagnostics` form, it lets Haxe keep the modules it
    # typed in the server cache, which is the hazard this case needs.
    request = {
        "jsonrpc": "2.0",
        "id": 1,
        "method": "display/diagnostics",
        "params": {"file": os.path.realpath(fixture / "StableWorker.hx")},
    }
    command.extend(["--display", json.dumps(request)])
    process = run_incremental_request(command)
    if process.returncode != 0:
        raise TypedAstProbeFailure(
            "editor diagnostics request failed\n"
            f"stdout:\n{process.stdout}\nstderr:\n{process.stderr}"
        )
    try:
        response = json.loads(process.stderr.strip() or process.stdout.strip())
    except json.JSONDecodeError as error:
        raise TypedAstProbeFailure(
            f"editor diagnostics response is not JSON: {error}\n"
            f"stdout:\n{process.stdout}\nstderr:\n{process.stderr}"
        ) from error
    if not isinstance(response, dict) or "error" in response or "result" not in response:
        raise TypedAstProbeFailure(f"editor diagnostics request did not succeed: {response!r}")
    if output_snapshot(output) != before:
        raise TypedAstProbeFailure("editor diagnostics request wrote to the output root")


def check_backend_invalidation_catalog() -> None:
    """Compare every warm semantic mutation with a fresh-process generated tree."""

    with tempfile.TemporaryDirectory(
        prefix="hxc-backend-invalidation-"
    ) as temporary:
        root = Path(temporary)
        editable = root / "incremental"
        shadow = root / "shadow"
        output = root / "warm-generated"
        shutil.copytree(FIXTURES / "incremental", editable)
        environment = os.environ.copy()
        environment.pop("HAXE_NO_SERVER", None)

        def launch_server() -> tuple[subprocess.Popen[str], str]:
            port = available_port()
            endpoint = str(port)
            process = subprocess.Popen(
                [development_tool("haxe"), "--wait", endpoint],
                cwd=ROOT,
                env=environment,
                stdout=subprocess.PIPE,
                stderr=subprocess.PIPE,
                text=True,
            )
            try:
                wait_for_server(process, port, development_tool("haxe"), TypedAstProbeFailure, seconds=SERVER_START_SECONDS)
            except BaseException:
                stop_server(process)
                raise
            return process, endpoint

        server, endpoint = launch_server()
        try:
            previous = compile_successful_incremental_fixture(
                editable, connect=endpoint, output=output
            )
            cases = backend_invalidation_cases(shadow)
            for index, case in enumerate(cases, start=1):
                case.mutate(editable, shadow)
                if case.requires_server_restart:
                    # The pinned preview can retain a module resolved from an old
                    # classpath, or keep a removed module after a rename. The
                    # developer-tool owner therefore treats classpath order and
                    # module path-set changes like a compiler change: stop the
                    # exact owned server before asking haxe.c to build.
                    stop_server(server)
                    server, endpoint = launch_server()
                if case.mutate_output is not None:
                    case.mutate_output(output)
                if case.before_build is not None:
                    case.before_build(endpoint, editable, output, case.configuration)
                # Both requests read the same frozen fixture and write isolated
                # output roots. Running this one warm/cold pair concurrently
                # shortens the matrix without reordering its mutations or sharing
                # compiler-process state.
                with concurrent.futures.ThreadPoolExecutor(
                    max_workers=2
                ) as executor:
                    warm_future = executor.submit(
                        compile_successful_incremental_fixture,
                        editable,
                        connect=endpoint,
                        output=output,
                        configuration=case.configuration,
                    )
                    cold_future = executor.submit(
                        compile_successful_incremental_fixture,
                        editable,
                        connect=None,
                        output=root / f"cold-{index}",
                        configuration=case.configuration,
                    )
                    warm = warm_future.result()
                    cold = cold_future.result()
                assert_cold_catalog_oracle(cold, case.label)
                assert_equivalent_incremental_result(cold, warm, case.label)
                if ownership_files(output) != ownership_files(root / f"cold-{index}"):
                    raise TypedAstProbeFailure(
                        f"{case.label} ownership manifest differed from its cold oracle"
                    )
                if case.verify_warm is not None:
                    case.verify_warm(warm, output)
                if case.exact_misses is not None:
                    replay = require_body_function_replay_report(warm, case.label)
                    if (
                        replay.get("misses") != case.exact_misses
                        or replay.get("changedFunctionInputMisses") != case.exact_misses
                    ):
                        raise TypedAstProbeFailure(
                            f"{case.label} expected exactly {case.exact_misses} "
                            f"changed-function miss(es): {replay!r}"
                        )
                assert_catalog_replay_scope(warm, case)
                hxcir_changed = require_hxcir(
                    previous, "prior catalog request"
                ) != require_hxcir(warm, case.label)
                if hxcir_changed is not case.hxcir_changes:
                    raise TypedAstProbeFailure(
                        f"{case.label} HxcIR change state was {hxcir_changed}, "
                        f"expected {case.hxcir_changes}"
                    )
                tree_changed = require_generated_tree(
                    previous, "prior catalog request"
                ) != require_generated_tree(warm, case.label)
                if tree_changed is not case.changes_generated_project:
                    raise TypedAstProbeFailure(
                        f"{case.label} generated-project change state was "
                        f"{tree_changed}, expected {case.changes_generated_project}"
                    )
                previous = warm
            check_corrupt_ownership_refusal(
                editable, endpoint, output, cases[-1].configuration, previous
            )
            check_failed_request_token(
                editable, endpoint, output, root, cases[-1].configuration
            )
        finally:
            stop_server(server)


def check_corrupt_ownership_refusal(
    fixture: Path,
    endpoint: str,
    output: Path,
    configuration: IncrementalCompileConfiguration,
    previous: CompileResult,
) -> None:
    """A corrupt ownership manifest must stop the warm build before it writes.

    The writer cannot tell which files it owns, so overwriting or deleting
    anything would be a guess. After the manifest is restored, the next warm
    build must succeed again.
    """

    manifest_path = output / "_GeneratedFiles.json"
    saved = manifest_path.read_bytes()
    manifest_path.write_text("{not json", encoding="utf-8")
    before = output_snapshot(output)
    command = incremental_fixture_command(
        fixture,
        connect=endpoint,
        output=output,
        configuration=configuration,
    )
    process = run_incremental_request(command)
    if process.returncode == 0:
        raise TypedAstProbeFailure("warm build accepted a corrupt ownership manifest")
    # The message, not the diagnostic number: haxe_c-lxi.7 moves this report
    # out of the internal-compiler-error family.
    if (
        "_GeneratedFiles.json" not in process.stderr
        or "not valid schema-1 JSON" not in process.stderr
    ):
        raise TypedAstProbeFailure(
            "corrupt ownership manifest failed for an unnamed reason\n"
            f"stderr:\n{process.stderr}"
        )
    if output_snapshot(output) != before:
        raise TypedAstProbeFailure("warm build wrote output despite a corrupt ownership manifest")
    manifest_path.write_bytes(saved)
    # The failed request must not have poisoned the server caches: the next
    # build replays every function and writes the previous bytes again.
    recovered = compile_successful_incremental_fixture(
        fixture, connect=endpoint, output=output, configuration=configuration
    )
    assert_equivalent_incremental_result(previous, recovered, "recovery after corrupt manifest")
    report = require_body_function_replay_report(recovered, "recovery after corrupt manifest")
    retained = report.get("retainedFunctions")
    if (
        report.get("enabled") is not True
        or report.get("programDecision") != "matched"
        or not isinstance(retained, int)
        or retained <= 0
        or report.get("misses") != 0
        or report.get("hits") != retained
    ):
        raise TypedAstProbeFailure(
            f"recovery after corrupt manifest did not replay every function: {report!r}"
        )


def check_failed_request_token(
    fixture: Path,
    endpoint: str,
    output: Path,
    root: Path,
    configuration: IncrementalCompileConfiguration,
) -> None:
    """A module typed by a request that failed after typing still counts as new.

    The request edits StableWorker and then fails in output (a corrupt
    ownership manifest), so Haxe typed the edit but nothing was published.
    The next build has no further edit: Haxe restores StableWorker from its
    cache and Reflaxe's build hook does not see it, but its token was never
    published, so it must be reported as rebuilt, and the output must equal a
    fresh build (haxe_c-wlap.8).
    """

    stable_worker_edit("9", "11")(fixture, fixture)
    manifest_path = output / "_GeneratedFiles.json"
    saved = manifest_path.read_bytes()
    manifest_path.write_text("{not json", encoding="utf-8")
    failed = run_incremental_request(
        incremental_fixture_command(
            fixture, connect=endpoint, output=output, configuration=configuration
        )
    )
    if failed.returncode == 0 or "not valid schema-1 JSON" not in failed.stderr:
        raise TypedAstProbeFailure(
            "failed-request setup did not fail in output as intended\n"
            f"stderr:\n{failed.stderr}"
        )
    manifest_path.write_bytes(saved)
    warm = compile_successful_incremental_fixture(
        fixture, connect=endpoint, output=output, configuration=configuration
    )
    cold = compile_successful_incremental_fixture(
        fixture,
        connect=None,
        output=root / "cold-after-failed-request",
        configuration=configuration,
    )
    assert_equivalent_incremental_result(cold, warm, "build after a failed request")
    require_token_catches_cached_retyping("StableWorker")(warm, output)


def check_compiler_server_rebuild_inventory() -> None:
    """Prove frontend invalidation and exact named-record provenance together."""

    all_classes = {
        "ChangedWorker",
        "Main",
        "StableWorker",
        "_WorkerResult.WorkerResult_Fields_",
    }
    with tempfile.TemporaryDirectory(prefix="hxc-typed-ast-edit-") as temporary:
        editable = Path(temporary) / "incremental"
        shutil.copytree(FIXTURES / "incremental", editable)
        output = Path(temporary) / "generated"
        port = available_port()
        endpoint = str(port)
        environment = os.environ.copy()
        environment.pop("HAXE_NO_SERVER", None)
        server = subprocess.Popen(
            [development_tool("haxe"), "--wait", endpoint],
            cwd=ROOT,
            env=environment,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
        )
        try:
            wait_for_server(server, port, development_tool("haxe"), TypedAstProbeFailure, seconds=SERVER_START_SECONDS)
            prime = compile_successful_incremental_fixture(
                editable, connect=endpoint, output=output
            )
            unchanged = compile_successful_incremental_fixture(
                editable, connect=endpoint, output=output
            )
            function_count = control_flow_function_count(prime, "server prime")
            replay_function_count = body_function_count(prime, "server prime")
            assert_body_function_replay(
                prime,
                label="server prime",
                enabled=True,
                program_decision="no-prior-generation",
                program_revision_matched=False,
                hits=0,
                misses=replay_function_count,
                missing_function_misses=0,
                changed_function_input_misses=0,
                retained_functions=replay_function_count,
            )
            assert_control_flow_cache(
                unchanged,
                label="unchanged warm request",
                enabled=True,
                hits=function_count,
                misses=0,
                retained_functions=function_count,
            )
            assert_body_function_replay(
                unchanged,
                label="unchanged warm request",
                enabled=True,
                program_decision="matched",
                program_revision_matched=True,
                hits=replay_function_count,
                misses=0,
                missing_function_misses=0,
                changed_function_input_misses=0,
                retained_functions=replay_function_count,
            )
            source = editable / "WorkerResult.hx"
            original = source.read_text(encoding="utf-8")
            changed = original.replace("changed: 4,", "changed: 5,", 1)
            if changed == original:
                raise TypedAstProbeFailure(
                    "incremental fixture edit anchor was not found"
                )
            source.write_text(changed, encoding="utf-8")
            edited = compile_successful_incremental_fixture(
                editable, connect=endpoint, output=output
            )
            edited_cold = compile_successful_incremental_fixture(
                editable,
                connect=None,
                output=Path(temporary) / "edited-cold",
            )
            assert_control_flow_cache(
                edited,
                label="implementation edit",
                enabled=True,
                hits=function_count - 1,
                misses=1,
                retained_functions=function_count,
            )
            assert_control_flow_cache(
                edited_cold,
                label="cold implementation edit",
                enabled=True,
                hits=0,
                misses=function_count,
                retained_functions=function_count,
            )
            assert_body_function_replay(
                edited,
                label="implementation edit",
                enabled=True,
                program_decision="matched",
                program_revision_matched=True,
                hits=replay_function_count - 1,
                misses=1,
                missing_function_misses=0,
                changed_function_input_misses=1,
                retained_functions=replay_function_count,
            )
            assert_body_function_replay(
                edited_cold,
                label="cold implementation edit",
                enabled=True,
                program_decision="no-prior-generation",
                program_revision_matched=False,
                hits=0,
                misses=replay_function_count,
                missing_function_misses=0,
                changed_function_input_misses=0,
                retained_functions=replay_function_count,
            )

            assert_incremental_report(
                prime.incremental_report,
                mode="cold-complete",
                required_rebuilt=all_classes,
                required_reused=set(),
                forbidden_rebuilt=set(),
                forbidden_reused=all_classes,
                require_empty_reused=True,
                required_non_classes=set(),
            )
            assert_incremental_report(
                unchanged.incremental_report,
                mode="server-partial",
                required_rebuilt=set(),
                required_reused=all_classes,
                forbidden_rebuilt=all_classes,
                forbidden_reused=set(),
                required_non_classes=set(),
            )
            # The edit changes one function body in WorkerResult's module.
            # Haxe's server retypes that module and every module that depends
            # on it, directly or through another module: ChangedWorker imports
            # it, and Main uses ChangedWorker. Nothing else may be retyped.
            edited_dependents = {
                "ChangedWorker",
                "Main",
                "_WorkerResult.WorkerResult_Fields_",
            }
            assert_incremental_report(
                edited.incremental_report,
                mode="server-partial",
                required_rebuilt=edited_dependents,
                required_reused={"StableWorker"},
                forbidden_rebuilt={"StableWorker"},
                forbidden_reused=edited_dependents,
                required_non_classes=set(),
                exact_rebuilt=edited_dependents,
            )
            if unchanged.incremental_payload == edited.incremental_payload:
                raise TypedAstProbeFailure(
                    "the edited request unexpectedly kept the same rebuild evidence"
                )
            original_fields = {
                "changed": (12, 2, 12, 20),
                "stable": (15, 2, 15, 19),
            }
            assert_worker_record_sources(prime, original_fields, "server prime")
            assert_worker_record_sources(
                unchanged, original_fields, "unchanged warm request"
            )
            assert_equivalent_incremental_result(
                prime, unchanged, "unchanged warm request"
            )
            assert_worker_record_sources(
                edited, original_fields, "implementation edit"
            )
            assert_equivalent_incremental_result(
                edited_cold, edited, "implementation edit"
            )

            main_source = editable / "Main.hx"
            original_main = main_source.read_text(encoding="utf-8")
            public_record = (
                original.replace("final stable:Int;", "final steady:Int;", 1)
                .replace("stable: StableWorker.value()", "steady: StableWorker.value()", 1)
            )
            public_main = original_main.replace(
                "result.changed + result.stable",
                "result.changed + result.steady",
                1,
            )
            if public_record == original or public_main == original_main:
                raise TypedAstProbeFailure(
                    "public typedef edit anchors were not found"
                )
            source.write_text(public_record, encoding="utf-8")
            main_source.write_text(public_main, encoding="utf-8")
            public_edit = compile_successful_incremental_fixture(
                editable, connect=endpoint, output=output
            )
            public_cold = compile_successful_incremental_fixture(
                editable,
                connect=None,
                output=Path(temporary) / "public-cold",
            )
            assert_worker_record_sources(
                public_edit,
                {
                    "changed": (12, 2, 12, 20),
                    "steady": (15, 2, 15, 19),
                },
                "public typedef edit",
            )
            assert_equivalent_incremental_result(
                public_cold, public_edit, "public typedef edit"
            )
            public_report = require_control_flow_cache_report(
                public_edit, "public typedef edit"
            )
            public_hits = public_report.get("hits")
            public_misses = public_report.get("misses")
            if (
                not isinstance(public_hits, int)
                or not isinstance(public_misses, int)
                or public_misses <= 0
                or public_hits + public_misses != function_count
            ):
                raise TypedAstProbeFailure(
                    "public typedef edit did not conservatively invalidate its "
                    f"changed semantic functions: {public_report!r}"
                )
            assert_body_function_replay(
                public_edit,
                label="public typedef edit",
                enabled=True,
                program_decision="program-changed",
                program_revision_matched=False,
                hits=0,
                misses=replay_function_count,
                missing_function_misses=0,
                changed_function_input_misses=0,
                retained_functions=replay_function_count,
            )
            assert_body_function_replay(
                public_cold,
                label="cold public typedef edit",
                enabled=True,
                program_decision="no-prior-generation",
                program_revision_matched=False,
                hits=0,
                misses=replay_function_count,
                missing_function_misses=0,
                changed_function_input_misses=0,
                retained_functions=replay_function_count,
            )

            unsupported = original.replace(
                "final stable:Int;", "final stable:Dynamic;", 1
            )
            if unsupported == original:
                raise TypedAstProbeFailure(
                    "unsupported typedef edit anchor was not found"
                )
            source.write_text(unsupported, encoding="utf-8")
            main_source.write_text(original_main, encoding="utf-8")
            failure_output = Path(temporary) / "failed"
            failed_first = compile_failed_incremental_fixture(
                editable, connect=endpoint, output=failure_output
            )
            failed_warm = compile_failed_incremental_fixture(
                editable, connect=endpoint, output=failure_output
            )
            failed_cold = compile_failed_incremental_fixture(
                editable,
                connect=None,
                output=Path(temporary) / "failed-cold",
            )
            for label, failure in (
                ("first server diagnostic", failed_first),
                ("warm server diagnostic", failed_warm),
                ("cold diagnostic", failed_cold),
            ):
                if "WorkerResult.hx:15: characters 2-23" not in failure.stderr:
                    raise TypedAstProbeFailure(
                        f"{label} did not point at the typedef field\n{failure.stderr}"
                    )
            if (
                failed_first.stderr != failed_warm.stderr
                or failed_first.stderr != failed_cold.stderr
            ):
                raise TypedAstProbeFailure(
                    "cold and warm named-record diagnostics differed"
                )

            source.write_text(original, encoding="utf-8")
            main_source.write_text(original_main, encoding="utf-8")
            reverted = compile_successful_incremental_fixture(
                editable, connect=endpoint, output=output
            )
            assert_equivalent_incremental_result(
                prime, reverted, "request-order restoration"
            )
            reverted_report = require_control_flow_cache_report(
                reverted, "request-order restoration"
            )
            reverted_hits = reverted_report.get("hits")
            reverted_misses = reverted_report.get("misses")
            if (
                not isinstance(reverted_hits, int)
                or not isinstance(reverted_misses, int)
                or reverted_misses <= 0
                or reverted_hits + reverted_misses != function_count
            ):
                raise TypedAstProbeFailure(
                    "success-failure-success restoration did not compare against "
                    f"the last successful generation: {reverted_report!r}"
                )
            assert_body_function_replay(
                reverted,
                label="success-failure-success restoration",
                enabled=True,
                # Haxe discards this macro context after the failed type shape.
                # A fresh generation is the fail-closed outcome; the rejected
                # request never becomes replay authority.
                program_decision="no-prior-generation",
                program_revision_matched=False,
                hits=0,
                misses=replay_function_count,
                missing_function_misses=0,
                changed_function_input_misses=0,
                retained_functions=replay_function_count,
            )

            second_worktree = Path(temporary) / "second-worktree"
            shutil.copytree(editable, second_worktree)
            second_result = compile_successful_incremental_fixture(
                second_worktree, connect=endpoint, output=output
            )
            assert_equivalent_incremental_result(
                prime, second_result, "second-worktree request"
            )
            assert_control_flow_cache(
                second_result,
                label="second-worktree request",
                enabled=True,
                hits=function_count,
                misses=0,
                retained_functions=function_count,
            )
            assert_body_function_replay(
                second_result,
                label="second-worktree request",
                enabled=True,
                program_decision="matched",
                program_revision_matched=True,
                hits=replay_function_count,
                misses=0,
                missing_function_misses=0,
                changed_function_input_misses=0,
                retained_functions=replay_function_count,
            )
            profile_build = IncrementalCompileConfiguration(
                defines=("hxc_build=release", "reflaxe_c_profile=metal")
            )
            profile_build_warm = compile_successful_incremental_fixture(
                editable,
                connect=endpoint,
                output=Path(temporary) / "profile-build-warm",
                configuration=profile_build,
            )
            profile_build_cold = compile_successful_incremental_fixture(
                editable,
                connect=None,
                output=Path(temporary) / "profile-build-cold",
                configuration=profile_build,
            )
            assert_equivalent_incremental_result(
                profile_build_cold,
                profile_build_warm,
                "profile/build-changing warm request",
            )
            cache_off = compile_successful_incremental_fixture(
                editable,
                connect=endpoint,
                output=output,
                disable_control_flow_cache=True,
            )
            assert_equivalent_incremental_result(
                prime, cache_off, "cache-disabled warm request"
            )
            assert_control_flow_cache(
                cache_off,
                label="cache-disabled warm request",
                enabled=False,
                hits=0,
                misses=0,
                # Haxe gives a changed define signature its own persistent macro
                # context. The disabled request must therefore expose no retained
                # enabled-cache state rather than borrowing another context's data.
                retained_functions=0,
            )
            assert_body_function_replay(
                cache_off,
                label="cache-disabled warm request",
                enabled=False,
                program_decision="disabled",
                program_revision_matched=False,
                hits=0,
                misses=0,
                missing_function_misses=0,
                changed_function_input_misses=0,
                retained_functions=0,
            )
        finally:
            stop_server(server)

        cold_without_server = compile_successful_incremental_fixture(
            editable,
            connect=None,
            output=Path(temporary) / "cold-without-server",
        )
        assert_equivalent_incremental_result(
            prime, cold_without_server, "cache-off cold request"
        )
        assert_control_flow_cache(
            cold_without_server,
            label="fresh-process cold request",
            enabled=True,
            hits=0,
            misses=function_count,
            retained_functions=function_count,
        )
        assert_body_function_replay(
            cold_without_server,
            label="fresh-process cold request",
            enabled=True,
            program_decision="no-prior-generation",
            program_revision_matched=False,
            hits=0,
            misses=replay_function_count,
            missing_function_misses=0,
            changed_function_input_misses=0,
            retained_functions=replay_function_count,
        )

        restarted_port = available_port()
        restarted_endpoint = str(restarted_port)
        restarted = subprocess.Popen(
            [development_tool("haxe"), "--wait", restarted_endpoint],
            cwd=ROOT,
            env=environment,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
        )
        try:
            wait_for_server(restarted, restarted_port, development_tool("haxe"), TypedAstProbeFailure, seconds=SERVER_START_SECONDS)
            restarted_first = compile_successful_incremental_fixture(
                editable, connect=restarted_endpoint, output=output
            )
            restarted_warm = compile_successful_incremental_fixture(
                editable, connect=restarted_endpoint, output=output
            )
            assert_equivalent_incremental_result(
                prime, restarted_first, "restarted-server first request"
            )
            assert_equivalent_incremental_result(
                prime, restarted_warm, "restarted-server warm request"
            )
            assert_control_flow_cache(
                restarted_first,
                label="restarted-server first request",
                enabled=True,
                hits=0,
                misses=function_count,
                retained_functions=function_count,
            )
            assert_control_flow_cache(
                restarted_warm,
                label="restarted-server warm request",
                enabled=True,
                hits=function_count,
                misses=0,
                retained_functions=function_count,
            )
            assert_body_function_replay(
                restarted_first,
                label="restarted-server first request",
                enabled=True,
                program_decision="no-prior-generation",
                program_revision_matched=False,
                hits=0,
                misses=replay_function_count,
                missing_function_misses=0,
                changed_function_input_misses=0,
                retained_functions=replay_function_count,
            )
            assert_body_function_replay(
                restarted_warm,
                label="restarted-server warm request",
                enabled=True,
                program_decision="matched",
                program_revision_matched=True,
                hits=replay_function_count,
                misses=0,
                missing_function_misses=0,
                changed_function_input_misses=0,
                retained_functions=replay_function_count,
            )
        finally:
            stop_server(restarted)


def replay_summary(result: CompileResult, label: str) -> dict[str, object]:
    """Keep one request's reuse facts and output identity in a small record.

    `haxeRetypedClasses` counts classes whose build macro Haxe ran again in a
    warm request. A cold request has no such list (Haxe typed everything), so
    it reports null rather than a misleading zero. `reportedRebuiltClasses`
    is the conservative typed-since-publication count, which can stay high
    after a request in another output-path context published last.
    """

    replay = require_body_function_replay_report(result, label)
    frontend = result.incremental_report
    cold = frontend.get("mode") == "cold-complete"
    control_flow = result.control_flow_cache_report or {}
    tree = require_generated_tree(result, label)
    tree_digest = hashlib.sha256()
    for path in sorted(tree):
        tree_digest.update(path.encode("utf-8") + b"\0" + hashlib.sha256(tree[path]).digest())
    return {
        "frontendMode": frontend.get("mode"),
        "reportedRebuiltClasses": len(
            text_array(frontend, "rebuiltClassDeclarations", label=label)
        ),
        "haxeRetypedClasses": None
        if cold
        else len(text_array(frontend, "haxeRebuiltClassPaths", label=label)),
        "replay": {
            "programDecision": replay.get("programDecision"),
            "hits": replay.get("hits"),
            "misses": replay.get("misses"),
        },
        "controlFlowPlanCache": {
            "hits": control_flow.get("hits"),
            "misses": control_flow.get("misses"),
        },
        "generatedTreeSha256": tree_digest.hexdigest(),
    }


def source_identity(path: Path) -> dict[str, object]:
    """Describe one source file by content digest, byte size, and file time."""

    data = path.read_bytes()
    status = path.stat()
    return {
        "sha256": hashlib.sha256(data).hexdigest(),
        "bytes": len(data),
        "mtimeNs": status.st_mtime_ns,
    }


def check_server_output_path_reuse() -> None:
    """Measure warm reuse when one server writes to stable and fresh output paths.

    Caxecraft builds each generation into a fresh transaction directory, while
    the other incremental probes keep one output root. This check runs one
    fixed sequence against one owned Haxe server and records what each request
    reused, instead of assuming that a new output path invalidates (or keeps)
    the server's caches (haxe_c-w26f.5):

    1. a fresh-process build of the original source (the cold oracle);
    2. a server prime and a repeat at one stable output path;
    3. a build into a fresh transaction directory;
    4. the stable path again;
    5. an edit of WorkerResult.hx that keeps its byte size and file time,
       requested at the stable path, at a fresh path, and at the stable path
       again;
    6. a restart of the server (a fresh process), then the stable path;
    7. a fresh-process build of the edited source (the edited oracle).

    Every request must equal its source-matched cold oracle in HxcIR and in
    every generated byte. After the edit, a request may instead be refused by
    the named-record position check with HXC9000 and its fresh-process remedy,
    leaving its output unchanged; that refusal is the compiler's fail-closed
    contract for this file (docs/typed-ast-input.md). Stale output fails. The
    restarted server must build the edit at the stable path.

    The report printed as one JSON line records each request's reuse counters,
    output identity, the source identity before and after the edit, the
    server generations, and the request deadlines. The working directory is
    removed only when the check passes; on failure it is kept and named.
    """

    root = Path(tempfile.mkdtemp(prefix="hxc-typed-ast-output-reuse-"))
    report: dict[str, object] = {
        "deadlines": {
            "requestSeconds": INCREMENTAL_REQUEST_SECONDS,
            "timeoutScale": os.environ.get("HXC_TEST_TIMEOUT_SCALE", "1"),
            "serverStartSeconds": SERVER_START_SECONDS,
            "serverStopSeconds": SERVER_STOP_SECONDS,
        },
        "servers": [],
        "requests": {},
    }
    requests: dict[str, object] = report["requests"]  # type: ignore[assignment]
    servers: list[dict[str, object]] = report["servers"]  # type: ignore[assignment]
    environment = os.environ.copy()
    environment.pop("HAXE_NO_SERVER", None)

    def start_server() -> tuple[subprocess.Popen[str], str]:
        port = available_port()
        started = subprocess.Popen(
            [development_tool("haxe"), "--wait", str(port)],
            cwd=ROOT,
            env=environment,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
        )
        try:
            wait_for_server(started, port, development_tool("haxe"), TypedAstProbeFailure, seconds=SERVER_START_SECONDS)
        except BaseException:
            stop_server(started)
            raise
        servers.append({"generation": len(servers) + 1, "endpoint": f"127.0.0.1:{port}"})
        return started, str(port)

    passed = False
    server: subprocess.Popen[str] | None = None
    try:
        editable = root / "incremental"
        shutil.copytree(FIXTURES / "incremental", editable)
        source = editable / "WorkerResult.hx"
        report["sourceBeforeEdit"] = source_identity(source)
        cold_original = compile_successful_incremental_fixture(
            editable, connect=None, output=root / "cold-original"
        )
        stable = root / "stable"
        server, endpoint = start_server()

        def warm(label: str, output: Path) -> CompileResult:
            try:
                result = compile_successful_incremental_fixture(
                    editable, connect=endpoint, output=output
                )
            except TypedAstProbeFailure as error:
                raise TypedAstProbeFailure(f"{label}: {error}") from error
            summary = replay_summary(result, label)
            summary["output"] = output.name
            summary["server"] = len(servers)
            requests[label] = summary
            return result

        for label, output in (
            ("stable prime", stable),
            ("stable repeat", stable),
            ("fresh transaction", root / "transaction-1"),
            ("stable again", stable),
        ):
            assert_equivalent_incremental_result(cold_original, warm(label, output), label)

        stable_before_edit = output_snapshot(stable)
        before = source.stat()
        original = source.read_bytes()
        edited_bytes = original.replace(b"changed: 4,", b"changed: 5,", 1)
        if edited_bytes == original or len(edited_bytes) != before.st_size:
            raise TypedAstProbeFailure(
                "output-path reuse edit anchor was not a same-size edit"
            )
        source.write_bytes(edited_bytes)
        os.utime(source, ns=(before.st_atime_ns, before.st_mtime_ns))
        report["sourceAfterEdit"] = source_identity(source)
        if source.stat().st_mtime_ns != before.st_mtime_ns:
            raise TypedAstProbeFailure(
                "output-path reuse edit did not keep the file's modification time"
            )
        cold_edited = compile_successful_incremental_fixture(
            editable, connect=None, output=root / "cold-edited"
        )

        # Haxe's server decides from the file time whether a module changed,
        # so a context that already typed WorkerResult keeps its old tree.
        # WorkerResult holds a named record, whose position check compares
        # the current source bytes and refuses rather than emit stale output.
        def after_edit(label: str, output: Path) -> None:
            before_request = output_snapshot(output) if output.exists() else {}
            try:
                result = compile_successful_incremental_fixture(
                    editable, connect=endpoint, output=output
                )
            except TypedAstProbeFailure as error:
                message = str(error)
                if (
                    "HXC9000" not in message
                    or "WorkerResult" not in message
                    or "no earlier declaration-position record" not in message
                    or "fresh Haxe compiler process" not in message
                ):
                    raise TypedAstProbeFailure(
                        f"{label} failed without the named-record fresh-process remedy: {message}"
                    ) from error
                after_request = output_snapshot(output) if output.exists() else {}
                if after_request != before_request:
                    raise TypedAstProbeFailure(
                        f"{label} was refused but changed its output"
                    ) from error
                unchanged = hashlib.sha256()
                for path in sorted(after_request):
                    unchanged.update(path.encode("utf-8") + b"\0" + hashlib.sha256(after_request[path]).digest())
                requests[label] = {
                    "outcome": "refused: HXC9000 named-record position check",
                    "output": output.name,
                    "server": len(servers),
                    "unchangedOutputSha256": unchanged.hexdigest(),
                }
                return
            assert_equivalent_incremental_result(cold_edited, result, label)
            summary = replay_summary(result, label)
            summary["outcome"] = "built the edited source"
            summary["output"] = output.name
            summary["server"] = len(servers)
            requests[label] = summary

        after_edit("same-mtime edit at stable path", stable)
        after_edit("same-mtime edit at fresh path", root / "transaction-2")
        after_edit("same-mtime edit at stable path again", stable)

        # The remedy: a fresh server process must build the edit at the
        # stable path.
        stop_server(server)
        server, endpoint = start_server()
        after_edit("same-mtime edit at stable path after server restart", stable)
        restarted = requests["same-mtime edit at stable path after server restart"]
        if not isinstance(restarted, dict) or restarted.get("outcome") != "built the edited source":
            raise TypedAstProbeFailure(
                "a fresh server process still refused the edit at the stable path"
            )
        passed = True
    finally:
        stopped = True
        try:
            if server is not None:
                stop_server(server)
        except BaseException:
            stopped = False
            raise
        finally:
            print("typed-ast: output-path reuse: " + json.dumps(report, sort_keys=True))
            if passed and stopped:
                shutil.rmtree(root, ignore_errors=True)
            else:
                print(
                    f"typed-ast: output-path reuse kept its working directory for inspection: {root}",
                    file=sys.stderr,
                )


def check_function_source_anchor_server() -> None:
    """Prove exact function source evidence across bounded server request shapes."""

    with tempfile.TemporaryDirectory(prefix="hxc-function-source-anchor-") as temporary:
        root = Path(temporary)
        fixture = FIXTURES / "incremental"
        cold = compile_successful_incremental_fixture(
            fixture, connect=None, output=root / "cold"
        )
        profile_build = IncrementalCompileConfiguration(
            defines=("hxc_build=release", "reflaxe_c_profile=metal")
        )
        reordered_modules = IncrementalCompileConfiguration(
            defines=("reflaxe_c_test_reverse_typed_modules",)
        )

        port = available_port()
        endpoint = str(port)
        environment = os.environ.copy()
        environment.pop("HAXE_NO_SERVER", None)
        server = subprocess.Popen(
            [development_tool("haxe"), "--wait", endpoint],
            cwd=ROOT,
            env=environment,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
        )
        try:
            wait_for_server(server, port, development_tool("haxe"), TypedAstProbeFailure, seconds=SERVER_START_SECONDS)
            first = compile_successful_incremental_fixture(
                fixture, connect=endpoint, output=root / "first"
            )
            repeated = compile_successful_incremental_fixture(
                fixture, connect=endpoint, output=root / "repeated"
            )
            profile_warm = compile_successful_incremental_fixture(
                fixture,
                connect=endpoint,
                output=root / "profile-warm",
                configuration=profile_build,
            )
            profile_repeated = compile_successful_incremental_fixture(
                fixture,
                connect=endpoint,
                output=root / "profile-repeated",
                configuration=profile_build,
            )
            reordered = compile_successful_incremental_fixture(
                fixture,
                connect=endpoint,
                output=root / "reordered",
                configuration=reordered_modules,
            )
        finally:
            stop_server(server)

        assert_equivalent_incremental_result(cold, first, "first server request")
        assert_equivalent_incremental_result(cold, repeated, "repeated server request")
        assert_equivalent_incremental_result(
            profile_warm,
            profile_repeated,
            "repeated profile/build-changing server request",
        )
        assert_equivalent_incremental_result(
            cold, reordered, "reordered module server request"
        )


def check_single_request_mode() -> None:
    """Prove that skipping reuse evidence changes no output and fails closed on reuse.

    `reflaxe_c_single_request` is for a process that serves one compile. The
    generated bytes must equal the normal ones, and it must not collect the enum
    reasons that only a replay reads. In a server, a normal request
    after it must still be right, and the same request again must be refused:
    Haxe can then return moved source positions that nobody remembered.
    """

    single = IncrementalCompileConfiguration(defines=("reflaxe_c_single_request",))
    with tempfile.TemporaryDirectory(prefix="hxc-single-request-") as temporary:
        root = Path(temporary)
        fixture = FIXTURES / "incremental"
        normal = compile_successful_incremental_fixture(
            fixture, connect=None, output=root / "normal"
        )
        fresh = compile_successful_incremental_fixture(
            fixture, connect=None, output=root / "fresh", configuration=single
        )
        assert_equivalent_incremental_result(normal, fresh, "fresh single request")
        assert_no_reuse_evidence(fresh, "fresh single request")
        if not normal.body_function_replay_report.get("misses"):
            raise TypedAstProbeFailure("the normal cold request built no function")
        assert_enum_reasons_collected_per_build(normal, "normal cold request")

        environment = os.environ.copy()
        environment.pop("HAXE_NO_SERVER", None)
        endpoint = str(available_port())
        server = subprocess.Popen(
            [development_tool("haxe"), "--wait", endpoint],
            cwd=ROOT,
            env=environment,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
        )
        try:
            wait_for_server(server, int(endpoint), development_tool("haxe"), TypedAstProbeFailure, seconds=SERVER_START_SECONDS)
            stable = root / "stable"
            first = compile_successful_incremental_fixture(
                fixture, connect=endpoint, output=stable, configuration=single
            )
            assert_equivalent_incremental_result(normal, first, "first server request in single mode")
            assert_no_reuse_evidence(first, "first server request in single mode")

            before = output_snapshot(stable)
            refused = run_bounded_process(
                incremental_fixture_command(
                    fixture, connect=endpoint, output=stable, configuration=single
                ),
                cwd=ROOT,
                env=environment,
                check=False,
                capture_output=True,
                text=True,
                timeout=INCREMENTAL_REQUEST_SECONDS,
            )
            if refused.returncode == 0 or "HXC0003" not in refused.stderr:
                raise TypedAstProbeFailure(
                    "a repeated single request was not refused with HXC0003\n"
                    f"stdout:\n{refused.stdout}\nstderr:\n{refused.stderr}"
                )
            if output_snapshot(stable) != before:
                raise TypedAstProbeFailure("a refused single request changed its output")

            # Normal requests keep working: the first one finds no evidence and
            # builds everything, and the second one reuses what it stored.
            after = compile_successful_incremental_fixture(
                fixture, connect=endpoint, output=stable
            )
            assert_equivalent_incremental_result(normal, after, "normal request after single mode")
            again = compile_successful_incremental_fixture(
                fixture, connect=endpoint, output=stable
            )
            assert_equivalent_incremental_result(normal, again, "second normal request after single mode")
            assert_enum_reasons_collected_per_build(after, "normal request after single mode")
            assert_enum_reasons_collected_per_build(again, "second normal request after single mode")
            hits = [replay_summary(result, label) for result, label in (
                (after, "normal request after single mode"),
                (again, "second normal request after single mode"),
            )]
            if after.body_function_replay_report.get("hits") != 0:
                raise TypedAstProbeFailure(f"a request reused evidence that single mode must not store: {hits}")
            if not again.body_function_replay_report.get("hits"):
                raise TypedAstProbeFailure(f"normal replay did not return after single mode: {hits}")
        finally:
            stop_server(server)


def assert_no_reuse_evidence(result: CompileResult, label: str) -> None:
    """Require both function caches to be off and empty after one request."""

    for name, report in (
        ("control-flow plan", result.control_flow_cache_report),
        ("body-function replay", result.body_function_replay_report),
    ):
        if report.get("enabled") is not False or report.get("retainedFunctions") != 0:
            raise TypedAstProbeFailure(f"{label} kept {name} evidence: {report}")
    scans = result.body_function_replay_report.get("enumReasonScans")
    if scans != 0:
        raise TypedAstProbeFailure(
            f"{label} collected enum reasons {scans} times, but no request can replay them"
        )


def assert_enum_reasons_collected_per_build(result: CompileResult, label: str) -> None:
    """Require one enum reason list for each function that a normal request built.

    A replayed function needs none. This also proves that the counter works, so
    the zero of a single request means something.
    """

    report = result.body_function_replay_report
    if report.get("enumReasonScans") != report.get("misses"):
        raise TypedAstProbeFailure(
            f"{label} did not collect enum reasons once per built function: {report}"
        )


def check_source_identity_snapshot() -> None:
    """Check file identity lifetime with a small macro-only compilation."""
    with tempfile.TemporaryDirectory(prefix="hxc-source-identity-") as temporary:
        environment = os.environ.copy()
        environment["HAXE_NO_SERVER"] = "1"
        environment["HXC_PROVENANCE_PROBE_ROOT"] = temporary
        process = run_bounded_process(
            [development_tool("haxe"), "-cp", str(ROOT / "src"),
             "-cp", str(FIXTURES / "provenance"),
             "--macro", "SourceIdentityProbe.run()", "--no-output"],
            cwd=ROOT, env=environment, capture_output=True, text=True, timeout=30,
        )
        if process.returncode != 0 or process.stdout.strip() != "HXC_SOURCE_IDENTITY_OK":
            raise TypedAstProbeFailure(
                f"source identity snapshot failed\n{process.stdout}\n{process.stderr}"
            )


def check_source_digest_reuse() -> None:
    """Keep independent file snapshots while sharing only equal-byte digests."""
    with tempfile.TemporaryDirectory(prefix="hxc-source-digest-") as temporary:
        source_root = Path(temporary)
        (source_root / "SharedSource.hx").write_text(
            "typedef SharedRecord = {value:Int};\n"
            "class SharedSource {public static function value():Int return 1;}\n",
            encoding="utf-8",
        )
        environment = os.environ.copy()
        environment["HAXE_NO_SERVER"] = "1"
        process = run_bounded_process(
            [development_tool("haxe"), "-cp", str(ROOT / "src"),
             "-cp", str(source_root), "-cp", str(FIXTURES / "provenance"),
             "--macro", "SourceDigestProbe.run()", "--no-output"],
            cwd=ROOT, env=environment, capture_output=True, text=True, timeout=30,
        )
        expected = [
            "SOURCE_DIGEST unchanged", "SOURCE_DIGEST recovery-invalidated",
            "SOURCE_DIGEST same-length-edit",
            "SOURCE_DIGEST deleted", "SOURCE_DIGEST recreated",
            "SOURCE_DIGEST invalid-new-bytes", "SOURCE_DIGEST new-owner",
            "SOURCE_DIGEST private-bytes", "SOURCE_DIGEST lexical-aliases",
            "SOURCE_DIGEST unequal-hint-collision", "SOURCE_DIGEST cwd-change",
        ]
        lines = process.stdout.splitlines()
        permission_results = {
            "SOURCE_DIGEST read-errors",
            "SOURCE_DIGEST read-errors-skipped: POSIX permissions unavailable",
            "SOURCE_DIGEST read-errors-skipped: chmod precondition unavailable",
            "SOURCE_DIGEST read-errors-skipped: host can read mode-000 files",
        }
        if (process.returncode != 0 or lines[:-2] != expected
                or len(lines) != len(expected) + 2 or lines[-2] not in permission_results
                or lines[-1] != "HXC_SOURCE_DIGEST_OK"):
            raise TypedAstProbeFailure(
                f"source digest reuse failed\n{process.stdout}\n{process.stderr}"
            )
        print(lines[-2])


def check_capture_sort_reads() -> None:
    """Bound declaration decoding while preserving complete deterministic capture."""
    environment = os.environ.copy()
    environment["HAXE_NO_SERVER"] = "1"
    process = run_bounded_process(
        [development_tool("haxe"), "-cp", str(FIXTURES / "capture_sort"),
         "-cp", str(ROOT / "src"), "-cp", str(ROOT / "std"),
         "-cp", str(ROOT / "std/c/_std"), "-cp", str(ROOT / "vendor/reflaxe/src"),
         "--macro", 'nullSafety("reflaxe.c")',
         "--macro", "CaptureSortProbe.run()", "-main", "SortFixture", "--interp"],
        cwd=ROOT, env=environment, capture_output=True, text=True, timeout=30,
    )
    if process.returncode != 0 or process.stdout.strip() != "HXC_CAPTURE_SORT_OK":
        raise TypedAstProbeFailure(
            f"capture sort read contract failed\n{process.stdout}\n{process.stderr}"
        )


def main() -> int:
    try:
        arguments = sys.argv[1:]
        if arguments == ["--capture-sort-only"]:
            check_capture_sort_reads()
        elif arguments == ["--invalidation-matrix"]:
            check_backend_invalidation_catalog()
            check_server_output_path_reuse()
        elif arguments == ["--source-anchor-only"]:
            check_function_source_anchor_server()
        elif arguments == ["--single-request-only"]:
            check_single_request_mode()
        elif arguments == ["--source-identity-only"]:
            check_source_identity_snapshot()
        elif arguments == ["--source-digest-only"]:
            check_source_digest_reuse()
        elif arguments == ["--output-path-reuse-only"]:
            check_server_output_path_reuse()
        elif not arguments:
            check_capture_sort_reads()
            check_source_identity_snapshot()
            check_source_digest_reuse()
            check_expected_snapshot()
            check_compiler_server_isolation()
            check_compiler_server_rebuild_inventory()
            check_single_request_mode()
        else:
            raise TypedAstProbeFailure(
                "usage: test/typed_ast/run.py [--capture-sort-only|--invalidation-matrix|--source-anchor-only|--single-request-only|--source-identity-only|--source-digest-only|--output-path-reuse-only]"
            )
    except (OSError, json.JSONDecodeError, subprocess.TimeoutExpired, TypedAstProbeFailure) as error:
        print(f"typed-ast: ERROR: {error}", file=os.sys.stderr)
        return 1
    if sys.argv[1:] == ["--capture-sort-only"]:
        print("typed-ast: OK: linear declaration reads and deterministic capture order")
        return 0
    if sys.argv[1:] == ["--single-request-only"]:
        print("typed-ast: OK: single-request mode keeps output, stores no evidence, and refuses a repeated request")
        return 0
    if sys.argv[1:] == ["--source-identity-only"]:
        print("typed-ast: OK: request-local file identity and changed-source positions")
        return 0
    if sys.argv[1:] == ["--output-path-reuse-only"]:
        print("typed-ast: OK: warm requests at stable and fresh output paths equal their cold oracles or refuse visibly")
        return 0
    if sys.argv[1:] == ["--source-digest-only"]:
        print("typed-ast: OK: equal-byte digest reuse preserves independent source reads")
        return 0
    if sys.argv[1:] == ["--invalidation-matrix"]:
        print(
            "typed-ast: OK: warm static initialization, hierarchy/dispatch, "
            "generic specialization, runtime, binding metadata, define, "
            "classpath, module rename/removal, declared macro dependency, "
            "diagnostics-request, early-typed, copied-metadata, generic-function-instance, "
            "dropped-and-restored module, and hand-edited or deleted output "
            "cases matched fresh-process HxcIR, "
            "generated bytes, and ownership lists; a corrupt ownership manifest "
            "stopped the build unwritten and the next build recovered; "
            "warm requests at stable and fresh output paths equaled their cold "
            "oracles or refused visibly"
        )
        return 0
    if sys.argv[1:] == ["--source-anchor-only"]:
        print(
            "typed-ast: OK: exact function, block, and expression source anchors "
            "survived first, repeated, reordered, and profile/build-changing requests"
        )
        return 0
    print(
        "typed-ast: OK: declarations/metadata/entry ownership, order determinism, "
        "inventory coverage, supported C emission, compiler-server isolation, "
        "one-module rebuild evidence, exact named-record provenance, and exact "
        "validated control-flow and semantic-function replay"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
