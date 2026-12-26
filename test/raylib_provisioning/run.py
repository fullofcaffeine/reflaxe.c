#!/usr/bin/env python3
"""Validate locked raylib provisioning and generated-Haxe consumption."""

from __future__ import annotations

import argparse
import json
import os
import re
import subprocess
import sys
import tempfile
import unittest
import wave
from dataclasses import dataclass
from pathlib import Path
from typing import Iterable, Mapping, Sequence


ROOT = Path(__file__).resolve().parents[2]
SUITE = ROOT / "test/raylib_provisioning"
FIXTURE = SUITE / "fixtures/smoke"
SEMANTIC_FIXTURE = SUITE / "fixtures/semantic"
SUPPORT_INCLUDE = SUITE / "support/include"
ABI_PROBE = SUITE / "native/core_abi_probe.c"
CPP_CONSUMER = SUITE / "native/core_consumer.cpp"
RLGL_ABI_PROBE = SUITE / "native/rlgl_abi_probe.c"
AUDIO_ABI_PROBE = SUITE / "native/audio_abi_probe.c"
AUDIO_FIXTURE = SUITE / "fixtures/audio"
AUDIO_ADAPTER_FIXTURE = SUITE / "fixtures/audio_adapter"
AUDIO_CALL_OBSERVER = SUITE / "native/audio_call_observer.c"
MEMORY_CLOCK_PROBE = SUITE / "native/memory_clock_probe.c"
EXPECTED = SUITE / "expected"
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))
from scripts.test.bounded_process import run as run_bounded_process  # noqa: E402


from scripts.raylib.provision import (  # noqa: E402
    CommandResult,
    ProvisionFailure,
    SourceBuild,
    assert_report_redacted,
    build_source,
    canonical_json,
    compiler_identity,
    host_platform_key,
    link_facts,
    load_lock,
    normalize_text,
    path_replacements,
    run_command,
    sha256_file,
    write_report,
)
from scripts.raylib.core_binding import (  # noqa: E402
    BindingFailure as CoreBindingFailure,
    clang_identity as core_clang_identity,
    extract_declarations as extract_core_declarations,
    header_path as core_header_path,
    load_lock as load_core_lock,
    load_selection as load_core_selection,
    verification_projection as core_verification_projection,
    parse_clang_ast as parse_core_clang_ast,
)
from scripts.raylib.audio_binding import (  # noqa: E402
    extract_lock as extract_audio_lock,
    load_lock as load_audio_lock,
)
from scripts.raylib.rlgl_binding import (  # noqa: E402
    extract_lock as extract_rlgl_lock,
    load_lock as load_rlgl_lock,
    verification_projection as rlgl_verification_projection,
)


STRICT_C_FLAGS = (
    "-Wall",
    "-Wextra",
    "-Werror",
    "-pedantic",
    "-Wshadow",
    "-Wconversion",
    "-Wsign-conversion",
    "-Wstrict-prototypes",
    "-Wmissing-prototypes",
    "-Wundef",
    "-Wformat=2",
    "-Wimplicit-fallthrough",
    "-Wcast-align",
    "-Wcast-qual",
)
STRICT_CLANG_CL_FLAGS = (
    "/W4",
    "/WX",
    "/clang:-pedantic",
    "/clang:-Wshadow",
    "/clang:-Wconversion",
    "/clang:-Wsign-conversion",
    "/clang:-Wstrict-prototypes",
    "/clang:-Wmissing-prototypes",
    "/clang:-Wundef",
    "/clang:-Wformat=2",
    "/clang:-Wimplicit-fallthrough",
    "/clang:-Wcast-align",
    "/clang:-Wcast-qual",
)
STRICT_CPP_FLAGS = (
    "-Wall",
    "-Wextra",
    "-Werror",
    "-Wpedantic",
    "-Wshadow",
    "-Wconversion",
    "-Wsign-conversion",
    "-Wundef",
    "-Wformat=2",
    # raylib.h checks __STDC_VERSION__ in C++ mode. Keep that upstream
    # diagnostic visible without letting it hide consumer-owned warnings.
    "-Wno-error=undef",
)
STRICT_CLANG_CL_CPP_FLAGS = (
    "/W4",
    "/WX",
    "/clang:-pedantic",
    "/clang:-Wshadow",
    "/clang:-Wconversion",
    "/clang:-Wsign-conversion",
    "/clang:-Wundef",
    "/clang:-Wformat=2",
    "/clang:-Wno-error=undef",
)
CLANG_CL_RUNTIME_FLAG = "/MD"
EXPECTED_HEADLESS_STDOUT = "INFO: RLSW: Software renderer initialized successfully\n"
EXPECTED_ABI_STDOUT = "raylib-core-abi: OK\n"
EXPECTED_RLGL_ABI_STDOUT = "raylib-rlgl-abi: OK\n"
EXPECTED_AUDIO_ABI_STDOUT = "raylib-audio-abi: OK\n"
# The generated audio program must report these facts, in this order.
EXPECTED_AUDIO_LINES = (
    "audio: missing file rejected",
    "audio: loaded and quiet",
    "audio: playing",
    "audio: closed",
)
# Caxecraft's adapter must give this report. Only two files have the right form;
# the observer turns the first of them into an invalid sound that owns a buffer.
EXPECTED_ADAPTER_LINES = (
    "call: open device",
    "adapter: open",
    "adapter: refused missing",
    "adapter: refused slow-rate",
    "adapter: refused empty",
    "call: load assets/sounds/refused.wav",
    "call: unload buffer",
    "adapter: refused refused",
    "call: load assets/sounds/good.wav",
    "call: sound volume 0.80",
    "adapter: loaded good",
    "call: master volume 0.50",
    "call: play",
    "call: unload buffer",
    "call: close device",
)
OBSERVED_AUDIO_CALLS = (
    "InitAudioDevice", "CloseAudioDevice", "SetMasterVolume", "LoadSound",
    "UnloadSound", "PlaySound", "SetSoundVolume",
)
# These flags compile Raylib's own audio code with only miniaudio's null device.
# That device runs the real mixer thread and discards every sample, so a test can
# execute the complete audio path and no speaker makes a sound.
SILENT_AUDIO_FLAGS = (
    "-std=gnu99",
    "-O1",
    "-DEXTERNAL_CONFIG_FLAGS",
    "-DSUPPORT_MODULE_RAUDIO=1",
    "-DSUPPORT_FILEFORMAT_WAV=1",
    "-DSUPPORT_TRACELOG=1",
    "-DMA_ENABLE_ONLY_SPECIFIC_BACKENDS",
    "-DMA_ENABLE_NULL",
)
EXPECTED_MEMORY_CLOCK_STDOUT = (
    EXPECTED_HEADLESS_STDOUT + "raylib-memory-clock: OK\n"
)
VARIANTS = (
    ("linux-memory", "linux", "memory-software", False),
    ("linux-desktop", "linux", "desktop", False),
    ("macos-desktop", "macos", "desktop", False),
    ("windows-desktop", "windows", "desktop", False),
    ("system-desktop", "linux", "desktop", True),
)


class RaylibTestFailure(RuntimeError):
    pass


@dataclass(frozen=True)
class RenderedProject:
    artifacts: dict[str, bytes]
    manifest: dict[str, object]
    runtime_plan: dict[str, object]


def development_tool(name: str) -> str:
    local_name = f"{name}.cmd" if os.name == "nt" else name
    local = ROOT / "node_modules/.bin" / local_name
    return str(local) if local.is_file() else name


def haxe_environment() -> dict[str, str]:
    environment = os.environ.copy()
    environment["HAXE_NO_SERVER"] = "1"
    environment["LC_ALL"] = "C"
    return environment


def haxe_defines(platform_name: str, configuration: str, system: bool) -> list[str]:
    if platform_name not in ("linux", "macos", "windows"):
        raise RaylibTestFailure(f"unknown fixture platform: {platform_name}")
    if configuration not in ("memory-software", "desktop"):
        raise RaylibTestFailure(f"unknown fixture configuration: {configuration}")
    definitions = [f"raylib_platform_{platform_name}"]
    definitions.append(
        "raylib_configuration_desktop"
        if configuration == "desktop"
        else "raylib_configuration_memory"
    )
    if system:
        definitions.append("raylib_system_pkg_config")
    return definitions


def haxe_command(
    output: Path,
    *,
    platform_name: str,
    configuration: str,
    system: bool,
    fixture: Path = FIXTURE,
) -> list[str]:
    command = [
        development_tool("haxe"),
        "--cwd",
        str(fixture),
        "build.hxml",
        "-D",
        "hxc_runtime_diagnostics=off",
    ]
    for definition in haxe_defines(platform_name, configuration, system):
        command.extend(["-D", definition])
    command.extend(["-D", "hxc_project_layout=unity", "--custom-target", f"c={output}"])
    return command


def compile_fixture(
    output: Path,
    *,
    platform_name: str,
    configuration: str,
    system: bool = False,
    fixture: Path = FIXTURE,
) -> subprocess.CompletedProcess[str]:
    return run_bounded_process(
        haxe_command(
            output,
            platform_name=platform_name,
            configuration=configuration,
            system=system,
            fixture=fixture,
        ),
        cwd=ROOT,
        env=haxe_environment(),
        check=False,
        capture_output=True,
        text=True,
        timeout=90,
    )


def require_success(result: subprocess.CompletedProcess[str], label: str) -> None:
    if result.returncode != 0:
        raise RaylibTestFailure(
            f"{label} failed with exit {result.returncode}\nstdout:\n{result.stdout}\nstderr:\n{result.stderr}"
        )


def read_json(path: Path, label: str) -> dict[str, object]:
    try:
        value = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, UnicodeError, json.JSONDecodeError) as error:
        raise RaylibTestFailure(f"cannot read {label}: {error}") from error
    if not isinstance(value, dict):
        raise RaylibTestFailure(f"{label} must contain a JSON object")
    return value


def normal_artifacts(root: Path) -> dict[str, bytes]:
    return {
        path.relative_to(root).as_posix(): path.read_bytes()
        for path in sorted(root.rglob("*"), key=lambda item: item.as_posix().encode("utf-8"))
        if path.is_file() and path.name != "_GeneratedFiles.json"
    }


def rendered_project(root: Path) -> RenderedProject:
    manifest = read_json(root / "hxc.manifest.json", "generated raylib manifest")
    runtime_plan = read_json(root / "hxc.runtime-plan.json", "generated raylib runtime plan")
    return RenderedProject(normal_artifacts(root), manifest, runtime_plan)


def fact_names(value: object, label: str, owner_module: str) -> list[str]:
    if not isinstance(value, list):
        raise RaylibTestFailure(f"{label} must be an array")
    result: list[str] = []
    for entry in value:
        if not isinstance(entry, dict) or not isinstance(entry.get("name"), str):
            raise RaylibTestFailure(f"{label} contains an invalid fact: {entry!r}")
        owners = entry.get("ownerModulePaths")
        if owners != [owner_module]:
            raise RaylibTestFailure(
                f"{label} lost {owner_module} provenance: {entry!r}"
            )
        result.append(entry["name"])
    return result


def validate_build_plan(
    plan: object,
    lock: Mapping[str, object],
    *,
    platform_name: str,
    configuration: str,
    system: bool,
) -> None:
    if not isinstance(plan, dict):
        raise RaylibTestFailure("generated manifest omitted the neutral build plan")
    expected_common = {
        "schemaVersion": 1,
        "sources": ["src/program.c"],
        "publicHeaders": [],
        "privateHeaders": ["include/hxc/program.h"],
        "runtimeHeaders": [],
        "includeDirectories": ["include"],
        "cStandard": "c11",
        "extensions": False,
        "warningPolicy": "strict",
        "definitions": [],
        "artifact": {"kind": "executable", "targetName": "hxc_program"},
    }
    for key, expected in expected_common.items():
        if plan.get(key) != expected:
            raise RaylibTestFailure(f"neutral build plan {key} drifted: {plan.get(key)!r}")
    expected_headers = [
        {
            "path": "hxc_raylib_smoke_constants.h",
            "kind": "local",
            "ownerModulePaths": ["SmokeConstants", "SmokeValues"],
        },
        {
            "path": "raylib.h",
            "kind": "system",
            "ownerModulePaths": [
                "raylib.raw.Camera",
                "raylib.raw.Camera3D",
                "raylib.raw.Color",
                "raylib.raw.Ray",
                "raylib.raw.Raylib",
                "raylib.raw.Vector2",
                "raylib.raw.Vector3",
            ],
        },
    ]
    if plan.get("requiredHeaders") != expected_headers:
        raise RaylibTestFailure("neutral build plan lost exact raylib header facts")
    if system:
        if fact_names(
            plan.get("pkgConfigPackages"),
            "pkgConfigPackages",
            "raylib.raw.Raylib",
        ) != ["raylib"]:
            raise RaylibTestFailure("system neutral plan must select exactly pkg-config raylib")
        if plan.get("libraries") != [] or plan.get("frameworks") != []:
            raise RaylibTestFailure("system neutral plan silently mixed pkg-config with source facts")
    else:
        expected_libraries, expected_frameworks = link_facts(lock, platform_name, configuration)
        actual_libraries = fact_names(
            plan.get("libraries"), "libraries", "raylib.raw.Raylib"
        )
        actual_frameworks = fact_names(
            plan.get("frameworks"), "frameworks", "raylib.raw.Raylib"
        )
        if len(actual_libraries) != len(expected_libraries) or set(actual_libraries) != set(expected_libraries):
            raise RaylibTestFailure(
                f"neutral libraries differ for {platform_name}/{configuration}: {actual_libraries!r}"
            )
        if len(actual_frameworks) != len(expected_frameworks) or set(actual_frameworks) != set(expected_frameworks):
            raise RaylibTestFailure(
                f"neutral frameworks differ for {platform_name}/{configuration}: {actual_frameworks!r}"
            )
        if plan.get("pkgConfigPackages") != []:
            raise RaylibTestFailure("source neutral plan silently selected pkg-config")
    rendered = canonical_json(plan)
    for unsafe in ("&&", ";", "`", "$(`", "\n-D", "\n-l"):
        if unsafe in rendered:
            raise RaylibTestFailure(f"neutral build plan contains shell/build syntax: {unsafe!r}")


def validate_runtime_free(project: RenderedProject) -> None:
    plan = project.runtime_plan
    if plan.get("schemaVersion") != 3:
        raise RaylibTestFailure("raylib smoke runtime plan must use schemaVersion 2")
    if plan.get("selectedFeatures") != [] or plan.get("artifacts") != []:
        raise RaylibTestFailure("direct raylib smoke unexpectedly selected hxrt")
    for path, content in project.artifacts.items():
        if path.endswith((".c", ".h")) and b"hxrt" in content:
            raise RaylibTestFailure(f"generated raylib artifact mentions hxrt: {path}")


def validate_semantic_facade(project: RenderedProject) -> None:
    validate_runtime_free(project)
    source = project.artifacts["src/program.c"].decode("utf-8")
    header = project.artifacts["include/hxc/program.h"].decode("utf-8")
    for spelling in (
        "InitWindow(",
        "GetScreenToWorldRay(",
        "IsKeyDown(",
        "IsMouseButtonDown(",
        "BeginDrawing(",
        "BeginMode3D(",
        "FileExists(",
        "DrawRectangle(",
        "DrawCube(",
        "DrawText(",
        "RAYWHITE",
        "DARKGRAY",
        "(struct Vector3){ .x =",
        "(struct Camera3D){ .position =",
        "(struct Color){ .r = 245, .g = 166, .b = 35, .a = 255 }",
    ):
        if spelling not in source:
            raise RaylibTestFailure(f"semantic facade omitted direct C evidence {spelling!r}")
    for forbidden in (
        "StructInit",
        "raylib.raw",
        "malloc(",
        "calloc(",
        "realloc(",
        "free(",
        "Reflect",
        "__c__",
    ):
        if forbidden.lower() in (header + source).lower():
            raise RaylibTestFailure(f"semantic facade leaked non-zero-cost spelling {forbidden!r}")
    build = project.manifest.get("build")
    if not isinstance(build, dict) or build.get("requiredHeaders") != [
        {
            "path": "raylib.h",
            "ownerModulePaths": [
                "raylib.Colors",
                "raylib.raw.Camera",
                "raylib.raw.Camera3D",
                "raylib.raw.Color",
                "raylib.raw.Ray",
                "raylib.raw.Raylib",
                "raylib.raw.Vector2",
                "raylib.raw.Vector3",
            ],
            "kind": "system",
        }
    ]:
        raise RaylibTestFailure("semantic facade lost precise header provenance")


def snapshot_values() -> dict[str, object]:
    lock = load_lock()
    with tempfile.TemporaryDirectory(prefix="hxc-raylib-snapshot-a-") as first_raw, tempfile.TemporaryDirectory(
        prefix="hxc-raylib-snapshot-b-"
    ) as second_raw:
        first_root = Path(first_raw) / "generated"
        second_root = Path(second_raw) / "generated"
        first_result = compile_fixture(
            first_root,
            platform_name="linux",
            configuration="memory-software",
        )
        second_result = compile_fixture(
            second_root,
            platform_name="linux",
            configuration="memory-software",
        )
        require_success(first_result, "first generated raylib smoke")
        require_success(second_result, "second generated raylib smoke")
        first = rendered_project(first_root)
        second = rendered_project(second_root)
        if first.artifacts != second.artifacts:
            raise RaylibTestFailure("generated raylib artifacts changed across unrelated output roots")
        validate_build_plan(
            first.manifest.get("build"),
            lock,
            platform_name="linux",
            configuration="memory-software",
            system=False,
        )
        validate_runtime_free(first)
        values: dict[str, object] = {
            "include/hxc/program.h": first.artifacts["include/hxc/program.h"].decode("utf-8"),
            "src/program.c": first.artifacts["src/program.c"].decode("utf-8"),
            "hxc.runtime-plan.json": first.runtime_plan,
            "build-linux-memory.json": first.manifest["build"],
        }

        semantic_first_root = Path(first_raw) / "semantic-first"
        semantic_second_root = Path(second_raw) / "semantic-second"
        for label, output in (("first", semantic_first_root), ("second", semantic_second_root)):
            result = compile_fixture(
                output,
                platform_name="linux",
                configuration="memory-software",
                fixture=SEMANTIC_FIXTURE,
            )
            require_success(result, f"{label} generated raylib semantic facade")
        semantic_first = rendered_project(semantic_first_root)
        semantic_second = rendered_project(semantic_second_root)
        if semantic_first.artifacts != semantic_second.artifacts:
            raise RaylibTestFailure("semantic facade changed across unrelated output roots")
        validate_semantic_facade(semantic_first)
        values.update(
            {
                "semantic/include/hxc/program.h": semantic_first.artifacts["include/hxc/program.h"].decode("utf-8"),
                "semantic/src/program.c": semantic_first.artifacts["src/program.c"].decode("utf-8"),
                "semantic/hxc.runtime-plan.json": semantic_first.runtime_plan,
            }
        )

        for identifier, platform_name, configuration, system in VARIANTS[1:]:
            output = Path(first_raw) / identifier
            result = compile_fixture(
                output,
                platform_name=platform_name,
                configuration=configuration,
                system=system,
            )
            require_success(result, f"generated raylib plan {identifier}")
            project = rendered_project(output)
            validate_build_plan(
                project.manifest.get("build"),
                lock,
                platform_name=platform_name,
                configuration=configuration,
                system=system,
            )
            validate_runtime_free(project)
            if project.artifacts["src/program.c"] != first.artifacts["src/program.c"]:
                raise RaylibTestFailure(f"generated C changed with provisioning facts: {identifier}")
            values[f"build-{identifier}.json"] = project.manifest["build"]
        return values


def expected_value(path: Path, format_name: str) -> object:
    if format_name == "json":
        return read_json(path, path.relative_to(ROOT).as_posix())
    return path.read_text(encoding="utf-8")


def validate_expected(values: Mapping[str, object]) -> None:
    formats = {
        "include/hxc/program.h": "text",
        "src/program.c": "text",
        "hxc.runtime-plan.json": "json",
        "build-linux-memory.json": "json",
        "build-linux-desktop.json": "json",
        "build-macos-desktop.json": "json",
        "build-windows-desktop.json": "json",
        "build-system-desktop.json": "json",
        "semantic/include/hxc/program.h": "text",
        "semantic/src/program.c": "text",
        "semantic/hxc.runtime-plan.json": "json",
    }
    actual_names = set(values)
    if actual_names != set(formats):
        raise RaylibTestFailure(f"raylib snapshot artifact set drifted: {sorted(actual_names)!r}")
    for relative, format_name in formats.items():
        path = EXPECTED / relative
        if not path.is_file():
            raise RaylibTestFailure(
                f"raylib snapshot is missing: {path.relative_to(ROOT)}; run the registered snapshot updater"
            )
        if expected_value(path, format_name) != values[relative]:
            raise RaylibTestFailure(
                f"raylib snapshot drifted: {path.relative_to(ROOT)}; use the registered snapshot updater"
            )


def run_unit_tests() -> None:
    suite = unittest.defaultTestLoader.discover(str(SUITE), pattern="test_*.py")
    result = unittest.TextTestRunner(verbosity=1).run(suite)
    if not result.wasSuccessful():
        raise RaylibTestFailure("raylib provisioning negative/unit tests failed")


def check_semantic_negative_cases() -> None:
    cases = {
        "semantic_color_range": ("HXC1001", "integer-out-of-range:256"),
        "semantic_enum_misuse": ("raylib.MouseButton should be raylib.KeyboardKey", "Main.hx:3"),
        "semantic_nul": ("HXC3000", "contains an embedded NUL byte"),
        "semantic_resource_omitted": ("Class<raylib.Raylib> has no field LoadTexture", "Main.hx:3"),
        "semantic_dimension_type": ("Float should be Int", "Main.hx:3"),
    }
    with tempfile.TemporaryDirectory(prefix="hxc-raylib-semantic-negative-") as raw:
        root = Path(raw)
        for name in sorted(cases, key=lambda value: value.encode("utf-8")):
            result = compile_fixture(
                root / name,
                platform_name="linux",
                configuration="memory-software",
                fixture=SUITE / "fixtures" / name,
            )
            output = result.stdout + result.stderr
            required = cases[name]
            if result.returncode == 0 or any(marker not in output for marker in required) or (root / name).exists():
                raise RaylibTestFailure(
                    f"{name} did not fail closed at the semantic source boundary\nstdout:\n{result.stdout}\nstderr:\n{result.stderr}"
                )


def artifact_hashes(root: Path) -> list[dict[str, object]]:
    result: list[dict[str, object]] = []
    for path in sorted(root.rglob("*"), key=lambda item: item.as_posix().encode("utf-8")):
        if path.is_file() and path.name != "_GeneratedFiles.json":
            result.append(
                {
                    "path": path.relative_to(root).as_posix(),
                    "sha256": sha256_file(path),
                    "sizeBytes": path.stat().st_size,
                }
            )
    return result


def gcc_like_compile_arguments(
    compiler: str,
    generated_root: Path,
    include_directory: Path,
    native_root: Path,
) -> tuple[list[str], Path]:
    object_file = native_root / "program.o"
    arguments = [
        compiler,
        "-std=c11",
        *STRICT_C_FLAGS,
        "-I",
        str(generated_root / "include"),
        "-I",
        str(SUPPORT_INCLUDE),
        "-I",
        str(include_directory),
        "-c",
        str(generated_root / "src/program.c"),
        "-o",
        str(object_file),
    ]
    return arguments, object_file


def clang_cl_compile_arguments(
    compiler: str,
    generated_root: Path,
    include_directory: Path,
    native_root: Path,
) -> tuple[list[str], Path]:
    object_file = native_root / "program.obj"
    arguments = [
        compiler,
        "/nologo",
        "/TC",
        "/std:c11",
        CLANG_CL_RUNTIME_FLAG,
        *STRICT_CLANG_CL_FLAGS,
        f"/I{generated_root / 'include'}",
        f"/I{SUPPORT_INCLUDE}",
        f"/I{include_directory}",
        "/c",
        str(generated_root / "src/program.c"),
        f"/Fo{object_file}",
    ]
    return arguments, object_file


def gcc_like_abi_compile_arguments(
    compiler: str,
    source: Path,
    include_directory: Path,
    native_root: Path,
) -> tuple[list[str], Path]:
    object_file = native_root / f"{source.stem}.o"
    arguments = [
        compiler,
        "-std=c11",
        *STRICT_C_FLAGS,
        "-DRAYLIB_NO_DEPRECATED",
        "-I",
        str(include_directory),
        "-c",
        str(source),
        "-o",
        str(object_file),
    ]
    return arguments, object_file


def clang_cl_abi_compile_arguments(
    compiler: str,
    source: Path,
    include_directory: Path,
    native_root: Path,
) -> tuple[list[str], Path]:
    object_file = native_root / f"{source.stem}.obj"
    arguments = [
        compiler,
        "/nologo",
        "/TC",
        "/std:c11",
        CLANG_CL_RUNTIME_FLAG,
        *STRICT_CLANG_CL_FLAGS,
        "/DRAYLIB_NO_DEPRECATED",
        f"/I{include_directory}",
        "/c",
        str(source),
        f"/Fo{object_file}",
    ]
    return arguments, object_file


def gcc_like_cpp_compile_arguments(
    compiler: str,
    source: Path,
    include_directory: Path,
    native_root: Path,
) -> tuple[list[str], Path]:
    object_file = native_root / f"{source.stem}-cpp.o"
    return (
        [
            compiler,
            "-std=c++17",
            *STRICT_CPP_FLAGS,
            "-DRAYLIB_NO_DEPRECATED",
            "-I",
            str(include_directory),
            "-c",
            str(source),
            "-o",
            str(object_file),
        ],
        object_file,
    )


def clang_cl_cpp_compile_arguments(
    compiler: str,
    source: Path,
    include_directory: Path,
    native_root: Path,
) -> tuple[list[str], Path]:
    object_file = native_root / f"{source.stem}-cpp.obj"
    return (
        [
            compiler,
            "/nologo",
            "/TP",
            "/std:c++17",
            CLANG_CL_RUNTIME_FLAG,
            *STRICT_CLANG_CL_CPP_FLAGS,
            "/DRAYLIB_NO_DEPRECATED",
            f"/I{include_directory}",
            "/c",
            str(source),
            f"/Fo{object_file}",
        ],
        object_file,
    )


def gcc_like_link_arguments(
    compiler: str,
    object_file: Path,
    library_file: Path,
    libraries: Sequence[str],
    frameworks: Sequence[str],
    executable: Path,
    extra_objects: Sequence[Path] = (),
) -> list[str]:
    arguments = [
        compiler,
        str(object_file),
        *(str(path) for path in extra_objects),
        str(library_file),
    ]
    for library in libraries:
        if library == "raylib":
            continue
        arguments.append("-pthread" if library == "pthread" else f"-l{library}")
    for framework in frameworks:
        arguments.extend(["-framework", framework])
    arguments.extend(["-o", str(executable)])
    return arguments


def clang_cl_link_arguments(
    compiler: str,
    object_file: Path,
    library_file: Path,
    libraries: Sequence[str],
    executable: Path,
) -> list[str]:
    arguments = [
        compiler,
        "/nologo",
        CLANG_CL_RUNTIME_FLAG,
        str(object_file),
        str(library_file),
    ]
    for library in libraries:
        if library != "raylib":
            arguments.append(f"{library}.lib")
    arguments.append(f"/Fe{executable}")
    return arguments


def audio_evidence(
    args: argparse.Namespace,
    source_build: SourceBuild,
    *,
    lock: Mapping[str, object],
    family: object,
    clang: str,
    work_root: Path,
    replacements: Mapping[str, str],
) -> dict[str, object]:
    """Check the audio slice against the real header and library, always silent.

    The desktop library contains Raylib's audio module, so that lane links the
    probe and the generated Haxe program with the shipped library and never runs
    them. The memory library contains no audio. That lane adds one object built
    from the same pinned ``raudio.c`` with only the null device, and runs both.

    ``clang-cl`` compiles the probe in both lanes and links it in the desktop
    lane. It does not build the generated program or the silent object.
    """

    audio_lock = load_audio_lock()
    current = extract_audio_lock(source_build.source_root, clang)
    if core_verification_projection(current) != core_verification_projection(audio_lock):
        raise RaylibTestFailure(
            "pinned raylib audio declarations differ from the checked audio binding lock"
        )
    libraries, frameworks = link_facts(lock, args.platform, args.configuration)
    contains_audio = args.configuration == "desktop"
    work_root.mkdir(parents=True)

    def step(arguments: Sequence[str], label: str, timeout: int = 120) -> CommandResult:
        return run_command(
            arguments, cwd=work_root, replacements=replacements, timeout=timeout, label=label
        )

    commands: dict[str, object] = {}
    probe_source = work_root / "audio_abi_probe.c"
    probe_source.write_bytes(AUDIO_ABI_PROBE.read_bytes())
    compile_probe = (
        clang_cl_abi_compile_arguments
        if family == "clang-cl"
        else gcc_like_abi_compile_arguments
    )
    probe_arguments, probe_object = compile_probe(
        args.cc, probe_source, source_build.include_directory, work_root
    )
    commands["probeCompile"] = step(
        probe_arguments, "strict raylib audio ABI probe compile"
    ).evidence
    evidence: dict[str, object] = {
        "declarationSha256": audio_lock["declarationSha256"],
        "selectedCounts": audio_lock["selection"]["counts"],
        "libraryContainsAudio": contains_audio,
        "generatedHaxeLinked": False,
        "executedWithNullDevice": False,
        "commands": commands,
    }
    if family == "clang-cl":
        if contains_audio:
            commands["probeLink"] = step(
                clang_cl_link_arguments(
                    args.cc,
                    probe_object,
                    source_build.library_file,
                    libraries,
                    work_root / "raylib-audio-abi.exe",
                ),
                "raylib audio ABI probe link",
            ).evidence
        return evidence

    generated_root = work_root / "generated"
    commands["haxe"] = run_command(
        haxe_command(
            generated_root,
            platform_name=args.platform,
            configuration=args.configuration,
            system=False,
            fixture=AUDIO_FIXTURE,
        ),
        cwd=ROOT,
        replacements=replacements,
        timeout=90,
        label="generated Haxe raylib audio program",
        environment=haxe_environment(),
    ).evidence
    generated_objects: list[Path] = []
    for source in sorted(generated_root.rglob("*.c")):
        output = work_root / f"generated-{source.stem}.o"
        step(
            [
                args.cc,
                "-std=c11",
                *STRICT_C_FLAGS,
                "-I",
                str(generated_root / "include"),
                "-I",
                str(generated_root / "runtime/include"),
                "-I",
                str(source_build.include_directory),
                "-c",
                str(source),
                "-o",
                str(output),
            ],
            f"strict generated audio C compile ({source.name})",
        )
        generated_objects.append(output)

    silent_objects: list[Path] = []
    if not contains_audio:
        silent_object = work_root / "raudio-null-device.o"
        commands["silentAudioCompile"] = step(
            [
                args.cc,
                *SILENT_AUDIO_FLAGS,
                "-I",
                str(source_build.include_directory),
                "-c",
                str(source_build.include_directory / "raudio.c"),
                "-o",
                str(silent_object),
            ],
            "raylib audio with only the null device",
            timeout=300,
        ).evidence
        silent_objects.append(silent_object)

    executables = {
        "probe": (probe_object, silent_objects),
        "generated": (generated_objects[0], [*generated_objects[1:], *silent_objects]),
    }
    for name, (first, extra) in executables.items():
        commands[f"{name}Link"] = step(
            gcc_like_link_arguments(
                args.cc,
                first,
                source_build.library_file,
                [*libraries, *(("pthread", "dl") if silent_objects and args.platform == "linux" else ())],
                frameworks,
                work_root / f"raylib-audio-{name}",
                extra,
            ),
            f"raylib audio {name} link",
        ).evidence
    evidence["generatedHaxeLinked"] = True
    if not args.run:
        return evidence

    # Two tenths of a second of quiet square wave, long enough that the sound is
    # still active when the program asks about it on a loaded computer.
    write_test_tone(work_root / "tone.wav")
    probe_run = step([str(work_root / "raylib-audio-probe")], "raylib audio ABI probe run", timeout=30)
    if probe_run.process.stdout.decode("utf-8", errors="replace") != EXPECTED_AUDIO_ABI_STDOUT:
        raise RaylibTestFailure("raylib audio ABI probe output drifted")
    program_run = step([str(work_root / "raylib-audio-generated")], "silent raylib audio run", timeout=30)
    output = program_run.process.stdout.decode("utf-8", errors="replace")
    lines = tuple(line for line in output.splitlines() if line.startswith("audio: "))
    if lines != EXPECTED_AUDIO_LINES or "miniaudio | Null" not in output:
        raise RaylibTestFailure(f"silent raylib audio output drifted:\n{output}")
    commands["run"] = program_run.evidence
    evidence["executedWithNullDevice"] = True
    evidence["reportedLines"] = list(lines)
    return evidence


def write_test_tone(path: Path, *, rate: int = 22_050, frames: int = 4_410) -> None:
    """Write a quiet square wave; the arguments make a file that the game must refuse."""

    with wave.open(str(path), "wb") as tone:
        tone.setnchannels(1)
        tone.setsampwidth(2)
        tone.setframerate(rate)
        tone.writeframes(b"".join(
            (400 if frame % 50 < 25 else -400).to_bytes(2, "little", signed=True) for frame in range(frames)
        ))


def sound_adapter_can_run(*, run: bool, configuration: str, platform_name: str) -> bool:
    """Say whether this lane can build and run the game's own sound adapter.

    The adapter reads its sound files through the game's package reader, and that
    reader exists only for POSIX systems. On Windows it is not built yet
    (haxe_c-xge.20.4.3), so the report there says that the adapter was not run.
    """

    return run and configuration == "memory-software" and platform_name in ("linux", "macos")


def audio_adapter_evidence(
    args: argparse.Namespace,
    source_build: SourceBuild,
    *,
    lock: Mapping[str, object],
    work_root: Path,
    replacements: Mapping[str, str],
) -> dict[str, object]:
    """Run Caxecraft's real sound adapter with the null device and compare its calls."""

    libraries, frameworks = link_facts(lock, args.platform, args.configuration)
    work_root.mkdir(parents=True)
    generated_root = work_root / "generated"
    commands: dict[str, object] = {}

    def step(arguments: Sequence[str], label: str, timeout: int = 300) -> CommandResult:
        return run_command(
            arguments, cwd=work_root, replacements=replacements, timeout=timeout, label=label
        )

    # The game reads its package through POSIX calls; the two systems name one field differently.
    posix_defines = ["caxecraft_posix_hosted"]
    if args.platform == "macos":
        posix_defines.append("caxecraft_posix_darwin")
    commands["haxe"] = run_command(
        [*haxe_command(
            generated_root,
            platform_name=args.platform,
            configuration=args.configuration,
            system=False,
            fixture=AUDIO_ADAPTER_FIXTURE,
        ), *(argument for define in posix_defines for argument in ("-D", define))],
        cwd=ROOT,
        replacements=replacements,
        timeout=180,
        label="generated Caxecraft sound adapter",
        environment=haxe_environment(),
    ).evidence
    includes = [
        argument
        for root in (generated_root / "include", generated_root / "runtime/include", source_build.include_directory)
        for argument in ("-I", str(root))
    ]
    objects: list[Path] = []
    renames = [f"-D{name}=observed_{name}" for name in OBSERVED_AUDIO_CALLS]
    for source in [*sorted(generated_root.rglob("*.c")), AUDIO_CALL_OBSERVER]:
        output = work_root / f"adapter-{source.stem}.o"
        step(
            [args.cc, "-std=c11", *STRICT_C_FLAGS, "-D_POSIX_C_SOURCE=200809L", "-D_DARWIN_C_SOURCE=1",
             *(() if source == AUDIO_CALL_OBSERVER else renames),
             *includes, "-c", str(source), "-o", str(output)],
            f"strict sound adapter C compile ({source.name})",
        )
        objects.append(output)
    silent_object = work_root / "raudio-null-device.o"
    step(
        [args.cc, *SILENT_AUDIO_FLAGS,
         "-I", str(source_build.include_directory), "-c", str(source_build.include_directory / "raudio.c"),
         "-o", str(silent_object)],
        "raylib audio with only the null device",
    )
    executable = work_root / "caxecraft-sound-adapter"
    commands["link"] = step(
        gcc_like_link_arguments(
            args.cc, objects[0], source_build.library_file,
            [*libraries, *(("pthread", "dl") if args.platform == "linux" else ())],
            frameworks, executable, [*objects[1:], silent_object],
        ),
        "sound adapter link",
    ).evidence
    sounds = work_root / "assets/sounds"
    sounds.mkdir(parents=True)
    write_test_tone(sounds / "good.wav")
    write_test_tone(sounds / "refused.wav")
    write_test_tone(sounds / "empty.wav", frames=0)
    # With this rate, Raylib writes outside of its buffer when it gets the file.
    write_test_tone(sounds / "slow-rate.wav", rate=1, frames=11_185)
    program_run = step([str(executable)], "silent sound adapter run", timeout=30)
    output = program_run.process.stdout.decode("utf-8", errors="replace")
    lines = tuple(line for line in output.splitlines() if line.startswith(("adapter: ", "call: ")))
    if lines != EXPECTED_ADAPTER_LINES or "miniaudio | Null" not in output:
        raise RaylibTestFailure(f"Caxecraft sound adapter calls drifted:\n{output}")
    commands["run"] = program_run.evidence
    return {"executedWithNullDevice": True, "reportedLines": list(lines), "commands": commands}


def integration_report(args: argparse.Namespace) -> dict[str, object]:
    lock = load_lock()
    cmake = args.cmake or "cmake"
    if args.authority not in ("pinned-source", "offline-source"):
        raise RaylibTestFailure("native integration currently requires a reviewed source authority")
    source_build = build_source(
        lock=lock,
        authority=args.authority,
        configuration=args.configuration,
        platform_name=args.platform,
        cache_root=args.cache_root,
        source_root=args.source,
        build_root=args.build_root,
        compiler=args.cc,
        cxx_compiler=args.cxx,
        cmake=cmake,
        generator=args.generator,
        allow_network=args.allow_network,
    )
    core_lock = load_core_lock()
    core_selection = load_core_selection()
    clang = args.clang or "clang"
    core_header = core_header_path(source_build.source_root)
    core_ast = parse_core_clang_ast(clang, core_header)
    core_declarations = extract_core_declarations(core_ast, core_selection)
    if core_declarations != core_lock.get("declarations"):
        raise RaylibTestFailure(
            "pinned raylib Clang declarations differ from the checked core binding lock"
        )
    reverse_ast = dict(core_ast)
    reverse_inner = core_ast.get("inner")
    if not isinstance(reverse_inner, list):
        raise RaylibTestFailure("pinned raylib Clang AST omitted top-level declarations")
    reverse_ast["inner"] = list(reversed(reverse_inner))
    if extract_core_declarations(reverse_ast, core_selection) != core_declarations:
        raise RaylibTestFailure(
            "raylib raw binding changed with Clang declaration discovery order"
        )
    current_core_clang = core_clang_identity(clang)
    rlgl_lock = load_rlgl_lock()
    current_rlgl_lock = extract_rlgl_lock(source_build.source_root, clang)
    if rlgl_verification_projection(current_rlgl_lock) != rlgl_verification_projection(rlgl_lock):
        raise RaylibTestFailure(
            "pinned raylib rlgl declarations differ from the checked rlgl binding lock"
        )
    work_root = source_build.build_root.parent
    generated_root = work_root / f"{source_build.build_root.name}-generated-haxe"
    native_root = work_root / f"{source_build.build_root.name}-generated-native"
    if generated_root.exists() or native_root.exists():
        raise RaylibTestFailure("integration generated/native roots must not already exist")
    native_root.mkdir(parents=True)
    haxe = development_tool("haxe")
    replacements = path_replacements(
        {
            "${CACHE_ROOT}": args.cache_root.resolve() if args.cache_root is not None else "",
            "${RAYLIB_SOURCE}": source_build.source_root,
            "${RAYLIB_BUILD}": source_build.build_root,
            "${GENERATED_ROOT}": generated_root,
            "${FIXTURE_ROOT}": FIXTURE.parent,
            "${SUPPORT_INCLUDE}": SUPPORT_INCLUDE,
            "${NATIVE_ROOT}": native_root,
            "${C_COMPILER}": args.cc,
            "${CXX_COMPILER}": args.cxx,
            "${CMAKE}": cmake,
            "${HAXE}": haxe,
            "${CLANG}": clang,
        }
    )
    haxe_identity = run_command(
        [haxe, "--version"],
        cwd=ROOT,
        replacements=replacements,
        timeout=30,
        label="Haxe compiler identity",
        environment=haxe_environment(),
    )
    haxe_compile = run_command(
        haxe_command(
            generated_root,
            platform_name=args.platform,
            configuration=args.configuration,
            system=False,
        ),
        cwd=ROOT,
        replacements=replacements,
        timeout=90,
        label="generated Haxe raylib smoke",
        environment=haxe_environment(),
    )
    project = rendered_project(generated_root)
    validate_build_plan(
        project.manifest.get("build"),
        lock,
        platform_name=args.platform,
        configuration=args.configuration,
        system=False,
    )
    validate_runtime_free(project)
    compiler_info, compiler_commands = compiler_identity(
        args.cc,
        cwd=native_root,
        replacements=replacements,
    )
    family = compiler_info.get("family")
    if family == "clang-cl":
        compile_arguments, object_file = clang_cl_compile_arguments(
            args.cc,
            generated_root,
            source_build.include_directory,
            native_root,
        )
    elif family in ("gcc", "clang", "apple-clang"):
        compile_arguments, object_file = gcc_like_compile_arguments(
            args.cc,
            generated_root,
            source_build.include_directory,
            native_root,
        )
    else:
        raise RaylibTestFailure(f"unsupported generated-C compiler family: {family!r}")
    compile_result = run_command(
        compile_arguments,
        cwd=native_root,
        replacements=replacements,
        timeout=120,
        label="strict generated raylib C compile",
    )
    libraries, frameworks = link_facts(lock, args.platform, args.configuration)
    executable = native_root / ("raylib-smoke.exe" if args.platform == "windows" else "raylib-smoke")
    if family == "clang-cl":
        link_arguments = clang_cl_link_arguments(
            args.cc,
            object_file,
            source_build.library_file,
            libraries,
            executable,
        )
    else:
        link_arguments = gcc_like_link_arguments(
            args.cc,
            object_file,
            source_build.library_file,
            libraries,
            frameworks,
            executable,
        )
    link_result = run_command(
        link_arguments,
        cwd=native_root,
        replacements=replacements,
        timeout=120,
        label="generated raylib native link",
    )

    abi_source = native_root / "core_abi_probe.c"
    abi_source.write_bytes(ABI_PROBE.read_bytes())
    if family == "clang-cl":
        abi_compile_arguments, abi_object = clang_cl_abi_compile_arguments(
            args.cc,
            abi_source,
            source_build.include_directory,
            native_root,
        )
    else:
        abi_compile_arguments, abi_object = gcc_like_abi_compile_arguments(
            args.cc,
            abi_source,
            source_build.include_directory,
            native_root,
        )
    abi_compile_result = run_command(
        abi_compile_arguments,
        cwd=native_root,
        replacements=replacements,
        timeout=120,
        label="strict raylib core ABI probe compile",
    )
    abi_executable = native_root / (
        "raylib-core-abi.exe" if args.platform == "windows" else "raylib-core-abi"
    )
    if family == "clang-cl":
        abi_link_arguments = clang_cl_link_arguments(
            args.cc,
            abi_object,
            source_build.library_file,
            libraries,
            abi_executable,
        )
    else:
        abi_link_arguments = gcc_like_link_arguments(
            args.cc,
            abi_object,
            source_build.library_file,
            libraries,
            frameworks,
            abi_executable,
        )
    abi_link_result = run_command(
        abi_link_arguments,
        cwd=native_root,
        replacements=replacements,
        timeout=120,
        label="raylib core ABI probe link",
    )
    abi_run_evidence: dict[str, object] = {"exercised": False}
    if args.run:
        abi_run_result = run_command(
            [str(abi_executable)],
            cwd=native_root,
            replacements=replacements,
            timeout=30,
            label="raylib core ABI probe run",
        )
        abi_stdout = normalize_text(
            abi_run_result.process.stdout.decode("utf-8", errors="replace"),
            replacements,
        )
        abi_stderr = normalize_text(
            abi_run_result.process.stderr.decode("utf-8", errors="replace"),
            replacements,
        )
        if abi_stdout != EXPECTED_ABI_STDOUT or abi_stderr != "":
            raise RaylibTestFailure(
                f"raylib core ABI probe output drifted: stdout={abi_stdout!r}, "
                f"stderr={abi_stderr!r}"
            )
        abi_run_evidence = dict(abi_run_result.evidence)
        abi_run_evidence.update(
            {
                "exercised": True,
                "stdoutText": abi_stdout,
                "stderrText": abi_stderr,
            }
        )

    cpp_source = native_root / "core_consumer.cpp"
    cpp_source.write_bytes(CPP_CONSUMER.read_bytes())
    if family == "clang-cl":
        cpp_compile_arguments, cpp_object = clang_cl_cpp_compile_arguments(
            args.cxx,
            cpp_source,
            source_build.include_directory,
            native_root,
        )
    else:
        cpp_compile_arguments, cpp_object = gcc_like_cpp_compile_arguments(
            args.cxx,
            cpp_source,
            source_build.include_directory,
            native_root,
        )
    cpp_compile_result = run_command(
        cpp_compile_arguments,
        cwd=native_root,
        replacements=replacements,
        timeout=120,
        label="strict raylib C++17 consumer compile",
    )
    cpp_executable = native_root / (
        "raylib-cpp-consumer.exe" if args.platform == "windows" else "raylib-cpp-consumer"
    )
    if family == "clang-cl":
        cpp_link_arguments = clang_cl_link_arguments(
            args.cxx,
            cpp_object,
            source_build.library_file,
            libraries,
            cpp_executable,
        )
    else:
        cpp_link_arguments = gcc_like_link_arguments(
            args.cxx,
            cpp_object,
            source_build.library_file,
            libraries,
            frameworks,
            cpp_executable,
        )
    cpp_link_result = run_command(
        cpp_link_arguments,
        cwd=native_root,
        replacements=replacements,
        timeout=120,
        label="raylib C++17 consumer link",
    )
    cpp_run_evidence: dict[str, object] = {"exercised": False}
    if args.run:
        cpp_run_result = run_command(
            [str(cpp_executable)],
            cwd=native_root,
            replacements=replacements,
            timeout=30,
            label="raylib C++17 consumer run",
        )
        cpp_stdout = normalize_text(
            cpp_run_result.process.stdout.decode("utf-8", errors="replace"),
            replacements,
        )
        cpp_stderr = normalize_text(
            cpp_run_result.process.stderr.decode("utf-8", errors="replace"),
            replacements,
        )
        if cpp_stdout != "raylib-cpp-consumer: OK\n" or cpp_stderr != "":
            raise RaylibTestFailure(
                f"raylib C++17 consumer output drifted: stdout={cpp_stdout!r}, "
                f"stderr={cpp_stderr!r}"
            )
        cpp_run_evidence = dict(cpp_run_result.evidence)
        cpp_run_evidence.update(
            {
                "exercised": True,
                "stdoutText": cpp_stdout,
                "stderrText": cpp_stderr,
            }
        )

    rlgl_abi_source = native_root / "rlgl_abi_probe.c"
    rlgl_abi_source.write_bytes(RLGL_ABI_PROBE.read_bytes())
    if family == "clang-cl":
        rlgl_abi_compile_arguments, rlgl_abi_object = clang_cl_abi_compile_arguments(
            args.cc,
            rlgl_abi_source,
            source_build.include_directory,
            native_root,
        )
    else:
        rlgl_abi_compile_arguments, rlgl_abi_object = gcc_like_abi_compile_arguments(
            args.cc,
            rlgl_abi_source,
            source_build.include_directory,
            native_root,
        )
    rlgl_abi_compile_result = run_command(
        rlgl_abi_compile_arguments,
        cwd=native_root,
        replacements=replacements,
        timeout=120,
        label="strict raylib rlgl ABI probe compile",
    )
    rlgl_abi_executable = native_root / (
        "raylib-rlgl-abi.exe" if args.platform == "windows" else "raylib-rlgl-abi"
    )
    if family == "clang-cl":
        rlgl_abi_link_arguments = clang_cl_link_arguments(
            args.cc,
            rlgl_abi_object,
            source_build.library_file,
            libraries,
            rlgl_abi_executable,
        )
    else:
        rlgl_abi_link_arguments = gcc_like_link_arguments(
            args.cc,
            rlgl_abi_object,
            source_build.library_file,
            libraries,
            frameworks,
            rlgl_abi_executable,
        )
    rlgl_abi_link_result = run_command(
        rlgl_abi_link_arguments,
        cwd=native_root,
        replacements=replacements,
        timeout=120,
        label="raylib rlgl ABI probe link",
    )
    rlgl_abi_run_evidence: dict[str, object] = {"exercised": False}
    if args.run:
        rlgl_abi_run_result = run_command(
            [str(rlgl_abi_executable)],
            cwd=native_root,
            replacements=replacements,
            timeout=30,
            label="raylib rlgl ABI probe run",
        )
        rlgl_abi_stdout = normalize_text(
            rlgl_abi_run_result.process.stdout.decode("utf-8", errors="replace"),
            replacements,
        )
        rlgl_abi_stderr = normalize_text(
            rlgl_abi_run_result.process.stderr.decode("utf-8", errors="replace"),
            replacements,
        )
        if rlgl_abi_stdout != EXPECTED_RLGL_ABI_STDOUT or rlgl_abi_stderr != "":
            raise RaylibTestFailure(
                f"raylib rlgl ABI probe output drifted: stdout={rlgl_abi_stdout!r}, "
                f"stderr={rlgl_abi_stderr!r}"
            )
        rlgl_abi_run_evidence = dict(rlgl_abi_run_result.evidence)
        rlgl_abi_run_evidence.update(
            {
                "exercised": True,
                "stdoutText": rlgl_abi_stdout,
                "stderrText": rlgl_abi_stderr,
            }
        )

    clock_probe_report: dict[str, object] = {
        "applicable": args.configuration == "memory-software",
        "compiled": False,
        "run": {"exercised": False},
    }
    if args.configuration == "memory-software":
        clock_source = native_root / "memory_clock_probe.c"
        clock_source.write_bytes(MEMORY_CLOCK_PROBE.read_bytes())
        if family == "clang-cl":
            clock_compile_arguments, clock_object = clang_cl_abi_compile_arguments(
                args.cc,
                clock_source,
                source_build.include_directory,
                native_root,
            )
        else:
            clock_compile_arguments, clock_object = gcc_like_abi_compile_arguments(
                args.cc,
                clock_source,
                source_build.include_directory,
                native_root,
            )
        clock_compile_result = run_command(
            clock_compile_arguments,
            cwd=native_root,
            replacements=replacements,
            timeout=120,
            label="strict raylib Memory clock probe compile",
        )
        clock_executable = native_root / (
            "raylib-memory-clock.exe"
            if args.platform == "windows"
            else "raylib-memory-clock"
        )
        if family == "clang-cl":
            clock_link_arguments = clang_cl_link_arguments(
                args.cc,
                clock_object,
                source_build.library_file,
                libraries,
                clock_executable,
            )
        else:
            clock_link_arguments = gcc_like_link_arguments(
                args.cc,
                clock_object,
                source_build.library_file,
                libraries,
                frameworks,
                clock_executable,
            )
        clock_link_result = run_command(
            clock_link_arguments,
            cwd=native_root,
            replacements=replacements,
            timeout=120,
            label="raylib Memory clock probe link",
        )
        clock_run_evidence: dict[str, object] = {"exercised": False}
        if args.run:
            clock_run_result = run_command(
                [str(clock_executable)],
                cwd=native_root,
                replacements=replacements,
                timeout=30,
                label="raylib Memory clock probe run",
            )
            clock_stdout = normalize_text(
                clock_run_result.process.stdout.decode("utf-8", errors="replace"),
                replacements,
            )
            clock_stderr = normalize_text(
                clock_run_result.process.stderr.decode("utf-8", errors="replace"),
                replacements,
            )
            if clock_stdout != EXPECTED_MEMORY_CLOCK_STDOUT or clock_stderr != "":
                raise RaylibTestFailure(
                    "raylib Memory clock probe output drifted: "
                    f"stdout={clock_stdout!r}, stderr={clock_stderr!r}"
                )
            clock_run_evidence = dict(clock_run_result.evidence)
            clock_run_evidence.update(
                {
                    "exercised": True,
                    "stdoutText": clock_stdout,
                    "stderrText": clock_stderr,
                }
            )
        clock_probe_report = {
            "applicable": True,
            "compiled": True,
            "sourceSha256": sha256_file(clock_source),
            "compile": clock_compile_result.evidence,
            "link": clock_link_result.evidence,
            "run": clock_run_evidence,
            "object": {
                "path": normalize_text(str(clock_object), replacements),
                "sha256": sha256_file(clock_object),
                "sizeBytes": clock_object.stat().st_size,
            },
            "executable": {
                "path": normalize_text(str(clock_executable), replacements),
                "sha256": sha256_file(clock_executable),
                "sizeBytes": clock_executable.stat().st_size,
            },
        }
    audio_report = audio_evidence(
        args,
        source_build,
        lock=lock,
        family=family,
        clang=clang,
        work_root=native_root / "audio",
        replacements=replacements,
    )
    adapter_report: dict[str, object] = {"executedWithNullDevice": False}
    if sound_adapter_can_run(
        run=args.run, configuration=args.configuration, platform_name=args.platform
    ):
        adapter_report = audio_adapter_evidence(
            args, source_build, lock=lock, work_root=native_root / "audio-adapter", replacements=replacements
        )
    run_evidence: dict[str, object] = {"exercised": False}
    if args.run:
        if args.configuration != "memory-software":
            raise RaylibTestFailure("desktop provisioning is compile/link-only and cannot use --run")
        run_result = run_command(
            [str(executable)],
            cwd=native_root,
            replacements=replacements,
            timeout=30,
            label="generated headless raylib run",
        )
        stdout = normalize_text(run_result.process.stdout.decode("utf-8", errors="replace"), replacements)
        stderr = normalize_text(run_result.process.stderr.decode("utf-8", errors="replace"), replacements)
        if stdout != EXPECTED_HEADLESS_STDOUT or stderr != "":
            raise RaylibTestFailure(
                f"headless raylib output drifted: stdout={stdout!r}, stderr={stderr!r}"
            )
        run_evidence = dict(run_result.evidence)
        run_evidence.update(
            {
                "exercised": True,
                "stdoutText": stdout,
                "stderrText": stderr,
            }
        )

    provision_report = json.loads(canonical_json(source_build.report))
    claims = provision_report.get("claims")
    if not isinstance(claims, dict):
        raise RaylibTestFailure("provision report omitted claims")
    claims["generatedCCompiled"] = True
    claims["linked"] = True
    claims["executed"] = bool(args.run)
    report: dict[str, object] = {
        "schemaVersion": 1,
        "provision": provision_report,
        "generatedProject": {
            "haxe": {
                "command": haxe_identity.evidence,
                "version": haxe_identity.process.stdout.decode("utf-8", errors="replace").strip(),
                "compile": haxe_compile.evidence,
            },
            "buildPlan": project.manifest["build"],
            "runtimePlan": project.runtime_plan,
            "artifacts": artifact_hashes(generated_root),
        },
        "rawBinding": {
            "declarationSha256": core_lock["declarationSha256"],
            "selectedCounts": core_lock["selection"]["counts"],
            "clang": current_core_clang,
            "requestedTarget": core_lock["extraction"]["requestedTarget"],
            "sourceOrderIndependent": True,
        },
        "rlglBinding": {
            "declarationSha256": rlgl_lock["declarationSha256"],
            "selectedCounts": rlgl_lock["selection"]["counts"],
            "clang": current_rlgl_lock["extraction"]["clang"],
            "requestedTarget": rlgl_lock["extraction"]["requestedTarget"],
            "coverageState": rlgl_lock["selection"]["coverageState"],
        },
        "nativeConsumer": {
            "compiler": compiler_info,
            "compilerIdentity": compiler_commands,
            "compile": compile_result.evidence,
            "link": link_result.evidence,
            "run": run_evidence,
            "object": {
                "path": normalize_text(str(object_file), replacements),
                "sha256": sha256_file(object_file),
                "sizeBytes": object_file.stat().st_size,
            },
            "executable": {
                "path": normalize_text(str(executable), replacements),
                "sha256": sha256_file(executable),
                "sizeBytes": executable.stat().st_size,
            },
        },
        "abiProbe": {
            "sourceSha256": sha256_file(abi_source),
            "compile": abi_compile_result.evidence,
            "link": abi_link_result.evidence,
            "run": abi_run_evidence,
            "object": {
                "path": normalize_text(str(abi_object), replacements),
                "sha256": sha256_file(abi_object),
                "sizeBytes": abi_object.stat().st_size,
            },
            "executable": {
                "path": normalize_text(str(abi_executable), replacements),
                "sha256": sha256_file(abi_executable),
                "sizeBytes": abi_executable.stat().st_size,
            },
        },
        "cppConsumer": {
            "sourceSha256": sha256_file(cpp_source),
            "compile": cpp_compile_result.evidence,
            "link": cpp_link_result.evidence,
            "run": cpp_run_evidence,
            "object": {
                "path": normalize_text(str(cpp_object), replacements),
                "sha256": sha256_file(cpp_object),
                "sizeBytes": cpp_object.stat().st_size,
            },
            "executable": {
                "path": normalize_text(str(cpp_executable), replacements),
                "sha256": sha256_file(cpp_executable),
                "sizeBytes": cpp_executable.stat().st_size,
            },
        },
        "rlglAbiProbe": {
            "sourceSha256": sha256_file(rlgl_abi_source),
            "compile": rlgl_abi_compile_result.evidence,
            "link": rlgl_abi_link_result.evidence,
            "run": rlgl_abi_run_evidence,
            "object": {
                "path": normalize_text(str(rlgl_abi_object), replacements),
                "sha256": sha256_file(rlgl_abi_object),
                "sizeBytes": rlgl_abi_object.stat().st_size,
            },
            "executable": {
                "path": normalize_text(str(rlgl_abi_executable), replacements),
                "sha256": sha256_file(rlgl_abi_executable),
                "sizeBytes": rlgl_abi_executable.stat().st_size,
            },
        },
        "memoryClockProbe": clock_probe_report,
        "audio": audio_report,
        "audioAdapter": adapter_report,
        "claims": {
            "cacheAuthorityExplicit": True,
            "networkAfterProvision": False,
            "generatedCCompiled": True,
            "coreAbiVerified": True,
            "cppConsumerVerified": True,
            "rlglAbiVerified": True,
            "audioAbiVerified": True,
            "audioExecutedSilently": audio_report["executedWithNullDevice"],
            "audioAdapterVerified": adapter_report["executedWithNullDevice"],
            "memoryClockVerified": bool(
                args.run and args.configuration == "memory-software"
            ),
            "linked": True,
            "executed": bool(args.run),
            "runConfiguration": args.configuration if args.run else None,
        },
    }
    forbidden: list[Path | str] = [
        ROOT,
        source_build.source_root,
        source_build.build_root,
        generated_root,
        FIXTURE,
        SUPPORT_INCLUDE,
        native_root,
        args.cc,
        args.cxx,
        cmake,
        haxe,
        clang,
    ]
    if args.cache_root is not None:
        forbidden.append(args.cache_root.resolve())
    assert_report_redacted(report, forbidden)
    return report


def parse_args(argv: Iterable[str]) -> argparse.Namespace:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--integration", action="store_true")
    parser.add_argument("--authority", choices=("pinned-source", "offline-source"))
    parser.add_argument("--configuration", choices=("memory-software", "desktop"))
    parser.add_argument("--platform", choices=("linux", "macos", "windows"))
    parser.add_argument("--cache-root", type=Path)
    parser.add_argument("--source", type=Path)
    parser.add_argument("--build-root", type=Path)
    parser.add_argument("--cc")
    parser.add_argument("--cxx")
    parser.add_argument("--cmake")
    parser.add_argument("--clang")
    parser.add_argument("--generator", choices=("Ninja", "Unix Makefiles"))
    parser.add_argument("--allow-network", action="store_true")
    parser.add_argument("--run", action="store_true")
    parser.add_argument("--report", type=Path)
    parser.add_argument("--print-report", action="store_true")
    return parser.parse_args(list(argv))


def require_integration_args(args: argparse.Namespace) -> None:
    missing = [
        name
        for name in ("authority", "configuration", "platform", "build_root", "cc", "cxx", "generator", "report")
        if getattr(args, name) is None
    ]
    if missing:
        raise RaylibTestFailure("integration mode requires: " + ", ".join(f"--{name.replace('_', '-')}" for name in missing))
    if args.authority == "pinned-source" and args.cache_root is None:
        raise RaylibTestFailure("pinned-source integration requires --cache-root")
    if args.authority == "pinned-source" and args.source is not None:
        raise RaylibTestFailure("pinned-source integration does not accept --source")
    if args.authority == "offline-source" and args.source is None:
        raise RaylibTestFailure("offline-source integration requires --source")
    if args.authority == "offline-source" and args.cache_root is not None:
        raise RaylibTestFailure("offline-source integration does not accept --cache-root")
    if args.run and args.configuration != "memory-software":
        raise RaylibTestFailure("desktop provisioning is compile/link-only and cannot use --run")


def main(argv: Iterable[str] = ()) -> int:
    args = parse_args(argv)
    try:
        if args.integration:
            require_integration_args(args)
            report = integration_report(args)
            write_report(
                args.report,
                report,
                [
                    ROOT,
                    args.cache_root.resolve() if args.cache_root is not None else "",
                    args.build_root.resolve(),
                    args.source.resolve() if args.source is not None else "",
                    args.cc,
                    args.cxx,
                    args.cmake,
                    args.clang,
                ],
            )
            if args.print_report:
                print(canonical_json(report), end="")
            print(
                "raylib-provisioning: OK: raw core/rlgl/audio declarations and ABI probes verified; "
                "generated Haxe compiled and linked against "
                f"raylib 6.0 ({args.platform}/{args.configuration}); executed={str(args.run).lower()}"
            )
            return 0
        if any(
            value
            for value in (
                args.authority,
                args.configuration,
                args.platform,
                args.cache_root,
                args.source,
                args.build_root,
                args.cc,
                args.cxx,
                args.cmake,
                args.clang,
                args.generator,
                args.allow_network,
                args.run,
                args.report,
                args.print_report,
            )
        ):
            raise RaylibTestFailure("integration-only options require --integration")
        load_lock()
        run_unit_tests()
        check_semantic_negative_cases()
        values = snapshot_values()
        validate_expected(values)
        print(
            "raylib-provisioning: OK: provisioning/raw locks, fail-closed authorities, "
            "deterministic raw and semantic Haxe/C, five neutral plans, core/rlgl/audio ABI "
            "fixtures, and zero-hxrt evidence"
        )
        return 0
    except (
        OSError,
        UnicodeError,
        json.JSONDecodeError,
        CoreBindingFailure,
        ProvisionFailure,
        RaylibTestFailure,
    ) as error:
        print(f"raylib-provisioning: ERROR: {error}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
