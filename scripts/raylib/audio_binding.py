#!/usr/bin/env python3
"""Extract and render the small Raylib audio slice that Caxecraft uses.

Audio is an optional part of ``raylib.h``. The desktop library contains it and
the library for rendering without a window does not. This separate selection
keeps that difference visible: a program that never imports ``RaylibAudio``
needs no audio code. Clang supplies the declarations, and a generated C program
checks the same facts against a real pinned header and library.

The Clang steps and the Haxe renderers belong to ``core_binding.py``. This
module owns only the audio selection, its lock, and its generated files.
"""

from __future__ import annotations

import argparse
import json
import subprocess
import sys
from pathlib import Path
from typing import Iterable, Mapping

ROOT = Path(__file__).resolve().parents[2]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from scripts.raylib.core_binding import (  # noqa: E402
    BindingFailure,
    CANONICAL_TARGET,
    PINNED_COMMIT,
    PINNED_HEADER_SHA256,
    PROVISIONING_LOCK_PATH,
    canonical_json,
    clang_identity,
    digest_json,
    extract_functions,
    extract_records,
    header_path,
    locked_clang_arguments,
    parse_clang_ast,
    read_object,
    render_raylib,
    render_record,
    render_record_layout_checks,
    render_signature_program,
    require_exact_keys,
    require_mapping,
    require_names,
    selection_sha256,
    validate_canonical_abi,
    validate_omissions,
    validate_resource_contracts,
    verification_projection,
)


SELECTION_PATH = ROOT / "docs/specs/raylib-audio-selection.json"
LOCK_PATH = ROOT / "docs/specs/raylib-audio-binding-lock.json"
RAW_ROOT = ROOT / "src/raylib/raw"
PROBE_PATH = ROOT / "test/raylib_provisioning/native/audio_abi_probe.c"
GENERATOR_PATH = "scripts/raylib/audio_binding.py"
GENERATOR = {"path": GENERATOR_PATH, "algorithm": "hxc-raylib-clang-audio-v1"}
COVERAGE_STATE = "caxecraft-short-effects-only"
GENERATED_PATHS = [
    "src/raylib/raw/RaylibAudio.hx",
    "src/raylib/raw/Sound.hx",
    "test/raylib_provisioning/native/audio_abi_probe.c",
]
# The shared renderer documents a borrow as "only while this call executes".
# Playing is the one call that keeps using the resource, so it needs its own
# words. The device calls own a lifetime but no resource value.
DOCUMENTATION = {
    "InitAudioDevice": (
        "Tries to open the default audio device and starts its mixer thread.",
        "A computer without a device is a normal result: check `IsAudioDeviceReady`.",
    ),
    "CloseAudioDevice": (
        "Stops the mixer thread and closes a device that became ready.",
        "Unload every sound first. Do not call this when no device became ready.",
    ),
    "SetMasterVolume": (
        "Sets the volume of the open device, from 0.0 (silent) to 1.0.",
    ),
    "PlaySound": (
        "Starts the sound from its beginning, also when it already plays.",
        "The mixer thread reads the native sample data after this call returns,",
        "so keep the owner alive until the sound ends or is unloaded.",
    ),
}


def load_selection(path: Path = SELECTION_PATH) -> dict[str, object]:
    selection = read_object(path, "raylib audio selection")
    validate_selection(selection)
    return selection


def validate_selection(selection: Mapping[str, object]) -> None:
    require_exact_keys(
        selection,
        (
            "schemaVersion",
            "records",
            "headerCompleteRecords",
            "functions",
            "resourceContracts",
            "canonicalAbi",
            "omissions",
        ),
        "raylib audio selection",
    )
    if selection.get("schemaVersion") != 1:
        raise BindingFailure("raylib audio selection schemaVersion must be 1")
    records = require_names(selection.get("records"), "selection.records")
    header_complete = require_names(
        selection.get("headerCompleteRecords"), "selection.headerCompleteRecords"
    )
    if header_complete != records:
        raise BindingFailure("every selected audio record must hide its native fields")
    functions = require_names(selection.get("functions"), "selection.functions")
    validate_resource_contracts(selection.get("resourceContracts"), set(records), functions)
    validate_canonical_abi(selection, records, header_complete)
    validate_omissions(selection.get("omissions"))


def selection_counts(selection: Mapping[str, object]) -> dict[str, int]:
    return {
        "records": len(selection["records"]),
        "functions": len(selection["functions"]),
        "omittedFamilies": len(selection["omissions"]),
    }


def extract_lock(source_root: Path, clang: str) -> dict[str, object]:
    selection = load_selection()
    ast = parse_clang_ast(clang, header_path(source_root))
    declarations = {
        "records": extract_records(ast, selection),
        "functions": extract_functions(ast, selection),
    }
    provisioning = read_object(PROVISIONING_LOCK_PATH, "raylib provisioning lock")
    upstream = require_mapping(provisioning.get("upstream"), "provisioning.upstream")
    if upstream.get("commit") != PINNED_COMMIT:
        raise BindingFailure("raylib provisioning and audio binding commits disagree")
    lock: dict[str, object] = {
        "schemaVersion": 1,
        "generator": GENERATOR,
        "upstream": {
            "name": "raylib",
            "release": "6.0",
            "commit": PINNED_COMMIT,
            "header": {"path": "src/raylib.h", "sha256": PINNED_HEADER_SHA256},
            "licenseExpression": "Zlib",
            "licenseUrl": upstream.get("licenseUrl"),
        },
        "extraction": {
            "authority": "clang-ast-json",
            "clang": clang_identity(clang),
            "requestedTarget": CANONICAL_TARGET,
            "arguments": locked_clang_arguments(),
        },
        "selection": {
            "path": "docs/specs/raylib-audio-selection.json",
            "sha256": selection_sha256(SELECTION_PATH),
            "coverageState": COVERAGE_STATE,
            "counts": selection_counts(selection),
            "omissions": selection["omissions"],
            "resourceContracts": selection["resourceContracts"],
        },
        "declarations": declarations,
        "declarationSha256": digest_json(declarations),
        "generatedPaths": GENERATED_PATHS,
    }
    validate_lock(lock)
    return lock


def validate_lock(lock: Mapping[str, object]) -> None:
    require_exact_keys(
        lock,
        (
            "schemaVersion",
            "generator",
            "upstream",
            "extraction",
            "selection",
            "declarations",
            "declarationSha256",
            "generatedPaths",
        ),
        "raylib audio binding lock",
    )
    if lock.get("schemaVersion") != 1 or lock.get("generator") != GENERATOR:
        raise BindingFailure("raylib audio binding generator identity drifted")
    upstream = require_mapping(lock.get("upstream"), "lock.upstream")
    if upstream.get("commit") != PINNED_COMMIT or upstream.get("header") != {
        "path": "src/raylib.h",
        "sha256": PINNED_HEADER_SHA256,
    }:
        raise BindingFailure("raylib audio upstream authority drifted")
    extraction = require_mapping(lock.get("extraction"), "lock.extraction")
    if (
        extraction.get("authority") != "clang-ast-json"
        or extraction.get("requestedTarget") != CANONICAL_TARGET
        or extraction.get("arguments") != locked_clang_arguments()
        or require_mapping(extraction.get("clang"), "lock.extraction.clang").get("family")
        != "clang"
    ):
        raise BindingFailure("raylib audio extraction contract drifted")
    selection = load_selection()
    selection_lock = require_mapping(lock.get("selection"), "lock.selection")
    if selection_lock.get("sha256") != selection_sha256(SELECTION_PATH):
        raise BindingFailure("raylib audio selection hash is stale")
    if (
        selection_lock.get("path") != "docs/specs/raylib-audio-selection.json"
        or selection_lock.get("coverageState") != COVERAGE_STATE
        or selection_lock.get("counts") != selection_counts(selection)
        or selection_lock.get("omissions") != selection["omissions"]
        or selection_lock.get("resourceContracts") != selection["resourceContracts"]
    ):
        raise BindingFailure("raylib audio selection facts are stale")
    declarations = require_mapping(lock.get("declarations"), "lock.declarations")
    require_exact_keys(declarations, ("records", "functions"), "lock.declarations")
    for kind in ("records", "functions"):
        values = declarations.get(kind)
        if (
            not isinstance(values, list)
            or [require_mapping(item, kind).get("name") for item in values] != selection[kind]
        ):
            raise BindingFailure("raylib audio declaration inventory is stale")
    if lock.get("declarationSha256") != digest_json(declarations):
        raise BindingFailure("raylib audio declaration digest is stale")
    if lock.get("generatedPaths") != GENERATED_PATHS:
        raise BindingFailure("raylib audio generated paths drifted")


def load_lock(path: Path = LOCK_PATH) -> dict[str, object]:
    lock = read_object(path, "raylib audio binding lock")
    validate_lock(lock)
    return lock


def render_files(lock: Mapping[str, object]) -> dict[str, str]:
    """Render the raw Haxe files, keyed by file name."""

    validate_lock(lock)
    declarations = require_mapping(lock.get("declarations"), "lock.declarations")
    selection = require_mapping(lock.get("selection"), "lock.selection")
    rendered = {
        f"{record['name']}.hx": render_record(record, GENERATOR_PATH)
        for record in declarations["records"]
    }
    rendered["RaylibAudio.hx"] = render_raylib(
        declarations["functions"],
        selection["resourceContracts"],
        namespace="RaylibAudio",
        generator=GENERATOR_PATH,
        device="audio device",
        documentation_overrides=DOCUMENTATION,
    )
    return {name: rendered[name] for name in sorted(rendered)}


def render_abi_probe(lock: Mapping[str, object]) -> str:
    """Render the strict C11 program that checks each locked audio fact."""

    validate_lock(lock)
    declarations = require_mapping(lock.get("declarations"), "lock.declarations")
    lines = [
        "/*",
        " * Generated ABI probe for the precise raylib 6.0 audio slice.",
        f" * Authority: {GENERATOR_PATH} and {PINNED_COMMIT}.",
        " * It takes function addresses only. It never opens an audio device.",
        " */",
        "#include <stdio.h>",
        '#include "raylib.h"',
        "",
        *render_record_layout_checks(declarations["records"]),
        *render_signature_program(declarations["functions"], "audio"),
    ]
    return "\n".join(lines)


def generated_files(lock: Mapping[str, object]) -> dict[Path, str]:
    files = {RAW_ROOT / name: value for name, value in render_files(lock).items()}
    files[PROBE_PATH] = render_abi_probe(lock)
    return files


def parse_args(argv: Iterable[str]) -> argparse.Namespace:
    parser = argparse.ArgumentParser(description=__doc__)
    subparsers = parser.add_subparsers(dest="command", required=True)
    extract = subparsers.add_parser("extract", help="extract a replacement lock for review")
    verify = subparsers.add_parser("verify", help="extract again and compare the facts")
    for command in (extract, verify):
        command.add_argument("--source-root", type=Path, required=True)
        command.add_argument("--clang", default="clang")
    extract.add_argument("--output", type=Path)
    render = subparsers.add_parser("render", help="render raw Haxe and the C probe")
    render.add_argument("--check", action="store_true")
    return parser.parse_args(list(argv))


def main(argv: Iterable[str] = ()) -> int:
    args = parse_args(argv)
    try:
        if args.command == "extract":
            value = canonical_json(extract_lock(args.source_root, args.clang))
            if args.output is None:
                print(value, end="")
            else:
                args.output.parent.mkdir(parents=True, exist_ok=True)
                args.output.write_text(value, encoding="utf-8", newline="\n")
            return 0
        lock = load_lock()
        if args.command == "verify":
            actual = extract_lock(args.source_root, args.clang)
            if verification_projection(lock) != verification_projection(actual):
                raise BindingFailure("pinned audio declarations differ from the checked binding lock")
            print(f"raylib-audio-binding: OK: pinned Clang declarations match {lock['declarationSha256']}")
            return 0
        for path, expected in generated_files(lock).items():
            if not args.check:
                path.write_text(expected, encoding="utf-8", newline="\n")
            elif not path.is_file() or path.read_text(encoding="utf-8") != expected:
                raise BindingFailure(
                    f"{path.relative_to(ROOT)} is stale; run the registered snapshot updater"
                )
        print("raylib-audio-binding: OK: one raw namespace, one opaque record, and one C probe")
        return 0
    except (BindingFailure, OSError, UnicodeError, json.JSONDecodeError, subprocess.SubprocessError) as error:
        print(f"raylib-audio-binding: ERROR: {error}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
