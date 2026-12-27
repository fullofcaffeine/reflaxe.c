#!/usr/bin/env python3
"""Validate Caxecraft's pictures, models, and sounds without extra libraries.

With ``--refresh-sounds`` the program first writes the present file digests into
the sound records of the manifest. ``npm run caxecraft:sounds:refresh`` uses it
after the synthesizer wrote new files.
"""

from __future__ import annotations

import cmath
import hashlib
import json
import math
import re
import shutil
import struct
import sys
import tempfile
import zlib
from dataclasses import dataclass
from datetime import date
from pathlib import Path, PurePosixPath
from typing import Any, Callable


CASE = Path(__file__).resolve().parent
ASSET_ROOT = CASE / "assets"
PACKAGE_MANIFEST = CASE / "caxecraft.package.json"
RUNTIME_CONTENT = CASE / "packs/caxecraft/base/content.json"
FONT_CHARACTERS = CASE / "src/caxecraft/app/UiFontFile.hx"
FONT_RANGE_RE = re.compile(r"addRange\(characters, 0x([0-9A-F]+), 0x([0-9A-F]+)\);")
# Every file with words that a player can read. The game draws them with one font.
TEXT_PATTERNS = ("locales/*.json", "campaigns/**/*.json", "packs/**/*.json", "scenarios/**/*.caxemap")
FONT_RIGHTS = "atkinson-hyperlegible"
PNG_SIGNATURE = b"\x89PNG\r\n\x1a\n"
VOX_SIGNATURE = b"VOX "
SHA256_RE = re.compile(r"^[0-9a-f]{64}$")
ID_RE = re.compile(r"^[a-z0-9]+(?:-[a-z0-9]+)*$")
ARTIFACT_ID_RE = re.compile(
    r"^exec-[0-9a-f]{8}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{4}-[0-9a-f]{12}$"
)
REQUIRED_ASSET_IDS = frozenset(
    {
        "adventure-characters",
        "adventure-items",
        "adventure-terrain",
        "boundary-boulder-model",
        "boundary-root-model",
        "boundary-thicket-model",
        "caxecraft-wordmark",
        "cutscene-editor",
        "entities",
        "field-note-open-model",
        "field-note-opening-model",
        "field-note-model",
        "forge-relay-active-model",
        "forge-relay-model",
        "forge-relay-switching-model",
        "gate-winch-active-model",
        "gate-winch-model",
        "gate-winch-turning-model",
        "vault-glyph-flame-active-model",
        "vault-glyph-flame-model",
        "vault-glyph-flame-lighting-model",
        "vault-glyph-leaf-active-model",
        "vault-glyph-leaf-model",
        "vault-glyph-leaf-lighting-model",
        "vault-glyph-moon-active-model",
        "vault-glyph-moon-model",
        "vault-glyph-moon-lighting-model",
        "vault-glyph-river-active-model",
        "vault-glyph-river-model",
        "vault-glyph-river-lighting-model",
        "vault-gate-wave-model",
        "vault-wave-dark-model",
        "vault-wave-lit-model",
        "hud",
        "items",
        "ivvy",
        "editor-icons",
        "flying-wing",
        "running-boot",
        "terrain",
        "title-panorama",
        "ui-font",
        "ui-font-license",
    }
)
SOUND_TOOL = CASE / "tools/CaxecraftSounds.hx"
SOUND_CUE_SHEET_PATH = "sounds/cues.json"
# One record shape for each file that a tool or a person made. ``path`` is this
# manifest's name for the file. Facts of one kind of file go under ``details``.
PROVENANCE_FIELDS = frozenset(
    {
        "id", "purpose", "kind", "path", "sha256", "madeBy", "input",
        "reproducible", "createdAt", "rights", "review", "details",
    }
)
REVIEW_DECISIONS = frozenset({"pending", "keep", "change", "remove"})
REQUIRED_GENERATION_RECORD_IDS = frozenset(
    {
        "adventure-characters",
        "adventure-items",
        "adventure-terrain",
        "boundary-vegetation-models",
        "cutscene-editor",
        "entities",
        "field-note-model",
        "forge-relay-model",
        "gate-winch-model",
        "vault-glyph-models",
        "vault-wave-models",
        "hud",
        "items",
        "ivvy",
        "panorama",
        "editor-icons",
        "flying-wing",
        "running-boot",
        "terrain",
        "wordmark",
    }
)
EXPECTED_SUPPORT_FILES = frozenset({"README.md", "manifest.json"})
IVVY_PRIVATE_REFERENCE = (
    "Private user-provided family-cat photograph used only as visual reference; "
    "not included in or distributed from this repository."
)
CUTSCENE_EDITOR_REFERENCE = (
    "Existing repository HUD and Adventure-item atlases used only as visual-style "
    "references; neither was an edit target."
)
ITEMS_EDIT_REFERENCE = (
    "The checked-in items atlas was the sole edit target and visual-style reference."
)
ENTITIES_EDIT_REFERENCE = (
    "The checked-in 4x4 entity atlas was a visual-style and scale reference for the new "
    "Fallskeeper row; its existing sixteen cells were not edit targets."
)
FORGE_RELAY_REFERENCE = (
    "Duke Nukem 3D voxel replacements were reviewed only for the proven "
    "flat-sprite-to-volume technique; no model, palette, source code, or game asset was copied."
)
FIELD_NOTE_REFERENCE = (
    "The existing Caxecraft field-note atlas cell supplied the prop identity and original "
    "teal, copper, and cream art direction. No external game asset was copied."
)
DETERMINISTIC_VOX_RECORD_IDS = frozenset(
    {
        "boundary-vegetation-models",
        "field-note-model",
        "forge-relay-model",
        "gate-winch-model",
        "vault-glyph-models",
        "vault-wave-models",
    }
)
# Pictures whose dots are written as letters in tools/CaxecraftPictures.hx.
DETERMINISTIC_PICTURE_RECORD_IDS = frozenset({"editor-icons", "flying-wing", "running-boot"})
EDITOR_ICONS_REFERENCE = (
    "The approved drawings of the editor supplied only the ideas. "
    "No pixels were copied and no external game asset was used."
)
MOVEMENT_MARK_REFERENCE = (
    "The checked-in HUD atlas supplied only the dark outline and the warm palette direction. "
    "No pixels were copied and no external game asset was used."
)
EXPECTED_GRID_CELLS = {
    "adventure-characters": (
        "haxirio-front", "haxirio-three-quarter", "haxirio-side", "haxirio-back",
        "ceesh-front", "ceesh-three-quarter", "ceesh-side", "ceesh-back",
        "browser-front", "browser-three-quarter", "browser-side", "browser-back",
        "browser-roar", "browser-charge", "browser-tail-sweep", "browser-stunned",
    ),
    "adventure-items": (
        "tideweave-suit-folded", "tideweave-helmet", "tideweave-air-canister", "tideweave-suit-pickup",
        "bounds-ward", "inlining-spark", "zero-cost-charm", "cleanup-crest",
        "glyph-wave", "glyph-leaf", "glyph-ember", "glyph-forge",
        "bridge-input", "bridge-routing-elbow", "checkpoint", "ceesh-scroll",
    ),
    "adventure-terrain": (
        "snow-top", "snow-side", "ancient-ice", "frost-stone",
        "ash-top", "ash-side", "charred-basalt", "ember-rock",
        "pine-canopy", "snowy-pine-canopy", "dark-pine-bark", "submerged-ruin-stone",
        "castle-slate", "fortress-brick", "teal-copper-roof", "bridge-rune-tile",
    ),
    "cutscene-editor": (
        "camera-anchor", "camera-look-target", "camera-dolly-path", "camera-follow",
        "hard-cut", "smooth-blend", "fade-to-black", "timed-hold",
        "actor-position", "actor-move", "actor-look", "dialogue-subtitle",
        "music", "sound-effect", "branch", "skip-fast-forward",
    ),
    "entities": (
        "moss-front", "moss-three-quarter", "moss-side", "moss-back",
        "nia-front", "nia-three-quarter", "nia-side", "nia-back",
        "mossling-front", "mossling-three-quarter", "mossling-side", "mossling-back",
        "ember-wisp-front", "ember-wisp-three-quarter", "ember-wisp-side", "ember-wisp-back",
        "fallskeeper-front", "fallskeeper-three-quarter", "fallskeeper-side", "fallskeeper-back",
    ),
    "hud": (
        "health-full", "health-half", "health-empty", "armor",
        "stamina-full", "stamina-empty", "food-full", "food-empty",
        "hotbar-normal", "hotbar-selected", "hotbar-locked", "backpack",
        "crosshair", "dialogue", "quest-marker", "damage-indicator",
    ),
    "items": (
        "grass-block", "soil-block", "slate-stone", "oak-log",
        "wood-pick", "stone-axe", "stone-shovel", "copper-sword",
        "amber-shard", "copper-nugget", "berries", "bread",
        "map", "lantern", "sand-block", "quest-token",
    ),
    "ivvy": (
        "sit-front", "sit-three-quarter", "stand-side", "stand-back",
        "walk-front", "walk-three-quarter", "walk-side", "hop",
        "point-secret", "sniff-drop", "retrieve-drop", "checkpoint-purr",
        "bubble-collar", "cover", "sleep", "victory",
    ),
    "editor-icons": ("worlds", "save", "rename", "play", "undo", "redo", "hand", "more"),
    "flying-wing": ("flying-wing",),
    "running-boot": ("running-boot",),
    "terrain": (
        "meadow-grass-top", "grass-side", "rich-soil", "slate-stone",
        "river-sand", "teal-water", "bark-side", "log-top",
        "leafy-canopy", "oak-planks", "field-cobble", "clay-brick",
        "charcoal-ore", "copper-ore", "amber-crystal-ore", "foundation-rock",
    ),
}


class AssetValidationError(RuntimeError):
    pass


@dataclass(frozen=True)
class PngInfo:
    width: int
    height: int
    alpha: bool


@dataclass(frozen=True)
class VoxInfo:
    width: int
    height: int
    depth: int
    voxel_count: int


def fail(message: str) -> None:
    raise AssetValidationError(message)


def require_object(value: Any, label: str) -> dict[str, Any]:
    if not isinstance(value, dict):
        fail(f"{label} must be an object")
    return value


def require_array(value: Any, label: str) -> list[Any]:
    if not isinstance(value, list):
        fail(f"{label} must be an array")
    return value


def require_string(value: Any, label: str) -> str:
    if not isinstance(value, str) or not value:
        fail(f"{label} must be a non-empty string")
    return value


def require_id(value: Any, label: str) -> str:
    identifier = require_string(value, label)
    if ID_RE.fullmatch(identifier) is None:
        fail(f"{label} is not a lowercase kebab-case identifier: {identifier!r}")
    return identifier


def require_positive_int(value: Any, label: str) -> int:
    if not isinstance(value, int) or isinstance(value, bool) or value <= 0:
        fail(f"{label} must be a positive integer")
    return value


def require_safe_path(value: Any, label: str) -> PurePosixPath:
    raw = require_string(value, label)
    if "\\" in raw:
        fail(f"{label} must use forward slashes")
    path = PurePosixPath(raw)
    if (
        path.is_absolute()
        or path.as_posix() != raw
        or not path.parts
        or any(part in ("", ".", "..") for part in path.parts)
    ):
        fail(f"{label} is not a normalized relative path: {raw!r}")
    return path


def sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as handle:
        for chunk in iter(lambda: handle.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def png_info(path: Path, asset_root: Path) -> PngInfo:
    payload = path.read_bytes()
    if not payload.startswith(PNG_SIGNATURE):
        fail(f"asset is not a PNG: {path.relative_to(asset_root).as_posix()}")

    offset = len(PNG_SIGNATURE)
    width: int | None = None
    height: int | None = None
    color_type: int | None = None
    has_transparency_chunk = False
    saw_end = False
    chunk_index = 0
    chunk_counts: dict[bytes, int] = {}
    exif_payload: bytes | None = None
    while offset < len(payload):
        if offset + 12 > len(payload):
            fail(f"truncated PNG chunk in {path.relative_to(asset_root).as_posix()}")
        length = struct.unpack_from(">I", payload, offset)[0]
        chunk_type = payload[offset + 4 : offset + 8]
        data_start = offset + 8
        data_end = data_start + length
        crc_end = data_end + 4
        if crc_end > len(payload):
            fail(f"truncated PNG data in {path.relative_to(asset_root).as_posix()}")
        expected_crc = struct.unpack_from(">I", payload, data_end)[0]
        actual_crc = zlib.crc32(chunk_type)
        actual_crc = zlib.crc32(payload[data_start:data_end], actual_crc) & 0xFFFFFFFF
        if actual_crc != expected_crc:
            fail(f"PNG CRC mismatch in {path.relative_to(asset_root).as_posix()}")

        chunk_counts[chunk_type] = chunk_counts.get(chunk_type, 0) + 1
        if chunk_type not in {b"IHDR", b"sRGB", b"eXIf", b"IDAT", b"IEND"}:
            fail(
                "asset PNG contains an unowned ancillary or palette chunk "
                f"{chunk_type!r}: {path.relative_to(asset_root).as_posix()}"
            )

        if chunk_index == 0 and chunk_type != b"IHDR":
            fail(f"PNG does not begin with IHDR: {path.relative_to(asset_root).as_posix()}")
        if chunk_type == b"IHDR":
            if length != 13 or width is not None:
                fail(f"invalid PNG IHDR in {path.relative_to(asset_root).as_posix()}")
            width, height, bit_depth, color_type, compression, filtering, interlace = struct.unpack(
                ">IIBBBBB", payload[data_start:data_end]
            )
            if bit_depth != 8 or compression != 0 or filtering != 0 or interlace != 0:
                fail(
                    "asset PNG must be non-interlaced 8-bit with standard compression/filtering: "
                    f"{path.relative_to(asset_root).as_posix()}"
                )
        elif chunk_type == b"tRNS":
            has_transparency_chunk = True
        elif chunk_type == b"sRGB":
            if length != 1 or payload[data_start:data_end] != b"\x00":
                fail(f"asset PNG has a nonstandard sRGB intent: {path.relative_to(asset_root).as_posix()}")
        elif chunk_type == b"eXIf":
            exif_payload = payload[data_start:data_end]
        elif chunk_type == b"IEND":
            if length != 0:
                fail(f"invalid PNG IEND in {path.relative_to(asset_root).as_posix()}")
            saw_end = True
            offset = crc_end
            break

        offset = crc_end
        chunk_index += 1

    if not saw_end or offset != len(payload) or width is None or height is None or color_type is None:
        fail(f"incomplete PNG structure in {path.relative_to(asset_root).as_posix()}")
    if (
        chunk_counts.get(b"IHDR") != 1
        or chunk_counts.get(b"sRGB") != 1
        or chunk_counts.get(b"eXIf") != 1
        or chunk_counts.get(b"IEND") != 1
        or chunk_counts.get(b"IDAT", 0) < 1
        or exif_payload != minimal_dimension_exif(width, height)
    ):
        fail(
            "asset PNG metadata must be the exact minimal sRGB/dimension profile: "
            f"{path.relative_to(asset_root).as_posix()}"
        )
    return PngInfo(width, height, color_type in (4, 6) or has_transparency_chunk)


def vox_info(path: Path, asset_root: Path) -> VoxInfo:
    """Read the bounded MagicaVoxel facts that the runtime model contract uses."""
    payload = path.read_bytes()
    rendered = path.relative_to(asset_root).as_posix()
    if len(payload) < 20 or payload[:4] != VOX_SIGNATURE:
        fail(f"asset is not a MagicaVoxel file: {rendered}")
    version = struct.unpack_from("<I", payload, 4)[0]
    if version not in (150, 200) or payload[8:12] != b"MAIN":
        fail(f"unsupported MagicaVoxel header: {rendered}")
    main_size, child_size = struct.unpack_from("<II", payload, 12)
    offset = 20 + main_size
    if offset + child_size != len(payload):
        fail(f"MagicaVoxel MAIN byte count is wrong: {rendered}")
    end = len(payload)
    dimensions: tuple[int, int, int] | None = None
    voxel_count: int | None = None
    while offset < end:
        if offset + 12 > end:
            fail(f"truncated MagicaVoxel chunk: {rendered}")
        chunk = payload[offset : offset + 4]
        content_size, children_size = struct.unpack_from("<II", payload, offset + 4)
        content_start = offset + 12
        content_end = content_start + content_size
        next_offset = content_end + children_size
        if next_offset > end:
            fail(f"truncated MagicaVoxel data: {rendered}")
        if chunk == b"SIZE":
            if content_size != 12 or dimensions is not None:
                fail(f"invalid MagicaVoxel SIZE chunk: {rendered}")
            dimensions = struct.unpack_from("<III", payload, content_start)
        elif chunk == b"XYZI":
            if content_size < 4 or voxel_count is not None:
                fail(f"invalid MagicaVoxel XYZI chunk: {rendered}")
            voxel_count = struct.unpack_from("<I", payload, content_start)[0]
            if content_size != 4 + voxel_count * 4:
                fail(f"MagicaVoxel voxel count is wrong: {rendered}")
        offset = next_offset
    if dimensions is None or voxel_count is None or voxel_count == 0:
        fail(f"MagicaVoxel model is incomplete: {rendered}")
    return VoxInfo(dimensions[0], dimensions[2], dimensions[1], voxel_count)


@dataclass(frozen=True)
class SoundLimits:
    """The accepted limits for one short sound.

    They protect a child's ears and small speakers. They are a project choice and
    not a hearing standard. ``dBFS`` counts decibels below the loudest value that
    the file format can hold, so a smaller number is quieter.
    """

    peak: float = -8.0
    loudest_window: float = -12.0
    quietest_window: float = -26.0
    attack_milliseconds: float = 4.0
    above_4_khz_percent: float = 10.0
    below_200_hz_percent: float = 60.0


# A sound that a player hears very often must be quieter.
SOUND_LIMITS = {"menu": SoundLimits(peak=-12.0)}
SOUND_SAMPLE_RATE = 22_050


@dataclass(frozen=True)
class SoundMeasurement:
    """What one sound file contains, in the units of ``SoundLimits``."""

    samples: int
    first: int
    last: int
    peak: float
    loudest_window: float
    attack_milliseconds: float
    above_4_khz_percent: float
    below_200_hz_percent: float


def decibels(value: float) -> float:
    return 20.0 * math.log10(max(value, 1e-9))


def frequency_powers(samples: list[float]) -> list[float]:
    """Return the power at each frequency with a plain fast Fourier transform."""

    size = 1
    while size < len(samples):
        size *= 2

    def transform(values: list[complex]) -> list[complex]:
        count = len(values)
        if count == 1:
            return values
        even = transform(values[::2])
        odd = transform(values[1::2])
        half = count // 2
        result = [0j] * count
        for index in range(half):
            turned = cmath.exp(-2j * math.pi * index / count) * odd[index]
            result[index] = even[index] + turned
            result[index + half] = even[index] - turned
        return result

    padded = [complex(value) for value in samples] + [0j] * (size - len(samples))
    return [abs(value) ** 2 for value in transform(padded)[: size // 2]]


def measure_sound(payload: bytes, label: str) -> SoundMeasurement:
    """Read one WAV file of the only admitted format and measure it."""

    if len(payload) < 44 or payload[:4] != b"RIFF" or payload[8:16] != b"WAVEfmt ":
        fail(f"sound is not a plain WAV file: {label}")
    riff_size = struct.unpack_from("<I", payload, 4)[0]
    format_size, encoding, channels, rate, byte_rate, frame_bytes, bits = struct.unpack_from(
        "<IHHIIHH", payload, 16
    )
    if (format_size, encoding, channels, rate, byte_rate, frame_bytes, bits) != (
        16, 1, 1, SOUND_SAMPLE_RATE, SOUND_SAMPLE_RATE * 2, 2, 16
    ):
        fail(f"sound must be mono, 16-bit, and {SOUND_SAMPLE_RATE} Hz: {label}")
    data_size = struct.unpack_from("<I", payload, 40)[0]
    if (
        payload[36:40] != b"data"
        or data_size == 0
        or data_size % 2
        or 44 + data_size != len(payload)
        or riff_size + 8 != len(payload)
    ):
        fail(f"sound has extra or missing bytes: {label}")
    raw = struct.unpack_from(f"<{data_size // 2}h", payload, 44)
    samples = [value / 32768.0 for value in raw]
    peak = max(abs(value) for value in samples)
    if peak == 0.0:
        fail(f"sound is silent: {label}")

    # The ear judges loudness over a short time, so take the loudest 50 ms.
    window = min(len(samples), SOUND_SAMPLE_RATE // 20)
    step = max(1, window // 10)
    loudest = max(
        math.sqrt(sum(value * value for value in samples[start : start + window]) / window)
        for start in range(0, len(samples) - window + 1, step)
    )

    # Time from one tenth to nine tenths of the peak, seen through a 2 ms window.
    envelope = [
        max(abs(value) for value in samples[max(0, start - 22) : start + 22])
        for start in range(0, len(samples), 11)
    ]
    begins = next(index for index, value in enumerate(envelope) if value >= 0.1 * peak)
    arrives = next(index for index, value in enumerate(envelope) if value >= 0.9 * peak)

    powers = frequency_powers(samples)
    total = sum(powers)
    hertz_per_step = SOUND_SAMPLE_RATE / (2 * len(powers))
    above = sum(power for index, power in enumerate(powers) if index * hertz_per_step >= 4_000)
    below = sum(power for index, power in enumerate(powers) if index * hertz_per_step < 200)
    return SoundMeasurement(
        samples=len(samples),
        first=raw[0],
        last=raw[-1],
        peak=decibels(peak),
        loudest_window=decibels(loudest),
        attack_milliseconds=(arrives - begins) * 11 * 1000 / SOUND_SAMPLE_RATE,
        above_4_khz_percent=100 * above / total,
        below_200_hz_percent=100 * below / total,
    )


def check_sound(payload: bytes, cue: str) -> SoundMeasurement:
    """Measure one sound and reject it when it breaks a limit."""

    limits = SOUND_LIMITS.get(cue, SoundLimits())
    found = measure_sound(payload, cue)
    problems = {
        "does not start and end at zero": found.first != 0 or found.last != 0,
        f"peak is above {limits.peak} dBFS": found.peak > limits.peak,
        f"loudest 50 ms are above {limits.loudest_window} dBFS": (
            found.loudest_window > limits.loudest_window
        ),
        f"loudest 50 ms are below {limits.quietest_window} dBFS": (
            found.loudest_window < limits.quietest_window
        ),
        f"starts faster than {limits.attack_milliseconds} ms": (
            found.attack_milliseconds < limits.attack_milliseconds
        ),
        f"more than {limits.above_4_khz_percent}% of the energy is above 4 kHz": (
            found.above_4_khz_percent > limits.above_4_khz_percent
        ),
        f"more than {limits.below_200_hz_percent}% of the energy is below 200 Hz": (
            found.below_200_hz_percent > limits.below_200_hz_percent
        ),
    }
    for problem, present in problems.items():
        if present:
            fail(f"sound {cue} {problem}: {found}")
    return found


def validate_provenance(asset: dict[str, Any], label: str, asset_root: Path) -> None:
    """Check the fields that say who made a file, from what, and who reviewed it."""

    if set(asset) != PROVENANCE_FIELDS:
        fail(f"{label} must have exactly the agreed provenance fields")
    require_string(asset["purpose"], f"{label}.purpose")
    made_by = require_object(asset["madeBy"], f"{label}.madeBy")
    if set(made_by) != {"tool", "version", "toolSha256"}:
        fail(f"{label}.madeBy must name tool, version, and toolSha256")
    tool = require_string(made_by["tool"], f"{label}.madeBy.tool")
    require_string(made_by["version"], f"{label}.madeBy.version")
    source = require_object(asset["input"], f"{label}.input")
    if set(source) not in ({"path", "sha256"}, {"text", "sha256"}):
        fail(f"{label}.input must be one path or one text with its digest")
    if "path" in source:
        relative = require_safe_path(source["path"], f"{label}.input.path")
        input_path = asset_root.joinpath(*relative.parts)
        if input_path.is_symlink() or not input_path.is_file():
            fail(f"{label}.input.path is missing: {relative.as_posix()}")
        input_digest = sha256(input_path)
    else:
        text = require_string(source["text"], f"{label}.input.text")
        input_digest = hashlib.sha256(text.encode("utf-8")).hexdigest()
    if source["sha256"] != input_digest:
        fail(f"{label}.input.sha256 is stale")
    if not isinstance(asset["reproducible"], bool):
        fail(f"{label}.reproducible must be true or false")
    if asset["reproducible"] and (
        tool != SOUND_TOOL.relative_to(CASE).as_posix() or made_by["toolSha256"] != sha256(SOUND_TOOL)
    ):
        fail(f"{label}.madeBy.toolSha256 is stale")
    require_date(asset["createdAt"], f"{label}.createdAt")
    review = require_object(asset["review"], f"{label}.review")
    if set(review) != {"by", "decision", "date"} or review["decision"] not in REVIEW_DECISIONS:
        fail(f"{label}.review must have by, a known decision, and date")
    if review["decision"] == "pending":
        if review["by"] is not None or review["date"] is not None:
            fail(f"{label}.review is pending, so it has no reviewer and no date")
    else:
        require_string(review["by"], f"{label}.review.by")
        require_date(review["date"], f"{label}.review.date")
    if review["decision"] == "remove":
        fail(f"{label} still ships although its review says remove")


def require_date(value: Any, label: str) -> None:
    try:
        date.fromisoformat(require_string(value, label))
    except ValueError:
        fail(f"{label} must be a date like 2026-12-24")


def validate_sound_asset(asset: dict[str, Any], label: str, asset_root: Path, path: Path) -> None:
    """Check one sound file or the cue sheet that describes all sounds."""

    validate_provenance(asset, label, asset_root)
    details = require_object(asset["details"], f"{label}.details")
    if path.suffix == ".json":
        if asset["kind"] != "sound-cue-sheet" or asset["path"] != SOUND_CUE_SHEET_PATH or details:
            fail(f"{label} is not the one sound cue sheet")
        return
    cue = path.stem
    if asset["kind"] != "sound-effect" or asset["id"] != f"sound-{cue}":
        fail(f"{label} has the wrong kind or ID for {asset['path']}")
    if asset["input"].get("path") != SOUND_CUE_SHEET_PATH or asset["reproducible"] is not True:
        fail(f"{label} must be reproducible from {SOUND_CUE_SHEET_PATH}")
    found = check_sound(path.read_bytes(), cue)
    if details != sound_details(found):
        fail(f"{label}.details differs from the file")


def sound_details(found: SoundMeasurement) -> dict[str, int]:
    return {
        "sampleRateHertz": SOUND_SAMPLE_RATE,
        "channels": 1,
        "bitsPerSample": 16,
        "sampleCount": found.samples,
    }


def read_cue_sheet(asset_root: Path) -> dict[str, Any]:
    return require_object(
        json.loads((asset_root / SOUND_CUE_SHEET_PATH).read_text(encoding="utf-8")), "cue sheet"
    )


def required_sound_ids(asset_root: Path) -> set[str]:
    """The sheet names the sounds, and each one needs a record. The game code checks the sheet."""

    cues = require_array(read_cue_sheet(asset_root).get("cues"), "cue sheet.cues")
    return {"sound-cues"} | {
        "sound-" + require_string(require_object(cue, "cue").get("id"), "cue.id") for cue in cues
    }


def validate_sound_closure(asset_root: Path, sound_paths: set[str]) -> None:
    """Every cue has one file, every file has one cue, and every effect exists."""

    sheet = read_cue_sheet(asset_root)
    cue_paths = {
        require_string(require_object(cue, "cue").get("file"), "cue.file")
        for cue in require_array(sheet.get("cues"), "cue sheet.cues")
    }
    if cue_paths != sound_paths:
        fail(f"cue sheet and sound files differ: {sorted(cue_paths ^ sound_paths)}")
    content = require_object(json.loads(RUNTIME_CONTENT.read_text(encoding="utf-8")), "runtime content")
    known = {effect["id"] for effect in require_array(content.get("effects"), "content.effects")}
    for binding in require_array(sheet.get("effects"), "cue sheet.effects"):
        effect = require_object(binding, "cue sheet.effect").get("effect")
        if effect not in known:
            fail(f"cue sheet names an effect that the content pack lacks: {effect}")


def refresh_sound_records() -> None:
    """Write present digests into the sound records.

    A review is about exact bytes. A changed file therefore gets a new date and
    waits for a new review; an unchanged file keeps both.
    """

    asset_root = ASSET_ROOT
    manifest = json.loads((asset_root / "manifest.json").read_text(encoding="utf-8"))
    sheet_digest = sha256(asset_root / SOUND_CUE_SHEET_PATH)
    for asset in manifest["assets"]:
        if asset["kind"] not in ("sound-effect", "sound-cue-sheet"):
            continue
        path = asset_root / asset["path"]
        digest = sha256(path)
        if digest != asset["sha256"]:
            asset["sha256"] = digest
            asset["createdAt"] = date.today().isoformat()
            asset["review"] = {"by": None, "decision": "pending", "date": None}
        if asset["kind"] == "sound-effect":
            asset["madeBy"]["toolSha256"] = sha256(SOUND_TOOL)
            asset["input"]["sha256"] = sheet_digest
            asset["details"] = sound_details(measure_sound(path.read_bytes(), asset["id"]))
    write_manifest(asset_root, manifest)

    # The package manifest repeats length and digest of each file that travels.
    package = json.loads(PACKAGE_MANIFEST.read_text(encoding="utf-8"))
    for entry in package["entries"]:
        if entry["path"].startswith("assets/sounds/"):
            path = CASE / entry["path"]
            entry["byteLength"] = path.stat().st_size
            entry["sha256"] = sha256(path)
    PACKAGE_MANIFEST.write_text(
        json.dumps(package, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )


def minimal_dimension_exif(width: int, height: int) -> bytes:
    """Exact big-endian TIFF payload produced by the reviewed pack normalizer."""
    return bytes.fromhex(
        "4d4d002a00000008000187690004000000010000001a000000000003"
        "a00100030000000100010000"
        f"a002000400000001{width:08x}"
        f"a003000400000001{height:08x}"
        "00000000"
    )


def font_characters(path: Path, asset_root: Path) -> set[int]:
    """Return the characters that a TrueType file has a glyph for.

    Raylib trusts the tables of a font file. This check therefore reads the
    table directory and the character map with strict bounds before the file can
    become a reviewed asset. The game later accepts only these exact bytes.
    """
    payload = path.read_bytes()
    rendered = path.relative_to(asset_root).as_posix()
    try:
        signature, table_count = struct.unpack_from(">IH", payload, 0)
        if signature != 0x00010000:
            fail(f"asset is not a TrueType font: {rendered}")
        tables: dict[bytes, tuple[int, int]] = {}
        for index in range(table_count):
            tag, _checksum, offset, length = struct.unpack_from(">4sIII", payload, 12 + 16 * index)
            if offset + length > len(payload):
                fail(f"font table leaves the file: {rendered}")
            tables[tag] = (offset, length)
        missing = {b"cmap", b"glyf", b"head", b"hhea", b"hmtx", b"loca", b"maxp"} - set(tables)
        if missing:
            fail(f"font lost a required table: {rendered}")
        cmap = tables[b"cmap"][0]
        characters: set[int] = set()
        for index in range(struct.unpack_from(">H", payload, cmap + 2)[0]):
            platform, _encoding, offset = struct.unpack_from(">HHI", payload, cmap + 4 + 8 * index)
            start = cmap + offset
            if platform not in (0, 3) or struct.unpack_from(">H", payload, start)[0] != 4:
                continue
            doubled = struct.unpack_from(">H", payload, start + 6)[0]
            for segment in range(0, doubled, 2):
                last = struct.unpack_from(">H", payload, start + 14 + segment)[0]
                first = struct.unpack_from(">H", payload, start + 16 + doubled + segment)[0]
                delta = struct.unpack_from(">H", payload, start + 16 + 2 * doubled + segment)[0]
                position = start + 16 + 3 * doubled + segment
                indirect = struct.unpack_from(">H", payload, position)[0]
                for character in range(first, min(last, 0xFFFE) + 1):
                    glyph = character
                    if indirect:
                        glyph = struct.unpack_from(">H", payload, position + indirect + 2 * (character - first))[0]
                        if glyph == 0:
                            continue
                    if (glyph + delta) & 0xFFFF:
                        characters.add(character)
    except struct.error:
        fail(f"truncated font: {rendered}")
    return characters


def validate_font_text(text_root: Path = CASE) -> int:
    """Prove that the game font can show every word that a player can read.

    `UiFontFile.hx` owns the list of characters that the game loads. This check
    reads that list and the shipped texts, so a new letter in a translation
    fails here instead of becoming a question mark on the screen.
    """
    manifest = json.loads((ASSET_ROOT / "manifest.json").read_text(encoding="utf-8"))
    path = next(asset["path"] for asset in manifest["assets"] if asset["kind"] == "font")
    available = font_characters(ASSET_ROOT / path, ASSET_ROOT)
    ranges = FONT_RANGE_RE.findall(FONT_CHARACTERS.read_text(encoding="utf-8"))
    loaded = {character for first, last in ranges for character in range(int(first, 16), int(last, 16) + 1)}
    if not loaded:
        fail("UiFontFile.hx no longer lists the characters of the game font")
    if loaded - available:
        fail(f"the game loads characters that its font does not have: {sorted(map(hex, loaded - available))}")
    for pattern in TEXT_PATTERNS:
        files = sorted(text_root.glob(pattern))
        if not files:
            fail(f"no player text matches {pattern}")
        for file in files:
            used = {ord(character) for character in file.read_text(encoding="utf-8")} - {0x09, 0x0A}
            if used - loaded:
                shown = "".join(map(chr, sorted(used - loaded)))
                fail(f"the game font does not load these characters of {file.relative_to(text_root)}: {shown}")
    return len(loaded)


def validate_generation_records(records: dict[str, Any]) -> None:
    if not REQUIRED_GENERATION_RECORD_IDS.issubset(records):
        missing = ", ".join(sorted(REQUIRED_GENERATION_RECORD_IDS - set(records)))
        fail(f"required generation records are missing: {missing}")
    for record_id, raw_record in records.items():
        require_id(record_id, f"generationRecords key {record_id!r}")
        record = require_object(raw_record, f"generationRecords.{record_id}")
        require_string(record.get("mode"), f"generationRecords.{record_id}.mode")
        artifact_ids = require_array(
            record.get("artifactIds"), f"generationRecords.{record_id}.artifactIds"
        )
        for index, artifact_id in enumerate(artifact_ids):
            artifact_id = require_string(
                artifact_id, f"generationRecords.{record_id}.artifactIds[{index}]"
            )
            if ARTIFACT_ID_RE.fullmatch(artifact_id) is None:
                fail(f"generation record {record_id} has a malformed artifact ID")
        references = require_array(
            record.get("referenceInputs"), f"generationRecords.{record_id}.referenceInputs"
        )
        for index, reference in enumerate(references):
            text = require_string(reference, f"generationRecords.{record_id}.referenceInputs[{index}]")
            if "/Users/" in text or "/var/" in text or "file://" in text or "\\" in text:
                fail(f"generation record {record_id} leaks a host/private path")
        require_string(record.get("processing"), f"generationRecords.{record_id}.processing")

        prompt = record.get("promptSummary")
        if not isinstance(prompt, str) or not prompt:
            fail(f"generationRecords.{record_id}.promptSummary must be non-empty")
        if record_id in DETERMINISTIC_VOX_RECORD_IDS:
            if artifact_ids or record.get("mode") != "repository-haxe-vox-builder":
                fail(f"{record_id} must retain its deterministic Haxe source")
        elif record_id in DETERMINISTIC_PICTURE_RECORD_IDS:
            if artifact_ids or record.get("mode") != "repository-haxe-picture-builder":
                fail(f"{record_id} must retain its deterministic Haxe source")
        elif not artifact_ids or not str(record.get("mode")).startswith("openai-built-in-imagegen"):
            fail(f"generated art record {record_id} lost its generation identity")
        if record_id == "ivvy":
            expected_references = [IVVY_PRIVATE_REFERENCE]
        elif record_id == "cutscene-editor":
            expected_references = [CUTSCENE_EDITOR_REFERENCE]
        elif record_id == "items":
            expected_references = [ITEMS_EDIT_REFERENCE]
        elif record_id == "entities":
            expected_references = [ENTITIES_EDIT_REFERENCE]
        elif record_id in ("forge-relay-model", "gate-winch-model"):
            expected_references = [FORGE_RELAY_REFERENCE]
        elif record_id == "editor-icons":
            expected_references = [EDITOR_ICONS_REFERENCE]
        elif record_id in ("flying-wing", "running-boot"):
            expected_references = [MOVEMENT_MARK_REFERENCE]
        elif record_id == "field-note-model":
            expected_references = [FIELD_NOTE_REFERENCE]
        elif record_id == "vault-glyph-models":
            expected_references = [
                "The existing Caxecraft route-glyph atlas cells supplied only the four semantic "
                "identities and teal, copper, cream, and orange palette direction; their flat pixel "
                "shapes were not extruded."
            ]
        elif record_id == "boundary-vegetation-models":
            expected_references = [
                "The existing Caxecraft terrain palette and family-adventure art direction "
                "guided the original forms. No external model, texture, or game asset was copied."
            ]
        elif record_id in REQUIRED_GENERATION_RECORD_IDS:
            expected_references = []
        else:
            expected_references = references
        if references != expected_references:
            fail(f"generation record {record_id} has an unexpected reference inventory")


def validate_asset_pack(asset_root: Path = ASSET_ROOT) -> int:
    if asset_root.is_symlink() or not asset_root.is_dir():
        fail("Caxecraft asset root must be a real directory")
    manifest_path = asset_root / "manifest.json"
    if manifest_path.is_symlink() or not manifest_path.is_file():
        fail("Caxecraft asset manifest is missing or is a symlink")
    readme_path = asset_root / "README.md"
    if readme_path.is_symlink() or not readme_path.is_file():
        fail("Caxecraft asset README is missing or is a symlink")
    try:
        payload = manifest_path.read_text(encoding="utf-8")
        if payload.startswith("\ufeff"):
            fail("Caxecraft asset manifest must not contain a UTF-8 BOM")
        manifest = require_object(json.loads(payload), "manifest")
    except (OSError, UnicodeError, json.JSONDecodeError) as error:
        fail(f"cannot read Caxecraft asset manifest: {error}")

    if manifest.get("schemaVersion") != 1:
        fail("Caxecraft asset manifest schemaVersion must be 1")
    if manifest.get("status") != "partially-runtime-integrated":
        fail("asset status must describe the exact partial title/wordmark integration")
    reproducibility = require_object(manifest.get("reproducibility"), "reproducibility")
    if (
        reproducibility.get("cleanBuildNetworkRequired") is not False
        or reproducibility.get("selectedOutputBytesPinned") is not True
        or reproducibility.get("sourceToByteRegeneration") != "not-applicable-primary-source"
        or reproducibility.get("derivedRuntimeAssets") != "remaining-atlases-require-deterministic-regeneration"
        or reproducibility.get("gitStorage") != "ordinary-git-v1-reassess-before-expanded-runtime-integration"
        or reproducibility.get("owner") != "haxe_c-xge.15"
    ):
        fail("asset reproducibility policy drifted or overclaims the current design pack")

    runtime = require_object(manifest.get("runtimeIntegration"), "runtimeIntegration")
    if set(runtime) != {
        "owner",
        "packagedPrimaryAssets",
        "designOnlyAssets",
        "pathPolicy",
        "lifetimePolicy",
        "derivation",
    }:
        fail("runtimeIntegration must remain a closed, reviewable policy")
    if runtime.get("owner") != "haxe_c-xge.15.2.2":
        fail("runtime integration must retain its focused Beads owner")
    packaged_assets = require_array(runtime.get("packagedPrimaryAssets"), "runtimeIntegration.packagedPrimaryAssets")
    packaged_ids = [require_id(value, "runtimeIntegration.packagedPrimaryAssets[]") for value in packaged_assets]
    if len(packaged_ids) != len(set(packaged_ids)):
        fail("runtimeIntegration.packagedPrimaryAssets contains a duplicate ID")
    required_runtime_ids = {
        "caxecraft-wordmark", "title-panorama", "hud", "items",
        "adventure-characters", "adventure-items", "adventure-terrain", "entities",
        "boundary-boulder-model", "boundary-root-model", "boundary-thicket-model",
        "field-note-model", "field-note-opening-model", "field-note-open-model",
        "forge-relay-model", "forge-relay-switching-model", "forge-relay-active-model",
        "gate-winch-model", "gate-winch-turning-model", "gate-winch-active-model", "ivvy", "editor-icons",
        "flying-wing", "running-boot", "terrain",
        "vault-glyph-flame-model", "vault-glyph-flame-lighting-model", "vault-glyph-flame-active-model",
        "vault-glyph-leaf-model", "vault-glyph-leaf-lighting-model", "vault-glyph-leaf-active-model",
        "vault-glyph-moon-model", "vault-glyph-moon-lighting-model", "vault-glyph-moon-active-model",
        "vault-glyph-river-model", "vault-glyph-river-lighting-model", "vault-glyph-river-active-model",
        "vault-gate-wave-model", "vault-wave-dark-model", "vault-wave-lit-model",
        "ui-font", "ui-font-license",
    }
    sound_ids = required_sound_ids(asset_root)
    required_runtime_ids |= sound_ids
    if not required_runtime_ids.issubset(packaged_ids):
        missing = ", ".join(sorted(required_runtime_ids - set(packaged_ids)))
        fail(f"required runtime assets are missing: {missing}")
    if runtime.get("designOnlyAssets") != [
        "cutscene-editor",
    ]:
        fail("design-only atlas inventory drifted without runtime review")
    for field in ("pathPolicy", "lifetimePolicy", "derivation"):
        require_string(runtime.get(field), f"runtimeIntegration.{field}")

    rights = require_object(manifest.get("rights"), "rights")
    if set(rights) != {"caxecraft-original", FONT_RIGHTS}:
        fail("the pack must contain only repository-original art and the reviewed font")
    original_rights = require_object(rights.get("caxecraft-original"), "rights.caxecraft-original")
    if (
        original_rights.get("kind") != "repository-original-reviewed-source-art"
        or original_rights.get("licenseExpression") != "GPL-3.0-only"
    ):
        fail("original Caxecraft art must retain the repository license expression")
    font_rights = require_object(rights.get(FONT_RIGHTS), f"rights.{FONT_RIGHTS}")
    if (
        font_rights.get("kind") != "third-party-font"
        or font_rights.get("licenseExpression") != "OFL-1.1"
        or "Copyright 2020 Braille Institute of America, Inc." not in str(font_rights.get("notice"))
    ):
        fail("the game font must retain its own licence and copyright notice")
    # The licence permits redistribution only together with its text.
    if ("ui-font" in packaged_ids) != ("ui-font-license" in packaged_ids):
        fail("the game font and its licence text must ship together")

    records = require_object(manifest.get("generationRecords"), "generationRecords")
    validate_generation_records(records)

    raw_assets = require_array(manifest.get("assets"), "assets")
    ids: set[str] = set()
    paths: set[str] = set()
    sound_paths: set[str] = set()
    for index, raw_asset in enumerate(raw_assets):
        label = f"assets[{index}]"
        asset = require_object(raw_asset, label)
        asset_id = require_id(asset.get("id"), f"{label}.id")
        if asset_id in ids:
            fail(f"duplicate asset id: {asset_id}")
        ids.add(asset_id)

        relative = require_safe_path(asset.get("path"), f"{label}.path")
        rendered_path = relative.as_posix()
        if (relative.suffix not in (".png", ".vox", ".wav", ".ttf", ".txt") and rendered_path != SOUND_CUE_SHEET_PATH) or (
            rendered_path in paths
        ):
            fail(f"asset path is duplicate or unsupported: {rendered_path}")
        paths.add(rendered_path)
        path = asset_root.joinpath(*relative.parts)
        try:
            path.resolve(strict=False).relative_to(asset_root.resolve())
        except ValueError:
            fail(f"asset path escapes the pack: {rendered_path}")
        if path.is_symlink() or not path.is_file() or path.stat().st_size == 0:
            fail(f"asset is missing, empty, or a symlink: {rendered_path}")

        expected_hash = asset.get("sha256")
        if not isinstance(expected_hash, str) or SHA256_RE.fullmatch(expected_hash) is None:
            fail(f"{label}.sha256 must be a lowercase SHA-256 digest")
        if sha256(path) != expected_hash:
            fail(f"asset hash mismatch: {rendered_path}")
        if relative.suffix in (".wav", ".json"):
            validate_sound_asset(asset, label, asset_root, path)
            if asset["rights"] not in rights:
                fail(f"asset {asset_id} references unknown rights record {asset['rights']}")
            if relative.suffix == ".wav":
                sound_paths.add(rendered_path)
            continue
        rights_id = require_id(asset.get("rights"), f"{label}.rights")
        if rights_id not in rights:
            fail(f"asset {asset_id} references unknown rights record {rights_id}")
        if relative.suffix in (".ttf", ".txt"):
            expected_kind = "font" if relative.suffix == ".ttf" else "license-text"
            if (
                set(asset) != {"id", "path", "kind", "sha256", "rights"}
                or asset.get("kind") != expected_kind
                or rights_id != FONT_RIGHTS
            ):
                fail(f"third-party asset has the wrong record shape: {rendered_path}")
            if expected_kind == "font":
                font_characters(path, asset_root)
            elif "SIL OPEN FONT LICENSE Version 1.1" not in path.read_text(encoding="utf-8"):
                fail(f"licence text lost its content: {rendered_path}")
            continue
        if rights_id == FONT_RIGHTS:
            fail(f"art cannot use the font licence: {rendered_path}")
        width = require_positive_int(asset.get("width"), f"{label}.width")
        height = require_positive_int(asset.get("height"), f"{label}.height")
        if relative.suffix == ".vox":
            if asset.get("kind") != "voxel-model" or "alpha" in asset:
                fail(f"voxel asset has the wrong record shape: {rendered_path}")
            depth = require_positive_int(asset.get("depth"), f"{label}.depth")
            info = vox_info(path, asset_root)
            if (info.width, info.height, info.depth) != (width, height, depth):
                fail(f"asset VOX dimensions mismatch for {rendered_path}")
        else:
            info = png_info(path, asset_root)
            alpha = asset.get("alpha")
            if not isinstance(alpha, bool):
                fail(f"{label}.alpha must be boolean")
            if (info.width, info.height, info.alpha) != (width, height, alpha):
                fail(
                    f"asset PNG metadata mismatch for {rendered_path}: "
                    f"manifest={(width, height, alpha)!r}, bytes={info!r}"
                )

        generation_record = require_id(asset.get("generationRecord"), f"{label}.generationRecord")
        if generation_record not in records:
            fail(f"asset {asset_id} references unknown generation record {generation_record}")

        raw_grid = asset.get("grid")
        if raw_grid is not None:
            grid = require_object(raw_grid, f"{label}.grid")
            columns = require_positive_int(grid.get("columns"), f"{label}.grid.columns")
            rows = require_positive_int(grid.get("rows"), f"{label}.grid.rows")
            cell_width = require_positive_int(grid.get("cellWidth"), f"{label}.grid.cellWidth")
            cell_height = require_positive_int(grid.get("cellHeight"), f"{label}.grid.cellHeight")
            if columns * cell_width != width or rows * cell_height != height:
                fail(f"atlas grid does not tile the full image: {rendered_path}")
            raw_cells = require_array(grid.get("cells"), f"{label}.grid.cells")
            cells = [require_id(value, f"{label}.grid.cells[{cell}]") for cell, value in enumerate(raw_cells)]
            if len(cells) != rows * columns or len(cells) != len(set(cells)):
                fail(f"atlas cells are incomplete or duplicated: {rendered_path}")
            if asset_id in EXPECTED_GRID_CELLS and tuple(cells) != EXPECTED_GRID_CELLS[asset_id]:
                fail(f"atlas semantic cell order drifted: {rendered_path}")
        elif asset_id in EXPECTED_GRID_CELLS:
            fail(f"atlas lost its semantic grid: {rendered_path}")

    required_ids = REQUIRED_ASSET_IDS | sound_ids
    if not required_ids.issubset(ids):
        missing = ", ".join(sorted(required_ids - ids))
        fail(f"required asset inventory is missing: {missing}")
    validate_sound_closure(asset_root, sound_paths)
    if not set(packaged_ids).issubset(ids):
        missing = ", ".join(sorted(set(packaged_ids) - ids))
        fail(f"packaged runtime assets are absent from the asset inventory: {missing}")
    discovered: set[str] = set()
    for path in asset_root.rglob("*"):
        relative = path.relative_to(asset_root).as_posix()
        if path.is_symlink():
            fail(f"asset tree contains a forbidden symlink: {relative}")
        if not path.is_dir():
            discovered.add(relative)
    expected_files = paths | set(EXPECTED_SUPPORT_FILES)
    if discovered != expected_files:
        unlisted = ", ".join(sorted(discovered - expected_files)) or "none"
        absent = ", ".join(sorted(expected_files - discovered)) or "none"
        fail(f"asset file set differs from manifest; unlisted={unlisted}; absent={absent}")
    return len(raw_assets)


def validate_runtime_cells() -> int:
    """Make sure that runtime cell indices match the reviewed atlas order."""
    manifest = require_object(
        json.loads((ASSET_ROOT / "manifest.json").read_text(encoding="utf-8")),
        "asset manifest",
    )
    content = require_object(
        json.loads(RUNTIME_CONTENT.read_text(encoding="utf-8")),
        "runtime content",
    )
    if content.get("assetManifestId") != manifest.get("packId"):
        fail("runtime content names a different asset manifest")
    manifest_cells = {
        require_id(asset.get("id"), "asset.id"): require_array(
            require_object(asset.get("grid"), "asset.grid").get("cells"),
            "asset.grid.cells",
        )
        for asset in require_array(manifest.get("assets"), "assets")
        if asset.get("grid") is not None
    }
    runtime_assets = require_array(content.get("assetCells"), "content.assetCells")
    ids: list[str] = []
    for index, raw_asset in enumerate(runtime_assets):
        asset = require_object(raw_asset, f"content.assetCells[{index}]")
        asset_id = require_id(asset.get("id"), f"content.assetCells[{index}].id")
        cells = require_array(asset.get("cells"), f"content.assetCells[{index}].cells")
        if asset_id not in manifest_cells or cells != manifest_cells[asset_id]:
            fail(f"runtime cell order differs from the asset manifest for {asset_id}")
        ids.append(asset_id)
    if ids != sorted(ids) or len(ids) != len(set(ids)):
        fail("runtime asset IDs must be unique and sorted")
    return len(runtime_assets)


def write_manifest(asset_root: Path, manifest: dict[str, Any]) -> None:
    (asset_root / "manifest.json").write_text(
        json.dumps(manifest, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )


def expect_rejected(label: str, mutate: Callable[[Path], None]) -> None:
    with tempfile.TemporaryDirectory(prefix="caxecraft-assets-negative-") as temporary:
        asset_root = Path(temporary) / "assets"
        shutil.copytree(ASSET_ROOT, asset_root)
        mutate(asset_root)
        try:
            validate_asset_pack(asset_root)
        except AssetValidationError:
            return
        fail(f"negative asset contract unexpectedly accepted {label}")


def test_wave(samples: list[int], *, rate: int = SOUND_SAMPLE_RATE, channels: int = 1, bits: int = 16) -> bytes:
    """Write a WAV file for a test; a wrong header value is the point of some tests."""

    data = struct.pack(f"<{len(samples)}h", *samples)
    frame = channels * bits // 8
    return (
        b"RIFF" + struct.pack("<I", 36 + len(data)) + b"WAVEfmt "
        + struct.pack("<IHHIIHH", 16, 1, channels, rate, rate * frame, frame, bits)
        + b"data" + struct.pack("<I", len(data)) + data
    )


def test_tone(*, hertz: float = 600.0, peak: float = 9_000.0, attack: int = 300, quiet_tail: bool = True) -> list[int]:
    """Return a 100 ms tone that keeps every limit unless one argument breaks it."""

    count = 2_205
    samples = []
    for index in range(count):
        strength = min(1.0, index / attack)
        if quiet_tail:
            strength *= (1.0 - index / count) ** 2
        samples.append(round(peak * strength * math.sin(2 * math.pi * hertz * index / SOUND_SAMPLE_RATE)))
    samples[0] = samples[-1] = 0
    return samples


def negative_sound_contracts() -> None:
    """One bad file for each limit. The good file proves that nothing else is wrong."""

    good = test_tone()
    check_sound(test_wave(good), "mine")
    bad: dict[str, tuple[bytes, str, str]] = {
        "stereo": (test_wave(good + [0], channels=2), "mine", "must be mono"),
        "other sample rate": (test_wave(good, rate=44_100), "mine", "must be mono"),
        "8-bit": (test_wave(good, bits=8), "mine", "must be mono"),
        "extra bytes": (test_wave(good) + b"LIST", "mine", "extra or missing bytes"),
        "silence": (test_wave([0] * 100), "mine", "is silent"),
        "first sample": (test_wave([40, *good[1:]]), "mine", "start and end at zero"),
        "last sample": (test_wave([*good[:-1], 40]), "mine", "start and end at zero"),
        "peak": (test_wave(test_tone(peak=19_000)), "mine", "peak is above -8.0"),
        "menu peak": (test_wave(test_tone(peak=12_000)), "menu", "peak is above -12.0"),
        "too loud": (
            test_wave(test_tone(peak=12_500, quiet_tail=False)), "mine", "are above -12.0"
        ),
        "too quiet": (test_wave(test_tone(peak=1_500)), "mine", "are below -26.0"),
        "sudden start": (test_wave(test_tone(attack=20)), "mine", "starts faster than 4.0"),
        "sharp": (test_wave(test_tone(hertz=6_000)), "mine", "above 4 kHz"),
        "dull": (test_wave(test_tone(hertz=100, attack=500)), "mine", "below 200 Hz"),
    }
    for name, (payload, cue, reason) in bad.items():
        try:
            check_sound(payload, cue)
        except AssetValidationError as error:
            if reason not in str(error):
                fail(f"bad sound {name!r} failed for another reason: {error}")
        else:
            fail(f"bad sound {name!r} was accepted")

    def change_record(change: Callable[[dict[str, Any]], None]) -> Callable[[Path], None]:
        def mutate(asset_root: Path) -> None:
            manifest = json.loads((asset_root / "manifest.json").read_text(encoding="utf-8"))
            change(next(asset for asset in manifest["assets"] if asset["id"] == "sound-mine"))
            write_manifest(asset_root, manifest)

        return mutate

    def forget_recipe(asset_root: Path) -> None:
        path = asset_root / SOUND_CUE_SHEET_PATH
        path.write_text(path.read_text(encoding="utf-8").replace('"noise": 190', '"noise": 191'), encoding="utf-8")

    expect_rejected("sound without a purpose", change_record(lambda asset: asset.pop("purpose")))
    expect_rejected("sound with an unknown field", change_record(lambda asset: asset.update(note="x")))
    expect_rejected("stale synthesizer digest", change_record(lambda asset: asset["madeBy"].update(toolSha256="0" * 64)))
    expect_rejected("stale recipe digest", change_record(lambda asset: asset["input"].update(sha256="0" * 64)))
    expect_rejected("review without a reviewer", change_record(lambda asset: asset["review"].update(decision="keep")))
    expect_rejected(
        "sound that the owner removed",
        change_record(lambda asset: asset.update(review={"by": "owner", "decision": "remove", "date": "2026-12-24"})),
    )
    expect_rejected("changed recipe without new records", forget_recipe)


def negative_contracts() -> None:
    def add_sidecar(asset_root: Path) -> None:
        (asset_root / "private-family-photo.jpg").write_bytes(b"not admitted\n")

    def add_dangling_symlink(asset_root: Path) -> None:
        (asset_root / "private-reference").symlink_to("missing-private-photo.jpg")

    def reorder_cells(asset_root: Path) -> None:
        manifest = json.loads((asset_root / "manifest.json").read_text(encoding="utf-8"))
        cells = manifest["assets"][0]["grid"]["cells"]
        cells[0], cells[1] = cells[1], cells[0]
        write_manifest(asset_root, manifest)

    def broaden_private_claim(asset_root: Path) -> None:
        manifest = json.loads((asset_root / "manifest.json").read_text(encoding="utf-8"))
        manifest["generationRecords"]["ivvy"]["referenceInputs"] = [
            "Private photo retained elsewhere."
        ]
        write_manifest(asset_root, manifest)

    def add_text_metadata(asset_root: Path) -> None:
        relative = PurePosixPath("atlases/terrain.png")
        path = asset_root.joinpath(*relative.parts)
        payload = path.read_bytes()
        offset = len(PNG_SIGNATURE)
        iend_offset: int | None = None
        while offset < len(payload):
            length = struct.unpack_from(">I", payload, offset)[0]
            if payload[offset + 4 : offset + 8] == b"IEND":
                iend_offset = offset
                break
            offset += length + 12
        if iend_offset is None:
            fail("negative metadata fixture could not find IEND")
        chunk_type = b"tEXt"
        chunk_data = b"Comment\x00private metadata must be rejected"
        crc = zlib.crc32(chunk_data, zlib.crc32(chunk_type)) & 0xFFFFFFFF
        chunk = struct.pack(">I", len(chunk_data)) + chunk_type + chunk_data + struct.pack(">I", crc)
        path.write_bytes(payload[:iend_offset] + chunk + payload[iend_offset:])

        manifest = json.loads((asset_root / "manifest.json").read_text(encoding="utf-8"))
        for asset in manifest["assets"]:
            if asset["path"] == relative.as_posix():
                asset["sha256"] = sha256(path)
                break
        write_manifest(asset_root, manifest)

    def cut_font(asset_root: Path) -> None:
        manifest = json.loads((asset_root / "manifest.json").read_text(encoding="utf-8"))
        font = next(asset for asset in manifest["assets"] if asset["kind"] == "font")
        path = asset_root / font["path"]
        path.write_bytes(path.read_bytes()[:4096])
        font["sha256"] = sha256(path)
        write_manifest(asset_root, manifest)

    def relicense_font(asset_root: Path) -> None:
        manifest = json.loads((asset_root / "manifest.json").read_text(encoding="utf-8"))
        for asset in manifest["assets"]:
            if asset["kind"] == "font":
                asset["rights"] = "caxecraft-original"
        write_manifest(asset_root, manifest)

    expect_rejected("truncated font", cut_font)
    expect_rejected("font under the repository licence", relicense_font)
    with tempfile.TemporaryDirectory(prefix="caxecraft-text-negative-") as temporary:
        text_root = Path(temporary)
        for pattern in TEXT_PATTERNS:
            sample = text_root / pattern.replace("**", "sample").replace("*", "sample")
            sample.parent.mkdir(parents=True, exist_ok=True)
            sample.write_text("Hello Žofie\n", encoding="utf-8")
        try:
            validate_font_text(text_root)
        except AssetValidationError as error:
            if "Ž" not in str(error):
                fail("a text with an unknown letter failed for another reason")
        else:
            fail("a text with a letter outside the game font was accepted")
    expect_rejected("unlisted private sidecar", add_sidecar)
    try:
        expect_rejected("dangling private-reference symlink", add_dangling_symlink)
    except OSError:
        # Some Windows runners do not grant symlink creation; the positive tree
        # walk still rejects links independently of this host capability probe.
        pass
    expect_rejected("semantic atlas reorder", reorder_cells)
    expect_rejected("broadened private-reference claim", broaden_private_claim)
    expect_rejected("textual PNG metadata", add_text_metadata)


def main() -> int:
    if sys.argv[1:] not in ([], ["--refresh-sounds"]):
        print("usage: check_assets.py [--refresh-sounds]", file=sys.stderr)
        return 2
    try:
        if sys.argv[1:]:
            refresh_sound_records()
        count = validate_asset_pack()
        runtime_count = validate_runtime_cells()
        character_count = validate_font_text()
        negative_contracts()
        negative_sound_contracts()
    except (AssetValidationError, OSError, UnicodeError, ValueError) as error:
        print(f"caxecraft-assets: ERROR: {error}", file=sys.stderr)
        return 1
    print(
        "caxecraft-assets: OK: "
        f"{count} exact offline primary-source assets, {runtime_count} runtime atlas bindings, {character_count} font characters, semantic atlas grids, complete file inventory, "
        "minimal metadata, bounded sounds, repository-scoped privacy records, and negative mutations passed"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
