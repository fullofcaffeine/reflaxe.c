#!/usr/bin/env python3
"""Prove that the raw binding generators write Haxe as the formatter does.

What: generate every raw Raylib and raygui file, format a copy with the pinned
Haxe formatter, and compare the bytes.

Why: the commit hook formats generated files too. When a generator breaks a long
line in another way, the hook silently changes the committed file, and the next
clean checkout says that this file is stale.

How: today's bindings have only one long line. So the guard also compares many
invented signatures around the line limit; a new long binding then needs no new
rule. `hx_format_guard.sh` runs this after it checked the formatter version.
"""

from __future__ import annotations

import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from scripts.raygui import core_binding as raygui  # noqa: E402
from scripts.raylib import core_binding as raylib  # noqa: E402
from scripts.raylib import rlgl_binding as rlgl  # noqa: E402


def signature_sweep() -> dict[str, str]:
    """Return extern classes whose signatures cross the line limit in small steps.

    Each file is small, because the formatter needs minutes for one large file.
    """

    kinds = ("c.Int32", "c.Ref<c.UInt8>", "Vector2")
    files = {}
    for count in (0, 1, 2, 3, 4, 6, 9, 14):
        for result in ("Void", "raylib.raw.Rectangle"):
            declarations = []
            for padding in range(1, 80):
                # One long name alone must reach the limit as well.
                first = "n" * (padding * (3 if count == 1 else 1))
                names = [first, *(f"value{index}" for index in range(1, count))][:count]
                parameters = [f"{name}:{kinds[(index + padding) % 3]}" for index, name in enumerate(names)]
                name = f"Call{len(declarations)}"
                declarations.append(raylib.render_function_declaration(name, parameters, result))
            sweep = f"Sweep{len(files)}"
            body = "\n\n".join(declarations)
            files[f"sweep/{sweep}.hx"] = f"package raylib.raw;\n\nextern class {sweep} {{\n{body}\n}}\n"
    return files


def main() -> int:
    generated = {f"raylib/{path}": text for path, text in raylib.render_files(raylib.load_lock()).items()}
    generated["rlgl/Rlgl.hx"] = rlgl.render_raw(rlgl.load_lock())
    generated["raygui/Raygui.hx"] = raygui.render_raw(raygui.load_lock())
    generated.update(signature_sweep())
    # The formatter looks for its settings in the parent folders. The copy must
    # therefore be inside the repository, in its ignored cache folder.
    cache = ROOT / ".cache"
    cache.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="raw-binding-format-", dir=cache) as temporary:
        folder = Path(temporary)
        for name, text in generated.items():
            (folder / name).parent.mkdir(exist_ok=True)
            (folder / name).write_text(text, encoding="utf-8", newline="\n")
        subprocess.run(
            ["haxelib", "run", "formatter", "-s", str(folder)], check=True, timeout=120, stdout=subprocess.DEVNULL
        )
        for name, text in generated.items():
            formatted = (folder / name).read_text(encoding="utf-8")
            if formatted == text:
                continue
            pairs = zip(text.splitlines(), formatted.splitlines())
            line = next((pair for pair in pairs if pair[0] != pair[1]), ("(end of file)", "(end of file)"))
            print(
                f"[guard:raw-binding-format] ERROR: the formatter changes {name}\n"
                f"  generator: {line[0]}\n  formatter: {line[1]}",
                file=sys.stderr,
            )
            return 1
    print(f"[guard:raw-binding-format] OK: the formatter changes none of {len(generated)} generated files")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
