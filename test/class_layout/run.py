#!/usr/bin/env python3
"""Prove private concrete-class layout, safe upcasts, and fail-closed edges."""

from __future__ import annotations

import argparse
import copy
import difflib
import json
import os
import re
import signal
import shutil
import subprocess
import sys
import tempfile
from collections.abc import Iterable
from dataclasses import replace
from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]
HXML = Path(__file__).with_name("class_layout.hxml")
FIXTURES = Path(__file__).with_name("fixtures")
POSITIVE = FIXTURES / "positive"
NATIVE = Path(__file__).with_name("native")
EXPECTED = Path(__file__).with_name("expected")
REPORT_PREFIX = "HXC_CLASS_LAYOUT="
STATIC_REPORT_PREFIX = "HXC_STATIC_INITIALIZATION="
BORROWED_CHILD = FIXTURES / "borrowed_child"
BORROWED_CHILD_ESCAPE = FIXTURES / "borrowed_child_escape"
PRODUCTION_FILES = {
    "LICENSES/HAXE-C-OUTPUT-SUPPORT-MIT.txt",
    "_GeneratedFiles.json",
    "cmake/CMakeLists.txt",
    "hxc.abi.json",
    "hxc.initialization-plan.json",
    "hxc.manifest.json",
    "hxc.runtime-plan.json",
    "hxc.stdlib-report.json",
    "hxc.symbols.json",
    "include/hxc/program.h",
    "meson.build",
    "runtime/include/hxrt/allocator.h",
    "runtime/include/hxrt/base.h",
    "runtime/include/hxrt/gc.h",
    "runtime/include/hxrt/object.h",
    "runtime/include/hxrt/status.h",
    "runtime/src/allocator.c",
    "runtime/src/gc.c",
    "runtime/src/object.c",
    "src/program.c",
}
RUNTIME_FEATURES = ["runtime-base", "status", "alloc", "object", "gc"]
RUNTIME_ARTIFACTS = [
    "runtime/include/hxrt/allocator.h",
    "runtime/include/hxrt/base.h",
    "runtime/include/hxrt/gc.h",
    "runtime/include/hxrt/object.h",
    "runtime/include/hxrt/status.h",
    "runtime/src/allocator.c",
    "runtime/src/gc.c",
    "runtime/src/object.c",
]
RUNTIME_SOURCES = (
    "runtime/src/allocator.c",
    "runtime/src/gc.c",
    "runtime/src/object.c",
)

if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))
from scripts.test.bounded_process import run as run_bounded_process  # noqa: E402


from scripts.test.compiler_discovery import sanitizer_execution_environment  # noqa: E402

from scripts.test.c_fixture_harness import (  # noqa: E402
    C11_STRICT_FLAGS,
    CFixtureFailure,
    CFixtureProject,
    report_json,
    resolve_toolchains,
    run_c_fixture_corpus,
    validate_report,
)


CXX_STRICT_FLAGS = (
    "-std=c++17",
    "-Wall",
    "-Wextra",
    "-Werror",
    "-pedantic",
    "-Wshadow",
    "-Wconversion",
    "-Wsign-conversion",
    "-Wundef",
    "-Wformat=2",
    "-Wimplicit-fallthrough",
    "-Wcast-align",
    "-Wcast-qual",
)
CXX_COMMANDS = {"gcc": "g++", "clang": "clang++"}
SANITIZER_FLAGS = (
    "-fsanitize=address,undefined",
    "-fno-sanitize-recover=all",
    "-fno-omit-frame-pointer",
)
REQUIRED_COVERAGE = frozenset(
    {
        "base-prefix-layout",
        "c-consumer",
        "checked-field-access",
        "class-reference-equality",
        "cpp-consumer",
        "dominating-receiver-guards",
        "empty-class-layout",
        "generated-executable",
        "null-preserving-upcast",
        "null-receiver-abort",
        "private-layout",
        "precise-gc",
    }
)


class ClassLayoutFailure(RuntimeError):
    pass


def development_tool(name: str) -> str:
    local = ROOT / "node_modules/.bin" / name
    return str(local) if local.is_file() else name


def haxe_environment() -> dict[str, str]:
    environment = os.environ.copy()
    environment["HAXE_NO_SERVER"] = "1"
    return environment


def render(
    label: str, *, reverse: bool = False, profile: str = "portable"
) -> tuple[str, dict[str, object]]:
    if profile not in ("portable", "metal"):
        raise ClassLayoutFailure(f"unknown class-layout profile {profile!r}")
    command = [development_tool("haxe"), str(HXML)]
    if reverse:
        command.extend(["-D", "class_layout_reverse_input"])
    if profile == "metal":
        command.extend(["-D", "class_layout_profile=metal"])
    result = run_bounded_process(
        command,
        cwd=ROOT,
        env=haxe_environment(),
        check=False,
        capture_output=True,
        text=True,
        timeout=30,
    )
    lines = [line for line in result.stdout.splitlines() if line.startswith(REPORT_PREFIX)]
    if result.returncode != 0 or result.stderr or len(lines) != 1:
        raise ClassLayoutFailure(
            f"{label} emitted an invalid report\nexit={result.returncode}\n"
            f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
        )
    payload = lines[0][len(REPORT_PREFIX) :]
    report = json.loads(payload)
    if not isinstance(report, dict):
        raise ClassLayoutFailure(f"{label} report is not an object")
    return payload, report


def required_text(report: dict[str, object], key: str) -> str:
    value = report.get(key)
    if not isinstance(value, str):
        raise ClassLayoutFailure(f"class-layout report field {key!r} must be text")
    return value


def object_records(report: dict[str, object], key: str) -> list[dict[str, object]]:
    value = report.get(key)
    if not isinstance(value, list) or not all(isinstance(item, dict) for item in value):
        raise ClassLayoutFailure(f"class-layout report omitted {key!r} records")
    return value


def source_records(report: dict[str, object]) -> dict[str, str]:
    records = object_records(report, "sources")
    result: dict[str, str] = {}
    ordered: list[str] = []
    for record in records:
        path = record.get("path")
        content = record.get("content")
        if not isinstance(path, str) or not isinstance(content, str):
            raise ClassLayoutFailure(f"malformed class-layout source record: {record!r}")
        if (
            path in result
            or path.startswith("/")
            or "\\" in path
            or any(part in ("", ".", "..") for part in path.split("/"))
        ):
            raise ClassLayoutFailure(f"unsafe or duplicate source path {path!r}")
        ordered.append(path)
        result[path] = content
    if ordered != sorted(ordered, key=lambda value: value.encode("utf-8")):
        raise ClassLayoutFailure("class-layout source records are not UTF-8 ordered")
    return result


def class_map(report: dict[str, object]) -> dict[str, dict[str, object]]:
    records = object_records(report, "classes")
    result: dict[str, dict[str, object]] = {}
    for record in records:
        path = record.get("haxePath")
        if not isinstance(path, str) or path in result:
            raise ClassLayoutFailure("class-layout report has missing or duplicate Haxe paths")
        result[path] = record
    expected = {"EmptyBase", "EmptyLeaf", "RootRecord", "MiddleRecord", "LeafRecord"}
    if set(result) != expected:
        raise ClassLayoutFailure(f"class-layout nominal set drifted: {sorted(result)!r}")
    return result


def field_map(record: dict[str, object]) -> dict[str, dict[str, object]]:
    fields = record.get("fields")
    if not isinstance(fields, list) or not all(isinstance(field, dict) for field in fields):
        raise ClassLayoutFailure("class-layout field records are malformed")
    result: dict[str, dict[str, object]] = {}
    for field in fields:
        name = field.get("semanticName")
        if not isinstance(name, str) or name in result:
            raise ClassLayoutFailure("class-layout field semantic names are invalid")
        result[name] = field
    return result


def function_map(report: dict[str, object]) -> dict[str, str]:
    result: dict[str, str] = {}
    for record in object_records(report, "functions"):
        semantic = record.get("semanticName")
        c_name = record.get("cName")
        if (
            not isinstance(semantic, str)
            or not isinstance(c_name, str)
            or not c_name
            or semantic in result
        ):
            raise ClassLayoutFailure("class-layout function records are malformed")
        result[semantic] = c_name
    expected = {
        f"ClassLayoutFixture.{name}"
        for name in (
            "asEmptyBase",
            "asMiddle",
            "asRoot",
            "branchProofDoesNotEscape",
            "different",
            "isNull",
            "main",
            "readInherited",
            "readPeer",
            "readRoot",
            "readScore",
            "same",
            "sumAcrossBranch",
            "writeInherited",
            "writePeer",
        )
    }
    if set(result) != expected:
        raise ClassLayoutFailure("class-layout function inventory drifted")
    return result


def required_identifier(record: dict[str, object], key: str, owner: str) -> str:
    value = record.get(key)
    if not isinstance(value, str) or not value:
        raise ClassLayoutFailure(f"{owner} omitted finalized identifier {key!r}")
    return value


def contract_names(report: dict[str, object]) -> dict[str, str]:
    classes = class_map(report)
    root = classes["RootRecord"]
    middle = classes["MiddleRecord"]
    leaf = classes["LeafRecord"]
    empty_base = classes["EmptyBase"]
    empty_leaf = classes["EmptyLeaf"]
    root_fields = field_map(root)
    middle_fields = field_map(middle)
    leaf_fields = field_map(leaf)
    if (
        list(root_fields) != ["rootValue"]
        or list(middle_fields) != ["enabled"]
        or list(leaf_fields) != ["score", "peer"]
        or root_fields["rootValue"].get("type") != "i32"
        or middle_fields["enabled"].get("type") != "bool"
        or leaf_fields["score"].get("type") != "f64"
        or leaf_fields["peer"].get("type")
        != f"nullable-instance:{root.get('instanceId')}"
        or any(field.get("mutable") is not True for field in (*root_fields.values(), *middle_fields.values(), *leaf_fields.values()))
    ):
        raise ClassLayoutFailure("source-order class storage contract drifted")
    if (
        root.get("baseInstanceId") is not None
        or middle.get("baseInstanceId") != root.get("instanceId")
        or leaf.get("baseInstanceId") != middle.get("instanceId")
        or empty_base.get("baseInstanceId") is not None
        or empty_leaf.get("baseInstanceId") != empty_base.get("instanceId")
        or root.get("emptyAnchor") is not None
        or middle.get("emptyAnchor") is not None
        or leaf.get("emptyAnchor") is not None
        or empty_leaf.get("emptyAnchor") is not None
    ):
        raise ClassLayoutFailure("base-first or empty-class representation drifted")
    functions = function_map(report)
    names = {
        "root_tag": required_identifier(root, "cTag", "RootRecord"),
        "root_value": required_identifier(root_fields["rootValue"], "cName", "RootRecord.rootValue"),
        "middle_tag": required_identifier(middle, "cTag", "MiddleRecord"),
        "middle_base": required_identifier(middle, "baseMember", "MiddleRecord"),
        "middle_enabled": required_identifier(middle_fields["enabled"], "cName", "MiddleRecord.enabled"),
        "leaf_tag": required_identifier(leaf, "cTag", "LeafRecord"),
        "leaf_base": required_identifier(leaf, "baseMember", "LeafRecord"),
        "leaf_score": required_identifier(leaf_fields["score"], "cName", "LeafRecord.score"),
        "leaf_peer": required_identifier(leaf_fields["peer"], "cName", "LeafRecord.peer"),
        "empty_base_tag": required_identifier(empty_base, "cTag", "EmptyBase"),
        "empty_base_anchor": required_identifier(empty_base, "emptyAnchor", "EmptyBase"),
        "empty_leaf_tag": required_identifier(empty_leaf, "cTag", "EmptyLeaf"),
        "empty_leaf_base": required_identifier(empty_leaf, "baseMember", "EmptyLeaf"),
    }
    for semantic, c_name in functions.items():
        names["fn_" + semantic.rsplit(".", 1)[1]] = c_name
    return names


def function_section(hxcir: str, field: str) -> str:
    start_marker = f'  function "function.ClassLayoutFixture.{field}"'
    end_marker = f'  end function "function.ClassLayoutFixture.{field}"'
    start = hxcir.find(start_marker)
    end = hxcir.find(end_marker, start)
    if start == -1 or end == -1:
        raise ClassLayoutFailure(f"HxcIR omitted function {field}")
    return hxcir[start : end + len(end_marker)]


def null_check_count(hxcir_function: str) -> int:
    """Count semantic null-check instructions, excluding their descriptive IDs."""
    return hxcir_function.count(" result=- null-check value=")


def c_function_section(source: str, c_name: str) -> str:
    """Return one generated C definition so structural checks stay function-local."""
    cursor = 0
    while True:
        name = source.find(c_name + "(", cursor)
        if name == -1:
            raise ClassLayoutFailure(f"generated C omitted function {c_name}")
        opening = source.find("{", name)
        semicolon = source.find(";", name)
        if opening != -1 and (semicolon == -1 or opening < semicolon):
            depth = 0
            for index in range(opening, len(source)):
                if source[index] == "{":
                    depth += 1
                elif source[index] == "}":
                    depth -= 1
                    if depth == 0:
                        start = source.rfind("\n", 0, name) + 1
                        return source[start : index + 1]
            raise ClassLayoutFailure(f"generated C function {c_name} has no closing brace")
        cursor = name + len(c_name) + 1


def validate(report: dict[str, object], *, profile: str = "portable") -> None:
    if (
        report.get("schemaVersion") != 1
        or report.get("status") != "concrete-private-class-layouts-with-precise-managed-graph"
        or report.get("profile") != profile
        or report.get("runtimeFeatures") != RUNTIME_FEATURES
        or report.get("runtimeArtifacts") != RUNTIME_ARTIFACTS
    ):
        raise ClassLayoutFailure(f"class-layout report contract drifted for {profile}")
    names = contract_names(report)
    hxcir = required_text(report, "hxcir")
    header = required_text(report, "header")
    sources = source_records(report)
    if set(sources) != {"src/program.c"}:
        raise ClassLayoutFailure(f"class-layout source partition drifted: {sorted(sources)!r}")
    source = sources["src/program.c"]
    for label, value in (("HxcIR", hxcir), ("header", header), ("source", source)):
        if str(ROOT) in value or "\\" in value:
            raise ClassLayoutFailure(f"{label} leaked a host path")
    if (
        hxcir.count(" kind=class ") != 5
        or hxcir.count(' header=runtime("gc")') != 5
        or hxcir.count(' representation=managed("gc") ') != 5
        or " header=none" in hxcir
        or " representation=direct " in hxcir
    ):
        raise ClassLayoutFailure(
            "HxcIR lost the stable managed representation required by returned classes"
        )
    if "#include <hxrt/gc.h>" not in header:
        raise ClassLayoutFailure("managed class header omitted its exact GC contract")
    inherited = function_section(hxcir, "readInherited")
    if (
        inherited.find("null-check") == -1
        or inherited.find('load place=field(dereference("parameter.0"),"rootValue")') == -1
        or inherited.find("null-check") > inherited.find("load place=field")
    ):
        raise ClassLayoutFailure("inherited field access lost its explicit null proof")
    if null_check_count(function_section(hxcir, "writeInherited")) != 1:
        raise ClassLayoutFailure("same-block receiver checks were not coalesced")
    if null_check_count(function_section(hxcir, "writePeer")) != 1:
        raise ClassLayoutFailure("same-block nullable-field checks were not coalesced")
    if null_check_count(function_section(hxcir, "sumAcrossBranch")) != 1:
        raise ClassLayoutFailure("entry receiver proof did not dominate branch and join reads")
    branch_join = function_section(hxcir, "branchProofDoesNotEscape")
    if null_check_count(branch_join) != 4:
        raise ClassLayoutFailure("branch-local receiver proofs escaped through an uncertain join")
    upcast = function_section(hxcir, "asRoot")
    if "convert value=" not in upcast or "kind=representation" not in upcast or "implementation=static" not in upcast:
        raise ClassLayoutFailure("derived-to-base conversion lost its inspectable representation step")
    if 'operation="haxe.class-reference.equal"' not in function_section(hxcir, "same") or 'operation="haxe.class-reference.not-equal"' not in function_section(hxcir, "different"):
        raise ClassLayoutFailure("class reference equality lost identity semantics")
    for name in (
        names["root_tag"],
        names["middle_tag"],
        names["leaf_tag"],
        names["empty_base_tag"],
        names["empty_leaf_tag"],
    ):
        if f"struct {name};" not in header or f"struct {name} {{" not in header:
            raise ClassLayoutFailure(f"private header omitted forward/complete class {name}")
    middle_definition = header[header.find(f"struct {names['middle_tag']} {{") :]
    leaf_definition = header[header.find(f"struct {names['leaf_tag']} {{") :]
    if (
        middle_definition.find(names["middle_base"]) > middle_definition.find(names["middle_enabled"])
        or leaf_definition.find(names["leaf_base"]) > leaf_definition.find(names["leaf_score"])
        or leaf_definition.find(names["leaf_score"]) > leaf_definition.find(names["leaf_peer"])
        or f"unsigned char {names['empty_base_anchor']};" not in header
        or "#include <stddef.h>" not in header
        or "#include <stdlib.h>" not in header
    ):
        raise ClassLayoutFailure("base-first private struct/header contract drifted")
    root_upcast = names["fn_asRoot"]
    if (
        source.count("_Static_assert(") < 20
        or source.count("offsetof(") < 10
        or source.count("abort();") < 6
        or f"{root_upcast}(" not in source
        or "== NULL ? NULL : &" not in source
        or f".{names['leaf_base']}.{names['middle_base']}" not in source
        or "int main(void)" not in source
    ):
        raise ClassLayoutFailure("structural class CAST emission/layout assertions drifted")
    for key in ("fn_writeInherited", "fn_writePeer", "fn_sumAcrossBranch"):
        if c_function_section(source, names[key]).count("== NULL") != 1:
            raise ClassLayoutFailure(
                f"generated C did not retain exactly one dominating null guard in {key}"
            )
    if c_function_section(source, names["fn_branchProofDoesNotEscape"]).count("== NULL") != 4:
        raise ClassLayoutFailure("generated C incorrectly reused a branch-local receiver guard")
    symbols = report.get("symbols")
    if not isinstance(symbols, dict) or symbols.get("algorithm") != "hxc-c-symbol-v3":
        raise ClassLayoutFailure("class-layout report omitted its finalized symbol table")


def normalized_profile(report: dict[str, object]) -> dict[str, object]:
    value = copy.deepcopy(report)
    value["profile"] = "<profile>"
    hxcir = value.get("hxcir")
    if isinstance(hxcir, str):
        value["hxcir"] = hxcir.replace('profile="portable"', 'profile="<profile>"').replace(
            'profile="metal"', 'profile="<profile>"'
        )
    return value


def snapshot_values(report: dict[str, object]) -> dict[str, object]:
    return {
        "classes.hxcir": required_text(report, "hxcir"),
        "program.h": required_text(report, "header"),
        "program.c": source_records(report)["src/program.c"],
        "classes.json": object_records(report, "classes"),
        "functions.json": object_records(report, "functions"),
        "symbols.json": report.get("symbols"),
    }


def difference(expected: str, actual: str, name: str) -> str:
    return "".join(
        difflib.unified_diff(
            expected.splitlines(keepends=True),
            actual.splitlines(keepends=True),
            fromfile=f"expected/{name}",
            tofile=f"actual/{name}",
        )
    )


def check_snapshots(report: dict[str, object]) -> None:
    for name, actual in snapshot_values(report).items():
        path = EXPECTED / name
        if not path.is_file():
            raise ClassLayoutFailure(
                "class-layout snapshots are missing; run "
                "npm run snapshots:update -- --suite class-layout"
            )
        if name.endswith(".json"):
            expected = json.loads(path.read_text(encoding="utf-8"))
            if actual != expected:
                raise ClassLayoutFailure(f"{name} semantic snapshot drifted")
        else:
            if not isinstance(actual, str):
                raise ClassLayoutFailure(f"{name} snapshot is not text")
            expected = path.read_text(encoding="utf-8")
            if actual != expected:
                raise ClassLayoutFailure(f"{name} drifted:\n" + difference(expected, actual, name))


def macro_definitions(report: dict[str, object]) -> tuple[str, ...]:
    names = contract_names(report)
    definitions: list[str] = []
    for macro, key in (
        ("HXC_ROOT_TAG", "root_tag"),
        ("HXC_ROOT_VALUE", "root_value"),
        ("HXC_MIDDLE_TAG", "middle_tag"),
        ("HXC_MIDDLE_BASE", "middle_base"),
        ("HXC_MIDDLE_ENABLED", "middle_enabled"),
        ("HXC_LEAF_TAG", "leaf_tag"),
        ("HXC_LEAF_BASE", "leaf_base"),
        ("HXC_LEAF_SCORE", "leaf_score"),
        ("HXC_LEAF_PEER", "leaf_peer"),
        ("HXC_EMPTY_BASE_TAG", "empty_base_tag"),
        ("HXC_EMPTY_BASE_ANCHOR", "empty_base_anchor"),
        ("HXC_EMPTY_LEAF_TAG", "empty_leaf_tag"),
        ("HXC_EMPTY_LEAF_BASE", "empty_leaf_base"),
        ("HXC_FN_AS_EMPTY_BASE", "fn_asEmptyBase"),
        ("HXC_FN_AS_MIDDLE", "fn_asMiddle"),
        ("HXC_FN_AS_ROOT", "fn_asRoot"),
        ("HXC_FN_BRANCH_PROOF_DOES_NOT_ESCAPE", "fn_branchProofDoesNotEscape"),
        ("HXC_FN_DIFFERENT", "fn_different"),
        ("HXC_FN_IS_NULL", "fn_isNull"),
        ("HXC_FN_READ_INHERITED", "fn_readInherited"),
        ("HXC_FN_READ_PEER", "fn_readPeer"),
        ("HXC_FN_READ_ROOT", "fn_readRoot"),
        ("HXC_FN_READ_SCORE", "fn_readScore"),
        ("HXC_FN_SAME", "fn_same"),
        ("HXC_FN_SUM_ACROSS_BRANCH", "fn_sumAcrossBranch"),
        ("HXC_FN_WRITE_INHERITED", "fn_writeInherited"),
        ("HXC_FN_WRITE_PEER", "fn_writePeer"),
    ):
        definitions.append(f"-D{macro}={names[key]}")
    return tuple(definitions)


def write_native_fixture(report: dict[str, object], root: Path) -> None:
    header = root / "include/hxc/program.h"
    source = root / "src/program.c"
    native = root / "native/behavior_consumer.c"
    null_native = root / "native/null_consumer.c"
    header.parent.mkdir(parents=True)
    source.parent.mkdir(parents=True)
    native.parent.mkdir(parents=True)
    header.write_text(required_text(report, "header"), encoding="utf-8", newline="\n")
    source.write_text(source_records(report)["src/program.c"], encoding="utf-8", newline="\n")
    shutil.copyfile(NATIVE / "behavior_consumer.c", native)
    shutil.copyfile(NATIVE / "null_consumer.c", null_native)
    for relative in RUNTIME_ARTIFACTS:
        destination = root / relative
        destination.parent.mkdir(parents=True, exist_ok=True)
        source_path = ROOT / relative.replace(
            "runtime/include", "runtime/hxrt/include"
        ).replace("runtime/src", "runtime/hxrt/src")
        shutil.copyfile(source_path, destination)


def run_harness_matrix(
    report: dict[str, object], root: Path, *, requested_toolchain: str
) -> list[dict[str, object]]:
    fixture_root = root / "fixture"
    write_native_fixture(report, fixture_root)
    projects = (
        CFixtureProject(
            "class-behavior",
            ("native/behavior_consumer.c", *RUNTIME_SOURCES),
            ("include/hxc/program.h", "src/program.c", *RUNTIME_ARTIFACTS[:5]),
            ("include", "runtime/include"),
            "",
            (
                "base-prefix-layout",
                "c-consumer",
                "checked-field-access",
                "class-reference-equality",
                "dominating-receiver-guards",
                "empty-class-layout",
                "null-preserving-upcast",
                "private-layout",
                "precise-gc",
            ),
        ),
        CFixtureProject(
            "generated-program",
            ("src/program.c", *RUNTIME_SOURCES),
            ("include/hxc/program.h", *RUNTIME_ARTIFACTS[:5]),
            ("include", "runtime/include"),
            "",
            ("generated-executable", "precise-gc"),
        ),
        CFixtureProject(
            "null-receiver",
            ("native/null_consumer.c", *RUNTIME_SOURCES),
            ("include/hxc/program.h", "src/program.c", *RUNTIME_ARTIFACTS[:5]),
            ("include", "runtime/include"),
            "",
            ("null-receiver-abort",),
            expected_exit=-signal.SIGABRT,
        ),
    )
    reports: list[dict[str, object]] = []
    for optimization in ("-O0", "-O2"):
        report_value = run_c_fixture_corpus(
            suite=f"class-layout-{optimization[1:].lower()}",
            projects=projects,
            fixture_root=fixture_root,
            build_root=root / f"c-build-{optimization[1:].lower()}",
            repository_root=ROOT,
            requested_toolchain=requested_toolchain,
            strict_flags=(*C11_STRICT_FLAGS, optimization, *macro_definitions(report)),
        )
        validate_report(
            report_value,
            required_coverage=REQUIRED_COVERAGE - {"cpp-consumer"},
        )
        encoded = report_json(report_value, compact=True)
        for forbidden in (str(ROOT), str(fixture_root), str(root)):
            if forbidden in encoded:
                raise ClassLayoutFailure(f"native harness report leaked absolute path {forbidden}")
        reports.append(report_value)
    for toolchain in resolve_toolchains(requested_toolchain, repository_root=ROOT):
        if not sanitizer_supported(toolchain.compiler, toolchain.family, root):
            print(
                f"class-layout: SKIP optional {toolchain.family} address/undefined "
                "sanitizers: toolchain does not provide them"
            )
            continue
        sanitized_projects = tuple(
            replace(
                project,
                identifier=project.identifier + "-sanitized",
                coverage=project.coverage + ("sanitizers",),
                link_arguments=SANITIZER_FLAGS,
            )
            for project in projects
            if project.expected_exit == 0
        )
        report_value = run_c_fixture_corpus(
            suite=f"class-layout-sanitized-{toolchain.family}",
            projects=sanitized_projects,
            fixture_root=fixture_root,
            build_root=root / f"c-build-sanitized-{toolchain.family}",
            repository_root=ROOT,
            requested_toolchain=toolchain.family,
            strict_flags=(
                *C11_STRICT_FLAGS,
                "-O1",
                *SANITIZER_FLAGS,
                *macro_definitions(report),
            ),
        )
        validate_report(report_value, required_coverage=frozenset({"sanitizers"}))
        reports.append(report_value)
    return reports


def sanitizer_supported(compiler: str, family: str, root: Path) -> bool:
    """Probe sanitizer availability without weakening the strict native lanes."""
    source = root / f"sanitizer-probe-{family}.c"
    executable = root / f"sanitizer-probe-{family}"
    source.write_text("int main(void) { return 0; }\n", encoding="utf-8", newline="\n")
    result = run_bounded_process(
        [compiler, *SANITIZER_FLAGS, str(source), "-o", str(executable)],
        cwd=ROOT,
        check=False,
        capture_output=True,
        text=True,
        timeout=30,
    )
    return result.returncode == 0


def compiler_identity(executable: str) -> str:
    result = run_bounded_process(
        [executable, "--version"],
        cwd=ROOT,
        check=False,
        capture_output=True,
        text=True,
        timeout=10,
    )
    if result.returncode != 0:
        raise ClassLayoutFailure(f"cannot identify C++ compiler {executable}")
    text = (result.stdout + result.stderr).lower()
    if "clang" in text:
        return "clang"
    if "free software foundation" in text or "gcc" in text or "g++" in text:
        return "gcc"
    return "unknown"


def require_silent_success(
    command: list[str], *, label: str, cwd: Path = ROOT,
    environment: dict[str, str] | None = None,
) -> None:
    result = run_bounded_process(
        command,
        cwd=cwd,
        check=False,
        capture_output=True,
        text=True,
        timeout=30,
        env=environment,
    )
    if result.returncode != 0 or result.stdout or result.stderr:
        raise ClassLayoutFailure(
            f"{label} failed\nexit={result.returncode}\n"
            f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
        )


def check_cpp_layout(
    report: dict[str, object], root: Path, *, requested_toolchain: str
) -> None:
    toolchains = resolve_toolchains(requested_toolchain, repository_root=ROOT)
    definitions = macro_definitions(report)
    for toolchain in toolchains:
        cxx_name = CXX_COMMANDS[toolchain.family]
        cxx = shutil.which(cxx_name)
        if cxx is None or compiler_identity(cxx) != toolchain.family:
            if requested_toolchain != "auto":
                raise ClassLayoutFailure(
                    f"required {toolchain.family} C++17 companion {cxx_name!r} is unavailable"
                )
            print(
                f"class-layout: SKIP optional {toolchain.family} C++17 consumer: "
                f"missing or mismatched {cxx_name}"
            )
            continue
        for optimization in ("-O0", "-O2"):
            build = root / "cxx-build" / toolchain.family / optimization[1:].lower()
            build.mkdir(parents=True, exist_ok=True)
            provider_object = build / "layout_provider.o"
            consumer_object = build / "layout_consumer.o"
            executable = build / "layout_consumer"
            require_silent_success(
                [
                    toolchain.compiler,
                    *C11_STRICT_FLAGS,
                    optimization,
                    *definitions,
                    f"-I{root / 'fixture/include'}",
                    f"-I{root / 'fixture/runtime/include'}",
                    "-c",
                    str(NATIVE / "layout_provider.c"),
                    "-o",
                    str(provider_object),
                ],
                label=f"{toolchain.family} {optimization} C class-layout provider",
            )
            require_silent_success(
                [
                    cxx,
                    *CXX_STRICT_FLAGS,
                    optimization,
                    *definitions,
                    f"-I{root / 'fixture/include'}",
                    f"-I{root / 'fixture/runtime/include'}",
                    "-c",
                    str(NATIVE / "layout_consumer.cpp"),
                    "-o",
                    str(consumer_object),
                ],
                label=f"{toolchain.family} {optimization} C++17 class-layout consumer",
            )
            require_silent_success(
                [cxx, str(provider_object), str(consumer_object), "-o", str(executable)],
                label=f"{toolchain.family} {optimization} C/C++17 class-layout link",
            )
            require_silent_success(
                [str(executable)],
                label=f"{toolchain.family} {optimization} C/C++17 class-layout run",
                cwd=build,
            )


def check_native(
    report: dict[str, object], *, requested_toolchain: str = "auto"
) -> None:
    with tempfile.TemporaryDirectory(prefix="hxc-class-layout-native-") as temporary:
        root = Path(temporary)
        run_harness_matrix(report, root, requested_toolchain=requested_toolchain)
        check_cpp_layout(report, root, requested_toolchain=requested_toolchain)


def custom_target(
    fixture: Path,
    output: Path,
    *,
    main: str,
    profile: str = "portable",
    runtime: str | None = None,
    report: bool = False,
) -> subprocess.CompletedProcess[str]:
    command = [
        development_tool("haxe"),
        "-cp",
        str(fixture),
        "-lib",
        "reflaxe.c",
        "-main",
        main,
    ]
    if profile == "metal":
        command.extend(["-D", "reflaxe_c_profile=metal"])
    if runtime is not None:
        command.extend(["-D", f"hxc_runtime={runtime}"])
    if report:
        command.extend(["-D", "reflaxe_c_static_initialization_report"])
    command.extend(["-D", "hxc_project_layout=unity", "--custom-target", f"c={output}"])
    return run_bounded_process(
        command,
        cwd=ROOT,
        env=haxe_environment(),
        check=False,
        capture_output=True,
        text=True,
        timeout=30,
    )


def static_hxcir(result: subprocess.CompletedProcess[str]) -> str:
    """Read one validated semantic report from a focused production compile."""

    reports = [
        line[len(STATIC_REPORT_PREFIX) :]
        for line in result.stdout.splitlines()
        if line.startswith(STATIC_REPORT_PREFIX)
    ]
    if len(reports) != 1:
        raise ClassLayoutFailure("borrowed-child compile omitted its one HxcIR report")
    payload = json.loads(reports[0])
    hxcir = payload.get("hxcir") if isinstance(payload, dict) else None
    if not isinstance(hxcir, str) or not hxcir:
        raise ClassLayoutFailure("borrowed-child report omitted validated HxcIR")
    return hxcir


def check_saved_predicate(*, requested_toolchain: str) -> None:
    """Only the true result of a still-valid presence test protects the later field read."""
    fixture = FIXTURES / "saved_predicate"
    expected = "17\n-1\n-1\n-1\n4\n"
    with tempfile.TemporaryDirectory(prefix="hxc-saved-predicate-") as temporary:
        root = Path(temporary)
        for main in ("Replaced", "Independent", "UncheckedJoin", "Main"):
            positive = main == "Main"
            oracle = run_bounded_process(
                [development_tool("haxe"), "-cp", str(fixture), "-main", main, "--interp"],
                cwd=ROOT, env=haxe_environment(), capture_output=True, text=True, timeout=30,
            )
            if positive:
                valid = oracle.returncode == 0 and oracle.stdout == expected and not oracle.stderr
            else:
                valid = (
                    oracle.returncode == 1 and not oracle.stdout
                    and "Uncaught exception field access on null" in oracle.stderr
                    and "selected.value" in oracle.stderr and f"{main}.hx:" in oracle.stderr
                )
            if not valid:
                raise ClassLayoutFailure(f"{main} Eval outcome changed\n{oracle.stdout}{oracle.stderr}")

            output = root / main
            generated = custom_target(fixture, output, main=main, report=positive)
            if generated.returncode or generated.stderr or "[ERROR]" in generated.stdout:
                raise ClassLayoutFailure(f"{main} generation failed\n{generated.stdout}{generated.stderr}")
            manifest = json.loads((output / "hxc.manifest.json").read_text())
            project = CFixtureProject(
                identifier=main.lower(), sources=tuple(manifest["build"]["sources"]),
                headers=tuple(sorted(path.relative_to(output).as_posix() for path in output.rglob("*.h"))),
                include_directories=("include", "runtime/include"), expected_stdout=expected if positive else "",
                coverage=("saved-predicate",), expected_exit=0 if positive else -signal.SIGABRT,
            )
            report = run_c_fixture_corpus(
                suite="saved-predicate", projects=(project,), fixture_root=output, build_root=root / "native",
                repository_root=ROOT, requested_toolchain=requested_toolchain, strict_flags=(*C11_STRICT_FLAGS, "-O2"),
                timeout_seconds=30,
            )
            validate_report(report, required_coverage=frozenset({"saved-predicate"}))
            if positive:
                check_saved_field_guard(static_hxcir(generated), (output / "src/program.c").read_text())


def check_saved_field_guard(hxcir: str, source: str) -> None:
    """Identify the receiver of the final field read independently in IR and generated C."""
    _, start, function = hxcir.partition('  function "function.Main.read" ')
    function, end, _ = function.partition('  end function "function.Main.read"')
    _, call, after_call = function.partition('call dispatch=direct("function.Main.unrelated")')
    field = re.search(r'load place=field\(dereference\("([^"]+)"\),"value"\)', after_call)
    if not (start and end and call and field):
        raise ClassLayoutFailure("saved-predicate IR omitted the field read after the unrelated call")
    body = c_function_section(source, "hxc_Main_read")
    _, call, after_c_call = body.partition("hxc_Main_unrelated();")
    receiver = re.search(r"\(\*([A-Za-z_]\w*)\)\.hxc_value\b", after_c_call)
    if not call or not receiver:
        raise ClassLayoutFailure("saved-predicate C omitted the field read after the unrelated call")
    if f'null-check value="{field[1]}"' in after_call or re.search(
        rf"if\s*\(\s*{re.escape(receiver[1])}\s*==\s*NULL\s*\)", after_c_call,
    ):
        raise ClassLayoutFailure("saved-predicate field read still checks its proven receiver")


def check_owned_child_nonnull(*, requested_toolchain: str) -> None:
    """Remove only child-address guards; preserve scalar behavior and nullable fail-stop."""
    fixture = FIXTURES / "owned_child_nonnull"
    oracle = run_bounded_process(
        [development_tool("haxe"), "-cp", str(fixture), "-main", "Positive", "--interp"],
        cwd=ROOT, env=haxe_environment(), capture_output=True, text=True, timeout=30,
    )
    if oracle.returncode or oracle.stdout or oracle.stderr:
        raise ClassLayoutFailure("owned-child independent scalar42 Eval assertion failed")
    with tempfile.TemporaryDirectory(prefix="hxc-owned-child-nonnull-") as temporary:
        root = Path(temporary)
        for main, exit_code in (("Positive", 0), ("NullableFailStop", -signal.SIGABRT)):
            output = root / main
            generated = custom_target(fixture, output, main=main, report=True)
            if generated.returncode or generated.stderr or "[ERROR]" in generated.stdout:
                raise ClassLayoutFailure(f"{main} generation failed\n{generated.stdout}\n{generated.stderr}")
            hxcir = static_hxcir(generated)
            start = hxcir.find('  function "method.OwnedCounter.total"')
            end = hxcir.find('  end function "method.OwnedCounter.total"', start)
            section = hxcir[start:end]
            source = (output / "src/program.c").read_text()
            body = c_function_section(source, "hxc_OwnedCounter_total")
            if start < 0 or end < 0 or null_check_count(section) != 1 or body.count("abort();") != 1:
                raise ClassLayoutFailure("owned-child total must keep parent guard and remove two child guards")
            if 'null-check value="parameter.self"' not in section or "borrow-class-field" not in section:
                raise ClassLayoutFailure("owned-child borrow lost its checked-parent origin")
            if main == "Positive":
                repeated = c_function_section(source, "hxc_OwnedCounter_repeatedTotal")
                if repeated.count("if (hxc_l_self == NULL)") != 1 or repeated.count("&(*hxc_l_self).hxc_child") != 2:
                    raise ClassLayoutFailure("two owned-field borrows must share one parent check")
                for method, expected_checks in (("checkedBeforeBranch", 1), ("checkedOnOnePath", 2)):
                    branch = c_function_section(source, f"hxc_OwnedCounter_{method}")
                    if branch.count("if (hxc_l_self == NULL)") != expected_checks:
                        raise ClassLayoutFailure(f"{method} must retain {expected_checks} parent checks")
            manifest = json.loads((output / "hxc.manifest.json").read_text())
            project = CFixtureProject(
                main.lower(), tuple(manifest["build"]["sources"]),
                tuple(sorted(path.relative_to(output).as_posix() for path in output.rglob("*.h"))),
                tuple(path for path in ("include", "runtime/include") if (output / path).is_dir()),
                "", ("owned-child-nonnull",), expected_exit=exit_code,
            )
            for optimization in ("-O0", "-O2"):
                report = run_c_fixture_corpus(
                    suite="owned-child-nonnull", projects=(project,), fixture_root=output,
                    build_root=root / (main + optimization), repository_root=ROOT,
                    requested_toolchain=requested_toolchain,
                    strict_flags=(*C11_STRICT_FLAGS, optimization), timeout_seconds=30,
                )
                validate_report(report, required_coverage=frozenset({"owned-child-nonnull"}))


def check_owned_child_managed_project(output: Path, *, main: str) -> Path:
    """Generate once and inspect the exact project later used by native checks."""
    fixture = FIXTURES / "owned_child_managed"
    project_root = output / main
    try:
        generated = custom_target(fixture, project_root, main=main, report=True)
    except subprocess.TimeoutExpired as error:
        for suffix, stream in (("stdout", error.stdout), ("stderr", error.stderr)):
            data = stream if isinstance(stream, bytes) else (stream or "").encode()
            (output / (main + "." + suffix)).write_bytes(data)
        raise
    (output / (main + ".stdout")).write_text(generated.stdout)
    (output / (main + ".stderr")).write_text(generated.stderr)
    if generated.returncode or generated.stderr or "[ERROR]" in generated.stdout:
        raise ClassLayoutFailure(f"managed-child {main} generation failed; evidence: {output}")
    hxcir = static_hxcir(generated)
    (output / (main + ".hxcir")).write_text(hxcir)
    begin = hxcir.find('  function "method.OwnedCounter.total"')
    end = hxcir.find('  end function "method.OwnedCounter.total"', begin)
    if begin < 0 or end < 0:
        raise ClassLayoutFailure("managed-child total function absent")
    section = hxcir[begin:end]
    (output / (main + "-total.hxcir")).write_text(section)
    cleanup = [line for line in section.splitlines() if line.startswith("    cleanup ")]
    borrows = re.findall(r'instruction "[^"\n]+" result="([^"\n]+)":[^\n]+ borrow-class-field ', section)
    if not cleanup or len(borrows) != 1:
        raise ClassLayoutFailure(f"managed-child requires actual cleanup and one child borrow; evidence: {output}")
    # Follow only explicit nullable injection of this exact borrowed value.
    child_values = set(borrows)
    conversions = re.findall(
        r'instruction "[^"\n]+" result="([^"\n]+)":[^\n]+ convert value="([^"\n]+)" kind=nullable-inject ', section)
    for _ in range(len(conversions) + 1):
        child_values.update(result for result, source in conversions if source in child_values)
    guarded = re.findall(r' result=- null-check value="([^"\n]+)"', section)
    child_guards = sorted(child_values.intersection(guarded))
    (output / (main + "-proof.json")).write_text(json.dumps({
        "cleanupDeclarations": cleanup, "borrowResults": borrows,
        "childValues": sorted(child_values), "remainingChildGuards": child_guards,
        "parentGuards": guarded.count("parameter.self"),
    }, indent=2) + "\n")
    if guarded != ["parameter.self"]:
        raise ClassLayoutFailure(f"managed-child must retain one parent guard and remove child guards; evidence: {output}")
    return project_root


def check_owned_child_managed(output: Path) -> None:
    """Retain one structural capture without running the authored programs."""
    output.mkdir(parents=True, exist_ok=False)
    check_owned_child_managed_project(output, main="Positive")


def check_owned_child_managed_native(*, requested_toolchain: str) -> None:
    """Prove scalar47 and exact POSIX null-parent fail-stop with terminal cleanup."""
    fixture = FIXTURES / "owned_child_managed"
    oracle = run_bounded_process(
        [development_tool("haxe"), "-cp", str(fixture), "-main", "Positive", "--interp"],
        cwd=ROOT, env=haxe_environment(), capture_output=True, text=True, timeout=30,
    )
    if oracle.returncode or oracle.stdout or oracle.stderr:
        raise ClassLayoutFailure("managed-child independent scalar47 Eval assertion failed")
    with tempfile.TemporaryDirectory(prefix="hxc-owned-child-managed-") as temporary:
        root = Path(temporary)
        for main, exit_code in (("Positive", 0), ("NullableFailStop", -signal.SIGABRT)):
            output = check_owned_child_managed_project(root, main=main)
            manifest = json.loads((output / "hxc.manifest.json").read_text())
            project = CFixtureProject(
                main.lower(), tuple(manifest["build"]["sources"]),
                tuple(sorted(path.relative_to(output).as_posix() for path in output.rglob("*.h"))),
                tuple(path for path in ("include", "runtime/include") if (output / path).is_dir()),
                "", ("owned-child-managed",), expected_exit=exit_code,
            )
            for optimization in ("-O0", "-O2"):
                report = run_c_fixture_corpus(
                    suite="owned-child-managed", projects=(project,), fixture_root=output,
                    build_root=root / (main + optimization), repository_root=ROOT,
                    requested_toolchain=requested_toolchain,
                    strict_flags=(*C11_STRICT_FLAGS, optimization), timeout_seconds=30,
                )
                validate_report(report, required_coverage=frozenset({"owned-child-managed"}))


def check_owned_child_branches(*, requested_toolchain: str) -> None:
    """Keep one parent guard across a diamond, including a diamond inside a loop."""
    for directory, expected in (
        ("owned_child_branches", "38/42"),
        ("owned_child_branch_loop", "76/84"),
        ("owned_child_comparison_loop", "76/84"),
    ):
        fixture = FIXTURES / directory
        oracle = run_bounded_process(
            [development_tool("haxe"), "-cp", str(fixture), "-main", "Positive", "--interp"],
            cwd=ROOT, env=haxe_environment(), capture_output=True, text=True, timeout=30,
        )
        if oracle.returncode or oracle.stdout or oracle.stderr:
            raise ClassLayoutFailure(f"{directory} independent scalar {expected} Eval assertion failed")
        with tempfile.TemporaryDirectory(prefix=f"hxc-{directory}-") as temporary:
            root = Path(temporary)
            output = root / "generated"
            generated = custom_target(fixture, output, main="Positive", report=True)
            if generated.returncode or generated.stderr or "[ERROR]" in generated.stdout:
                raise ClassLayoutFailure(f"{directory} generation failed\n{generated.stdout}\n{generated.stderr}")
            hxcir = static_hxcir(generated)
            start = hxcir.find('  function "method.OwnedBranch.total"')
            end = hxcir.find('  end function "method.OwnedBranch.total"', start)
            section = hxcir[start:end]
            body = c_function_section((output / "src/program.c").read_text(), "hxc_OwnedBranch_total")
            if start < 0 or end < 0 or null_check_count(section) != 1 or body.count("abort();") != 1:
                raise ClassLayoutFailure(f"{directory} must retain its parent guard and remove all three child guards")
            if 'null-check value="parameter.self"' not in section or "borrow-class-field" not in section:
                raise ClassLayoutFailure(f"{directory} lost its checked-parent borrow origin")
            manifest = json.loads((output / "hxc.manifest.json").read_text())
            project = CFixtureProject(
                directory.replace("_", "-"), tuple(manifest["build"]["sources"]),
                tuple(sorted(path.relative_to(output).as_posix() for path in output.rglob("*.h"))),
                tuple(path for path in ("include", "runtime/include") if (output / path).is_dir()),
                "", ("owned-child-branches",), expected_exit=0,
            )
            for optimization in ("-O0", "-O2"):
                report = run_c_fixture_corpus(
                    suite="owned-child-branches", projects=(project,), fixture_root=output,
                    build_root=root / optimization[1:].lower(), repository_root=ROOT,
                    requested_toolchain=requested_toolchain,
                    strict_flags=(*C11_STRICT_FLAGS, optimization), timeout_seconds=30,
                )
                validate_report(report, required_coverage=frozenset({"owned-child-branches"}))


def check_borrowed_child(*, requested_toolchain: str) -> None:
    """Prove bounded child borrows and collector-managed child returns."""

    for label in ("first", "second"):
        oracle = run_bounded_process(
            [development_tool("haxe"), "-cp", str(BORROWED_CHILD), "-main", "Main", "--interp"],
            cwd=ROOT,
            env=haxe_environment(),
            check=False,
            capture_output=True,
            text=True,
            timeout=30,
        )
        if oracle.returncode != 0 or oracle.stdout or oracle.stderr:
            raise ClassLayoutFailure(
                f"{label} borrowed-child Eval oracle failed: "
                f"{oracle.returncode} {oracle.stdout!r} {oracle.stderr!r}"
            )

    with tempfile.TemporaryDirectory(prefix="hxc-class-layout-borrowed-child-") as temporary:
        root = Path(temporary)
        first_output = root / "first"
        second_output = root / "second"
        first = custom_target(BORROWED_CHILD, first_output, main="Main", report=True)
        second = custom_target(BORROWED_CHILD, second_output, main="Main", report=True)
        # Count typed requirements before runtime-plan reason deduplication:
        # 17 root slots in functions that can reach a collection (4 more are in
        # collection-free functions) + 5 representation/header + 9 operations.
        expected_summary = (
            "HXC2001: hxrt selected 7 dependency-closed feature(s) for 31 typed "
            "runtime root(s): runtime-base, status, alloc, array, object, gc, string-literal."
        )
        for label, result in (("first", first), ("second", second)):
            if (
                result.returncode != 0
                or result.stderr
                or result.stdout.count(STATIC_REPORT_PREFIX) != 1
                or result.stdout.count("HXC2001:") != 1
                or expected_summary not in result.stdout
                or "[ERROR]" in result.stdout
            ):
                raise ClassLayoutFailure(
                    f"{label} borrowed-child production compile failed\n"
                    f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
                )
        if generated_tree(first_output) != generated_tree(second_output):
            raise ClassLayoutFailure("borrowed-child production output was not deterministic")

        hxcir = static_hxcir(first)
        # Resolve nominal declarations before checking fields: a matching fragment
        # elsewhere must not let the escaping and embedded witnesses trade places.
        class_instances: dict[str, str] = {}
        class_layouts: dict[str, str] = {}
        for name, representation in (("ChildCounter", 'managed("gc")'),
                                     ("EmbeddedCounter", "direct"),
                                     ("CounterOwner", 'managed("gc")')):
            declaration = re.search(
                rf'^  type "([^"]+)" name="_Main\.{name}" kind=class[^\n]*\n'
                r'((?:    [^\n]*\n)*)', hxcir, re.MULTILINE,
            )
            if declaration is None:
                raise ClassLayoutFailure(f"borrowed-child missing {name} declaration")
            instance = re.search(
                rf'^  instance "([^"]+)" declaration="{re.escape(declaration[1])}" '
                rf'arguments=\[\] representation={re.escape(representation)} ',
                hxcir, re.MULTILINE,
            )
            if instance is None:
                raise ClassLayoutFailure(f"borrowed-child {name} representation drifted")
            class_instances[name] = instance[1]
            class_layouts[name] = declaration[2]
        owner_layout = class_layouts["CounterOwner"]
        if (
            f'field "child" type=pointer(nullable,instance("{class_instances["ChildCounter"]}"))'
            not in owner_layout
            or f'field "embedded" type=instance("{class_instances["EmbeddedCounter"]}")'
            not in owner_layout
            or 'header=runtime("gc")' in class_layouts["EmbeddedCounter"]
        ):
            raise ClassLayoutFailure("borrowed-child fields lost distinct storage ownership")
        embedded_constructor = re.search(
            r'^  function "constructor\._Main\.EmbeddedCounter"[^\n]*\n'
            r'((?:(?!  function ).*\n)*)', hxcir, re.MULTILINE,
        )
        if embedded_constructor is None or "managed-root " in embedded_constructor[1]:
            raise ClassLayoutFailure("embedded-child constructor acquired a managed root")
        main_start = hxcir.find('function "function.Main.main"')
        main_end = hxcir.find("\n  function ", main_start + 1)
        main_text = hxcir[main_start : None if main_end < 0 else main_end]
        returned_results = re.findall(
            r'instruction "[^"]+\.instance-call" result="([^"]+)"[^\n]+'
            r'dispatch=direct\("method\._Main\.CounterOwner\.escapedChild"\)',
            main_text,
        )
        if main_start < 0 or len(returned_results) != 2 or any(
            not re.search(rf'managed-root "[^"]+" value="{result}" path=""', main_text)
            for result in returned_results
        ):
            raise ClassLayoutFailure(
                "borrowed-child call results lost their exact managed roots"
            )

        returned_method_start = hxcir.find('function "method._Main.CounterOwner.escapedChild"')
        returned_method_end = hxcir.find("\n  function ", returned_method_start + 1)
        returned_method = hxcir[
            returned_method_start : None if returned_method_end < 0 else returned_method_end
        ]
        if (
            returned_method_start < 0
            or returned_method.count("managed-root ") != 2
            or 'managed-root "root.0" value="parameter.self" path=""' not in returned_method
            or 'load place=field(dereference("parameter.self"),"child")' not in returned_method
            or 'terminator return value=' not in returned_method
            or " allocate " in returned_method
            or " retain " in returned_method
        ):
            raise ClassLayoutFailure(
                "borrowed-child method lost its collector-managed return contract"
            )

        source = (first_output / "src/program.c").read_text(encoding="utf-8")
        return_temporaries = re.findall(
            r"struct hxc_Main_ChildCounter \*(hxc_l_tmp_instance_call_result_n\d+) "
            r"= hxc_Main_CounterOwner_escapedChild\(",
            source,
        )
        if len(return_temporaries) != 2 or any(
            not re.search(
                rf"hxc_l_gc_roots\[\d+\] = \(const void \*\){temporary};",
                source,
            )
            for temporary in return_temporaries
        ):
            raise ClassLayoutFailure(
                "generated C did not root both typed managed-child call results"
            )

        function_start = hxcir.find('function "method._Main.CounterOwner.total"')
        function_end = hxcir.find("\n  function ", function_start + 1)
        function_text = hxcir[function_start : None if function_end < 0 else function_end]
        if (
            function_start < 0
            or "ownership=borrowed-class" not in function_text
            or not re.search(r'borrow-class-field[^\n]*"embedded"', function_text)
            or " retain " in function_text
            or " allocate " in function_text
            or function_text.count("managed-root ") != 1
            or 'managed-root "root.0" value="parameter.self"' not in function_text
        ):
            raise ClassLayoutFailure(
                "borrowed-child HxcIR lost its automatic typed borrow contract"
            )

        negative_output = root / "negative"
        negative = custom_target(BORROWED_CHILD_ESCAPE, negative_output, main="Main")
        combined = negative.stdout + negative.stderr
        if (
            negative.returncode != 1
            or "HXC1001" not in combined
            or "TLocal(alias:borrowed-reference-alias-assignment)" not in combined
            or generated_files(negative_output)
        ):
            raise ClassLayoutFailure(
                "borrowed-child escape did not fail closed with its exact diagnostic"
            )

        sources = sorted((first_output / "runtime/src").glob("*.c")) + sorted(
            (first_output / "src").rglob("*.c")
        )
        include_arguments = [
            f"-I{first_output / 'include'}",
            f"-I{first_output / 'runtime/include'}",
        ]
        for toolchain in resolve_toolchains(requested_toolchain, repository_root=ROOT):
            build = root / toolchain.family
            build.mkdir()
            for optimization in ("-O0", "-O2"):
                executable = build / f"borrowed-child-{optimization[1:].lower()}"
                require_silent_success(
                    [
                        toolchain.compiler,
                        *C11_STRICT_FLAGS,
                        optimization,
                        *include_arguments,
                        *(str(source) for source in sources),
                        "-o",
                        str(executable),
                    ],
                    label=f"{toolchain.family} {optimization} borrowed-child compile",
                )
                require_silent_success(
                    [str(executable)],
                    label=f"{toolchain.family} {optimization} borrowed-child run",
                    cwd=build,
                )
            if sanitizer_supported(toolchain.compiler, toolchain.family, root):
                executable = build / "borrowed-child-sanitized"
                require_silent_success(
                    [
                        toolchain.compiler,
                        *C11_STRICT_FLAGS,
                        "-O1",
                        *SANITIZER_FLAGS,
                        *include_arguments,
                        *(str(source) for source in sources),
                        "-o",
                        str(executable),
                    ],
                    label=f"{toolchain.family} borrowed-child sanitizer compile",
                )
                require_silent_success(
                    [str(executable)],
                    label=f"{toolchain.family} borrowed-child sanitizer run",
                    cwd=build,
                    environment=sanitizer_execution_environment(
                        toolchain.compiler, toolchain.family, SANITIZER_FLAGS
                    ),
                )


def generated_tree(root: Path) -> dict[str, bytes]:
    return {
        path.relative_to(root).as_posix(): path.read_bytes()
        for path in sorted(root.rglob("*"))
        if path.is_file() and path.name != "_GeneratedFiles.json"
    }


def generated_files(root: Path) -> set[str]:
    return {
        path.relative_to(root).as_posix()
        for path in root.rglob("*")
        if path.is_file()
    }


def require_compile_success(result: subprocess.CompletedProcess[str], label: str) -> None:
    expected_runtime_summary = (
        "HXC2001: hxrt selected 5 dependency-closed feature(s) for 10 typed "
        "runtime root(s): runtime-base, status, alloc, object, gc."
    )
    if (
        result.returncode != 0
        or result.stderr
        or result.stdout.count("HXC2001:") != 1
        or expected_runtime_summary not in result.stdout
        or "[ERROR]" in result.stdout
    ):
        raise ClassLayoutFailure(
            f"{label} failed\nstdout:\n{result.stdout}\nstderr:\n{result.stderr}"
        )


def validate_production(root: Path, *, profile: str, policy: str) -> None:
    if generated_files(root) != PRODUCTION_FILES:
        raise ClassLayoutFailure(
            f"{profile}/{policy} production artifact set drifted: {sorted(generated_files(root))!r}"
        )
    manifest = json.loads((root / "hxc.manifest.json").read_text(encoding="utf-8"))
    runtime_plan = json.loads((root / "hxc.runtime-plan.json").read_text(encoding="utf-8"))
    abi = json.loads((root / "hxc.abi.json").read_text(encoding="utf-8"))
    build = manifest.get("build")
    if (
        manifest.get("compilationStatus") != "lowered-direct-value-executable"
        or manifest.get("configuration", {}).get("profile") != profile
        or not isinstance(build, dict)
        or build.get("publicHeaders") != []
        or build.get("privateHeaders") != ["include/hxc/program.h"]
        or abi.get("status") != "analyzed-no-public-exports"
        or abi.get("types") != []
        or abi.get("exports") != []
        or runtime_plan.get("schemaVersion") != 3
        or runtime_plan.get("status") != "analyzed-runtime-features"
        or runtime_plan.get("profile") != profile
        or runtime_plan.get("resolvedPolicy") != policy
        or runtime_plan.get("features") != RUNTIME_FEATURES
        or runtime_plan.get("artifacts") != RUNTIME_ARTIFACTS
        or build.get("sources") != [*RUNTIME_SOURCES, "src/program.c"]
        or build.get("includeDirectories") != ["include", "runtime/include"]
    ):
        raise ClassLayoutFailure(f"{profile}/{policy} lost its exact managed class runtime proof")


def check_production() -> None:
    with tempfile.TemporaryDirectory(prefix="hxc-class-layout-production-") as temporary:
        root = Path(temporary)
        matrix = (
            ("first", "portable", None, "auto"),
            ("repeat", "portable", None, "auto"),
        )
        for name, profile, runtime, policy in matrix:
            output = root / name
            result = custom_target(
                POSITIVE,
                output,
                main="ClassLayoutFixture",
                profile=profile,
                runtime=runtime,
            )
            require_compile_success(result, f"{name} class-layout production compile")
            validate_production(output, profile=profile, policy=policy)
        none_output = root / "none"
        none = custom_target(
            POSITIVE,
            none_output,
            main="ClassLayoutFixture",
            runtime="none",
        )
        if (
            none.returncode != 1
            or "HXC2000" not in none.stderr
            or "runtime policy `none`" not in none.stderr
            or generated_files(none_output)
        ):
            raise ClassLayoutFailure(
                "runtime-none did not reject the retained class graph with no output"
            )
        if generated_tree(root / "first") != generated_tree(root / "repeat"):
            raise ClassLayoutFailure("two class-layout production roots were not byte-identical")


def check_negative_cases() -> None:
    cases = {
        "interface": "TConst(TNull:requires-nullable-reference-or-direct-optional-context)",
        "generic": "function-type-argument-requires-E3.T08-closure-analysis",
        "downcast": "function.Std.downcast",
    }
    with tempfile.TemporaryDirectory(prefix="hxc-class-layout-negative-") as temporary:
        root = Path(temporary)
        for directory, marker in cases.items():
            output = root / directory
            result = custom_target(FIXTURES / directory, output, main="Main")
            combined = (result.stdout + result.stderr).replace("\\", "/")
            if (
                result.returncode != 1
                or "HXC1001" not in combined
                or marker not in combined
                or f"fixtures/{directory}/Main.hx:" not in combined
                or generated_files(output)
            ):
                raise ClassLayoutFailure(
                    f"{directory} did not fail closed with exact HXC1001 and no output\n"
                    f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
                )


def snapshot_report() -> dict[str, object]:
    return {
        "schemaVersion": 1,
        "status": "concrete-private-class-layouts-with-precise-managed-graph",
        "profile": "portable",
        "hxcir": (EXPECTED / "classes.hxcir").read_text(encoding="utf-8"),
        "header": (EXPECTED / "program.h").read_text(encoding="utf-8"),
        "sources": [
            {
                "path": "src/program.c",
                "content": (EXPECTED / "program.c").read_text(encoding="utf-8"),
            }
        ],
        "classes": json.loads((EXPECTED / "classes.json").read_text(encoding="utf-8")),
        "functions": json.loads((EXPECTED / "functions.json").read_text(encoding="utf-8")),
        "symbols": json.loads((EXPECTED / "symbols.json").read_text(encoding="utf-8")),
        "runtimeFeatures": RUNTIME_FEATURES,
        "runtimeArtifacts": RUNTIME_ARTIFACTS,
    }


def parse_args(arguments: Iterable[str]) -> argparse.Namespace:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--toolchain", choices=("auto", "gcc", "clang"), default="auto")
    parser.add_argument("--native-only", action="store_true")
    parser.add_argument("--borrowed-child-only", action="store_true")
    parser.add_argument("--owned-child-nonnull-only", action="store_true")
    parser.add_argument("--owned-child-branches-only", action="store_true")
    parser.add_argument("--saved-predicate-only", action="store_true")
    parser.add_argument("--owned-child-managed-output", type=Path)
    parser.add_argument("--owned-child-managed-only", action="store_true")
    return parser.parse_args(list(arguments))


def main(arguments: Iterable[str] = ()) -> int:
    args = parse_args(arguments)
    if not args.native_only and shutil.which(development_tool("haxe")) is None:
        print("class-layout: ERROR: pinned Haxe executable is unavailable", file=sys.stderr)
        return 1
    try:
        if args.saved_predicate_only:
            check_saved_predicate(requested_toolchain=args.toolchain)
            print("class-layout: OK: saved predicate protects the field read and all unchecked reads abort")
            return 0
        if args.owned_child_managed_output is not None:
            check_owned_child_managed(args.owned_child_managed_output)
            print("class-layout: OK: managed-child structural capture passed; native scalar/fail-stop checks remain pending")
            return 0
        if args.owned_child_managed_only:
            check_owned_child_managed_native(requested_toolchain=args.toolchain)
            print("class-layout: OK: managed child scalar47 and nullable-parent fail-stop preserved")
            return 0
        if args.owned_child_branches_only:
            check_owned_child_branches(requested_toolchain=args.toolchain)
            print("class-layout: OK: branch and loop child guards removed; independent scalar results preserved")
            return 0
        if args.owned_child_nonnull_only:
            check_owned_child_nonnull(requested_toolchain=args.toolchain)
            print("class-layout: OK: owned-child guards removed; nullable receiver still aborts")
            return 0
        if args.borrowed_child_only:
            check_borrowed_child(requested_toolchain=args.toolchain)
            print(
                "class-layout: OK: nonescaping child aliases stay borrowed, "
                "managed child returns stay rooted, and escape attempts fail closed"
            )
            return 0
        if args.native_only:
            report = snapshot_report()
            validate(report)
            check_native(report, requested_toolchain=args.toolchain)
            print("class-layout: OK: required class-layout native matrix passed")
            return 0

        first_payload, first = render("first class-layout render")
        second_payload, second = render("second class-layout render")
        reverse_payload, reverse = render("reverse-input class-layout render", reverse=True)
        _, metal = render("metal class-layout render", profile="metal")
        if first_payload != second_payload or first != second:
            raise ClassLayoutFailure("two class-layout renders differed")
        if first_payload != reverse_payload or first != reverse:
            raise ClassLayoutFailure("class layout changed with static-function discovery order")
        validate(first)
        validate(metal, profile="metal")
        if normalized_profile(first) != normalized_profile(metal):
            raise ClassLayoutFailure("portable and metal class layout diverged")
        check_snapshots(first)
        check_native(first, requested_toolchain=args.toolchain)
        check_production()
        check_owned_child_nonnull(requested_toolchain=args.toolchain)
        check_owned_child_managed_native(requested_toolchain=args.toolchain)
        check_owned_child_branches(requested_toolchain=args.toolchain)
        check_saved_predicate(requested_toolchain=args.toolchain)
        check_negative_cases()
    except (
        ClassLayoutFailure,
        CFixtureFailure,
        OSError,
        UnicodeError,
        json.JSONDecodeError,
        subprocess.TimeoutExpired,
    ) as error:
        print(f"class-layout: ERROR: {error}", file=sys.stderr)
        return 1
    print(
        "class-layout: OK: private base-prefix structs, checked inherited fields, "
        "dominating receiver guards, null-preserving upcasts, identity equality, "
        "strict C11 and C++17 layout agreement, exact precise-GC production artifacts, "
        "and fail-closed future edges passed"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
