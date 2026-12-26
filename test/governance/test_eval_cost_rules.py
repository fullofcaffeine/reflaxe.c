"""Guard the Eval cost rules for compiler code (haxe_c-wlap.4).

haxe.c's compiler runs inside the Haxe 5 Eval interpreter. On the pinned Haxe,
`haxe.ds.ObjectMap` (the map Haxe picks for a `Map` keyed by a class instance)
uses a constant hash, so each lookup scans every key: about 4 microseconds at
1,000 keys and 44 at 10,000 in the measurement recorded in
docs/test-performance.md ("Eval cost rules for compiler code"). A compiler map
keyed by declarations or typed expressions would make whole-program passes
quadratic. Compiler code must key such maps by a stable string or ID instead.

This guard scans the compiler sources for an `ObjectMap` type, construction,
or import, and for a `Map` whose key is one of Haxe's typed-AST object types.
The compiler's own lowering of user `ObjectMap` values only mentions the name
in comments and strings, which the patterns below do not match.
"""

from __future__ import annotations

import re
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
COMPILER_SOURCES = ROOT / "src" / "reflaxe" / "c"

# An ObjectMap used as a type, constructed, or imported.
OBJECT_MAP = re.compile(r"\bObjectMap\s*<|\bnew\s+ObjectMap\b|import\s+haxe\.ds\.ObjectMap\b")

# A Map keyed by a typed-AST object, which Haxe implements as an ObjectMap.
OBJECT_KEYED_MAP = re.compile(
    r"\bMap\s*<\s*(?:ClassType|EnumType|AbstractType|DefType|ClassField|EnumField|TVar|TypedExpr|TFunc|"
    r"Ref\s*<[^<>]*>|Type)\s*,"
)


def strip_comments_and_strings(text: str) -> str:
    """Blank out comments and string literals so prose cannot trip the guard."""

    text = re.sub(r"/\*.*?\*/", lambda match: " " * len(match.group(0)), text, flags=re.S)
    text = re.sub(r"//[^\n]*", "", text)
    return re.sub(r"\"(?:\\.|[^\"\\])*\"|'(?:\\.|[^'\\])*'", '""', text)


def violations(root: Path) -> list[str]:
    found: list[str] = []
    for path in sorted(root.rglob("*.hx")):
        code = strip_comments_and_strings(path.read_text(encoding="utf-8"))
        for number, line in enumerate(code.splitlines(), start=1):
            if OBJECT_MAP.search(line) or OBJECT_KEYED_MAP.search(line):
                found.append(f"{path.relative_to(ROOT).as_posix()}:{number}: {line.strip()}")
    return found


class EvalCostRuleTests(unittest.TestCase):
    def test_compiler_code_does_not_key_maps_by_object_identity(self) -> None:
        self.assertEqual(
            violations(COMPILER_SOURCES),
            [],
            "compiler code must not use ObjectMap or a Map keyed by a typed-AST object on Eval; "
            "key the map by a stable string or ID (docs/test-performance.md, Eval cost rules)",
        )

    def test_guard_matches_the_shapes_it_forbids(self) -> None:
        for sample in (
            "final seen = new ObjectMap<ClassType, Bool>();",
            "final seen:haxe.ds.ObjectMap<Key, Int> = new haxe.ds.ObjectMap();",
            "import haxe.ds.ObjectMap;",
            "final byField:Map<ClassField, String> = [];",
            "final byOwner:Map<Ref<ClassType>, Int> = [];",
            "final byType:Map<Type, Bool> = [];",
        ):
            code = strip_comments_and_strings(sample)
            self.assertTrue(OBJECT_MAP.search(code) or OBJECT_KEYED_MAP.search(code), sample)

    def test_guard_ignores_prose_strings_and_string_keys(self) -> None:
        for sample in (
            "// Selected by ObjectMap or EnumValueMap after key policy.",
            'case "ObjectMap": CBTMObject;',
            "/** Lower exact ObjectMap<K, V> operations. */",
            "final byName:Map<String, ClassType> = [];",
            "final byId:Map<Int, TypedExpr> = [];",
            "final types:Map<String, Type> = [];",
        ):
            code = strip_comments_and_strings(sample)
            self.assertFalse(OBJECT_MAP.search(code) or OBJECT_KEYED_MAP.search(code), sample)


if __name__ == "__main__":
    unittest.main()
