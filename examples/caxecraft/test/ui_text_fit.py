#!/usr/bin/env python3
"""Measure every shipped text with the real game font, and break the font on purpose.

What it protects: a longer translation, a smaller panel, or another font must not
put words outside their box. A missing or damaged font file must also never close
the game; then the game uses Raylib's built-in font and writes one log line.

Raylib itself hides mistakes: it draws "?" for a letter that is not loaded, and it
opens any bytes that look like a font. So the test also reads Raylib's log and
changes the font file while the program runs.

How it works: haxe.c compiles `test/caxecraft/qa/UiTextFitProbe.hx`, which uses the
same `UiText` owner and the same `HudLayout` boxes as the game. The program runs with
Raylib's memory renderer, so no window opens. This file stages the game content,
runs the program with good, damaged, missing, changed, and unreadable fonts, and
reads its output.

It needs a native build of the probe, so no commit hook starts it. Run it after a
change of the font, a text, or a panel:

    python3 examples/caxecraft/test/ui_text_fit.py

It lives in `test/`, because every script beside `play.py` is a build input.
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import threading
from pathlib import Path

CASE = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(CASE))

import check_assets  # noqa: E402
import play  # noqa: E402

RAYLIB_CONFIGURATION = "memory-software"
SUMMARY = re.compile(r"^ui-text-fit: measured=([0-9]+) misfits=([0-9]+)$", re.MULTILINE)
FALLBACK = "caxecraft: built-in font in use: "
CHECKED = "ui-text-fit: font checked"
WIDTHS = re.compile(r"^ui-text-fit: accented=([0-9]+) replacement=([0-9]+)$", re.MULTILINE)
SAMPLES = re.compile(
    r"^ui-text-fit: letter=([0-9]+) size=([0-9]+) box=([0-9]+)\+([0-9]+) lines=([0-9]+) fits=([01])$", re.MULTILINE
)
LEVEL = re.compile(r"^ui-text-fit: level (\S+)$", re.MULTILINE)
ATLAS = re.compile(r"FONT: Data loaded successfully \(([0-9]+) pixel size \| ([0-9]+) glyphs\)")


class TextFitFailure(RuntimeError):
    """A text left its box, or a bad font file was not handled."""


def build(arguments: argparse.Namespace, work: Path) -> Path:
    """Compile the probe through haxe.c and link it with the pinned Raylib."""

    platform_name = play.host_platform()
    generated = work / "generated"
    play.run(
        [
            play.development_tool("haxe"),
            "--cwd",
            str(CASE),
            "ui-text-fit-c.hxml",
            "-D",
            f"raylib_platform_{platform_name}",
            *(part for define in play.hosted_content_haxe_defines(platform_name) for part in ("-D", define)),
            "--custom-target",
            f"c={generated}",
        ],
        cwd=play.ROOT,
        timeout=arguments.haxe_timeout_seconds,
        label="text fit probe Haxe-to-C compile",
    )
    include_directory, library = play.provision_raylib(
        authority="pinned-source",
        platform_name=platform_name,
        raylib_configuration=RAYLIB_CONFIGURATION,
        source=None,
        cache_root=arguments.cache_root.resolve(),
        cc=arguments.cc,
        cxx=arguments.cxx,
        cmake="cmake",
        generator="Ninja" if shutil.which("ninja") else "Unix Makefiles",
        allow_network=arguments.allow_network,
        rebuild=False,
    )
    raylib_source = play.provision.pinned_source(
        arguments.cache_root.resolve() / "source", play.provision.load_lock(), allow_network=False
    )
    raygui_include_directory, raygui_library = play.provision_raygui(
        raylib_source=raylib_source,
        source=None,
        cache_root=arguments.raygui_cache_root.resolve(),
        cc=arguments.cc,
        archiver=os.environ.get("AR", "ar"),
        allow_network=arguments.allow_network,
        rebuild=False,
    )
    executable = work / "ui-text-fit"
    play.compile_native(
        generated,
        play.load_object(generated / "hxc.manifest.json", "text fit probe manifest"),
        output=executable,
        include_directory=include_directory,
        library=library,
        raygui_include_directory=raygui_include_directory,
        raygui_library=raygui_library,
        platform_name=platform_name,
        raylib_configuration=RAYLIB_CONFIGURATION,
        cc=arguments.cc,
        optimization="0",
        native_sanitizer_flags=(),
        cache_root=work / "native-cache",
        cache_enabled=False,
        jobs=2,
    )
    return executable


def stage(folder: Path) -> Path:
    """Copy the reviewed game files and return the staged font."""

    folder.mkdir()
    play.stage_runtime_assets(folder)
    play.stage_content_catalogs(folder)
    receipt = json.loads((folder / "assets" / play.RUNTIME_ASSET_REPORT).read_text(encoding="utf-8"))
    fonts = [record["path"] for record in receipt["assets"] if record["kind"] == "font"]
    if len(fonts) != 1:
        raise TextFitFailure(f"the game must stage exactly one font, found {fonts}")
    return folder / "assets" / fonts[0]


def measure(executable: Path, folder: Path, label: str) -> tuple[str, int]:
    """Run the probe once and return its output and the number of misfits."""

    output = play.run([str(executable)], cwd=folder, timeout=120, label=f"text fit probe ({label})").stdout
    return output, judge_summary(output, label)


def judge_summary(output: str, label: str) -> int:
    """Return the number of misfits, and refuse a run that did not measure the texts."""

    summary = SUMMARY.search(output)
    if summary is None:
        raise TextFitFailure(f"{label}: the probe did not finish: {output[-800:]}")
    if int(summary.group(1)) < 500:
        raise TextFitFailure(f"{label}: the probe found only {summary.group(1)} texts")
    return int(summary.group(2))


def measure_after_change(executable: Path, folder: Path, font: Path, content: bytes, label: str) -> tuple[str, int]:
    """Change the font file after the program checked it and before it makes a size."""

    hold = folder / "hold"
    hold.touch()
    process = subprocess.Popen(
        [str(executable)], cwd=folder, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors="replace"
    )
    # The program waits while `hold` exists, so a lost line must not hang the test.
    limit = threading.Timer(120, process.kill)
    limit.start()
    try:
        assert process.stdout is not None
        before = []
        for line in process.stdout:
            before.append(line)
            if line.strip() == CHECKED:
                font.write_bytes(content)
                hold.unlink()
                break
        output = "".join(before) + process.stdout.read()
        status = process.wait()
    finally:
        limit.cancel()
        if process.poll() is None:
            process.kill()
            process.wait()
    if status:
        raise TextFitFailure(f"{label}: the program ended with status {status}")
    return output, judge_summary(output, label)


def check_levels(output: str) -> None:
    """Prove that the probe measured every level that the game package ships."""

    package = json.loads((CASE / "caxecraft.package.json").read_text(encoding="utf-8"))
    shipped = {entry["path"] for entry in package["entries"] if entry["path"].endswith(".caxemap")}
    missing = shipped - set(LEVEL.findall(output))
    if not shipped or missing:
        raise TextFitFailure(f"the probe did not measure these levels: {sorted(missing)}")


def check_letters(output: str, label: str) -> None:
    """Prove that each size was made once and with the complete list of letters."""

    listed = check_assets.FONT_CHARACTERS.read_text(encoding="utf-8")
    expected = sum(int(last, 16) - int(first, 16) + 1 for first, last in check_assets.FONT_RANGE_RE.findall(listed))
    atlases = ATLAS.findall(output)
    if not atlases:
        raise TextFitFailure(f"{label}: Raylib made no letters from the reviewed font")
    sizes = [size for size, _ in atlases]
    if len(sizes) != len(set(sizes)):
        raise TextFitFailure(f"{label}: {len(sizes)} pictures for {len(set(sizes))} sizes; each size needs one")
    if any(int(count) != expected for _, count in atlases):
        raise TextFitFailure(f"{label}: a size does not have all {expected} letters: {atlases}")
    # Raylib also releases the picture of its own font: one more than ours.
    if output.count("Unloaded texture data") < len(atlases) + 1:
        raise TextFitFailure(f"{label}: the program did not release every letter picture")
    widths = WIDTHS.search(output)
    if widths is None or widths.group(1) == widths.group(2):
        raise TextFitFailure(f"{label}: \"ñ\" is as wide as \"?\", so it is probably not loaded")


def check_places(output: str, picture: Path) -> None:
    """Look at the drawn samples: the height of a letter, and the end of a full box."""

    samples = SAMPLES.search(output)
    if samples is None:
        raise TextFitFailure("the probe did not describe its samples")
    letter, size, top, height, lines, fits = (int(value) for value in samples.groups())
    # The memory renderer writes its picture upside down.
    play.normalize_memory_software_capture(picture)
    width, picture_height, pixels = play.decode_rgba_png(picture, "text samples")

    def rows(left: int, right: int, first: int, last: int) -> list[int]:
        """Return the rows with a bright pixel in one part of the picture."""

        return [
            row for row in range(first, last) if max(pixels[(row * width + left) * 4 : (row * width + right) * 4 : 4]) > 128
        ]

    drawn = rows(width // 2, width, 0, picture_height // 2)
    if not drawn or not letter <= drawn[0] <= letter + size // 5:
        raise TextFitFailure(f"a capital letter for row {letter} starts at row {drawn[:1]}; it must start just below")
    drawn = rows(0, width, picture_height // 2, picture_height)
    if lines <= 2 or fits:
        raise TextFitFailure(f"a text of {lines} lines must be reported as too long for a box of two lines")
    if not drawn or drawn[-1] < top + height // 2 or drawn[-1] >= top + height:
        raise TextFitFailure(f"a full box from row {top} to {top + height} has letters down to row {drawn[-1:]}")


def broken_outlines(content: bytes) -> bytes:
    """Move the letter shapes far outside the file. Raylib would read other memory."""

    changed = bytearray(content)
    for index in range(struct.unpack_from(">H", content, 4)[0]):
        entry = 12 + index * 16
        if content[entry : entry + 4] == b"glyf":
            struct.pack_into(">I", changed, entry + 8, 0x7FFFFF00)
            return bytes(changed)
    raise TextFitFailure("the font has no glyf table")


def approve(folder: Path, font: Path) -> None:
    """Write the digest of the present font bytes into the staged receipt."""

    receipt_path = folder / "assets" / play.RUNTIME_ASSET_REPORT
    receipt = json.loads(receipt_path.read_text(encoding="utf-8"))
    for record in receipt["assets"]:
        if record["kind"] == "font":
            record["sha256"] = hashlib.sha256(font.read_bytes()).hexdigest()
    receipt_path.write_text(json.dumps(receipt), encoding="utf-8")


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description="Measure every shipped text with the real game font.")
    parser.add_argument("--allow-network", action="store_true", help="allow the first pinned Raylib download")
    parser.add_argument("--cache-root", type=Path, default=play.ROOT / ".cache/caxecraft/raylib")
    parser.add_argument("--raygui-cache-root", type=Path, default=play.ROOT / ".cache/caxecraft/raygui")
    parser.add_argument("--cc", default=os.environ.get("CC", "cc"))
    parser.add_argument("--cxx", default=os.environ.get("CXX", "c++"))
    parser.add_argument("--haxe-timeout-seconds", type=int, default=600)
    arguments = parser.parse_args(argv)
    try:
        with tempfile.TemporaryDirectory(prefix="caxecraft-ui-text-fit-") as temporary:
            work = Path(temporary)
            executable = build(arguments, work)

            stage(work / "good")
            output, misfits = measure(executable, work / "good", "reviewed font")
            for line in output.splitlines():
                if line.startswith(("misfit: ", "INFO: FONT")):
                    print(line)
            if FALLBACK in output:
                raise TextFitFailure("the reviewed font was not used")
            if misfits:
                raise TextFitFailure(f"{misfits} texts do not fit their box")

            check_levels(output)
            check_letters(output, "reviewed font")
            check_places(output, work / "good" / "samples.png")

            for label, change in (
                ("garbage", lambda content: b"garbage" * 1000),
                ("broken outlines", broken_outlines),
            ):
                folder = work / f"changed to {label}"
                font = stage(folder)
                output, misfits = measure_after_change(
                    executable, folder, font, change(font.read_bytes()), f"font changed to {label} after the check"
                )
                if misfits or FALLBACK in output:
                    raise TextFitFailure(f"a later change to {label} reached the letters")
                check_letters(output, f"font changed to {label}")

            damaged = stage(work / "damaged")
            content = bytearray(damaged.read_bytes())
            content[len(content) // 2] ^= 0xFF
            damaged.write_bytes(content)
            stage(work / "missing").unlink()
            # The digest is right, but this file has no font tables. Raylib then
            # returns its own font, which the game must not take for the real one.
            unreadable = stage(work / "unreadable")
            unreadable.write_bytes(bytes(64))
            approve(work / "unreadable", unreadable)
            # An empty file with the right digest must not pass for a font in silence.
            empty = stage(work / "empty")
            empty.write_bytes(b"")
            approve(work / "empty", empty)
            fallback_misfits = set()
            for label in ("damaged", "missing", "unreadable", "empty"):
                output, misfits = measure(executable, work / label, f"{label} font")
                fallback_misfits.add(misfits)
                if output.count(FALLBACK) != 1:
                    raise TextFitFailure(f"{label} font: the game must write exactly one log line")
            if len(fallback_misfits) != 1:
                raise TextFitFailure("the built-in font does not look the same after each kind of failure")
    except (TextFitFailure, play.PlayFailure, OSError) as error:
        print(f"caxecraft-ui-text-fit: ERROR: {error}", file=sys.stderr)
        return 1
    print("caxecraft-ui-text-fit: OK: every text fits in both languages; a bad font file cannot reach Raylib")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
