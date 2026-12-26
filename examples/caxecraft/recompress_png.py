#!/usr/bin/env python3
"""Make Caxecraft PNG files smaller without changing one pixel.

A PNG stores each pixel row through one of five reversible filters and then packs
all rows with zlib. The image tools that made these files chose fast settings. This
tool tries each filter, and the usual choice per row, with the strongest packing,
and keeps the smallest result. It copies every other chunk byte for byte.

It decodes the new file again and compares every channel of every pixel, alpha
included, before it writes. It uses only the Python standard library, so a repeat
needs no download:

    python3 examples/caxecraft/recompress_png.py examples/caxecraft/assets/atlases/ivvy.png
    python3 examples/caxecraft/recompress_png.py --same-pixels-as REVISION FILE...

The first form rewrites files that become smaller and prints the old and new
SHA-256. Then put the digest in assets/manifest.json, put the length and the digest in
caxecraft.package.json, and run `npm run caxecraft:content:refresh`. The second form changes nothing: it proves that
the files still have the pixels of an earlier Git revision. The packed bytes can
differ with another zlib version; the pixels cannot.
"""

from __future__ import annotations

import argparse
import hashlib
import struct
import subprocess
import sys
import zlib
from pathlib import Path

SIGNATURE = b"\x89PNG\r\n\x1a\n"
CHANNELS = {0: 1, 2: 3, 4: 2, 6: 4}

Chunk = tuple[bytes, bytes]


def read_chunks(payload: bytes) -> list[Chunk]:
    """Split one PNG into its chunks and check each checksum."""
    if not payload.startswith(SIGNATURE):
        raise ValueError("not a PNG file")
    chunks: list[Chunk] = []
    offset = len(SIGNATURE)
    while offset < len(payload):
        length = struct.unpack_from(">I", payload, offset)[0]
        kind = payload[offset + 4 : offset + 8]
        data = payload[offset + 8 : offset + 8 + length]
        if zlib.crc32(kind + data) != struct.unpack_from(">I", payload, offset + 8 + length)[0]:
            raise ValueError(f"wrong checksum in {kind!r}")
        chunks.append((kind, data))
        offset += length + 12
    return chunks


def layout(chunks: list[Chunk]) -> tuple[int, int, int]:
    """Return the bytes in one row, the number of rows, and the bytes in one pixel."""
    width, height, depth, color, _, _, interlace = struct.unpack(">IIBBBBB", chunks[0][1])
    if depth != 8 or interlace != 0 or color not in CHANNELS:
        raise ValueError("only non-interlaced 8-bit gray or color files are supported")
    return width * CHANNELS[color], height, CHANNELS[color]


def paeth(left: int, above: int, corner: int) -> int:
    """Predict one byte as the PNG specification defines it."""
    estimate = left + above - corner
    to_left = abs(estimate - left)
    to_above = abs(estimate - above)
    to_corner = abs(estimate - corner)
    if to_left <= to_above and to_left <= to_corner:
        return left
    return above if to_above <= to_corner else corner


def decode(chunks: list[Chunk]) -> list[bytes]:
    """Return the plain bytes of each pixel row."""
    stride, height, step = layout(chunks)
    packed = zlib.decompress(b"".join(data for kind, data in chunks if kind == b"IDAT"))
    if len(packed) != (stride + 1) * height:
        raise ValueError("wrong amount of pixel data")
    rows: list[bytes] = []
    previous = bytes(stride)
    for index in range(height):
        start = index * (stride + 1)
        kind = packed[start]
        row = bytearray(packed[start + 1 : start + 1 + stride])
        if kind == 1:
            for at in range(step, stride):
                row[at] = (row[at] + row[at - step]) & 255
        elif kind == 2:
            row = bytearray((value + above) & 255 for value, above in zip(row, previous))
        elif kind == 3:
            for at in range(stride):
                left = row[at - step] if at >= step else 0
                row[at] = (row[at] + ((left + previous[at]) >> 1)) & 255
        elif kind == 4:
            for at in range(stride):
                left = row[at - step] if at >= step else 0
                corner = previous[at - step] if at >= step else 0
                row[at] = (row[at] + paeth(left, previous[at], corner)) & 255
        elif kind != 0:
            raise ValueError("unknown row filter")
        previous = bytes(row)
        rows.append(previous)
    return rows


def filtered(row: bytes, previous: bytes, step: int) -> list[bytes]:
    """Return one row through each of the five filters."""
    left = bytes(step) + row[:-step]
    corner = bytes(step) + previous[:-step]
    return [
        row,
        bytes((value - a) & 255 for value, a in zip(row, left)),
        bytes((value - b) & 255 for value, b in zip(row, previous)),
        bytes((value - ((a + b) >> 1)) & 255 for value, a, b in zip(row, left, previous)),
        bytes((value - paeth(a, b, c)) & 255 for value, a, b, c in zip(row, left, previous, corner)),
    ]


def smallest(rows: list[bytes], step: int) -> bytes:
    """Pack the rows in each tried way and return the shortest result."""
    plans = [bytearray() for _ in range(6)]
    previous = bytes(len(rows[0]))
    for row in rows:
        choices = filtered(row, previous, step)
        for kind, data in enumerate(choices):
            plans[kind].append(kind)
            plans[kind] += data
        # Small differences in both directions pack well. This is the common rule per row.
        best = min(range(5), key=lambda kind: sum(min(value, 256 - value) for value in choices[kind]))
        plans[5].append(best)
        plans[5] += choices[best]
        previous = row
    packed: list[bytes] = []
    for plan in plans:
        for strategy in (zlib.Z_DEFAULT_STRATEGY, zlib.Z_FILTERED):
            packer = zlib.compressobj(9, zlib.DEFLATED, 15, 9, strategy)
            packed.append(packer.compress(bytes(plan)) + packer.flush())
    return min(packed, key=len)


def rebuild(chunks: list[Chunk], packed: bytes) -> bytes:
    """Write the chunks again with one new data chunk in the old place."""
    result = bytearray(SIGNATURE)
    written = False
    for kind, data in chunks:
        if kind == b"IDAT":
            if written:
                continue
            written = True
            data = packed
        result += struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))
    return bytes(result)


def same_pixels(first: list[Chunk], second: list[Chunk]) -> bool:
    """Compare size, color type, and every channel of every pixel."""
    return first[0] == second[0] and decode(first) == decode(second)


def recompress(path: Path) -> None:
    """Rewrite one file if that saves bytes."""
    before = path.read_bytes()
    chunks = read_chunks(before)
    after = rebuild(chunks, smallest(decode(chunks), layout(chunks)[2]))
    if not same_pixels(chunks, read_chunks(after)):
        raise ValueError(f"{path}: the pixels would change")
    old = hashlib.sha256(before).hexdigest()
    if len(after) >= len(before):
        print(f"{path}: kept {len(before)} bytes {old}")
        return
    path.write_bytes(after)
    print(f"{path}: {len(before)} -> {len(after)} bytes {old} -> {hashlib.sha256(after).hexdigest()}")


def compare(path: Path, revision: str) -> bool:
    """Tell whether a file still has the pixels and metadata of an earlier revision."""
    folder = path.resolve().parent
    earlier = subprocess.run(
        ["git", "-C", str(folder), "show", f"{revision}:./{path.name}"], check=True, capture_output=True
    ).stdout
    old = read_chunks(earlier)
    new = read_chunks(path.read_bytes())
    others = [[chunk for chunk in chunks if chunk[0] != b"IDAT"] for chunks in (old, new)]
    same = others[0] == others[1] and same_pixels(old, new)
    pixels = hashlib.sha256(b"".join(decode(new))).hexdigest()
    print(f"{path}: {'same' if same else 'DIFFERENT'} pixels, pixel SHA-256 {pixels}")
    return same


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--same-pixels-as", metavar="REVISION", help="only compare with this Git revision")
    parser.add_argument("files", nargs="+", type=Path)
    options = parser.parse_args()
    if options.same_pixels_as:
        results = [compare(path, options.same_pixels_as) for path in options.files]
        return 0 if all(results) else 1
    for path in options.files:
        recompress(path)
    return 0


if __name__ == "__main__":
    sys.exit(main())
