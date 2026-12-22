#!/usr/bin/env python3
"""Prove bounded constructor ordering, cleanup, elision, and fail-closed escapes."""

from __future__ import annotations

import argparse
import copy
import difflib
import json
import os
import re
import shutil
import signal
import socket
import subprocess
import sys
import tempfile
import time
from collections.abc import Callable, Iterable
from dataclasses import replace
from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]
FIXTURES = Path(__file__).with_name("fixtures")
POSITIVE = FIXTURES / "positive"
ORACLE = FIXTURES / "oracle"
MINIMAL = FIXTURES / "minimal"
FAILURE_RUNTIME = FIXTURES / "failure_runtime"
DEFAULT_RUNTIME = FIXTURES / "default_runtime"
RECORD_PARAMETER = FIXTURES / "record_parameter"
MANAGED_RECORD_ARGUMENT = FIXTURES / "managed_record_argument"
MANAGED_RECORD_ARGUMENT_FAILURE = FIXTURES / "managed_record_argument_failure"
MANAGED_ENUM_ARGUMENT = FIXTURES / "managed_enum_argument"
NULLABLE_RECURSIVE_FACTORY = FIXTURES / "nullable_recursive_factory"
INTERFACE_PARAMETER = FIXTURES / "interface_parameter"
RETAINED_INTERFACE_PARAMETER = FIXTURES / "interface_parameter_retained"
UNCONSTRUCTED_INTERFACE_FIELD = FIXTURES / "interface_field_unconstructed"
DEFAULT_ARGUMENTS = FIXTURES / "default_arguments"
ARRAY_PARAMETER = FIXTURES / "array_parameter"
STRING_PARAMETER = FIXTURES / "string_parameter"
ENUM_PARAMETER = FIXTURES / "enum_parameter"
ENUM_PAYLOAD_PARAMETER = FIXTURES / "enum_payload_parameter"
DIRECT_RECEIVER = FIXTURES / "direct_receiver"
DIRECT_RECEIVER_FAILURE = FIXTURES / "direct_receiver_failure"
DIRECT_ARGUMENT = FIXTURES / "direct_argument"
PARAMETER_ALIAS = FIXTURES / "parameter_alias"
BORROWED_ALIAS = FIXTURES / "borrowed_alias"
PARAMETER_ALIAS_INTERFACE = FIXTURES / "parameter_alias_interface"
OWNED_FALLIBLE = FIXTURES / "owned_fallible"
FACTORY_RETURN = FIXTURES / "factory_return"
EARLY_EXIT = FIXTURES / "early_exit"
CONDITIONAL = FIXTURES / "conditional"
LOCAL_REASSIGNMENT = FIXTURES / "local_reassignment"
FINAL_PRIMITIVE_FIELDS = FIXTURES / "final_primitive_fields"
NATIVE = Path(__file__).with_name("native")
EXPECTED = Path(__file__).with_name("expected")
REPORT_PREFIX = "HXC_CONSTRUCTOR_LOWERING="
PRODUCTION_FILES = {
    "LICENSES/HAXE-C-OUTPUT-SUPPORT-MIT.txt",
    "_GeneratedFiles.json",
    "cmake/CMakeLists.txt",
    "hxc.abi.json",
    "hxc.dispatch.json",
    "hxc.initialization-plan.json",
    "hxc.manifest.json",
    "hxc.runtime-plan.json",
    "hxc.stdlib-report.json",
    "hxc.symbols.json",
    "include/hxc/program.h",
    "meson.build",
    "src/program.c",
}
EXPECTED_CONSTRUCTORS = {
    "constructor.BaseRecord": (False, False),
    "constructor.CounterOwner": (False, False),
    "constructor.EmptyBase": (True, False),
    "constructor.EmptyLeaf": (True, False),
    "constructor.FailableBase": (False, True),
    "constructor.FailableLeaf": (False, True),
    "constructor.LeafRecord": (False, False),
    "constructor.OwnedCounter": (False, False),
}
NEGATIVE_CASES = {
    "borrowed_constructor": (
        "TNew(stack-reference-escape:static-call-argument:0,"
        "target=function.Main.observe)"
    ),
    "borrowed_forward": (
        "TNew(stack-reference-escape:static-call-argument:0,"
        "target=function.Main.forward)"
    ),
    "conditional_assignment_escape": "TNew(stack-reference-escape:assignment)",
    "conditional_loop_scope": (
        "TNew(stack-construction-requires-function-lifetime-sequence)"
    ),
    "cycle": "TNew(constructor-cycle:CycleA -> CycleB -> CycleA)",
    "default_callable": (
        "TFunction(constructor-argument:callback):"
        "payload-requires-direct-unmanaged-value:direct-function:()->int32_t"
    ),
    "direct_argument_escape": "TNew(stack-construction-requires-direct-local)",
    "escape_alias": "TNew(stack-reference-escape:assignment)",
    "generic": "function-type-argument-requires-E3.T08-closure-analysis",
    "instance_parameter": "function-exit:unowned-fresh-managed-enum-value",
    "recursive_enum_parameter": "function-exit:unowned-fresh-managed-enum-value",
    "interface_parameter_escape": (
        "TFunction(constructor-argument:source:"
        "interface-retention-must-target-this-field)"
    ),
    "array_parameter_escape": "TField(static:values:reference-Array-non-null)",
    "native_layout": "TNew(unsupported-native-layout:NativeRecord)",
    "owned_mutable": "field:child:owned-class-field-must-be-final",
    # A replaced or captured local alias keeps its parameter owning
    # (haxe_c-s0bp); haxe_c-oogu.10 owns replaced and captured aliases.
    "parameter_alias_replaced": "TNew(stack-construction-requires-direct-local)",
    "parameter_alias_captured": "TNew(stack-construction-requires-direct-local)",
}
REQUIRED_NATIVE_COVERAGE = frozenset(
    {
        "constructor-cleanup-failure",
        "constructor-default-field-values",
        "constructor-default-retained-reference-gc",
        "constructor-generated-executable",
        "constructor-runtime-free",
        "field-initialization-order",
        "owned-child-inline-layout",
        "owned-child-inline-method-borrow",
        "owned-child-lazy-borrow-alias",
        "owned-child-stable-identity",
        "strict-c11",
        "super-constructor-order",
        "trivial-constructor-elision",
    }
)
RECORD_NATIVE_COVERAGE = frozenset(
    {
        "constructor-record-parameter",
        "constructor-record-parameter-by-value",
        "constructor-record-parameter-stack-owner",
    }
)
MANAGED_RECORD_ARGUMENT_NATIVE_COVERAGE = frozenset(
    {
        "constructor-managed-record-argument",
        "constructor-managed-record-argument-caller-owner",
        "constructor-managed-record-argument-callee-owner",
        "constructor-managed-record-argument-stack",
        "constructor-managed-record-argument-direct-receiver",
        "constructor-managed-record-argument-owned-child",
        "constructor-managed-record-argument-super",
        "constructor-managed-record-argument-collector",
        "constructor-managed-record-fresh-receiver-projection",
    }
)
MANAGED_RECORD_ARGUMENT_FAILURE_NATIVE_COVERAGE = frozenset(
    {
        "constructor-managed-record-argument-failure",
        "constructor-managed-record-argument-failure-caller-cleanup",
        "constructor-managed-record-argument-failure-partial-object-cleanup",
    }
)
MANAGED_ENUM_ARGUMENT_NATIVE_COVERAGE = frozenset(
    {
        "constructor-managed-enum-argument",
        "constructor-managed-enum-fieldless-variant",
        "constructor-managed-enum-string-payload",
        "constructor-managed-enum-array-payload",
        "constructor-managed-enum-temporary-owner",
        "constructor-managed-enum-retained-field",
        "constructor-managed-enum-collector-class",
    }
)
NULLABLE_RECURSIVE_FACTORY_NATIVE_COVERAGE = frozenset(
    {
        "constructor-nullable-recursive-factory",
        "constructor-nullable-recursive-null-branch",
        "constructor-nullable-recursive-present-branch",
        "constructor-nullable-recursive-call-result-root",
        "constructor-nullable-recursive-local-root",
        "constructor-nullable-recursive-returned-enum",
        "constructor-nullable-recursive-allocation-pressure",
    }
)
INTERFACE_NATIVE_COVERAGE = frozenset(
    {
        "constructor-interface-parameter",
        "constructor-interface-parameter-by-value",
        "constructor-interface-parameter-call-borrow",
        "constructor-interface-parameter-dispatch",
    }
)
RETAINED_INTERFACE_NATIVE_COVERAGE = frozenset(
    {
        "constructor-retained-interface-field",
        "constructor-retained-interface-managed-owner",
        "constructor-retained-interface-managed-implementation",
        "constructor-retained-interface-trace",
        "constructor-retained-interface-dispatch-after-collection",
        "constructor-final-direct-record-field",
        "constructor-managed-record-field-initialization",
        "constructor-managed-record-field-replacement",
        "constructor-managed-record-alias-safe-replacement",
    }
)
UNCONSTRUCTED_INTERFACE_NATIVE_COVERAGE = frozenset(
    {
        "constructor-unconstructed-interface-field",
        "constructor-unconstructed-interface-no-table",
    }
)
DEFAULT_ARGUMENT_NATIVE_COVERAGE = frozenset(
    {
        "constructor-default-argument-omission",
        "constructor-default-argument-supplied-once",
        "constructor-explicit-null-argument",
        "constructor-optional-record-argument",
        "super-constructor-default-argument",
    }
)
ARRAY_PARAMETER_NATIVE_COVERAGE = frozenset(
    {
        "constructor-array-parameter",
        "constructor-array-parameter-call-borrow",
        "constructor-array-parameter-fresh-owner",
        "constructor-array-parameter-retained-field",
        "constructor-array-parameter-shared-identity",
    }
)
STRING_PARAMETER_NATIVE_COVERAGE = frozenset(
    {
        "constructor-nominal-string-parameter",
        "constructor-nominal-string-identity",
        "constructor-static-string-call-borrow",
        "constructor-static-string-retained-field",
        "constructor-static-string-allocation-free",
    }
)
ENUM_PARAMETER_NATIVE_COVERAGE = frozenset(
    {
        "constructor-fieldless-enum-parameter",
        "constructor-fieldless-enum-identity",
        "constructor-fieldless-enum-call-borrow",
        "constructor-fieldless-enum-final-field",
        "constructor-fieldless-enum-runtime-free",
    }
)
ENUM_PAYLOAD_PARAMETER_NATIVE_COVERAGE = frozenset(
    {
        "constructor-unmanaged-payload-enum-parameter",
        "constructor-unmanaged-payload-enum-identity",
        "constructor-unmanaged-payload-enum-call-borrow",
        "constructor-unmanaged-payload-enum-final-field",
        "constructor-unmanaged-payload-enum-active-tag",
        "constructor-unmanaged-payload-enum-allocation-free",
    }
)
DIRECT_RECEIVER_NATIVE_COVERAGE = frozenset(
    {
        "constructor-direct-receiver-automatic-storage",
        "constructor-direct-receiver-managed-cleanup",
        "constructor-direct-receiver-nested-argument",
        "constructor-direct-receiver-argument-flow-staging",
        "constructor-private-helper-loop-receiver-proof",
        "constructor-direct-receiver-restored-null-guard",
        "constructor-direct-receiver-result-transfer",
    }
)
# Immutable local aliases of a call-bounded parameter (haxe_c-s0bp): the
# natural checked-local program builds its argument in automatic storage,
# reads it through a local alias, and stops at the first null dereference;
# a loop-call alias keeps the same stack object across repeated calls.
PARAMETER_ALIAS_NATIVE_COVERAGE = frozenset(
    {
        "parameter-alias-immutable-local",
        "parameter-alias-null-fail-stop",
    }
)
BORROWED_ALIAS_NATIVE_COVERAGE = frozenset({"parameter-alias-loop-call"})
PARAMETER_ALIAS_INTERFACE_NATIVE_COVERAGE = frozenset({"parameter-alias-interface-stays-owning"})
DIRECT_RECEIVER_FAILURE_NATIVE_COVERAGE = frozenset(
    {
        "constructor-direct-receiver-partial-cleanup",
        "constructor-direct-receiver-throw",
    }
)
DIRECT_ARGUMENT_NATIVE_COVERAGE = frozenset(
    {
        "constructor-direct-argument-automatic-storage",
        "constructor-direct-argument-class-borrow",
        "constructor-direct-argument-interface-borrow",
        "constructor-direct-argument-instance-method",
        "constructor-direct-argument-instance-forwarding",
        "constructor-direct-argument-left-to-right-order",
        "constructor-direct-argument-partial-cleanup",
        "constructor-direct-argument-immediate-cleanup",
    }
)
OWNED_FALLIBLE_NATIVE_COVERAGE = frozenset(
    {
        "constructor-fallible-inline-child",
        "constructor-inline-child-recursive-cleanup",
        "constructor-managed-parent-inline-child",
        "constructor-managed-parent-retained-after-call",
        "constructor-self-reference-cycle",
        "constructor-self-reference-trace",
    }
)
FACTORY_RETURN_NATIVE_COVERAGE = frozenset(
    {
        "constructor-validated-factory-guard",
        "constructor-returned-class-stable-storage",
        "constructor-returned-class-gc",
    }
)
EARLY_EXIT_NATIVE_COVERAGE = frozenset(
    {
        "constructor-root-guard-early-exit",
        "constructor-root-guard-stack-storage",
        "constructor-root-guard-cleanup",
    }
)
PATH_SCOPED_NATIVE_COVERAGE = frozenset(
    {
        "constructor-path-scoped-sibling",
        "constructor-path-scoped-fallthrough",
        "constructor-path-scoped-return",
        "constructor-path-scoped-reverse-cleanup",
        "constructor-path-scoped-failure",
    }
)
LOCAL_REASSIGNMENT_NATIVE_COVERAGE = frozenset(
    {
        "constructor-local-reassignment",
        "constructor-local-reassignment-loop",
        "constructor-local-reassignment-managed-cleanup",
        "constructor-local-reassignment-failure-cleanup",
    }
)
FINAL_PRIMITIVE_NATIVE_COVERAGE = frozenset(
    {
        "constructor-final-primitive-bool-field",
        "constructor-final-primitive-float-field",
        "constructor-final-primitive-int-field",
        "constructor-final-primitive-runtime-free",
    }
)
RETAINED_INTERFACE_RUNTIME_FEATURES = [
    "runtime-base",
    "status",
    "alloc",
    "array",
    "object",
    "gc",
]
DEFAULT_REFERENCE_RUNTIME_FEATURES = [
    "runtime-base",
    "status",
    "alloc",
    "object",
    "gc",
]
DEFAULT_REFERENCE_RUNTIME_ARTIFACTS = [
    "runtime/include/hxrt/allocator.h",
    "runtime/include/hxrt/base.h",
    "runtime/include/hxrt/gc.h",
    "runtime/include/hxrt/object.h",
    "runtime/include/hxrt/status.h",
    "runtime/src/allocator.c",
    "runtime/src/gc.c",
    "runtime/src/object.c",
]
DEFAULT_REFERENCE_RUNTIME_SOURCES = (
    "defaults/runtime/src/allocator.c",
    "defaults/runtime/src/gc.c",
    "defaults/runtime/src/object.c",
)

if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))
from scripts.test.bounded_process import run as run_bounded_process  # noqa: E402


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
    "-O1",
    "-g",
    "-fno-omit-frame-pointer",
    "-fno-sanitize-recover=all",
    "-fsanitize=address,undefined",
)


class ConstructorLoweringFailure(RuntimeError):
    pass


def development_tool(name: str) -> str:
    local = ROOT / "node_modules/.bin" / name
    return str(local) if local.is_file() else name


def haxe_environment(*, server: bool = False) -> dict[str, str]:
    environment = os.environ.copy()
    if server:
        environment.pop("HAXE_NO_SERVER", None)
    else:
        environment["HAXE_NO_SERVER"] = "1"
    return environment


def custom_target(
    fixture: Path,
    output: Path,
    *,
    profile: str = "portable",
    runtime: str | None = None,
    reverse: bool = False,
    report: bool = False,
    layout: str = "unity",
    connect: str | None = None,
    runtime_diagnostics: str | None = None,
) -> subprocess.CompletedProcess[str]:
    command = [development_tool("haxe")]
    if connect is not None:
        command.extend(["--connect", connect])
    command.extend(
        [
            "-cp",
            str(fixture),
            "-lib",
            "reflaxe.c",
            "-main",
            "Main",
        ]
    )
    if profile == "metal":
        command.extend(["-D", "reflaxe_c_profile=metal"])
    elif profile != "portable":
        raise ConstructorLoweringFailure(f"unknown profile {profile!r}")
    if runtime is not None:
        command.extend(["-D", f"hxc_runtime={runtime}"])
    if reverse:
        command.extend(["-D", "reflaxe_c_test_reverse_typed_modules"])
    if report:
        command.extend(["-D", "reflaxe_c_constructor_lowering_report"])
    if runtime_diagnostics is not None:
        command.extend(["-D", f"hxc_runtime_diagnostics={runtime_diagnostics}"])
    command.extend(["-D", f"hxc_project_layout={layout}", "--custom-target", f"c={output}"])
    return run_bounded_process(
        command,
        cwd=ROOT,
        env=haxe_environment(server=connect is not None),
        check=False,
        capture_output=True,
        text=True,
        timeout=30,
    )


def generated_files(root: Path) -> set[str]:
    if not root.exists():
        return set()
    return {
        path.relative_to(root).as_posix()
        for path in root.rglob("*")
        if path.is_file()
    }


def generated_tree(root: Path) -> dict[str, bytes]:
    return {
        path.relative_to(root).as_posix(): path.read_bytes()
        for path in sorted(root.rglob("*"))
        if path.is_file() and path.name != "_GeneratedFiles.json"
    }


def available_port() -> int:
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as candidate:
        candidate.bind(("127.0.0.1", 0))
        return int(candidate.getsockname()[1])


def validate_record_parameter_project(output: Path) -> None:
    sources = "\n".join(
        path.read_text(encoding="utf-8") for path in sorted((output / "src").rglob("*.c"))
    )
    headers = "\n".join(
        path.read_text(encoding="utf-8")
        for path in sorted((output / "include").rglob("*.h"))
    )
    symbols = json.loads((output / "hxc.symbols.json").read_text(encoding="utf-8"))
    constructors = [
        symbol
        for symbol in symbols.get("symbols", [])
        if isinstance(symbol, dict)
        and symbol.get("kind") == "method"
        and str(symbol.get("sourceSymbol", "")).startswith(
            "compiler.constructor.ConfiguredSpawn("
        )
    ]
    if len(constructors) != 1:
        raise ConstructorLoweringFailure(
            "record-parameter fixture omitted its one constructor symbol"
        )
    overload = constructors[0].get("overloadSignature")
    if (
        not isinstance(overload, list)
        or len(overload) != 2
        or not str(overload[0]).startswith("class-reference:nonnull:")
        or not str(overload[1]).startswith("closed-record:instance.closed-record.")
    ):
        raise ConstructorLoweringFailure(
            "record-parameter constructor lost its family-specific semantic key"
        )
    if (
        "struct hxc_SpawnPoint hxc_l_point" not in sources
        or "struct hxc_SpawnPoint hxc_l_point" not in headers
        or "struct hxc_ConfiguredSpawn" not in sources
        or " = { 0 };" not in sources
        or "struct hxc_SpawnPoint *hxc_l_point" in sources
        or "struct hxc_SpawnPoint *hxc_l_point" in headers
    ):
        raise ConstructorLoweringFailure(
            "record parameter was not passed by value to a stack-owned class"
        )
    plan = json.loads((output / "hxc.runtime-plan.json").read_text(encoding="utf-8"))
    if (
        plan.get("features") != []
        or "bounded-stack-construction" not in plan.get("directDecisions", [])
    ):
        raise ConstructorLoweringFailure(
            "record-parameter constructor lost its direct runtime-free plan"
        )
    for forbidden in ("hxrt", "malloc(", "calloc(", "realloc(", "goto "):
        if forbidden in (sources + headers).lower():
            raise ConstructorLoweringFailure(
                f"record-parameter constructor emitted forbidden shape {forbidden!r}"
            )


def validate_managed_record_argument_project(output: Path) -> None:
    """Prove every constructor spelling borrows one stabilized record owner."""

    source = "\n".join(
        path.read_text(encoding="utf-8") for path in sorted((output / "src").rglob("*.c"))
    )
    headers = "\n".join(
        path.read_text(encoding="utf-8")
        for path in sorted((output / "include").rglob("*.h"))
    )
    required_owner_roles = (
        "constructor_argument_0_owner",
        "constructed_receiver_argument_0_owner",
        "managed_constructor_argument_0_owner",
        "owned_field_constructor_argument_0_owner",
        "super_constructor_argument_0_owner",
        "record_field_reading_receiver_owner",
    )
    missing_roles = [role for role in required_owner_roles if role not in source]
    if missing_roles:
        raise ConstructorLoweringFailure(
            "managed-record constructor fixture omitted stabilized owner roles: "
            f"{missing_roles!r}"
        )
    receipt_lifecycle_match = re.search(
        r"(hxc_record_[0-9a-f]+)_destroy"
        r"\(&hxc_l_tmp_constructor_argument_0_owner",
        source,
    )
    if (
        receipt_lifecycle_match is None
        or source.count(receipt_lifecycle_match.group(1) + "_retain") < 5
        or source.count(receipt_lifecycle_match.group(1) + "_destroy") < 8
        or "hxc_gc_allocate(" not in source
        or "ManagedReceiptReader_descriptor" not in source
        or "struct hxc_Main_Receipt hxc_receipt" not in (source + headers)
    ):
        raise ConstructorLoweringFailure(
            "managed-record constructor lost caller ownership, callee retention, "
            "collector storage, or by-value record passing"
        )
    plan = json.loads((output / "hxc.runtime-plan.json").read_text(encoding="utf-8"))
    features = plan.get("features", [])
    direct = plan.get("directDecisions", [])
    if (
        not isinstance(features, list)
        or "array" not in features
        or "gc" not in features
        or "closed-anonymous-value-records" not in direct
        or "bounded-stack-construction" not in direct
    ):
        raise ConstructorLoweringFailure(
            "managed-record constructor lost its Array, GC, record, or stack plan"
        )


def validate_managed_record_argument_report(report: dict[str, object]) -> None:
    """Prove HxcIR makes each fresh caller owner and cleanup explicit."""

    hxcir = required_text(report.get("hxcir"), "managed-record argument HxcIR")
    main = function_section(hxcir, "function.Main.main")
    managed = function_section(hxcir, "function.Main.buildManaged")
    derived = function_section(hxcir, "constructor._Main.DerivedReceiptReader")
    parent = function_section(hxcir, "constructor._Main.ReceiptParent")
    for section, role in (
        (main, "constructor-argument-0"),
        (main, "constructed-receiver-argument-0"),
        (managed, "managed-constructor-argument-0"),
        (derived, "super-constructor-argument-0"),
        (parent, "owned-field-constructor-argument-0"),
        (main, "record-field-reading-receiver"),
    ):
        if (
            f"{role}-owner-initialize" not in section
            or f"record-temporary." not in section
            or "idempotence=exactly-once release" not in section
        ):
            raise ConstructorLoweringFailure(
                f"managed-record constructor HxcIR lost the {role} owner lifecycle"
            )
    ordered(
        main,
        (
            'dispatch=direct("function.Main.buildReading")',
            "record-field-reading-receiver-owner-initialize",
            "record-field-reading-receiver-borrow",
            'field="reading"',
        ),
        "fresh managed-record receiver field projection",
    )
    ordered(
        main,
        (
            "construct-record",
            "constructor-argument-0-owner-initialize",
            "constructor-argument-0-borrow",
            'dispatch=direct("constructor._Main.StackReceiptReader")',
        ),
        "named managed-record constructor argument",
    )
    ordered(
        managed,
        (
            "construct-record",
            "managed-constructor-argument-0-owner-initialize",
            "managed-constructor-argument-0-borrow",
            "managed-class-allocate",
            'dispatch=direct("constructor._Main.ManagedReceiptReader")',
        ),
        "collector-managed record constructor argument",
    )


def validate_managed_record_argument_failure_project(output: Path) -> None:
    """Prove constructor failure destroys caller and partial-object owners."""

    source = "\n".join(
        path.read_text(encoding="utf-8") for path in sorted((output / "src").rglob("*.c"))
    )
    destroy_match = re.search(r"hxc_record_[0-9a-f]+_destroy", source)
    if destroy_match is None:
        raise ConstructorLoweringFailure(
            "managed-record failure fixture omitted its typed record destroyer"
        )
    destroy = destroy_match.group(0)
    call = source.find("if (!hxc_compiler_constructor_Main_FailingReceiptReader(")
    abort = source.find("abort();", call)
    if min(call, abort) < 0:
        raise ConstructorLoweringFailure(
            "managed-record failure fixture omitted its checked constructor call"
        )
    failure = source[call:abort]
    if (
        "constructor_argument_0_owner" not in source
        or "object_storage" not in failure
        or "constructor_argument_0_owner" not in failure
        or failure.count(f"{destroy}(") != 2
    ):
        raise ConstructorLoweringFailure(
            "managed-record failure edge did not destroy the partial-object field "
            "and caller temporary exactly once before abort"
        )


def validate_interface_parameter_project(output: Path) -> None:
    """Prove the constructor keeps the nominal interface and its bounded borrow."""

    sources = "\n".join(
        path.read_text(encoding="utf-8") for path in sorted((output / "src").rglob("*.c"))
    )
    headers = "\n".join(
        path.read_text(encoding="utf-8")
        for path in sorted((output / "include").rglob("*.h"))
    )
    symbols = json.loads((output / "hxc.symbols.json").read_text(encoding="utf-8"))
    dispatch = json.loads((output / "hxc.dispatch.json").read_text(encoding="utf-8"))
    constructors = [
        symbol
        for symbol in symbols.get("symbols", [])
        if isinstance(symbol, dict)
        and symbol.get("kind") == "method"
        and str(symbol.get("sourceSymbol", "")).startswith(
            "compiler.constructor.ConfiguredScore("
        )
    ]
    if len(constructors) != 1:
        raise ConstructorLoweringFailure(
            "interface-parameter fixture omitted its one constructor symbol"
        )
    overload = constructors[0].get("overloadSignature")
    if (
        not isinstance(overload, list)
        or len(overload) != 3
        or not str(overload[0]).startswith("class-reference:nonnull:")
        or not str(overload[1]).startswith(
            "interface-reference:instance.interface."
        )
        or overload[2] != "i32"
    ):
        raise ConstructorLoweringFailure(
            "interface-parameter constructor lost its nominal semantic key"
        )
    interface_value = "struct hxc_compiler_interface_dispatch_ScoreSource_value"
    if (
        f"{interface_value} hxc_l_source" not in sources
        or f"{interface_value} hxc_l_source" not in headers
        or f"{interface_value} *hxc_l_source" in sources
        or f"{interface_value} *hxc_l_source" in headers
        or "hxc_l_source.table->hxc_interface_slot_ScoreSource_score("
        "hxc_l_source.object, hxc_l_seed)" not in sources
    ):
        raise ConstructorLoweringFailure(
            "interface parameter was not a by-value object/table pair with interface dispatch"
        )
    calls = dispatch.get("calls")
    if (
        not isinstance(calls, list)
        or not any(
            isinstance(call, dict)
            and call.get("callerFunctionId") == "constructor.ConfiguredScore"
            and call.get("methodFunctionId") == "method.ScoreSource.score"
            and call.get("dispatch") == "interface"
            for call in calls
        )
    ):
        raise ConstructorLoweringFailure(
            "interface-parameter constructor lost its typed interface-dispatch plan"
        )
    plan = json.loads((output / "hxc.runtime-plan.json").read_text(encoding="utf-8"))
    if plan.get("features") != []:
        raise ConstructorLoweringFailure(
            "interface-parameter constructor unexpectedly selected hxrt"
        )
    for forbidden in ("hxrt", "malloc(", "calloc(", "realloc(", "goto "):
        if forbidden in (sources + headers).lower():
            raise ConstructorLoweringFailure(
                f"interface-parameter constructor emitted forbidden shape {forbidden!r}"
            )


def validate_retained_interface_project(output: Path) -> None:
    """Prove a retained interface traces its collector-owned concrete object."""

    sources = "\n".join(
        path.read_text(encoding="utf-8") for path in sorted((output / "src").rglob("*.c"))
    )
    headers = "\n".join(
        path.read_text(encoding="utf-8")
        for path in sorted((output / "include").rglob("*.h"))
    )
    plan = json.loads((output / "hxc.runtime-plan.json").read_text(encoding="utf-8"))
    interface_value = "struct hxc_compiler_interface_dispatch_ScoreSource_value"
    if (
        plan.get("features") != RETAINED_INTERFACE_RUNTIME_FEATURES
        or f"{interface_value} hxc_source;" not in headers
        or f"{interface_value} hxc_l_source" not in sources
        or f"{interface_value} hxc_l_source" not in headers
        or f"{interface_value} *hxc_l_source" in sources
        or f"{interface_value} *hxc_l_source" in headers
    ):
        raise ConstructorLoweringFailure(
            "retained interface fixture lost its by-value field or collector plan"
        )
    if (
        "hxc_source.object" not in sources
        or "table->hxc_interface_slot_ScoreSource_score(" not in sources
        or "hxc_trace_visit_fn" not in sources
    ):
        raise ConstructorLoweringFailure(
            "retained interface fixture lost exact object tracing or later dispatch"
        )
    if (
        "struct hxc_RetainedScoreMirror {" not in headers
        or "struct hxc_RetainedScoreMirror *hxc_mirror;" not in headers
        or "hxc_compiler_constructor_RetainedScoreMirror(" not in sources
        or "(*hxc_RetainedScore_trace_typed).hxc_mirror" not in sources
        or "(*hxc_RetainedScoreMirror_trace_typed).hxc_source.object" not in sources
        or sources.count("hxc_source.object") < 4
    ):
        raise ConstructorLoweringFailure(
            "retained interface fixture lost its parent-to-child or child-to-interface trace edge"
        )
    if (
        ".hxc_settings = (struct hxc_Main_ScoreSettings)" not in sources
        or ".hxc_draft = (struct hxc_Main_ScoreDraft)" not in sources
        or "record_assignment_replacement_owned" not in sources
        or sources.count("hxc_record_") < 4
        or "hxc_array_ref_retain(" not in sources
        or "hxc_array_ref_release(" not in sources
    ):
        raise ConstructorLoweringFailure(
            "retained interface fixture lost direct-record initialization or alias-safe managed-record replacement"
        )


def validate_unconstructed_interface_project(output: Path) -> None:
    """Prove a typed interface call does not invent a concrete dispatch table."""

    dispatch = json.loads((output / "hxc.dispatch.json").read_text(encoding="utf-8"))
    layouts = dispatch.get("layouts")
    slots = dispatch.get("slots")
    tables = dispatch.get("tables")
    if (
        not isinstance(layouts, list)
        or len(layouts) != 1
        or not isinstance(layouts[0], dict)
        or len(layouts[0].get("slotIds", [])) != 1
        or not isinstance(slots, list)
        or len(slots) != 1
        or not isinstance(tables, list)
        or tables
    ):
        raise ConstructorLoweringFailure(
            "unconstructed interface field lost its one typed slot or invented a concrete table"
        )


def validate_retained_interface_report(report: dict[str, object]) -> None:
    """Keep borrow labels aligned with each helper's observable lifetime."""

    hxcir = required_text(report.get("hxcir"), "retained-interface HxcIR")
    inspect = function_section(hxcir, "function.Main.inspect")
    retain = function_section(hxcir, "function.Main.retain")
    forward = function_section(hxcir, "function.Main.forwardRetained")
    owner_constructor = function_section(hxcir, "constructor.RetainedScore")
    child_constructor = function_section(hxcir, "constructor.RetainedScoreMirror")
    if "ownership=borrowed-interface" not in inspect:
        raise ConstructorLoweringFailure(
            "read-only interface helper lost its call-bounded borrow"
        )
    for label, section in (("retaining", retain), ("forwarding", forward)):
        if (
            "ownership=owned-or-value" not in section
            or "ownership=borrowed-interface" in section
        ):
            raise ConstructorLoweringFailure(
                f"{label} interface helper did not preserve the owning contract"
            )
    if 'dispatch=direct("function.Main.retain")' not in forward:
        raise ConstructorLoweringFailure(
            "retained-interface HxcIR lost the direct forwarding edge"
        )
    if (
        'dispatch=direct("constructor.RetainedScoreMirror")' not in owner_constructor
        or "ownership=borrowed-interface" in owner_constructor
        or "ownership=borrowed-interface" in child_constructor
        or "ownership=owned-or-value" not in owner_constructor
        or "ownership=owned-or-value" not in child_constructor
    ):
        raise ConstructorLoweringFailure(
            "retained-interface HxcIR lost the exact two-owner constructor contract"
        )


def validate_default_argument_project(output: Path) -> None:
    """Prove constructor calls settle defaults before fixed-arity C emission."""

    sources = "\n".join(
        path.read_text(encoding="utf-8") for path in sorted((output / "src").rglob("*.c"))
    )
    headers = "\n".join(
        path.read_text(encoding="utf-8")
        for path in sorted((output / "include").rglob("*.h"))
    )
    symbols = json.loads((output / "hxc.symbols.json").read_text(encoding="utf-8"))
    constructors = [
        symbol
        for symbol in symbols.get("symbols", [])
        if isinstance(symbol, dict)
        and symbol.get("kind") == "method"
        and str(symbol.get("sourceSymbol", "")).startswith("compiler.constructor.")
        and ".DefaultedRecord(" in str(symbol.get("sourceSymbol", ""))
    ]
    if len(constructors) != 1:
        raise ConstructorLoweringFailure(
            "default-argument fixture omitted its fixed-arity constructor symbol"
        )
    overload = constructors[0].get("overloadSignature")
    if (
        not isinstance(overload, list)
        or len(overload) != 3
        or not str(overload[0]).startswith("class-reference:nonnull:")
        or overload[1] != "i32"
        or not str(overload[2]).startswith("direct-optional:optional.")
    ):
        raise ConstructorLoweringFailure(
            "default-argument constructor lost its settled optional-record signature"
        )
    if (
        "hxc_compiler_constructor_Main_DefaultedRecord("
        "struct hxc_Main_DefaultedRecord *hxc_l_self, int32_t hxc_l_value, "
        "struct hxc_optional_Main_RestorePoint hxc_l_restore)" not in headers
        or sources.count("= hxc_Main_DefaultSource_next();") != 1
        or sources.count(".hxc_has_value = true") != 1
        or sources.count(".hxc_has_value = false") < 4
    ):
        raise ConstructorLoweringFailure(
            "constructor omission, explicit null, presence, or once-only argument evaluation drifted"
        )
    plan = json.loads((output / "hxc.runtime-plan.json").read_text(encoding="utf-8"))
    if (
        plan.get("features") != []
        or "bounded-stack-construction" not in plan.get("directDecisions", [])
    ):
        raise ConstructorLoweringFailure(
            "default-argument fixture lost its direct runtime-free plan"
        )
    for forbidden in ("hxrt", "malloc(", "calloc(", "realloc(", "goto "):
        if forbidden in (sources + headers).lower():
            raise ConstructorLoweringFailure(
                f"default-argument constructor emitted forbidden shape {forbidden!r}"
            )


def validate_array_parameter_project(output: Path) -> None:
    """Prove constructor Array values borrow calls and retain stored identity."""

    source = "\n".join(
        path.read_text(encoding="utf-8") for path in sorted((output / "src").rglob("*.c"))
    )
    headers = "\n".join(
        path.read_text(encoding="utf-8")
        for path in sorted((output / "include").rglob("*.h"))
    )
    symbols = json.loads((output / "hxc.symbols.json").read_text(encoding="utf-8"))
    constructors = [
        symbol
        for symbol in symbols.get("symbols", [])
        if isinstance(symbol, dict)
        and symbol.get("kind") == "method"
        and str(symbol.get("sourceSymbol", "")).startswith("compiler.constructor.")
        and (
            ".BorrowedArrayReader(" in str(symbol.get("sourceSymbol", ""))
            or ".RetainedArrayReader(" in str(symbol.get("sourceSymbol", ""))
        )
    ]
    array_constructors = [
        symbol
        for symbol in constructors
        if isinstance(symbol.get("overloadSignature"), list)
        and any(
            str(value).startswith("array-reference:instance.haxe-array.")
            for value in symbol["overloadSignature"]
        )
    ]
    if len(array_constructors) != 2:
        raise ConstructorLoweringFailure(
            "Array-parameter fixture lost its two family-specific constructor symbols"
        )
    parameter_spelling = "struct hxc_array_ref *hxc_l_values"
    retained_start = source.find(
        "hxc_compiler_constructor_Main_RetainedArrayReader("
    )
    retained_end = source.find("\n}\n", retained_start)
    borrowed_start = source.find(
        "hxc_compiler_constructor_Main_BorrowedArrayReader("
    )
    borrowed_end = source.find("\n}\n", borrowed_start)
    if min(retained_start, retained_end, borrowed_start, borrowed_end) < 0:
        raise ConstructorLoweringFailure(
            "Array-parameter fixture omitted a constructor definition"
        )
    retained_body = source[retained_start:retained_end]
    borrowed_body = source[borrowed_start:borrowed_end]
    if (
        parameter_spelling not in retained_body
        or parameter_spelling not in borrowed_body
        or parameter_spelling not in headers
        or retained_body.count("hxc_array_ref_retain(") != 1
        or "hxc_array_ref_retain(" in borrowed_body
        or "hxc_array_ref_get_copy(" not in borrowed_body
        or "hxc_array_ref_length(" not in borrowed_body
        or "constructor_argument_0_owner" not in source
        or source.count("hxc_array_ref_release(") < 4
    ):
        raise ConstructorLoweringFailure(
            "Array constructor borrow, retained field, fresh owner, or cleanup drifted"
        )
    plan = json.loads((output / "hxc.runtime-plan.json").read_text(encoding="utf-8"))
    if (
        plan.get("features") != ["runtime-base", "status", "alloc", "array"]
        or "managed-haxe-arrays" not in plan.get("directDecisions", [])
        or "bounded-stack-construction" not in plan.get("directDecisions", [])
    ):
        raise ConstructorLoweringFailure(
            "Array-parameter constructor lost its exact dependency-closed runtime plan"
        )
    for forbidden in ("goto ", "malloc(", "calloc(", "realloc("):
        if forbidden in source:
            raise ConstructorLoweringFailure(
                f"Array-parameter application module emitted forbidden shape {forbidden!r}"
            )


def validate_direct_receiver_project(output: Path) -> None:
    """Prove unnamed receivers use bounded storage and transfer method results."""

    source = "\n".join(
        path.read_text(encoding="utf-8") for path in sorted((output / "src").rglob("*.c"))
    )
    headers = "\n".join(
        path.read_text(encoding="utf-8")
        for path in sorted((output / "include").rglob("*.h"))
    )
    parse_start = source.find("struct hxc_array_ref *hxc_Main_parse(")
    conditional_start = source.find(
        "struct hxc_array_ref *hxc_Main_parseConditional("
    )
    fresh_start = source.find("struct hxc_array_ref *hxc_Main_parseFresh(")
    nested_start = source.find(
        "struct hxc_array_ref *hxc_Main_parseNestedConditional("
    )
    this_string_start = source.find("int32_t hxc_Main_parseThisStringConditional(")
    values_start = source.find("struct hxc_array_ref *hxc_Main_valuesFrom(")
    chosen_label_start = source.find("int32_t hxc_NumberReader_readChosenLabel(")
    read_offset_start = source.find(
        "struct hxc_array_ref *hxc_NumberReader_readOffset("
    )
    if min(
        parse_start,
        conditional_start,
        fresh_start,
        nested_start,
        this_string_start,
        values_start,
        chosen_label_start,
        read_offset_start,
    ) < 0:
        raise ConstructorLoweringFailure(
            "direct-receiver fixture omitted a receiver, conditional, or restored-guard path"
        )
    parse_body = source[parse_start:conditional_start]
    conditional_body = source[conditional_start:fresh_start]
    fresh_body = source[fresh_start:nested_start]
    nested_body = source[nested_start:this_string_start]
    this_string_body = source[this_string_start:values_start]
    chosen_label_body = source[chosen_label_start:read_offset_start]
    private_helper_call = chosen_label_body.find(
        "hxc_NumberReader_privateContribution("
    )
    restored_receiver_checks = [
        match.start()
        for match in re.finditer(
            r"if \(hxc_l_tmp_instance_call_receiver_load_result_[A-Za-z0-9_]* == NULL\)",
            chosen_label_body,
        )
    ]
    if (
        source.count("struct hxc_NumberReader hxc_l_tmp_object_storage_") != 5
        or source.count(" = { 0 };") < 5
        or source.count("hxc_compiler_constructor_NumberReader(") < 5
        or source.count("hxc_NumberReader_read(") < 3
        or source.count("hxc_NumberReader_readOffset(") < 2
        or "hxc_array_ref_release(hxc_l_tmp_object_storage_" not in parse_body
        or "hxc_array_ref_release(hxc_l_tmp_object_storage_" not in conditional_body
        or "hxc_array_ref_release(hxc_l_tmp_object_storage_" not in fresh_body
        or "hxc_array_ref_release(hxc_l_tmp_object_storage_" not in nested_body
        or "hxc_array_ref_release(hxc_l_tmp_object_storage_" not in this_string_body
        or "instance_call_receiver_" not in conditional_body
        or "instance_call_receiver_load_result_" not in conditional_body
        or "instance_call_argument_0_" not in conditional_body
        or conditional_body.find("instance_call_receiver_")
        >= conditional_body.find("conditional_result_")
        or conditional_body.find("instance_call_argument_0_")
        >= conditional_body.find("conditional_result_")
        or conditional_body.find("instance_call_receiver_load_result_")
        <= conditional_body.find("conditional_load_result_")
        or "constructed_receiver_argument_0_owner" not in fresh_body
        or "constructed_receiver_argument_0_borrow_result" not in fresh_body
        or nested_body.find("instance_call_receiver_")
        >= nested_body.find("conditional_result_")
        or nested_body.find("array_index_receiver_")
        >= nested_body.find("conditional_result_")
        or nested_body.find("hxc_NumberReader_readOffset(")
        <= nested_body.find("array_get_result_")
        or chosen_label_body.find("instance_call_receiver_")
        >= chosen_label_body.find("conditional_result_")
        or chosen_label_body.find("instance_call_receiver_load_result_")
        <= chosen_label_body.find("conditional_load_result_")
        or chosen_label_body.find(
            "if (hxc_l_tmp_instance_call_receiver_load_result_"
        )
        <= chosen_label_body.find("instance_call_receiver_load_result_")
        or chosen_label_body.find("hxc_NumberReader_labelScore(")
        <= chosen_label_body.find(
            "if (hxc_l_tmp_instance_call_receiver_load_result_"
        )
        or private_helper_call < 0
        or chosen_label_body.find("while (") < 0
        or chosen_label_body.find("while (") >= private_helper_call
        or len(restored_receiver_checks) < 2
        or restored_receiver_checks[-1] >= private_helper_call
        or "hxc_array_ref_retain(" in parse_body
        or "hxc_array_ref_retain(" in conditional_body
        or "hxc_array_ref_retain(" in fresh_body
        or "hxc_array_ref_retain(" in nested_body
        or "hxc_array_ref_retain(" in this_string_body
        or "struct hxc_NumberReader" not in headers
    ):
        raise ConstructorLoweringFailure(
            "direct receiver lost automatic storage, argument-flow staging, nested ownership, cleanup, or result transfer"
        )
    plan = json.loads((output / "hxc.runtime-plan.json").read_text(encoding="utf-8"))
    if (
        plan.get("features")
        != [
            "runtime-base",
            "status",
            "alloc",
            "array",
            "string-literal",
            "string-scalar",
        ]
        or "bounded-stack-construction" not in plan.get("directDecisions", [])
        or "managed-haxe-arrays" not in plan.get("directDecisions", [])
        or "direct-utf8-string-literals" not in plan.get("directDecisions", [])
        or "allocation-free-unicode-scalar-strings"
        not in plan.get("directDecisions", [])
        or "gc" in plan.get("features", [])
    ):
        raise ConstructorLoweringFailure(
            "direct receiver lost its bounded stack and dependency-closed Array plan"
        )
    for forbidden in ("goto ", "malloc(", "calloc(", "realloc("):
        if forbidden in source:
            raise ConstructorLoweringFailure(
                f"direct-receiver application module emitted forbidden shape {forbidden!r}"
            )


def validate_direct_receiver_failure_project(output: Path) -> None:
    """Prove a throwing constructor releases its field and nested argument once."""

    source = "\n".join(
        path.read_text(encoding="utf-8") for path in sorted((output / "src").rglob("*.c"))
    )
    failure_start = source.find(
        "if (!hxc_compiler_constructor_ExplodingReader("
    )
    failure_end = source.find("\n  if (hxc_l_tmp_class_object_address_", failure_start)
    if min(failure_start, failure_end) < 0:
        raise ConstructorLoweringFailure(
            "direct-receiver failure fixture omitted its checked constructor call"
        )
    failure_body = source[failure_start:failure_end]
    if (
        failure_body.count("hxc_array_ref_release(") != 2
        or "hxc_l_tmp_object_storage_" not in failure_body
        or "constructed_receiver_argument_0_owner" not in failure_body
        or failure_body.rfind("abort();") < failure_body.rfind("hxc_array_ref_release(")
    ):
        raise ConstructorLoweringFailure(
            "throwing direct receiver did not release its initialized field and nested argument before abort"
        )


def validate_direct_argument_project(output: Path) -> None:
    """Prove fresh call arguments stay borrowed, ordered, and call-bounded."""

    source = "\n".join(
        path.read_text(encoding="utf-8") for path in sorted((output / "src").rglob("*.c"))
    )
    headers = "\n".join(
        path.read_text(encoding="utf-8")
        for path in sorted((output / "include").rglob("*.h"))
    )
    main_start = source.find("void hxc_Main_main(void)")
    concrete_function = source.find("int32_t hxc_Main_readConcrete(")
    if min(main_start, concrete_function) < 0:
        raise ConstructorLoweringFailure(
            "direct-argument fixture omitted its entry point or concrete target"
        )
    main_body = source[main_start:concrete_function]
    concrete_call = main_body.find("hxc_Main_readConcrete(")
    concrete_right_release = main_body.find(
        "hxc_array_ref_release(hxc_l_tmp_static_call_argument_2_owner_",
        concrete_call,
    )
    concrete_object_release = main_body.find(
        "hxc_array_ref_release(hxc_l_tmp_object_storage_", concrete_right_release
    )
    concrete_left_release = main_body.find(
        "hxc_array_ref_release(hxc_l_tmp_static_call_argument_0_owner_",
        concrete_object_release,
    )
    concrete_result_owner = main_body.find(
        "int32_t hxc_l_concrete =", concrete_left_release
    )
    if not (
        0
        <= concrete_call
        < concrete_right_release
        < concrete_object_release
        < concrete_left_release
        < concrete_result_owner
    ):
        raise ConstructorLoweringFailure(
            "direct class argument lost call-bounded reverse cleanup order"
        )
    if (
        source.count("struct hxc_OffsetResolver hxc_l_tmp_object_storage_") != 4
        or "struct hxc_OffsetResolver *hxc_l_forwardedValue" not in main_body
        or source.count("if (!hxc_compiler_constructor_OffsetResolver(") != 4
        or "struct hxc_OffsetResolver *hxc_l_resolver" not in headers
        or "struct hxc_compiler_interface_dispatch_ScoreResolver_value hxc_l_resolver"
        not in headers
        or "hxc_Main_readInterface(" not in main_body
        or "hxc_ScoreSink_read(" not in main_body
        or "hxc_ForwardingSink_read(" not in main_body
        or "hxc_ForwardingSink_readDirect(" not in source
        or ".object = hxc_l_tmp_class_object_address_" not in main_body
        or ".table = &hxc_itable_compiler_interface_dispatch_OffsetResolver_itable_layout_ScoreResolver"
        not in main_body
        or "static_call_argument_0_owner_" not in main_body
        or "static_call_argument_2_owner_" not in main_body
    ):
        raise ConstructorLoweringFailure(
            "direct argument lost automatic storage, class/interface conversion, "
            "managed neighbors, or direct-instance use"
        )
    first_failure = main_body.find("if (!hxc_compiler_constructor_OffsetResolver(")
    first_failure_end = main_body.find(
        "struct hxc_array_ref *hxc_l_tmp_array_create_result_", first_failure
    )
    if (
        first_failure < 0
        or first_failure_end < 0
        or "hxc_array_ref_release(hxc_l_tmp_object_storage_"
        not in main_body[first_failure:first_failure_end]
        or "hxc_array_ref_release(hxc_l_tmp_static_call_argument_0_owner_"
        not in main_body[first_failure:first_failure_end]
        or main_body[first_failure:first_failure_end].count("abort();") < 3
    ):
        raise ConstructorLoweringFailure(
            "fallible direct argument lost partial object or earlier-argument cleanup"
        )
    plan = json.loads((output / "hxc.runtime-plan.json").read_text(encoding="utf-8"))
    if (
        plan.get("features") != ["runtime-base", "status", "alloc", "array"]
        or "bounded-stack-construction" not in plan.get("directDecisions", [])
        or "managed-haxe-arrays" not in plan.get("directDecisions", [])
        or "gc" in plan.get("features", [])
    ):
        raise ConstructorLoweringFailure(
            "direct argument lost its bounded stack and dependency-closed Array plan"
        )
    for forbidden in ("goto ", "malloc(", "calloc(", "realloc("):
        if forbidden in source.lower():
            raise ConstructorLoweringFailure(
                f"direct-argument application module emitted forbidden shape {forbidden!r}"
            )


def validate_owned_fallible_project(output: Path) -> None:
    """Prove a managed parent recursively owns its fallible inline child."""

    sources = tuple(sorted((output / "src").rglob("*.c")))
    source = "\n".join(path.read_text(encoding="utf-8") for path in sources)
    headers = "\n".join(
        path.read_text(encoding="utf-8")
        for path in sorted((output / "include").rglob("*.h"))
    )
    manifest = json.loads((output / "hxc.manifest.json").read_text(encoding="utf-8"))
    configuration = manifest.get("configuration")
    layout = (
        configuration.get("projectLayout")
        if isinstance(configuration, dict)
        else None
    )
    support_path = output / "src/hxc/support.c"
    if layout == "unity":
        # Unity layout deliberately folds declarations, functions, and support
        # helpers into its one `src/program.c` translation unit. Split and
        # package layouts keep the same support definitions in their dedicated
        # source so ordinary native build tools can compile them separately.
        if len(sources) != 1 or sources[0].relative_to(output).as_posix() != "src/program.c":
            raise ConstructorLoweringFailure(
                "owned-fallible unity project lost its single-source ownership"
            )
        support = source
    elif layout in ("split", "package") and support_path.is_file():
        support = support_path.read_text(encoding="utf-8")
    else:
        raise ConstructorLoweringFailure(
            f"owned-fallible project has unsupported support ownership for layout {layout!r}"
        )
    pressure_call = source.find("hxc_Main_pressure();")
    self_check_call = source.find(
        "hxc_SelfReference_pointsToSelf(", pressure_call
    )
    if (
        "struct hxc_Child hxc_child;" not in headers
        or "struct hxc_Child *hxc_child;" in headers
        or "struct hxc_SelfReference *hxc_peer;" not in headers
        or "if (!hxc_compiler_constructor_Child(" not in source
        or "hxc_gc_allocate(&hxc_program_gc, &hxc_Parent_descriptor" not in source
        or "hxc_gc_allocate(&hxc_program_gc, &hxc_SelfReference_descriptor" not in source
        or "(*hxc_l_self).hxc_peer = hxc_l_self;" not in source
        or "hxc_Holder_install(" not in source
        or min(pressure_call, self_check_call) < 0
        or self_check_call <= pressure_call
        or "hxc_Parent_finalize" not in support
        or "hxc_child.hxc_values" not in support
        or "hxc_array_ref_release(" not in support
        or "HXC_TYPE_DESCRIPTOR_HAS_FINALIZER" not in support
        or "hxc_SelfReference_trace_visit" not in support
        or "(*hxc_SelfReference_trace_typed).hxc_peer" not in support
        or "HXC_TYPE_DESCRIPTOR_HAS_TRACE" not in support
    ):
        raise ConstructorLoweringFailure(
            "fallible inline child or self-reference lost checked construction, exact tracing, collector storage, or recursive finalization"
        )
    plan = json.loads((output / "hxc.runtime-plan.json").read_text(encoding="utf-8"))
    if (
        plan.get("features")
        != ["runtime-base", "status", "alloc", "array", "object", "gc"]
        or "exact-traced-haxe-object-graph" not in plan.get("directDecisions", [])
        or "managed-haxe-arrays" not in plan.get("directDecisions", [])
        or "concrete-class-reference-layouts" not in plan.get("directDecisions", [])
    ):
        raise ConstructorLoweringFailure(
            "fallible inline child lost its dependency-closed Array/GC runtime plan"
        )


def validate_factory_return_project(output: Path) -> None:
    """Prove a guarded factory returns collector storage, not a stack address."""

    source = "\n".join(
        path.read_text(encoding="utf-8") for path in sorted((output / "src").rglob("*.c"))
    )
    plan = json.loads((output / "hxc.runtime-plan.json").read_text(encoding="utf-8"))
    features = plan.get("features")
    if (
        "hxc_gc_allocate(" not in source
        or "ValidatedValue" not in source
        or "hxc_Main_create(" not in source
        or "hxc_Main_forward(" not in source
        or "hxc_ValueContainer_expose(" not in source
        or "hxc_ValueContainer_createAndRead(" not in source
        or not isinstance(features, list)
        or "gc" not in features
        or "object" not in features
    ):
        raise ConstructorLoweringFailure(
            "validated factory lost its guarded collector-owned return"
        )


def validate_managed_enum_argument_project(output: Path) -> None:
    """Prove fresh managed enum arguments keep caller and retained field owners."""

    source = "\n".join(
        path.read_text(encoding="utf-8") for path in sorted((output / "src").rglob("*.c"))
    )
    support = "\n".join(
        path.read_text(encoding="utf-8")
        for path in sorted((output / "src").rglob("*support*.c"))
    )
    plan = json.loads((output / "hxc.runtime-plan.json").read_text(encoding="utf-8"))
    features = plan.get("features")
    lifecycle = re.search(r"(hxc_enum_[0-9a-f]+)_destroy", source + support)
    if (
        "hxc_Main_buildEmpty(" not in source
        or "hxc_Main_buildText(" not in source
        or "hxc_Main_buildValues(" not in source
        or "hxc_gc_allocate(" not in source
        or "managed_constructor_argument_0_owner" not in source
        or lifecycle is None
        or lifecycle.group(1) + "_retain" not in source + support
        or not isinstance(features, list)
        or "array" not in features
        or "gc" not in features
        or "object" not in features
    ):
        raise ConstructorLoweringFailure(
            "managed enum constructor argument lost its caller temporary, "
            "retained field, typed lifecycle, or collector-managed class"
        )


def validate_managed_enum_argument_report(report: dict[str, object]) -> None:
    """Prove HxcIR makes the fresh enum's caller owner and cleanup explicit."""

    hxcir = required_text(report.get("hxcir"), "managed-enum argument HxcIR")
    for function in ("buildEmpty", "buildText", "buildValues"):
        section = function_section(hxcir, f"function.Main.{function}")
        ordered(
            section,
            (
                "construct-enum",
                "managed-constructor-argument-0-owner-initialize",
                "managed-constructor-argument-0-borrow",
                "managed-class-allocate",
                'dispatch=direct("constructor._Main.ManagedEnumOwner")',
            ),
            f"fresh managed enum constructor argument in {function}",
        )
        if (
            "enum-temporary." not in section
            or "idempotence=exactly-once release" not in section
        ):
            raise ConstructorLoweringFailure(
                f"managed enum constructor HxcIR lost caller cleanup in {function}"
            )


def validate_nullable_recursive_factory_project(output: Path) -> None:
    """Prove a recursive class result owns independent call and local roots."""

    source = "\n".join(
        path.read_text(encoding="utf-8") for path in sorted((output / "src").rglob("*.c"))
    )
    support = "\n".join(
        path.read_text(encoding="utf-8")
        for path in sorted((output / "src").rglob("*support*.c"))
    )
    plan = json.loads((output / "hxc.runtime-plan.json").read_text(encoding="utf-8"))
    features = plan.get("features")
    if (
        "hxc_Main_TreeParser_parseValue(" not in source
        or "hxc_Main_TreeParser_parse(" not in source
        or "hxc_Main_TreeNode_descriptor" not in source + support
        or "hxc_Main_TreeNode_trace" not in source + support
        or "tmp_instance_call_result" not in source
        or "hxc_l_root" not in source
        or not isinstance(features, list)
        or "array" not in features
        or "gc" not in features
        or "object" not in features
        or "exact-traced-haxe-object-graph" not in plan.get("directDecisions", [])
    ):
        raise ConstructorLoweringFailure(
            "nullable recursive factory lost its collector representation, "
            "call/local roots, or traced recursive graph"
        )


def validate_nullable_recursive_factory_report(report: dict[str, object]) -> None:
    """Prove HxcIR transfers the managed method result into a rooted local."""

    hxcir = required_text(report.get("hxcir"), "nullable recursive factory HxcIR")
    section = function_section(hxcir, "method._Main.TreeParser.parse")
    ordered(
        section,
        (
            "instance-call-null-check",
            'dispatch=direct("method._Main.TreeParser.parseValue")',
            'initialize place=local("local.',
            "class-reference-equality",
            "construct-enum",
        ),
        "nullable recursive class call-result transfer",
    )
    if 'managed-root "root.0" value="value.0" path=""' not in section:
        raise ConstructorLoweringFailure(
            "nullable recursive factory HxcIR lost its exact class-result root"
        )


def validate_string_parameter_project(output: Path) -> None:
    """Prove nominal literal String views stay exact, by-value, and allocation-free."""

    source = "\n".join(
        path.read_text(encoding="utf-8") for path in sorted((output / "src").rglob("*.c"))
    )
    headers = "\n".join(
        path.read_text(encoding="utf-8")
        for path in sorted((output / "include").rglob("*.h"))
    )
    symbols = json.loads((output / "hxc.symbols.json").read_text(encoding="utf-8"))
    constructors = [
        symbol
        for symbol in symbols.get("symbols", [])
        if isinstance(symbol, dict)
        and symbol.get("kind") == "method"
        and str(symbol.get("sourceSymbol", "")).startswith("compiler.constructor.")
        and (
            ".BorrowedScenarioReader(" in str(symbol.get("sourceSymbol", ""))
            or ".RetainedScenarioReader(" in str(symbol.get("sourceSymbol", ""))
        )
    ]
    nominal_constructors = [
        symbol
        for symbol in constructors
        if isinstance(symbol.get("overloadSignature"), list)
        and any(
            str(value).startswith("string-utf8-static-view:")
            and str(value).endswith(".ScenarioId")
            for value in symbol["overloadSignature"]
        )
    ]
    if len(nominal_constructors) != 2:
        raise ConstructorLoweringFailure(
            "nominal String fixture lost its two exact constructor symbol identities"
        )
    parameter_spelling = "hxc_string hxc_l_id"
    if (
        source.count(parameter_spelling) < 2
        or parameter_spelling not in headers
        or "memcmp(" not in source
        or "(*hxc_l_self).hxc_id = hxc_l_id;" not in source
    ):
        raise ConstructorLoweringFailure(
            "nominal String constructor lost its by-value call, retained field, or comparison"
        )
    plan = json.loads((output / "hxc.runtime-plan.json").read_text(encoding="utf-8"))
    if (
        plan.get("features") != ["runtime-base", "string-literal"]
        or plan.get("symbols") != []
        or "direct-utf8-string-literals" not in plan.get("directDecisions", [])
    ):
        raise ConstructorLoweringFailure(
            "literal-backed nominal String constructor lost its header-only runtime plan"
        )
    for forbidden in (
        "malloc(",
        "calloc(",
        "realloc(",
        "retain(",
        "release(",
        "goto ",
    ):
        if forbidden in source.lower():
            raise ConstructorLoweringFailure(
                f"nominal String constructor emitted forbidden shape {forbidden!r}"
            )


def validate_enum_parameter_project(output: Path) -> None:
    """Prove fieldless enum constructor values stay nominal and runtime-free."""

    source = "\n".join(
        path.read_text(encoding="utf-8") for path in sorted((output / "src").rglob("*.c"))
    )
    headers = "\n".join(
        path.read_text(encoding="utf-8")
        for path in sorted((output / "include").rglob("*.h"))
    )
    symbols = json.loads((output / "hxc.symbols.json").read_text(encoding="utf-8"))
    constructors = [
        symbol
        for symbol in symbols.get("symbols", [])
        if isinstance(symbol, dict)
        and symbol.get("kind") == "method"
        and str(symbol.get("sourceSymbol", "")).startswith("compiler.constructor.")
        and (
            ".BorrowedObjectiveReader(" in str(symbol.get("sourceSymbol", ""))
            or ".RetainedObjectiveReader(" in str(symbol.get("sourceSymbol", ""))
        )
    ]
    direct_constructors = [
        symbol
        for symbol in constructors
        if isinstance(symbol.get("overloadSignature"), list)
        and any(
            str(value).startswith("direct-enum:instance.enum.")
            for value in symbol["overloadSignature"]
        )
    ]
    if len(direct_constructors) != 2:
        raise ConstructorLoweringFailure(
            "fieldless enum fixture lost its two exact constructor symbol identities"
        )
    parameter_spelling = "enum hxc_Main_ObjectiveState hxc_l_state"
    if (
        source.count(parameter_spelling) < 2
        or parameter_spelling not in headers
        or "hxc_l_state == hxc_Main_ObjectiveState_Active" not in source
        or "(*hxc_l_self).hxc_state = hxc_l_state;" not in source
    ):
        raise ConstructorLoweringFailure(
            "fieldless enum constructor lost its by-value call, comparison, or final-field store"
        )
    plan = json.loads((output / "hxc.runtime-plan.json").read_text(encoding="utf-8"))
    if (
        plan.get("features") != []
        or plan.get("status") != "analyzed-runtime-free"
        or "bounded-haxe-enum-values" not in plan.get("directDecisions", [])
    ):
        raise ConstructorLoweringFailure(
            "fieldless enum constructor lost its exact runtime-free plan"
        )
    for forbidden in (
        "hxrt",
        "malloc(",
        "calloc(",
        "realloc(",
        "retain(",
        "release(",
        "goto ",
    ):
        if forbidden in (source + headers).lower():
            raise ConstructorLoweringFailure(
                f"fieldless enum constructor emitted forbidden shape {forbidden!r}"
            )


def validate_enum_payload_parameter_project(output: Path) -> None:
    """Prove unmanaged payload enums keep exact tags, payloads, and value copies."""

    source = "\n".join(
        path.read_text(encoding="utf-8") for path in sorted((output / "src").rglob("*.c"))
    )
    headers = "\n".join(
        path.read_text(encoding="utf-8")
        for path in sorted((output / "include").rglob("*.h"))
    )
    symbols = json.loads((output / "hxc.symbols.json").read_text(encoding="utf-8"))
    constructors = [
        symbol
        for symbol in symbols.get("symbols", [])
        if isinstance(symbol, dict)
        and symbol.get("kind") == "method"
        and str(symbol.get("sourceSymbol", "")).startswith("compiler.constructor.")
        and (
            ".BorrowedFlowReader(" in str(symbol.get("sourceSymbol", ""))
            or ".RetainedFlowReader(" in str(symbol.get("sourceSymbol", ""))
        )
    ]
    payload_constructors = [
        symbol
        for symbol in constructors
        if isinstance(symbol.get("overloadSignature"), list)
        and any(
            str(value).startswith("unmanaged-payload-enum:instance.enum.")
            for value in symbol["overloadSignature"]
        )
    ]
    if len(payload_constructors) != 2:
        raise ConstructorLoweringFailure(
            "unmanaged payload-enum fixture lost its two exact constructor identities"
        )
    parameter_spelling = "struct hxc_Main_FlowValue hxc_l_value"
    if (
        source.count(parameter_spelling) < 2
        or parameter_spelling not in headers
        or "switch (hxc_l_value.hxc_tag)" not in source
        or "(*hxc_l_self).hxc_value = hxc_l_value;" not in source
        or "hxc_Main_FlowValue_Flag" not in source
        or "hxc_Main_FlowValue_Counter" not in source
        or "hxc_Main_FlowValue_State" not in source
    ):
        raise ConstructorLoweringFailure(
            "unmanaged payload-enum constructor lost its by-value call, active tags, or final-field store"
        )
    plan = json.loads((output / "hxc.runtime-plan.json").read_text(encoding="utf-8"))
    if (
        plan.get("features") != ["runtime-base", "string-literal"]
        or plan.get("symbols") != []
        or "bounded-haxe-enum-values" not in plan.get("directDecisions", [])
    ):
        raise ConstructorLoweringFailure(
            "unmanaged payload-enum constructor lost its exact allocation-free plan"
        )
    for forbidden in (
        "malloc(",
        "calloc(",
        "realloc(",
        "retain(",
        "release(",
        "goto ",
    ):
        if forbidden in source.lower():
            raise ConstructorLoweringFailure(
                f"unmanaged payload-enum constructor emitted forbidden shape {forbidden!r}"
            )


def render_parameter_server_pair(
    root: Path, fixture: Path, slug: str
) -> tuple[Path, Path]:
    port = available_port()
    endpoint = str(port)
    server = subprocess.Popen(
        [development_tool("haxe"), "--wait", endpoint],
        cwd=ROOT,
        env=haxe_environment(server=True),
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True,
    )
    try:
        deadline = time.monotonic() + 10.0
        while time.monotonic() < deadline:
            if server.poll() is not None:
                stdout, stderr = server.communicate()
                raise ConstructorLoweringFailure(
                    "Haxe server exited before constructor determinism requests: "
                    f"{stdout!r} {stderr!r}"
                )
            try:
                with socket.create_connection(("127.0.0.1", port), timeout=0.2):
                    break
            except OSError:
                time.sleep(0.05)
        else:
            raise ConstructorLoweringFailure(
                "Haxe server did not accept constructor determinism requests"
            )

        outputs = (root / f"{slug}-server-first", root / f"{slug}-server-second")
        for label, output in zip(("first", "second"), outputs):
            result = custom_target(
                fixture,
                output,
                layout="split",
                connect=endpoint,
                runtime_diagnostics="off",
            )
            if result.returncode != 0 or result.stdout or result.stderr:
                raise ConstructorLoweringFailure(
                    f"{label} warm-server {slug} constructor compile failed\n"
                    f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
                )
        return outputs
    finally:
        server.terminate()
        try:
            server.wait(timeout=5)
        except subprocess.TimeoutExpired:
            server.kill()
            server.wait(timeout=5)


def render_parameter_projects(
    fixture_root: Path,
    *,
    fixture: Path,
    slug: str,
    coverage: frozenset[str],
    validate_project: Callable[[Path], None],
    validate_inspection: Callable[[dict[str, object]], None] | None = None,
) -> tuple[CFixtureProject, ...]:
    projects: list[CFixtureProject] = []
    split_tree: dict[str, bytes] | None = None
    for layout in ("split", "package", "unity"):
        normal = fixture_root / f"{slug}-{layout}"
        reverse = fixture_root / f"{slug}-{layout}-reverse"
        reports: list[tuple[str, dict[str, object]]] = []
        for label, result in (
            (
                f"{layout} {slug} constructor",
                custom_target(
                    fixture,
                    normal,
                    layout=layout,
                    report=validate_inspection is not None and layout == "split",
                    runtime_diagnostics="off",
                ),
            ),
            (
                f"{layout} reversed {slug} constructor",
                custom_target(
                    fixture,
                    reverse,
                    layout=layout,
                    reverse=True,
                    report=validate_inspection is not None and layout == "split",
                    runtime_diagnostics="off",
                ),
            ),
        ):
            if validate_inspection is not None and layout == "split":
                reports.append(emitted_constructor_report(result, label))
            elif result.returncode != 0 or result.stdout or result.stderr:
                raise ConstructorLoweringFailure(
                    f"{label} compile failed\n"
                    f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
                )
        if reports:
            if reports[0][0] != reports[1][0]:
                raise ConstructorLoweringFailure(
                    f"{layout} {slug} constructor report changed with typed-module order"
                )
            validate_inspection(reports[0][1])
        if generated_tree(normal) != generated_tree(reverse):
            raise ConstructorLoweringFailure(
                f"{layout} {slug} constructor changed with typed-module order"
            )
        validate_project(normal)
        if layout == "split":
            split_tree = generated_tree(normal)
        projects.append(
            CFixtureProject(
                f"constructor-{slug}-{layout}",
                tuple(
                    path.relative_to(fixture_root).as_posix()
                    for path in sorted(normal.rglob("*.c"))
                ),
                tuple(
                    path.relative_to(fixture_root).as_posix()
                    for path in sorted((normal / "include").rglob("*.h"))
                ),
                tuple(
                    path.relative_to(fixture_root).as_posix()
                    for path in (
                        normal / "include",
                        normal / "runtime" / "include",
                    )
                    if path.is_dir()
                ),
                "",
                tuple(sorted((*coverage, "strict-c11"))),
            )
        )

    server_first, server_second = render_parameter_server_pair(
        fixture_root, fixture, slug
    )
    if (
        split_tree is None
        or generated_tree(server_first) != split_tree
        or generated_tree(server_second) != split_tree
    ):
        raise ConstructorLoweringFailure(
            f"{slug} constructor output changed under warm compiler-server reuse"
        )
    return tuple(projects)


def render_direct_receiver_failure_project(
    fixture_root: Path,
) -> CFixtureProject:
    """Render the fail-closed constructor path once with order determinism."""

    normal = fixture_root / "direct-receiver-failure-split"
    reverse = fixture_root / "direct-receiver-failure-split-reverse"
    for label, result in (
        (
            "direct-receiver failure",
            custom_target(
                DIRECT_RECEIVER_FAILURE,
                normal,
                layout="split",
                runtime_diagnostics="off",
            ),
        ),
        (
            "reversed direct-receiver failure",
            custom_target(
                DIRECT_RECEIVER_FAILURE,
                reverse,
                layout="split",
                reverse=True,
                runtime_diagnostics="off",
            ),
        ),
    ):
        if result.returncode != 0 or result.stdout or result.stderr:
            raise ConstructorLoweringFailure(
                f"{label} compile failed\n"
                f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
            )
    if generated_tree(normal) != generated_tree(reverse):
        raise ConstructorLoweringFailure(
            "direct-receiver failure output changed with typed-module order"
        )
    validate_direct_receiver_failure_project(normal)
    return CFixtureProject(
        "constructor-direct-receiver-failure",
        tuple(
            path.relative_to(fixture_root).as_posix()
            for path in sorted(normal.rglob("*.c"))
        ),
        tuple(
            path.relative_to(fixture_root).as_posix()
            for path in sorted((normal / "include").rglob("*.h"))
        ),
        tuple(
            path.relative_to(fixture_root).as_posix()
            for path in (
                normal / "include",
                normal / "runtime" / "include",
            )
            if path.is_dir()
        ),
        "",
        tuple(
            sorted(
                (*DIRECT_RECEIVER_FAILURE_NATIVE_COVERAGE, "strict-c11")
            )
        ),
        expected_exit=-signal.SIGABRT,
    )


def validate_alias_stack_storage(output: Path, *, storage_type: str, count: int) -> None:
    """Require the alias program's argument objects to live in automatic storage."""

    main = (output / "src" / "modules" / "Main.c").read_text(encoding="utf-8")
    declarations = main.count(f"struct {storage_type} hxc_l_tmp_object_storage_n")
    allocations = [
        path.name for path in sorted(output.rglob("*.c")) if "hxc_gc_allocate(" in path.read_text(encoding="utf-8")
    ]
    plan = json.loads((output / "hxc.runtime-plan.json").read_text(encoding="utf-8"))
    features = {entry.get("id") for entry in plan.get("selectedFeatures", [])}
    if declarations != count or allocations or "gc" in features:
        raise ConstructorLoweringFailure(
            f"{output.name} did not keep {count} {storage_type} argument(s) in automatic storage: "
            f"declarations={declarations}, allocations={allocations}, features={sorted(features)}"
        )


def validate_function_null_guards(output: Path, *, module: str, function: str, count: int) -> None:
    """Require exactly `count` null guards in one generated function.

    A retained check proves later reloads of the same unchanged local
    non-null (haxe_c-rl9u.3), so only the first read may keep a guard.
    """

    source = (output / "src" / "modules" / f"{module}.c").read_text(encoding="utf-8")
    start = source.find(f" {function}(")
    end = source.find("\n}\n", start)
    if start == -1 or end == -1:
        raise ConstructorLoweringFailure(f"{output.name} has no generated {function}")
    guards = source[start:end].count("== NULL)")
    if guards != count:
        raise ConstructorLoweringFailure(f"{function} kept {guards} null guard(s); expected {count}")


def render_alias_project(
    fixture_root: Path,
    *,
    fixture: Path,
    slug: str,
    coverage: frozenset[str],
    expected_stdout: str,
    expected_exit: int,
    stack_storage: tuple[str, int] | None = None,
    null_guards: tuple[str, str, int] | None = None,
) -> CFixtureProject:
    """Render one immutable-alias program in both typed-module orders.

    `stack_storage` names the argument struct type and how many automatic
    objects `main` must build, so a silent move to collector allocation fails.
    """

    normal = fixture_root / f"{slug}-split"
    reverse = fixture_root / f"{slug}-split-reverse"
    for label, result in (
        (f"{slug}", custom_target(fixture, normal, layout="split", runtime_diagnostics="off")),
        (
            f"reversed {slug}",
            custom_target(fixture, reverse, layout="split", reverse=True, runtime_diagnostics="off"),
        ),
    ):
        if result.returncode != 0 or result.stdout or result.stderr:
            raise ConstructorLoweringFailure(
                f"{label} compile failed\n"
                f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
            )
    if generated_tree(normal) != generated_tree(reverse):
        raise ConstructorLoweringFailure(f"{slug} output changed with typed-module order")
    if stack_storage is not None:
        validate_alias_stack_storage(normal, storage_type=stack_storage[0], count=stack_storage[1])
    if null_guards is not None:
        validate_function_null_guards(normal, module=null_guards[0], function=null_guards[1], count=null_guards[2])
    return CFixtureProject(
        f"constructor-{slug}",
        tuple(path.relative_to(fixture_root).as_posix() for path in sorted(normal.rglob("*.c"))),
        tuple(path.relative_to(fixture_root).as_posix() for path in sorted((normal / "include").rglob("*.h"))),
        tuple(
            path.relative_to(fixture_root).as_posix()
            for path in (normal / "include", normal / "runtime" / "include")
            if path.is_dir()
        ),
        expected_stdout,
        tuple(sorted((*coverage, "strict-c11"))),
        expected_exit=expected_exit,
    )


def render_alias_projects(fixture_root: Path) -> tuple[CFixtureProject, ...]:
    """Render the positive immutable-alias programs (haxe_c-s0bp)."""

    return (
        render_alias_project(
            fixture_root,
            fixture=PARAMETER_ALIAS,
            slug="parameter-alias",
            coverage=PARAMETER_ALIAS_NATIVE_COVERAGE,
            expected_stdout="checked local alias ok\n",
            expected_exit=-signal.SIGABRT,
            stack_storage=("hxc_CheckedCell", 2),
            null_guards=("CheckedLocal", "hxc_CheckedLocal_read", 1),
        ),
        render_alias_project(
            fixture_root,
            fixture=BORROWED_ALIAS,
            slug="borrowed-alias",
            coverage=BORROWED_ALIAS_NATIVE_COVERAGE,
            expected_stdout="",
            expected_exit=0,
            stack_storage=("hxc_BorrowedAliasValue", 1),
        ),
        render_alias_project(
            fixture_root,
            fixture=PARAMETER_ALIAS_INTERFACE,
            slug="parameter-alias-interface",
            coverage=PARAMETER_ALIAS_INTERFACE_NATIVE_COVERAGE,
            expected_stdout="7\n",
            expected_exit=0,
        ),
    )


def check_alias_oracles() -> None:
    """Check the alias programs under Eval before trusting their C."""

    for fixture, expected_stdout, succeeds in (
        (PARAMETER_ALIAS, "checked local alias ok\n", False),
        (BORROWED_ALIAS, "", True),
        (PARAMETER_ALIAS_INTERFACE, "7\n", True),
    ):
        result = run_bounded_process(
            [development_tool("haxe"), "-cp", str(fixture), "-main", "Main", "--interp"],
            cwd=ROOT,
            env=haxe_environment(),
            check=False,
            capture_output=True,
            text=True,
            timeout=30,
        )
        if result.stdout != expected_stdout or (result.returncode == 0) != succeeds:
            raise ConstructorLoweringFailure(
                f"pinned Haxe oracle for {fixture.name} changed\n"
                f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
            )


def check_parameter_alias_only(*, requested_toolchain: str) -> None:
    """Run the immutable local alias contract without unrelated fixtures."""

    check_alias_oracles()
    with tempfile.TemporaryDirectory(prefix="hxc-parameter-alias-focused-") as temporary:
        root = Path(temporary)
        fixture_root = root / "fixture"
        projects = tuple(
            sorted(render_alias_projects(fixture_root), key=lambda project: project.identifier.encode("utf-8"))
        )
        required_coverage = (
            PARAMETER_ALIAS_NATIVE_COVERAGE
            | BORROWED_ALIAS_NATIVE_COVERAGE
            | PARAMETER_ALIAS_INTERFACE_NATIVE_COVERAGE
            | {"strict-c11"}
        )
        for optimization in ("-O0", "-O2"):
            report = run_c_fixture_corpus(
                suite=f"constructor-parameter-alias-{optimization[1:].lower()}",
                projects=projects,
                fixture_root=fixture_root,
                build_root=root / f"c-build-{optimization[1:].lower()}",
                repository_root=ROOT,
                requested_toolchain=requested_toolchain,
                strict_flags=(*C11_STRICT_FLAGS, optimization),
            )
            validate_report(report, required_coverage=required_coverage)
        available_families = {
            toolchain.family for toolchain in resolve_toolchains(requested_toolchain, repository_root=ROOT)
        }
        if "clang" in available_families:
            # The stack argument must stay valid for every alias read: run the
            # same programs under AddressSanitizer and UndefinedBehaviorSanitizer.
            report = run_c_fixture_corpus(
                suite="constructor-parameter-alias-sanitized",
                projects=tuple(
                    replace(project, link_arguments=("-fsanitize=address,undefined",)) for project in projects
                ),
                fixture_root=fixture_root,
                build_root=root / "c-build-sanitized",
                repository_root=ROOT,
                requested_toolchain="clang",
                strict_flags=(*C11_STRICT_FLAGS, *SANITIZER_FLAGS),
            )
            validate_report(report, required_coverage=required_coverage)
        for directory in ("parameter_alias_replaced", "parameter_alias_captured"):
            output = root / directory
            result = custom_target(FIXTURES / directory, output)
            combined = result.stdout + result.stderr
            if (
                result.returncode == 0
                or "HXC1001" not in combined
                or NEGATIVE_CASES[directory] not in combined
                or generated_files(output)
            ):
                raise ConstructorLoweringFailure(
                    f"{directory} did not fail closed with exact HXC1001 and no output\n"
                    f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
                )


def render_managed_record_argument_failure_project(
    fixture_root: Path,
) -> CFixtureProject:
    """Render the fresh-record failure path once with order determinism."""

    normal = fixture_root / "managed-record-argument-failure-split"
    reverse = fixture_root / "managed-record-argument-failure-split-reverse"
    for label, result in (
        (
            "managed-record argument failure",
            custom_target(
                MANAGED_RECORD_ARGUMENT_FAILURE,
                normal,
                layout="split",
                runtime_diagnostics="off",
            ),
        ),
        (
            "reversed managed-record argument failure",
            custom_target(
                MANAGED_RECORD_ARGUMENT_FAILURE,
                reverse,
                layout="split",
                reverse=True,
                runtime_diagnostics="off",
            ),
        ),
    ):
        if result.returncode != 0 or result.stdout or result.stderr:
            raise ConstructorLoweringFailure(
                f"{label} compile failed\n"
                f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
            )
    if generated_tree(normal) != generated_tree(reverse):
        raise ConstructorLoweringFailure(
            "managed-record argument failure output changed with typed-module order"
        )
    validate_managed_record_argument_failure_project(normal)
    return CFixtureProject(
        "constructor-managed-record-argument-failure",
        tuple(
            path.relative_to(fixture_root).as_posix()
            for path in sorted(normal.rglob("*.c"))
        ),
        tuple(
            path.relative_to(fixture_root).as_posix()
            for path in sorted((normal / "include").rglob("*.h"))
        ),
        tuple(
            path.relative_to(fixture_root).as_posix()
            for path in (
                normal / "include",
                normal / "runtime" / "include",
            )
            if path.is_dir()
        ),
        "",
        tuple(
            sorted(
                (*MANAGED_RECORD_ARGUMENT_FAILURE_NATIVE_COVERAGE, "strict-c11")
            )
        ),
        expected_exit=-signal.SIGABRT,
    )


def required_text(value: object, label: str) -> str:
    if not isinstance(value, str):
        raise ConstructorLoweringFailure(f"{label} must be text")
    return value


def required_objects(value: object, label: str) -> list[dict[str, object]]:
    if not isinstance(value, list) or not all(isinstance(item, dict) for item in value):
        raise ConstructorLoweringFailure(f"{label} must be an object array")
    return value


def extract_report(
    result: subprocess.CompletedProcess[str], output: Path, label: str
) -> tuple[str, dict[str, object]]:
    lines = [line for line in result.stdout.splitlines() if line.startswith(REPORT_PREFIX)]
    if result.returncode != 0 or result.stderr or len(lines) != 1:
        raise ConstructorLoweringFailure(
            f"{label} emitted an invalid constructor report\n"
            f"exit={result.returncode}\nstdout:\n{result.stdout}\nstderr:\n{result.stderr}"
        )
    other_lines = [line for line in result.stdout.splitlines() if not line.startswith(REPORT_PREFIX)]
    if other_lines:
        raise ConstructorLoweringFailure(f"{label} emitted unexpected stdout: {other_lines!r}")
    payload = lines[0][len(REPORT_PREFIX) :]
    report = json.loads(payload)
    if not isinstance(report, dict):
        raise ConstructorLoweringFailure(f"{label} report is not an object")
    if generated_files(output) != PRODUCTION_FILES:
        raise ConstructorLoweringFailure(
            f"{label} artifact set drifted: {sorted(generated_files(output))!r}"
        )
    report["header"] = (output / "include/hxc/program.h").read_text(encoding="utf-8")
    report["source"] = (output / "src/program.c").read_text(encoding="utf-8")
    report["symbols"] = json.loads(
        (output / "hxc.symbols.json").read_text(encoding="utf-8")
    )
    report["runtimePlan"] = json.loads(
        (output / "hxc.runtime-plan.json").read_text(encoding="utf-8")
    )
    report["manifest"] = json.loads(
        (output / "hxc.manifest.json").read_text(encoding="utf-8")
    )
    report["abi"] = json.loads((output / "hxc.abi.json").read_text(encoding="utf-8"))
    return payload, report


def emitted_constructor_report(
    result: subprocess.CompletedProcess[str], label: str
) -> tuple[str, dict[str, object]]:
    """Decode one report without assuming the broad snapshot artifact set."""

    lines = [
        line for line in result.stdout.splitlines() if line.startswith(REPORT_PREFIX)
    ]
    unexpected = [
        line
        for line in result.stdout.splitlines()
        if not line.startswith(REPORT_PREFIX)
    ]
    if (
        result.returncode != 0
        or result.stderr
        or unexpected
        or len(lines) != 1
    ):
        raise ConstructorLoweringFailure(
            f"{label} emitted an invalid focused constructor report\n"
            f"exit={result.returncode}\nstdout:\n{result.stdout}\n"
            f"stderr:\n{result.stderr}"
        )
    payload = lines[0][len(REPORT_PREFIX) :]
    report = json.loads(payload)
    if not isinstance(report, dict):
        raise ConstructorLoweringFailure(f"{label} report is not an object")
    return payload, report


def render(
    label: str,
    *,
    reverse: bool = False,
    profile: str = "portable",
    runtime: str | None = None,
) -> tuple[str, dict[str, object]]:
    with tempfile.TemporaryDirectory(prefix="hxc-constructor-render-") as temporary:
        output = Path(temporary) / "generated"
        result = custom_target(
            POSITIVE,
            output,
            profile=profile,
            runtime=runtime,
            reverse=reverse,
            report=True,
        )
        return extract_report(result, output, label)


def function_section(hxcir: str, identifier: str) -> str:
    start_marker = f'  function "{identifier}"'
    end_marker = f'  end function "{identifier}"'
    start = hxcir.find(start_marker)
    end = hxcir.find(end_marker, start)
    if start == -1 or end == -1:
        raise ConstructorLoweringFailure(f"HxcIR omitted function {identifier}")
    return hxcir[start : end + len(end_marker)]


def ordered(section: str, markers: tuple[str, ...], label: str) -> None:
    offset = -1
    for marker in markers:
        next_offset = section.find(marker, offset + 1)
        if next_offset == -1:
            raise ConstructorLoweringFailure(f"{label} omitted {marker!r}")
        if next_offset <= offset:
            raise ConstructorLoweringFailure(f"{label} reordered {marker!r}")
        offset = next_offset


def constructor_map(report: dict[str, object]) -> dict[str, dict[str, object]]:
    records = required_objects(report.get("constructors"), "constructors")
    identifiers = [record.get("id") for record in records]
    if not all(isinstance(identifier, str) for identifier in identifiers):
        raise ConstructorLoweringFailure("constructor records omitted stable IDs")
    if identifiers != sorted(identifiers, key=lambda value: value.encode("utf-8")):
        raise ConstructorLoweringFailure("constructor records are not UTF-8 ordered")
    result = {str(record["id"]): record for record in records}
    if set(result) != set(EXPECTED_CONSTRUCTORS):
        raise ConstructorLoweringFailure(
            f"reachable constructor set drifted: {sorted(result)!r}"
        )
    return result


def validate_runtime_plan(report: dict[str, object], *, profile: str) -> None:
    plan = report.get("runtimePlan")
    manifest = report.get("manifest")
    abi = report.get("abi")
    if not isinstance(plan, dict) or not isinstance(manifest, dict) or not isinstance(abi, dict):
        raise ConstructorLoweringFailure("production report omitted plan, manifest, or ABI")
    proof = plan.get("noRuntimeProof")
    reachability = proof.get("reachability") if isinstance(proof, dict) else None
    if (
        plan.get("schemaVersion") != 2
        or plan.get("status") != "analyzed-runtime-free"
        or plan.get("profile") != profile
        or plan.get("features") != []
        or plan.get("artifacts") != []
        or "bounded-stack-construction" not in plan.get("directDecisions", [])
        or not isinstance(proof, dict)
        or proof.get("status") != "eligible"
        or "compiler-proven stack construction" not in str(proof.get("semanticProof"))
        or not isinstance(reachability, dict)
        or reachability.get("cleanupActions", 0) < 8
        or manifest.get("compilationStatus") != "lowered-direct-value-executable"
        or manifest.get("configuration", {}).get("profile") != profile
        or abi.get("status") != "analyzed-no-public-exports"
        or abi.get("exports") != []
        or abi.get("types") != []
    ):
        raise ConstructorLoweringFailure("constructor runtime-free production contract drifted")


def validate(report: dict[str, object], *, profile: str = "portable") -> None:
    if report.get("schemaVersion") != 1 or report.get("profile") != profile:
        raise ConstructorLoweringFailure(f"constructor report contract drifted for {profile}")
    constructors = constructor_map(report)
    for identifier, (elided, can_fail) in EXPECTED_CONSTRUCTORS.items():
        record = constructors[identifier]
        c_name = record.get("cName")
        if (
            record.get("elided") is not elided
            or record.get("canFail") is not can_fail
            or not isinstance(record.get("haxePath"), str)
            or not isinstance(record.get("instanceId"), str)
            or (elided and c_name is not None)
            or (not elided and (not isinstance(c_name, str) or not c_name))
        ):
            raise ConstructorLoweringFailure(f"constructor record drifted: {identifier}")
        if isinstance(c_name, str) and ("::" in c_name or c_name.startswith("new ")):
            raise ConstructorLoweringFailure("constructor escaped ordinary C function naming")

    hxcir = required_text(report.get("hxcir"), "HxcIR")
    header = required_text(report.get("header"), "header")
    source = required_text(report.get("source"), "source")
    symbols = report.get("symbols")
    if not isinstance(symbols, dict) or symbols.get("algorithm") != "hxc-c-symbol-v3":
        raise ConstructorLoweringFailure("constructor report omitted finalized symbols")
    for label, text in (("HxcIR", hxcir), ("header", header), ("source", source)):
        if str(ROOT) in text or "\\" in text or "hxrt" in text.lower():
            raise ConstructorLoweringFailure(f"{label} leaked a host path or runtime")
    if not hxcir.startswith("hxcir schema=27\n"):
        raise ConstructorLoweringFailure("constructor lowering did not use schema-27 HxcIR")

    leaf = function_section(hxcir, "constructor.LeafRecord")
    ordered(
        leaf,
        (
            "constant value=int(3)",
            'store place=field(dereference("parameter.self"),"secondLeafField")',
            "constant value=int(2)",
            'store place=field(dereference("parameter.self"),"firstLeafField")',
            "constant value=int(6)",
            'dispatch=direct("constructor.BaseRecord")',
            "constant value=int(7)",
        ),
        "derived constructor",
    )
    base = function_section(hxcir, "constructor.BaseRecord")
    ordered(
        base,
        (
            "constant value=int(4)",
            'store place=field(dereference("parameter.self"),"baseField")',
            "constant value=int(5)",
            'store place=field(dereference("parameter.self"),"defaulted")',
        ),
        "base constructor",
    )
    failable_base = function_section(hxcir, "constructor.FailableBase")
    failable_leaf = function_section(hxcir, "constructor.FailableLeaf")
    counter_owner = function_section(hxcir, "constructor.CounterOwner")
    counter_run = function_section(hxcir, "method.CounterOwner.run")
    drive = function_section(hxcir, "function.Main.drive")
    main = function_section(hxcir, "function.Main.main")
    if drive.count("ownership=borrowed-class") != 1:
        raise ConstructorLoweringFailure(
            "direct helper lost its explicit caller-owned class parameter"
        )
    if (
        "failure=status(exception)" not in failable_base
        or "failure=status(exception)" not in failable_leaf
        or 'edge=failure(kind=exception,target=propagate' not in failable_base
        or 'cleanup=["cleanup.construction"."construction.0.initialized"]'
        not in failable_base
        or 'dispatch=direct("constructor.FailableBase")' not in failable_leaf
        or "target=propagate" not in failable_leaf
    ):
        raise ConstructorLoweringFailure("constructor status/cleanup propagation drifted")
    ordered(
        counter_owner,
        (
            "constant value=int(11)",
            'bind-virtual-table place=field(dereference("parameter.self"),"child")',
            "owned-class-field-address",
            'dispatch=direct("constructor.OwnedCounter")',
            'dispatch=virtual(slot="slot.OwnedCounter.add"',
            'store place=field(dereference("parameter.self"),"observedDuringConstruction")',
        ),
        "owned child constructor",
    )
    ordered(
        counter_run,
        (
            "owned-class-field-borrow",
            "compound-load",
            "compound-store",
            "class-field-load",
        ),
        "inlined owned child method",
    )
    if (
        "ownership=borrowed-class storage=automatic" not in counter_run
        or "initialize place=local" not in counter_run
        or counter_run.count("load place=local") < 2
        or "terminator branch" not in counter_run
    ):
        raise ConstructorLoweringFailure(
            "inlined owned-child receiver lost its explicit non-owning local alias"
        )
    ordered(
        main,
        (
            "constant value=int(1)",
            'dispatch=direct("function.ConstructorTrace.mark")',
            "class-default-initialize",
            'dispatch=direct("constructor.LeafRecord")',
            "constructor-complete",
        ),
        "construction call site",
    )
    if (
        'transition=uninitialized->initializing' not in main
        or 'transition=initializing->initialized reason="constructor completed"' not in main
        or 'transition=initializing->destroyed' not in main
        or 'transition=initialized->destroyed' not in main
        or 'target=abort' not in main
        or '"construction.2.partial"' not in main
        or '"construction.1.initialized"' not in main
        or '"construction.0.initialized"' not in main
    ):
        raise ConstructorLoweringFailure("partial-construction cleanup order drifted")

    emitted_names = {
        identifier: record.get("cName") for identifier, record in constructors.items()
    }
    for identifier in ("constructor.EmptyBase", "constructor.EmptyLeaf"):
        if emitted_names[identifier] is not None:
            raise ConstructorLoweringFailure(f"{identifier} was not elided")
    for identifier in (
        "constructor.BaseRecord",
        "constructor.CounterOwner",
        "constructor.FailableBase",
        "constructor.FailableLeaf",
        "constructor.LeafRecord",
        "constructor.OwnedCounter",
    ):
        name = emitted_names[identifier]
        if not isinstance(name, str) or f"{name}(" not in header or f"{name}(" not in source:
            raise ConstructorLoweringFailure(f"emitted constructor missing: {identifier}")
    child_definition = header.find("struct hxc_OwnedCounter {")
    parent_definition = header.find("struct hxc_CounterOwner {")
    if (
        child_definition == -1
        or parent_definition == -1
        or child_definition >= parent_definition
        or "struct hxc_OwnedCounter hxc_child;" not in header
        or "struct hxc_OwnedCounter *hxc_child;" in header
    ):
        raise ConstructorLoweringFailure(
            "owned child did not remain an inline, dependency-ordered class subobject"
        )
    child_bind = source.find(
        "hxc_child.hxc_vtable = &hxc_vtable_compiler_virtual_dispatch_OwnedCounter"
    )
    child_call = source.find("hxc_compiler_constructor_OwnedCounter(")
    if child_bind == -1 or child_call == -1 or child_bind >= child_call:
        raise ConstructorLoweringFailure(
            "owned child virtual identity was not bound before construction"
        )
    if (
        " = { 0 };" not in source
        or "if (!" not in source
        or "abort();" not in source
        or "bool " not in header
        or "int main(void)" not in source
    ):
        raise ConstructorLoweringFailure("structural constructor C emission drifted")
    for forbidden in ("goto ", "malloc(", "calloc(", "realloc(", "free("):
        if forbidden in source:
            raise ConstructorLoweringFailure(
                f"constructor fixture unexpectedly emitted {forbidden.strip()!r}"
            )
    validate_runtime_plan(report, profile=profile)


def normalized_profile(report: dict[str, object]) -> dict[str, object]:
    value = copy.deepcopy(report)
    value.pop("runtimePlan", None)
    value.pop("manifest", None)
    value.pop("abi", None)
    value["profile"] = "<profile>"
    hxcir = value.get("hxcir")
    if isinstance(hxcir, str):
        value["hxcir"] = hxcir.replace(
            'profile="portable"', 'profile="<profile>"'
        ).replace('profile="metal"', 'profile="<profile>"')
    return value


def snapshot_values(report: dict[str, object]) -> dict[str, object]:
    return {
        "constructors.hxcir": required_text(report.get("hxcir"), "HxcIR"),
        "constructors.json": required_objects(report.get("constructors"), "constructors"),
        "program.h": required_text(report.get("header"), "header"),
        "program.c": required_text(report.get("source"), "source"),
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
            raise ConstructorLoweringFailure(
                "constructor snapshots are missing; run "
                "npm run snapshots:update -- --suite constructor-lowering"
            )
        if name.endswith(".json"):
            expected = json.loads(path.read_text(encoding="utf-8"))
            if actual != expected:
                raise ConstructorLoweringFailure(f"{name} semantic snapshot drifted")
        else:
            actual_text = required_text(actual, name)
            expected_text = path.read_text(encoding="utf-8")
            if actual_text != expected_text:
                raise ConstructorLoweringFailure(
                    f"{name} drifted:\n" + difference(expected_text, actual_text, name)
                )


def require_silent_success(
    command: list[str], *, label: str, cwd: Path = ROOT
) -> None:
    result = run_bounded_process(
        command,
        cwd=cwd,
        check=False,
        capture_output=True,
        text=True,
        timeout=30,
    )
    if result.returncode != 0 or result.stdout or result.stderr:
        raise ConstructorLoweringFailure(
            f"{label} failed\nexit={result.returncode}\n"
            f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
        )


def write_generated_fixture(report: dict[str, object], destination: Path) -> None:
    header = destination / "include/hxc/program.h"
    source = destination / "src/program.c"
    header.parent.mkdir(parents=True, exist_ok=True)
    source.parent.mkdir(parents=True, exist_ok=True)
    header.write_text(required_text(report.get("header"), "header"), encoding="utf-8", newline="\n")
    source.write_text(required_text(report.get("source"), "source"), encoding="utf-8", newline="\n")


def compile_failure_fixture(destination: Path) -> None:
    result = custom_target(FAILURE_RUNTIME, destination)
    if result.returncode != 0 or result.stdout or result.stderr:
        raise ConstructorLoweringFailure(
            "failure-runtime fixture did not compile cleanly\n"
            f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
        )


def compile_default_fixture(destination: Path) -> None:
    result = custom_target(DEFAULT_RUNTIME, destination)
    # The fixture creates one object and never allocates again, so no root is
    # published: the five reasons are the object's storage and allocation.
    expected_summary = (
        "HXC2001: hxrt selected 5 dependency-closed feature(s) for 5 typed "
        "runtime root(s): runtime-base, status, alloc, object, gc."
    )
    if (
        result.returncode != 0
        or result.stderr
        or result.stdout.count("HXC2001:") != 1
        or expected_summary not in result.stdout
        or "[ERROR]" in result.stdout
    ):
        raise ConstructorLoweringFailure(
            "default-field runtime fixture did not compile cleanly\n"
            f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
        )
    plan = json.loads((destination / "hxc.runtime-plan.json").read_text(encoding="utf-8"))
    if (
        "bounded-stack-construction" not in plan.get("directDecisions", [])
        or plan.get("features") != DEFAULT_REFERENCE_RUNTIME_FEATURES
        or plan.get("artifacts") != DEFAULT_REFERENCE_RUNTIME_ARTIFACTS
    ):
        raise ConstructorLoweringFailure(
            "default-field runtime fixture lost its exact retained-reference collector plan"
        )


def check_cpp_header(
    fixture_root: Path,
    build_root: Path,
    *,
    requested_toolchain: str,
    include_direct_receiver: bool = True,
) -> None:
    consumers = [
        (
            "constructor",
            (fixture_root / "positive/include",),
            NATIVE / "constructor_header_cpp.cpp",
        )
    ]
    if include_direct_receiver:
        consumers.append(
            (
                "direct-receiver",
                (
                    fixture_root / "direct-receiver-split/include",
                    fixture_root / "direct-receiver-split/runtime/include",
                ),
                NATIVE / "direct_receiver_header_cpp.cpp",
            )
        )
    unconstructed = fixture_root / "unconstructed-interface-field-split"
    if unconstructed.is_dir():
        consumers.append(
            (
                "unconstructed-interface",
                (
                    unconstructed / "include",
                    unconstructed / "runtime/include",
                ),
                NATIVE / "unconstructed_interface_header_cpp.cpp",
            )
        )
    check_cpp_consumers(
        build_root,
        requested_toolchain=requested_toolchain,
        consumers=tuple(consumers),
    )


def check_cpp_consumers(
    build_root: Path,
    *,
    requested_toolchain: str,
    consumers: tuple[tuple[str, tuple[Path, ...], Path], ...],
) -> None:
    """Compile one or more generated private headers as strict C++17."""

    for toolchain in resolve_toolchains(requested_toolchain, repository_root=ROOT):
        command_name = CXX_COMMANDS[toolchain.family]
        compiler = shutil.which(command_name)
        if compiler is None:
            if requested_toolchain != "auto":
                raise ConstructorLoweringFailure(
                    f"required C++ companion {command_name!r} is unavailable"
                )
            print(
                f"constructor-lowering: SKIP optional {toolchain.family} C++17 header consumer"
            )
            continue
        for consumer, includes, source in consumers:
            for optimization in ("-O0", "-O2"):
                output = (
                    build_root
                    / toolchain.family
                    / consumer
                    / optimization[1:].lower()
                )
                output.mkdir(parents=True, exist_ok=True)
                require_silent_success(
                    [
                        compiler,
                        *CXX_STRICT_FLAGS,
                        optimization,
                        *(f"-I{include}" for include in includes),
                        "-c",
                        str(source),
                        "-o",
                        str(output / f"{consumer}_header_cpp.o"),
                    ],
                    label=(
                        f"{toolchain.family} {optimization} {consumer} "
                        "C++17 header"
                    ),
                )


def check_native(
    report: dict[str, object],
    *,
    requested_toolchain: str = "auto",
    render_parameter_fixtures: bool = True,
) -> None:
    with tempfile.TemporaryDirectory(prefix="hxc-constructor-native-") as temporary:
        root = Path(temporary)
        fixture_root = root / "fixture"
        write_generated_fixture(report, fixture_root / "positive")
        compile_failure_fixture(fixture_root / "failure")
        compile_default_fixture(fixture_root / "defaults")
        projects = [
            CFixtureProject(
                "constructor-default-fields",
                ("defaults/src/program.c", *DEFAULT_REFERENCE_RUNTIME_SOURCES),
                (
                    "defaults/include/hxc/program.h",
                    *(
                        f"defaults/{artifact}"
                        for artifact in DEFAULT_REFERENCE_RUNTIME_ARTIFACTS[:5]
                    ),
                ),
                ("defaults/include", "defaults/runtime/include"),
                "",
                (
                    "constructor-default-field-values",
                    "constructor-default-retained-reference-gc",
                    "strict-c11",
                ),
            ),
            CFixtureProject(
                "constructor-failure",
                ("failure/src/program.c",),
                ("failure/include/hxc/program.h",),
                ("failure/include",),
                "",
                ("constructor-cleanup-failure", "strict-c11"),
                expected_exit=-signal.SIGABRT,
            ),
            CFixtureProject(
                "constructor-positive",
                ("positive/src/program.c",),
                ("positive/include/hxc/program.h",),
                ("positive/include",),
                "",
                (
                    "constructor-generated-executable",
                    "constructor-runtime-free",
                    "field-initialization-order",
                    "owned-child-inline-layout",
                    "owned-child-inline-method-borrow",
                    "owned-child-lazy-borrow-alias",
                    "owned-child-stable-identity",
                    "super-constructor-order",
                    "trivial-constructor-elision",
                ),
            ),
        ]
        parameter_projects: tuple[CFixtureProject, ...] = ()
        if render_parameter_fixtures:
            record_projects = render_parameter_projects(
                fixture_root,
                fixture=RECORD_PARAMETER,
                slug="record-parameter",
                coverage=RECORD_NATIVE_COVERAGE,
                validate_project=validate_record_parameter_project,
            )
            managed_record_argument_projects = render_parameter_projects(
                fixture_root,
                fixture=MANAGED_RECORD_ARGUMENT,
                slug="managed-record-argument",
                coverage=MANAGED_RECORD_ARGUMENT_NATIVE_COVERAGE,
                validate_project=validate_managed_record_argument_project,
            )
            managed_enum_argument_projects = render_parameter_projects(
                fixture_root,
                fixture=MANAGED_ENUM_ARGUMENT,
                slug="managed-enum-argument",
                coverage=MANAGED_ENUM_ARGUMENT_NATIVE_COVERAGE,
                validate_project=validate_managed_enum_argument_project,
            )
            nullable_recursive_factory_projects = render_parameter_projects(
                fixture_root,
                fixture=NULLABLE_RECURSIVE_FACTORY,
                slug="nullable-recursive-factory",
                coverage=NULLABLE_RECURSIVE_FACTORY_NATIVE_COVERAGE,
                validate_project=validate_nullable_recursive_factory_project,
            )
            managed_record_argument_failure_project = (
                render_managed_record_argument_failure_project(fixture_root)
            )
            interface_projects = render_parameter_projects(
                fixture_root,
                fixture=INTERFACE_PARAMETER,
                slug="interface-parameter",
                coverage=INTERFACE_NATIVE_COVERAGE,
                validate_project=validate_interface_parameter_project,
            )
            retained_interface_projects = render_parameter_projects(
                fixture_root,
                fixture=RETAINED_INTERFACE_PARAMETER,
                slug="retained-interface-parameter",
                coverage=RETAINED_INTERFACE_NATIVE_COVERAGE,
                validate_project=validate_retained_interface_project,
                validate_inspection=validate_retained_interface_report,
            )
            unconstructed_interface_projects = render_parameter_projects(
                fixture_root,
                fixture=UNCONSTRUCTED_INTERFACE_FIELD,
                slug="unconstructed-interface-field",
                coverage=UNCONSTRUCTED_INTERFACE_NATIVE_COVERAGE,
                validate_project=validate_unconstructed_interface_project,
            )
            default_argument_projects = render_parameter_projects(
                fixture_root,
                fixture=DEFAULT_ARGUMENTS,
                slug="default-arguments",
                coverage=DEFAULT_ARGUMENT_NATIVE_COVERAGE,
                validate_project=validate_default_argument_project,
            )
            array_parameter_projects = render_parameter_projects(
                fixture_root,
                fixture=ARRAY_PARAMETER,
                slug="array-parameter",
                coverage=ARRAY_PARAMETER_NATIVE_COVERAGE,
                validate_project=validate_array_parameter_project,
            )
            string_parameter_projects = render_parameter_projects(
                fixture_root,
                fixture=STRING_PARAMETER,
                slug="string-parameter",
                coverage=STRING_PARAMETER_NATIVE_COVERAGE,
                validate_project=validate_string_parameter_project,
            )
            enum_parameter_projects = render_parameter_projects(
                fixture_root,
                fixture=ENUM_PARAMETER,
                slug="enum-parameter",
                coverage=ENUM_PARAMETER_NATIVE_COVERAGE,
                validate_project=validate_enum_parameter_project,
            )
            enum_payload_parameter_projects = render_parameter_projects(
                fixture_root,
                fixture=ENUM_PAYLOAD_PARAMETER,
                slug="enum-payload-parameter",
                coverage=ENUM_PAYLOAD_PARAMETER_NATIVE_COVERAGE,
                validate_project=validate_enum_payload_parameter_project,
            )
            direct_receiver_projects = render_parameter_projects(
                fixture_root,
                fixture=DIRECT_RECEIVER,
                slug="direct-receiver",
                coverage=DIRECT_RECEIVER_NATIVE_COVERAGE,
                validate_project=validate_direct_receiver_project,
            )
            direct_receiver_failure_project = (
                render_direct_receiver_failure_project(fixture_root)
            )
            direct_argument_projects = render_parameter_projects(
                fixture_root,
                fixture=DIRECT_ARGUMENT,
                slug="direct-argument",
                coverage=DIRECT_ARGUMENT_NATIVE_COVERAGE,
                validate_project=validate_direct_argument_project,
            )
            owned_fallible_projects = render_parameter_projects(
                fixture_root,
                fixture=OWNED_FALLIBLE,
                slug="owned-fallible",
                coverage=OWNED_FALLIBLE_NATIVE_COVERAGE,
                validate_project=validate_owned_fallible_project,
            )
            factory_return_projects = render_parameter_projects(
                fixture_root,
                fixture=FACTORY_RETURN,
                slug="factory-return",
                coverage=FACTORY_RETURN_NATIVE_COVERAGE,
                validate_project=validate_factory_return_project,
            )
            check_alias_oracles()
            alias_projects = render_alias_projects(fixture_root)
            parameter_projects = (
                record_projects
                + managed_record_argument_projects
                + managed_enum_argument_projects
                + nullable_recursive_factory_projects
                + (managed_record_argument_failure_project,)
                + interface_projects
                + retained_interface_projects
                + unconstructed_interface_projects
                + default_argument_projects
                + array_parameter_projects
                + string_parameter_projects
                + enum_parameter_projects
                + enum_payload_parameter_projects
                + direct_receiver_projects
                + (direct_receiver_failure_project,)
                + direct_argument_projects
                + owned_fallible_projects
                + factory_return_projects
                + alias_projects
            )
            projects.extend(parameter_projects)
        ordered_projects = tuple(
            sorted(projects, key=lambda project: project.identifier.encode("utf-8"))
        )
        for optimization in ("-O0", "-O2"):
            native_report = run_c_fixture_corpus(
                suite=f"constructor-lowering-{optimization[1:].lower()}",
                projects=ordered_projects,
                fixture_root=fixture_root,
                build_root=root / f"c-build-{optimization[1:].lower()}",
                repository_root=ROOT,
                requested_toolchain=requested_toolchain,
                strict_flags=(*C11_STRICT_FLAGS, optimization),
            )
            required_coverage = REQUIRED_NATIVE_COVERAGE
            if render_parameter_fixtures:
                required_coverage = (
                    required_coverage
                    | RECORD_NATIVE_COVERAGE
                    | MANAGED_RECORD_ARGUMENT_NATIVE_COVERAGE
                    | MANAGED_ENUM_ARGUMENT_NATIVE_COVERAGE
                    | NULLABLE_RECURSIVE_FACTORY_NATIVE_COVERAGE
                    | MANAGED_RECORD_ARGUMENT_FAILURE_NATIVE_COVERAGE
                    | INTERFACE_NATIVE_COVERAGE
                    | RETAINED_INTERFACE_NATIVE_COVERAGE
                    | UNCONSTRUCTED_INTERFACE_NATIVE_COVERAGE
                    | DEFAULT_ARGUMENT_NATIVE_COVERAGE
                    | ARRAY_PARAMETER_NATIVE_COVERAGE
                    | STRING_PARAMETER_NATIVE_COVERAGE
                    | ENUM_PARAMETER_NATIVE_COVERAGE
                    | ENUM_PAYLOAD_PARAMETER_NATIVE_COVERAGE
                    | DIRECT_RECEIVER_NATIVE_COVERAGE
                    | DIRECT_RECEIVER_FAILURE_NATIVE_COVERAGE
                    | DIRECT_ARGUMENT_NATIVE_COVERAGE
                    | OWNED_FALLIBLE_NATIVE_COVERAGE
                    | FACTORY_RETURN_NATIVE_COVERAGE
                    | PARAMETER_ALIAS_NATIVE_COVERAGE
                    | BORROWED_ALIAS_NATIVE_COVERAGE
                    | PARAMETER_ALIAS_INTERFACE_NATIVE_COVERAGE
                )
            validate_report(native_report, required_coverage=required_coverage)
            encoded = report_json(native_report, compact=True)
            for forbidden in (str(ROOT), str(fixture_root), str(root)):
                if forbidden in encoded:
                    raise ConstructorLoweringFailure(
                        f"native report leaked absolute path {forbidden}"
                    )
        available_families = {
            toolchain.family
            for toolchain in resolve_toolchains(
                requested_toolchain, repository_root=ROOT
            )
        }
        if parameter_projects and "clang" in available_families:
            sanitized_projects = tuple(
                replace(
                    project,
                    link_arguments=("-fsanitize=address,undefined",),
                )
                for project in sorted(
                    parameter_projects,
                    key=lambda project: project.identifier.encode("utf-8"),
                )
            )
            sanitizer_report = run_c_fixture_corpus(
                suite="constructor-parameter-families-sanitized",
                projects=sanitized_projects,
                fixture_root=fixture_root,
                build_root=root / "c-build-sanitized",
                repository_root=ROOT,
                requested_toolchain="clang",
                strict_flags=(*C11_STRICT_FLAGS, *SANITIZER_FLAGS),
            )
            validate_report(
                sanitizer_report,
                required_coverage=(
                    RECORD_NATIVE_COVERAGE
                    | MANAGED_RECORD_ARGUMENT_NATIVE_COVERAGE
                    | MANAGED_ENUM_ARGUMENT_NATIVE_COVERAGE
                    | NULLABLE_RECURSIVE_FACTORY_NATIVE_COVERAGE
                    | MANAGED_RECORD_ARGUMENT_FAILURE_NATIVE_COVERAGE
                    | INTERFACE_NATIVE_COVERAGE
                    | RETAINED_INTERFACE_NATIVE_COVERAGE
                    | UNCONSTRUCTED_INTERFACE_NATIVE_COVERAGE
                    | DEFAULT_ARGUMENT_NATIVE_COVERAGE
                    | ARRAY_PARAMETER_NATIVE_COVERAGE
                    | STRING_PARAMETER_NATIVE_COVERAGE
                    | ENUM_PARAMETER_NATIVE_COVERAGE
                    | ENUM_PAYLOAD_PARAMETER_NATIVE_COVERAGE
                    | DIRECT_RECEIVER_NATIVE_COVERAGE
                    | DIRECT_RECEIVER_FAILURE_NATIVE_COVERAGE
                    | DIRECT_ARGUMENT_NATIVE_COVERAGE
                    | OWNED_FALLIBLE_NATIVE_COVERAGE
                    | FACTORY_RETURN_NATIVE_COVERAGE
                ),
            )
        check_cpp_header(
            fixture_root,
            root / "cxx-build",
            requested_toolchain=requested_toolchain,
            include_direct_receiver=render_parameter_fixtures,
        )


def check_direct_receiver_oracles() -> None:
    """Compare the successful and throwing receiver paths with Haxe Eval."""

    success = run_bounded_process(
        [
            development_tool("haxe"),
            "-cp",
            str(DIRECT_RECEIVER),
            "-main",
            "Main",
            "--interp",
        ],
        cwd=ROOT,
        env=haxe_environment(),
        check=False,
        capture_output=True,
        text=True,
        timeout=30,
    )
    if success.returncode != 0 or success.stdout or success.stderr:
        raise ConstructorLoweringFailure(
            "pinned Haxe direct-receiver oracle failed\n"
            f"stdout:\n{success.stdout}\nstderr:\n{success.stderr}"
        )
    failure = run_bounded_process(
        [
            development_tool("haxe"),
            "-cp",
            str(DIRECT_RECEIVER_FAILURE),
            "-main",
            "Main",
            "--interp",
        ],
        cwd=ROOT,
        env=haxe_environment(),
        check=False,
        capture_output=True,
        text=True,
        timeout=30,
    )
    if (
        failure.returncode == 0
        or failure.stdout
        or "Uncaught exception 99" not in failure.stderr
    ):
        raise ConstructorLoweringFailure(
            "pinned Haxe direct-receiver failure oracle did not throw 99\n"
            f"stdout:\n{failure.stdout}\nstderr:\n{failure.stderr}"
        )


def check_managed_record_argument_oracles() -> None:
    """Compare successful and throwing managed-record paths with Haxe Eval."""

    success = run_bounded_process(
        [
            development_tool("haxe"),
            "-cp",
            str(MANAGED_RECORD_ARGUMENT),
            "-main",
            "Main",
            "--interp",
        ],
        cwd=ROOT,
        env=haxe_environment(),
        check=False,
        capture_output=True,
        text=True,
        timeout=30,
    )
    if success.returncode != 0 or success.stdout or success.stderr:
        raise ConstructorLoweringFailure(
            "pinned Haxe managed-record constructor oracle failed\n"
            f"stdout:\n{success.stdout}\nstderr:\n{success.stderr}"
        )
    failure = run_bounded_process(
        [
            development_tool("haxe"),
            "-cp",
            str(MANAGED_RECORD_ARGUMENT_FAILURE),
            "-main",
            "Main",
            "--interp",
        ],
        cwd=ROOT,
        env=haxe_environment(),
        check=False,
        capture_output=True,
        text=True,
        timeout=30,
    )
    if (
        failure.returncode == 0
        or failure.stdout
        or "Uncaught exception 99" not in failure.stderr
    ):
        raise ConstructorLoweringFailure(
            "pinned Haxe managed-record constructor failure oracle did not throw 99\n"
            f"stdout:\n{failure.stdout}\nstderr:\n{failure.stderr}"
        )


def check_eval_oracle() -> None:
    for label, fixture in (
        ("constructor oracle", ORACLE),
        ("record-parameter oracle", RECORD_PARAMETER),
        ("interface-parameter oracle", INTERFACE_PARAMETER),
        ("default-argument oracle", DEFAULT_ARGUMENTS),
        ("array-parameter oracle", ARRAY_PARAMETER),
        ("string-parameter oracle", STRING_PARAMETER),
        ("enum-parameter oracle", ENUM_PARAMETER),
        ("enum-payload-parameter oracle", ENUM_PAYLOAD_PARAMETER),
        ("direct-call-argument oracle", DIRECT_ARGUMENT),
        ("fallible-inline-child oracle", OWNED_FALLIBLE),
        ("validated-factory oracle", FACTORY_RETURN),
        ("managed-enum-argument oracle", MANAGED_ENUM_ARGUMENT),
        ("nullable-recursive-factory oracle", NULLABLE_RECURSIVE_FACTORY),
    ):
        result = run_bounded_process(
            [
                development_tool("haxe"),
                "-cp",
                str(fixture),
                "-main",
                "Main",
                "--interp",
            ],
            cwd=ROOT,
            env=haxe_environment(),
            check=False,
            capture_output=True,
            text=True,
            timeout=30,
        )
        if result.returncode != 0 or result.stdout or result.stderr:
            raise ConstructorLoweringFailure(
                f"pinned Haxe {label} failed\n"
                f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
            )
    check_managed_record_argument_oracles()
    check_direct_receiver_oracles()


def check_early_exit_oracle() -> None:
    """Prove the focused guard behavior first with Haxe's Eval interpreter."""

    result = run_bounded_process(
        [
            development_tool("haxe"),
            "-cp",
            str(EARLY_EXIT),
            "-main",
            "Main",
            "--interp",
        ],
        cwd=ROOT,
        env=haxe_environment(),
        check=False,
        capture_output=True,
        text=True,
        timeout=30,
    )
    if result.returncode != 0 or result.stdout or result.stderr:
        raise ConstructorLoweringFailure(
            "pinned Haxe early-exit constructor oracle failed\n"
            f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
        )


def validate_early_exit_project(
    output: Path, report: dict[str, object]
) -> None:
    """Prove the guard path omits cleanup while the later path owns it."""

    hxcir = required_text(report.get("hxcir"), "early-exit HxcIR")
    section = function_section(hxcir, "function.Main.run")
    sources = "\n".join(
        path.read_text(encoding="utf-8")
        for path in sorted((output / "src").rglob("*.c"))
    )
    plan = json.loads(
        (output / "hxc.runtime-plan.json").read_text(encoding="utf-8")
    )
    ordered(
        section,
        (
            'terminator return value="value.2" cleanup=[]',
            "class-default-initialize",
            'dispatch=direct("constructor.GuardedValue")',
            "constructor-complete",
            'cleanup=["cleanup.construction"."construction.0.initialized"]',
        ),
        "guarded stack construction",
    )
    constructors = required_objects(
        report.get("constructors"), "early-exit constructors"
    )
    if (
        not hxcir.startswith("hxcir schema=27\n")
        or len(constructors) != 1
        or constructors[0].get("id") != "constructor.GuardedValue"
        or section.count('"construction.0.initialized"') < 2
        or plan.get("features") != []
        or "bounded-stack-construction" not in plan.get("directDecisions", [])
        or "if (" not in sources
        or "hxc_compiler_constructor_GuardedValue" not in sources
        or " = { 0 };" not in sources
    ):
        raise ConstructorLoweringFailure(
            "early-exit constructor lost its typed guard, stack storage, or "
            "runtime-free lifetime plan"
        )
    for forbidden in ("goto ", "malloc(", "calloc(", "realloc(", "hxrt"):
        if forbidden in sources.lower():
            raise ConstructorLoweringFailure(
                f"early-exit constructor emitted forbidden shape {forbidden!r}"
            )


def render_early_exit_project(fixture_root: Path) -> CFixtureProject:
    """Render one split project twice and compare typed-module order."""

    normal = fixture_root / "early-exit-split"
    reverse = fixture_root / "early-exit-split-reverse"
    reports: list[tuple[str, dict[str, object]]] = []
    for label, output, reverse_input in (
        ("early-exit constructor", normal, False),
        ("reversed early-exit constructor", reverse, True),
    ):
        result = custom_target(
            EARLY_EXIT,
            output,
            reverse=reverse_input,
            report=True,
            layout="split",
            runtime_diagnostics="off",
        )
        reports.append(emitted_constructor_report(result, label))
    if (
        reports[0][0] != reports[1][0]
        or generated_tree(normal) != generated_tree(reverse)
    ):
        raise ConstructorLoweringFailure(
            "early-exit constructor output changed with typed-module order"
        )
    validate_early_exit_project(normal, reports[0][1])
    return CFixtureProject(
        "constructor-early-exit",
        tuple(
            path.relative_to(fixture_root).as_posix()
            for path in sorted(normal.rglob("*.c"))
        ),
        tuple(
            path.relative_to(fixture_root).as_posix()
            for path in sorted((normal / "include").rglob("*.h"))
        ),
        tuple(
            path.relative_to(fixture_root).as_posix()
            for path in (
                normal / "include",
                normal / "runtime" / "include",
            )
            if path.is_dir()
        ),
        "",
        tuple(sorted((*EARLY_EXIT_NATIVE_COVERAGE, "strict-c11"))),
    )


def check_path_scoped_negatives() -> None:
    """Keep loop-scoped construction and longer-lived assignment fail-closed."""

    with tempfile.TemporaryDirectory(
        prefix="hxc-constructor-path-scoped-negative-"
    ) as temporary:
        root = Path(temporary)
        for directory in (
            "conditional_assignment_escape",
            "conditional_loop_scope",
        ):
            output = root / directory
            result = custom_target(FIXTURES / directory, output)
            combined = result.stdout + result.stderr
            expected = NEGATIVE_CASES[directory]
            if (
                result.returncode == 0
                or "HXC1001" not in combined
                or expected not in combined
                or generated_files(output)
            ):
                raise ConstructorLoweringFailure(
                    f"{directory} did not retain its exact fail-closed boundary\n"
                    f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
                )


def check_early_exit_only(*, requested_toolchain: str) -> None:
    """Run the complete root-guard constructor slice without older fixtures."""

    check_early_exit_oracle()
    with tempfile.TemporaryDirectory(
        prefix="hxc-early-exit-constructor-focused-"
    ) as temporary:
        root = Path(temporary)
        fixture_root = root / "fixture"
        project = render_early_exit_project(fixture_root)
        required_coverage = EARLY_EXIT_NATIVE_COVERAGE | {"strict-c11"}
        for optimization in ("-O0", "-O2"):
            report = run_c_fixture_corpus(
                suite=f"constructor-early-exit-{optimization[1:].lower()}",
                projects=(project,),
                fixture_root=fixture_root,
                build_root=root / f"c-build-{optimization[1:].lower()}",
                repository_root=ROOT,
                requested_toolchain=requested_toolchain,
                strict_flags=(*C11_STRICT_FLAGS, optimization),
            )
            validate_report(report, required_coverage=required_coverage)
        available_families = {
            toolchain.family
            for toolchain in resolve_toolchains(
                requested_toolchain, repository_root=ROOT
            )
        }
        if "clang" in available_families:
            sanitized = replace(
                project,
                link_arguments=("-fsanitize=address,undefined",),
            )
            report = run_c_fixture_corpus(
                suite="constructor-early-exit-sanitized",
                projects=(sanitized,),
                fixture_root=fixture_root,
                build_root=root / "c-build-sanitized",
                repository_root=ROOT,
                requested_toolchain="clang",
                strict_flags=(*C11_STRICT_FLAGS, *SANITIZER_FLAGS),
            )
            validate_report(report, required_coverage=required_coverage)


def check_path_scoped_oracle() -> None:
    """Prove the admitted successful paths first with Haxe's Eval interpreter."""

    result = run_bounded_process(
        [
            development_tool("haxe"),
            "-cp",
            str(CONDITIONAL),
            "-main",
            "Main",
            "--interp",
        ],
        cwd=ROOT,
        env=haxe_environment(),
        check=False,
        capture_output=True,
        text=True,
        timeout=30,
    )
    if result.returncode != 0 or result.stdout or result.stderr:
        raise ConstructorLoweringFailure(
            "pinned Haxe path-scoped constructor oracle failed\n"
            f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
        )


def validate_path_scoped_project(output: Path, report: dict[str, object]) -> None:
    """Prove sibling paths and each branch exit own the exact cleanup list."""

    hxcir = required_text(report.get("hxcir"), "path-scoped HxcIR")
    branch_sum = function_section(hxcir, "function.Main.branchSum")
    branch_failure = function_section(hxcir, "function.Main.branchFailure")
    sources = "\n".join(
        path.read_text(encoding="utf-8")
        for path in sorted((output / "src").rglob("*.c"))
    )
    reverse_cleanup = (
        'cleanup=["cleanup.construction"."construction.1.initialized",'
        '"cleanup.construction"."construction.0.initialized"]'
    )
    if (
        branch_sum.count('dispatch=direct("constructor.ConditionalValue")') != 2
        or branch_sum.count("destroy-scoped-class-owner") != 2
        or reverse_cleanup not in branch_sum
        or 'terminator return value=' not in branch_sum
        or "cleanup=[]" not in branch_sum
        or '"construction.1.partial"' not in branch_failure
        or '"construction.0.initialized"' not in branch_failure
        or "target=abort" not in branch_failure
        or "bounded-stack-construction" not in json.loads(
            (output / "hxc.runtime-plan.json").read_text(encoding="utf-8")
        ).get("directDecisions", [])
        or "goto " in sources
        or "malloc(" in sources
        or "calloc(" in sources
        or "hxrt" in sources.lower()
    ):
        raise ConstructorLoweringFailure(
            "path-scoped constructor lost branch cleanup, failure cleanup, or "
            "runtime-free automatic storage"
        )


def render_path_scoped_projects(
    fixture_root: Path,
) -> tuple[CFixtureProject, CFixtureProject]:
    """Render the successful branch fixture twice and compare typed-module order."""

    normal = fixture_root / "path-scoped-split"
    reverse = fixture_root / "path-scoped-split-reverse"
    reports: list[tuple[str, dict[str, object]]] = []
    for label, output, reverse_input in (
        ("path-scoped constructor", normal, False),
        ("reversed path-scoped constructor", reverse, True),
    ):
        result = custom_target(
            CONDITIONAL,
            output,
            reverse=reverse_input,
            report=True,
            layout="split",
            runtime_diagnostics="off",
        )
        reports.append(emitted_constructor_report(result, label))
    if reports[0][0] != reports[1][0] or generated_tree(normal) != generated_tree(
        reverse
    ):
        raise ConstructorLoweringFailure(
            "path-scoped constructor output changed with typed-module order"
        )
    validate_path_scoped_project(normal, reports[0][1])
    success_sources = tuple(
        path.relative_to(fixture_root).as_posix()
        for path in sorted(normal.rglob("*.c"))
    )
    success = CFixtureProject(
        "constructor-path-scoped",
        success_sources,
        tuple(
            path.relative_to(fixture_root).as_posix()
            for path in sorted((normal / "include").rglob("*.h"))
        ),
        tuple(
            path.relative_to(fixture_root).as_posix()
            for path in (normal / "include", normal / "runtime" / "include")
            if path.is_dir()
        ),
        "",
        tuple(sorted((*PATH_SCOPED_NATIVE_COVERAGE, "strict-c11"))),
    )
    native_failure = normal / "native" / "path_scoped_failure.c"
    native_failure.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(NATIVE / "path_scoped_failure.c", native_failure)
    generated_main = (normal / "src" / "hxc" / "main.c").relative_to(
        fixture_root
    ).as_posix()
    failure = CFixtureProject(
        "constructor-path-scoped-failure",
        tuple(source for source in success_sources if source != generated_main)
        + (native_failure.relative_to(fixture_root).as_posix(),),
        success.headers,
        success.include_directories,
        "",
        (
            "constructor-path-scoped-failure",
            "strict-c11",
        ),
        expected_exit=-signal.SIGABRT,
    )
    return success, failure


def check_path_scoped_only(
    *, requested_toolchain: str, include_negatives: bool = True
) -> None:
    """Run the complete bounded path-scoped constructor proof."""

    check_path_scoped_oracle()
    with tempfile.TemporaryDirectory(
        prefix="hxc-path-scoped-constructor-focused-"
    ) as temporary:
        root = Path(temporary)
        fixture_root = root / "fixture"
        success, failure = render_path_scoped_projects(fixture_root)
        projects = (success, failure)
        required_coverage = PATH_SCOPED_NATIVE_COVERAGE | {"strict-c11"}
        for optimization in ("-O0", "-O2"):
            native_report = run_c_fixture_corpus(
                suite=f"constructor-path-scoped-{optimization[1:].lower()}",
                projects=projects,
                fixture_root=fixture_root,
                build_root=root / f"c-build-{optimization[1:].lower()}",
                repository_root=ROOT,
                requested_toolchain=requested_toolchain,
                strict_flags=(*C11_STRICT_FLAGS, optimization),
            )
            validate_report(native_report, required_coverage=required_coverage)
        available_families = {
            toolchain.family
            for toolchain in resolve_toolchains(
                requested_toolchain, repository_root=ROOT
            )
        }
        if "clang" in available_families:
            sanitized = tuple(
                replace(project, link_arguments=("-fsanitize=address,undefined",))
                for project in projects
            )
            native_report = run_c_fixture_corpus(
                suite="constructor-path-scoped-sanitized",
                projects=sanitized,
                fixture_root=fixture_root,
                build_root=root / "c-build-sanitized",
                repository_root=ROOT,
                requested_toolchain="clang",
                strict_flags=(*C11_STRICT_FLAGS, *SANITIZER_FLAGS),
            )
            validate_report(native_report, required_coverage=required_coverage)
        check_cpp_consumers(
            root / "cpp-build",
            requested_toolchain=requested_toolchain,
            consumers=((
                "path-scoped",
                (fixture_root / "path-scoped-split" / "include",),
                NATIVE / "path_scoped_header_cpp.cpp",
            ),),
        )
    if include_negatives:
        check_path_scoped_negatives()


def check_local_reassignment_oracle() -> None:
    """Prove replacement order and loop behavior first with Haxe Eval."""

    result = run_bounded_process(
        [
            development_tool("haxe"),
            "-cp",
            str(LOCAL_REASSIGNMENT),
            "-main",
            "Main",
            "--interp",
        ],
        cwd=ROOT,
        env=haxe_environment(),
        check=False,
        capture_output=True,
        text=True,
        timeout=30,
    )
    if result.returncode != 0 or result.stdout or result.stderr:
        raise ConstructorLoweringFailure(
            "pinned Haxe local-reassignment oracle failed\n"
            f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
        )


def validate_local_reassignment_project(
    output: Path, report: dict[str, object]
) -> None:
    """Prove in-place storage reuse, evaluation order, and exact failure cleanup."""

    hxcir = required_text(report.get("hxcir"), "local-reassignment HxcIR")
    rebuild = function_section(hxcir, "function.Main.rebuildText")
    failure = function_section(hxcir, "function.Main.replacementFailure")
    sources = "\n".join(
        path.read_text(encoding="utf-8")
        for path in sorted((output / "src").rglob("*.c"))
    )
    failure_call = failure[failure.index("reconstructed-constructor-call") :]
    ordered(
        rebuild,
        (
            'dispatch=direct("method.ReplaceableValue.read")',
            "string-concat",
            "release-reconstructed-class-field",
            "destroy-reconstructed-class-owner",
            "class-reinitialize",
            "reconstructed-constructor-call",
        ),
        "local replacement evaluation and cleanup",
    )
    if (
        "transition=destroyed->initializing" not in rebuild
        or 'dispatch=direct("constructor.StringBuf")' not in hxcir
        or '"construction.0.string-field.text.release"' not in failure_call
        or '"construction.0.partial"' not in failure_call
        or '"construction.0.initialized"' in failure_call.split("\n", 1)[0]
        or " = (struct hxc_ReplaceableValue){ 0 };" not in sources
        or " = (struct hxc_StringBuf){ 0 };" not in sources
        or "malloc(" in sources
        or "calloc(" in sources
        or "goto " in sources
    ):
        raise ConstructorLoweringFailure(
            "local class reassignment lost stable storage, managed cleanup, "
            "or replacement failure ownership"
        )


def render_local_reassignment_project(
    fixture_root: Path,
) -> tuple[CFixtureProject, CFixtureProject]:
    """Render the replacement fixture twice and return success/failure consumers."""

    normal = fixture_root / "local-reassignment-split"
    reverse = fixture_root / "local-reassignment-split-reverse"
    reports: list[tuple[str, dict[str, object]]] = []
    for label, output, reverse_input in (
        ("local reassignment", normal, False),
        ("reversed local reassignment", reverse, True),
    ):
        result = custom_target(
            LOCAL_REASSIGNMENT,
            output,
            reverse=reverse_input,
            report=True,
            layout="split",
            runtime_diagnostics="off",
        )
        reports.append(emitted_constructor_report(result, label))
    if reports[0][0] != reports[1][0] or generated_tree(normal) != generated_tree(
        reverse
    ):
        raise ConstructorLoweringFailure(
            "local class reassignment changed with typed-module order"
        )
    validate_local_reassignment_project(normal, reports[0][1])
    sources = tuple(
        path.relative_to(fixture_root).as_posix()
        for path in sorted(normal.rglob("*.c"))
    )
    headers = tuple(
        path.relative_to(fixture_root).as_posix()
        for path in sorted((normal / "include").rglob("*.h"))
    )
    includes = tuple(
        path.relative_to(fixture_root).as_posix()
        for path in (normal / "include", normal / "runtime" / "include")
        if path.is_dir()
    )
    success = CFixtureProject(
        "constructor-local-reassignment",
        sources,
        headers,
        includes,
        "",
        tuple(sorted((*LOCAL_REASSIGNMENT_NATIVE_COVERAGE, "strict-c11"))),
    )
    native_failure = normal / "native" / "local_reassignment_failure.c"
    native_failure.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(NATIVE / "local_reassignment_failure.c", native_failure)
    generated_main = (normal / "src" / "hxc" / "main.c").relative_to(
        fixture_root
    ).as_posix()
    failure = CFixtureProject(
        "constructor-local-reassignment-failure",
        tuple(source for source in sources if source != generated_main)
        + (native_failure.relative_to(fixture_root).as_posix(),),
        headers,
        includes,
        "",
        ("constructor-local-reassignment-failure-cleanup", "strict-c11"),
        expected_exit=-signal.SIGABRT,
    )
    return success, failure


def check_local_reassignment_only(*, requested_toolchain: str) -> None:
    """Run Eval, deterministic generation, strict C, and sanitizer replacement proof."""

    check_local_reassignment_oracle()
    with tempfile.TemporaryDirectory(
        prefix="hxc-local-reassignment-focused-"
    ) as temporary:
        root = Path(temporary)
        fixture_root = root / "fixture"
        projects = render_local_reassignment_project(fixture_root)
        required = LOCAL_REASSIGNMENT_NATIVE_COVERAGE | {"strict-c11"}
        for optimization in ("-O0", "-O2"):
            report = run_c_fixture_corpus(
                suite=f"constructor-local-reassignment-{optimization[1:].lower()}",
                projects=projects,
                fixture_root=fixture_root,
                build_root=root / f"c-build-{optimization[1:].lower()}",
                repository_root=ROOT,
                requested_toolchain=requested_toolchain,
                strict_flags=(*C11_STRICT_FLAGS, optimization),
            )
            validate_report(report, required_coverage=required)
        if "clang" in {
            toolchain.family
            for toolchain in resolve_toolchains(
                requested_toolchain, repository_root=ROOT
            )
        }:
            sanitized = tuple(
                replace(project, link_arguments=("-fsanitize=address,undefined",))
                for project in projects
            )
            report = run_c_fixture_corpus(
                suite="constructor-local-reassignment-sanitized",
                projects=sanitized,
                fixture_root=fixture_root,
                build_root=root / "c-build-sanitized",
                repository_root=ROOT,
                requested_toolchain="clang",
                strict_flags=(*C11_STRICT_FLAGS, *SANITIZER_FLAGS),
            )
            validate_report(report, required_coverage=required)


def check_factory_return_only(*, requested_toolchain: str) -> None:
    """Run the guarded factory's complete lifetime slice without older fixtures."""

    result = run_bounded_process(
        [
            development_tool("haxe"),
            "-cp",
            str(FACTORY_RETURN),
            "-main",
            "Main",
            "--interp",
        ],
        cwd=ROOT,
        env=haxe_environment(),
        check=False,
        capture_output=True,
        text=True,
        timeout=30,
    )
    if result.returncode != 0 or result.stdout or result.stderr:
        raise ConstructorLoweringFailure(
            "pinned Haxe validated-factory oracle failed\n"
            f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
        )

    with tempfile.TemporaryDirectory(
        prefix="hxc-factory-return-focused-"
    ) as temporary:
        root = Path(temporary)
        fixture_root = root / "fixture"
        projects = render_parameter_projects(
            fixture_root,
            fixture=FACTORY_RETURN,
            slug="factory-return",
            coverage=FACTORY_RETURN_NATIVE_COVERAGE,
            validate_project=validate_factory_return_project,
        )
        ordered_projects = tuple(
            sorted(projects, key=lambda project: project.identifier.encode("utf-8"))
        )
        required_coverage = FACTORY_RETURN_NATIVE_COVERAGE | {"strict-c11"}
        for optimization in ("-O0", "-O2"):
            report = run_c_fixture_corpus(
                suite=f"constructor-factory-return-{optimization[1:].lower()}",
                projects=ordered_projects,
                fixture_root=fixture_root,
                build_root=root / f"c-build-{optimization[1:].lower()}",
                repository_root=ROOT,
                requested_toolchain=requested_toolchain,
                strict_flags=(*C11_STRICT_FLAGS, optimization),
            )
            validate_report(report, required_coverage=required_coverage)

        available_families = {
            toolchain.family
            for toolchain in resolve_toolchains(
                requested_toolchain, repository_root=ROOT
            )
        }
        if "clang" in available_families:
            sanitized_projects = tuple(
                replace(
                    project,
                    link_arguments=("-fsanitize=address,undefined",),
                )
                for project in ordered_projects
            )
            report = run_c_fixture_corpus(
                suite="constructor-factory-return-sanitized",
                projects=sanitized_projects,
                fixture_root=fixture_root,
                build_root=root / "c-build-sanitized",
                repository_root=ROOT,
                requested_toolchain="clang",
                strict_flags=(*C11_STRICT_FLAGS, *SANITIZER_FLAGS),
            )
            validate_report(report, required_coverage=required_coverage)

        check_cpp_consumers(
            root / "cxx-build",
            requested_toolchain=requested_toolchain,
            consumers=(
                (
                    "factory-return",
                    (
                        fixture_root / "factory-return-split/include",
                        fixture_root / "factory-return-split/runtime/include",
                    ),
                    NATIVE / "factory_return_header_cpp.cpp",
                ),
            ),
        )


def check_managed_enum_argument_only(*, requested_toolchain: str) -> None:
    """Run the fresh managed-enum constructor ownership slice by itself."""

    result = run_bounded_process(
        [
            development_tool("haxe"),
            "-cp",
            str(MANAGED_ENUM_ARGUMENT),
            "-main",
            "Main",
            "--interp",
        ],
        cwd=ROOT,
        env=haxe_environment(),
        check=False,
        capture_output=True,
        text=True,
        timeout=30,
    )
    if result.returncode != 0 or result.stdout or result.stderr:
        raise ConstructorLoweringFailure(
            "pinned Haxe managed-enum constructor oracle failed\n"
            f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
        )

    with tempfile.TemporaryDirectory(
        prefix="hxc-managed-enum-argument-focused-"
    ) as temporary:
        root = Path(temporary)
        fixture_root = root / "fixture"
        _, report = emitted_constructor_report(
            custom_target(
                MANAGED_ENUM_ARGUMENT,
                fixture_root / "managed-enum-argument-report",
                report=True,
                layout="split",
                runtime_diagnostics="off",
            ),
            "managed-enum argument",
        )
        validate_managed_enum_argument_report(report)

        projects = render_parameter_projects(
            fixture_root,
            fixture=MANAGED_ENUM_ARGUMENT,
            slug="managed-enum-argument",
            coverage=MANAGED_ENUM_ARGUMENT_NATIVE_COVERAGE,
            validate_project=validate_managed_enum_argument_project,
        )
        ordered_projects = tuple(
            sorted(projects, key=lambda project: project.identifier.encode("utf-8"))
        )
        required_coverage = MANAGED_ENUM_ARGUMENT_NATIVE_COVERAGE | {"strict-c11"}
        for optimization in ("-O0", "-O2"):
            native_report = run_c_fixture_corpus(
                suite=f"constructor-managed-enum-argument-{optimization[1:].lower()}",
                projects=ordered_projects,
                fixture_root=fixture_root,
                build_root=root / f"c-build-{optimization[1:].lower()}",
                repository_root=ROOT,
                requested_toolchain=requested_toolchain,
                strict_flags=(*C11_STRICT_FLAGS, optimization),
            )
            validate_report(native_report, required_coverage=required_coverage)

        available_families = {
            toolchain.family
            for toolchain in resolve_toolchains(
                requested_toolchain, repository_root=ROOT
            )
        }
        if "clang" in available_families:
            sanitized_projects = tuple(
                replace(
                    project,
                    link_arguments=("-fsanitize=address,undefined",),
                )
                for project in ordered_projects
            )
            native_report = run_c_fixture_corpus(
                suite="constructor-managed-enum-argument-sanitized",
                projects=sanitized_projects,
                fixture_root=fixture_root,
                build_root=root / "c-build-sanitized",
                repository_root=ROOT,
                requested_toolchain="clang",
                strict_flags=(*C11_STRICT_FLAGS, *SANITIZER_FLAGS),
            )
            validate_report(native_report, required_coverage=required_coverage)

        check_cpp_consumers(
            root / "cxx-build",
            requested_toolchain=requested_toolchain,
            consumers=(
                (
                    "managed-enum-argument",
                    (
                        fixture_root / "managed-enum-argument-split/include",
                        fixture_root / "managed-enum-argument-split/runtime/include",
                    ),
                    NATIVE / "managed_enum_argument_header_cpp.cpp",
                ),
            ),
        )


def check_nullable_recursive_factory_only(*, requested_toolchain: str) -> None:
    """Run the nullable recursive class-result ownership slice by itself."""

    result = run_bounded_process(
        [
            development_tool("haxe"),
            "-cp",
            str(NULLABLE_RECURSIVE_FACTORY),
            "-main",
            "Main",
            "--interp",
        ],
        cwd=ROOT,
        env=haxe_environment(),
        check=False,
        capture_output=True,
        text=True,
        timeout=30,
    )
    if result.returncode != 0 or result.stdout or result.stderr:
        raise ConstructorLoweringFailure(
            "pinned Haxe nullable-recursive factory oracle failed\n"
            f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
        )

    with tempfile.TemporaryDirectory(
        prefix="hxc-nullable-recursive-factory-focused-"
    ) as temporary:
        root = Path(temporary)
        fixture_root = root / "fixture"
        _, report = emitted_constructor_report(
            custom_target(
                NULLABLE_RECURSIVE_FACTORY,
                fixture_root / "nullable-recursive-factory-report",
                report=True,
                layout="split",
                runtime_diagnostics="off",
            ),
            "nullable-recursive factory",
        )
        validate_nullable_recursive_factory_report(report)

        projects = render_parameter_projects(
            fixture_root,
            fixture=NULLABLE_RECURSIVE_FACTORY,
            slug="nullable-recursive-factory",
            coverage=NULLABLE_RECURSIVE_FACTORY_NATIVE_COVERAGE,
            validate_project=validate_nullable_recursive_factory_project,
        )
        ordered_projects = tuple(
            sorted(projects, key=lambda project: project.identifier.encode("utf-8"))
        )
        required_coverage = NULLABLE_RECURSIVE_FACTORY_NATIVE_COVERAGE | {
            "strict-c11"
        }
        for optimization in ("-O0", "-O2"):
            native_report = run_c_fixture_corpus(
                suite=f"constructor-nullable-recursive-factory-{optimization[1:].lower()}",
                projects=ordered_projects,
                fixture_root=fixture_root,
                build_root=root / f"c-build-{optimization[1:].lower()}",
                repository_root=ROOT,
                requested_toolchain=requested_toolchain,
                strict_flags=(*C11_STRICT_FLAGS, optimization),
            )
            validate_report(native_report, required_coverage=required_coverage)

        available_families = {
            toolchain.family
            for toolchain in resolve_toolchains(
                requested_toolchain, repository_root=ROOT
            )
        }
        if "clang" in available_families:
            sanitized_projects = tuple(
                replace(
                    project,
                    link_arguments=("-fsanitize=address,undefined",),
                )
                for project in ordered_projects
            )
            native_report = run_c_fixture_corpus(
                suite="constructor-nullable-recursive-factory-sanitized",
                projects=sanitized_projects,
                fixture_root=fixture_root,
                build_root=root / "c-build-sanitized",
                repository_root=ROOT,
                requested_toolchain="clang",
                strict_flags=(*C11_STRICT_FLAGS, *SANITIZER_FLAGS),
            )
            validate_report(native_report, required_coverage=required_coverage)

        check_cpp_consumers(
            root / "cxx-build",
            requested_toolchain=requested_toolchain,
            consumers=(
                (
                    "nullable-recursive-factory",
                    (
                        fixture_root / "nullable-recursive-factory-split/include",
                        fixture_root
                        / "nullable-recursive-factory-split/runtime/include",
                    ),
                    NATIVE / "nullable_recursive_factory_header_cpp.cpp",
                ),
            ),
        )


def check_direct_receiver_only(*, requested_toolchain: str) -> None:
    """Run the complete direct-receiver slice without unrelated constructors."""

    check_direct_receiver_oracles()
    with tempfile.TemporaryDirectory(
        prefix="hxc-direct-receiver-focused-"
    ) as temporary:
        root = Path(temporary)
        fixture_root = root / "fixture"
        projects = render_parameter_projects(
            fixture_root,
            fixture=DIRECT_RECEIVER,
            slug="direct-receiver",
            coverage=DIRECT_RECEIVER_NATIVE_COVERAGE,
            validate_project=validate_direct_receiver_project,
        )
        failure_project = render_direct_receiver_failure_project(fixture_root)
        ordered_projects = tuple(
            sorted(
                (*projects, failure_project),
                key=lambda project: project.identifier.encode("utf-8"),
            )
        )
        required_coverage = (
            DIRECT_RECEIVER_NATIVE_COVERAGE
            | DIRECT_RECEIVER_FAILURE_NATIVE_COVERAGE
            | {"strict-c11"}
        )
        for optimization in ("-O0", "-O2"):
            report = run_c_fixture_corpus(
                suite=f"constructor-direct-receiver-{optimization[1:].lower()}",
                projects=ordered_projects,
                fixture_root=fixture_root,
                build_root=root / f"c-build-{optimization[1:].lower()}",
                repository_root=ROOT,
                requested_toolchain=requested_toolchain,
                strict_flags=(*C11_STRICT_FLAGS, optimization),
            )
            validate_report(report, required_coverage=required_coverage)
        available_families = {
            toolchain.family
            for toolchain in resolve_toolchains(
                requested_toolchain, repository_root=ROOT
            )
        }
        if "clang" in available_families:
            sanitized_projects = tuple(
                replace(
                    project,
                    link_arguments=("-fsanitize=address,undefined",),
                )
                for project in ordered_projects
            )
            report = run_c_fixture_corpus(
                suite="constructor-direct-receiver-sanitized",
                projects=sanitized_projects,
                fixture_root=fixture_root,
                build_root=root / "c-build-sanitized",
                repository_root=ROOT,
                requested_toolchain="clang",
                strict_flags=(*C11_STRICT_FLAGS, *SANITIZER_FLAGS),
            )
            validate_report(report, required_coverage=required_coverage)
        check_cpp_consumers(
            root / "cxx-build",
            requested_toolchain=requested_toolchain,
            consumers=(
                (
                    "direct-receiver",
                    (
                        fixture_root / "direct-receiver-split/include",
                        fixture_root / "direct-receiver-split/runtime/include",
                    ),
                    NATIVE / "direct_receiver_header_cpp.cpp",
                ),
            ),
        )


def check_direct_argument_only(*, requested_toolchain: str) -> None:
    """Run the fresh synchronous call-argument contract without unrelated fixtures."""

    result = run_bounded_process(
        [
            development_tool("haxe"),
            "-cp",
            str(DIRECT_ARGUMENT),
            "-main",
            "Main",
            "--interp",
        ],
        cwd=ROOT,
        env=haxe_environment(),
        check=False,
        capture_output=True,
        text=True,
        timeout=30,
    )
    if result.returncode != 0 or result.stdout or result.stderr:
        raise ConstructorLoweringFailure(
            "pinned Haxe direct-argument oracle failed\n"
            f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
        )
    with tempfile.TemporaryDirectory(
        prefix="hxc-direct-argument-focused-"
    ) as temporary:
        root = Path(temporary)
        fixture_root = root / "fixture"
        projects = tuple(
            sorted(
                render_parameter_projects(
                    fixture_root,
                    fixture=DIRECT_ARGUMENT,
                    slug="direct-argument",
                    coverage=DIRECT_ARGUMENT_NATIVE_COVERAGE,
                    validate_project=validate_direct_argument_project,
                ),
                key=lambda project: project.identifier.encode("utf-8"),
            )
        )
        required_coverage = DIRECT_ARGUMENT_NATIVE_COVERAGE | {"strict-c11"}
        for optimization in ("-O0", "-O2"):
            report = run_c_fixture_corpus(
                suite=f"constructor-direct-argument-{optimization[1:].lower()}",
                projects=projects,
                fixture_root=fixture_root,
                build_root=root / f"c-build-{optimization[1:].lower()}",
                repository_root=ROOT,
                requested_toolchain=requested_toolchain,
                strict_flags=(*C11_STRICT_FLAGS, optimization),
            )
            validate_report(report, required_coverage=required_coverage)
        available_families = {
            toolchain.family
            for toolchain in resolve_toolchains(
                requested_toolchain, repository_root=ROOT
            )
        }
        if "clang" in available_families:
            sanitized_projects = tuple(
                replace(
                    project,
                    link_arguments=("-fsanitize=address,undefined",),
                )
                for project in projects
            )
            report = run_c_fixture_corpus(
                suite="constructor-direct-argument-sanitized",
                projects=sanitized_projects,
                fixture_root=fixture_root,
                build_root=root / "c-build-sanitized",
                repository_root=ROOT,
                requested_toolchain="clang",
                strict_flags=(*C11_STRICT_FLAGS, *SANITIZER_FLAGS),
            )
            validate_report(report, required_coverage=required_coverage)


def check_managed_record_argument_only(*, requested_toolchain: str) -> None:
    """Run the fresh managed-record constructor ownership slice by itself."""

    check_managed_record_argument_oracles()
    with tempfile.TemporaryDirectory(
        prefix="hxc-managed-record-argument-focused-"
    ) as temporary:
        root = Path(temporary)
        fixture_root = root / "fixture"
        normal = fixture_root / "managed-record-argument-split"
        reverse = fixture_root / "managed-record-argument-split-reverse"
        reports: list[tuple[str, dict[str, object]]] = []
        for label, output, reverse_input in (
            ("managed-record argument", normal, False),
            ("reversed managed-record argument", reverse, True),
        ):
            reports.append(
                emitted_constructor_report(
                    custom_target(
                        MANAGED_RECORD_ARGUMENT,
                        output,
                        reverse=reverse_input,
                        report=True,
                        layout="split",
                        runtime_diagnostics="off",
                    ),
                    label,
                )
            )
        if (
            reports[0][0] != reports[1][0]
            or generated_tree(normal) != generated_tree(reverse)
        ):
            raise ConstructorLoweringFailure(
                "managed-record constructor output changed with typed-module order"
            )
        validate_managed_record_argument_project(normal)
        validate_managed_record_argument_report(reports[0][1])
        success_project = CFixtureProject(
            "constructor-managed-record-argument",
            tuple(
                path.relative_to(fixture_root).as_posix()
                for path in sorted(normal.rglob("*.c"))
            ),
            tuple(
                path.relative_to(fixture_root).as_posix()
                for path in sorted((normal / "include").rglob("*.h"))
            ),
            tuple(
                path.relative_to(fixture_root).as_posix()
                for path in (
                    normal / "include",
                    normal / "runtime" / "include",
                )
                if path.is_dir()
            ),
            "",
            tuple(sorted((*MANAGED_RECORD_ARGUMENT_NATIVE_COVERAGE, "strict-c11"))),
        )
        failure_project = render_managed_record_argument_failure_project(
            fixture_root
        )
        projects = tuple(
            sorted(
                (success_project, failure_project),
                key=lambda project: project.identifier.encode("utf-8"),
            )
        )
        required_coverage = (
            MANAGED_RECORD_ARGUMENT_NATIVE_COVERAGE
            | MANAGED_RECORD_ARGUMENT_FAILURE_NATIVE_COVERAGE
            | {"strict-c11"}
        )
        for optimization in ("-O0", "-O2"):
            report = run_c_fixture_corpus(
                suite=f"constructor-managed-record-argument-{optimization[1:].lower()}",
                projects=projects,
                fixture_root=fixture_root,
                build_root=root / f"c-build-{optimization[1:].lower()}",
                repository_root=ROOT,
                requested_toolchain=requested_toolchain,
                strict_flags=(*C11_STRICT_FLAGS, optimization),
            )
            validate_report(report, required_coverage=required_coverage)
        available_families = {
            toolchain.family
            for toolchain in resolve_toolchains(
                requested_toolchain, repository_root=ROOT
            )
        }
        if "clang" in available_families:
            sanitized_projects = tuple(
                replace(
                    project,
                    link_arguments=("-fsanitize=address,undefined",),
                )
                for project in projects
            )
            report = run_c_fixture_corpus(
                suite="constructor-managed-record-argument-sanitized",
                projects=sanitized_projects,
                fixture_root=fixture_root,
                build_root=root / "c-build-sanitized",
                repository_root=ROOT,
                requested_toolchain="clang",
                strict_flags=(*C11_STRICT_FLAGS, *SANITIZER_FLAGS),
            )
            validate_report(report, required_coverage=required_coverage)


def check_owned_fallible_only(*, requested_toolchain: str) -> None:
    """Run the retained parent and fallible inline-child slice by itself."""

    with tempfile.TemporaryDirectory(
        prefix="hxc-owned-fallible-focused-"
    ) as temporary:
        root = Path(temporary)
        fixture_root = root / "fixture"
        projects = render_parameter_projects(
            fixture_root,
            fixture=OWNED_FALLIBLE,
            slug="owned-fallible",
            coverage=OWNED_FALLIBLE_NATIVE_COVERAGE,
            validate_project=validate_owned_fallible_project,
        )
        ordered_projects = tuple(
            sorted(projects, key=lambda project: project.identifier.encode("utf-8"))
        )
        required_coverage = OWNED_FALLIBLE_NATIVE_COVERAGE | {"strict-c11"}
        for optimization in ("-O0", "-O2"):
            report = run_c_fixture_corpus(
                suite=f"constructor-owned-fallible-{optimization[1:].lower()}",
                projects=ordered_projects,
                fixture_root=fixture_root,
                build_root=root / f"c-build-{optimization[1:].lower()}",
                repository_root=ROOT,
                requested_toolchain=requested_toolchain,
                strict_flags=(*C11_STRICT_FLAGS, optimization),
            )
            validate_report(report, required_coverage=required_coverage)
        available_families = {
            toolchain.family
            for toolchain in resolve_toolchains(
                requested_toolchain, repository_root=ROOT
            )
        }
        if "clang" in available_families:
            sanitized_projects = tuple(
                replace(
                    project,
                    link_arguments=("-fsanitize=address,undefined",),
                )
                for project in ordered_projects
            )
            report = run_c_fixture_corpus(
                suite="constructor-owned-fallible-sanitized",
                projects=sanitized_projects,
                fixture_root=fixture_root,
                build_root=root / "c-build-sanitized",
                repository_root=ROOT,
                requested_toolchain="clang",
                strict_flags=(*C11_STRICT_FLAGS, *SANITIZER_FLAGS),
            )
            validate_report(report, required_coverage=required_coverage)


def check_retained_interface_only(*, requested_toolchain: str) -> None:
    """Run the retained-interface forwarding contract at its faithful layer."""

    eval_result = run_bounded_process(
        [
            development_tool("haxe"),
            "-cp",
            str(RETAINED_INTERFACE_PARAMETER),
            "-main",
            "Main",
            "--interp",
        ],
        cwd=ROOT,
        env=haxe_environment(),
        check=False,
        capture_output=True,
        text=True,
        timeout=30,
    )
    if eval_result.returncode != 0 or eval_result.stdout or eval_result.stderr:
        raise ConstructorLoweringFailure(
            "retained-interface Eval oracle failed\n"
            f"stdout:\n{eval_result.stdout}\nstderr:\n{eval_result.stderr}"
        )
    with tempfile.TemporaryDirectory(
        prefix="hxc-retained-interface-focused-"
    ) as temporary:
        root = Path(temporary)
        fixture_root = root / "fixture"
        projects = render_parameter_projects(
            fixture_root,
            fixture=RETAINED_INTERFACE_PARAMETER,
            slug="retained-interface-parameter",
            coverage=RETAINED_INTERFACE_NATIVE_COVERAGE,
            validate_project=validate_retained_interface_project,
            validate_inspection=validate_retained_interface_report,
        )
        projects += render_parameter_projects(
            fixture_root,
            fixture=UNCONSTRUCTED_INTERFACE_FIELD,
            slug="unconstructed-interface-field",
            coverage=UNCONSTRUCTED_INTERFACE_NATIVE_COVERAGE,
            validate_project=validate_unconstructed_interface_project,
        )
        ordered_projects = tuple(
            sorted(projects, key=lambda project: project.identifier.encode("utf-8"))
        )
        required_coverage = (
            RETAINED_INTERFACE_NATIVE_COVERAGE
            | UNCONSTRUCTED_INTERFACE_NATIVE_COVERAGE
            | {"strict-c11"}
        )
        for optimization in ("-O0", "-O2"):
            report = run_c_fixture_corpus(
                suite=f"constructor-retained-interface-{optimization[1:].lower()}",
                projects=ordered_projects,
                fixture_root=fixture_root,
                build_root=root / f"c-build-{optimization[1:].lower()}",
                repository_root=ROOT,
                requested_toolchain=requested_toolchain,
                strict_flags=(*C11_STRICT_FLAGS, optimization),
            )
            validate_report(report, required_coverage=required_coverage)
        available_families = {
            toolchain.family
            for toolchain in resolve_toolchains(
                requested_toolchain, repository_root=ROOT
            )
        }
        if "clang" in available_families:
            sanitized_projects = tuple(
                replace(project, link_arguments=("-fsanitize=address,undefined",))
                for project in ordered_projects
            )
            report = run_c_fixture_corpus(
                suite="constructor-retained-interface-sanitized",
                projects=sanitized_projects,
                fixture_root=fixture_root,
                build_root=root / "c-build-sanitized",
                repository_root=ROOT,
                requested_toolchain="clang",
                strict_flags=(*C11_STRICT_FLAGS, *SANITIZER_FLAGS),
            )
            validate_report(report, required_coverage=required_coverage)
        check_cpp_consumers(
            root / "cpp-build",
            requested_toolchain=requested_toolchain,
            consumers=(
                (
                    "unconstructed-interface",
                    (
                        fixture_root / "unconstructed-interface-field-split/include",
                        fixture_root / "unconstructed-interface-field-split/runtime/include",
                    ),
                    NATIVE / "unconstructed_interface_header_cpp.cpp",
                ),
            ),
        )


def check_minimal_example() -> None:
    with tempfile.TemporaryDirectory(prefix="hxc-constructor-minimal-") as temporary:
        output = Path(temporary) / "generated"
        result = custom_target(MINIMAL, output)
        if result.returncode != 0 or result.stdout or result.stderr:
            raise ConstructorLoweringFailure(
                "minimal constructor example did not compile cleanly\n"
                f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
            )
        source = (output / "src/program.c").read_text(encoding="utf-8")
        plan = json.loads((output / "hxc.runtime-plan.json").read_text(encoding="utf-8"))
        if (
            "constructor_Item" not in source
            or " = { 0 };" not in source
            or "bounded-stack-construction" not in plan.get("directDecisions", [])
            or plan.get("features") != []
        ):
            raise ConstructorLoweringFailure("minimal constructor example lost direct runtime-free lowering")


def check_final_primitive_only(*, requested_toolchain: str) -> None:
    """Run the immutable scalar-field contract without unrelated constructors."""

    oracle = run_bounded_process(
        [
            development_tool("haxe"),
            "-cp",
            str(FINAL_PRIMITIVE_FIELDS),
            "-main",
            "Main",
            "--interp",
        ],
        cwd=ROOT,
        env=haxe_environment(),
        check=False,
        capture_output=True,
        text=True,
        timeout=30,
    )
    if oracle.returncode != 0 or oracle.stdout or oracle.stderr:
        raise ConstructorLoweringFailure(
            "pinned Haxe final-primitive constructor oracle failed\n"
            f"stdout:\n{oracle.stdout}\nstderr:\n{oracle.stderr}"
        )

    with tempfile.TemporaryDirectory(
        prefix="hxc-final-primitive-constructor-"
    ) as temporary:
        root = Path(temporary)
        normal = root / "normal"
        reversed_output = root / "reversed"
        reports: list[tuple[str, dict[str, object]]] = []
        for label, output, reverse_input in (
            ("final-primitive constructor", normal, False),
            ("reversed final-primitive constructor", reversed_output, True),
        ):
            result = custom_target(
                FINAL_PRIMITIVE_FIELDS,
                output,
                reverse=reverse_input,
                report=True,
                layout="split",
                runtime_diagnostics="off",
            )
            reports.append(emitted_constructor_report(result, label))
        if (
            reports[0][0] != reports[1][0]
            or generated_tree(normal) != generated_tree(reversed_output)
        ):
            raise ConstructorLoweringFailure(
                "final-primitive constructor output changed with typed-module order"
            )

        report = reports[0][1]
        hxcir = required_text(report.get("hxcir"), "final-primitive HxcIR")
        section = function_section(hxcir, "constructor.PrimitiveReceipt")
        ordered(
            section,
            (
                'store place=field(dereference("parameter.self"),"byteLength")',
                'store place=field(dereference("parameter.self"),"ready")',
                'store place=field(dereference("parameter.self"),"scale")',
            ),
            "final-primitive constructor",
        )
        # A final Null<enum> field from an optional argument is one by-value store.
        ordered(
            function_section(hxcir, "constructor.ShotCheckpoint"),
            (
                'store place=field(dereference("parameter.self"),"index")',
                'store place=field(dereference("parameter.self"),"shot")',
            ),
            "final nullable-enum constructor",
        )
        sources = "\n".join(
            path.read_text(encoding="utf-8")
            for path in sorted((normal / "src").rglob("*.c"))
        )
        headers = "\n".join(
            path.read_text(encoding="utf-8")
            for path in sorted((normal / "include").rglob("*.h"))
        )
        plan = json.loads((normal / "hxc.runtime-plan.json").read_text(encoding="utf-8"))
        for spelling in (
            "int32_t hxc_l_byteLength;",
            "bool hxc_l_ready;",
            "double hxc_l_scale;",
            "(*hxc_l_self).hxc_byteLength = hxc_l_byteLength;",
            "(*hxc_l_self).hxc_ready = hxc_l_ready;",
            "(*hxc_l_self).hxc_scale = hxc_l_scale;",
        ):
            if spelling not in sources + headers:
                raise ConstructorLoweringFailure(
                    f"final-primitive constructor omitted structural C {spelling!r}"
                )
        if (
            plan.get("features") != []
            or "bounded-stack-construction" not in plan.get("directDecisions", [])
        ):
            raise ConstructorLoweringFailure(
                "final-primitive constructor lost its runtime-free stack plan"
            )
        for forbidden in ("hxrt", "malloc(", "calloc(", "realloc(", "goto "):
            if forbidden in (sources + headers).lower():
                raise ConstructorLoweringFailure(
                    f"final-primitive constructor emitted forbidden shape {forbidden!r}"
                )

        project = CFixtureProject(
            "constructor-final-primitive",
            tuple(
                path.relative_to(root).as_posix()
                for path in sorted(normal.rglob("*.c"))
            ),
            tuple(
                path.relative_to(root).as_posix()
                for path in sorted((normal / "include").rglob("*.h"))
            ),
            tuple(
                path.relative_to(root).as_posix()
                for path in (
                    normal / "include",
                    normal / "runtime" / "include",
                )
                if path.is_dir()
            ),
            "",
            tuple(sorted((*FINAL_PRIMITIVE_NATIVE_COVERAGE, "strict-c11"))),
        )
        required_coverage = FINAL_PRIMITIVE_NATIVE_COVERAGE | {"strict-c11"}
        for optimization in ("-O0", "-O2"):
            native_report = run_c_fixture_corpus(
                suite=f"constructor-final-primitive-{optimization[1:].lower()}",
                projects=(project,),
                fixture_root=root,
                build_root=root / f"c-build-{optimization[1:].lower()}",
                repository_root=ROOT,
                requested_toolchain=requested_toolchain,
                strict_flags=(*C11_STRICT_FLAGS, optimization),
            )
            validate_report(native_report, required_coverage=required_coverage)
        available_families = {
            toolchain.family
            for toolchain in resolve_toolchains(
                requested_toolchain, repository_root=ROOT
            )
        }
        if "clang" in available_families:
            sanitized = replace(
                project,
                link_arguments=("-fsanitize=address,undefined",),
            )
            native_report = run_c_fixture_corpus(
                suite="constructor-final-primitive-sanitized",
                projects=(sanitized,),
                fixture_root=root,
                build_root=root / "c-build-sanitized",
                repository_root=ROOT,
                requested_toolchain="clang",
                strict_flags=(*C11_STRICT_FLAGS, *SANITIZER_FLAGS),
            )
            validate_report(native_report, required_coverage=required_coverage)


def check_negative_cases() -> None:
    with tempfile.TemporaryDirectory(prefix="hxc-constructor-negative-") as temporary:
        root = Path(temporary)
        for directory, detail in NEGATIVE_CASES.items():
            output = root / directory
            result = custom_target(FIXTURES / directory, output)
            combined = result.stdout + result.stderr
            if (
                result.returncode == 0
                or "HXC1001" not in combined
                or detail not in combined
                or generated_files(output)
            ):
                raise ConstructorLoweringFailure(
                    f"{directory} did not fail closed with exact HXC1001 and no output\n"
                    f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
                )
        cycle = custom_target(FIXTURES / "cycle", root / "cycle-repeat")
        if "reachable function and constructor graph discovery" not in cycle.stderr:
            raise ConstructorLoweringFailure("constructor-cycle diagnostic lost graph context")


def snapshot_report() -> dict[str, object]:
    return {
        "schemaVersion": 1,
        "profile": "portable",
        "constructors": json.loads(
            (EXPECTED / "constructors.json").read_text(encoding="utf-8")
        ),
        "hxcir": (EXPECTED / "constructors.hxcir").read_text(encoding="utf-8"),
        "header": (EXPECTED / "program.h").read_text(encoding="utf-8"),
        "source": (EXPECTED / "program.c").read_text(encoding="utf-8"),
        "symbols": json.loads((EXPECTED / "symbols.json").read_text(encoding="utf-8")),
    }


def parse_args(arguments: Iterable[str]) -> argparse.Namespace:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--toolchain", choices=("auto", "gcc", "clang"), default="auto")
    parser.add_argument("--native-only", action="store_true")
    parser.add_argument("--direct-receiver-only", action="store_true")
    parser.add_argument("--direct-argument-only", action="store_true")
    parser.add_argument("--parameter-alias-only", action="store_true")
    parser.add_argument("--managed-record-argument-only", action="store_true")
    parser.add_argument("--managed-enum-argument-only", action="store_true")
    parser.add_argument("--nullable-recursive-factory-only", action="store_true")
    parser.add_argument("--retained-interface-only", action="store_true")
    parser.add_argument("--owned-fallible-only", action="store_true")
    parser.add_argument("--factory-return-only", action="store_true")
    parser.add_argument("--early-exit-only", action="store_true")
    parser.add_argument("--path-scoped-only", action="store_true")
    parser.add_argument("--local-reassignment-only", action="store_true")
    parser.add_argument("--final-primitive-only", action="store_true")
    parser.add_argument("--negative-only", action="store_true")
    return parser.parse_args(list(arguments))


def main(arguments: Iterable[str] = ()) -> int:
    args = parse_args(arguments)
    if not args.native_only and shutil.which(development_tool("haxe")) is None:
        print("constructor-lowering: ERROR: pinned Haxe executable is unavailable", file=sys.stderr)
        return 1
    try:
        if args.native_only:
            report = snapshot_report()
            check_native(
                report,
                requested_toolchain=args.toolchain,
                render_parameter_fixtures=False,
            )
            print("constructor-lowering: OK: required constructor native matrix passed")
            return 0
        if args.direct_receiver_only:
            check_direct_receiver_only(requested_toolchain=args.toolchain)
            print(
                "constructor-lowering: OK: direct fresh receiver Eval/C11/C++17/"
                "sanitizer/determinism matrix passed"
            )
            return 0
        if args.direct_argument_only:
            check_direct_argument_only(requested_toolchain=args.toolchain)
            print(
                "constructor-lowering: OK: direct fresh call argument Eval/C11/"
                "sanitizer/layout/server/determinism matrix passed"
            )
            return 0
        if args.parameter_alias_only:
            check_parameter_alias_only(requested_toolchain=args.toolchain)
            print(
                "constructor-lowering: OK: immutable local parameter aliases kept "
                "call-bounded borrowing, strict C11 O0/O2 and sanitizer execution, "
                "null fail-stop, determinism, and exact replaced/captured rejections"
            )
            return 0
        if args.managed_record_argument_only:
            check_managed_record_argument_only(requested_toolchain=args.toolchain)
            print(
                "constructor-lowering: OK: fresh managed-record constructor "
                "arguments preserved caller/callee ownership, failure cleanup, "
                "strict C11, sanitizers, and deterministic typed-module order"
            )
            return 0
        if args.managed_enum_argument_only:
            check_managed_enum_argument_only(requested_toolchain=args.toolchain)
            print(
                "constructor-lowering: OK: fresh managed-enum constructor "
                "arguments preserved caller/callee ownership, strict C11/C++17, "
                "sanitizers, layouts, server reuse, and determinism"
            )
            return 0
        if args.nullable_recursive_factory_only:
            check_nullable_recursive_factory_only(
                requested_toolchain=args.toolchain
            )
            print(
                "constructor-lowering: OK: nullable recursive class results "
                "preserved independent call/local roots, strict C11/C++17, "
                "sanitizers, layouts, server reuse, and determinism"
            )
            return 0
        if args.retained_interface_only:
            check_retained_interface_only(requested_toolchain=args.toolchain)
            print(
                "constructor-lowering: OK: retained-interface static forwarding "
                "preserved Eval/HxcIR/C ownership, native execution, sanitizers, "
                "layouts, server reuse, and determinism"
            )
            return 0
        if args.owned_fallible_only:
            check_owned_fallible_only(requested_toolchain=args.toolchain)
            print(
                "constructor-lowering: OK: fallible inline child and retained "
                "collector parent layout/determinism/native/sanitizer matrix passed"
            )
            return 0
        if args.factory_return_only:
            check_factory_return_only(requested_toolchain=args.toolchain)
            print(
                "constructor-lowering: OK: validated factory Eval/C11/C++17/"
                "sanitizer/determinism/managed-lifetime matrix passed"
            )
            return 0
        if args.early_exit_only:
            check_early_exit_only(requested_toolchain=args.toolchain)
            print(
                "constructor-lowering: OK: root guard Eval/C11/sanitizer/"
                "determinism matrix passed"
            )
            return 0
        if args.path_scoped_only:
            check_path_scoped_only(requested_toolchain=args.toolchain)
            print(
                "constructor-lowering: OK: path-scoped statement branches "
                "preserved Eval/HxcIR/reverse-cleanup/failure/determinism/"
                "C11/C++17/sanitizer behavior and rejected escaping shapes"
            )
            return 0
        if args.local_reassignment_only:
            check_local_reassignment_only(requested_toolchain=args.toolchain)
            print(
                "constructor-lowering: OK: mutable direct-class locals preserved "
                "Eval order, in-place loop storage, managed cleanup, failure cleanup, "
                "determinism, strict C11, and sanitizer behavior"
            )
            return 0
        if args.final_primitive_only:
            check_final_primitive_only(requested_toolchain=args.toolchain)
            print(
                "constructor-lowering: OK: final primitive fields preserved "
                "immutable constructor-only initialization under Eval, strict "
                "C11, sanitizers, and deterministic typed-module order"
            )
            return 0
        if args.negative_only:
            check_negative_cases()
            print(
                "constructor-lowering: OK: unsupported constructor ownership, "
                "escape, cycle, native-layout, and generic cases failed closed"
            )
            return 0

        first_payload, first = render("first constructor render")
        second_payload, second = render("second constructor render")
        reverse_payload, reverse = render("reverse-input constructor render", reverse=True)
        _, metal = render("metal constructor render", profile="metal")
        _, runtime_none = render("runtime-none constructor render", runtime="none")
        if first_payload != second_payload or first != second:
            raise ConstructorLoweringFailure("two constructor renders differed")
        if first_payload != reverse_payload or first != reverse:
            raise ConstructorLoweringFailure("constructor output changed with typed-module order")
        validate(first)
        validate(metal, profile="metal")
        validate(runtime_none)
        if normalized_profile(first) != normalized_profile(metal):
            raise ConstructorLoweringFailure("portable and metal constructor output diverged")
        for key in ("constructors", "hxcir", "header", "source", "symbols"):
            if first.get(key) != runtime_none.get(key):
                raise ConstructorLoweringFailure(
                    f"runtime-none changed constructor compiler artifact {key}"
                )
        check_snapshots(first)
        check_eval_oracle()
        check_early_exit_only(requested_toolchain=args.toolchain)
        check_path_scoped_only(
            requested_toolchain=args.toolchain,
            include_negatives=False,
        )
        check_local_reassignment_only(requested_toolchain=args.toolchain)
        check_minimal_example()
        check_native(first, requested_toolchain=args.toolchain)
        check_negative_cases()
    except (
        ConstructorLoweringFailure,
        CFixtureFailure,
        OSError,
        UnicodeError,
        json.JSONDecodeError,
        subprocess.TimeoutExpired,
    ) as error:
        print(f"constructor-lowering: ERROR: {error}", file=sys.stderr)
        return 1
    print(
        "constructor-lowering: OK: pinned super/field/body order, default storage, "
        "status cleanup, direct caller-owned class and closed-record parameters, "
        "fresh managed-record arguments across constructor spellings, "
        "fresh managed-enum arguments into collector-managed classes, "
        "nullable recursive class results with independent collector roots, "
        "call-bounded and collector-retained interface parameters and dispatch, "
        "borrowed and field-retained Array parameters, "
        "nominal literal-backed String parameters and final fields, "
        "fieldless enum parameters and final fields, "
        "unmanaged payload-enum parameters and final fields, "
        "fresh automatic method receivers with nested managed arguments, "
        "owned result transfer and throwing-constructor cleanup, "
        "trivial elision, runtime-free strict C11/C++17 consumers, determinism, "
        "and fail-closed borrow/escape/cycle/native-layout/generic/instance-family "
        "edges passed"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
