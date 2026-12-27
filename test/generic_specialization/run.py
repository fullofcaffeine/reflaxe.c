#!/usr/bin/env python3
"""Prove bounded deterministic generic specialization through the production C target."""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from dataclasses import dataclass
from pathlib import Path
from typing import Iterable


ROOT = Path(__file__).resolve().parents[2]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from scripts.test.bounded_process import run as run_bounded_process  # noqa: E402
from scripts.test.compiler_discovery import compiler_family, resolve_compiler  # noqa: E402
from scripts.test.haxe_server import available_port, wait_for_server  # noqa: E402

CASE = Path(__file__).resolve().parent
FIXTURES = CASE / "fixtures"
EXPECTED = CASE / "expected/hxc.specializations.json"
SCHEMA = ROOT / "docs/specs/generic-specialization-report.schema.json"
JSON_SCHEMA_DIALECT = "https://json-schema.org/draft/2020-12/schema"
PAYLOAD_KINDS = {
    "public-header",
    "private-header",
    "source",
    "runtime-header",
    "runtime-source",
}
STRICT_FLAGS = (
    "-std=c11",
    "-Wall",
    "-Wextra",
    "-Werror",
    "-Wshadow",
    "-Wconversion",
    "-Wsign-conversion",
    "-pedantic-errors",
    "-Wstrict-prototypes",
    "-Wmissing-prototypes",
    "-Wundef",
    "-Wformat=2",
    "-Wimplicit-fallthrough",
    "-Wcast-align",
    "-Wcast-qual",
)


class GenericSpecializationFailure(RuntimeError):
    pass


@dataclass(frozen=True)
class RenderedProject:
    artifacts: dict[str, bytes]
    report: dict[str, object]
    runtime_plan: dict[str, object]
    manifest: dict[str, object]


def development_tool(name: str) -> str:
    local = ROOT / "node_modules/.bin" / name
    return str(local) if local.is_file() else name


def compile_fixture(
    fixture: str,
    output: Path,
    *,
    layout: str = "unity",
    reverse: bool = False,
    locale: str = "C",
    connect: str | None = None,
    profile: str = "portable",
    runtime: str | None = None,
) -> subprocess.CompletedProcess[str]:
    command = [development_tool("haxe")]
    if connect is not None:
        command.extend(["--connect", connect])
    command.extend(
        [
            "--cwd",
            str(FIXTURES / fixture),
            "build.hxml",
            "-D",
            "hxc_runtime_diagnostics=off",
        ]
    )
    if reverse:
        command.extend(["-D", "reflaxe_c_test_reverse_typed_modules"])
    if profile == "metal":
        command.extend(["-D", "reflaxe_c_profile=metal"])
    if runtime is not None:
        command.extend(["-D", f"hxc_runtime={runtime}"])
    command.extend(["-D", f"hxc_project_layout={layout}", "--custom-target", f"c={output}"])
    environment = os.environ.copy()
    environment["LC_ALL"] = locale
    if connect is None:
        environment["HAXE_NO_SERVER"] = "1"
    else:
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


def check_structural_type_identity() -> None:
    """Run the real macro type canonicalizer without claiming value lowering."""

    result = run_bounded_process(
        [
            development_tool("haxe"),
            "--cwd",
            str(FIXTURES / "type_identity"),
            "build.hxml",
        ],
        cwd=ROOT,
        env={**os.environ, "HAXE_NO_SERVER": "1", "LC_ALL": "C"},
        check=False,
        capture_output=True,
        text=True,
        timeout=30,
    )
    if result.returncode != 0 or result.stdout or result.stderr:
        raise GenericSpecializationFailure(
            "closed structural type-identity fixture failed\n"
            f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
        )


def check_declaration_names() -> None:
    """Check that a printed name identifies a declaration without reading it."""

    result = run_bounded_process(
        [
            development_tool("haxe"),
            "--cwd",
            str(FIXTURES / "declaration_names"),
            "build.hxml",
        ],
        cwd=ROOT,
        env={**os.environ, "HAXE_NO_SERVER": "1", "LC_ALL": "C"},
        check=False,
        capture_output=True,
        text=True,
        timeout=30,
    )
    if result.returncode != 0 or result.stdout or result.stderr:
        raise GenericSpecializationFailure(
            "declaration-name fixture failed\n"
            f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
        )


def check_declaration_facts() -> None:
    """Compare remembered declaration facts with fresh reads, also across requests."""

    result = run_bounded_process(
        [
            development_tool("haxe"),
            "--cwd",
            str(FIXTURES / "declaration_facts"),
            "build.hxml",
        ],
        cwd=ROOT,
        env={**os.environ, "HAXE_NO_SERVER": "1", "LC_ALL": "C"},
        check=False,
        capture_output=True,
        text=True,
        timeout=30,
    )
    if result.returncode != 0 or result.stdout or result.stderr:
        raise GenericSpecializationFailure(
            "declaration-facts fixture failed\n"
            f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
        )


def check_declaration_change_on_server() -> None:
    """Change one declaration between requests to a warm compiler server.

    `Shape` is a class, then an interface, then a class again. The compiler
    accepts only the class as a type argument. A fact kept from the previous
    request, successful or failed, would give the previous answer.
    """

    port = available_port()
    endpoint = str(port)
    environment = {**os.environ, "LC_ALL": "C"}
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
        wait_for_server(server, port, development_tool("haxe"), GenericSpecializationFailure)
        with tempfile.TemporaryDirectory(prefix="hxc-declaration-change-") as temporary:
            root = Path(temporary)
            sources = root / "source"
            # Only a class in a package of two or more parts is remembered.
            shape = sources / "pack" / "deep" / "Shape.hx"
            shape.parent.mkdir(parents=True)
            accepted: list[dict[str, bytes]] = []
            for index, kind in enumerate(("class", "interface", "class")):
                shape.write_text(
                    f"package pack.deep;\n\n{kind} Shape {{}}\n", encoding="utf-8"
                )
                # The server compares whole seconds; give each version its own.
                stamp = 1_700_000_000 + index * 10
                os.utime(shape, (stamp, stamp))
                output = root / f"{index}-{kind}"
                result = run_bounded_process(
                    [
                        development_tool("haxe"),
                        "--connect",
                        endpoint,
                        "--cwd",
                        str(FIXTURES / "declaration_change"),
                        "build.hxml",
                        "-cp",
                        str(sources),
                        "-D",
                        "hxc_runtime_diagnostics=off",
                        "--custom-target",
                        f"c={output}",
                    ],
                    cwd=ROOT,
                    env=environment,
                    check=False,
                    capture_output=True,
                    text=True,
                    timeout=60,
                )
                rejected = (
                    result.returncode != 0
                    and "HXC1001" in result.stderr
                    and "class-type-argument-not-managed:pack.deep.Shape" in result.stderr
                )
                if rejected != (kind == "interface") or (
                    kind == "class" and result.returncode != 0
                ):
                    raise GenericSpecializationFailure(
                        f"warm request {index} gave a wrong answer for `{kind} Shape`\n"
                        f"exit={result.returncode}\nstdout:\n{result.stdout}\n"
                        f"stderr:\n{result.stderr}"
                    )
                if kind == "class":
                    accepted.append(read_artifacts(output))
            assert_artifacts_equal(
                accepted[0], accepted[1], "declaration restored after a rejected request"
            )
    finally:
        server.terminate()
        try:
            server.wait(timeout=5)
        except subprocess.TimeoutExpired:
            server.kill()
            server.wait(timeout=5)


def load_json(path: Path, label: str) -> dict[str, object]:
    try:
        value = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, UnicodeError, json.JSONDecodeError) as error:
        raise GenericSpecializationFailure(f"cannot read {label}: {error}") from error
    if not isinstance(value, dict):
        raise GenericSpecializationFailure(f"{label} is not a JSON object")
    return value


def validate_schema_document() -> None:
    schema = load_json(SCHEMA, "generic-specialization report schema")
    properties = require_dict(schema.get("properties"), "schema properties")
    version = require_dict(properties.get("schemaVersion"), "schema version")
    algorithm = require_dict(properties.get("algorithm"), "schema algorithm")
    if (
        schema.get("$schema") != JSON_SCHEMA_DIALECT
        or schema.get("$id")
        != "https://reflaxe-c.dev/schemas/generic-specialization-report.schema.json"
        or schema.get("additionalProperties") is not False
        or version.get("const") != 2
        or algorithm.get("const") != "hxc-generic-specialization-v2"
    ):
        raise GenericSpecializationFailure(
            "generic-specialization report schema identity or closed shape drifted"
        )


def read_artifacts(output: Path) -> dict[str, bytes]:
    return {
        path.relative_to(output).as_posix(): path.read_bytes()
        for path in sorted(output.rglob("*"))
        if path.is_file() and path.name != "_GeneratedFiles.json"
    }


def render_positive(
    output: Path,
    *,
    layout: str = "unity",
    reverse: bool = False,
    locale: str = "C",
    connect: str | None = None,
    profile: str = "portable",
    runtime: str | None = None,
) -> RenderedProject:
    result = compile_fixture(
        "positive",
        output,
        layout=layout,
        reverse=reverse,
        locale=locale,
        connect=connect,
        profile=profile,
        runtime=runtime,
    )
    if result.returncode != 0 or result.stdout or result.stderr:
        raise GenericSpecializationFailure(
            "positive generic compile failed or emitted diagnostics\n"
            f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
        )
    report = load_json(output / "hxc.specializations.json", "specialization report")
    runtime_plan = load_json(output / "hxc.runtime-plan.json", "runtime plan")
    manifest = load_json(output / "hxc.manifest.json", "compiler manifest")
    project = RenderedProject(read_artifacts(output), report, runtime_plan, manifest)
    validate_positive(project)
    return project


def render_nominal_abstract_record(output: Path, *, layout: str) -> RenderedProject:
    """Compile the focused String-backed abstract record through production haxe.c."""

    result = compile_fixture("abstract_record", output, layout=layout)
    if result.returncode != 0 or result.stdout or result.stderr:
        raise GenericSpecializationFailure(
            f"{layout} nominal-abstract record compile failed or emitted diagnostics\n"
            f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
        )
    return RenderedProject(
        read_artifacts(output),
        load_json(output / "hxc.specializations.json", "nominal-abstract specialization report"),
        load_json(output / "hxc.runtime-plan.json", "nominal-abstract runtime plan"),
        load_json(output / "hxc.manifest.json", "nominal-abstract compiler manifest"),
    )


def require_list(value: object, label: str) -> list[object]:
    if not isinstance(value, list):
        raise GenericSpecializationFailure(f"{label} is not an array")
    return value


def require_dict(value: object, label: str) -> dict[str, object]:
    if not isinstance(value, dict):
        raise GenericSpecializationFailure(f"{label} is not an object")
    return value


def require_text(value: object, label: str) -> str:
    if not isinstance(value, str) or not value:
        raise GenericSpecializationFailure(f"{label} is not non-empty text")
    return value


def source_key(source: dict[str, object]) -> str:
    file = require_text(source.get("file"), "generic source file")
    values = [source.get(name) for name in ("startLine", "startColumn", "endLine", "endColumn")]
    if not all(isinstance(value, int) and value > 0 for value in values):
        raise GenericSpecializationFailure(f"generic source range is malformed: {source!r}")
    if file.startswith("/") or "\\" in file or str(ROOT) in file:
        raise GenericSpecializationFailure(f"generic source path is host-specific: {file!r}")
    return f"{file}:{values[0]}:{values[1]}-{values[2]}:{values[3]}"


def validate_argument(argument: object, expected_parameter: str | None = None) -> str:
    record = require_dict(argument, "generic argument")
    if (
        not isinstance(record.get("parameter"), str)
        or not record["parameter"]
        or expected_parameter is not None
        and record.get("parameter") != expected_parameter
        or record.get("representation")
        not in (
            "direct-primitive",
            "direct-enum",
            "managed-class",
            "managed-array",
            "direct-record",
            "immutable-string",
            "nullable-value",
        )
    ):
        raise GenericSpecializationFailure(f"generic argument drifted: {record!r}")
    return require_text(record.get("key"), "generic argument key")


def emitted_function_definition(
    artifacts: dict[str, bytes], c_name: str
) -> bytes:
    encoded_name = re.escape(c_name.encode("utf-8"))
    pattern = re.compile(
        rb"(?m)^[^\n]*\b" + encoded_name + rb"\([^\n]*\)\n\{"
    )
    matches: list[tuple[str, bytes, re.Match[bytes]]] = []
    for path, content in artifacts.items():
        if not path.endswith(".c"):
            continue
        matches.extend((path, content, match) for match in pattern.finditer(content))
    if len(matches) != 1:
        raise GenericSpecializationFailure(
            f"specialized C definition {c_name!r} appeared {len(matches)} times"
        )
    path, content, match = matches[0]
    depth = 0
    for index in range(match.end() - 1, len(content)):
        byte = content[index]
        if byte == ord("{"):
            depth += 1
        elif byte == ord("}"):
            depth -= 1
            if depth == 0:
                return content[match.start() : index + 1]
    raise GenericSpecializationFailure(
        f"specialized C definition {c_name!r} in {path!r} has no closing brace"
    )


def validate_positive(project: RenderedProject) -> None:
    report = project.report
    if (
        report.get("schemaVersion") != 2
        or report.get("algorithm") != "hxc-generic-specialization-v2"
        or report.get("status") != "analyzed-closed-specializations"
        or report.get("keyEncoding") != "length-prefixed-utf8-full-semantic-key"
        or report.get("compactNameDigest")
        != "sha256-with-full-key-collision-check"
    ):
        raise GenericSpecializationFailure("specialization report contract drifted")

    functions = require_list(
        report.get("functionSpecializations"), "function specializations"
    )
    types = require_list(report.get("typeSpecializations"), "type specializations")
    summary = require_dict(report.get("summary"), "specialization summary")
    limits = require_dict(report.get("limits"), "specialization limits")
    if (
        len(functions) != 16
        or len(types) != 3
        or summary.get("functionSpecializations") != 16
        or summary.get("typeSpecializations") != 3
        or limits.get("maxFunctionSpecializations") != 64
        or limits.get("maxTypeSpecializations") != 64
        or limits.get("maxEstimatedSpecializationCBytes") != 524288
    ):
        raise GenericSpecializationFailure("specialization counts or hard limits drifted")

    function_keys: list[str] = []
    function_bytes = 0
    function_reasons = 0
    recursive = 0
    by_base_and_arguments: dict[tuple[str, tuple[str, ...]], dict[str, object]] = {}
    for value in functions:
        record = require_dict(value, "function specialization")
        key = require_text(record.get("specializationKey"), "function key")
        digest = hashlib.sha256(key.encode("utf-8")).hexdigest()
        c_name = require_text(record.get("cName"), "specialized C name")
        if (
            record.get("semanticDigestSha256") != digest
            or record.get("instanceId") != f"function.specialization.{digest}"
            or not key.startswith("generic-function-v1(")
            or not c_name.startswith("hxc_")
            or "zx" in c_name
        ):
            raise GenericSpecializationFailure(f"function key/name drifted: {record!r}")
        arguments = require_list(record.get("arguments"), "function arguments")
        if not arguments:
            raise GenericSpecializationFailure("function specialization lost its arguments")
        argument_keys = tuple(validate_argument(argument) for argument in arguments)
        base = require_text(record.get("baseFunctionId"), "function base ID")
        by_base_and_arguments[(base, argument_keys)] = record
        reasons = require_list(record.get("reasons"), "function reasons")
        reason_keys: list[str] = []
        for reason in reasons:
            reason_record = require_dict(reason, "function reason")
            caller = require_text(reason_record.get("callerInstanceId"), "reason caller")
            reason_keys.append(
                caller
                + "\x00"
                + source_key(require_dict(reason_record.get("source"), "reason source"))
            )
        if reason_keys != sorted(reason_keys) or len(set(reason_keys)) != len(reason_keys):
            raise GenericSpecializationFailure("function reasons are not sorted and unique")
        cost = require_dict(record.get("codeSize"), "function code-size record")
        if (
            cost.get("metric") != "strict-c11-utf8-function-definition-bytes"
            or not isinstance(cost.get("definitionBytes"), int)
            or int(cost["definitionBytes"]) <= 0
            or not isinstance(cost.get("irBlocks"), int)
            or int(cost["irBlocks"]) <= 0
            or not isinstance(cost.get("irInstructions"), int)
            or int(cost["irInstructions"]) < 0
        ):
            raise GenericSpecializationFailure("function code-size record is malformed")
        emitted_definition = emitted_function_definition(project.artifacts, c_name)
        if (
            cost.get("definitionBytes") != len(emitted_definition)
            or cost.get("definitionSha256")
            != hashlib.sha256(emitted_definition).hexdigest()
        ):
            raise GenericSpecializationFailure(
                f"function code-size record does not address emitted C for {c_name!r}"
            )
        function_bytes += int(cost["definitionBytes"])
        function_reasons += len(reasons)
        recursive += int(record.get("recursive") is True)
        function_keys.append(key)
    if function_keys != sorted(function_keys) or len(set(function_keys)) != len(function_keys):
        raise GenericSpecializationFailure("function specialization keys are not sorted and unique")

    identity_int = by_base_and_arguments.get(("function.Main.identity", ("i32",)))
    identity_float = by_base_and_arguments.get(("function.Main.identity", ("f64",)))
    identity_bool = by_base_and_arguments.get(("function.Main.identity", ("bool",)))
    identity_uint = by_base_and_arguments.get(("function.Main.identity", ("u32",)))
    identity_enums = [
        record
        for (base, arguments), record in by_base_and_arguments.items()
        if base == "function.Main.identity"
        and len(arguments) == 1
        and arguments[0].startswith("enum(")
    ]
    choose_int_float = by_base_and_arguments.get(
        ("function.Main.choose", ("i32", "f64"))
    )
    recursive_int = by_base_and_arguments.get(("function.Main.recursive", ("i32",)))
    method_echo_int = by_base_and_arguments.get(
        ("method.GenericCursor.echo", ("i32",))
    )
    method_echo_bool = by_base_and_arguments.get(
        ("method.GenericCursor.echo", ("bool",))
    )
    method_empty_int = by_base_and_arguments.get(
        ("method.GenericCursor.empty", ("i32",))
    )
    method_empty_float = by_base_and_arguments.get(
        ("method.GenericCursor.empty", ("f64",))
    )
    method_empty_at_int = by_base_and_arguments.get(
        ("method.GenericCursor.emptyAt", ("i32",))
    )
    if (
        identity_int is None
        or len(require_list(identity_int.get("reasons"), "identity<Int> reasons")) != 3
        or identity_float is None
        or len(require_list(identity_float.get("reasons"), "identity<Float> reasons")) != 3
        or identity_bool is None
        or identity_uint is None
        or choose_int_float is None
        or [
            require_dict(argument, "choose argument").get("parameter")
            for argument in require_list(
                choose_int_float.get("arguments"), "choose arguments"
            )
        ]
        != ["A", "B"]
        or len(identity_enums) != 3
        or any(
            require_dict(
                require_list(record.get("arguments"), "identity<enum> arguments")[0],
                "identity<enum> argument",
            ).get("representation")
            != "direct-enum"
            for record in identity_enums
        )
        or recursive_int is None
        or recursive_int.get("recursive") is not True
        or method_echo_int is None
        or method_echo_bool is None
        or method_empty_int is None
        or method_empty_float is None
        or method_empty_at_int is None
        or len(by_base_and_arguments) != 16
    ):
        raise GenericSpecializationFailure(
            "alias sharing, static/instance specialization, distinct primitive "
            "instances, or recursive closure drifted"
        )

    type_keys: list[str] = []
    type_reasons = 0
    types_by_argument: dict[str, dict[str, object]] = {}
    for value in types:
        type_record = require_dict(value, "generic enum specialization")
        type_key = require_text(type_record.get("specializationKey"), "generic enum key")
        type_digest = hashlib.sha256(type_key.encode("utf-8")).hexdigest()
        arguments = require_list(type_record.get("arguments"), "enum arguments")
        if len(arguments) != 1:
            raise GenericSpecializationFailure(
                "generic enum specialization lost its one argument"
            )
        argument_key = validate_argument(arguments[0], "T")
        types_by_argument[argument_key] = type_record
        reasons = require_list(type_record.get("reasons"), "generic enum reasons")
        type_reason_keys = [
            source_key(require_dict(reason, "generic enum reason"))
            for reason in reasons
        ]
        if (
            type_record.get("haxePath") != "GenericBox"
            or type_record.get("representation") != "tagged-union"
            or type_record.get("semanticDigestSha256") != type_digest
            or type_record.get("instanceId") != f"instance.enum.{type_digest}"
            or type_record.get("declarationId") != f"type.enum.{type_digest}"
            or type_reason_keys != sorted(type_reason_keys)
            or len(set(type_reason_keys)) != len(type_reason_keys)
        ):
            raise GenericSpecializationFailure("generic enum specialization drifted")
        type_cost = require_dict(type_record.get("codeSize"), "generic enum cost")
        if (
            type_cost.get("metric") != "typed-enum-layout-structural-units"
            or type_cost.get("constructorCount") != 2
            or type_cost.get("payloadFieldCount") != 1
            or type_cost.get("structuralUnits") != 4
        ):
            raise GenericSpecializationFailure("generic enum structural cost drifted")
        type_keys.append(type_key)
        type_reasons += len(reasons)
        recursive += int(type_record.get("recursive") is True)
    nested_type_arguments = [
        argument for argument in types_by_argument if argument.startswith("enum(")
    ]
    if (
        type_keys != sorted(type_keys)
        or len(set(type_keys)) != len(type_keys)
        or "i32" not in types_by_argument
        or len(nested_type_arguments) != 1
        or "f64" not in types_by_argument
        or len(types_by_argument) != 3
    ):
        raise GenericSpecializationFailure(
            "finite nested generic enum specialization did not remain distinct"
        )
    enum_definition_bytes = summary.get("specializedEnumDefinitionBytes")

    manifest_artifacts = require_list(
        project.manifest.get("artifacts"), "manifest artifacts"
    )
    payload_paths: list[str] = []
    specialization_addressed = False
    for value in manifest_artifacts:
        artifact = require_dict(value, "manifest artifact")
        path = require_text(artifact.get("path"), "manifest artifact path")
        content = project.artifacts.get(path)
        if content is None or artifact.get("sha256") != hashlib.sha256(content).hexdigest():
            raise GenericSpecializationFailure(f"manifest address drifted for {path!r}")
        if artifact.get("kind") in PAYLOAD_KINDS:
            payload_paths.append(path)
        if path == "hxc.specializations.json" and artifact.get("kind") == "specialization-report":
            specialization_addressed = True
    if not specialization_addressed:
        raise GenericSpecializationFailure("manifest omitted the specialization sidecar")
    payload_bytes = sum(len(project.artifacts[path]) for path in payload_paths)
    if (
        summary.get("mergedFunctionReasons") != function_reasons
        or summary.get("mergedTypeReasons") != type_reasons
        or summary.get("recursiveSpecializations") != recursive
        or summary.get("specializedFunctionDefinitionBytes") != function_bytes
        or not isinstance(enum_definition_bytes, int)
        or enum_definition_bytes <= 0
        or summary.get("estimatedSpecializationCBytes")
        != function_bytes + enum_definition_bytes
        or summary.get("generatedPayloadArtifacts") != len(payload_paths)
        or summary.get("generatedPayloadBytes") != payload_bytes
    ):
        raise GenericSpecializationFailure("specialization reason or code-size totals drifted")

    if (
        project.runtime_plan.get("status") != "analyzed-runtime-free"
        or project.runtime_plan.get("features") != []
        or project.runtime_plan.get("artifacts") != []
        or "closed-generic-specializations"
        not in require_list(project.runtime_plan.get("directDecisions"), "direct decisions")
    ):
        raise GenericSpecializationFailure("closed generics selected runtime machinery")
    for path, content in project.artifacts.items():
        if str(ROOT).encode() in content or b"\\" in content or b"hxrt" in content.lower():
            raise GenericSpecializationFailure(
                f"artifact {path!r} leaked a host path or runtime dependency"
            )


def first_difference(left: bytes, right: bytes) -> int:
    for index, (left_byte, right_byte) in enumerate(zip(left, right)):
        if left_byte != right_byte:
            return index
    return min(len(left), len(right))


def assert_artifacts_equal(
    left: dict[str, bytes], right: dict[str, bytes], label: str
) -> None:
    if left.keys() != right.keys():
        raise GenericSpecializationFailure(
            f"{label} artifact sets differ: {sorted(left)!r} != {sorted(right)!r}"
        )
    for path in left:
        if left[path] != right[path]:
            raise GenericSpecializationFailure(
                f"{label} first differs in {path!r} at byte "
                f"{first_difference(left[path], right[path])}"
            )


def alternate_locale() -> str:
    result = run_bounded_process(
        ["locale", "-a"], check=False, capture_output=True, text=True, timeout=10
    )
    available = {line.strip() for line in result.stdout.splitlines()}
    for candidate in ("C.UTF-8", "C.utf8", "en_US.UTF-8", "en_US.utf8"):
        if candidate in available:
            return candidate
    return "C"


def render_snapshot() -> dict[str, object]:
    with tempfile.TemporaryDirectory(prefix="hxc-generic-snapshot-") as temporary:
        root = Path(temporary)
        first = render_positive(root / "first")
        repeated = render_positive(root / "repeated")
        reversed_project = render_positive(
            root / "reversed", reverse=True, locale=alternate_locale()
        )
        assert_artifacts_equal(first.artifacts, repeated.artifacts, "repeated cold render")
        assert_artifacts_equal(
            first.artifacts, reversed_project.artifacts, "reverse-order/locale render"
        )
        return first.report


def check_expected_snapshot() -> None:
    actual = render_snapshot()
    expected = load_json(EXPECTED, "expected specialization report")
    if actual != expected:
        raise GenericSpecializationFailure(
            "specialization snapshot drifted; run "
            "`npm run snapshots:update -- --suite generic-specialization`"
        )


NEGATIVE_EXPECTATIONS = {
    "abstract_unsupported": (
        "Main.hx:25: characters 2-26",
        "TCall(generic-specialization:function.Main.identity:type-argument:T).field:value.abstract-carrier:class-type-argument-not-managed:UnsupportedCarrier",
    ),
    "dynamic": (
        "Main.hx:8: characters 3-25",
        "TCall(generic-specialization:function.Main.identity:type-argument:T):dynamic-type-argument",
    ),
    "open": (
        "Main.hx:7: characters 3-13",
        "TCall(generic-specialization:function.Main.phantom:open-type-argument:T)",
    ),
    "budget": (
        "Main.hx:7: characters 3-26",
        "TCall(generic-specialization-budget:64:expanding-or-excessive:function.Main.grow)",
    ),
    "type_budget": (
        "Main.hx:7: characters 2-32",
        "generic-enum-specialization-budget:64:expanding-or-excessive:Growing",
    ),
    "code_size": (
        "Main.hx:6: lines 6-8",
        "generic-specialization-code-size-budget:72-over-1",
    ),
    "virtual_method": (
        "Main.hx:4: lines 4-6",
        "virtual-slot-generic-requires-specialization:method.GenericBase.echo",
    ),
    "generic_owner_multiple_targets": (
        "Main.hx:34: characters 10-21",
        "TCall(overridden-generic-method-has-no-table-slot:method.Box.pick)",
    ),
    "generic_owner_null_argument": (
        "Main.hx:33: characters 22-30",
        "unrelated-class-reference-conversion:OptionalBox->Box",
    ),
    "constant_beside_class": (
        "Main.hx:5: characters 2-13",
        "field:mark:constant-type-argument-as-value:I3",
    ),
    "parameter_beside_class": (
        "Main.hx:10: lines 10-11",
        "TFunction(lambda-argument:value):open-class-type-parameter:pick.T",
    ),
}


def check_negative(fixture: str, *, connect: str | None = None) -> None:
    with tempfile.TemporaryDirectory(prefix=f"hxc-generic-{fixture}-") as temporary:
        output = Path(temporary) / "out"
        result = compile_fixture(fixture, output, connect=connect)
        emitted = [path for path in output.rglob("*") if path.is_file()] if output.exists() else []
    source, detail = NEGATIVE_EXPECTATIONS[fixture]
    combined = result.stdout + result.stderr
    if (
        result.returncode == 0
        or "HXC1001" not in combined
        or source not in combined
        or detail not in combined
        or emitted
    ):
        raise GenericSpecializationFailure(
            f"{fixture} did not fail closed at its exact generic boundary\n"
            f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}\n"
            f"emitted: {[str(path) for path in emitted]!r}"
        )


def check_server_isolation() -> None:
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
        wait_for_server(server, port, development_tool("haxe"), GenericSpecializationFailure)
        with tempfile.TemporaryDirectory(prefix="hxc-generic-server-") as temporary:
            root = Path(temporary)
            first = render_positive(root / "first", connect=endpoint)
            check_negative("dynamic", connect=endpoint)
            repeated = render_positive(root / "repeated", connect=endpoint)
            assert_artifacts_equal(
                first.artifacts, repeated.artifacts, "warm server after rejected request"
            )
    finally:
        server.terminate()
        try:
            server.wait(timeout=5)
        except subprocess.TimeoutExpired:
            server.kill()
            server.wait(timeout=5)


def check_conditional_sidecar_ownership() -> None:
    with tempfile.TemporaryDirectory(prefix="hxc-generic-stale-") as temporary:
        output = Path(temporary) / "out"
        render_positive(output)
        result = compile_fixture("plain", output)
        if result.returncode != 0 or result.stdout or result.stderr:
            raise GenericSpecializationFailure(
                "plain replacement compile failed\n"
                f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
            )
        manifest = load_json(output / "hxc.manifest.json", "plain compiler manifest")
        runtime_plan = load_json(output / "hxc.runtime-plan.json", "plain runtime plan")
        artifact_paths = {
            require_text(require_dict(value, "plain artifact").get("path"), "plain path")
            for value in require_list(manifest.get("artifacts"), "plain artifacts")
        }
        if (
            (output / "hxc.specializations.json").exists()
            or "hxc.specializations.json" in artifact_paths
            or "closed-generic-specializations"
            in require_list(runtime_plan.get("directDecisions"), "plain direct decisions")
        ):
            raise GenericSpecializationFailure(
                "non-generic replacement retained stale specialization ownership"
            )


def check_specialization_size_attribution() -> None:
    """Prove an ordinary enum cannot consume the generic code-size budget."""

    with tempfile.TemporaryDirectory(prefix="hxc-generic-attribution-") as temporary:
        root = Path(temporary)
        reports: dict[str, dict[str, object]] = {}
        artifacts: dict[str, dict[str, bytes]] = {}
        for fixture in ("attribution_base", "attribution_neighbor"):
            output = root / fixture
            result = compile_fixture(fixture, output)
            if result.returncode != 0 or result.stdout or result.stderr:
                raise GenericSpecializationFailure(
                    f"{fixture} compile failed or emitted diagnostics\n"
                    f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
                )
            reports[fixture] = load_json(
                output / "hxc.specializations.json",
                f"{fixture} specialization report",
            )
            artifacts[fixture] = read_artifacts(output)

    base_summary = require_dict(
        reports["attribution_base"].get("summary"), "baseline attribution summary"
    )
    neighbor_summary = require_dict(
        reports["attribution_neighbor"].get("summary"), "neighbor attribution summary"
    )
    owned_fields = (
        "functionSpecializations",
        "typeSpecializations",
        "specializedFunctionDefinitionBytes",
        "specializedEnumDefinitionBytes",
        "estimatedSpecializationCBytes",
    )
    if any(base_summary.get(field) != neighbor_summary.get(field) for field in owned_fields):
        raise GenericSpecializationFailure(
            "an unrelated ordinary enum changed specialization-owned code-size totals"
        )
    base_payload = int(base_summary.get("generatedPayloadBytes", 0))
    neighbor_payload = int(neighbor_summary.get("generatedPayloadBytes", 0))
    neighbor_c = b"\n".join(
        content
        for path, content in artifacts["attribution_neighbor"].items()
        if path.endswith((".c", ".h"))
    )
    if neighbor_payload <= base_payload or b"Unrelated" not in neighbor_c:
        raise GenericSpecializationFailure(
            "attribution neighbor did not add independently emitted ordinary-enum C"
        )


def payload_tree(project: RenderedProject) -> dict[str, bytes]:
    result: dict[str, bytes] = {}
    for value in require_list(project.manifest.get("artifacts"), "manifest artifacts"):
        artifact = require_dict(value, "manifest artifact")
        if artifact.get("kind") not in PAYLOAD_KINDS:
            continue
        path = require_text(artifact.get("path"), "payload path")
        result[path] = project.artifacts[path]
    return result


def check_profile_and_runtime_policy() -> None:
    with tempfile.TemporaryDirectory(prefix="hxc-generic-policy-") as temporary:
        root = Path(temporary)
        portable = render_positive(root / "portable")
        metal = render_positive(root / "metal", profile="metal")
        runtime_none = render_positive(root / "none", runtime="none")
    if portable.report != metal.report or portable.report != runtime_none.report:
        raise GenericSpecializationFailure(
            "profile or runtime policy changed the specialization report"
        )
    assert_artifacts_equal(
        payload_tree(portable), payload_tree(metal), "portable/metal payload"
    )
    assert_artifacts_equal(
        payload_tree(portable), payload_tree(runtime_none), "auto/none payload"
    )
    if (
        portable.runtime_plan.get("resolvedPolicy") != "auto"
        or metal.runtime_plan.get("resolvedPolicy") != "minimal"
        or runtime_none.runtime_plan.get("resolvedPolicy") != "none"
    ):
        raise GenericSpecializationFailure(
            "generic specialization runtime-policy provenance drifted"
        )


def check_nominal_abstract_record(requested_toolchain: str) -> None:
    """Prove one nominal String field through Eval, HxcIR validation, C, and execution."""

    eval_result = run_bounded_process(
        [
            development_tool("haxe"),
            "--cwd",
            str(FIXTURES / "abstract_record"),
            "build.hxml",
            "--interp",
        ],
        cwd=ROOT,
        env={**os.environ, "HAXE_NO_SERVER": "1", "LC_ALL": "C"},
        check=False,
        capture_output=True,
        text=True,
        timeout=30,
    )
    if eval_result.returncode != 0 or eval_result.stdout or eval_result.stderr:
        raise GenericSpecializationFailure(
            "nominal-abstract record Eval oracle failed\n"
            f"stdout:\n{eval_result.stdout}\nstderr:\n{eval_result.stderr}"
        )

    compilers = native_compilers(requested_toolchain)
    with tempfile.TemporaryDirectory(prefix="hxc-generic-abstract-record-") as temporary:
        root = Path(temporary)
        projects: dict[str, RenderedProject] = {}
        for layout in ("split", "package", "unity"):
            projects[layout] = render_nominal_abstract_record(root / layout, layout=layout)
        repeated = render_nominal_abstract_record(root / "unity-repeated", layout="unity")
        assert_artifacts_equal(
            projects["unity"].artifacts,
            repeated.artifacts,
            "repeated nominal-abstract unity render",
        )

        for layout, project in projects.items():
            functions = require_list(
                project.report.get("functionSpecializations"),
                f"{layout} nominal-abstract functions",
            )
            types = require_list(
                project.report.get("typeSpecializations"),
                f"{layout} nominal-abstract types",
            )
            if len(functions) != 1 or types:
                raise GenericSpecializationFailure(
                    f"{layout} nominal-abstract specialization set drifted"
                )
            function = require_dict(functions[0], f"{layout} nominal-abstract function")
            arguments = require_list(
                function.get("arguments"), f"{layout} nominal-abstract arguments"
            )
            if len(arguments) != 1:
                raise GenericSpecializationFailure(
                    f"{layout} nominal-abstract specialization lost its argument"
                )
            argument = require_dict(arguments[0], f"{layout} nominal-abstract argument")
            key = require_text(argument.get("key"), f"{layout} nominal-abstract key")
            if (
                function.get("baseFunctionId") != "function.Main.identity"
                or argument.get("parameter") != "T"
                or argument.get("representation") != "direct-record"
                or argument.get("displayName") != "{assetPack:LogicalPath}"
                or "transparent-abstract(" not in key
                or "LogicalPath" not in key
                or "string(utf8-scalar-indexed)" not in key
            ):
                raise GenericSpecializationFailure(
                    f"{layout} nominal identity or String carrier drifted: {argument!r}"
                )
            specialization_key = require_text(
                function.get("specializationKey"),
                f"{layout} nominal-abstract specialization key",
            )
            digest = hashlib.sha256(specialization_key.encode("utf-8")).hexdigest()
            if (
                function.get("semanticDigestSha256") != digest
                or function.get("instanceId") != f"function.specialization.{digest}"
            ):
                raise GenericSpecializationFailure(
                    f"{layout} nominal-abstract full-key identity drifted"
                )
            if (
                project.runtime_plan.get("status") != "analyzed-runtime-features"
                or project.runtime_plan.get("features")
                != ["runtime-base", "string-literal"]
                or project.runtime_plan.get("artifacts")
                != [
                    "runtime/include/hxrt/base.h",
                    "runtime/include/hxrt/string_literal.h",
                ]
            ):
                raise GenericSpecializationFailure(
                    f"{layout} nominal-abstract record selected unexpected runtime support"
                )
            direct = require_list(
                project.runtime_plan.get("directDecisions"),
                f"{layout} nominal-abstract direct decisions",
            )
            if not {
                "closed-anonymous-value-records",
                "closed-generic-specializations",
                "direct-utf8-string-literals",
            }.issubset(set(direct)):
                raise GenericSpecializationFailure(
                    f"{layout} nominal-abstract direct decisions are incomplete"
                )
            payload = b"\n".join(
                content
                for path, content in sorted(project.artifacts.items())
                if path.endswith((".h", ".c"))
            )
            if (
                b"struct hxc_AssetRecord" not in payload
                or b"hxc_string hxc_assetPack" not in payload
                or str(ROOT).encode() in payload
            ):
                raise GenericSpecializationFailure(
                    f"{layout} generated C lost its readable record/String shape"
                )

            build = require_dict(project.manifest.get("build"), f"{layout} build plan")
            output = root / layout
            sources = [
                output / require_text(value, f"{layout} build source")
                for value in require_list(build.get("sources"), f"{layout} build sources")
            ]
            includes = [
                output / require_text(value, f"{layout} include directory")
                for value in require_list(
                    build.get("includeDirectories"),
                    f"{layout} include directories",
                )
            ]
            for family, compiler in compilers:
                executable = root / f"abstract-record-{layout}-{family}"
                compiled = run_bounded_process(
                    [
                        compiler,
                        *STRICT_FLAGS,
                        "-O0",
                        *(f"-I{path}" for path in includes),
                        *(str(path) for path in sources),
                        "-o",
                        str(executable),
                    ],
                    cwd=ROOT,
                    check=False,
                    capture_output=True,
                    text=True,
                    timeout=60,
                )
                if compiled.returncode != 0 or compiled.stdout or compiled.stderr:
                    raise GenericSpecializationFailure(
                        f"{family} rejected {layout} nominal-abstract generated C\n"
                        f"stdout:\n{compiled.stdout}\nstderr:\n{compiled.stderr}"
                    )
                executed = run_bounded_process(
                    [str(executable)],
                    cwd=ROOT,
                    check=False,
                    capture_output=True,
                    timeout=10,
                )
                if executed.returncode != 0 or executed.stdout or executed.stderr:
                    raise GenericSpecializationFailure(
                        f"{family} {layout} nominal-abstract executable drifted: "
                        f"exit={executed.returncode}, stdout={executed.stdout!r}, "
                        f"stderr={executed.stderr!r}"
                    )


def native_compilers(requested_toolchain: str) -> list[tuple[str, str]]:
    found: list[tuple[str, str]] = []
    families: set[str] = set()
    requested_families = (
        ("gcc", "clang")
        if requested_toolchain == "auto"
        else (requested_toolchain,)
    )
    for requested in requested_families:
        command = resolve_compiler(requested)
        if command is None:
            if requested_toolchain != "auto":
                raise GenericSpecializationFailure(
                    f"required identity-matching {requested} command is unavailable"
                )
            print(
                f"generic-specialization: SKIP optional {requested}: "
                "identity-matching command unavailable"
            )
            continue
        family = compiler_family(command)
        if family not in families:
            found.append((family, command))
            families.add(family)
    if not found and requested_toolchain == "auto":
        cc = shutil.which("cc")
        family = None if cc is None else compiler_family(cc)
        if cc is not None and family is not None:
            found.append((family, cc))
    if not found:
        raise GenericSpecializationFailure("no identity-matching C11 compiler is available")
    return found


def check_closed_owner_specialization(requested_toolchain: str) -> None:
    """Prove closed class and abstract owners without traversal-order shortcuts."""

    fixtures = ("closed_owner", "abstract_owner")
    for fixture in fixtures:
        result = run_bounded_process(
            [
                development_tool("haxe"),
                "--cwd",
                str(FIXTURES / fixture),
                "build.hxml",
                "--interp",
            ],
            cwd=ROOT,
            env={**os.environ, "HAXE_NO_SERVER": "1", "LC_ALL": "C"},
            check=False,
            capture_output=True,
            text=True,
            timeout=30,
        )
        if result.returncode != 0 or result.stdout or result.stderr:
            raise GenericSpecializationFailure(
                f"{fixture} Eval oracle failed\n"
                f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
            )

    compilers = native_compilers(requested_toolchain)
    with tempfile.TemporaryDirectory(prefix="hxc-generic-owners-") as temporary:
        root = Path(temporary)
        for fixture in fixtures:
            reference_functions: list[object] | None = None
            for layout in ("split", "package", "unity"):
                output = root / f"{fixture}-{layout}"
                result = compile_fixture(fixture, output, layout=layout)
                if result.returncode != 0 or result.stdout or result.stderr:
                    raise GenericSpecializationFailure(
                        f"{fixture} {layout} compile failed or emitted diagnostics\n"
                        f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
                    )
                report = load_json(
                    output / "hxc.specializations.json",
                    f"{fixture} {layout} specialization report",
                )
                functions = require_list(
                    report.get("functionSpecializations"),
                    f"{fixture} {layout} function specializations",
                )
                if reference_functions is None:
                    reference_functions = functions
                elif functions != reference_functions:
                    raise GenericSpecializationFailure(
                        f"{fixture} specialization identities changed in {layout} layout"
                    )
                validate_owner_specializations(fixture, functions, output)
                compile_owner_project(fixture, layout, output, root, compilers)


def validate_owner_specializations(
    fixture: str, functions: list[object], output: Path
) -> None:
    """Check full report keys and the exact carrier selected by one owner fixture."""

    by_base: dict[str, set[tuple[str, ...]]] = {}
    for value in functions:
        record = require_dict(value, f"{fixture} function specialization")
        base = require_text(record.get("baseFunctionId"), f"{fixture} base function")
        key = require_text(record.get("specializationKey"), f"{fixture} key")
        digest = hashlib.sha256(key.encode("utf-8")).hexdigest()
        prefix = "constructor" if base.startswith("constructor.") else "function"
        if (
            record.get("semanticDigestSha256") != digest
            or record.get("instanceId") != f"{prefix}.specialization.{digest}"
        ):
            raise GenericSpecializationFailure(
                f"{fixture} full-key specialization identity drifted for {base}"
            )
        argument_keys = tuple(
            validate_argument(argument)
            for argument in require_list(record.get("arguments"), f"{fixture} arguments")
        )
        by_base.setdefault(base, set()).add(argument_keys)

    if fixture == "closed_owner":
        expected_arguments = {("i32",), ("class(7:Payload0:)",)}
        expected = {
            "constructor.Box": expected_arguments,
            "method.Box.get": expected_arguments,
            "method.Box.replace": expected_arguments,
        }
        if by_base != expected:
            raise GenericSpecializationFailure(
                "closed generic class owner lost primitive/managed constructor or method closure"
            )
    else:
        expected = {
            "function._Main.FirstBox_Impl_._hx_new": {("i32",)},
            "function._Main.FirstBox_Impl_.copyData": {("i32",)},
            "function._Main.FirstBox_Impl_.first": {("i32",)},
        }
        if by_base != expected:
            raise GenericSpecializationFailure(
                "generic abstract implementation lost its owner argument"
            )

    payload = b"\n".join(
        path.read_bytes()
        for path in sorted(output.rglob("*"))
        if path.is_file() and path.suffix in (".c", ".h")
    )
    if fixture == "closed_owner":
        if (
            len(re.findall(rb"struct hxc_Box_h[0-9a-f]+ \{", payload)) != 2
            or b"struct hxc_Payload *hxc_value" not in payload
            or b"int32_t hxc_value" not in payload
            or b"HXC_TYPE_DESCRIPTOR_HAS_TRACE" not in payload
        ):
            raise GenericSpecializationFailure(
                "closed generic class owner lost exact primitive/managed C layouts"
            )
    elif (
        b"struct hxc_FirstBox" in payload
        or b"struct hxc_array_ref *hxc_Main_FirstBox_Impl_hx_new" not in payload
        or b"hxc_array_ref_get_copy" not in payload
    ):
        raise GenericSpecializationFailure(
            "generic abstract owner stopped using its typed Array carrier"
        )


def compile_owner_project(
    fixture: str,
    layout: str,
    output: Path,
    root: Path,
    compilers: list[tuple[str, str]],
) -> None:
    """Compile and execute one focused owner project under each required family."""

    manifest = load_json(output / "hxc.manifest.json", f"{fixture} manifest")
    build = require_dict(manifest.get("build"), f"{fixture} build plan")
    sources = [
        output / require_text(value, f"{fixture} build source")
        for value in require_list(build.get("sources"), f"{fixture} build sources")
    ]
    includes = [
        output / require_text(value, f"{fixture} include directory")
        for value in require_list(
            build.get("includeDirectories"), f"{fixture} include directories"
        )
    ]
    for family, compiler in compilers:
        executable = root / f"{fixture}-{layout}-{family}"
        compiled = run_bounded_process(
            [
                compiler,
                *STRICT_FLAGS,
                "-O0",
                *(f"-I{path}" for path in includes),
                *(str(path) for path in sources),
                "-o",
                str(executable),
            ],
            cwd=ROOT,
            check=False,
            capture_output=True,
            text=True,
            timeout=60,
        )
        if compiled.returncode != 0 or compiled.stdout or compiled.stderr:
            raise GenericSpecializationFailure(
                f"{family} rejected {fixture} {layout} generated C\n"
                f"stdout:\n{compiled.stdout}\nstderr:\n{compiled.stderr}"
            )
        executed = run_bounded_process(
            [str(executable)],
            cwd=ROOT,
            check=False,
            capture_output=True,
            timeout=10,
        )
        if executed.returncode != 0 or executed.stdout or executed.stderr:
            raise GenericSpecializationFailure(
                f"{family} {fixture} {layout} executable drifted: "
                f"exit={executed.returncode}, stdout={executed.stdout!r}, "
                f"stderr={executed.stderr!r}"
            )


def check_native(requested_toolchain: str) -> list[str]:
    compilers = native_compilers(requested_toolchain)
    with tempfile.TemporaryDirectory(prefix="hxc-generic-native-") as temporary:
        root = Path(temporary)
        for layout in ("split", "package", "unity"):
            output = root / layout
            project = render_positive(output, layout=layout)
            build = require_dict(
                project.manifest.get("build"), f"{layout} manifest build plan"
            )
            sources = [
                output / require_text(value, f"{layout} build source")
                for value in require_list(build.get("sources"), f"{layout} build sources")
            ]
            includes = [
                output / require_text(value, f"{layout} include directory")
                for value in require_list(
                    build.get("includeDirectories"),
                    f"{layout} include directories",
                )
            ]
            for family, compiler in compilers:
                for optimization in ("O0", "O2"):
                    executable = root / f"program-{layout}-{family}-{optimization}"
                    command = [
                        compiler,
                        *STRICT_FLAGS,
                        f"-{optimization}",
                        *(f"-I{path}" for path in includes),
                        *(str(path) for path in sources),
                        "-o",
                        str(executable),
                    ]
                    compiled = run_bounded_process(
                        command,
                        cwd=ROOT,
                        check=False,
                        capture_output=True,
                        text=True,
                        timeout=60,
                    )
                    if compiled.returncode != 0 or compiled.stdout or compiled.stderr:
                        raise GenericSpecializationFailure(
                            f"{family} {optimization} rejected {layout} generated generic C\n"
                            f"stdout:\n{compiled.stdout}\nstderr:\n{compiled.stderr}"
                        )
                    executed = run_bounded_process(
                        [str(executable)],
                        cwd=ROOT,
                        check=False,
                        capture_output=True,
                        timeout=10,
                    )
                    if executed.returncode != 0 or executed.stdout or executed.stderr:
                        raise GenericSpecializationFailure(
                            f"{family} {optimization} {layout} generic executable drifted: "
                            f"exit={executed.returncode}, stdout={executed.stdout!r}, "
                            f"stderr={executed.stderr!r}"
                        )
    return [family for family, _ in compilers]


def parse_args(arguments: Iterable[str]) -> argparse.Namespace:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--toolchain", choices=("auto", "gcc", "clang"), default="auto")
    parser.add_argument("--native-only", action="store_true")
    return parser.parse_args(list(arguments))


def main(arguments: Iterable[str] = ()) -> int:
    args = parse_args(arguments)
    try:
        validate_schema_document()
        if args.native_only:
            families = check_native(args.toolchain)
            print(
                "generic-specialization: OK: required "
                f"{'/'.join(families)} closed-generic C11 O0/O2 matrix passed"
            )
            return 0
        check_structural_type_identity()
        check_declaration_names()
        check_declaration_facts()
        check_declaration_change_on_server()
        check_expected_snapshot()
        for fixture in NEGATIVE_EXPECTATIONS:
            check_negative(fixture)
        check_closed_owner_specialization(args.toolchain)
        check_nominal_abstract_record(args.toolchain)
        check_server_isolation()
        check_conditional_sidecar_ownership()
        check_specialization_size_attribution()
        check_profile_and_runtime_policy()
        families = check_native(args.toolchain)
    except (
        GenericSpecializationFailure,
        OSError,
        subprocess.TimeoutExpired,
        UnicodeError,
        json.JSONDecodeError,
    ) as error:
        print(f"generic-specialization: ERROR: {error}", file=os.sys.stderr)
        return 1
    print(
        "generic-specialization: OK: closed primitive/function/enum/Array/record identities, "
        "closed class owners, nominal abstracts with admitted carriers, "
        "alias sharing, finite recursion, full-key collision checks, bounded code-size "
        f"reports, ordinary-enum attribution isolation, exact dynamic/open/interface-carrier/multiple-target/function/type-count/code-size HXC1001, stale ownership, profile/policy isolation, and strict "
        f"{'/'.join(families)} C11 O0/O2 passed"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main(os.sys.argv[1:]))
