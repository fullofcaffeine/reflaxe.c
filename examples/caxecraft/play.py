#!/usr/bin/env python3
"""Build, launch, or deterministically pilot the native Caxecraft slice."""

from __future__ import annotations

import argparse
import base64
import difflib
import hashlib
import json
import os
import platform
import re
import selectors
import shutil
import statistics
import struct
import subprocess
import sys
import tempfile
import time
import zlib
from collections.abc import Callable, Iterator
from contextlib import contextmanager
from dataclasses import dataclass
from pathlib import Path, PurePosixPath
from typing import TextIO


ROOT = Path(__file__).resolve().parents[2]
CASE = Path(__file__).resolve().parent
PROVISION_DIR = ROOT / "scripts/raylib"
CAXECRAFT_NATIVE_INCLUDE = CASE / "native/include"
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))
sys.path.insert(0, str(PROVISION_DIR))
import provision  # type: ignore  # noqa: E402
from scripts.test.bounded_process import run as run_process_tree
from scripts.test.compiler_progress import (  # noqa: E402
    compiler_process_detail,
    compiler_timeout_suffix,
)
from renderer_interval import IntervalEvidenceFailure, parse_interval_evidence  # noqa: E402
from renderer_call_coverage import CoverageFailure  # noqa: E402
from renderer_native_contract import NativeContractFailure, NativeTerrainContract  # noqa: E402
from renderer_build_coverage import TerrainBuildCoverage  # noqa: E402
from dev_build_state import (  # noqa: E402
    BuildStateFailure,
    ExternalFile,
    InputPath,
    atomic_write_state,
    build_state,
    canonical_digest,
    input_identities,
    inventory_inputs,
    is_link,
    output_snapshot,
    remove_owned_directory,
    request_difference,
    request_snapshot,
    sha256_file,
    touched_input,
    validate_reuse,
)
from dev_haxe_server import (  # noqa: E402
    HaxeInstallation,
    HaxeServerFailure,
    HaxeServerLease,
    OwnedHaxeServer,
    attached_server,
    pinned_haxe_environment,
    pinned_haxe_installation,
    resolve_haxe_arguments,
    transport_failed,
    verify_pinned_haxe,
)
from dev_native_cache import (  # noqa: E402
    DependencyRoot,
    ENVIRONMENT_KEYS as NATIVE_ENVIRONMENT_KEYS,
    IncludeRoot,
    NativeBuildResult,
    NativeCache,
    NativeCacheFailure,
)
from dev_generation import (  # noqa: E402
    RECEIPT_FILE,
    GenerationFailure,
    PublishedGeneration,
    VariantLock,
    begin_transaction,
    current_generation,
    discard_transaction,
    finalize_transaction,
    generation_mismatch,
    publish_pointer,
    share_generation,
    shared_store,
    take_shared_generation,
    write_generation_receipt,
)
from scripts.raygui import provision as raygui_provision  # noqa: E402


STRICT_FLAGS = (
    "-std=c11",
    "-Wall",
    "-Wextra",
    "-Werror",
    "-pedantic-errors",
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
SANITIZER_FLAGS = (
    "-fsanitize=address,undefined",
    "-fno-sanitize-recover=all",
    "-fno-omit-frame-pointer",
)
PLATFORM_NAMES = {"Darwin": "macos", "Linux": "linux", "Windows": "windows"}
RAYLIB_CONFIGURATIONS = ("desktop", "memory-software")
# Compiler-owned typed math helpers may request the platform math library.
# Keep this allow-list narrow so authored or generated metadata cannot silently
# expand the native link surface beyond reviewed system dependencies.
ADMITTED_GENERATED_SYSTEM_LIBRARIES = frozenset({"m"})
EXPECTED = CASE / "expected"
# Snapshots review generated structure, not whichever desktop runs the updater.
# Native build/play still selects the real host below, and the Raylib CI matrix
# separately validates each platform's libraries and frameworks.
SNAPSHOT_PLATFORM = "linux"
OUTPUT_MARKER = ".hxc-caxecraft-play-root.json"
PLAY_BUILD_STATE = "hxc-play-build-state.json"
# The exact names of the Raylib and Raygui build folders in the local cache.
LIBRARY_CACHE_NAME = re.compile(r"[0-9a-f]{16}")
HAXE_ENVIRONMENT_KEYS = (
    "HAXE_LIBCACHE",
    "HAXE_ROOT",
    "HAXE_STD_PATH",
    "HAXESHIM_LIBCACHE",
    "HAXESHIM_ROOT",
)
# Ordinary commands keep the short limit. Only a command that prepares the game
# without starting it may ask for a longer one, for a very busy computer.
MAX_HAXE_TIMEOUT_SECONDS = 600
MAX_PREPARE_HAXE_TIMEOUT_SECONDS = 3600
PLAYABLE_SNAPSHOT_FORMATS = {
    "playable/hxc.manifest.json": "json",
    "playable/hxc.runtime-plan.json": "json",
    "playable/include/hxc/program.h": "header",
    "playable/include/hxc/modules/caxecraft/app/CaxecraftApp.h": "header",
    "playable/include/hxc/modules/caxecraft/app/MotionInterpolation.h": "header",
    "playable/include/hxc/modules/caxecraft/app/TerrainChunkCache.h": "header",
    "playable/include/hxc/modules/caxecraft/app/TerrainChunkLayout.h": "header",
    "playable/include/hxc/modules/caxecraft/app/TerrainRenderer.h": "header",
    "playable/include/hxc/modules/caxecraft/gameplay/InventoryState.h": "header",
    "playable/include/hxc/modules/caxecraft/gameplay/ItemDefinition.h": "header",
    "playable/include/hxc/modules/caxecraft/gameplay/ItemDropState.h": "header",
    "playable/include/hxc/modules/caxecraft/domain/ActorControllerEvent.h": "header",
    "playable/include/hxc/modules/caxecraft/domain/ActorControllerState.h": "header",
    "playable/include/hxc/modules/caxecraft/domain/ActorControllerTick.h": "header",
    "playable/include/hxc/modules/caxecraft/domain/AquaticState.h": "header",
    "playable/include/hxc/modules/caxecraft/domain/CharacterBody.h": "header",
    "playable/include/hxc/modules/caxecraft/gameplay/MiningResult.h": "header",
    "playable/include/hxc/modules/caxecraft/gameplay/Mining.h": "header",
    "playable/include/hxc/modules/caxecraft/domain/Character.h": "header",
    "playable/include/hxc/modules/caxecraft/domain/CharacterIntent.h": "header",
    "playable/include/hxc/modules/caxecraft/domain/CharacterStep.h": "header",
    "playable/include/hxc/modules/caxecraft/domain/EntityStore.h": "header",
    "playable/include/hxc/modules/caxecraft/domain/GameSession.h": "header",
    "playable/include/hxc/modules/caxecraft/domain/PlayerAgent.h": "header",
    "playable/include/hxc/modules/caxecraft/domain/VitalsState.h": "header",
    "playable/src/modules/caxecraft/app/CaxecraftAtlas.c": "c",
    # CaxecraftTextures is an inline resource-path facade. Its calls are owned
    # and reviewed in CaxecraftApp.c; correct split emission has no empty module file.
    "playable/src/modules/caxecraft/app/AuthoredItemRenderer.c": "c",
    "playable/src/modules/caxecraft/app/HudDigits.c": "c",
    "playable/src/modules/caxecraft/app/TerrainAtlas.c": "c",
    "playable/src/modules/caxecraft/app/TerrainChunkCache.c": "c",
    "playable/src/modules/caxecraft/app/TerrainChunkLayout.c": "c",
    "playable/src/modules/caxecraft/app/TerrainRenderer.c": "c",
    "playable/src/modules/caxecraft/app/WaterRenderer.c": "c",
    "playable/src/modules/caxecraft/app/WaterSurfaceGeometry.c": "c",
    "playable/src/modules/caxecraft/content/RuntimeContentPack.c": "c",
    "playable/src/modules/caxecraft/app/CaxecraftApp.c": "c",
    "playable/src/modules/caxecraft/app/MotionInterpolation.c": "c",
    "playable/src/modules/caxecraft/app/Main.c": "c",
    "playable/src/modules/caxecraft/content/ActorCompositionPlanner.c": "c",
    "playable/src/modules/caxecraft/content/ActorPublication.c": "c",
    "playable/src/modules/caxecraft/domain/ActorControllerScheduler.c": "c",
    "playable/src/modules/caxecraft/gameplay/Inventory.c": "c",
    "playable/src/modules/caxecraft/gameplay/ItemDrop.c": "c",
    "playable/src/modules/caxecraft/domain/Vitals.c": "c",
    "playable/src/modules/caxecraft/gameplay/Recovery.c": "c",
    "playable/src/modules/caxecraft/gameplay/Mining.c": "c",
    "playable/src/modules/caxecraft/localization/RuntimeUiCatalog.c": "c",
    "playable/src/modules/caxecraft/domain/Aquatics.c": "c",
    "playable/src/modules/caxecraft/domain/Character.c": "c",
    "playable/src/modules/caxecraft/domain/EntityStore.c": "c",
    "playable/src/modules/caxecraft/domain/GameSession.c": "c",
    "playable/src/modules/caxecraft/domain/PlayerAgent.c": "c",
    "playable/src/modules/caxecraft/domain/World.c": "c",
    "playable/src/modules/caxecraft/gameplay/WorldItemPickup.c": "c",
}
RUNTIME_ASSET_REPORT = "caxecraft-runtime-assets.json"
# Caxecraft deliberately uses ordinary Haxe Array, String, Map, enum, and
# escaping-class APIs. The compiler must therefore select this exact
# dependency-closed hxrt slice under `hxc_runtime=auto`; the separate metal
# fixtures retain the zero-runtime proof.
EXPECTED_PLAY_RUNTIME_FEATURES = (
    "runtime-base",
    "status",
    "alloc",
    "array",
    "string-literal",
    "string-scalar",
    "string",
    "array-join",
    "bytes",
    "bytes-string",
    "object",
    "gc",
    "iterator",
    "typed-map",
    "gc-string-map",
    "int-map",
    "io",
    "string-float",
    "string-lower-case",
    "string-map",
    "string-split",
)
RUNTIME_CONTENT_ENTRY_KINDS = frozenset(
    ("campaign", "content-pack", "level", "localization", "runtime-content")
)
RUNTIME_ASSET_ENTRY_KINDS = frozenset(("asset", "asset-manifest"))
RUNTIME_GRID_ASSET_KINDS = frozenset(("icon-atlas", "sprite-atlas", "tile-atlas"))
RUNTIME_PACKAGE_FILES = ("caxecraft.package.json",)
RUNTIME_LAUNCHER_FILES = ("pilots/active.piloscript",)


def refuse_linked_bin(destination: Path) -> None:
    """Refuse a ``bin`` folder that leads to another place.

    The launcher replaces files there and deletes those that it does not
    expect. Through a link these could be the player's own files.
    """

    if is_link(destination):
        raise PlayFailure(
            f"{destination} is a link; the launcher replaces and deletes files there, "
            "so remove the link and run the command again"
        )


def remove_owned_stale_stage_files(
    destination: Path,
    stage_root: Path,
    stale_files: list[str],
    *,
    unowned_error: str,
) -> None:
    """Remove obsolete launcher output only below a verified owned variant.

    `destination` is the variant's `bin` directory, whose parent is created by
    `prepare_output_root`. The marker proves that Caxecraft owns that bounded
    build directory. Without it, an unexpected staged file may belong to the
    user, so the same condition remains a hard error.
    """

    if not stale_files:
        return
    marker = destination.parent / OUTPUT_MARKER
    if marker.is_symlink() or not marker.is_file():
        raise PlayFailure(unowned_error)
    state = load_object(marker, "Caxecraft output ownership marker")
    if state != {"kind": "caxecraft-play-output", "schemaVersion": 1}:
        raise PlayFailure(f"Caxecraft output ownership marker is invalid: {marker}")

    candidate_directories: set[Path] = set()
    for raw_path in stale_files:
        relative = validated_relative(raw_path, f"stale staged file {raw_path}")
        target = stage_root.joinpath(*relative.parts)
        if not target.is_symlink() and not target.is_file():
            raise PlayFailure(f"stale Caxecraft stage entry is not a file: {target}")
        target.unlink()
        parent = target.parent
        while parent != stage_root:
            candidate_directories.add(parent)
            parent = parent.parent

    for directory in sorted(candidate_directories, key=lambda path: len(path.parts), reverse=True):
        if directory.is_dir() and not directory.is_symlink() and not any(directory.iterdir()):
            directory.rmdir()


def reject_staged_tree_symlinks(stage_root: Path, label: str) -> None:
    """Reject every existing alias before an owned staging transaction writes."""

    symlinks = sorted(
        path.relative_to(stage_root).as_posix()
        for path in stage_root.rglob("*")
        if path.is_symlink()
    )
    if symlinks:
        raise PlayFailure(f"{label} contains symlinks: {symlinks}")


def prepare_stage_destination(
    stage_root: Path,
    relative: PurePosixPath,
    label: str,
) -> Path:
    """Create real directory prefixes and return one non-symlink file target."""

    current = stage_root
    if current.is_symlink():
        raise PlayFailure(f"{label} root is a symlink")
    current.mkdir(parents=True, exist_ok=True)
    for component in relative.parts[:-1]:
        current = current / component
        if current.is_symlink():
            raise PlayFailure(f"{label} has a symlinked directory")
        if current.exists() and not current.is_dir():
            raise PlayFailure(f"{label} has a non-directory prefix")
        current.mkdir(exist_ok=True)
    target = stage_root.joinpath(*relative.parts)
    if target.is_symlink():
        raise PlayFailure(f"{label} destination is a symlink")
    if target.exists() and not target.is_file():
        raise PlayFailure(f"{label} destination is not a regular file")
    return target


# Exact full-opacity colors sampled from the reviewed front-facing entity cells.
# We count a small family instead of one pixel so a driver may interpolate
# sprite edges without making a present, recognizable actor disappear from the
# test. The structural generated-C check independently requires the billboard
# borrow; together the two checks prove that the original atlas reached a real
# presented frame.
NIA_ENTITY_COLORS = {
    (130, 68, 28),
    (130, 67, 27),
    (132, 68, 27),
    (129, 66, 27),
    (129, 69, 29),
    (129, 68, 29),
    (133, 69, 28),
    (132, 69, 28),
    (131, 68, 28),
    (128, 67, 28),
}
MOSSLING_ENTITY_COLORS = {
    (25, 29, 22),
    (21, 24, 18),
    (17, 22, 16),
    (159, 139, 110),
    (35, 39, 30),
    (124, 107, 86),
    (28, 32, 24),
    (167, 146, 114),
    (165, 144, 112),
    (147, 128, 100),
}
PILOT_TELEMETRY_MAGIC = 0x43585054
PILOT_TELEMETRY_VERSION = 12
PILOT_TELEMETRY_WORDS = 50
PILOT_TELEMETRY_COLORS = tuple(
    (
        8 + nibble * 16,
        247 - nibble * 16,
        (170, 186, 138, 154, 234, 250, 202, 218, 42, 58, 10, 26, 106, 122, 74, 90)[nibble],
        255,
    )
    for nibble in range(16)
)
class _LeasePublicationFailure(Exception):
    """Hand exact retry ownership back when publication itself is interrupted.

    The transaction owner must clean this replacement, not its positively dead
    predecessor. The original exception is rethrown after that cleanup so a
    cancellation remains status130 and ordinary failures retain their status.
    """

    def __init__(self, lease: HaxeServerLease, failure: BaseException):
        super().__init__("replacement Haxe lease publication failed")
        self.lease = lease
        self.failure = failure


class PlayFailure(RuntimeError):
    """The playable could not be built without weakening its contracts."""


@dataclass(frozen=True)
class PilotMetadata:
    """One validated host record exported from the typed Haxe pilot catalog."""

    id: str
    script_code: int
    frame_limit: int
    haxe_define: str
    screenshot: str
    execution: str


PILOT_CATALOG_PATH = CASE / "pilot-catalog.json"
PILOT_CATALOG_AUTHORITY = CASE / "src/caxecraft/pilot/PilotCatalog.hx"


def load_pilot_catalog(path: Path) -> tuple[PilotMetadata, ...]:
    """Load the Haxe-derived pilot manifest and reject every unknown shape."""
    try:
        raw = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, UnicodeError, json.JSONDecodeError) as error:
        raise PlayFailure(f"Caxecraft pilot catalog is unreadable: {error}") from error
    if not isinstance(raw, dict) or set(raw) != {"schemaVersion", "authoritySha256", "pilots"}:
        raise PlayFailure(
            "Caxecraft pilot catalog must contain only schemaVersion, authoritySha256, and pilots"
        )
    if raw["schemaVersion"] != 1:
        raise PlayFailure(f"Caxecraft pilot catalog uses unsupported schema {raw['schemaVersion']!r}")
    authority_sha256 = raw["authoritySha256"]
    if not isinstance(authority_sha256, str) or re.fullmatch(r"[0-9a-f]{64}", authority_sha256) is None:
        raise PlayFailure("Caxecraft pilot catalog has an invalid authority digest")
    try:
        actual_authority_sha256 = hashlib.sha256(PILOT_CATALOG_AUTHORITY.read_bytes()).hexdigest()
    except OSError as error:
        raise PlayFailure(f"Caxecraft pilot catalog authority is unreadable: {error}") from error
    if authority_sha256 != actual_authority_sha256:
        raise PlayFailure(
            "Caxecraft pilot catalog is stale; run npm run caxecraft:pilot-catalog:refresh"
        )
    rows = raw["pilots"]
    if not isinstance(rows, list) or not rows:
        raise PlayFailure("Caxecraft pilot catalog must contain at least one pilot")

    pilots: list[PilotMetadata] = []
    ids: set[str] = set()
    defines: set[str] = set()
    screenshots: set[str] = set()
    expected_keys = {
        "id",
        "scriptCode",
        "frameLimit",
        "haxeDefine",
        "screenshot",
        "execution",
    }
    for index, row in enumerate(rows):
        label = f"Caxecraft pilot catalog row {index}"
        if not isinstance(row, dict) or set(row) != expected_keys:
            raise PlayFailure(f"{label} has unknown or missing fields")
        pilot_id = row["id"]
        script_code = row["scriptCode"]
        frame_limit = row["frameLimit"]
        haxe_define = row["haxeDefine"]
        screenshot = row["screenshot"]
        execution = row["execution"]
        if not isinstance(pilot_id, str) or re.fullmatch(r"[a-z0-9]+(?:-[a-z0-9]+)*", pilot_id) is None:
            raise PlayFailure(f"{label} has an unsafe ID")
        if isinstance(script_code, bool) or not isinstance(script_code, int) or script_code < 0:
            raise PlayFailure(f"{label} has an invalid script code")
        if isinstance(frame_limit, bool) or not isinstance(frame_limit, int) or not 2 <= frame_limit <= 500:
            raise PlayFailure(f"{label} has an invalid frame limit")
        if not isinstance(haxe_define, str) or re.fullmatch(r"caxecraft_pilot_[a-z0-9_]+", haxe_define) is None:
            raise PlayFailure(f"{label} has an unsafe Haxe define")
        if not isinstance(screenshot, str) or re.fullmatch(r"[a-z0-9]+(?:-[a-z0-9]+)*\.png", screenshot) is None:
            raise PlayFailure(f"{label} has an unsafe screenshot basename")
        if execution not in ("compiled", "runtime-content"):
            raise PlayFailure(f"{label} has an unknown execution kind")
        if pilot_id in ids or haxe_define in defines or screenshot in screenshots:
            raise PlayFailure(f"{label} duplicates an ID, Haxe define, or screenshot")
        ids.add(pilot_id)
        defines.add(haxe_define)
        screenshots.add(screenshot)
        pilots.append(
            PilotMetadata(
                id=pilot_id,
                script_code=script_code,
                frame_limit=frame_limit,
                haxe_define=haxe_define,
                screenshot=screenshot,
                execution=execution,
            )
        )
    return tuple(pilots)


PILOT_CATALOG = load_pilot_catalog(PILOT_CATALOG_PATH)
PILOT_METADATA_BY_ID = {pilot.id: pilot for pilot in PILOT_CATALOG}
PILOT_NAMES = tuple(pilot.id for pilot in PILOT_CATALOG)


def pilot_metadata(pilot: str) -> PilotMetadata:
    """Return one admitted pilot or fail before any build or launch begins."""
    metadata = PILOT_METADATA_BY_ID.get(pilot)
    if metadata is None:
        raise PlayFailure(f"unknown Caxecraft pilot script {pilot!r}")
    return metadata


def sprite_frames(source: Path, columns: int, rows: int) -> list[dict[str, int]]:
    """Find each pose in a reviewed grid without rewriting any artwork.

    A foot or tail can cross a nominal edge. Split each pair of cells once,
    at the closest clear gutter within one eighth of a cell. If no such line
    exists keep the authored edge. Empty cells keep their full rectangle.
    """
    width, height, alpha = decode_rgba_png(source, "sprite atlas", alpha_only=True)
    if width % columns or height % rows:
        raise PlayFailure(f"Sprite atlas grid does not tile {source.name}")

    def bands(occupied: list[bool], count: int) -> list[tuple[int, int]]:
        size = len(occupied) // count
        radius = size // 8
        cuts = [0]
        for edge in range(size, len(occupied), size):
            clear = (i for i in range(edge - radius, edge + radius + 1) if not occupied[i])
            cuts.append(min(clear, key=lambda i: abs(i - edge), default=edge))
        cuts.append(len(occupied))
        return list(zip(cuts, cuts[1:]))

    frames = []
    scanlines = [any(alpha[y * width:(y + 1) * width]) for y in range(height)]
    for top, bottom in bands(scanlines, rows):
        occupied = [any(alpha[top * width + x:bottom * width + x:width]) for x in range(width)]
        for left, right in bands(occupied, columns):
            xs = [x for x in range(left, right) if occupied[x]]
            if xs:
                left, right = xs[0], xs[-1] + 1
                ys = [y for y in range(top, bottom) if any(alpha[y * width + left:y * width + right])]
                y0, y1 = ys[0], ys[-1] + 1
            else:
                y0, y1 = top, bottom
            frames.append({"x": left, "y": y0, "width": right - left, "height": y1 - y0})
    return frames


def stage_runtime_assets(destination: Path) -> None:
    """Copy only reviewed runtime assets beside the executable.

    The game uses normalized relative paths, so an installed build behaves the
    same as a checkout build. Exact source hashes are checked before copying;
    the package report then records the same hashes without host paths.
    """

    refuse_linked_bin(destination)
    source_root = CASE / "assets"
    manifest = load_object(source_root / "manifest.json", "Caxecraft asset manifest")
    if manifest.get("schemaVersion") != 1 or manifest.get("status") != "partially-runtime-integrated":
        raise PlayFailure("Caxecraft asset manifest is not ready for reviewed partial runtime packaging")
    raw_assets = manifest.get("assets")
    if not isinstance(raw_assets, list):
        raise PlayFailure("Caxecraft asset manifest omitted its asset inventory")
    by_id: dict[str, dict[str, object]] = {}
    for raw_asset in raw_assets:
        if not isinstance(raw_asset, dict):
            raise PlayFailure("Caxecraft asset manifest contains a malformed asset")
        asset_id = raw_asset.get("id")
        if not isinstance(asset_id, str) or asset_id in by_id:
            raise PlayFailure("Caxecraft asset manifest contains a missing or duplicate asset ID")
        by_id[asset_id] = raw_asset

    runtime = manifest.get("runtimeIntegration")
    if not isinstance(runtime, dict):
        raise PlayFailure("Caxecraft asset manifest omitted its runtime integration policy")
    raw_selected_ids = runtime.get("packagedPrimaryAssets")
    if not isinstance(raw_selected_ids, list) or not raw_selected_ids:
        raise PlayFailure("Caxecraft asset manifest omitted its packaged runtime assets")
    selected_ids: list[str] = []
    selected_id_set: set[str] = set()
    for asset_id in raw_selected_ids:
        if not isinstance(asset_id, str) or not asset_id or asset_id in selected_id_set:
            raise PlayFailure("Caxecraft packaged runtime asset IDs must be unique non-empty strings")
        selected_ids.append(asset_id)
        selected_id_set.add(asset_id)

    stage_root = destination / "assets"
    selected: list[dict[str, object]] = []
    expected_files = {"manifest.json", RUNTIME_ASSET_REPORT}
    for asset_id in selected_ids:
        asset = by_id.get(asset_id)
        if asset is None:
            raise PlayFailure(f"Caxecraft runtime asset {asset_id!r} is missing from the manifest")
        raw_path = asset.get("path")
        expected_hash = asset.get("sha256")
        if not isinstance(raw_path, str) or not isinstance(expected_hash, str):
            raise PlayFailure(f"Caxecraft runtime asset {asset_id!r} lost its path or hash")
        relative = validated_relative(raw_path, f"runtime asset {asset_id} path")
        source = source_root.joinpath(*relative.parts)
        if source.is_symlink() or not source.is_file():
            raise PlayFailure(f"Caxecraft runtime asset is missing or a symlink: {raw_path}")
        actual_hash = hashlib.sha256(source.read_bytes()).hexdigest()
        if actual_hash != expected_hash:
            raise PlayFailure(f"Caxecraft runtime asset hash drifted: {raw_path}")
        kind = asset.get("kind")
        if not isinstance(kind, str) or not kind:
            raise PlayFailure(f"Caxecraft runtime asset {asset_id!r} lost its kind")
        columns = 1
        rows = 1
        if kind in RUNTIME_GRID_ASSET_KINDS:
            grid = asset.get("grid")
            if not isinstance(grid, dict):
                raise PlayFailure(f"Caxecraft runtime atlas {asset_id!r} omitted its grid")
            raw_columns = grid.get("columns")
            raw_rows = grid.get("rows")
            raw_cells = grid.get("cells")
            if (
                not isinstance(raw_columns, int)
                or isinstance(raw_columns, bool)
                or raw_columns <= 0
                or not isinstance(raw_rows, int)
                or isinstance(raw_rows, bool)
                or raw_rows <= 0
                or not isinstance(raw_cells, list)
                or len(raw_cells) != raw_columns * raw_rows
            ):
                raise PlayFailure(f"Caxecraft runtime atlas {asset_id!r} has an invalid grid")
            columns = raw_columns
            rows = raw_rows
        expected_files.add(raw_path)
        selected.append(
            {
                "columns": columns,
                "frames": sprite_frames(source, columns, rows) if kind == "sprite-atlas" else [],
                "id": asset_id,
                "kind": kind,
                "path": raw_path,
                "rows": rows,
                "sha256": expected_hash,
            }
        )

    if stage_root.exists() or stage_root.is_symlink():
        if stage_root.is_symlink() or not stage_root.is_dir():
            raise PlayFailure("Caxecraft staged asset root is not a real directory")
        reject_staged_tree_symlinks(stage_root, "Caxecraft staged asset tree")
        existing_files = {
            path.relative_to(stage_root).as_posix()
            for path in stage_root.rglob("*")
            if path.is_file()
        }
        unexpected = sorted(existing_files - expected_files)
        if unexpected:
            remove_owned_stale_stage_files(
                destination,
                stage_root,
                unexpected,
                unowned_error=f"unowned files occupy the Caxecraft staged asset root: {unexpected}",
            )
    for record in selected:
        relative = validated_relative(record["path"], f"runtime asset {record['id']} path")
        target = prepare_stage_destination(
            stage_root,
            relative,
            f"Caxecraft runtime asset {record['id']}",
        )
        shutil.copyfile(source_root.joinpath(*relative.parts), target)

    prepare_stage_destination(
        stage_root,
        PurePosixPath("manifest.json"),
        "Caxecraft asset manifest",
    ).write_bytes((source_root / "manifest.json").read_bytes())

    report = {
        "schemaVersion": 2,
        "packId": manifest.get("packId"),
        "assets": selected,
    }
    prepare_stage_destination(
        stage_root,
        PurePosixPath(RUNTIME_ASSET_REPORT),
        "Caxecraft runtime asset report",
    ).write_text(
        json.dumps(report, ensure_ascii=False, indent=2, sort_keys=True) + "\n",
        encoding="utf-8",
        newline="\n",
    )


# The game reads this name in CreatorWorldFolder.hx.
USER_FOLDER_FILE = "caxecraft-user-folder.txt"
# The JSON version that AgentWorldObservation.hx writes. Error replies from this
# host are a separate record with their own version, still 1.
AGENT_OBSERVATION_SCHEMA_VERSION = 2


def stage_content_catalogs(
    destination: Path,
    *,
    source_root: Path = CASE,
    runtime_pilot: str = "pilots/active.piloscript",
) -> None:
    """Publish the exact authored content tree consumed beside the executable.

    Native play reads the staged CaxeMap after process startup. The outer
    package manifest, base content manifest, and UI catalog use the same bounded
    ownership rule. Their current bytes are runtime inputs and are deliberately
    absent from the compile key.
    """

    refuse_linked_bin(destination)
    runtime_files = runtime_content_files(source_root)
    stage_root = destination / "content"
    expected = set(runtime_files)
    if stage_root.exists() or stage_root.is_symlink():
        if stage_root.is_symlink() or not stage_root.is_dir():
            raise PlayFailure("Caxecraft staged content root is not a real directory")
        reject_staged_tree_symlinks(stage_root, "Caxecraft staged content tree")
        existing = {
            path.relative_to(stage_root).as_posix()
            for path in stage_root.rglob("*")
            if path.is_file()
        }
        unexpected = sorted(existing - expected)
        if unexpected:
            remove_owned_stale_stage_files(
                destination,
                stage_root,
                unexpected,
                unowned_error=f"unowned files occupy the Caxecraft staged content root: {unexpected}",
            )
    pilot_relative = validated_relative(runtime_pilot, "selected runtime Piloscript")
    if pilot_relative.suffix != ".piloscript":
        raise PlayFailure("selected runtime Piloscript must use the .piloscript suffix")
    for raw_path in runtime_files:
        relative = validated_relative(raw_path, f"runtime content {raw_path}")
        source_relative = (
            pilot_relative
            if raw_path == "pilots/active.piloscript"
            else relative
        )
        source = source_root.joinpath(*source_relative.parts)
        if source.is_symlink() or not source.is_file():
            raise PlayFailure(
                "Caxecraft runtime content is missing or a symlink: "
                f"{source_relative.as_posix()}"
            )
        target = prepare_stage_destination(
            stage_root,
            relative,
            f"Caxecraft runtime content {raw_path}",
        )
        shutil.copyfile(source, target)


def runtime_content_files(source_root: Path = CASE) -> tuple[str, ...]:
    """Select staged package files without interpreting their game semantics.

    The Haxe package decoder remains the authority for IDs, roles, receipts,
    and cross-file meaning. This host adapter reads only the manifest entry
    kind and normalized path needed to copy every runtime-owned file beside the
    executable. Assets keep their separate staged owner, while Piloscript is a
    launcher input outside the distributable package.
    """

    manifest_path = source_root / "caxecraft.package.json"
    if manifest_path.is_symlink() or not manifest_path.is_file():
        raise PlayFailure("Caxecraft package manifest is missing or a symlink")
    try:
        document = json.loads(manifest_path.read_text(encoding="utf-8"))
    except (OSError, UnicodeError, json.JSONDecodeError) as error:
        raise PlayFailure(f"Caxecraft package manifest cannot be read: {error}") from error
    if not isinstance(document, dict) or not isinstance(document.get("entries"), list):
        raise PlayFailure("Caxecraft package manifest entries must be an array")

    selected = list(RUNTIME_PACKAGE_FILES)
    seen = set(RUNTIME_PACKAGE_FILES)
    for index, entry in enumerate(document["entries"]):
        if not isinstance(entry, dict):
            raise PlayFailure(f"Caxecraft package manifest entry {index} must be an object")
        kind = entry.get("kind")
        raw_path = entry.get("path")
        if not isinstance(kind, str) or not isinstance(raw_path, str):
            raise PlayFailure(f"Caxecraft package manifest entry {index} needs string kind and path")
        validated_relative(raw_path, f"Caxecraft package entry {index}")
        if raw_path in seen:
            raise PlayFailure(f"Caxecraft package manifest repeats path {raw_path}")
        seen.add(raw_path)
        if kind in RUNTIME_CONTENT_ENTRY_KINDS:
            selected.append(raw_path)
        elif kind not in RUNTIME_ASSET_ENTRY_KINDS:
            raise PlayFailure(f"Caxecraft package manifest entry {index} has unknown kind {kind!r}")

    for raw_path in RUNTIME_LAUNCHER_FILES:
        if raw_path in seen:
            raise PlayFailure(f"launcher runtime path collides with package entry {raw_path}")
        selected.append(raw_path)
    return tuple(selected)


def development_tool(name: str) -> str:
    local_name = f"{name}.cmd" if os.name == "nt" else name
    local = ROOT / "node_modules/.bin" / local_name
    return str(local) if local.is_file() else name


def retain_compiler_streams(
    log: TextIO | None,
    *,
    command: list[str],
    cwd: Path,
    timeout: int,
    result: subprocess.CompletedProcess[str] | subprocess.TimeoutExpired,
    attempt: int = 1,
    lease: HaxeServerLease | None = None,
) -> None:
    """Retain each compiler attempt before retry or publication can hide it.

    Completed streams are text; TimeoutExpired may instead carry raw bytes.
    Keep those bytes losslessly beside a readable projection. A compiler exit
    of zero proves only that attempt, not project validation or publication.
    """
    if log is None:
        return
    timed_out = isinstance(result, subprocess.TimeoutExpired)
    record: dict[str, object] = {
        "attempt": attempt,
        "command": command,
        "cwd": str(cwd),
        "configuredTimeoutSeconds": timeout,
        "expiredTimeoutSeconds": result.timeout if timed_out else None,
        "timedOut": timed_out,
        "returncode": None if timed_out else result.returncode,
        "server": None,
    }
    if lease is not None:
        process = lease.process
        record["server"] = {
            "endpoint": lease.connection.endpoint,
            "owned": lease.owned,
            "compatibilitySha256": lease.compatibility_sha256,
            "process": None if process is None else {
                "pid": process.pid,
                "startIdentity": process.start_identity,
                "commandIdentity": process.command_identity,
                "cookieSha256": process.cookie_sha256,
            },
        }
    for name, value in (("stdout", result.stdout), ("stderr", result.stderr)):
        record[name + "Kind"] = "bytes" if isinstance(value, bytes) else "none" if value is None else "text"
        record[name] = value.decode("utf-8", errors="replace") if isinstance(value, bytes) else value or ""
        record[name + "Base64"] = base64.b64encode(value).decode("ascii") if isinstance(value, bytes) else None
    try:
        log.write(json.dumps(record) + "\n")
        log.flush()
    except OSError as error:
        # An incomplete observation must not become a successful retried run.
        # Keep the compiler failure first when both operations failed.
        primary = ""
        if timed_out:
            primary = (f"Caxecraft Haxe-to-C compile could not run: {result}"
                       + compiler_timeout_suffix(result.stdout, result.stderr) + "\n")
        elif result.returncode != 0:
            primary = (f"Caxecraft Haxe-to-C compile failed with exit {result.returncode}\n"
                       + compiler_process_detail(result.stdout, result.stderr) + "\n")
        raise PlayFailure(f"{primary}could not retain compiler log: {error}") from error


def run(
    arguments: list[str],
    *,
    cwd: Path,
    timeout: int,
    label: str,
    compiler_log: TextIO | None = None,
) -> subprocess.CompletedProcess[str]:
    """Run one checked tool without changing the developer's Haxe-server policy.

    In particular, the interactive play path must not force
    ``HAXE_NO_SERVER=1``. The local HaxeShim can reuse its pinned compilation
    server, which avoids paying the complete Haxe frontend startup cost after
    every game edit. Cold-process and warm-server parity remain separate,
    explicitly isolated test lanes; this launcher respects an explicit
    ``HAXE_NO_SERVER`` value when a developer supplies one.
    """

    try:
        result = run_process_tree(
            arguments,
            phase=label,
            honor_timeout_scale=False,
            cwd=cwd,
            # HaxeShim would let SCOPE_DIR select the libraries of another checkout.
            env={k: v for k, v in os.environ.items() if k != "SCOPE_DIR"} | {"LC_ALL": "C"},
            check=False,
            capture_output=True,
            text=True,
            timeout=timeout,
        )
    except subprocess.TimeoutExpired as error:
        retain_compiler_streams(compiler_log, command=arguments, cwd=cwd, timeout=timeout, result=error)
        suffix = compiler_timeout_suffix(
            error.stdout,
            error.stderr,
            missing_status=(
                "no haxe.c phase marker; request remained in Haxe frontend or server startup"
                if label == "Caxecraft Haxe-to-C compile"
                else None
            ),
        )
        raise PlayFailure(f"{label} could not run: {error}{suffix}") from error
    except OSError as error:
        raise PlayFailure(f"{label} could not run: {error}") from error
    retain_compiler_streams(compiler_log, command=arguments, cwd=cwd, timeout=timeout, result=result)
    if result.returncode != 0:
        detail = compiler_process_detail(result.stdout, result.stderr)
        suffix = f"\n{detail}" if detail else ""
        raise PlayFailure(f"{label} failed with exit {result.returncode}{suffix}")
    return result


def decode_rgba_png(path: Path, label: str, *, alpha_only: bool = False) -> tuple[int, int, bytes]:
    """Read 8-bit RGBA captures or just the alpha channel of a sprite atlas."""
    try:
        data = path.read_bytes()
    except OSError as error:
        raise PlayFailure(f"Caxecraft {label} did not produce its framebuffer screenshot: {error}") from error
    if len(data) < 33 or data[:8] != b"\x89PNG\r\n\x1a\n" or data[12:16] != b"IHDR":
        raise PlayFailure(f"Caxecraft {label} screenshot is not a structurally valid PNG")
    width, height = struct.unpack(">II", data[16:24])
    if data[24:29] != bytes((8, 6, 0, 0, 0)):
        raise PlayFailure(f"Caxecraft {label} screenshot must be a non-interlaced 8-bit RGBA PNG")

    compressed = bytearray()
    offset = 8
    saw_end = False
    while offset < len(data):
        if offset + 12 > len(data):
            raise PlayFailure(f"Caxecraft {label} screenshot contains a truncated PNG chunk")
        length = struct.unpack(">I", data[offset : offset + 4])[0]
        chunk_end = offset + 12 + length
        if chunk_end > len(data):
            raise PlayFailure(f"Caxecraft {label} screenshot contains an out-of-bounds PNG chunk")
        chunk_type = data[offset + 4 : offset + 8]
        payload = data[offset + 8 : offset + 8 + length]
        expected_crc = struct.unpack(">I", data[offset + 8 + length : chunk_end])[0]
        if zlib.crc32(chunk_type + payload) & 0xFFFFFFFF != expected_crc:
            raise PlayFailure(f"Caxecraft {label} screenshot contains a PNG checksum mismatch")
        if chunk_type == b"IDAT":
            compressed.extend(payload)
        if chunk_type == b"IEND":
            saw_end = True
            break
        offset = chunk_end
    if not compressed or not saw_end:
        raise PlayFailure(f"Caxecraft {label} screenshot omitted PNG image data or its end marker")

    try:
        filtered = zlib.decompress(bytes(compressed))
    except zlib.error as error:
        raise PlayFailure(f"Caxecraft {label} screenshot contains invalid compressed pixels: {error}") from error
    bytes_per_pixel = 4
    stride = width * bytes_per_pixel
    expected_size = height * (stride + 1)
    if len(filtered) != expected_size:
        raise PlayFailure(f"Caxecraft {label} screenshot pixel payload has the wrong size")

    # Each PNG filter predicts a channel using only that same channel from
    # adjacent pixels. Asset staging can skip the three unused color channels.
    encoded_stride = stride
    if alpha_only:
        bytes_per_pixel = 1
        stride = width
    previous = bytearray(stride)
    pixels = bytearray(width * height * bytes_per_pixel)
    pixel_at = 0
    at = 0
    for _row in range(height):
        filter_kind = filtered[at]
        at += 1
        encoded = filtered[at + 3:at + encoded_stride:4] if alpha_only else filtered[at:at + encoded_stride]
        at += encoded_stride
        decoded = bytearray(stride)
        for index, value in enumerate(encoded):
            left = decoded[index - bytes_per_pixel] if index >= bytes_per_pixel else 0
            above = previous[index]
            upper_left = previous[index - bytes_per_pixel] if index >= bytes_per_pixel else 0
            if filter_kind == 0:
                predictor = 0
            elif filter_kind == 1:
                predictor = left
            elif filter_kind == 2:
                predictor = above
            elif filter_kind == 3:
                predictor = (left + above) // 2
            elif filter_kind == 4:
                estimate = left + above - upper_left
                left_distance = abs(estimate - left)
                above_distance = abs(estimate - above)
                upper_left_distance = abs(estimate - upper_left)
                predictor = left if left_distance <= above_distance and left_distance <= upper_left_distance else (
                    above if above_distance <= upper_left_distance else upper_left
                )
            else:
                raise PlayFailure(f"Caxecraft {label} screenshot uses unknown PNG filter {filter_kind}")
            decoded[index] = (value + predictor) & 0xFF
        pixels[pixel_at : pixel_at + stride] = decoded
        pixel_at += stride
        previous = decoded
    return width, height, bytes(pixels)


def png_chunk(kind: bytes, payload: bytes) -> bytes:
    """Build one deterministic, checksummed PNG chunk."""
    checksum = zlib.crc32(kind + payload) & 0xFFFFFFFF
    return struct.pack(">I", len(payload)) + kind + payload + struct.pack(">I", checksum)


def write_rgba_png(path: Path, width: int, height: int, pixels: bytes) -> None:
    """Write the narrow RGBA PNG form used by deterministic pilot evidence."""
    stride = width * 4
    if width <= 0 or height <= 0 or len(pixels) != stride * height:
        raise PlayFailure("Caxecraft pilot PNG writer received an invalid RGBA image")
    filtered = bytearray(height * (stride + 1))
    source_at = 0
    destination_at = 0
    for _row in range(height):
        # Filter zero stores the exact row bytes. It is larger than an adaptive
        # filter, but makes the renderer-scoped evidence simple to reproduce.
        filtered[destination_at] = 0
        destination_at += 1
        filtered[destination_at : destination_at + stride] = pixels[source_at : source_at + stride]
        destination_at += stride
        source_at += stride
    header = struct.pack(">IIBBBBB", width, height, 8, 6, 0, 0, 0)
    path.write_bytes(
        b"\x89PNG\r\n\x1a\n"
        + png_chunk(b"IHDR", header)
        + png_chunk(b"IDAT", zlib.compress(bytes(filtered), level=9))
        + png_chunk(b"IEND", b"")
    )


def normalize_memory_software_capture(path: Path) -> None:
    """Convert Raylib 6.0's software capture bytes to a normal top-down RGBA PNG.

    The pinned software renderer's ``swReadPixels`` already returns a vertically
    corrected BGRA image. Raylib's shared ``rlReadScreenPixels`` path then treats
    those bytes as bottom-up RGBA and flips them a second time. The pixels are
    real renderer output; this host-side conversion only restores the public PNG
    convention before scene checks, telemetry decoding, and human review.
    """
    width, height, source = decode_rgba_png(path, "memory/software capture")
    stride = width * 4
    normalized = bytearray(len(source))
    for row in range(height):
        source_row = height - row - 1
        source_at = source_row * stride
        destination_at = row * stride
        source_bytes = source[source_at : source_at + stride]
        # Extended byte slices perform each channel copy in native code instead
        # of paying one Python iteration for every framebuffer pixel.
        normalized[destination_at : destination_at + stride : 4] = source_bytes[2::4]
        normalized[destination_at + 1 : destination_at + stride : 4] = source_bytes[1::4]
        normalized[destination_at + 2 : destination_at + stride : 4] = source_bytes[0::4]
        normalized[destination_at + 3 : destination_at + stride : 4] = source_bytes[3::4]
    write_rgba_png(path, width, height, bytes(normalized))


def pilot_ends_under_open_sky(pilot: str) -> bool:
    """Tell whether the last picture of a pilot must show open sky and the sun.

    The swimming pilot ends on the stream bank with its view turned down and away
    from the sun. The travel pilot arrives under the trees of the next level.
    Their other evidence proves the result, and every other picture check stays.
    """
    return pilot not in ("move-jump-edit", "adventure-journey", "aquatic-gear", "campaign-travel")


def validate_smoke_screenshot(
    path: Path,
    *,
    platform_name: str,
    expected_logical_size: tuple[int, int] = (1280, 720),
    expected_title: bool = True,
    expected_drop: bool = False,
    expected_no_warning: bool = False,
    expected_recovery: bool = False,
    expected_inventory_full: bool = False,
    expected_entities: bool = False,
    expected_open_sky: bool = True,
    expected_green_terrain: bool = True,
) -> tuple[int, int]:
    """Prove the captured title frame contains staged art and readable UI."""
    width, height, pixels = decode_rgba_png(path, "smoke")
    expected_dimensions = {expected_logical_size}
    if platform_name == "macos":
        expected_dimensions.add((expected_logical_size[0] * 2, expected_logical_size[1] * 2))
    if (width, height) not in expected_dimensions:
        raise PlayFailure(
            f"Caxecraft smoke screenshot must match its logical {expected_logical_size[0]}x{expected_logical_size[1]} window at an admitted pixel scale, "
            f"found {width}x{height}; "
            "this can indicate a broken high-DPI framebuffer"
        )
    bytes_per_pixel = 4
    stride = width * bytes_per_pixel

    brand_cyan_pixels = 0
    brand_orange_pixels = 0
    brand_white_pixels = 0
    warm_scene_pixels = 0
    green_scene_pixels = 0
    sky_scene_pixels = 0
    sun_scene_pixels = 0
    dark_panel_pixels = 0
    light_ui_pixels = 0
    nia_entity_pixels = 0
    mossling_entity_pixels = 0
    berry_pixels = 0
    recovery_pixels = 0
    inventory_full_pixels = 0
    damage_pixels = 0
    non_dark_pixels = 0
    quantized_colors: set[int] = set()
    for row in range(height):
        row_start = row * stride
        decoded = pixels[row_start : row_start + stride]
        for index in range(0, stride, bytes_per_pixel):
            red, green, blue = decoded[index : index + 3]
            column = index // bytes_per_pixel
            quantized_colors.add((red >> 4) << 8 | (green >> 4) << 4 | (blue >> 4))
            if red > 20 or green > 20 or blue > 20:
                non_dark_pixels += 1
            if red > 80 and green > 60 and red > blue * 1.4 and green > blue * 1.2:
                warm_scene_pixels += 1
            if green > red * 0.9 and green > blue * 1.2 and green > 50:
                green_scene_pixels += 1
            if 80 < red < 180 and 130 < green < 220 and 140 < blue < 235:
                sky_scene_pixels += 1
            if row < height // 3 and column > width * 3 // 4 and red > 240 and green > 210 and blue < 225:
                sun_scene_pixels += 1
            if red < 45 and green < 55 and blue < 65:
                dark_panel_pixels += 1
            if red > 210 and green > 210 and blue > 200:
                light_ui_pixels += 1
            if (red, green, blue) in NIA_ENTITY_COLORS:
                nia_entity_pixels += 1
            if (red, green, blue) in MOSSLING_ENTITY_COLORS:
                mossling_entity_pixels += 1
            if (red, green, blue) == (174, 78, 136):
                berry_pixels += 1
            if (red, green, blue) == (94, 212, 136):
                recovery_pixels += 1
            if (red, green, blue) == (238, 113, 78):
                inventory_full_pixels += 1
            if (red, green, blue) == (218, 65, 72):
                damage_pixels += 1
            if row < height // 4 and width * 3 // 10 <= column < width * 7 // 10:
                if red < 80 and green > 120 and blue > 140:
                    brand_cyan_pixels += 1
                if red > 180 and 60 < green < 190 and blue < 100:
                    brand_orange_pixels += 1
                if red > 220 and green > 220 and blue > 210:
                    brand_white_pixels += 1
    if expected_title and (
        brand_cyan_pixels < 200
        or brand_orange_pixels < 100
        or brand_white_pixels < 1_000
        or warm_scene_pixels < 10_000
        or green_scene_pixels < 10_000
        or len(quantized_colors) < 300
    ):
        raise PlayFailure(
            "Caxecraft smoke framebuffer is missing staged title art or readable UI "
            f"(brandCyan={brand_cyan_pixels}, brandOrange={brand_orange_pixels}, "
            f"brandWhite={brand_white_pixels}, warmScene={warm_scene_pixels}, "
            f"greenScene={green_scene_pixels}, colorBuckets={len(quantized_colors)})"
        )
    # Prove independent visual roles and enough color variety to distinguish
    # the reviewed terrain atlas from the old flat-color cube fallback. The
    # threshold remains deliberately broad across graphics drivers; it is a
    # missing-texture/stalled-frame check, not a pixel-perfect art golden.
    if not expected_title and (
        non_dark_pixels < width * height // 3
        # Most pilots keep a broad independent sky region after HUD and actors.
        # The edit pilot deliberately aims at a selected ground block, so its
        # terrain, outline, HUD, text, and semantic counters are the stronger
        # evidence; a first-person camera is allowed to look away from the sun.
        or (expected_open_sky and sky_scene_pixels < width * height // 5)
        or (expected_open_sky and sun_scene_pixels < 1_000)
        or (expected_green_terrain and green_scene_pixels < width * height // 20)
        or dark_panel_pixels < 2_000
        or light_ui_pixels < 250
        or len(quantized_colors) < 120
    ):
        raise PlayFailure(
            "Caxecraft pilot framebuffer is blank or lacks a presented game scene "
            f"(nonDark={non_dark_pixels}, sky={sky_scene_pixels}, sun={sun_scene_pixels}, green={green_scene_pixels}, "
            f"darkPanel={dark_panel_pixels}, lightUi={light_ui_pixels}, niaEntity={nia_entity_pixels}, "
            f"mosslingEntity={mossling_entity_pixels}, berries={berry_pixels}, recovery={recovery_pixels}, "
            f"inventoryFull={inventory_full_pixels}, damage={damage_pixels}, colorBuckets={len(quantized_colors)})"
        )
    if expected_entities and (nia_entity_pixels < 40 or mossling_entity_pixels < 20):
        raise PlayFailure(
            "Caxecraft actor pilot did not present both reviewed entity-atlas cells "
            f"(niaEntity={nia_entity_pixels}, mosslingEntity={mossling_entity_pixels})"
        )
    if expected_drop and berry_pixels < 20:
        raise PlayFailure(
            "Caxecraft combat pilot did not present its berry drop "
            f"(berries={berry_pixels})"
        )
    # The last frame shows a defeated enemy, so nothing may warn of an attack.
    if expected_no_warning and damage_pixels >= 20:
        raise PlayFailure(
            "Caxecraft combat pilot still warns of an attack after the enemy is defeated "
            f"(damage={damage_pixels})"
        )
    if expected_recovery and recovery_pixels < 20:
        raise PlayFailure(
            "Caxecraft recovery pilot did not present its successful semantic feedback "
            f"(recovery={recovery_pixels})"
        )
    if expected_inventory_full and inventory_full_pixels < 20:
        raise PlayFailure(
            "Caxecraft full-inventory pilot did not present its capacity warning "
            f"(inventoryFull={inventory_full_pixels})"
        )
    return width, height


def validate_campaign_screenshot(path: Path, *, platform_name: str) -> tuple[int, int]:
    """Prove that the campaign screen produced one live native framebuffer.

    Piloscript owns the selected level and screen state. This host boundary only
    rejects a missing, transparent, or effectively blank image. It does not make
    campaign content depend on fixed rectangles, colors, text, or route layout.
    """
    width, height, pixels = decode_rgba_png(path, "campaign selection")
    expected_dimensions = {(1280, 720)}
    if platform_name == "macos":
        expected_dimensions.add((2560, 1440))
    if (width, height) not in expected_dimensions:
        raise PlayFailure(
            "Caxecraft campaign screenshot must match its logical 1280x720 window "
            f"at an admitted pixel scale, found {width}x{height}"
        )
    opaque = 0
    sampled_colors: set[bytes] = set()
    sample_step = max(1, (width * height) // 16_384)
    for pixel_index in range(width * height):
        offset = pixel_index * 4
        if pixels[offset + 3] > 0:
            opaque += 1
        if pixel_index % sample_step == 0:
            sampled_colors.add(bytes(pixels[offset : offset + 3]))
    if opaque < width * height * 9 // 10 or len(sampled_colors) < 16:
        raise PlayFailure(
            "Caxecraft campaign framebuffer is missing or effectively blank "
            f"(opaque={opaque}, sampledColors={len(sampled_colors)})"
        )
    return width, height


def signed_word(value: int) -> int:
    """Interpret one decoded 32-bit word as Haxe/C's signed `Int`."""
    return value - 0x1_0000_0000 if value >= 0x8000_0000 else value


def decode_pilot_telemetry(path: Path, expected_logical_size: tuple[int, int]) -> list[int]:
    """Read and validate the pilot-only colored record at the framebuffer edge."""
    width, height, pixels = decode_rgba_png(path, "pilot state")
    logical_width, logical_height = expected_logical_size
    if width % logical_width != 0 or height % logical_height != 0:
        raise PlayFailure(
            f"pilot telemetry framebuffer {width}x{height} is not an integer scale of "
            f"{logical_width}x{logical_height}"
        )
    scale_x = width // logical_width
    scale_y = height // logical_height
    if scale_x != scale_y or scale_x not in (1, 2):
        raise PlayFailure(f"pilot telemetry uses unsupported framebuffer scale {scale_x}x{scale_y}")
    scale = scale_x
    required_width = PILOT_TELEMETRY_WORDS * 8 * 2 * scale
    if required_width > width:
        raise PlayFailure("pilot telemetry record does not fit in the captured framebuffer")

    color_to_nibble = {color: nibble for nibble, color in enumerate(PILOT_TELEMETRY_COLORS)}
    words: list[int] = []
    sample_y = height - scale
    for word_index in range(PILOT_TELEMETRY_WORDS):
        value = 0
        for digit in range(8):
            sample_x = (word_index * 8 + digit) * 2 * scale + scale
            offset = (sample_y * width + sample_x) * 4
            color = tuple(pixels[offset : offset + 4])
            nibble = color_to_nibble.get(color)
            if nibble is None:
                raise PlayFailure(
                    f"pilot telemetry word {word_index}, digit {digit} has unknown color {color}"
                )
            value = (value << 4) | nibble
        words.append(value)

    if words[0] != PILOT_TELEMETRY_MAGIC:
        raise PlayFailure(f"pilot telemetry magic drifted: 0x{words[0]:08x}")
    if words[1] != PILOT_TELEMETRY_VERSION:
        raise PlayFailure(
            f"pilot telemetry version {words[1]} is unsupported; expected {PILOT_TELEMETRY_VERSION}"
        )
    if words[2] != PILOT_TELEMETRY_WORDS:
        raise PlayFailure(
            f"pilot telemetry declares {words[2]} words; expected {PILOT_TELEMETRY_WORDS}"
        )
    return words


def build_pilot_report(
    *,
    state_path: Path,
    review_screenshot: Path,
    pilot: str,
    platform_name: str,
    raylib_configuration: str,
    renderer: str,
    benchmark_renderer: bool,
    sanitizers: bool,
    cc: str,
    compiler_version: str,
) -> dict[str, object]:
    """Convert one validated native framebuffer record into portable JSON evidence."""
    logical_size = (960, 540) if pilot == "resize-layout" else (1280, 720)
    words = decode_pilot_telemetry(state_path, logical_size)
    script_code = signed_word(words[3])
    metadata = pilot_metadata(pilot)
    expected_code = metadata.script_code
    if script_code != expected_code:
        raise PlayFailure(f"pilot {pilot!r} emitted script code {script_code}; expected {expected_code}")
    completed_frames = signed_word(words[5])
    completed_ticks = signed_word(words[6])
    if metadata.execution == "runtime-content":
        if not 2 <= completed_frames <= metadata.frame_limit:
            raise PlayFailure(
                f"runtime pilot completed {completed_frames} frames; expected 2 through {metadata.frame_limit}"
            )
    else:
        expected_frames = metadata.frame_limit
        if completed_frames != expected_frames:
            raise PlayFailure(
                f"pilot {pilot!r} completed {completed_frames} frames; expected its bounded {expected_frames}"
            )
    if completed_ticks < 0 or completed_ticks > completed_frames:
        raise PlayFailure(
            f"pilot {pilot!r} reported impossible fixed ticks {completed_ticks}/{completed_frames}"
        )

    signed = [signed_word(value) for value in words]
    for field, value in (
        ("grounded", signed[13]),
        ("selection.hit", signed[15]),
        ("mosslingAlive", signed[30]),
    ):
        if value not in (0, 1):
            raise PlayFailure(f"pilot telemetry {field} must be zero or one, found {value}")
    if signed[22] < 0 or signed[23] < 0 or signed[24] < 0:
        raise PlayFailure("pilot telemetry edit counters cannot be negative")
    if signed[25] < 0 or signed[26] < 0:
        raise PlayFailure("pilot telemetry render counters cannot be negative")
    if not 0 <= signed[27] <= 6 or not 0 <= signed[28] < 9 or signed[29] not in (0, 1):
        raise PlayFailure("pilot telemetry gameplay carriers are outside their closed ranges")
    if not 0 <= signed[31] <= 4095:
        raise PlayFailure("pilot telemetry presentation flags contain unknown bits")
    if signed[32] < 0 or signed[33] < 0 or signed[34] < 0 or signed[35] not in (0, 1):
        raise PlayFailure("pilot telemetry terrain-cache counters are outside their closed ranges")
    if any(value < 0 for value in signed[36:40]):
        raise PlayFailure("pilot telemetry renderer timings cannot be negative")
    title_visible = bool(signed[31] & 1)
    editor_visible = bool(signed[31] & 32)
    if title_visible and editor_visible:
        raise PlayFailure("pilot telemetry cannot show the title and editor together")
    if signed[26] > 3:
        raise PlayFailure("pilot telemetry exceeded two opaque terrain batches plus one water batch")
    if (title_visible or editor_visible) and signed[26] != 0:
        raise PlayFailure("non-gameplay pilot unexpectedly submitted world terrain")
    if (title_visible or editor_visible) and (signed[32] != 0 or signed[33] != 0 or signed[34] != 0):
        raise PlayFailure("non-gameplay pilot unexpectedly prepared terrain chunks")
    # Every gameplay frame must draw both terrain layers. Water is a transparent
    # third batch only when the camera can see it; a wooded route may correctly
    # cull an off-camera stream. The aquatic pilot records actual submerged and
    # dry-after-submerged simulation states, so its final camera may face the
    # mined bank without laundering that behavior through rendering.
    if not title_visible and not editor_visible and signed[26] < 2:
        raise PlayFailure("gameplay pilot did not submit both opaque terrain batches")
    if not title_visible and not editor_visible and (signed[32] <= 0 or signed[35] != 1):
        raise PlayFailure("gameplay pilot did not submit valid terrain faces")
    if renderer == "chunk-cache":
        if not title_visible and not editor_visible and signed[34] < 16:
            raise PlayFailure("gameplay pilot did not prepare the complete terrain cache")
        if not title_visible and not editor_visible and signed[33] != 0:
            raise PlayFailure("gameplay pilot rebuilt an unchanged terrain chunk on its final steady frame")
        if pilot == "move-jump-edit" and signed[34] <= 16:
            raise PlayFailure("move-jump-edit pilot did not rebuild terrain after its successful edits")
    elif signed[33] != 0 or signed[34] != 0:
        raise PlayFailure("immediate benchmark baseline unexpectedly reported chunk rebuilds")
    if benchmark_renderer:
        if pilot != "move-jump-edit" or signed[37] != completed_frames - 2 or signed[36] <= 0:
            raise PlayFailure("renderer benchmark did not measure every post-warmup terrain frame")
    elif any(signed[index] != 0 for index in range(36, 40)):
        raise PlayFailure("ordinary pilot unexpectedly retained renderer timing instrumentation")
    if pilot != "adventure-journey":
        # Number 2 is the level that the game prepares behind the exit at the start.
        # The travel key does not use it and loads the level again as number 3.
        expected_generation = 3 if pilot == "campaign-travel" else 1
        expected_publications = 1 if pilot == "campaign-travel" else 0
        if signed[40] != expected_generation or signed[41] != expected_publications:
            raise PlayFailure(
                f"pilot {pilot!r} observed content generation/publications "
                f"{signed[40]}/{signed[41]}; expected {expected_generation}/{expected_publications}"
            )
    aquatic_gear_equipped = bool(signed[31] & 8)
    interpolation_observed = bool(signed[31] & 16)
    review_screenshot_observed = bool(signed[31] & 64)
    submersion_observed = bool(signed[31] & 128)
    water_exit_observed = bool(signed[31] & 256)
    sand_mined_observed = bool(signed[31] & 512)
    flow_rule_observed = bool(signed[31] & 1024)
    objective_change_observed = bool(signed[31] & 2048)
    if not review_screenshot_observed:
        raise PlayFailure(
            f"pilot {pilot!r} reached its final state frame, but the native "
            "Raylib FileExists check did not observe the review screenshot; "
            "inspect Raylib's SYSTEM screenshot log and executable-directory permissions"
        )
    if pilot == "editor-shell":
        if not editor_visible or title_visible:
            raise PlayFailure("editor-shell pilot did not finish on the native editor screen")
        if signed[22] != 0 or signed[23] != 1:
            raise PlayFailure(
                "editor-shell pilot expected one placement and zero removals "
                f"(removed={signed[22]}, placed={signed[23]})"
            )
        if signed[24] != 0:
            raise PlayFailure(f"editor-shell pilot recorded rejected actions (count={signed[24]})")
        if (
            signed[42] <= 0
            or signed[43] != signed[42] + 1
            or signed[44] != signed[43]
            or signed[45] != 2
            or signed[46] != 2
            or signed[47] < 2
            or signed[28] != 0
        ):
            raise PlayFailure(
                "editor-shell pilot did not prove two fresh ordinary-engine runs "
                f"(firstGeneration={signed[42]}, lastGeneration={signed[43]}, "
                f"renderedGeneration={signed[44]}, starts={signed[45]}, "
                f"stops={signed[46]}, fixedTicks={signed[47]}, "
                f"restoredHotbar={signed[28]})"
            )
        if not 1 <= signed[48] <= 3 or signed[49] != 0:
            raise PlayFailure(
                "editor-shell pilot rebuilt broad terrain after one voxel edit "
                f"(dirtyChunks={signed[48]}, fullRefreshFallbacks={signed[49]})"
            )
    elif editor_visible:
        raise PlayFailure(f"pilot {pilot!r} unexpectedly finished on the editor screen")
    elif any(signed[index] != 0 for index in range(42, 50)):
        raise PlayFailure("non-editor pilot unexpectedly reported editor Test Play lifecycle state")
    if pilot == "aquatic-gear" and not (
        submersion_observed and water_exit_observed and not aquatic_gear_equipped
    ):
        raise PlayFailure(
            "aquatic-gear pilot did not swim the Evergrove stream without a suit "
            f"(gear={aquatic_gear_equipped}, submerged={submersion_observed}, "
            f"exited={water_exit_observed})"
        )
    if pilot == "combat-drop" and signed[27] != 5:
        raise PlayFailure(
            "combat-drop pilot must lose exactly one half-heart to the warned bite "
            f"(health={signed[27]})"
        )
    if pilot == "smooth-motion" and (
        not interpolation_observed
        or completed_ticks <= 0
        or completed_ticks >= completed_frames
        or signed[8] <= 5000
        or signed[11] <= 0
        or signed[13] != 0
    ):
        raise PlayFailure(
            "smooth-motion pilot did not render a real move-and-jump state between fixed ticks "
            f"(observed={interpolation_observed}, ticks={completed_ticks}, frames={completed_frames}, "
            f"yMilli={signed[8]}, velocityYMilli={signed[11]}, grounded={signed[13]})"
        )
    if pilot == "move-jump-edit" and (
        signed[15] != 1 or signed[22] != 1 or signed[23] != 1 or signed[24] != 0
    ):
        raise PlayFailure(
            "move-jump-edit pilot did not select terrain, remove one block, and place one block "
            f"(selection={signed[15]}, removed={signed[22]}, placed={signed[23]}, rejected={signed[24]})"
        )
    raylib_lock = provision.load_lock()
    upstream = raylib_lock.get("upstream")
    if not isinstance(upstream, dict):
        raise PlayFailure("Raylib lock omitted its upstream identity")
    report: dict[str, object] = {
        "schemaVersion": 1,
        "script": {
            "id": pilot,
            "code": script_code,
            "inputHash": f"{words[4]:08x}",
        },
        "screen": {
            "title": title_visible,
            "editor": editor_visible,
        },
        "clock": {
            "fixedStepMilliseconds": 50,
            "completedFrames": completed_frames,
            "completedTicks": completed_ticks,
        },
        "player": {
            "xMilli": signed[7],
            "yMilli": signed[8],
            "zMilli": signed[9],
            "velocityXMilli": signed[10],
            "velocityYMilli": signed[11],
            "velocityZMilli": signed[12],
            "grounded": signed[13] == 1,
        },
        "world": {
            "stateHash": f"{words[14]:08x}",
            "selection": {
                "hit": signed[15] == 1,
                "cell": [signed[16], signed[17], signed[18]],
                "previous": [signed[19], signed[20], signed[21]],
            },
            "edits": {
                "removed": signed[22],
                "placed": signed[23],
                "rejected": signed[24],
            },
        },
        "render": {
            "visibleBlocks": signed[25],
            "terrainDrawCalls": signed[26],
            "title": title_visible,
            "paused": bool(signed[31] & 2),
            "cursorCaptured": bool(signed[31] & 4),
            "interpolationObserved": interpolation_observed,
            "visibleTerrainFaces": signed[32],
            "rebuiltTerrainChunks": signed[33],
            "totalRebuiltTerrainChunks": signed[34],
            "terrainCacheValid": signed[35] == 1,
            "editorTerrainPatchDirtyChunks": signed[48],
            "editorTerrainPatchFallbacks": signed[49],
            "implementation": renderer,
        },
        "gameplay": {
            "health": signed[27],
            "hotbarSlot": signed[28],
            "dialogueVisible": signed[29] == 1,
            "mosslingAlive": signed[30] == 1,
            "aquaticGearEquipped": aquatic_gear_equipped,
            "submersionObserved": submersion_observed,
            "waterExitObserved": water_exit_observed,
            "sandMinedObserved": sand_mined_observed,
            "flowRuleObserved": flow_rule_observed,
            "objectiveChangeObserved": objective_change_observed,
        },
        "content": {
            "generation": signed[40],
            "publications": signed[41],
        },
        "editorTestPlay": {
            "firstGeneration": signed[42],
            "lastGeneration": signed[43],
            "renderedGeneration": signed[44],
            "starts": signed[45],
            "stops": signed[46],
            "fixedTicks": signed[47],
        },
        "termination": {"reason": "script-complete", "exitCode": 0},
        "native": {
            "platform": platform_name,
            "compiler": {"command": Path(cc).name, "version": compiler_version},
            "sanitizers": ["address", "undefined"] if sanitizers else [],
            "raylib": {
                "release": upstream.get("release"),
                "commit": upstream.get("commit"),
                "configuration": raylib_configuration,
            },
        },
        "evidence": {
            "reviewScreenshot": review_screenshot.name,
            "nativeObservedReviewScreenshot": review_screenshot_observed,
        },
    }
    if benchmark_renderer:
        report["benchmarkSample"] = {
            "terrainMicroseconds": signed[36],
            "measuredFrames": signed[37],
            "updateMicroseconds": signed[38],
            "preparationMicroseconds": signed[39],
        }
    return report


def validate_presented_screenshot(
    path: Path,
    *,
    platform_name: str,
    expected_drop: bool = False,
    expected_no_warning: bool = False,
    expected_recovery: bool = False,
    expected_inventory_full: bool = False,
    expected_entities: bool = False,
    expected_open_sky: bool = True,
    expected_green_terrain: bool = True,
) -> tuple[int, int]:
    """Require a real, nonblank frame with only caller-owned scene assumptions."""

    return validate_smoke_screenshot(
        path,
        platform_name=platform_name,
        expected_title=False,
        expected_drop=expected_drop,
        expected_no_warning=expected_no_warning,
        expected_recovery=expected_recovery,
        expected_inventory_full=expected_inventory_full,
        expected_entities=expected_entities,
        expected_open_sky=expected_open_sky,
        expected_green_terrain=expected_green_terrain,
    )


def validate_editor_screenshot(path: Path, *, platform_name: str) -> tuple[int, int]:
    """Prove that Build drew its controls and the active 3D world.

    This is a structural framebuffer check, not a pixel golden. It admits small
    driver and font-rendering differences while still rejecting a blank frame,
    a gameplay frame, a flat placeholder canvas, or an editor missing one of
    its direct-editing regions. The pilot paints and selects one real air cell.
    Broad color counts prove that the perspective view contains sky, authored
    terrain, and the box of the next block without prescribing map geometry. The
    button colors prove that the top row, the workbench, and the chosen tool are
    visible. Faster tests own the exact places and the exact edit semantics.
    """
    width, height, pixels = decode_rgba_png(path, "editor")
    logical_width, logical_height = 1280, 720
    expected_dimensions = {(logical_width, logical_height)}
    if platform_name == "macos":
        expected_dimensions.add((logical_width * 2, logical_height * 2))
    if (width, height) not in expected_dimensions:
        raise PlayFailure(
            "Caxecraft editor screenshot must match its logical 1280x720 window "
            f"at an admitted pixel scale, found {width}x{height}"
        )
    scale = width // logical_width

    def region_evidence(left: int, top: int, right: int, bottom: int) -> tuple[int, int]:
        changed = 0
        colors: set[int] = set()
        for row in range(top * scale, bottom * scale):
            row_at = row * width * 4
            for column in range(left * scale, right * scale):
                at = row_at + column * 4
                red, green, blue = pixels[at : at + 3]
                colors.add((red >> 4) << 8 | (green >> 4) << 4 | (blue >> 4))
                if abs(red - 12) + abs(green - 28) + abs(blue - 36) > 24:
                    changed += 1
        return changed, len(colors)

    top_row = region_evidence(18, 18, 1262, 80)
    workbench = region_evidence(0, 588, 1280, 720)
    canvas = region_evidence(16, 170, 1264, 580)
    evidence = (
        ("top-row", top_row, 20_000 * scale * scale, 5),
        ("workbench", workbench, 60_000 * scale * scale, 5),
        ("canvas", canvas, 100_000 * scale * scale, 3),
    )
    failures = [
        f"{label}=changed:{changed},colors:{colors}"
        for label, (changed, colors), threshold, minimum_colors in evidence
        if changed < threshold or colors < minimum_colors
    ]
    canvas_colors = {
        # Orbit frames the selected actor closely, so terrain owns most of the
        # viewport. This still requires a broad, exact sky region.
        "sky": ((126, 190, 201), 20_000),
        # The light line of the box round the place for a new block.
        "block-box": ((255, 243, 208), 400),
    }
    for label, (expected, minimum) in canvas_colors.items():
        matching = 0
        for row in range(170 * scale, 580 * scale):
            row_at = row * width * 4
            for column in range(16 * scale, 1264 * scale):
                at = row_at + column * 4
                if tuple(pixels[at : at + 3]) == expected:
                    matching += 1
        if matching < minimum * scale * scale:
            failures.append(
                f"3d-{label}=pixels:{matching},minimum:{minimum * scale * scale}"
            )
    # Build now borrows the ordinary terrain atlases. Broad green/warm pixels
    # prove that authored terrain is visible, while quantized color variety
    # distinguishes textured faces from the former flat overview rectangles.
    terrain_pixels = 0
    terrain_color_buckets: set[int] = set()
    for row in range(170 * scale, 580 * scale):
        row_at = row * width * 4
        for column in range(16 * scale, 1264 * scale):
            at = row_at + column * 4
            red, green, blue = pixels[at : at + 3]
            green_terrain = green > red * 0.9 and green > blue * 1.2 and green > 50
            warm_terrain = red > 80 and green > 60 and red > blue * 1.4 and green > blue * 1.2
            if green_terrain or warm_terrain:
                terrain_pixels += 1
                terrain_color_buckets.add(
                    (red >> 4) << 8 | (green >> 4) << 4 | (blue >> 4)
                )
    minimum_terrain_pixels = 5_000 * scale * scale
    minimum_terrain_buckets = 24
    if (
        terrain_pixels < minimum_terrain_pixels
        or len(terrain_color_buckets) < minimum_terrain_buckets
    ):
        failures.append(
            "3d-atlas-terrain="
            f"pixels:{terrain_pixels},minimum:{minimum_terrain_pixels},"
            f"colorBuckets:{len(terrain_color_buckets)},minimumBuckets:{minimum_terrain_buckets}"
        )
    # The deterministic editor pilot selects one shipped actor, then Orbit keeps
    # that actor near the viewport center. Its atlas cell contributes compact
    # red-dominant pixels. Exclude the exact orange selection-wire color so an
    # empty gizmo cannot imitate authored art.
    actor_pixels = 0
    for row in range(260 * scale, 460 * scale):
        row_at = row * width * 4
        for column in range(540 * scale, 740 * scale):
            at = row_at + column * 4
            red, green, blue = pixels[at : at + 3]
            if (
                (red, green, blue) != (255, 132, 47)
                and red > 60
                and red > green * 1.25
                and red > blue * 1.2
            ):
                actor_pixels += 1
    minimum_actor_pixels = 40 * scale * scale
    if actor_pixels < minimum_actor_pixels:
        failures.append(
            f"3d-authored-object-art=pixels:{actor_pixels},minimum:{minimum_actor_pixels}"
        )
    # Trigger volumes stay precise wire overlays in Build. A broad magenta
    # surface here means one volume obscures the world as opaque geometry.
    opaque_volume_pixels = 0
    for row in range(152 * scale, 541 * scale):
        row_at = row * width * 4
        for column in range(44 * scale, 974 * scale):
            at = row_at + column * 4
            red, green, blue = pixels[at : at + 3]
            if red > 160 and blue > 180 and red > green * 1.3 and blue > green * 1.4:
                opaque_volume_pixels += 1
    maximum_volume_pixels = 2_000 * scale * scale
    if opaque_volume_pixels > maximum_volume_pixels:
        failures.append(
            f"3d-opaque-trigger-volume=pixels:{opaque_volume_pixels},maximum:{maximum_volume_pixels}"
        )
    # Exact face colors from `EditorPalette`: Play is green, and the chosen Blocks
    # tool is yellow. The places come from `EditorLayout` for a 1280x720 window.
    for label, expected, (left, top, right, bottom) in (
        ("play-button", (95, 214, 138), (1082, 18, 1262, 80)),
        ("chosen-blocks", (255, 214, 90), (488, 603, 646, 707)),
    ):
        matching = 0
        for row in range(top * scale, bottom * scale):
            row_at = row * width * 4
            for column in range(left * scale, right * scale):
                at = row_at + column * 4
                if tuple(pixels[at : at + 3]) == expected:
                    matching += 1
        if matching < 2_000 * scale * scale:
            failures.append(f"{label}=pixels:{matching},minimum:{2_000 * scale * scale}")
    if failures:
        raise PlayFailure(
            "Caxecraft editor framebuffer is blank or missing a working region "
            f"({'; '.join(failures)})"
        )
    return width, height


def validate_editor_environment_screenshot(path: Path, *, platform_name: str) -> tuple[int, int]:
    """Prove the native editor presented its complete modal over the workspace.

    Exact environment changes are owned by the renderer-independent editor
    probe. This broad framebuffer check proves that the native route presents
    a substantial, varied two-column panel and a visible device focus ring.
    In the label columns, require light strokes on a mostly dark surface.
    A pale default panel once passed the variety check with unreadable labels.
    """
    width, height, pixels = decode_rgba_png(path, "editor environment")
    logical_width, logical_height = 1280, 720
    expected_dimensions = {(logical_width, logical_height)}
    if platform_name == "macos":
        expected_dimensions.add((logical_width * 2, logical_height * 2))
    if (width, height) not in expected_dimensions:
        raise PlayFailure(
            "Caxecraft editor environment screenshot must match its logical "
            f"1280x720 window at an admitted pixel scale, found {width}x{height}"
        )
    scale = width // logical_width
    panel_changed = 0
    panel_colors: set[int] = set()
    focus_pixels = 0
    lettering = [0, 0]
    backing = [0, 0]
    for row in range(100 * scale, 660 * scale):
        row_at = row * width * 4
        for column in range(230 * scale, 1050 * scale):
            at = row_at + column * 4
            red, green, blue = pixels[at : at + 3]
            panel_colors.add((red >> 4) << 8 | (green >> 4) << 4 | (blue >> 4))
            if abs(red - 12) + abs(green - 28) + abs(blue - 36) > 24:
                panel_changed += 1
            if (red, green, blue) == (255, 132, 47):
                focus_pixels += 1
            # Stay clear of number buttons, the sky preview and the final Done row.
            if 130 * scale <= row < 565 * scale:
                side = 0 if column < 640 * scale else 1
                start = (230 if side == 0 else 650) * scale
                if start <= column < start + 180 * scale:
                    if min(red, green, blue) > 160:
                        lettering[side] += 1
                    elif max(red, green, blue) < 100:
                        backing[side] += 1
    minimum_changed = 80_000 * scale * scale
    minimum_focus = 100 * scale * scale
    if panel_changed < minimum_changed or len(panel_colors) < 8 or focus_pixels < minimum_focus:
        raise PlayFailure(
            "Caxecraft editor environment panel is blank, incomplete, or missing focus "
            f"(changed:{panel_changed}, colors:{len(panel_colors)}, focus:{focus_pixels})"
        )
    if min(lettering) < 120 * scale * scale or min(backing) < 50_000 * scale * scale:
        raise PlayFailure(
            "Environment labels need light letters on dark surfaces in both columns "
            f"(letters:{lettering}, backing:{backing})"
        )
    return width, height


def validate_editor_asset_browser_screenshot(path: Path, *, platform_name: str) -> tuple[int, int]:
    """Prove the searched asset browser is visible, focused, and icon-backed."""

    width, height, pixels = decode_rgba_png(path, "editor asset browser")
    logical_width, logical_height = 1280, 720
    expected_dimensions = {(logical_width, logical_height)}
    if platform_name == "macos":
        expected_dimensions.add((logical_width * 2, logical_height * 2))
    if (width, height) not in expected_dimensions:
        raise PlayFailure(
            "Caxecraft editor asset-browser screenshot must match its logical "
            f"1280x720 window at an admitted pixel scale, found {width}x{height}"
        )
    scale = width // logical_width
    panel_changed = 0
    panel_colors: set[int] = set()
    thumbnail_colors: dict[int, int] = {}
    focus_pixels = 0
    for row in range(50 * scale, 670 * scale):
        row_at = row * width * 4
        for column in range(200 * scale, 1080 * scale):
            at = row_at + column * 4
            red, green, blue = pixels[at : at + 3]
            panel_colors.add((red >> 4) << 8 | (green >> 4) << 4 | (blue >> 4))
            if abs(red - 12) + abs(green - 28) + abs(blue - 36) > 24:
                panel_changed += 1
            # Inspect the first result's thumbnail, away from text and focus borders.
            # Atlas art owns its palette; a flat category mark is not texture evidence.
            if 204 * scale <= row < 238 * scale and 236 * scale <= column < 270 * scale:
                color = red << 16 | green << 8 | blue
                thumbnail_colors[color] = thumbnail_colors.get(color, 0) + 1
            if (red, green, blue) == (255, 132, 47):
                focus_pixels += 1
    minimum_changed = 150_000 * scale * scale
    thumbnail_detail_pixels = sum(thumbnail_colors.values()) - max(thumbnail_colors.values(), default=0)
    minimum_icon = 400 * scale * scale
    minimum_focus = 100 * scale * scale
    if (
        panel_changed < minimum_changed
        or len(panel_colors) < 8
        or len(thumbnail_colors) < 8
        or thumbnail_detail_pixels < minimum_icon
        or focus_pixels < minimum_focus
    ):
        raise PlayFailure(
            "Caxecraft editor asset browser is blank, unfocused, or missing its textured thumbnail "
            f"(changed:{panel_changed}, colors:{len(panel_colors)}, "
            f"icon-detail:{thumbnail_detail_pixels}, icon-colors:{len(thumbnail_colors)}, focus:{focus_pixels})"
        )
    return width, height


def is_text_color(pixel: tuple[int, int, int], color: tuple[int, int, int]) -> bool:
    """Tell whether one pixel is the solid middle of a letter in this color.

    The game font has smooth edges, so few pixels hold the exact color. Eight
    steps of difference in each channel still belong to the letter. Neighboring
    editor colors are much farther away than that.
    """
    return all(abs(found - wanted) <= 8 for found, wanted in zip(pixel, color))


def validate_editor_text_screenshot(path: Path, *, platform_name: str) -> tuple[int, int]:
    """Prove native Text kept complete invalid source visible for repair.

    Renderer-independent probes own exact source edits and atomic rejection.
    This broad visual check requires a substantial source panel, many readable
    row marks, CaxeFlow syntax families, and the stable invalid-state color. It
    does not inspect localized glyph shapes or duplicate parser expectations.
    """

    width, height, pixels = decode_rgba_png(path, "editor Text workspace")
    logical_width, logical_height = 1280, 720
    expected_dimensions = {(logical_width, logical_height)}
    if platform_name == "macos":
        expected_dimensions.add((logical_width * 2, logical_height * 2))
    if (width, height) not in expected_dimensions:
        raise PlayFailure(
            "Caxecraft editor Text screenshot must match its logical "
            f"1280x720 window at an admitted pixel scale, found {width}x{height}"
        )
    scale = width // logical_width
    panel_changed = 0
    panel_colors: set[int] = set()
    row_mark_pixels = 0
    rule_pixels = 0
    condition_pixels = 0
    action_pixels = 0
    invalid_pixels = 0
    for row in range(24 * scale, 696 * scale):
        row_at = row * width * 4
        for column in range(24 * scale, 1256 * scale):
            at = row_at + column * 4
            red, green, blue = pixels[at : at + 3]
            panel_colors.add((red >> 4) << 8 | (green >> 4) << 4 | (blue >> 4))
            if abs(red - 12) + abs(green - 28) + abs(blue - 36) > 24:
                panel_changed += 1
            if is_text_color((red, green, blue), (100, 143, 151)):
                row_mark_pixels += 1
            elif is_text_color((red, green, blue), (210, 105, 230)):
                rule_pixels += 1
            elif is_text_color((red, green, blue), (84, 191, 205)):
                condition_pixels += 1
            elif is_text_color((red, green, blue), (111, 174, 91)):
                action_pixels += 1
            elif is_text_color((red, green, blue), (255, 154, 112)) or is_text_color((red, green, blue), (255, 190, 132)):
                invalid_pixels += 1
    minimum_changed = 180_000 * scale * scale
    minimum_rows = 80 * scale * scale
    minimum_syntax = 12 * scale * scale
    minimum_invalid = 30 * scale * scale
    if (
        panel_changed < minimum_changed
        or len(panel_colors) < 10
        or row_mark_pixels < minimum_rows
        or rule_pixels < minimum_syntax
        or condition_pixels < minimum_syntax
        or action_pixels < minimum_syntax
        or invalid_pixels < minimum_invalid
    ):
        raise PlayFailure(
            "Caxecraft Text workspace is blank, incomplete, or missing repair evidence "
            f"(changed:{panel_changed}, colors:{len(panel_colors)}, rows:{row_mark_pixels}, "
            f"rules:{rule_pixels}, conditions:{condition_pixels}, actions:{action_pixels}, "
            f"invalid:{invalid_pixels})"
        )
    return width, height


def validate_editor_flow_screenshot(path: Path, *, platform_name: str) -> tuple[int, int]:
    """Prove the native editor presented a usable CaxeFlow card library.

    Renderer-independent probes own exact card values and edits. This visual
    check instead requires the large modal, both readable columns, and the
    stable green action-family stripe on many separate rows. It deliberately
    ignores localized glyph pixels and exact card wording.
    """
    width, height, pixels = decode_rgba_png(path, "editor CaxeFlow cards")
    logical_width, logical_height = 1280, 720
    expected_dimensions = {(logical_width, logical_height)}
    if platform_name == "macos":
        expected_dimensions.add((logical_width * 2, logical_height * 2))
    if (width, height) not in expected_dimensions:
        raise PlayFailure(
            "Caxecraft editor CaxeFlow screenshot must match its logical "
            f"1280x720 window at an admitted pixel scale, found {width}x{height}"
        )
    scale = width // logical_width
    panel_changed = 0
    panel_colors: set[int] = set()
    label_evidence = 0
    help_evidence = 0
    stripe_rows = 0
    # Each raised card occupies 32 pixels with a six-pixel gap.
    for logical_row in range(15):
        stripe_pixels = 0
        row_top = 94 + logical_row * 38
        for row in range(row_top * scale, (row_top + 21) * scale):
            row_at = row * width * 4
            for column in range(125 * scale, 129 * scale):
                at = row_at + column * 4
                if tuple(pixels[at : at + 3]) == (111, 174, 91):
                    stripe_pixels += 1
        if stripe_pixels >= 60 * scale * scale:
            stripe_rows += 1
    for row in range(40 * scale, 680 * scale):
        row_at = row * width * 4
        for column in range(110 * scale, 1170 * scale):
            at = row_at + column * 4
            red, green, blue = pixels[at : at + 3]
            panel_colors.add((red >> 4) << 8 | (green >> 4) << 4 | (blue >> 4))
            if abs(red - 12) + abs(green - 28) + abs(blue - 36) > 24:
                panel_changed += 1
            bright = red + green + blue > 300
            if bright and 132 * scale <= column < 575 * scale:
                label_evidence += 1
            if bright and 604 * scale <= column < 1148 * scale and 92 * scale <= row < 660 * scale:
                help_evidence += 1
    minimum_changed = 120_000 * scale * scale
    minimum_column_evidence = 1_000 * scale * scale
    if (
        panel_changed < minimum_changed
        or len(panel_colors) < 8
        or stripe_rows < 12
        or label_evidence < minimum_column_evidence
        or help_evidence < minimum_column_evidence
    ):
        raise PlayFailure(
            "Caxecraft CaxeFlow card library is blank, incomplete, or missing usable rows "
            f"(changed:{panel_changed}, colors:{len(panel_colors)}, stripes:{stripe_rows}, "
            f"labels:{label_evidence}, help:{help_evidence})"
        )
    return width, height


def host_platform() -> str:
    value = PLATFORM_NAMES.get(platform.system())
    if value is None:
        raise PlayFailure(f"Caxecraft does not yet know how to link on {platform.system()!r}")
    return value


@contextmanager
def reported_phase(label: str, *, owner: str = "caxecraft") -> Iterator[None]:
    """Print how long one step of the renderer comparison took.

    The hosted comparison has a 30-minute limit. These lines show which step
    used the time between two pilot or coverage messages. No check reads them.
    """
    started = time.monotonic()
    yield
    print(f"{owner}: {label} took {time.monotonic() - started:.1f}s", flush=True)


def tool_version(executable: str) -> str:
    result = run([executable, "--version"], cwd=ROOT, timeout=30, label=f"{executable} identity")
    for line in result.stdout.splitlines():
        if line.strip():
            return line.strip()
    raise PlayFailure(f"{executable} did not report a version")


def resolved_executable(command: str, label: str) -> Path:
    """Resolve one invoked tool to the real executable whose bytes affect output."""

    candidate = Path(command)
    located = candidate if candidate.parent != Path(".") else Path(shutil.which(command) or "")
    if not str(located) or not located.exists():
        raise PlayFailure(f"{label} executable is unavailable: {command}")
    resolved = located.resolve()
    if resolved.is_symlink() or not resolved.is_file():
        raise PlayFailure(f"{label} executable is not a regular file: {resolved}")
    return resolved


def tool_identity(name: str, command: str, *, report_version: bool) -> dict[str, object]:
    """Capture tool bytes/version without asking that tool to compile anything."""

    executable = resolved_executable(command, name)
    identity: dict[str, object] = {
        "name": name,
        "command": command,
        "path": str(executable),
        "bytes": executable.stat().st_size,
        "sha256": sha256_file(executable),
    }
    if report_version:
        identity["version"] = tool_version(command)
    return identity


def haxe_install_inputs() -> list[InputPath]:
    """Name the pinned Haxe compiler and standard library without running them.

    ``HAXE_STD_PATH`` is ignored on purpose. The Haxe shim and the direct client
    both replace it with the library of the pinned installation, so hashing the
    caller's value would check files that the compile never reads.
    """

    installation = pinned_haxe_installation()
    return [
        InputPath("haxe/compiler", installation.compiler),
        InputPath("haxe/std", installation.standard_library),
    ]


def haxe_working_folder_inputs() -> list[InputPath]:
    """Name Haxe modules that lie in the folder in which Haxe runs.

    Haxe looks for a module in its working folder after all class paths, so a
    file such as ``examples/caxecraft/tool/Extra.hx`` is reachable although no
    class path names it. There is none today. ``src`` has its own input, and no
    package path in the game or compiler names the other skipped folders.

    A ``.haxerc`` here would select another Haxe version and other libraries.
    That is never intended, so it stops the build.
    """

    if (CASE / ".haxerc").exists():
        raise PlayFailure(f"remove {CASE / '.haxerc'}: the game uses the repository's Haxe version")
    inputs: list[InputPath] = []
    for entry in sorted(CASE.iterdir()):
        if entry.name in ("src", "test", "tools", "_build", "__pycache__"):
            continue
        modules = [entry] if entry.suffix == ".hx" else entry.rglob("*.hx") if entry.is_dir() else []
        inputs.extend(
            InputPath(f"repo/caxecraft/cwd/{module.relative_to(CASE).as_posix()}", module)
            for module in modules
        )
    return inputs


def source_tooling_inputs() -> list[InputPath]:
    """List repository-owned build scripts without admitting interpreter caches.

    Python's ``__pycache__`` files describe one local interpreter run, not the
    source that builds Caxecraft. Hashing whole tooling directories would make
    those disposable files invalidate an otherwise identical build. Listing
    the reviewed source and patch inputs keeps additions visible while leaving
    Python's local bytecode cache outside the semantic request.
    """

    inputs: list[InputPath] = []
    for logical_root, directory in (
        ("repo/caxecraft/tooling", CASE),
        ("repo/raylib-tooling", ROOT / "scripts/raylib"),
        ("repo/raygui-tooling", ROOT / "scripts/raygui"),
    ):
        for source in sorted(directory.glob("*.py"), key=lambda path: path.name.encode("utf-8")):
            inputs.append(InputPath(f"{logical_root}/{source.name}", source))
    inputs.append(InputPath("repo/raylib-tooling/patches", ROOT / "scripts/raylib/patches"))
    inputs.extend(
        [
            InputPath(
                "repo/raylib-tooling/provisioning-lock.json",
                ROOT / "docs/specs/raylib-provisioning-lock.json",
            ),
            InputPath(
                "repo/raygui-tooling/core-binding-lock.json",
                ROOT / "docs/specs/raygui-core-binding-lock.json",
            ),
        ]
    )
    return inputs


def haxe_generation_inputs() -> list[InputPath]:
    """Name every file whose bytes can change the generated C.

    This list is the key of a finished Haxe-to-C compile, so a missing entry
    could reuse stale C. It holds what Haxe and the haxe.c macros open: the
    game source, the compiler, its standard library, runtime and licenses, the
    build files, and the pinned Haxe installation.

    Files outside this list still belong to ``play_build_inputs``. They cannot
    change the C, for these reasons:

    - the launcher scripts and ``pilot-catalog.json`` act only through the Haxe
      arguments, which ``play_generation_request`` records as values, and
      through checks that run again on every reused project;
    - ``package.json`` and its lock select the Haxe shim, whose bytes are here;
    - the Raylib and Raygui tools and the native include folder are used only
      after the C exists.
    """

    return [
        InputPath("repo/.haxerc", ROOT / ".haxerc"),
        InputPath("repo/extraParams.hxml", ROOT / "extraParams.hxml"),
        InputPath("repo/haxelib.json", ROOT / "haxelib.json"),
        InputPath("repo/haxe_libraries", ROOT / "haxe_libraries"),
        InputPath("repo/compiler/src", ROOT / "src"),
        InputPath("repo/compiler/std", ROOT / "std"),
        InputPath("repo/compiler/runtime", ROOT / "runtime/hxrt"),
        InputPath("repo/vendor/reflaxe", ROOT / "vendor/reflaxe/src"),
        # The compiler opens this policy and the license that it names by itself.
        InputPath("repo/compiler/output-policy.json", ROOT / "docs/specs/third-party-provenance.json"),
        InputPath("repo/compiler/licenses", ROOT / "LICENSES"),
        InputPath("repo/caxecraft/play.hxml", CASE / "play.hxml"),
        InputPath("repo/caxecraft/src", CASE / "src"),
        InputPath("tooling/haxeshim.js", resolved_executable(development_tool("haxe"), "Haxe shim")),
        *haxe_install_inputs(),
        *haxe_working_folder_inputs(),
    ]


def play_build_inputs(args: argparse.Namespace) -> list[InputPath]:
    """Name every source family whose bytes can change the playable build.

    Authored map, pack, and UI files are runtime inputs. The launcher copies
    their current bytes beside an already verified executable, and the Haxe
    package loader validates them after startup. They therefore stay outside
    this compile request: changing runtime data must not cause a build miss.

    The logical names form the vocabulary used by cache-miss diagnostics. This
    function is separate from hashing so focused tests can prove that compiler,
    binding, runtime, Haxe-install, and launcher inputs all participate without
    performing a full game build.
    """

    inputs = [
        *haxe_generation_inputs(),
        InputPath("repo/package-lock.json", ROOT / "package-lock.json"),
        InputPath("repo/package.json", ROOT / "package.json"),
        InputPath("repo/caxecraft/pilot-catalog.json", PILOT_CATALOG_PATH),
        InputPath("repo/caxecraft/native-include", CAXECRAFT_NATIVE_INCLUDE),
        *source_tooling_inputs(),
    ]
    if args.source is not None:
        inputs.append(InputPath("user/raylib-source", args.source.resolve()))
    if args.raygui_source is not None:
        inputs.append(InputPath("user/raygui-source", args.raygui_source.resolve()))
    if args.prebuilt_raylib_report is not None:
        inputs.append(InputPath("user/prebuilt-raylib-report", args.prebuilt_raylib_report.resolve()))
    return inputs


def haxe_module_path_inventory(source_root: Path) -> list[str]:
    """List Haxe module files whose add/remove/rename requires a fresh server.

    Haxe normally invalidates edits inside an existing module. The pinned Haxe
    preview did not reliably discard a removed or newly shadowed module when the
    classpath's module path set changed, so the owned-server identity includes
    this path-only inventory. File contents are deliberately excluded: changing
    a method body should keep the server alive and use its frontend cache.
    """

    if source_root.is_symlink() or not source_root.is_dir():
        raise PlayFailure(
            f"Haxe module inventory root must be a real directory: {source_root}"
        )
    modules: list[str] = []
    for candidate in source_root.rglob("*"):
        relative = candidate.relative_to(source_root)
        if candidate.is_symlink():
            raise PlayFailure(
                "Haxe module inventory contains a symlink: "
                + PurePosixPath(*relative.parts).as_posix()
            )
        if candidate.is_file() and candidate.suffix == ".hx":
            modules.append(PurePosixPath(*relative.parts).as_posix())
    modules.sort(key=lambda value: value.encode("utf-8"))
    return modules


def haxe_server_compatibility(
    installation: HaxeInstallation,
) -> dict[str, object]:
    """Identify infrastructure that may persist inside the Haxe server.

    Ordinary game-module bytes are intentionally absent: the owned request's
    source snapshot supplies exact changed-file invalidations without replacing
    the server, preserving reuse of unchanged modules. Their relative `.hx` paths are present because add/remove/rename
    changes need a fresh server under the pinned preview. Compiler macros,
    Reflaxe, the Haxe binary/standard library, package resolution, and base HXML
    also define the machinery interpreting a request, so changing any of them
    replaces the server before another request is sent.
    """

    inputs = (
        InputPath("repo/.haxerc", ROOT / ".haxerc"),
        InputPath("repo/extraParams.hxml", ROOT / "extraParams.hxml"),
        InputPath("repo/haxelib.json", ROOT / "haxelib.json"),
        InputPath("repo/haxe_libraries", ROOT / "haxe_libraries"),
        InputPath("repo/compiler/src", ROOT / "src"),
        InputPath("repo/compiler/std", ROOT / "std"),
        InputPath("repo/vendor/reflaxe", ROOT / "vendor/reflaxe/src"),
        InputPath("repo/caxecraft/play.hxml", CASE / "play.hxml"),
        InputPath(
            "repo/caxecraft/tooling/dev_haxe_server.py",
            CASE / "dev_haxe_server.py",
        ),
        InputPath(
            "repo/caxecraft/tooling/dev_windows_process.py",
            CASE / "dev_windows_process.py",
        ),
        InputPath("haxe/compiler", installation.compiler),
        InputPath("haxe/std", installation.standard_library),
        *haxe_working_folder_inputs(),
    )
    files = inventory_inputs(inputs)
    body: dict[str, object] = {
        "schemaVersion": 2,
        "canonicalWorktree": str(ROOT.resolve()),
        "haxeVersion": installation.version,
        "haxeModulePaths": haxe_module_path_inventory(CASE / "src"),
        "files": files,
    }
    return {**body, "sha256": canonical_digest(body)}


def haxe_game_source_snapshot(request: dict[str, object] | None = None) -> dict[str, str]:
    """Reuse build-input hashes for ordinary modules; infrastructure uses compatibility."""
    prefix = "repo/caxecraft/src/"
    records = request["files"] if request is not None else inventory_inputs([
        InputPath("repo/caxecraft/src", CASE / "src"),
    ])
    result: dict[str, str] = {}
    for record in records:
        logical = record["path"]
        if logical.startswith(prefix) and logical.endswith(".hx"):
            result[str((CASE / "src" / logical[len(prefix):]).resolve())] = record["sha256"]
    return result


def validate_haxe_source_roots(arguments: tuple[str, ...], installation: HaxeInstallation) -> None:
    """Refuse a server request whose source roots escape the hashed input closure.

    The bootstrap also admits vendored Reflaxe, already covered by compatibility.
    A new library or externally reading macro needs an explicit inventory owner;
    this boundary must not quietly promise freshness for unknown dependencies.
    """
    known = {(CASE / "src").resolve(), (ROOT / "src").resolve(),
             (ROOT / "std").resolve(), (ROOT / "std/c/_std").resolve(),
             (ROOT / "vendor/reflaxe/src").resolve(), installation.standard_library.resolve()}
    cwd = CASE
    index = 0
    while index < len(arguments):
        argument = arguments[index]
        if argument in ("--next", "--each"):
            raise PlayFailure("owned server freshness requires one compilation request")
        if argument in ("--cwd", "-C", "-cp", "--class-path", "-p"):
            index += 1
            if index >= len(arguments):
                raise PlayFailure("resolved Haxe path argument is incomplete")
            path = Path(arguments[index])
            path = (cwd / path).resolve() if not path.is_absolute() else path.resolve()
            if argument in ("--cwd", "-C"):
                cwd = path
            elif path not in known:
                raise PlayFailure(f"owned server source root has no freshness inventory: {path}")
        index += 1


def play_request_snapshot(
    args: argparse.Namespace,
    *,
    platform_name: str,
    selected_pilot: str | None,
    native_sanitizer_flags: tuple[str, ...],
) -> dict[str, object]:
    """Describe the complete source/configuration/tool request before building."""

    generator_command = "ninja" if args.generator == "Ninja" else "make"
    platform_compile_flags = hosted_content_compile_flags(platform_name)
    configuration: dict[str, object] = {
        "platform": platform_name,
        "layout": args.layout,
        "contentAuthority": "runtime-package",
        "contentHaxeDefines": list(hosted_content_haxe_defines(platform_name)),
        "raylibConfiguration": args.raylib_configuration,
        "renderer": args.renderer,
        "benchmarkRenderer": args.benchmark_renderer,
        "observeRendererInterval": getattr(args, "observe_renderer_interval", False),
        "pilot": selected_pilot,
        "optimization": args.optimization,
        "sanitizers": args.sanitizers,
        "strictFlags": list(STRICT_FLAGS),
        "platformCompileFlags": list(platform_compile_flags),
        "sanitizerFlags": list(native_sanitizer_flags),
        "authority": args.authority,
        "raylibSource": str(args.source.resolve()) if args.source is not None else None,
        "rayguiSource": str(args.raygui_source.resolve()) if args.raygui_source is not None else None,
        "raylibCacheRoot": str(args.cache_root.resolve()),
        "rayguiCacheRoot": str(args.raygui_cache_root.resolve()),
        "prebuiltRaylibCache": (
            str(args.prebuilt_raylib_cache.resolve()) if args.prebuilt_raylib_cache is not None else None
        ),
        "prebuiltRaylibBuild": (
            str(args.prebuilt_raylib_build.resolve()) if args.prebuilt_raylib_build is not None else None
        ),
        "prebuiltRaylibReport": (
            str(args.prebuilt_raylib_report.resolve()) if args.prebuilt_raylib_report is not None else None
        ),
        "runtimePolicy": "auto",
        "runtimeReport": "summary",
        "symbolReport": "summary",
        "hxml": "examples/caxecraft/play.hxml",
    }
    tools = [
        # Exact executable bytes are sufficient for reuse identity. Asking a
        # compiler for its version would itself violate the no-build path's
        # process contract before the cache decision was known.
        tool_identity("node", "node", report_version=False),
        tool_identity("c-compiler", args.cc, report_version=False),
        tool_identity("cxx-compiler", args.cxx, report_version=False),
        tool_identity("cmake", args.cmake, report_version=False),
        tool_identity("archiver", args.ar, report_version=False),
        tool_identity("generator", generator_command, report_version=False),
    ]
    environment = {
        name: os.environ[name]
        for name in (*HAXE_ENVIRONMENT_KEYS, *NATIVE_ENVIRONMENT_KEYS)
        if name in os.environ
    }
    try:
        return request_snapshot(
            configuration=configuration,
            inputs=play_build_inputs(args),
            tools=tools,
            environment=environment,
        )
    except BuildStateFailure as error:
        raise PlayFailure(str(error)) from error


def play_generation_request(
    args: argparse.Namespace,
    *,
    platform_name: str,
    selected_pilot: str | None,
) -> dict[str, object]:
    """Describe only what can change the generated C.

    ``play_request_snapshot`` describes the whole playable build. This smaller
    request leaves out the C compiler, its flags, and the foreign libraries, so
    one finished compile can be linked in several ways.
    """

    try:
        return request_snapshot(
            configuration={
                "haxeArguments": haxe_compile_arguments(
                    layout=args.layout,
                    platform_name=platform_name,
                    raylib_configuration=args.raylib_configuration,
                    pilot=selected_pilot,
                    renderer=args.renderer,
                    benchmark_renderer=args.benchmark_renderer,
                    observe_renderer_interval=args.observe_renderer_interval,
                    compiler_cache_report=args.compiler_cache_report,
                ),
            },
            inputs=haxe_generation_inputs(),
            tools=[tool_identity("node", "node", report_version=False)],
            environment={
                name: os.environ[name] for name in HAXE_ENVIRONMENT_KEYS if name in os.environ
            },
        )
    except BuildStateFailure as error:
        raise PlayFailure(str(error)) from error


def native_external_files(
    *,
    include_directory: Path,
    library: Path,
    raygui_include_directory: Path,
    raygui_library: Path,
) -> list[ExternalFile]:
    """List the exact foreign headers and static libraries used by native C."""

    files = [
        ExternalFile("raylib/library", library),
        ExternalFile("raygui/library", raygui_library),
    ]
    for family, directory in (
        ("raylib/include", include_directory),
        ("raygui/include", raygui_include_directory),
    ):
        if directory.is_symlink() or not directory.is_dir():
            raise PlayFailure(f"{family} directory is missing or a symlink: {directory}")
        for header in sorted(directory.glob("*.h"), key=lambda path: path.name.encode("utf-8")):
            files.append(ExternalFile(f"{family}/{header.name}", header))
    return files


def sanitizer_flags(executable: str, platform_name: str) -> tuple[str, ...]:
    """Return the reviewed generated-C sanitizer profile or fail closed."""
    if platform_name != "linux":
        raise PlayFailure("--sanitizers is currently supported only by the Linux GCC/Clang headless lanes")
    identity = tool_version(executable).lower()
    if "clang" not in identity and "gcc" not in identity and "free software foundation" not in identity:
        raise PlayFailure(f"--sanitizers does not recognize compiler identity {identity!r}")
    return SANITIZER_FLAGS


def hosted_content_compile_flags(platform_name: str) -> tuple[str, ...]:
    """Expose the POSIX declarations used by the Haxe-authored package reader."""

    if platform_name == "macos":
        return ("-D_POSIX_C_SOURCE=200809L", "-D_DARWIN_C_SOURCE=1")
    if platform_name == "linux":
        return ("-D_POSIX_C_SOURCE=200809L",)
    return ()


def hosted_content_haxe_defines(platform_name: str) -> tuple[str, ...]:
    """Select the admitted hosted package adapter and exact ABI carriers.

    Linux and macOS opt into the POSIX implementation. Windows deliberately
    omits that capability until it has its own typed Haxe-authored adapter, so
    haxe.c emits the closed ``UnsupportedCapability`` branch instead of POSIX C
    that cannot compile against Windows system headers.
    """

    if platform_name == "macos":
        return ("caxecraft_posix_hosted", "caxecraft_posix_darwin")
    if platform_name == "linux":
        return ("caxecraft_posix_hosted",)
    return ()


def validate_renderer_pilot(raylib_configuration: str, pilot: str | None) -> None:
    """Reject a pilot when the selected pinned backend cannot perform its action."""
    if raylib_configuration == "memory-software" and pilot == "resize-layout":
        raise PlayFailure(
            "resize-layout requires Raylib's desktop backend: pinned Raylib 6.0 "
            "PLATFORM=Memory does not implement SetWindowSize; use the desktop/Xvfb lane"
        )


def load_object(path: Path, label: str) -> dict[str, object]:
    try:
        value: object = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, UnicodeError, json.JSONDecodeError) as error:
        raise PlayFailure(f"cannot read {label}: {error}") from error
    if not isinstance(value, dict):
        raise PlayFailure(f"{label} must contain a JSON object")
    return value


def text_array(value: object, label: str) -> list[str]:
    if not isinstance(value, list) or not all(isinstance(item, str) for item in value):
        raise PlayFailure(f"{label} must be a string array")
    return list(value)


def owned_fact_names(value: object, label: str) -> list[str]:
    if not isinstance(value, list):
        raise PlayFailure(f"{label} must be an array")
    names: list[str] = []
    for index, item in enumerate(value):
        if not isinstance(item, dict) or set(item) != {"name", "ownerModulePaths"}:
            raise PlayFailure(f"{label}[{index}] must contain a name and owners")
        name = item.get("name")
        owners = item.get("ownerModulePaths")
        if not isinstance(name, str) or not name or not text_array(owners, f"{label}[{index}].ownerModulePaths"):
            raise PlayFailure(f"{label}[{index}] contains an invalid name or empty owners")
        names.append(name)
    if len(names) != len(set(names)):
        raise PlayFailure(f"{label} contains duplicate names")
    return names


def prepare_output_root(path: Path) -> Path:
    forbidden = {Path(path.anchor), ROOT.resolve(), Path.home().resolve()}
    if path in forbidden:
        raise PlayFailure(f"--output-root cannot own broad directory {path}")
    if path.exists() and (not path.is_dir() or path.is_symlink()):
        raise PlayFailure(f"--output-root must be a real directory: {path}")
    path.mkdir(parents=True, exist_ok=True)
    marker = path / OUTPUT_MARKER
    if marker.is_file() and not marker.is_symlink():
        state = load_object(marker, "Caxecraft output ownership marker")
        if state != {"kind": "caxecraft-play-output", "schemaVersion": 1}:
            raise PlayFailure(f"Caxecraft output ownership marker is invalid: {marker}")
        return path
    if any(path.iterdir()):
        raise PlayFailure(f"unowned files occupy --output-root: {path}")
    marker.write_text(
        json.dumps({"kind": "caxecraft-play-output", "schemaVersion": 1}, sort_keys=True) + "\n",
        encoding="utf-8",
    )
    return path


def validated_relative(value: str, label: str) -> PurePosixPath:
    path = PurePosixPath(value)
    if path.is_absolute() or path.as_posix() != value or any(part in ("", ".", "..") for part in path.parts):
        raise PlayFailure(f"{label} must be a normalized relative path")
    return path


def validate_terrain_observation(*, pilot: str | None, benchmark_renderer: bool,
                                 raylib_configuration: str, agent_session: bool = False) -> None:
    """Admit only the fixed benchmark or a bounded reloadable journey observer."""
    if (agent_session or raylib_configuration != "memory-software"
            or (benchmark_renderer and pilot != "move-jump-edit")
            or (not benchmark_renderer and pilot != "adventure-journey")):
        raise PlayFailure(
            "terrain observation requires memory-software and either the move-jump-edit "
            "benchmark or a bounded adventure-journey without benchmark timing"
        )


def haxe_compile_arguments(
    *,
    layout: str,
    platform_name: str,
    raylib_configuration: str,
    runtime_report: str = "summary",
    pilot: str | None = None,
    renderer: str = "chunk-cache",
    benchmark_renderer: bool = False,
    observe_renderer_interval: bool = False,
    compiler_cache_report: bool = False,
) -> list[str]:
    """Return every Haxe argument except the output folder.

    The compile and its receipt both use this one list. An option that reaches
    Haxe therefore cannot be forgotten in the reuse check. The output folder is
    absent because generated files do not contain its path.
    """

    if raylib_configuration not in RAYLIB_CONFIGURATIONS:
        raise PlayFailure(f"unknown Raylib configuration {raylib_configuration!r}")
    if runtime_report not in ("full", "summary"):
        raise PlayFailure(f"unknown runtime report detail {runtime_report!r}")
    arguments = [
        "play.hxml",
        "-D",
        "hxc_runtime_diagnostics=off",
        "-D",
        f"raylib_platform_{platform_name}",
        "-D",
        (
            "raylib_configuration_desktop"
            if raylib_configuration == "desktop"
            else "raylib_configuration_memory"
        ),
        "-D",
        f"hxc_runtime_report={runtime_report}",
        "-D",
        "reflaxe_c_phase_progress",
    ]
    if compiler_cache_report:
        arguments.extend([
            "-D", "reflaxe_c_body_function_replay_cache_report",
            "-D", "reflaxe_c_control_flow_plan_cache_report",
        ])
    for define in hosted_content_haxe_defines(platform_name):
        arguments.extend(["-D", define])
    if layout != "split":
        arguments.extend(["-D", f"hxc_project_layout={layout}"])
    if renderer == "immediate-baseline":
        arguments.extend(["-D", "caxecraft_renderer_baseline"])
    elif renderer != "chunk-cache":
        raise PlayFailure(f"unknown Caxecraft renderer {renderer!r}")
    if benchmark_renderer:
        arguments.extend(["-D", "caxecraft_render_benchmark"])
    if observe_renderer_interval:
        validate_terrain_observation(pilot=pilot, benchmark_renderer=benchmark_renderer,
                                     raylib_configuration=raylib_configuration)
        arguments.extend(["-D", "caxecraft_observe_terrain"])
    if pilot is not None:
        arguments.extend(
            ["-D", "caxecraft_pilot", "-D", pilot_metadata(pilot).haxe_define]
        )
    return arguments


def compile_haxe(
    generated: Path,
    *,
    layout: str,
    platform_name: str,
    raylib_configuration: str,
    runtime_report: str = "summary",
    pilot: str | None = None,
    renderer: str = "chunk-cache",
    benchmark_renderer: bool = False,
    observe_renderer_interval: bool = False,
    server_lease: HaxeServerLease | None = None,
    server_owner: OwnedHaxeServer | None = None,
    publish_server_lease: Callable[[HaxeServerLease], None] | None = None,
    haxe_timeout_seconds: int = 120,
    source_request_snapshot: dict[str, object] | None = None,
    compiler_log: TextIO | None = None,
    compiler_cache_report: bool = False,
) -> dict[str, object]:
    if compiler_cache_report and compiler_log is None:
        raise PlayFailure("--compiler-cache-report requires --compiler-log")
    arguments = haxe_compile_arguments(
        layout=layout,
        platform_name=platform_name,
        raylib_configuration=raylib_configuration,
        runtime_report=runtime_report,
        pilot=pilot,
        renderer=renderer,
        benchmark_renderer=benchmark_renderer,
        observe_renderer_interval=observe_renderer_interval,
        compiler_cache_report=compiler_cache_report,
    )
    arguments.extend(["--custom-target", f"c={generated}"])
    print(
        "caxecraft: Haxe-to-C compile started; current stage: Haxe frontend or server startup",
        flush=True,
    )
    if server_lease is None:
        # A fresh process ends after this compile, so evidence for a later request
        # is wasted work. Never send this define to a compile server: the compiler
        # refuses a repeated request that carries it. Without HAXE_NO_SERVER a
        # launcher could use a server.
        single_request = os.environ.get("HAXE_NO_SERVER") == "1"
        run(
            [
                development_tool("haxe"),
                "--cwd",
                str(CASE),
                *arguments,
                *(("-D", "reflaxe_c_single_request") if single_request else ()),
            ],
            cwd=ROOT,
            timeout=haxe_timeout_seconds,
            label="Caxecraft Haxe-to-C compile",
            **({"compiler_log": compiler_log} if compiler_log is not None else {}),
        )
    else:
        source_inputs = None
        compatibility_before = None
        invalidated: tuple[str, ...] = ()

        def adopt_lease(replacement: HaxeServerLease) -> None:
            nonlocal server_lease
            server_lease = replacement
            if publish_server_lease is not None:
                try:
                    publish_server_lease(replacement)
                except BaseException as failure:
                    raise _LeasePublicationFailure(replacement, failure) from failure

        if server_owner is not None and server_lease.owned:
            source_inputs = haxe_game_source_snapshot(source_request_snapshot)
            compatibility_before = haxe_server_compatibility(server_lease.connection.installation)
            if server_owner.compatibility != {
                **compatibility_before, "canonicalServerStateRoot": str(server_owner.state_root.resolve()),
            }:
                raise PlayFailure("Haxe infrastructure changed after server selection")
            replacement, invalidated = server_owner.prepare_source_request(server_lease, source_inputs)
            if replacement != server_lease:
                adopt_lease(replacement)
        resolved = resolve_haxe_arguments(arguments, locale="C")
        if source_inputs is not None:
            validate_haxe_source_roots(resolved, server_lease.connection.installation)

        attempt = 0

        def request(lease: HaxeServerLease) -> subprocess.CompletedProcess[str]:
            nonlocal attempt
            attempt += 1
            command = [
                str(lease.connection.installation.compiler),
                "--connect",
                lease.connection.endpoint,
                *(["--macro", "haxe.macro.CompilationServer.invalidateFiles("
                   + json.dumps(list(invalidated)) + ")"] if invalidated else []),
                *resolved,
            ]
            try:
                result = subprocess.run(
                    command,
                    cwd=CASE,
                    env=pinned_haxe_environment(
                        "C", lease.connection.installation
                    ),
                    check=False,
                    capture_output=True,
                    text=True,
                    timeout=haxe_timeout_seconds,
                )
            except subprocess.TimeoutExpired as error:
                retain_compiler_streams(compiler_log, command=command, cwd=CASE, timeout=haxe_timeout_seconds,
                                        result=error, attempt=attempt, lease=lease)
                suffix = compiler_timeout_suffix(
                    error.stdout,
                    error.stderr,
                    missing_status="no haxe.c phase marker; request remained in Haxe frontend or server startup",
                )
                raise PlayFailure(
                    f"Caxecraft Haxe-to-C server request could not run: {error}{suffix}"
                ) from error
            except OSError as error:
                raise PlayFailure(
                    f"Caxecraft Haxe-to-C server request could not run: {error}"
                ) from error

            retain_compiler_streams(compiler_log, command=command, cwd=CASE, timeout=haxe_timeout_seconds,
                                    result=result, attempt=attempt, lease=lease)
            return result

        result = request(server_lease)
        if (
            transport_failed(result, server_lease)
            and server_owner is not None
            and server_lease.owned
        ):
            print(
                "caxecraft: owned Haxe server transport failed; "
                "restarting it once and retrying the same request"
            )
            adopt_lease(server_owner.restart_after_transport_failure(server_lease))
            if source_inputs is not None:
                replacement, invalidated = server_owner.prepare_source_request(server_lease, source_inputs)
                if replacement != server_lease:
                    adopt_lease(replacement)
            result = request(server_lease)
        if result.returncode != 0:
            detail = compiler_process_detail(result.stdout, result.stderr)
            suffix = f"\n{detail}" if detail else ""
            raise PlayFailure(
                "Caxecraft Haxe-to-C compile failed with exit "
                f"{result.returncode}{suffix}"
            )
    manifest = validate_compiled_haxe(
        generated,
        layout=layout,
        platform_name=platform_name,
        pilot=pilot,
        renderer=renderer,
    )
    validate_content_platform_output(generated, manifest, platform_name)
    # A close failure must precede both trusted source history and publication.
    if compiler_log is not None:
        compiler_log.close()
    if server_lease is not None and server_owner is not None and server_lease.owned:
        if (haxe_game_source_snapshot() != source_inputs
                or haxe_server_compatibility(server_lease.connection.installation) != compatibility_before):
            raise PlayFailure("Haxe inputs changed during the request; generation was not published")
        server_owner.finish_source_request(server_lease, source_inputs)
    return manifest


def validate_content_platform_output(
    generated: Path,
    manifest: dict[str, object],
    platform_name: str,
) -> None:
    """Reject a generated project that selects the wrong content adapter.

    The current native package reader is POSIX-only. Linux and macOS select it
    explicitly; Windows must compile the typed `UnsupportedCapability` branch.
    This check makes the Windows compile-only lane useful: it rejects POSIX
    source or headers even though that lane does not yet link the full game.
    """

    if platform_name != "windows":
        return
    build = manifest.get("build")
    if not isinstance(build, dict):
        raise PlayFailure("generated Windows Caxecraft manifest omitted its build plan")
    source_values = text_array(
        build.get("sources"),
        "generated Windows Caxecraft sources",
    )
    manifest_text = json.dumps(manifest, ensure_ascii=False, sort_keys=True)
    if "caxecraft/content/hosted/Posix" in manifest_text:
        raise PlayFailure(
            "generated Windows Caxecraft project selected the unsupported POSIX package adapter"
        )
    sources: list[str] = []
    for index, source_value in enumerate(source_values):
        relative = validated_relative(
            source_value,
            f"generated Windows source {index}",
        )
        source = generated.joinpath(*relative.parts)
        if not source.is_file():
            raise PlayFailure(
                f"generated Windows Caxecraft source is missing: {source_value}"
            )
        sources.append(source.read_text(encoding="utf-8"))
    combined = "\n".join(sources)
    if "<unistd.h>" in combined or "openat(" in combined or "fstatat(" in combined:
        raise PlayFailure(
            "generated Windows Caxecraft sources contain POSIX package calls"
        )
    if "UnsupportedCapability" not in combined:
        raise PlayFailure(
            "generated Windows Caxecraft sources omitted the typed unsupported package capability"
        )


def validate_compiled_haxe(
    generated: Path,
    *,
    layout: str,
    platform_name: str,
    pilot: str | None,
    renderer: str,
) -> dict[str, object]:
    """Validate a complete generated project without invoking Haxe again.

    Normal play calls this immediately after compilation. The explicit
    ``--build-only`` path also uses it before native compilation, which makes
    generated-project reuse fail closed without turning a C-link iteration
    into another expensive Haxe compiler run.
    """
    manifest = load_object(generated / "hxc.manifest.json", "generated Caxecraft manifest")
    runtime_plan = load_object(generated / "hxc.runtime-plan.json", "generated Caxecraft runtime plan")
    configuration = manifest.get("configuration")
    build = manifest.get("build")
    if not isinstance(configuration, dict) or configuration.get("projectLayout") != layout:
        raise PlayFailure("generated Caxecraft manifest lost the requested project layout")
    if (
        manifest.get("compilationStatus") != "lowered-direct-value-executable"
        or not isinstance(build, dict)
        or build.get("artifact") != {"targetName": "hxc_program", "kind": "executable"}
    ):
        raise PlayFailure("generated Caxecraft manifest does not describe a direct executable")
    selected = runtime_plan.get("selectedFeatures")
    selected_ids = (
        [item.get("id") for item in selected if isinstance(item, dict)]
        if isinstance(selected, list)
        else []
    )
    selected_well_formed = isinstance(selected, list) and len(selected_ids) == len(selected)
    runtime_report_is_full = (
        runtime_plan.get("schemaVersion") == 3
        and runtime_plan.get("algorithm") == "hxc-runtime-plan-v3"
        and isinstance(runtime_plan.get("rootReasons"), list)
    )
    root_reason_summary = runtime_plan.get("rootReasons")
    runtime_report_is_summary = (
        runtime_plan.get("schemaVersion") == 1
        and runtime_plan.get("algorithm") == "hxc-runtime-plan-summary-v1"
        and runtime_plan.get("detail") == "summary"
        and runtime_plan.get("sourceSchemaVersion") == 3
        and runtime_plan.get("sourceAlgorithm") == "hxc-runtime-plan-v3"
        and isinstance(root_reason_summary, dict)
        and isinstance(root_reason_summary.get("count"), int)
        and root_reason_summary["count"] > 0
    )
    if (
        not (runtime_report_is_full or runtime_report_is_summary)
        or runtime_plan.get("status") != "analyzed-runtime-features"
        or runtime_plan.get("planPurpose") != "compiler-program"
        or runtime_plan.get("requestedPolicy") != "auto"
        or runtime_plan.get("resolvedPolicy") != "auto"
        or runtime_plan.get("policyProvenance") != "direct-define:hxc_runtime"
        or runtime_plan.get("noRuntimeProof") is not None
        or runtime_plan.get("features") != list(EXPECTED_PLAY_RUNTIME_FEATURES)
        or selected_ids != list(EXPECTED_PLAY_RUNTIME_FEATURES)
        or not selected_well_formed
    ):
        raise PlayFailure(
            "generated Caxecraft runtime plan lost its reviewed ordinary-Haxe feature closure: "
            f"features={runtime_plan.get('features')!r} selected={selected_ids!r}"
        )
    runtime_artifacts = runtime_plan.get("artifacts")
    if (
        not isinstance(runtime_artifacts, list)
        or not runtime_artifacts
        or any(
            not isinstance(path, str) or not path.startswith("runtime/")
            for path in runtime_artifacts
        )
    ):
        raise PlayFailure("generated Caxecraft runtime plan omitted its owned hxrt artifacts")
    validate_generated_playable(
        generated,
        layout=layout,
        platform_name=platform_name,
        pilot=pilot,
        renderer=renderer,
    )
    return manifest


def validate_generated_playable(
    generated: Path,
    *,
    layout: str,
    platform_name: str,
    pilot: str | None,
    renderer: str,
) -> None:
    sources = sorted(generated.glob("src/**/*.c"), key=lambda path: path.as_posix().encode("utf-8"))
    if not sources:
        raise PlayFailure("Caxecraft emitted no C sources")
    combined = "\n".join(path.read_text(encoding="utf-8") for path in sources)
    app_relative = {
        "split": "src/modules/caxecraft/app/CaxecraftApp.c",
        "package": "src/packages/caxecraft/app/package.c",
        "unity": "src/program.c",
    }.get(layout)
    if app_relative is None:
        raise PlayFailure(f"unknown generated Caxecraft layout {layout!r}")
    app_path = generated / app_relative
    if not app_path.is_file():
        raise PlayFailure(f"generated Caxecraft {layout} app source is missing: {app_relative}")
    app = app_path.read_text(encoding="utf-8")
    editor_relative = {
        "split": "src/modules/caxecraft/app/CaxecraftEditorScreen.c",
        "package": "src/packages/caxecraft/app/package.c",
        "unity": "src/program.c",
    }[layout]
    editor_path = generated / editor_relative
    if not editor_path.is_file():
        raise PlayFailure(
            f"generated Caxecraft editor source is missing: {editor_relative}"
        )
    editor = editor_path.read_text(encoding="utf-8")
    for required in (
        "BeginScissorMode(",
        "EndScissorMode(",
        "BeginMode3D(",
        "GetScreenToWorldRay(",
        "EditorSession_mutate(",
    ):
        if required not in editor:
            raise PlayFailure(
                f"generated Caxecraft editor omitted required 3D ownership call {required}"
            )
    if layout == "split":
        entry_relative = "src/modules/caxecraft/app/Main.c"
        entry_path = generated / entry_relative
        if not entry_path.is_file():
            raise PlayFailure(f"generated Caxecraft entry source is missing: {entry_relative}")
        entry = entry_path.read_text(encoding="utf-8")
        if "InitWindow(" in entry or "WindowShouldClose(" in entry:
            raise PlayFailure("generated Caxecraft Main regained native application lifetime")
        constructor = "hxc_compiler_constructor_caxecraft_app_CaxecraftApp("
        run_method = "hxc_caxecraft_app_CaxecraftApp_run("
        if entry.count(constructor) != 1 or entry.count(run_method) != 1:
            raise PlayFailure(
                "generated Caxecraft Main must construct one application and hand off to run once"
            )
        # A managed application needs compiler-owned allocation and exact-root
        # bookkeeping before and after the handoff. Line count therefore is not
        # a useful measure of whether Main has absorbed gameplay. Instead, admit
        # only the entry point and CaxecraftApp identities here; another
        # Caxecraft type would prove that application work leaked back into Main.
        application_symbols = set(
            re.findall(r"\bhxc_(?:compiler_constructor_)?caxecraft_[A-Za-z0-9_]+", entry)
        )
        allowed_application_symbols = {
            "hxc_caxecraft_app_Main_main",
            "hxc_caxecraft_app_CaxecraftApp",
            "hxc_caxecraft_app_CaxecraftApp_descriptor",
            "hxc_caxecraft_app_CaxecraftApp_run",
            "hxc_compiler_constructor_caxecraft_app_CaxecraftApp",
        }
        unexpected_application_symbols = sorted(
            application_symbols - allowed_application_symbols
        )
        if unexpected_application_symbols:
            raise PlayFailure(
                "generated Caxecraft Main absorbed application work through "
                + ", ".join(unexpected_application_symbols)
            )
        app_header_relative = "include/hxc/modules/caxecraft/app/CaxecraftApp.h"
        app_header_path = generated / app_header_relative
        if not app_header_path.is_file():
            raise PlayFailure(
                f"generated Caxecraft application header is missing: {app_header_relative}"
            )
        app_header = app_header_path.read_text(encoding="utf-8")
        direct_session = "struct hxc_caxecraft_domain_GameSession hxc_session;"
        pointer_session = "struct hxc_caxecraft_domain_GameSession *hxc_session;"
        if direct_session in app_header or pointer_session in app_header:
            raise PlayFailure(
                "CaxecraftApp must obtain GameSession from its loaded content generation"
            )
    required_app_calls = (
        "InitWindow(",
        "IsWindowReady(",
        "WindowShouldClose(",
        "BeginDrawing(",
        "BeginMode3D(",
        "DrawCube(",
        "DrawCubeWires(",
        "GameSession_actorControllerEventSnapshots(",
        "GameSession_actorControllerStateSnapshots(",
        "AvailableInteraction_nearestAvailableInteraction(",
        "GameSession_readCharacter(",
        "GameSession_authoredItemsView(",
        "PickupTarget_aimedPickup(",
        "PickupTarget_takePlaced(",
        "ItemDrop_collectAimed(",
        "GameSession_damageCharacter(",
        "GameSession_mineTerrain(",
        "GameSession_placeTerrain(",
        "GameSession_removeTerrain(",
        "GameSession_reviveLocalPlayerAt(",
        "GameSession_stepAuthoredActorControllers(",
        "GameSession_tick(",
        "GameSession_useSelectedRecovery(",
        "GameSession_view(",
        "GameSession_worldView(",
        "hxc_completedTicks",
        "WaterRenderer_draw(",
    )
    content_loader_call = "RuntimeContentGeneration_loadRuntimeContent("
    for required in (*required_app_calls, content_loader_call):
        if required not in app:
            raise PlayFailure(f"generated Caxecraft app omitted required call {required}")
    if renderer == "chunk-cache":
        if "TerrainChunkCache_prepare(" not in combined or "TerrainImmediateBaseline_drawImmediate(" in combined:
            raise PlayFailure("generated Caxecraft did not retain only the selected chunk-cache renderer")
    elif "TerrainImmediateBaseline_drawImmediate(" not in combined or "TerrainChunkCache_prepare(" in combined:
        raise PlayFailure("generated Caxecraft did not retain only the selected immediate benchmark baseline")
    loader_call = app.find(content_loader_call)
    window_call = app.find("InitWindow(")
    if loader_call < 0 or window_call < 0 or loader_call >= window_call:
        raise PlayFailure(
            "generated Caxecraft must validate and assemble its candidate session before opening Raylib"
        )
    forbidden_app_calls = [
        "BaseContentRegistry",
        "constructor_caxecraft_content_ActiveContent(",
        "FirstPlayableLevel_loadTerrain(",
        "GameSession_resetEmptyWorld(",
        "GameSession_activateAuthoredItemDuringLoad(",
        "GameSession_writeTerrainRunDuringLoad(",
        "PlayerAgent_bind(",
    ]
    forbidden_app_calls.extend(
        [
            "FirstPlayableSessionLoader_loadCandidate(",
            "FirstPlayableLevel_",
        ]
    )
    for forbidden in forbidden_app_calls:
        if forbidden in app:
            raise PlayFailure(
                f"generated Caxecraft app bypassed the typed session loader through {forbidden}"
            )
    if "hxc_updateCount" in app:
        raise PlayFailure(
            "generated Caxecraft app retained a second authoritative fixed-tick counter"
        )
    if "EntityStore_read(" in app:
        raise PlayFailure(
            "generated Caxecraft presentation bypassed GameSession.view to read mutable entity storage"
        )
    for forbidden in (
        "hxc_worldStorage",
        "hxc_authoredItemStorage",
        "WaterSimulation_",
        "World_remove(",
        "World_replace(",
        "WorldStorage_writeCode(",
        "GameSession_replaceLocalPlayer(",
        "GameSession_deactivateAuthoredItem(",
        "Mossling_start(",
        "Mossling_step(",
        "Mossling_strike(",
    ):
        if forbidden in app:
            raise PlayFailure(
                f"generated Caxecraft app bypassed typed GameSession ownership through {forbidden}"
            )
    for required in (
        "MotionInterpolation_start(",
        "MotionInterpolation_advance(",
        "MotionInterpolation_sample(",
    ):
        if required not in app:
            raise PlayFailure(
                f"generated Caxecraft app omitted presentation call {required}"
            )
    # The app asks this module what the player can use now. The module must ask the
    # session about people and about objects, not keep its own answer.
    interaction_relative = {
        "split": "src/modules/caxecraft/app/AvailableInteraction.c",
        "package": "src/packages/caxecraft/app/package.c",
        "unity": "src/program.c",
    }[layout]
    interaction_source = generated.joinpath(interaction_relative).read_text(encoding="utf-8")
    for required in (
        "GameSession_actorInteractionAvailable(",
        "GameSession_statefulObjectInteractionAvailable(",
    ):
        if required not in interaction_source:
            raise PlayFailure(
                f"generated Caxecraft interaction choice omitted required call {required}"
            )
    # Both pickup paths must ask the session to commit the item and its rule.
    pickup_source = generated.joinpath(interaction_relative.replace("AvailableInteraction.c", "PickupTarget.c")).read_text(encoding="utf-8")
    for required in (
        "GameSession_collectAuthoredAquaticEquipment(",
        "GameSession_collectAuthoredInventoryItem(",
        "GameSession_clearPathToItem(",
    ):
        if required not in pickup_source:
            raise PlayFailure(f"generated Caxecraft item pickup omitted required call {required}")
    raycast_call = app.find("VoxelRaycast_trace(")
    interpolation_call = app.find("MotionInterpolation_sample(")
    terrain_call = app.find("TerrainRenderer_draw(")
    if (
        min(raycast_call, interpolation_call, terrain_call) < 0
        or raycast_call >= interpolation_call
        or interpolation_call >= terrain_call
    ):
        raise PlayFailure(
            "generated Caxecraft must select from committed state before sampling visual motion"
        )
    motion_relative = {
        "split": "src/modules/caxecraft/app/MotionInterpolation.c",
        "package": "src/packages/caxecraft/app/package.c",
        "unity": "src/program.c",
    }[layout]
    motion_source = generated.joinpath(motion_relative).read_text(encoding="utf-8")
    for forbidden in ("goto ", "malloc(", "calloc(", "realloc(", "hxrt"):
        if forbidden in motion_source:
            raise PlayFailure(
                f"generated Caxecraft interpolation contains forbidden pattern {forbidden!r}"
            )
    session_relative = {
        "split": "src/modules/caxecraft/domain/GameSession.c",
        "package": "src/packages/caxecraft/domain/package.c",
        "unity": "src/program.c",
    }[layout]
    session_source = generated.joinpath(session_relative).read_text(encoding="utf-8")
    for required in (
        "GameSession_bindLocalPlayer(",
        "GameSession_tick(",
        "GameSession_view(",
        "GameSession_worldView(",
        "GameSession_authoredItemsView(",
        "GameSession_collectAuthoredAquaticEquipment(",
        "GameSession_mineTerrain(",
        "GameSession_placeTerrain(",
        "GameSession_receiveLocalPlayerAttack(",
        "GameSession_removeTerrain(",
        "GameSession_reviveLocalPlayerAt(",
        "GameSession_useSelectedRecovery(",
        "hxc_completedTicks",
        "hxc_tickIndex",
        "GameSession_placeInitialWaterVolume(",
        "GameSession_placeWaterSource(",
        "WaterSimulation_tick(",
        "WaterSimulation_placeInitialVolume(",
        "WaterSimulation_placeSource(",
        "Character_stepWithCollisions(",
    ):
        if required not in session_source:
            raise PlayFailure(
                f"generated Caxecraft session omitted fixed-tick call {required}"
            )
    for forbidden in (
        "GameSession_replaceLocalPlayer(",
        "GameSession_deactivateAuthoredItem(",
    ):
        if forbidden in session_source:
            raise PlayFailure(
                f"generated Caxecraft session retained broad mutation seam {forbidden}"
            )
    if not re.search(
        r"const uint8_t \*[^\n]*GameSession_worldView\([^\n]*size_t \*",
        session_source,
    ):
        raise PlayFailure(
            "generated Caxecraft world view must be a zero-copy const byte pointer plus checked length output"
        )
    if not re.search(
        r"const int32_t \*[^\n]*GameSession_authoredItemsView\([^\n]*size_t \*",
        session_source,
    ):
        raise PlayFailure(
            "generated Caxecraft authored-item view must be a zero-copy const integer pointer plus checked length output"
        )
    required_level_calls = (
        "ContentPackageStore_open(",
        "RuntimeContentGeneration_loadRuntimeContent(",
        "RuntimeLevelLoader_loadRuntimeLevel(",
        "LoadedContentGeneration_build(",
        "constructor_caxecraft_content_ActiveRuntimeContent(",
    )
    for required in required_level_calls:
        if required not in combined:
            raise PlayFailure(
                f"generated Caxecraft output omitted level assembly call {required}"
            )
    loader_relative = {
        "split": "src/modules/caxecraft/content/RuntimeLevelLoader.c",
        "package": "src/packages/caxecraft/content/package.c",
        "unity": "src/program.c",
    }[layout]
    loader_source = generated.joinpath(loader_relative).read_text(encoding="utf-8")
    for required in (
        "RuntimeLevelLoader_loadRuntimeLevel(",
        "RuntimeLevelLoader_admitRuntimeLevelInput(",
    ):
        if required not in loader_source:
            raise PlayFailure(f"native Caxecraft level loader omitted {required}")
    if platform_name in ("linux", "macos"):
        posix_relative = {
            "split": "src/modules/caxecraft/content/hosted/PosixPackageApi.c",
            "package": "src/packages/caxecraft/content/hosted/package.c",
            "unity": "src/program.c",
        }[layout]
        posix_source = generated.joinpath(posix_relative).read_text(encoding="utf-8")
        for required in ("openat(", "fstatat(", "read("):
            if required not in posix_source:
                raise PlayFailure(
                    "Haxe-authored package reader omitted typed POSIX call "
                    f"{required}"
                )
    for forbidden in ("caxecraft_package_posix_", "LoadFileData("):
        if forbidden in combined:
            raise PlayFailure(
                "native content bypassed the Haxe-authored metal package reader "
                f"through {forbidden}"
            )
    # Runtime catalogs select text and the application renderer draws it. Both
    # lookup functions must reach C, while every Raylib draw remains outside
    # their generated modules. Focused Haxe tests own catalog completeness.
    for lookup in ("UiCatalog_text(", "RuntimeLevelPresentation_message("):
        if lookup not in combined:
            raise PlayFailure(f"generated Caxecraft output omitted typed localization lookup {lookup}")
    # UiText is the one owner of the game font. A direct DrawText call would show
    # the built-in font, which has other widths than the measured text boxes.
    if "DrawText(" in combined or combined.count("DrawTextEx(") != 1 or "UiText_draw(" not in app:
        raise PlayFailure("generated Caxecraft text must use the UiText font owner for every word")
    # Pilot builds replace live keyboard and mouse sampling with a deterministic
    # in-process input provider. Requiring GetMouseDelta there would reject the
    # exact dead-code removal that makes the two providers a clean compile-time
    # choice. Normal playable builds must still prove the real input path.
    if pilot is None and "GetMouseDelta(" not in combined:
        raise PlayFailure("generated Caxecraft output omitted direct Raylib call GetMouseDelta(")
    if pilot == "resize-layout" and "SetWindowSize(" not in app:
        raise PlayFailure("generated Caxecraft resize pilot omitted direct Raylib call SetWindowSize(")
    if pilot == "secondary-locale" and "UiCatalog_nextLocale(" not in app:
        raise PlayFailure("generated Caxecraft secondary-locale pilot did not select the next validated catalog")
    # This first slice draws wire geometry only for the block under the
    # crosshair. A second call site would permit per-block fill/wire switching,
    # which previously made raylib flush thousands of tiny GPU batches before
    # the first frame could appear.
    if app.count("DrawCubeWires(") != 1:
        raise PlayFailure("generated Caxecraft app must contain exactly one selected-block wire-outline call site")
    terrain_relative = {
        "split": "src/modules/caxecraft/app/TerrainRenderer.c",
        "package": "src/packages/caxecraft/app/package.c",
        "unity": "src/program.c",
    }[layout]
    terrain_source = generated.joinpath(terrain_relative).read_text(encoding="utf-8")
    if layout == "split" and renderer == "immediate-baseline":
        baseline_path = generated / "src/modules/caxecraft/app/TerrainImmediateBaseline.c"
        if not baseline_path.is_file():
            raise PlayFailure("generated immediate renderer omitted its benchmark-only module")
        terrain_source += "\n" + baseline_path.read_text(encoding="utf-8")
    if "DrawCube(" in terrain_source:
        raise PlayFailure("generated terrain renderer regressed to one native DrawCube call per visible block")
    for required in (
        "rlSetTexture(",
        "rlBegin(",
        "rlEnd(",
        "rlNormal3f(",
        "rlColor4ub(",
        "rlTexCoord2f(",
        "rlVertex3f(",
    ):
        if required not in terrain_source:
            raise PlayFailure(f"generated terrain renderer omitted selected direct rlgl call {required}")
    # Texture selection happens outside the voxel loop. One generated rlBegin/
    # rlEnd call site belongs to the reusable per-sheet helper; `draw` invokes
    # that helper once for each of the two reviewed opaque atlases.
    if layout == "split" and (terrain_source.count("rlBegin(") != 1 or terrain_source.count("rlEnd(") != 1):
        raise PlayFailure("generated terrain renderer must retain one reusable coherent-batch helper")
    mining_relative = {
        "split": "src/modules/caxecraft/gameplay/Mining.c",
        "package": "src/packages/caxecraft/gameplay/package.c",
        "unity": "src/program.c",
    }[layout]
    mining_source = generated.joinpath(mining_relative).read_text(encoding="utf-8")
    # Start at the definition, whose line begins with the result type. A call or
    # prototype can precede it in the package and unity layouts.
    mining_definitions = [
        match.start()
        for match in re.finditer(r"hxc_caxecraft_gameplay_Mining_attempt\([^;{]*\)\s*\{", mining_source)
    ]
    mining_start = mining_definitions[-1] if mining_definitions else -1
    mining_section = mining_source[mining_start:] if mining_start >= 0 else ""
    capacity_index = mining_section.find("hxc_caxecraft_gameplay_Inventory_acceptedAmount(")
    removal_index = mining_section.find("hxc_caxecraft_domain_World_remove(")
    collection_index = mining_section.find("hxc_caxecraft_gameplay_Inventory_collectItem(")
    if (
        mining_start < 0
        or min(capacity_index, removal_index, collection_index) < 0
        or not capacity_index < removal_index < collection_index
        or ".hxc_outcome = 1" not in mining_section
        or ".hxc_outcome = 2" not in mining_section
    ):
        raise PlayFailure(
            "generated Caxecraft mining must check capacity before removal, collect after removal, and retain closed full/collected outcomes"
        )
    # The eight original image owners remain visible in the application shell.
    # Supplemental content atlases use a generic manifest-driven owner, whose
    # load/validate/unload loop appears elsewhere in the generated project.
    # Failure cleanup legitimately duplicates legacy unload call sites, so
    # ownership is checked by required presence and final ordering instead of a
    # brittle repository-wide textual quota.
    for function_name, minimum_count in (
        ("LoadTexture", 8),
        ("IsTextureValid", 8),
        ("UnloadTexture", 8),
    ):
        actual_count = app.count(f"{function_name}(")
        if actual_count < minimum_count:
            raise PlayFailure(
                f"generated Caxecraft app contains {actual_count} direct {function_name} call sites; expected at least {minimum_count}"
            )
    for function_name in ("LoadTexture", "IsTextureValid", "UnloadTexture"):
        if combined.count(f"{function_name}(") <= app.count(f"{function_name}("):
            raise PlayFailure(
                f"generated Caxecraft sources omitted the supplemental runtime-atlas {function_name} owner"
            )
    if app.rfind("UnloadTexture(") > app.rfind("CloseWindow("):
        raise PlayFailure("generated Caxecraft app unloads a legacy texture after CloseWindow")
    if not 0 <= app.rfind("UiText_unload(") < app.rfind("CloseWindow("):
        raise PlayFailure("generated Caxecraft app must release its font pictures before CloseWindow")
    draw_texture_count = combined.count("DrawTexturePro(")
    # The typed draw helpers are inline, so each caller of a helper is one site:
    # - title screen and campaign menu: panorama and wordmark, two each (4);
    # - My Worlds: panorama (1);
    # - CaxecraftAtlas: HUD glyph and hotbar frame (2);
    # - AuthoredItemRenderer: one branch for each built-in item atlas (2), shared
    #   by the hotbar and the equipped-item badge;
    # - RuntimeTextureAtlasCatalog: fitted portraits and regular cells (2);
    # - the editor's object icons (1), the wood of its workbench (1), and the picture
    #   on its Things tool (1).
    # Hotbar slots, campaign rows, and dialogue lines reuse these fixed sites.
    if draw_texture_count != 14:
        raise PlayFailure(
            f"generated Caxecraft sources contain {draw_texture_count} direct DrawTexturePro call sites; expected 14"
        )
    # A separate immediate draw for any atlas would break ordering across
    # textures. Every pass must sort before touching the depth mask.
    batch = re.search(r"\nvoid \w+_BillboardBatch_draw\([^\n]+\)\n\{(.*?)\n\}", combined, re.S)
    if combined.count("DrawBillboardRec(") != 1 or batch is None:
        raise PlayFailure("world sprites must share one typed billboard draw site")
    order = (
        "hxc_array_ref_sort(", "rlDrawRenderBatchActive(", "rlDisableDepthMask(",
        "DrawBillboardRec(", "rlDrawRenderBatchActive(", "rlEnableDepthMask(",
    )
    cursor = 0
    for operation in order:
        index = batch[1].find(operation, cursor)
        if index < 0:
            raise PlayFailure(f"missing or out-of-order sprite operation {operation}")
        cursor = index + len(operation)
    # The play view surrounds its one water pass with the wet and dry
    # portions of sprites. The editor has its own dry pass.
    calls = [m.start() for m in re.finditer(r"^\s+\w+_BillboardBatch_draw\(", app, re.M)]
    water = app.find("_WaterRenderer_draw(")
    if not any(at < water for at in calls) or not any(at > water for at in calls):
        raise PlayFailure("the water surface must separate submerged and dry sprites")
    if not 0 <= app.find("_drawStatefulObjects(") < app.find("_BillboardBatch_splitUnderwater(") < water:
        raise PlayFailure("solid props must write depth before water and sprites")
    if len(re.findall(r"^\s+\w+_BillboardBatch_draw\(", combined, re.M)) != 3 or not re.search(
        r"^\s+\w+_BillboardBatch_draw\(", editor, re.M
    ):
        raise PlayFailure("expected two play sprite passes and one editor pass")
    # Application code may call the exact compiler-selected `hxrt_*` API for
    # ordinary Haxe semantics. It must not bypass that typed ownership boundary
    # with direct allocation, and structured Haxe control flow must remain
    # structured C rather than becoming compiler-generated `goto`.
    for forbidden in (r"\bgoto\b", r"\bmalloc\s*\(", r"\bcalloc\s*\(", r"\brealloc\s*\(", r"\bfree\s*\("):
        if re.search(forbidden, combined):
            locations: list[str] = []
            for source in sources:
                for line_number, line in enumerate(source.read_text(encoding="utf-8").splitlines(), start=1):
                    if re.search(forbidden, line):
                        locations.append(f"{source.relative_to(generated)}:{line_number}: {line.strip()}")
                        if len(locations) == 8:
                            break
                if len(locations) == 8:
                    break
            raise PlayFailure(
                f"generated Caxecraft sources contain forbidden pattern {forbidden}: "
                + " | ".join(locations)
            )


def snapshot_values(*, evidence_dir: Path | None = None) -> dict[str, object]:
    from scripts.test.bounded_process import effective_timeout
    from scripts.test.snapshots import snapshot_project_root

    with snapshot_project_root("hxc-caxecraft-playable-snapshot-", None if evidence_dir is None else evidence_dir / "playable",
                               request={"layout": "split", "platform": SNAPSHOT_PLATFORM,
                                        "raylibConfiguration": "desktop", "runtimeReport": "full"}) as temporary:
        generated = Path(temporary) / "generated"
        compile_haxe(
            generated,
            layout="split",
            platform_name=SNAPSHOT_PLATFORM,
            raylib_configuration="desktop",
            runtime_report="full",
            haxe_timeout_seconds=int(effective_timeout(120)),
        )
        values: dict[str, object] = {}
        for name, format_name in PLAYABLE_SNAPSHOT_FORMATS.items():
            relative = name.removeprefix("playable/")
            path = generated / relative
            values[name] = load_object(path, f"playable snapshot {name}") if format_name == "json" else path.read_text(encoding="utf-8")
        return values


def check_snapshots() -> None:
    actual = snapshot_values()
    for name, format_name in PLAYABLE_SNAPSHOT_FORMATS.items():
        expected_path = EXPECTED / name
        if not expected_path.is_file():
            raise PlayFailure(
                "playable snapshot is missing; run "
                "`npm run snapshots:update -- --suite caxecraft-domain`"
            )
        expected: object = load_object(expected_path, f"expected {name}") if format_name == "json" else expected_path.read_text(encoding="utf-8")
        if actual[name] == expected:
            continue
        detail = "semantic JSON differs"
        if isinstance(actual[name], str) and isinstance(expected, str):
            detail = "".join(
                difflib.unified_diff(
                    expected.splitlines(keepends=True),
                    actual[name].splitlines(keepends=True),
                    fromfile=f"expected/{name}",
                    tofile=f"actual/{name}",
                    n=3,
                )
            )[:4000]
        raise PlayFailure(
            f"playable snapshot {name!r} drifted; run "
            "`npm run snapshots:update -- --suite caxecraft-domain`\n"
            f"{detail}"
        )


def raylib_cache_key(
    *,
    authority: str,
    platform_name: str,
    raylib_configuration: str,
    source: Path | None,
    cc: str,
    cxx: str,
    cmake: str,
    generator: str,
) -> str:
    lock = provision.load_lock()
    identity = {
        "schemaVersion": 1,
        "authority": authority,
        "configuration": raylib_configuration,
        "platform": platform_name,
        "source": str(source.resolve()) if source is not None else None,
        "cc": cc,
        "ccVersion": tool_version(cc),
        "cxx": cxx,
        "cxxVersion": tool_version(cxx),
        "cmake": cmake,
        "cmakeVersion": tool_version(cmake),
        "generator": generator,
        "raylibCommit": provision.PINNED_COMMIT,
        "patches": provision.patch_lock_identity(
            lock, platform_name, raylib_configuration
        ),
        # The backend and every other reviewed CMake choice are build inputs.
        # Including them prevents a lock change from reusing a native library
        # that was compiled under an older configuration.
        "cmakeDefinitions": list(
            provision.configuration_definitions(lock, platform_name, raylib_configuration)
        ),
    }
    encoded = json.dumps(identity, ensure_ascii=False, sort_keys=True, separators=(",", ":")).encode("utf-8")
    return hashlib.sha256(encoded).hexdigest()[:16]


def provision_raylib(
    *,
    authority: str,
    platform_name: str,
    raylib_configuration: str,
    source: Path | None,
    cache_root: Path,
    cc: str,
    cxx: str,
    cmake: str,
    generator: str,
    allow_network: bool,
    rebuild: bool,
) -> tuple[Path, Path]:
    lock = provision.load_lock()
    key = raylib_cache_key(
        authority=authority,
        platform_name=platform_name,
        raylib_configuration=raylib_configuration,
        source=source,
        cc=cc,
        cxx=cxx,
        cmake=cmake,
        generator=generator,
    )
    source_cache = cache_root / "source"
    build_root = cache_root / "build" / key
    state_path = build_root / "hxc-caxecraft-raylib.json"
    if rebuild and build_root.exists():
        if not state_path.is_file() or state_path.is_symlink():
            raise PlayFailure(f"cannot rebuild an unowned Raylib cache directory: {build_root}")
        state = load_object(state_path, "Caxecraft Raylib cache state")
        if state.get("schemaVersion") != 1 or state.get("raylibCommit") != provision.PINNED_COMMIT:
            raise PlayFailure(f"cannot rebuild an invalid Raylib cache directory: {build_root}")
        remove_owned_directory(build_root.parent, key, LIBRARY_CACHE_NAME)

    if state_path.is_file() and not state_path.is_symlink():
        state = load_object(state_path, "Caxecraft Raylib cache state")
        if authority == "pinned-source":
            source_root = provision.pinned_source(source_cache, lock, allow_network=False)
        else:
            if source is None:
                raise PlayFailure("offline-source authority requires --source")
            source_root = source.resolve()
            provision.verify_source(source_root, lock)
        library = provision.locate_raylib_library(build_root, platform_name)
        expected_patches = provision.patch_lock_identity(
            lock, platform_name, raylib_configuration
        )
        include_directory = (
            build_root / "hxc-patched-source/src"
            if expected_patches
            else source_root / "src"
        )
        provisioning_report = state.get("provisioningReport")
        if (
            state.get("schemaVersion") != 1
            or state.get("raylibCommit") != provision.PINNED_COMMIT
            or state.get("librarySha256") != provision.sha256_file(library)
            or not isinstance(provisioning_report, dict)
            or not include_directory.is_dir()
        ):
            raise PlayFailure("cached Raylib build does not match its verified state; use --rebuild-raylib")
        provision.verify_source_build_receipt(
            lock=lock, report=provisioning_report, authority=authority,
            platform_name=platform_name, configuration=raylib_configuration,
            effective_source_root=include_directory.parent, library_file=library,
        )
        return include_directory, library

    if build_root.exists():
        if any(build_root.iterdir()):
            raise PlayFailure(f"unowned files occupy the Raylib build cache: {build_root}")
    result = provision.build_source(
        lock=lock,
        authority=authority,
        configuration=raylib_configuration,
        platform_name=platform_name,
        cache_root=source_cache if authority == "pinned-source" else None,
        source_root=source if authority == "offline-source" else None,
        build_root=build_root,
        compiler=cc,
        cxx_compiler=cxx,
        cmake=cmake,
        generator=generator,
        allow_network=allow_network,
    )
    state = {
        "schemaVersion": 1,
        "raylibCommit": provision.PINNED_COMMIT,
        "librarySha256": provision.sha256_file(result.library_file),
        "provisioningReport": result.report,
    }
    state_path.write_text(json.dumps(state, ensure_ascii=False, indent=2, sort_keys=True) + "\n", encoding="utf-8")
    return result.include_directory, result.library_file


def provision_raygui(
    *,
    raylib_source: Path,
    source: Path | None,
    cache_root: Path,
    cc: str,
    archiver: str,
    allow_network: bool,
    rebuild: bool,
) -> tuple[Path, Path]:
    """Build or reuse the one pinned raygui implementation archive.

    Raygui is a header-only library, so merely adding its include directory is
    not enough: exactly one translation unit must define
    ``RAYGUI_IMPLEMENTATION``. The dedicated provisioner owns that unit. This
    small cache wrapper keeps interactive Caxecraft builds fast while rejecting
    an archive produced from another header, compiler, or archiver.
    """
    lock = raygui_provision.load_lock()
    if source is None:
        source_root = raygui_provision.pinned_source(cache_root / "source", lock, allow_network)
        source_authority = "pinned-source"
    else:
        source_root = raygui_provision.verify_raygui_source(source, lock)
        source_authority = "offline-source"
    raylib_source = raylib_source.resolve()
    raylib_header = raylib_source / "src/raylib.h"
    if raylib_header.is_symlink() or not raylib_header.is_file():
        raise PlayFailure(f"Raygui requires the verified Raylib header: {raylib_header}")
    identity = {
        "schemaVersion": 1,
        "authority": source_authority,
        "rayguiSourceTreeSha256": raygui_provision.PINNED_TREE[0],
        "rayguiProvisionerSha256": raygui_provision.sha256_file(ROOT / "scripts/raygui/provision.py"),
        "raylibHeaderSha256": raygui_provision.sha256_file(raylib_header),
        "compiler": cc,
        "compilerVersion": tool_version(cc),
        "archiver": raygui_provision.tool_file_identity(archiver),
    }
    encoded = json.dumps(identity, ensure_ascii=False, sort_keys=True, separators=(",", ":")).encode("utf-8")
    key = hashlib.sha256(encoded).hexdigest()[:16]
    build_root = cache_root.resolve() / "build" / key
    state_path = build_root / "hxc-caxecraft-raygui.json"
    if rebuild and build_root.exists():
        if not state_path.is_file() or state_path.is_symlink():
            raise PlayFailure(f"cannot rebuild an unowned Raygui cache directory: {build_root}")
        state = load_object(state_path, "Caxecraft Raygui cache state")
        if state.get("schemaVersion") != 1 or state.get("identity") != identity:
            raise PlayFailure(f"cannot rebuild an invalid Raygui cache directory: {build_root}")
        remove_owned_directory(build_root.parent, key, LIBRARY_CACHE_NAME)

    if state_path.is_file() and not state_path.is_symlink():
        state = load_object(state_path, "Caxecraft Raygui cache state")
        library = build_root / "libraygui.a"
        report = state.get("provisioningReport")
        output = report.get("output") if isinstance(report, dict) else None
        if (
            state.get("schemaVersion") != 1
            or state.get("identity") != identity
            or not library.is_file()
            or library.is_symlink()
            or not isinstance(output, dict)
            or output.get("librarySha256") != raygui_provision.sha256_file(library)
        ):
            raise PlayFailure("cached Raygui build does not match its verified state; use --rebuild-raygui")
        return source_root / "src", library

    if build_root.exists() and (build_root.is_symlink() or not build_root.is_dir() or any(build_root.iterdir())):
        raise PlayFailure(f"unowned files occupy the Raygui build cache: {build_root}")
    result = raygui_provision.build_static(
        source_root=source_root,
        raylib_source=raylib_source,
        build_root=build_root,
        compiler=cc,
        archiver=archiver,
    )
    state = {
        "schemaVersion": 1,
        "identity": identity,
        "provisioningReport": result.report,
    }
    state_path.write_text(json.dumps(state, ensure_ascii=False, indent=2, sort_keys=True) + "\n", encoding="utf-8")
    return result.include_directory, result.library_file


def resolve_prebuilt_raylib(
    *,
    cache_root: Path,
    build_root: Path,
    report_path: Path,
    platform_name: str,
    raylib_configuration: str,
) -> tuple[Path, Path]:
    lock = provision.load_lock()
    source_root = provision.pinned_source(cache_root.resolve(), lock, allow_network=False)
    library = provision.locate_raylib_library(build_root.resolve(), platform_name)
    integration_report = load_object(report_path, "prebuilt Raylib integration report")
    report = integration_report.get("provision")
    if not isinstance(report, dict):
        raise PlayFailure("prebuilt Raylib integration report omitted its provisioning record")
    expected_patches = provision.patch_lock_identity(
        lock, platform_name, raylib_configuration
    )
    include_directory = (
        build_root.resolve() / "hxc-patched-source/src"
        if expected_patches
        else source_root / "src"
    )
    if not include_directory.is_dir():
        raise PlayFailure(
            "prebuilt Raylib inputs do not match the pinned "
            f"{raylib_configuration} provisioning report"
        )
    provision.verify_source_build_receipt(
        lock=lock, report=report, authority="pinned-source",
        platform_name=platform_name, configuration=raylib_configuration,
        effective_source_root=include_directory.parent, library_file=library,
    )
    return include_directory, library


@dataclass(frozen=True)
class NativeCompilePlan:
    """Ordered native inputs shared by compilation and future source inspection.

    This value preserves the manifest's translation-unit and include order. It
    describes compilation only; library admission and linking remain separate.
    """

    sources: tuple[tuple[str, Path], ...]
    include_roots: tuple[IncludeRoot, ...]
    dependency_roots: tuple[DependencyRoot, ...]
    compile_flags: tuple[str, ...]


def native_compile_plan(
    generated: Path,
    manifest: dict[str, object],
    *,
    include_directory: Path,
    raygui_include_directory: Path,
    platform_name: str,
    optimization: str,
    native_sanitizer_flags: tuple[str, ...],
    observe_renderer_interval: bool = False,
) -> NativeCompilePlan:
    """Validate generated inputs and preserve the exact native compilation recipe.

    Only opted-in correctness builds add the observer source and forced header.
    No compiler is invoked and no static terrain-coverage claim is made here.
    """

    build = manifest.get("build")
    if not isinstance(build, dict):
        raise PlayFailure("generated Caxecraft manifest omitted its build plan")
    source_values = text_array(build.get("sources"), "generated Caxecraft sources")
    include_values = text_array(
        build.get("includeDirectories"),
        "generated Caxecraft include directories",
    )
    generated_include_directories: list[Path] = []
    for index, include_value in enumerate(include_values):
        relative = validated_relative(include_value, f"generated include directory {index}")
        directory = generated.joinpath(*relative.parts)
        if not directory.is_dir():
            raise PlayFailure(f"generated include directory is missing: {include_value}")
        generated_include_directories.append(directory)
    sources: list[tuple[str, Path]] = []
    for index, source_value in enumerate(source_values):
        relative = validated_relative(source_value, f"generated source {index}")
        source_path = generated.joinpath(*relative.parts)
        if not source_path.is_file():
            raise PlayFailure(f"generated source is missing: {source_value}")
        sources.append((source_value, source_path))

    include_roots = [
        *[
            IncludeRoot(f"generated-include-{index}", path)
            for index, path in enumerate(generated_include_directories)
        ],
        IncludeRoot("raylib-include", include_directory),
        IncludeRoot("raygui-include", raygui_include_directory),
        IncludeRoot("caxecraft-native-include", CAXECRAFT_NATIVE_INCLUDE),
    ]
    dependency_roots = [
        DependencyRoot("generated-project", generated),
        DependencyRoot("raylib-include", include_directory),
        DependencyRoot("raygui-include", raygui_include_directory),
        DependencyRoot("caxecraft-native-include", CAXECRAFT_NATIVE_INCLUDE),
    ]
    observer_flags: tuple[str, ...] = ()
    if observe_renderer_interval:
        # This source is an independent test oracle. Only this separate artifact
        # receives entry hooks; Raylib and ordinary timing builds keep their flags.
        observer_root = ROOT / "runtime/hxrt/test"
        include_roots.append(IncludeRoot("terrain-observer", observer_root))
        dependency_roots.append(DependencyRoot("terrain-observer", observer_root))
        sources.append(("terrain-observer/interval_observer.c", observer_root / "interval_observer.c"))
        observer_flags = ("-include", str(observer_root / "interval_observer_hooks.h"))
    return NativeCompilePlan(
        sources=tuple(sources),
        include_roots=tuple(include_roots),
        dependency_roots=tuple(dependency_roots),
        compile_flags=(
            *STRICT_FLAGS,
            *hosted_content_compile_flags(platform_name),
            f"-O{optimization}",
            *native_sanitizer_flags,
            *observer_flags,
        ),
    )


def compile_native(
    generated: Path,
    manifest: dict[str, object],
    *,
    output: Path,
    include_directory: Path,
    library: Path,
    raygui_include_directory: Path,
    raygui_library: Path,
    platform_name: str,
    raylib_configuration: str,
    cc: str,
    optimization: str,
    native_sanitizer_flags: tuple[str, ...],
    cache_root: Path,
    cache_enabled: bool,
    jobs: int,
    observe_renderer_interval: bool = False,
    retain_objects: bool = False,
) -> NativeBuildResult:
    """Build the generated project through depfile-validated object/link reuse.

    The split project already gives each source module a stable C translation
    unit. The native cache preserves that boundary: a source or dependency
    change recompiles only the affected units, while link-only inputs can reuse
    every object. ``cache_enabled=False`` runs the same depfile-aware compile
    plan in private temporary directories and publishes no reusable entries.
    """

    if platform_name == "windows":
        raise PlayFailure("the one-command Windows linker adapter is deferred; generated C remains available with --compile-only")
    plan = native_compile_plan(
        generated,
        manifest,
        include_directory=include_directory,
        raygui_include_directory=raygui_include_directory,
        platform_name=platform_name,
        optimization=optimization,
        native_sanitizer_flags=native_sanitizer_flags,
        observe_renderer_interval=observe_renderer_interval,
    )
    build = manifest.get("build")
    if not isinstance(build, dict):
        raise PlayFailure("generated Caxecraft manifest omitted its build plan")
    native_cache = NativeCache(
        cache_root,
        compiler=cc,
        compile_flags=plan.compile_flags,
        include_roots=plan.include_roots,
        dependency_roots=plan.dependency_roots,
        jobs=jobs,
        enabled=cache_enabled,
    )
    objects = native_cache.objects(plan.sources)

    lock = provision.load_lock()
    libraries, frameworks = provision.link_facts(lock, platform_name, raylib_configuration)
    manifest_libraries = owned_fact_names(build.get("libraries"), "generated Caxecraft libraries")
    manifest_frameworks = owned_fact_names(build.get("frameworks"), "generated Caxecraft frameworks")
    pinned_libraries = list(libraries)
    if "raygui" not in pinned_libraries:
        pinned_libraries.append("raygui")
    generated_system_libraries = [
        name for name in manifest_libraries if name not in pinned_libraries
    ]
    if (
        len(manifest_libraries) != len(set(manifest_libraries))
        or not set(pinned_libraries).issubset(manifest_libraries)
        or not set(generated_system_libraries).issubset(
            ADMITTED_GENERATED_SYSTEM_LIBRARIES
        )
    ):
        raise PlayFailure(
            "generated Caxecraft libraries differ from the pinned Raylib + "
            "Raygui and admitted compiler-owned system link plan"
        )
    expected_libraries = [*pinned_libraries, *generated_system_libraries]
    if len(manifest_frameworks) != len(frameworks) or set(manifest_frameworks) != set(frameworks):
        raise PlayFailure("generated Caxecraft frameworks differ from the pinned Raylib link plan")
    # Static-link order is significant: generated code needs raygui, and the
    # raygui implementation in turn needs raylib. System libraries follow both.
    arguments_after_objects = [
        *native_sanitizer_flags,
        str(raygui_library),
        str(library),
    ]
    for name in expected_libraries:
        if name not in ("raylib", "raygui"):
            arguments_after_objects.append(f"-l{name}")
    for name in frameworks:
        arguments_after_objects.extend(["-framework", name])
    link_hit = native_cache.link(
        objects,
        output=output,
        # Observer and ordinary benchmark builds retain cache-off object records
        # as dependency evidence until the variant directory is removed.
        retain_objects=observe_renderer_interval or retain_objects,
        arguments_after_objects=arguments_after_objects,
        libraries=(
            ("raygui/library", raygui_library),
            ("raylib/library", library),
        ),
    )
    object_hits = sum(1 for item in objects if item.cache_hit)
    return NativeBuildResult(
        objects=objects,
        object_hits=object_hits,
        object_misses=len(objects) - object_hits,
        link_hit=link_hit,
    )


def renderer_benchmark_binding(
    *, output_root: Path, generated: Path, executable: Path,
    request: dict[str, object], content: list[dict[str, object]],
    plan: NativeCompilePlan, native_result: NativeBuildResult,
    static_coverage: TerrainBuildCoverage | None,
) -> dict[str, object]:
    """Bind benchmark observations to the existing build and native owners.

    The caller checks the request before and after pilots. This receipt retains
    their exact schemas and native-plan operands, so the comparison can reconstruct
    the plan and recheck the selected objects without accepting arbitrary flags.
    Runtime content stays separate because it intentionally does not rebuild Haxe.
    """
    state_path = output_root / PLAY_BUILD_STATE
    decision = validate_reuse(state_path=state_path, current_request=request,
                              generated=generated, executable=executable)
    if not decision.hit:
        raise PlayFailure(f"renderer benchmark build binding failed: {decision.reason}")
    if inventory_inputs((InputPath("runtime-content", executable.parent / "content"),)) != content:
        raise PlayFailure("renderer benchmark runtime content changed during pilots")
    return {
        "schemaVersion": 1,
        "buildStateSha256": sha256_file(state_path),
        "runtimeContent": content,
        "nativeBuild": {
            "sources": [[name, str(path.resolve())] for name, path in plan.sources],
            "compileFlags": list(plan.compile_flags),
            "includeRoots": [[root.logical_name, str(root.path.resolve())] for root in plan.include_roots],
            "dependencyRoots": [[root.logical_name, str(root.path.resolve())] for root in plan.dependency_roots],
            "objects": [{"source": item.source, "key": item.key, "path": str(item.path.resolve()),
                         "sha256": item.sha256} for item in native_result.objects],
        },
        "staticCoverageReceipt": (
            {"path": static_coverage.receipt.relative_to(output_root).as_posix(),
             "sha256": static_coverage.receipt_sha256}
            if static_coverage is not None else None
        ),
    }


def terrain_native_contract(args: argparse.Namespace, *, platform_name: str,
                            source: Path, include_directory: Path, library: Path) -> NativeTerrainContract:
    """Recheck the software library's source review against its actual build recipe.

    Legacy normalized receipts need original invocation spellings. A bare tool
    name must stay bare; CMake's subsequently resolved path is not that input.
    A mismatched reconstruction fails instead of granting foreign-call admission.
    """
    from renderer_native_contract import verify_native_contract

    if args.prebuilt_raylib_build is not None:
        build = args.prebuilt_raylib_build.resolve()
        source_cache = args.prebuilt_raylib_cache.resolve()
        report = load_object(args.prebuilt_raylib_report, "Raylib integration report").get("provision")
        authority = "pinned-source"
    else:
        key = raylib_cache_key(
            authority=args.authority, platform_name=platform_name,
            raylib_configuration=args.raylib_configuration, source=args.source,
            cc=args.cc, cxx=args.cxx, cmake=args.cmake, generator=args.generator,
        )
        build = args.cache_root.resolve() / "build" / key
        source_cache = args.cache_root.resolve() / "source" if args.authority == "pinned-source" else ""
        report = load_object(build / "hxc-caxecraft-raylib.json", "Raylib cache state").get("provisioningReport")
        authority = args.authority
    if not isinstance(report, dict):
        raise PlayFailure("terrain coverage requires a trusted Raylib source-build receipt")
    replacements = None
    outputs = report.get("outputs")
    if not isinstance(outputs, dict) or "compileCommandsSha256" not in outputs:
        target = report.get("target")
        if not isinstance(target, dict):
            raise PlayFailure("legacy terrain recipe omitted original tool arguments")
        values: dict[str, Path | str] = {
            "${CACHE_ROOT}": source_cache, "${RAYLIB_SOURCE}": source,
            "${RAYLIB_BUILD}": build,
        }
        for key, placeholder, current in (
            ("compiler", "${C_COMPILER}", args.cc),
            ("cxxCompiler", "${CXX_COMPILER}", args.cxx),
            ("cmake", "${CMAKE}", args.cmake),
            ("buildTool", "${BUILD_TOOL}", "ninja" if args.generator == "Ninja" else "make"),
        ):
            identity = target.get(key)
            command = identity.get("command") if isinstance(identity, dict) else None
            if not isinstance(command, str) or not command:
                raise PlayFailure("legacy terrain recipe omitted an original tool argument")
            values[placeholder] = current if command == placeholder else command
        replacements = provision.path_replacements(values)
    return verify_native_contract(
        lock=provision.load_lock(), report=report, authority=authority,
        platform_name=platform_name, configuration=args.raylib_configuration,
        source_root=source, effective_source_root=include_directory.parent,
        build_root=build, library_file=library, original_replacements=replacements,
    )


# Terrain coverage extracts each generated C file independently (about 190
# files for the game). Spreading that work over a few processes is the largest
# saving in the hosted headless jobs, which have 4 CPUs. The cap bounds memory:
# each worker holds one parsed syntax tree at a time, which can reach a few
# hundred megabytes for the largest files, and it keeps a loaded laptop usable.
TERRAIN_COVERAGE_MAX_WORKERS = 4


def terrain_coverage_workers() -> int:
    """Return how many processes may extract terrain coverage units at once.

    Uses the CPUs this process may run on (its affinity on Linux, else the CPU
    count), capped at TERRAIN_COVERAGE_MAX_WORKERS and never below one.
    """
    try:
        available = len(os.sched_getaffinity(0))
    except (AttributeError, OSError):
        available = os.cpu_count() or 1
    return max(1, min(TERRAIN_COVERAGE_MAX_WORKERS, available))


def terrain_build_coverage(args: argparse.Namespace, *, generated: Path,
                           manifest: dict[str, object], executable: Path,
                           include_directory: Path, raygui_include_directory: Path,
                           platform_name: str, native_sanitizer_flags: tuple[str, ...],
                           native_contract: NativeTerrainContract, native_result: NativeBuildResult,
                           output_root: Path) -> TerrainBuildCoverage:
    """Inspect the exact native plan once; repeated pilot samples share its proof."""
    from renderer_build_coverage import build_terrain_coverage
    from dev_native_cache import verify_native_objects
    from scripts.test.compiler_discovery import resolve_compiler

    parser = resolve_compiler("clang")
    preprocessor = shutil.which(args.cc)
    if parser is None or preprocessor is None:
        raise PlayFailure("terrain coverage requires Clang parsing and the selected native C compiler")
    plan = native_compile_plan(
        generated, manifest, include_directory=include_directory,
        raygui_include_directory=raygui_include_directory, platform_name=platform_name,
        optimization=args.optimization, native_sanitizer_flags=native_sanitizer_flags,
        observe_renderer_interval=True,
    )
    flags = (*plan.compile_flags, *(flag for root in plan.include_roots for flag in ("-I", str(root.path))))
    with reported_phase("native object check before terrain coverage"):
        native_build_pins = verify_native_objects(
            objects=native_result.objects, sources=plan.sources, compiler=args.cc,
            compile_flags=plan.compile_flags, include_roots=plan.include_roots,
            dependency_roots=plan.dependency_roots,
        )
    return build_terrain_coverage(
        sources=plan.sources, flags=flags, compiler=Path(parser), preprocessor=Path(preprocessor),
        cwd=ROOT, manifest=generated / "hxc.manifest.json", executable=executable,
        native_contract=native_contract, native_build_pins=native_build_pins,
        evidence=output_root / f"terrain-coverage-{time.time_ns()}",
        extraction_workers=terrain_coverage_workers(),
    )


def pilot_timeout_seconds(pilot: str) -> int:
    """Return the bounded process budget for one graphical pilot run.

    Most focused pilots finish within 15 seconds. The secondary-locale pilot
    took 26.34 and 26.37 seconds in consecutive direct runs on the reference
    Mac, with no useful warm-run reduction, so it shares the 35-second budget
    used by the similarly sized runtime-content journey.
    """

    if pilot == "editor-shell":
        # This pilot draws both the editor and the real game, including full-map
        # frames that need more time in the reference memory/software renderer.
        return 90
    if pilot == "secondary-locale":
        return 35
    if pilot_metadata(pilot).execution == "runtime-content":
        # The representative Adventure journey measures about 27 seconds after
        # adding blocking dialogue.
        return 35
    return 15


def default_user_folder(platform_name: str) -> Path:
    """Return the per-user folder that keeps a player's own worlds between builds."""

    home = Path.home()
    if platform_name == "macos":
        base = home / "Library" / "Application Support"
    elif platform_name == "windows":
        base = Path(os.environ.get("APPDATA") or home / "AppData" / "Roaming")
    else:
        configured = os.environ.get("XDG_DATA_HOME", "")
        base = Path(configured) if configured.startswith("/") else home / ".local" / "share"
    return base / "Caxecraft" / "my-worlds"


def stage_user_folder(
    destination: Path,
    *,
    requested: Path | None,
    platform_name: str,
    isolated: bool,
) -> Path:
    """Select where the game keeps player-made worlds for this launch.

    Ordinary play uses the player's own folder. Pilots and agent sessions get an
    empty folder beside the executable, so an automatic run can neither read nor
    change real worlds. `--user-folder` replaces both choices and is never emptied.
    The game reads the result from one small file and never guesses a folder.
    """

    if requested is not None:
        folder = requested.expanduser().absolute()
    elif isolated:
        folder = (destination / "pilot-worlds").absolute()
        if folder.is_symlink() or (folder.exists() and not folder.is_dir()):
            raise PlayFailure(f"the isolated pilot world folder is not a real directory: {folder}")
        if folder.exists():
            shutil.rmtree(folder)
    else:
        folder = default_user_folder(platform_name)
    text = str(folder)
    if "\n" in text or len(text.encode("utf-8")) > 4096:
        raise PlayFailure("the world folder path must be one line of at most 4096 bytes")
    folder.mkdir(parents=True, exist_ok=True)
    pointer = destination / USER_FOLDER_FILE
    if pointer.is_symlink():
        raise PlayFailure(f"the world folder selection must not be a symbolic link: {pointer}")
    pointer.write_text(text + "\n", encoding="utf-8", newline="\n")
    return folder


def run_pilot_sample(
    *,
    executable: Path,
    pilot: str,
    platform_name: str,
    raylib_configuration: str,
    renderer: str,
    benchmark_renderer: bool,
    sanitizers: bool,
    cc: str,
    compiler_version: str,
    label: str,
    observe_renderer_interval: bool = False,
) -> tuple[dict[str, object], int, int, str, dict[str, str]]:
    """Run and inspect one Haxe-authored pilot without duplicating its oracle.

    Formal system evidence calls this owner repeatedly and compares the returned
    hashes. Content feedback calls it once after fail-closed executable reuse.
    Pilot names, checkpoints, and behavior remain Haxe-owned; haxe_c-xge.20.6
    owns deriving the remaining host filename metadata from that one authority.
    """

    screenshot = executable.parent / pilot_metadata(pilot).screenshot
    if pilot == "adventure-journey":
        supporting_screenshots = (
            executable.parent / "caxecraft-pilot-runtime-title-selection.png",
            executable.parent / "caxecraft-pilot-runtime-campaign-selection.png",
            executable.parent / "caxecraft-pilot-runtime-level-selection.png",
        )
    elif pilot == "editor-shell":
        supporting_screenshots = (
            executable.parent / "caxecraft-pilot-editor-terrain-prompt.png",
            executable.parent / "caxecraft-pilot-editor-play.png",
            executable.parent / "caxecraft-pilot-editor-text.png",
            executable.parent / "caxecraft-pilot-editor-assets.png",
            executable.parent / "caxecraft-pilot-editor-environment.png",
        )
    else:
        supporting_screenshots = ()
    state_screenshot = executable.parent / "caxecraft-pilot-state.png"
    for stale in (screenshot, state_screenshot, *supporting_screenshots):
        if stale.exists():
            stale.unlink()
    timeout_seconds = pilot_timeout_seconds(pilot)
    process = run([str(executable)], cwd=executable.parent, timeout=timeout_seconds, label=label)
    observations: list[dict[str, object]] = []
    observation_prefix = "CAXECRAFT_AGENT_OBSERVATION="
    previous_sequence = -1
    for line in process.stdout.splitlines():
        if not line.startswith(observation_prefix):
            continue
        try:
            observation = json.loads(line[len(observation_prefix) :])
        except json.JSONDecodeError as error:
            raise PlayFailure(f"{label} emitted invalid agent-observation JSON: {error}") from error
        if not isinstance(observation, dict) or observation.get("schemaVersion") != AGENT_OBSERVATION_SCHEMA_VERSION:
            raise PlayFailure(f"{label} emitted an unknown agent-observation schema")
        sequence = observation.get("sequence")
        if not isinstance(sequence, int) or sequence <= previous_sequence:
            raise PlayFailure(f"{label} emitted an unordered agent-observation sequence")
        previous_sequence = sequence
        observations.append(observation)
    if not state_screenshot.is_file():
        raise PlayFailure(
            f"{label} did not reach its Haxe-owned semantic checkpoint "
            f"(exit={process.returncode}, stdout={process.stdout[-2000:]!r})"
        )
    # Read the staged script, which is the one that the game just ran.
    staged_script = executable.parent / "content/pilots/active.piloscript"
    require_pilot_sounds(pilot_sound_name(pilot, staged_script), process.stdout, label)
    if raylib_configuration == "memory-software":
        normalize_memory_software_capture(state_screenshot)
    report = build_pilot_report(
        state_path=state_screenshot,
        review_screenshot=screenshot,
        pilot=pilot,
        platform_name=platform_name,
        raylib_configuration=raylib_configuration,
        renderer=renderer,
        benchmark_renderer=benchmark_renderer,
        sanitizers=sanitizers,
        cc=cc,
        compiler_version=compiler_version,
    )
    if observe_renderer_interval:
        sample = report.get("benchmarkSample")
        if benchmark_renderer and (not isinstance(sample, dict)
                                   or type(sample.get("measuredFrames")) is not int):
            raise PlayFailure("terrain observation requires measured benchmark frames")
        try:
            report["terrainInterval"] = parse_interval_evidence(
                process.stdout,
                measured_frames=sample.get("measuredFrames") if benchmark_renderer else None,
                require_portal=pilot == "adventure-journey",
                timing_enabled=benchmark_renderer,
            )
        except IntervalEvidenceFailure as error:
            raise PlayFailure(f"{label}: {error}") from error
    if pilot == "adventure-journey":
        if not observations:
            raise PlayFailure(f"{label} emitted no agent world observations")
        report["agentObservations"] = observations
    if raylib_configuration == "memory-software":
        normalize_memory_software_capture(screenshot)
        for supporting_screenshot in supporting_screenshots:
            normalize_memory_software_capture(supporting_screenshot)
    supporting_hashes: dict[str, str] = {}
    for supporting_screenshot in supporting_screenshots:
        if supporting_screenshot.name == "caxecraft-pilot-runtime-campaign-selection.png":
            validate_campaign_screenshot(supporting_screenshot, platform_name=platform_name)
        elif supporting_screenshot.name == "caxecraft-pilot-runtime-level-selection.png":
            validate_campaign_screenshot(supporting_screenshot, platform_name=platform_name)
        elif supporting_screenshot.name == "caxecraft-pilot-editor-play.png":
            # The current editor camera draft can start under dense authored
            # foliage. Terrain, HUD, textures, and semantic state prove the
            # ordinary game frame without requiring a broad view of the sun.
            validate_presented_screenshot(
                supporting_screenshot,
                platform_name=platform_name,
                expected_entities=False,
                expected_open_sky=False,
            )
        elif supporting_screenshot.name == "caxecraft-pilot-editor-environment.png":
            validate_editor_environment_screenshot(supporting_screenshot, platform_name=platform_name)
        elif supporting_screenshot.name == "caxecraft-pilot-editor-assets.png":
            validate_editor_asset_browser_screenshot(supporting_screenshot, platform_name=platform_name)
        elif supporting_screenshot.name == "caxecraft-pilot-editor-text.png":
            validate_editor_text_screenshot(supporting_screenshot, platform_name=platform_name)
        elif supporting_screenshot.name == "caxecraft-pilot-editor-terrain-prompt.png":
            validate_editor_screenshot(supporting_screenshot, platform_name=platform_name)
        else:
            validate_smoke_screenshot(supporting_screenshot, platform_name=platform_name)
        supporting_hashes[supporting_screenshot.name] = hashlib.sha256(
            supporting_screenshot.read_bytes()
        ).hexdigest()
    if pilot in ("launch-smoke", "secondary-locale"):
        width, height = validate_smoke_screenshot(screenshot, platform_name=platform_name)
    elif pilot == "resize-layout":
        width, height = validate_smoke_screenshot(
            screenshot,
            platform_name=platform_name,
            expected_logical_size=(960, 540),
        )
    elif pilot == "editor-shell":
        width, height = validate_editor_flow_screenshot(screenshot, platform_name=platform_name)
    else:
        width, height = validate_presented_screenshot(
            screenshot,
            platform_name=platform_name,
            expected_drop=pilot == "combat-drop",
            expected_no_warning=pilot == "combat-drop",
            expected_recovery=pilot == "recovery-use",
            expected_inventory_full=pilot == "full-inventory-mining",
            expected_entities=False,
            # Some pilots deliberately finish under terrain or close to their
            # subject. Their semantic owner proves the destination. The host
            # still requires varied terrain, the HUD, and a nonblank scene.
            expected_open_sky=pilot_ends_under_open_sky(pilot),
            # Runtime journeys can validly present snow, ash, desert, caves, or
            # modded terrain. Their script owns the level-specific expectation.
            expected_green_terrain=pilot != "adventure-journey",
        )
    screenshot_hash = hashlib.sha256(screenshot.read_bytes()).hexdigest()
    state_screenshot.unlink()
    return report, width, height, screenshot_hash, supporting_hashes


def publish_agent_request(path: Path, source: str) -> bytes:
    """Atomically replace one confined request without interpreting Piloscript."""

    payload = source.encode("utf-8")
    if not payload or len(payload) > 64 * 1024:
        raise PlayFailure("an agent Piloscript request must contain 1 through 65536 UTF-8 bytes")
    if path.is_symlink() or not path.is_file():
        raise PlayFailure(f"the staged agent request is missing or unsafe: {path}")
    descriptor, temporary_name = tempfile.mkstemp(prefix=".agent-request-", dir=path.parent)
    temporary = Path(temporary_name)
    try:
        with os.fdopen(descriptor, "wb") as output:
            output.write(payload)
            output.flush()
            os.fsync(output.fileno())
        os.replace(temporary, path)
    finally:
        if temporary.exists():
            temporary.unlink()
    return payload


@dataclass
class AgentResponseState:
    """Keep unread pipe bytes and observation order for one live game process."""

    pending: bytes = b""
    sequence: int = 0


# Sounds that a pilot's own actions must announce, in this order. Others may come between.
# A runtime journey is listed under the `name` in its own Piloscript.
PILOT_SOUND_CUES = {"move-jump-edit": ("mine", "place"), "adventure-journey": ("menu", "pick-up", "goal")}


def pilot_sound_name(pilot: str, script: Path) -> str:
    """Name the route whose sounds count: every runtime journey shares one compiled pilot."""

    if pilot != "adventure-journey":
        return pilot
    names = [line.split()[1:] for line in script.read_text(encoding="utf-8").splitlines()
             if line.split()[:1] == ["name"]]
    if len(names) != 1 or len(names[0]) != 1:
        raise PlayFailure(f"{script} does not name its journey exactly once")
    return names[0][0]


def require_pilot_sounds(pilot: str, log: str, label: str) -> None:
    """Check the names that a silent pilot logs, and that it closes sound exactly once."""

    cue_prefix, closed = "caxecraft: sound-cue=", "caxecraft: sound-closed"
    lines = [line for line in log.splitlines() if line.startswith((cue_prefix, closed))]
    if lines.count(closed) != 1 or lines[-1] != closed:
        raise PlayFailure(f"{label} did not close its sound owner once after the last cue")
    heard = iter(line[len(cue_prefix) :] for line in lines[:-1])
    if not all(cue in heard for cue in PILOT_SOUND_CUES.get(pilot, ())):
        raise PlayFailure(f"{label} logged the wrong sound cues: {lines}")


def read_agent_line(
    process: subprocess.Popen[bytes],
    selector: selectors.BaseSelector,
    state: AgentResponseState,
    deadline: float,
) -> str:
    """Read a bounded UTF-8 line without hiding read-ahead bytes from select."""

    maximum_line_bytes = 1024 * 1024
    while True:
        remaining = deadline - time.monotonic()
        if remaining <= 0:
            raise PlayFailure("the live Caxecraft agent request timed out")
        newline = state.pending.find(b"\n")
        if newline > maximum_line_bytes or (newline < 0 and len(state.pending) > maximum_line_bytes):
            raise PlayFailure("the live Caxecraft process exceeded the observation line limit")
        if newline >= 0:
            line = state.pending[:newline]
            state.pending = state.pending[newline + 1 :]
            return line.decode("utf-8").rstrip("\r")
        if not selector.select(remaining):
            raise PlayFailure("the live Caxecraft agent request timed out")
        if process.stdout is None:
            raise PlayFailure("the live Caxecraft process lost its output pipe")
        chunk = os.read(process.stdout.fileno(), 65536)
        if not chunk:
            raise PlayFailure(
                f"the live Caxecraft process exited before its response (status {process.poll()})"
            )
        state.pending += chunk


def read_agent_response(
    process: subprocess.Popen[bytes],
    selector: selectors.BaseSelector,
    *,
    timeout_seconds: float,
    state: AgentResponseState,
) -> dict[str, object]:
    """Consume ordered checkpoints until one explicitly final batch response."""

    observation_prefix = "CAXECRAFT_AGENT_OBSERVATION="
    error_prefix = "CAXECRAFT_AGENT_ERROR="
    sound_prefix = "caxecraft: sound-cue="
    sound_cues: list[str] = []
    deadline = time.monotonic() + timeout_seconds
    while True:
        text = read_agent_line(process, selector, state, deadline)
        if text.startswith(error_prefix):
            return {"schemaVersion": 1, "type": "error", "message": text[len(error_prefix) :]}
        if text.startswith(sound_prefix):
            sound_cues.append(text[len(sound_prefix) :])
        if not text.startswith(observation_prefix):
            continue
        try:
            observation = json.loads(text[len(observation_prefix) :])
        except json.JSONDecodeError as error:
            raise PlayFailure(f"the live Caxecraft process emitted invalid observation JSON: {error}") from error
        if (not isinstance(observation, dict)
                or type(observation.get("schemaVersion")) is not int
                or observation.get("schemaVersion") != AGENT_OBSERVATION_SCHEMA_VERSION):
            raise PlayFailure("the live Caxecraft process emitted an unknown observation schema")
        terminal = observation.get("terminal")
        sequence = observation.get("sequence")
        if type(terminal) is not bool:
            raise PlayFailure("the live Caxecraft observation omitted its Boolean terminal marker")
        if type(sequence) is not int or sequence <= state.sequence:
            raise PlayFailure("the live Caxecraft observations are not strictly ordered")
        screenshot = observation.get("screenshot")
        allowed_screenshots = (
            ("none", "caxecraft-agent-session.png") if terminal else
            ("none", "caxecraft-pilot-runtime-title-selection.png",
             "caxecraft-pilot-runtime-campaign-selection.png",
             "caxecraft-pilot-runtime-level-selection.png",
             "caxecraft-pilot-runtime-final.png")
        )
        if screenshot not in allowed_screenshots:
            raise PlayFailure("the live Caxecraft observation named an unknown screenshot")
        state.sequence = sequence
        if terminal:
            # An agent cannot hear the game, so its reply names each sound.
            return {**observation, "soundCues": sound_cues} if sound_cues else observation


def prepare_agent_session_screenshot(
    executable: Path,
    observation: dict[str, object],
    raylib_configuration: str,
) -> None:
    """Make the response screenshot directly reviewable before publication."""
    if observation.get("type") == "error":
        return
    if raylib_configuration != "memory-software":
        return
    screenshot = observation.get("screenshot")
    if screenshot == "none":
        return
    if screenshot != "caxecraft-agent-session.png":
        raise PlayFailure("the live Caxecraft process named an unknown agent screenshot")
    path = executable.parent / screenshot
    if path.is_symlink() or not path.is_file():
        raise PlayFailure("the live Caxecraft process did not publish its agent screenshot")
    normalize_memory_software_capture(path)


def run_agent_session(
    executable: Path,
    record_directory: Path | None,
    raylib_configuration: str,
) -> int:
    """Keep one game process alive while stdin supplies bounded Piloscript batches."""

    active_request = executable.parent / "content/pilots/active.piloscript"
    if record_directory is not None:
        record_directory = record_directory.resolve()
        if record_directory.exists():
            if record_directory.is_symlink() or not record_directory.is_dir() or any(record_directory.iterdir()):
                raise PlayFailure("--agent-record-dir must name a missing or empty real directory")
        else:
            record_directory.mkdir(parents=True)
    process = subprocess.Popen(
        [str(executable)],
        cwd=executable.parent,
        stdin=subprocess.DEVNULL,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        bufsize=0,
    )
    selector = selectors.DefaultSelector()
    if process.stdout is None:
        process.terminate()
        raise PlayFailure("the live Caxecraft process did not expose standard output")
    selector.register(process.stdout, selectors.EVENT_READ)
    responses = AgentResponseState()
    last_payload = active_request.read_bytes()
    recorded_requests = 0
    try:
        # The first observation includes native window, renderer, texture, and
        # voxel-model setup. Keep later action batches strict, but allow this
        # one-time startup to complete on a representative developer machine.
        initial = read_agent_response(process, selector, timeout_seconds=30.0, state=responses)
        prepare_agent_session_screenshot(executable, initial, raylib_configuration)
        print("CAXECRAFT_AGENT_RESPONSE=" + json.dumps(initial, ensure_ascii=False, separators=(",", ":")), flush=True)
        for input_line in sys.stdin:
            if not input_line.strip():
                continue
            try:
                envelope = json.loads(input_line)
            except json.JSONDecodeError as error:
                response = {"schemaVersion": 1, "type": "error", "message": f"invalid request envelope JSON: {error}"}
                print("CAXECRAFT_AGENT_RESPONSE=" + json.dumps(response, separators=(",", ":")), flush=True)
                continue
            if not isinstance(envelope, dict) or set(envelope) != {"piloscript"} or not isinstance(envelope["piloscript"], str):
                response = {"schemaVersion": 1, "type": "error", "message": "request must contain one string field named piloscript"}
                print("CAXECRAFT_AGENT_RESPONSE=" + json.dumps(response, separators=(",", ":")), flush=True)
                continue
            payload = envelope["piloscript"].encode("utf-8")
            if payload == last_payload:
                response = {"schemaVersion": 1, "type": "error", "message": "request bytes must differ from the previous batch"}
                print("CAXECRAFT_AGENT_RESPONSE=" + json.dumps(response, separators=(",", ":")), flush=True)
                continue
            last_payload = publish_agent_request(active_request, envelope["piloscript"])
            response = read_agent_response(process, selector, timeout_seconds=15.0, state=responses)
            prepare_agent_session_screenshot(executable, response, raylib_configuration)
            print("CAXECRAFT_AGENT_RESPONSE=" + json.dumps(response, ensure_ascii=False, separators=(",", ":")), flush=True)
            if record_directory is not None and response.get("type") != "error":
                recorded_requests += 1
                recording = record_directory / f"request-{recorded_requests:04d}.piloscript"
                with recording.open("xb") as output:
                    output.write(last_payload)
            try:
                return process.wait(timeout=0.25)
            except subprocess.TimeoutExpired:
                pass
        return 0
    finally:
        selector.close()
        if process.poll() is None:
            process.terminate()
            try:
                process.wait(timeout=3)
            except subprocess.TimeoutExpired:
                process.kill()
                process.wait(timeout=3)


def run_content_feedback(
    args: argparse.Namespace,
    *,
    platform_name: str,
    selected_pilot: str | None,
) -> int:
    """Validate or observe current content without entering a build path.

    The existing build-state receipt proves that generated C, the executable,
    native libraries, compiler inputs, and launcher inputs still match. A miss
    is an instruction to rebuild deliberately with the ordinary command; this
    creator path never falls through to Haxe, haxe.c, a native compiler, an
    archiver, or the linker.
    """

    output_base = prepare_output_root(args.output_root.resolve())
    variants = output_base / "variants"
    if variants.is_symlink() or not variants.is_dir():
        raise PlayFailure(
            "content feedback requires an existing real Caxecraft variants directory; no build was attempted"
        )
    renderer_part = "" if args.renderer == "chunk-cache" else "-immediate-baseline"
    configuration_part = "" if args.raylib_configuration == "desktop" else f"-{args.raylib_configuration}"
    profile = "interactive" if selected_pilot is None else f"pilot-{selected_pilot}"
    output_root = variants / (
        f"{platform_name}{configuration_part}-{args.layout}-{profile}{renderer_part}"
    )
    selection = "--build-only" if selected_pilot is None else f"--pilot {selected_pilot}"
    prepare_first = f"run the same command with {selection} instead of the --content-feedback options once"
    if output_root.is_symlink() or not output_root.is_dir():
        raise PlayFailure(
            f"content feedback needs the existing {profile!r} variant; {prepare_first}"
        )

    executable = output_root / "bin" / (
        "caxecraft.exe" if platform_name == "windows" else "caxecraft"
    )
    refuse_linked_bin(executable.parent)
    with VariantLock(output_root / "hxc-play-build.lock"):
        try:
            generated = current_generation(output_root).generated
        except GenerationFailure as error:
            raise PlayFailure(
                f"content feedback cannot reuse the selected generation; no build was attempted: {error}; "
                + prepare_first
            ) from error
        requested = play_request_snapshot(
            args,
            platform_name=platform_name,
            selected_pilot=selected_pilot,
            native_sanitizer_flags=(),
        )
        decision = validate_reuse(
            state_path=output_root / PLAY_BUILD_STATE,
            current_request=requested,
            generated=generated,
            executable=executable,
        )
        if not decision.hit:
            raise PlayFailure(
                "content feedback refused compiler or linker fallback; rebuild deliberately first: "
                f"{decision.reason}; {prepare_first}"
            )
        stage_content_catalogs(executable.parent, runtime_pilot=args.piloscript)
        stage_user_folder(
            executable.parent,
            requested=args.user_folder,
            platform_name=platform_name,
            isolated=selected_pilot is not None,
        )
        print(
            "caxecraft: content-feedback reused the verified executable and restaged current runtime bytes"
        )

        if selected_pilot is None:
            print("caxecraft: launching current content; press Q to quit (no build was attempted)")
            try:
                return subprocess.run(
                    [str(executable)],
                    cwd=executable.parent,
                    check=False,
                ).returncode
            except OSError as error:
                raise PlayFailure(f"Caxecraft content-feedback launch failed: {error}") from error

        report, width, height, _, _ = run_pilot_sample(
            executable=executable,
            pilot=selected_pilot,
            platform_name=platform_name,
            raylib_configuration=args.raylib_configuration,
            renderer=args.renderer,
            benchmark_renderer=False,
            sanitizers=False,
            cc=args.cc,
            compiler_version="not invoked; verified executable reuse",
            label=f"Caxecraft {selected_pilot} content-feedback journey",
        )
        report["feedbackMode"] = (
            "reuse-only-current-bytes" if args.validate_only else "reuse-only-single-run"
        )
        report_path = executable.parent / "caxecraft-content-feedback-report.json"
        report_path.write_text(
            json.dumps(report, ensure_ascii=False, indent=2, sort_keys=True) + "\n",
            encoding="utf-8",
            newline="\n",
        )
        outcome = (
            "current runtime bytes passed the shortest Haxe-owned launch pilot"
            if args.validate_only
            else f"{selected_pilot} content feedback passed"
        )
        print(f"caxecraft: {outcome} ({width}x{height}, no build; report {report_path})")
        return 0


def parse_args(argv: list[str]) -> argparse.Namespace:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check-snapshots", action="store_true", help="compile once and compare the registered playable snapshots")
    parser.add_argument("--compile-only", action="store_true",
                        help="always run Haxe to C and validate the result, without Raylib or a C compiler; "
                             "a later play or --build-only uses this C if its inputs did not change")
    parser.add_argument("--compiler-log", type=Path,
                        help="create a new JSONL file outside --output-root with each compiler attempt; empty if no compile runs")
    parser.add_argument("--compiler-cache-report", action="store_true",
                        help="with --compiler-log, request body/control-flow cache counts; changes compiler defines, not full profiling")
    parser.add_argument("--build-only", action="store_true",
                        help="prepare the game without opening a window: use a finished compile of the current "
                             "source, or run Haxe if there is none, then build the executable")
    parser.add_argument("--smoke", action="store_true", help="render three real frames, require timely exit, and do not wait for input")
    parser.add_argument(
        "--content-feedback",
        action="store_true",
        help=(
            "reuse an already verified executable, restage current content, and fail "
            "instead of invoking Haxe, haxe.c, a C compiler, or the linker"
        ),
    )
    parser.add_argument(
        "--validate-only",
        action="store_true",
        help="with --content-feedback, validate current runtime bytes with the shortest launch pilot",
    )
    parser.add_argument(
        "--pilot",
        choices=PILOT_NAMES,
        help="run one deterministic in-process input script, capture its visual checkpoint, and quit",
    )
    parser.add_argument(
        "--user-folder",
        type=Path,
        help=(
            "folder for player-made worlds; ordinary play uses the player's own folder by default, "
            "and pilots or agent sessions use an empty isolated folder"
        ),
    )
    parser.add_argument(
        "--agent-session",
        action="store_true",
        help="keep one pilot-only game process alive and exchange Piloscript batches for JSON observations",
    )
    parser.add_argument(
        "--agent-record-dir",
        type=Path,
        help="with --agent-session, preserve each accepted action batch as a reloadable Piloscript file",
    )
    parser.add_argument(
        "--piloscript",
        default="pilots/active.piloscript",
        help=(
            "repository-relative Piloscript staged for --pilot adventure-journey; "
            "changing it does not rebuild the executable"
        ),
    )
    parser.add_argument("--allow-network", action="store_true", help="allow the first checksum-pinned Raylib and Raygui archive downloads")
    parser.add_argument("--authority", choices=("pinned-source", "offline-source"), default="pinned-source")
    parser.add_argument("--source", type=Path, help="exact Raylib 6.0 source tree for offline-source authority")
    parser.add_argument("--raygui-source", type=Path, help="exact Raygui 5.0 source tree; otherwise use the pinned archive cache")
    parser.add_argument("--layout", choices=("split", "package", "unity"), default="split")
    parser.add_argument(
        "--renderer",
        choices=("chunk-cache", "immediate-baseline"),
        default="chunk-cache",
        help="select the shipped cache or the benchmark-only former whole-world scan",
    )
    parser.add_argument(
        "--benchmark-renderer",
        action="store_true",
        help="measure post-warmup terrain and update work in the move-jump-edit pilot",
    )
    parser.add_argument(
        "--observe-renderer-interval",
        action="store_true",
        help="build separate runtime-entry evidence; recorded timings are not performance samples",
    )
    parser.add_argument(
        "--raylib-configuration",
        choices=RAYLIB_CONFIGURATIONS,
        default="desktop",
        help="use a real desktop window or Raylib's deterministic in-memory software renderer",
    )
    parser.add_argument("--optimization", choices=("0", "2"), default="2")
    parser.add_argument(
        "--sanitizers",
        action="store_true",
        help="instrument generated C with the reviewed Linux AddressSanitizer/UndefinedBehaviorSanitizer profile",
    )
    parser.add_argument("--cc", default=os.environ.get("CC", "clang" if platform.system() == "Darwin" else "gcc"))
    parser.add_argument("--cxx", default=os.environ.get("CXX", "clang++" if platform.system() == "Darwin" else "g++"))
    parser.add_argument("--cmake", default="cmake")
    parser.add_argument("--generator", choices=("Ninja", "Unix Makefiles"), default="Ninja" if shutil.which("ninja") else "Unix Makefiles")
    parser.add_argument("--cache-root", type=Path, default=ROOT / ".cache/caxecraft/raylib")
    parser.add_argument("--raygui-cache-root", type=Path, default=ROOT / ".cache/caxecraft/raygui")
    parser.add_argument("--ar", default=os.environ.get("AR", "ar"))
    parser.add_argument("--output-root", type=Path, default=CASE / "_build/play")
    parser.add_argument(
        "--no-build-cache",
        action="store_true",
        help="compile again even if a finished build matches, while retaining normal Haxe-server policy",
    )
    parser.add_argument(
        "--cold",
        action="store_true",
        help="bypass unchanged-build reuse and force a fresh Haxe process for the authoritative cold path",
    )
    parser.add_argument(
        "--haxe-server",
        choices=("auto", "off", "attach"),
        default="auto",
        help=(
            "own/reuse this worktree's loopback server, use a fresh process, "
            "or borrow --haxe-server-endpoint without owning it"
        ),
    )
    parser.add_argument(
        "--haxe-server-endpoint",
        help="existing host:port accepted only with --haxe-server attach",
    )
    parser.add_argument(
        "--haxe-timeout-seconds",
        type=int,
        default=120,
        help=(
            f"bounded Haxe-to-C timeout for unusually slow hosts (default: 120, at most {MAX_HAXE_TIMEOUT_SECONDS}; "
            f"with --build-only or --compile-only at most {MAX_PREPARE_HAXE_TIMEOUT_SECONDS})"
        ),
    )
    parser.add_argument(
        "--stop-haxe-server",
        action="store_true",
        help="stop only the exact auto-owned server recorded for this worktree",
    )
    parser.add_argument(
        "--native-cache",
        choices=("auto", "off"),
        default="auto",
        help="reuse depfile-validated objects/links or force an uncached native build",
    )
    parser.add_argument(
        "--native-jobs",
        type=int,
        default=min(4, max(1, (os.cpu_count() or 2) // 2)),
        help="bounded parallel C compiler processes (default: half the CPUs, capped at 4)",
    )
    parser.add_argument("--rebuild-raylib", action="store_true")
    parser.add_argument("--rebuild-raygui", action="store_true")
    parser.add_argument("--prebuilt-raylib-cache", type=Path, help="verified pinned-source cache produced by the Raylib integration lane")
    parser.add_argument("--prebuilt-raylib-build", type=Path, help="verified build produced by the matching Raylib integration lane")
    parser.add_argument("--prebuilt-raylib-report", type=Path, help="normalized report for the verified prebuilt Raylib library")
    return parser.parse_args(argv)


def longer_limit_advice(args: argparse.Namespace) -> str:
    """Name the longest Haxe limit that the selected kind of command accepts."""

    if args.build_only or args.compile_only:
        return f"this command accepts --haxe-timeout-seconds up to {MAX_PREPARE_HAXE_TIMEOUT_SECONDS}"
    if args.pilot is not None or args.smoke or args.agent_session:
        return (
            f"a pilot accepts --haxe-timeout-seconds up to {MAX_HAXE_TIMEOUT_SECONDS}; "
            "above that, wait until the computer is less busy"
        )
    return (
        "to allow more time, prepare the game first with "
        f"--build-only --haxe-timeout-seconds {MAX_PREPARE_HAXE_TIMEOUT_SECONDS}, then play"
    )


def record_generation_inputs(
    args: argparse.Namespace,
    generation: PublishedGeneration,
    *,
    before: dict[str, object],
    identities: dict[str, tuple[int, int, int]],
    platform_name: str,
    selected_pilot: str | None,
    server_lease: HaxeServerLease | None,
) -> bool:
    """Write the receipt of a finished compile, unless its origin is uncertain.

    ``before`` holds the content hashes and ``identities`` the change times from
    the start of the compile. Both must still match. Without a receipt the C
    stays usable for diagnosis, and the next command compiles again. That is
    slower but cannot present old C as current. A receipt that cannot be stored
    has the same effect: it must not discard a finished compile.

    Return false when an input was written during the compile although its
    content is the same again. A running Haxe server can still hold the
    temporary text, so the caller must stop a server that it owns.
    """

    unchanged = True

    if server_lease is not None and not server_lease.owned:
        reason = "a borrowed Haxe server cannot prove which source it used"
    else:
        try:
            after = play_generation_request(
                args, platform_name=platform_name, selected_pilot=selected_pilot
            )
            reason = request_difference(before, after)
            if reason is None:
                touched = touched_input(identities, input_identities(haxe_generation_inputs()))
                if touched is None:
                    write_generation_receipt(generation, before)
                    return True
                unchanged = False
                reason = f"file written and restored: {touched}"
            reason = f"inputs changed during the compile ({reason})"
        except (OSError, BuildStateFailure, HaxeServerFailure, PlayFailure) as error:
            reason = f"its inputs could not be recorded ({error})"
    print(f"caxecraft: the next command will compile again: {reason}")
    return unchanged


def share_finished_compile(
    generation: PublishedGeneration, platform_name: str, output_root: Path
) -> None:
    """Offer a compile to other worktrees. A problem never harms this build."""

    if not (generation.root / RECEIPT_FILE).is_file():
        return
    try:
        share_generation(
            shared_store(os.environ, platform_name),
            generation,
            worktree_paths=(str(ROOT), str(output_root)),
            home=os.path.expanduser("~"),
        )
        print("caxecraft: shared the finished Haxe-to-C compile with other worktrees")
    except (OSError, GenerationFailure) as error:
        print(f"caxecraft: did not share the finished compile: {error}")


def stop_owned_server_after_failure(
    owner: OwnedHaxeServer | None, lease: HaxeServerLease | None
) -> bool:
    """Stop one exact worktree-owned server without hiding the original error."""

    if owner is None:
        return False
    try:
        if lease is not None and lease.owned:
            return owner.stop_lease(lease)
        return owner.stop()
    except (OSError, HaxeServerFailure) as error:
        print(
            f"caxecraft: WARNING: could not stop the owned Haxe server: {error}",
            file=sys.stderr,
        )
        return False


def main(argv: list[str]) -> int:
    """Reserve optional evidence before any compiler or server work starts."""
    compiler_log: TextIO | None = None
    code = 1
    try:
        args = parse_args(argv)
        if args.compiler_cache_report and args.compiler_log is None:
            raise PlayFailure("--compiler-cache-report requires --compiler-log")
        if args.compiler_log is not None and args.check_snapshots:
            raise PlayFailure("--compiler-log observes ordinary play builds, not --check-snapshots")
        if args.compiler_log is not None:
            destination = args.compiler_log.resolve()
            if destination.is_relative_to(args.output_root.resolve()):
                raise PlayFailure("--compiler-log must be outside --output-root so generation cleanup cannot remove it")
            compiler_log = destination.open("x", encoding="utf-8")
        code = run_play(args, compiler_log=compiler_log)
    except (OSError, PlayFailure) as error:
        print(f"caxecraft: ERROR: {error}", file=sys.stderr)
    finally:
        if compiler_log is not None and not compiler_log.closed:
            try:
                compiler_log.close()
            except OSError as error:
                print(f"caxecraft: ERROR: could not close compiler log: {error}", file=sys.stderr)
                if code == 0:
                    code = 1
    return code


def run_play(args: argparse.Namespace, *, compiler_log: TextIO | None = None) -> int:
    """Run the ordinary launcher after optional evidence ownership is settled."""
    variant_lock: VariantLock | None = None
    server_request_lock: VariantLock | None = None
    server_owner: OwnedHaxeServer | None = None
    server_lease: HaxeServerLease | None = None
    server_failure_handled = False

    def stop_server_for_failure() -> bool:
        # Native work runs outside the shared Haxe lock. Reacquire it before
        # stopping an older lease so another variant's request cannot be cut off.
        if server_owner is not None and server_request_lock is None:
            with VariantLock(server_owner.state_root / "hxc-haxe-request.lock"):
                return stop_owned_server_after_failure(server_owner, server_lease)
        return stop_owned_server_after_failure(server_owner, server_lease)

    def publish_server_lease(lease: HaxeServerLease) -> None:
        # Retry cleanup must retain the replacement's immutable process identity.
        nonlocal server_lease
        server_lease = lease

    # An explicit request for fresh evidence must compile. --haxe-server off
    # alone only selects how a needed compile runs. --build-only prepares the
    # game, so an inherited HAXE_NO_SERVER does not make it repeat finished work.
    fresh_haxe = (
        args.cold
        or args.no_build_cache
        or args.benchmark_renderer
        or (os.environ.get("HAXE_NO_SERVER") == "1" and not args.build_only)
    )
    try:
        if args.cold:
            os.environ["HAXE_NO_SERVER"] = "1"
            args.haxe_server = "off"
        elif os.environ.get("HAXE_NO_SERVER") == "1":
            args.haxe_server = "off"
        if args.haxe_server == "attach" and args.haxe_server_endpoint is None:
            raise PlayFailure(
                "--haxe-server attach requires --haxe-server-endpoint"
            )
        if args.haxe_server == "attach" and args.benchmark_renderer:
            # The benchmark needs a build record, and this server cannot give one.
            raise PlayFailure("--benchmark-renderer cannot use --haxe-server attach")
        if args.haxe_server != "attach" and args.haxe_server_endpoint is not None:
            raise PlayFailure(
                "--haxe-server-endpoint is accepted only with --haxe-server attach"
            )
        if args.haxe_server == "off":
            os.environ["HAXE_NO_SERVER"] = "1"
        if args.native_jobs < 1 or args.native_jobs > 32:
            raise PlayFailure("--native-jobs must be between 1 and 32")
        timeout_limit = (
            MAX_PREPARE_HAXE_TIMEOUT_SECONDS
            if args.build_only or args.compile_only
            else MAX_HAXE_TIMEOUT_SECONDS
        )
        if args.haxe_timeout_seconds < 1 or args.haxe_timeout_seconds > timeout_limit:
            raise PlayFailure(
                f"--haxe-timeout-seconds must be between 1 and {timeout_limit}; {longer_limit_advice(args)}"
            )
        if args.validate_only and not args.content_feedback:
            raise PlayFailure("--validate-only is available only with --content-feedback")
        if args.agent_session and (args.content_feedback or args.smoke or args.pilot is not None):
            raise PlayFailure("--agent-session cannot be combined with content-feedback, smoke, or another pilot")
        if args.agent_session:
            args.piloscript = "pilots/agent-session.piloscript"
        elif args.agent_record_dir is not None:
            raise PlayFailure("--agent-record-dir requires --agent-session")
        if args.content_feedback and args.validate_only and args.pilot is not None:
            raise PlayFailure("--validate-only selects the shortest launch pilot and cannot be combined with --pilot")
        if args.content_feedback and (
            args.smoke
            or args.check_snapshots
            or args.compile_only
            or args.build_only
            or args.sanitizers
            or args.benchmark_renderer
            or args.observe_renderer_interval
            or args.cold
            or args.no_build_cache
            or args.rebuild_raylib
            or args.rebuild_raygui
            or args.stop_haxe_server
            or args.allow_network
            or args.source is not None
            or args.raygui_source is not None
            or args.prebuilt_raylib_cache is not None
            or args.prebuilt_raylib_build is not None
            or args.prebuilt_raylib_report is not None
        ):
            raise PlayFailure(
                "--content-feedback cannot be combined with build, provisioning, cache-bypass, "
                "snapshot, sanitizer, benchmark, or server-lifecycle options"
            )
        selected_pilot = (
            "launch-smoke"
            if args.smoke or (args.content_feedback and args.validate_only)
            else "adventure-journey"
            if args.agent_session
            else args.pilot
        )
        if args.piloscript != "pilots/active.piloscript" and selected_pilot != "adventure-journey":
            raise PlayFailure("--piloscript requires --pilot adventure-journey")
        if args.smoke and args.pilot is not None:
            raise PlayFailure("--smoke is the launch-smoke pilot alias and cannot be combined with --pilot")
        if (args.smoke or args.pilot is not None or args.agent_session) and (args.check_snapshots or args.compile_only or args.build_only):
            raise PlayFailure(
                "a running smoke/pilot cannot be combined with a non-running mode; "
                "run the pilot command alone, because it prepares its own build"
            )
        if args.sanitizers and args.compile_only:
            raise PlayFailure("--sanitizers requires a native build and cannot be combined with --compile-only")
        if args.sanitizers and args.check_snapshots:
            raise PlayFailure("--sanitizers is a native execution profile and cannot be combined with --check-snapshots")
        if args.renderer == "immediate-baseline" and selected_pilot is None:
            raise PlayFailure("the immediate renderer is benchmark evidence and requires a bounded pilot")
        if args.observe_renderer_interval:
            validate_terrain_observation(
                pilot=selected_pilot, benchmark_renderer=args.benchmark_renderer,
                raylib_configuration=args.raylib_configuration, agent_session=args.agent_session,
            )
        if args.benchmark_renderer and selected_pilot != "move-jump-edit":
            raise PlayFailure("--benchmark-renderer requires --pilot move-jump-edit")
        if args.check_snapshots:
            check_snapshots()
            print("caxecraft: playable snapshots and direct-C invariants passed")
            return 0
        platform_name = host_platform()
        if args.authority == "offline-source" and args.source is None:
            raise PlayFailure("--authority offline-source requires --source")
        if args.authority == "pinned-source" and args.source is not None:
            raise PlayFailure("--source is accepted only with --authority offline-source")
        validate_renderer_pilot(args.raylib_configuration, selected_pilot)
        if args.content_feedback:
            if args.raylib_configuration == "memory-software" and selected_pilot is None:
                raise PlayFailure(
                    "memory-software has no interactive window; select --pilot or --validate-only"
                )
            return run_content_feedback(
                args,
                platform_name=platform_name,
                selected_pilot=selected_pilot,
            )
        native_sanitizer_flags = sanitizer_flags(args.cc, platform_name) if args.sanitizers else ()
        if (
            args.raylib_configuration == "memory-software"
            and selected_pilot is None
            and not (args.compile_only or args.build_only)
        ):
            raise PlayFailure(
                "memory-software has no interactive window; select --pilot, --smoke, --build-only, or --compile-only"
            )
        output_base = prepare_output_root(args.output_root.resolve())
        server_state_root = output_base / "haxe-server"
        if args.stop_haxe_server:
            installation = pinned_haxe_installation()
            verify_pinned_haxe(installation)
            # Stop validates the cookie's own compatibility and exact process
            # identity; this placeholder is never used to claim a connection.
            server_owner = OwnedHaxeServer(
                server_state_root,
                installation=installation,
                compatibility={"operation": "stop-only"},
            )
            with VariantLock(server_state_root / "hxc-haxe-request.lock"):
                stopped = server_owner.stop()
            print(
                "caxecraft: stopped the exact owned Haxe server"
                if stopped
                else "caxecraft: no exactly owned Haxe server was running"
            )
            return 0
        variants = output_base / "variants"
        if variants.exists() and (not variants.is_dir() or variants.is_symlink()):
            raise PlayFailure(f"Caxecraft variant root must be a real directory: {variants}")
        variants.mkdir(exist_ok=True)
        profile = "interactive" if selected_pilot is None else f"pilot-{selected_pilot}"
        renderer_part = "" if args.renderer == "chunk-cache" else "-immediate-baseline"
        benchmark_part = "-benchmark" if args.benchmark_renderer else ""
        observer_part = "-interval-observer" if args.observe_renderer_interval else ""
        configuration_part = "" if args.raylib_configuration == "desktop" else f"-{args.raylib_configuration}"
        sanitizer_part = "-sanitized" if args.sanitizers else ""
        output_root = prepare_output_root(
            variants
            / (
                f"{platform_name}{configuration_part}-{args.layout}{sanitizer_part}-"
                f"{profile}{renderer_part}{benchmark_part}{observer_part}"
            )
        )
        variant_lock = VariantLock(output_root / "hxc-play-build.lock")
        variant_lock.__enter__()
        generated = output_root / "generated"
        executable = output_root / "bin" / ("caxecraft.exe" if platform_name == "windows" else "caxecraft")
        if not args.compile_only:
            # Before the compile: the native link already writes into this folder.
            refuse_linked_bin(executable.parent)
        requested_snapshot: dict[str, object] | None = None
        reuse_generation = False
        reusable_profile = not args.sanitizers
        if reusable_profile and not args.compile_only:
            snapshot_started = time.monotonic()
            print("caxecraft: preparing build request and input inventory", flush=True)
            try:
                requested_identities = input_identities(play_build_inputs(args))
                requested_snapshot = play_request_snapshot(
                    args,
                    platform_name=platform_name,
                    selected_pilot=selected_pilot,
                    native_sanitizer_flags=native_sanitizer_flags,
                )
            finally:
                snapshot_ms = (time.monotonic() - snapshot_started) * 1000.0
                print(f"caxecraft: build request preparation elapsed {snapshot_ms:.1f} ms", flush=True)
            fast_path_eligible = not args.build_only and (
                not args.rebuild_raylib
                and not args.rebuild_raygui
                and args.native_cache != "off"
                and not fresh_haxe
            )
            if fast_path_eligible:
                validation_started = time.monotonic()
                try:
                    generated = current_generation(output_root).generated
                    decision = validate_reuse(
                        state_path=output_root / PLAY_BUILD_STATE,
                        current_request=requested_snapshot,
                        generated=generated,
                        executable=executable,
                    )
                except GenerationFailure as error:
                    decision = None
                    generation_miss = str(error)
                validation_ms = (time.monotonic() - validation_started) * 1000.0
                if decision is not None and decision.hit:
                    stage_content_catalogs(executable.parent, runtime_pilot=args.piloscript)
                    stage_user_folder(
                        executable.parent,
                        requested=args.user_folder,
                        platform_name=platform_name,
                        isolated=selected_pilot is not None,
                    )
                    total_ms = snapshot_ms + validation_ms
                    print(
                        "caxecraft: unchanged build hit; reused generated C, native executable, "
                        f"and restaged current content after {total_ms:.1f} ms validation"
                    )
                    if selected_pilot is None:
                        print("caxecraft: launching; press Q to quit")
                        return subprocess.run([str(executable)], cwd=executable.parent, check=False).returncode
                    # Keep the graphical assertions below, but skip Haxe. The
                    # reuse branch revalidates generated structure and the
                    # native cache rechecks every compiler dependency before
                    # the two bounded pilot runs.
                    reuse_generation = True
                else:
                    miss_reason = generation_miss if decision is None else decision.reason
                    print(f"caxecraft: unchanged build miss: {miss_reason}")
        if not reuse_generation:
            # The playable build is not complete, but its Haxe-to-C part may be.
            generation_identities = input_identities(haxe_generation_inputs())
            generation_request = play_generation_request(
                args, platform_name=platform_name, selected_pilot=selected_pilot
            )
            if not args.compile_only and not fresh_haxe:
                try:
                    finished = current_generation(output_root)
                    generated = finished.generated
                    mismatch = generation_mismatch(finished, generation_request)
                except GenerationFailure as error:
                    mismatch = str(error)
                if mismatch is None:
                    reuse_generation = True
                    print("caxecraft: reusing the finished Haxe-to-C compile of the current source")
                else:
                    try:
                        generated = take_shared_generation(
                            shared_store(os.environ, platform_name), output_root, generation_request
                        ).generated
                        reuse_generation = True
                        print(
                            "caxecraft: reusing a finished Haxe-to-C compile from "
                            "another worktree or an earlier source state"
                        )
                    except (OSError, GenerationFailure) as error:
                        mismatch = f"{mismatch}; {error}"
                if not reuse_generation:
                    print(f"caxecraft: Haxe-to-C compile needed: {mismatch}")
        if reuse_generation:
            manifest = validate_compiled_haxe(
                generated,
                layout=args.layout,
                platform_name=platform_name,
                pilot=selected_pilot,
                renderer=args.renderer,
            )
            print(f"caxecraft: reusing validated {args.layout} C project at {generated}")
        else:
            if args.haxe_server == "auto":
                # Variants share one compiler. Serialize connect/restart and
                # input history through failure cleanup, but not native builds.
                server_request_lock = VariantLock(server_state_root / "hxc-haxe-request.lock")
                server_request_lock.__enter__()
            if args.haxe_server != "off":
                installation = pinned_haxe_installation()
                verify_pinned_haxe(installation)
                if args.haxe_server == "attach":
                    server_lease = attached_server(
                        str(args.haxe_server_endpoint), installation
                    )
                    print(
                        "caxecraft: borrowing explicit Haxe server "
                        f"{server_lease.connection.endpoint}; lifecycle remains external"
                    )
                else:
                    server_owner = OwnedHaxeServer(
                        server_state_root,
                        installation=installation,
                        compatibility=haxe_server_compatibility(installation),
                    )
                    server_lease = server_owner.connect()
                    print(
                        "caxecraft: using worktree-owned Haxe server "
                        f"{server_lease.connection.endpoint}"
                    )
            transaction = begin_transaction(output_root)
            try:
                manifest = compile_haxe(
                    transaction.generated,
                    layout=args.layout,
                    platform_name=platform_name,
                    raylib_configuration=args.raylib_configuration,
                    pilot=selected_pilot,
                    renderer=args.renderer,
                    benchmark_renderer=args.benchmark_renderer,
                    observe_renderer_interval=args.observe_renderer_interval,
                    server_lease=server_lease,
                    server_owner=server_owner,
                    publish_server_lease=publish_server_lease,
                    haxe_timeout_seconds=args.haxe_timeout_seconds,
                    source_request_snapshot=requested_snapshot,
                    **({"compiler_log": compiler_log, "compiler_cache_report": args.compiler_cache_report}
                       if compiler_log is not None else {}),
                )
                generation = finalize_transaction(output_root, transaction)
                if not record_generation_inputs(
                    args,
                    generation,
                    before=generation_request,
                    identities=generation_identities,
                    platform_name=platform_name,
                    selected_pilot=selected_pilot,
                    server_lease=server_lease,
                ):
                    stop_owned_server_after_failure(server_owner, server_lease)
                generation = publish_pointer(output_root, generation)
                generated = generation.generated
            except BaseException as failure:
                if isinstance(failure, _LeasePublicationFailure):
                    server_lease = failure.lease
                # A connected compiler may still write after its client exits.
                # Dispose only after exact owned termination is confirmed; an
                # attachment or uncertain stop keeps its output for diagnosis.
                stopped = stop_owned_server_after_failure(server_owner, server_lease)
                server_failure_handled = True
                if server_lease is None or stopped:
                    discard_transaction(transaction)
                else:
                    print(
                        f"caxecraft: WARNING: retained failed generation at {transaction.generated}; "
                        "server termination could not be confirmed",
                        file=sys.stderr,
                    )
                if isinstance(failure.__cause__, subprocess.TimeoutExpired):
                    print(
                        f"caxecraft: an unfinished compile cannot be kept; {longer_limit_advice(args)}",
                        file=sys.stderr,
                    )
                if isinstance(failure, _LeasePublicationFailure):
                    raise failure.failure.with_traceback(failure.failure.__traceback__)
                raise
            if server_request_lock is not None:
                try:
                    server_request_lock.__exit__(None, None, None)
                finally:
                    server_request_lock = None
            print(f"caxecraft: generated {args.layout} C project at {generated}")
            share_finished_compile(generation, platform_name, output_base)
        if args.compile_only:
            print("caxecraft: compile-only proof passed (direct C with reviewed selective hxrt plan)")
            return 0

        prebuilt_values = (args.prebuilt_raylib_cache, args.prebuilt_raylib_build, args.prebuilt_raylib_report)
        if any(value is not None for value in prebuilt_values):
            if not all(value is not None for value in prebuilt_values):
                raise PlayFailure("prebuilt Raylib reuse requires cache, build, and report paths together")
            if args.source is not None or args.rebuild_raylib:
                raise PlayFailure("prebuilt Raylib reuse rejects Raylib source and rebuild options")
            include_directory, library = resolve_prebuilt_raylib(
                cache_root=args.prebuilt_raylib_cache,
                build_root=args.prebuilt_raylib_build,
                report_path=args.prebuilt_raylib_report,
                platform_name=platform_name,
                raylib_configuration=args.raylib_configuration,
            )
            raylib_source = provision.pinned_source(
                args.prebuilt_raylib_cache.resolve(), provision.load_lock(), allow_network=False
            )
        else:
            include_directory, library = provision_raylib(
                authority=args.authority,
                platform_name=platform_name,
                raylib_configuration=args.raylib_configuration,
                source=args.source,
                cache_root=args.cache_root.resolve(),
                cc=args.cc,
                cxx=args.cxx,
                cmake=args.cmake,
                generator=args.generator,
                allow_network=args.allow_network,
                rebuild=args.rebuild_raylib,
            )
            if args.authority == "pinned-source":
                raylib_source = provision.pinned_source(
                    args.cache_root.resolve() / "source", provision.load_lock(), allow_network=False
                )
            else:
                if args.source is None:
                    raise PlayFailure("offline Raylib authority lost its verified source")
                raylib_source = args.source.resolve()
        raygui_include_directory, raygui_library = provision_raygui(
            raylib_source=raylib_source,
            source=args.raygui_source,
            cache_root=args.raygui_cache_root,
            cc=args.cc,
            archiver=args.ar,
            allow_network=args.allow_network,
            rebuild=args.rebuild_raygui,
        )
        native_contract = None
        if args.observe_renderer_interval:
            native_contract = terrain_native_contract(
                args, platform_name=platform_name, source=raylib_source,
                include_directory=include_directory, library=library,
            )
        native_result = compile_native(
            generated,
            manifest,
            output=executable,
            include_directory=include_directory,
            library=library,
            raygui_include_directory=raygui_include_directory,
            raygui_library=raygui_library,
            platform_name=platform_name,
            raylib_configuration=args.raylib_configuration,
            cc=args.cc,
            optimization=args.optimization,
            native_sanitizer_flags=native_sanitizer_flags,
            # Keep mutable indexes and immutable entries variant-local first.
            # Cross-variant sharing needs its own concurrent-CAS proof.
            cache_root=output_root / "native-cache",
            cache_enabled=args.native_cache == "auto",
            jobs=args.native_jobs,
            observe_renderer_interval=args.observe_renderer_interval,
            retain_objects=args.benchmark_renderer,
        )
        print(
            "caxecraft: native cache "
            f"{native_result.object_hits} object hit(s), "
            f"{native_result.object_misses} miss(es), "
            f"link {'hit' if native_result.link_hit else 'miss'}"
        )
        stage_runtime_assets(executable.parent)
        stage_content_catalogs(executable.parent, runtime_pilot=args.piloscript)
        stage_user_folder(
            executable.parent,
            requested=args.user_folder,
            platform_name=platform_name,
            isolated=selected_pilot is not None,
        )
        print(f"caxecraft: built native executable at {executable}")
        if requested_snapshot is not None:
            final_snapshot = play_request_snapshot(
                args,
                platform_name=platform_name,
                selected_pilot=selected_pilot,
                native_sanitizer_flags=native_sanitizer_flags,
            )
            if final_snapshot.get("sha256") != requested_snapshot.get("sha256"):
                raise PlayFailure(
                    "Caxecraft build inputs changed while the build was running; "
                    "the executable was not published as reusable"
                )
            # The recorded content is current, but a compiler may have read other
            # bytes. This command can finish; the next one must not trust it.
            touched = touched_input(requested_identities, input_identities(play_build_inputs(args)))
            doubt = (
                "the C came from a borrowed Haxe server"
                if server_lease is not None and not server_lease.owned
                else f"written during the build: {touched}" if touched is not None else None
            )
            try:
                state = build_state(
                    request=requested_snapshot,
                    outputs=output_snapshot(generated, executable),
                    external_native_files=native_external_files(
                        include_directory=include_directory,
                        library=library,
                        raygui_include_directory=raygui_include_directory,
                        raygui_library=raygui_library,
                    ),
                )
                if doubt is None:
                    atomic_write_state(output_root / PLAY_BUILD_STATE, state)
            except BuildStateFailure as error:
                raise PlayFailure(str(error)) from error
            print(
                f"caxecraft: published unchanged-build state at {output_root / PLAY_BUILD_STATE}"
                if doubt is None
                else f"caxecraft: unchanged-build state not kept; {doubt}"
            )
        if args.build_only:
            return 0
        if args.agent_session:
            print("caxecraft: live agent session ready; send one JSON envelope per line", flush=True)
            return run_agent_session(executable, args.agent_record_dir, args.raylib_configuration)
        if selected_pilot is not None:
            static_coverage = None
            if args.observe_renderer_interval:
                if native_contract is None:
                    raise PlayFailure("terrain observation lost its native build contract")
                static_coverage = terrain_build_coverage(
                    args, generated=generated, manifest=manifest, executable=executable,
                    include_directory=include_directory, raygui_include_directory=raygui_include_directory,
                    platform_name=platform_name, native_sanitizer_flags=native_sanitizer_flags,
                    native_contract=native_contract, native_result=native_result, output_root=output_root,
                )
            benchmark_plan = None
            benchmark_pins = None
            benchmark_content = None
            if args.benchmark_renderer:
                from dev_native_cache import verify_native_objects
                if requested_snapshot is None:
                    raise PlayFailure("renderer benchmark requires its original build request")
                benchmark_plan = native_compile_plan(
                    generated, manifest, include_directory=include_directory,
                    raygui_include_directory=raygui_include_directory, platform_name=platform_name,
                    optimization=args.optimization, native_sanitizer_flags=native_sanitizer_flags,
                    observe_renderer_interval=args.observe_renderer_interval,
                )
                with reported_phase("native object check before pilots"):
                    benchmark_pins = verify_native_objects(
                        objects=native_result.objects, sources=benchmark_plan.sources, compiler=args.cc,
                        compile_flags=benchmark_plan.compile_flags, include_roots=benchmark_plan.include_roots,
                        dependency_roots=benchmark_plan.dependency_roots,
                    )
                benchmark_content = inventory_inputs((InputPath("runtime-content", executable.parent / "content"),))
                renderer_benchmark_binding(
                    output_root=output_root, generated=generated, executable=executable,
                    request=requested_snapshot, content=benchmark_content, plan=benchmark_plan,
                    native_result=native_result, static_coverage=static_coverage,
                )
            reports: list[dict[str, object]] = []
            screenshot_hashes: list[str] = []
            supporting_hashes: dict[str, list[str]] = {}
            compiler_version = tool_version(args.cc)
            width = 0
            height = 0
            repetitions = 7 if args.benchmark_renderer else 2
            pilots_started = time.monotonic()
            for repeat in range(repetitions):
                # Each repeat starts without worlds from the previous repeat, so
                # determinism compares two independent journeys.
                stage_user_folder(
                    executable.parent,
                    requested=args.user_folder,
                    platform_name=platform_name,
                    isolated=True,
                )
                report, width, height, screenshot_hash, sample_supporting_hashes = run_pilot_sample(
                    executable=executable,
                    pilot=selected_pilot,
                    platform_name=platform_name,
                    raylib_configuration=args.raylib_configuration,
                    renderer=args.renderer,
                    benchmark_renderer=args.benchmark_renderer,
                    sanitizers=args.sanitizers,
                    cc=args.cc,
                    compiler_version=compiler_version,
                    label=f"Caxecraft {selected_pilot} graphical pilot run {repeat + 1}",
                    observe_renderer_interval=args.observe_renderer_interval,
                )
                if static_coverage is not None:
                    report["staticTerrainCoverage"] = static_coverage.summary()
                reports.append(report)
                screenshot_hashes.append(screenshot_hash)
                for name, digest in sample_supporting_hashes.items():
                    supporting_hashes.setdefault(name, []).append(digest)
            if args.benchmark_renderer:
                print(f"caxecraft: {repetitions} pilot runs took {time.monotonic() - pilots_started:.1f}s", flush=True)

            if static_coverage is not None:
                # Hold all samples until the same source/library/executable inputs
                # still verify; do not rebuild the AST for each repeated pilot.
                with reported_phase("terrain coverage recheck after pilots"):
                    static_coverage.verify(native_contract=terrain_native_contract(
                        args, platform_name=platform_name, source=raylib_source,
                        include_directory=include_directory, library=library,
                    ))
            semantic_reports: list[dict[str, object]] = []
            for report in reports:
                comparable = dict(report)
                comparable.pop("benchmarkSample", None)
                semantic_reports.append(comparable)
            for index, report in enumerate(semantic_reports[1:], start=2):
                if semantic_reports[0] != report:
                    first = json.dumps(semantic_reports[0], ensure_ascii=False, indent=2, sort_keys=True).splitlines()
                    other = json.dumps(report, ensure_ascii=False, indent=2, sort_keys=True).splitlines()
                    difference = "\n".join(
                        difflib.unified_diff(first, other, fromfile="pilot-run-1", tofile=f"pilot-run-{index}", lineterm="")
                    )
                    raise PlayFailure(f"repeated native pilot semantic evidence drifted:\n{difference}")
            if len(set(screenshot_hashes)) != 1:
                raise PlayFailure("repeated native pilot review screenshots differed byte-for-byte")
            for name, hashes in supporting_hashes.items():
                if len(set(hashes)) != 1:
                    raise PlayFailure(f"repeated native pilot supporting screenshot {name!r} differed byte-for-byte")

            final_report = reports[0]
            if args.benchmark_renderer:
                samples = [report.pop("benchmarkSample") for report in reports]
                terrain = [sample["terrainMicroseconds"] for sample in samples]
                update = [sample["updateMicroseconds"] for sample in samples]
                preparation = [sample["preparationMicroseconds"] for sample in samples]
                measured_frames = samples[0]["measuredFrames"]
                if any(sample["measuredFrames"] != measured_frames for sample in samples):
                    raise PlayFailure("renderer benchmark samples used different measured frame counts")
                terrain_median = statistics.median(terrain)
                update_median = statistics.median(update)
                preparation_median = statistics.median(preparation)
                final_report["benchmark"] = {
                    "measurementKind": "instrumented-correctness" if args.observe_renderer_interval else "timing",
                    "clock": "raylib-monotonic-time",
                    "warmupFrames": 2,
                    "sampleCount": repetitions,
                    "measuredFramesPerSample": measured_frames,
                    "terrainMicroseconds": terrain,
                    "terrainMedianMicroseconds": terrain_median,
                    "terrainMedianMicrosecondsPerFrame": terrain_median / measured_frames,
                    "updateMicroseconds": update,
                    "updateMedianMicroseconds": update_median,
                    "updateMedianMicrosecondsPerFrame": update_median / measured_frames,
                    "preparationMicroseconds": preparation,
                    "preparationMedianMicroseconds": preparation_median,
                    "preparationMedianMicrosecondsPerFrame": preparation_median / measured_frames,
                    "reviewScreenshotSha256": screenshot_hashes[0],
                }
            if args.benchmark_renderer:
                if benchmark_plan is None or benchmark_pins is None or benchmark_content is None:
                    raise PlayFailure("renderer benchmark lost its original native evidence")
                with reported_phase("build input recheck after pilots"):
                    final_request = play_request_snapshot(
                        args, platform_name=platform_name, selected_pilot=selected_pilot,
                        native_sanitizer_flags=native_sanitizer_flags,
                    )
                    if final_request != requested_snapshot:
                        raise PlayFailure("renderer benchmark inputs changed during pilots")
                    benchmark_pins.verify()
                binding = renderer_benchmark_binding(
                    output_root=output_root, generated=generated, executable=executable,
                    request=final_request, content=benchmark_content, plan=benchmark_plan,
                    native_result=native_result, static_coverage=static_coverage,
                )
                binding_path = output_root / "renderer-benchmark-binding.json"
                atomic_write_state(binding_path, binding)
                final_report["benchmarkBindingSha256"] = sha256_file(binding_path)
            report_path = executable.parent / "caxecraft-pilot-report.json"
            report_path.write_text(
                json.dumps(final_report, ensure_ascii=False, indent=2, sort_keys=True) + "\n",
                encoding="utf-8",
                newline="\n",
            )
            print(
                f"caxecraft: {selected_pilot} graphical pilot passed "
                f"({width}x{height} presented framebuffer, {repetitions} identical semantic runs, "
                f"and a bounded process timeout; report {report_path})"
            )
            return 0
        print("caxecraft: launching; press Q to quit")
        return subprocess.run([str(executable)], cwd=executable.parent, check=False).returncode
    except KeyboardInterrupt:
        stopped = (False if server_failure_handled else
                   stop_server_for_failure())
        suffix = "; stopped the owned Haxe server" if stopped else ""
        print(f"caxecraft: interrupted{suffix}", file=sys.stderr)
        return 130
    except (
        OSError,
        UnicodeError,
        BuildStateFailure,
        GenerationFailure,
        HaxeServerFailure,
        NativeCacheFailure,
        CoverageFailure,
        NativeContractFailure,
        provision.ProvisionFailure,
        PlayFailure,
    ) as error:
        if not server_failure_handled:
            stop_server_for_failure()
        print(f"caxecraft: ERROR: {error}", file=sys.stderr)
        return 1
    finally:
        if server_request_lock is not None:
            server_request_lock.__exit__(None, None, None)
        if variant_lock is not None:
            variant_lock.__exit__(None, None, None)


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
