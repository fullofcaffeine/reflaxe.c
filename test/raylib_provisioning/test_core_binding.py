#!/usr/bin/env python3
"""Adversarial tests for the pinned raylib raw-core binding boundary."""

from __future__ import annotations

import copy
import json
import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))
from scripts.test.bounded_process import run as run_bounded_process  # noqa: E402


from scripts.raylib.core_binding import (
    BindingFailure,
    CANONICAL_TARGET,
    LOCK_PATH,
    RAW_ROOT,
    SELECTION_PATH,
    check_rendered,
    digest_json,
    load_lock,
    load_selection,
    owned_tag_id,
    render_files,
    render_raylib,
    require_selected_node,
    selection_sha256,
    type_fact,
    validate_lock,
)


class RaylibCoreBindingTests(unittest.TestCase):
    def test_enum_ownership_requires_a_direct_owned_tag(self) -> None:
        enum = {"kind": "EnumDecl", "id": "camera"}
        owner = {"kind": "EnumType", "decl": enum, "isTagOwned": True}
        self.assertEqual(owned_tag_id({"inner": [owner]}, "CameraProjection"), "camera")
        for alias in (
            {"kind": "TypedefType", "inner": [owner]},
            {"kind": "EnumType", "decl": enum},
        ):
            with self.subTest(alias=alias), self.assertRaises(BindingFailure):
                owned_tag_id({"inner": [alias]}, "Alias")

    def test_runtime_text_facade_avoids_unconditional_per_draw_copy(self) -> None:
        facade = (ROOT / "src/raylib/Raylib.hx").read_text(encoding="utf-8")
        start = facade.index("public static inline function DrawTextString")
        end = facade.index("public static inline function DrawFPS", start)
        implementation = facade[start:end]
        self.assertIn("c.CStringArg.to(text)", implementation)
        self.assertNotIn("new StringBuf", implementation)
        self.assertNotIn("c.CStringRef.to", implementation)

    def test_repository_lock_and_generated_raw_files_are_current(self) -> None:
        lock = load_lock()
        first = render_files(lock)
        second = render_files(lock)
        self.assertEqual(first, second)
        self.assertEqual(len(first), 21)
        check_rendered(RAW_ROOT, first)

    def test_raw_layer_has_no_unsafe_or_target_foreign_shortcut(self) -> None:
        rendered = "\n".join(render_files(load_lock()).values())
        for forbidden in (
            "cpp.",
            "Dynamic",
            "untyped",
            "__c__",
            "@:native",
            "Reflect.",
            "new ",
        ):
            self.assertNotIn(forbidden, rendered)

    def test_raw_layer_omits_redundant_identity_metadata(self) -> None:
        rendered = "\n".join(render_files(load_lock()).values())
        self.assertNotIn("@:c.name(", rendered)
        self.assertNotIn("@:c.callingConvention(", rendered)
        self.assertIn("extern class Camera3D", rendered)
        self.assertIn("public var position:Vector3", rendered)
        self.assertIn("public static function BeginDrawing():Void", rendered)
        self.assertIn(
            "public static function BeginScissorMode("
            "x:c.Int32, y:c.Int32, width:c.Int32, height:c.Int32):Void",
            rendered,
        )
        self.assertIn("public static function EndScissorMode():Void", rendered)
        self.assertIn(
            "public static function FileExists(fileName:c.CString):Bool",
            rendered,
        )
        self.assertIn(
            "public static function IsGamepadAvailable(gamepad:c.Int32):Bool",
            rendered,
        )
        self.assertIn(
            "public static function GetGamepadAxisMovement("
            "gamepad:c.Int32, axis:c.Int32):c.Float32",
            rendered,
        )

    def test_resource_contracts_keep_ownership_visible(self) -> None:
        lock = load_lock()
        contracts = lock["selection"]["resourceContracts"]
        self.assertEqual(len(contracts), 3)
        texture = contracts[0]
        self.assertEqual(texture["resource"], "Texture2D")
        self.assertEqual(texture["load"], "LoadTexture")
        self.assertEqual(texture["validate"], "IsTextureValid")
        self.assertEqual(texture["borrow"], ["DrawBillboardRec", "DrawTexturePro"])
        self.assertEqual(texture["unload"], "UnloadTexture")
        self.assertEqual(
            texture["semanticStatus"],
            "raw-only-until-explicit-cleanup-edges",
        )
        model = contracts[1]
        self.assertEqual(model["resource"], "Model")
        self.assertEqual(model["load"], "LoadModel")
        self.assertEqual(model["validate"], "IsModelValid")
        self.assertEqual(model["borrow"], ["DrawModelEx"])
        self.assertEqual(model["unload"], "UnloadModel")
        font = contracts[2]
        self.assertEqual(font["resource"], "Font")
        self.assertEqual(font["load"], "LoadFontFromMemory")
        self.assertEqual(font["validate"], "IsFontValid")
        self.assertEqual(font["borrow"], ["DrawTextEx", "GetGlyphIndex", "MeasureTextEx"])
        self.assertEqual(font["unload"], "UnloadFont")
        rendered = render_files(lock)["Raylib.hx"]
        self.assertIn("Returns one caller-owned `Texture2D`", rendered)
        self.assertIn("Call `UnloadTexture` exactly once", rendered)
        self.assertIn("Treat every copied value as an alias", rendered)
        self.assertIn("Returns one caller-owned `Model`", rendered)
        self.assertIn("Call `UnloadModel` exactly once", rendered)

    def test_model_is_header_complete_without_exposing_pointer_fields(self) -> None:
        lock = load_lock()
        model = next(
            record
            for record in lock["declarations"]["records"]
            if record["name"] == "Model"
        )
        self.assertTrue(model["headerComplete"])
        self.assertEqual(model["fields"], [])
        self.assertEqual(model["canonicalAbi"], {
            "size": 136,
            "alignment": 8,
            "offsets": {},
        })
        rendered = render_files(lock)["Model.hx"]
        self.assertIn("extern class Model {}", rendered)
        self.assertNotIn("c.Ptr", rendered)

    def test_font_is_header_complete_and_borrows_its_bytes_and_characters(self) -> None:
        lock = load_lock()
        rendered = render_files(lock)
        self.assertIn("extern class Font {}", rendered["Font.hx"])
        self.assertIn(
            "public static function LoadFontFromMemory(fileType:c.CString, fileData:c.Ref<c.UInt8>, "
            "dataSize:c.Int32, fontSize:c.Int32, "
            "codepoints:c.Ref<c.Int32>, codepointCount:c.Int32):Font",
            # The line break belongs to the formatter's rule, not to this contract.
            " ".join(rendered["Raylib.hx"].split()),
        )

    def test_array_parameter_needs_a_reviewed_borrow(self) -> None:
        contracts = load_lock()["selection"]["resourceContracts"]
        for reviewed in ("fileData", "codepoints"):
            functions = copy.deepcopy(load_lock()["declarations"]["functions"])
            load = next(function for function in functions if function["name"] == "LoadFontFromMemory")
            parameter = next(item for item in load["parameters"] if item["name"] == reviewed)
            parameter["name"] = "unreviewed"
            with self.assertRaisesRegex(BindingFailure, "no reviewed call-scoped borrow"):
                render_raylib(functions, contracts)

    def test_lock_rejects_stale_selection_hash(self) -> None:
        lock = copy.deepcopy(load_lock())
        lock["selection"]["sha256"] = "0" * 64
        with self.assertRaisesRegex(BindingFailure, "selection hash is stale"):
            validate_lock(lock)

    def test_selection_hash_normalizes_only_text_line_endings(self) -> None:
        lock = copy.deepcopy(load_lock())
        source = SELECTION_PATH.read_bytes()
        self.assertNotIn(b"\r", source)
        with tempfile.TemporaryDirectory(
            prefix="hxc-raylib-selection-eol-"
        ) as raw_root:
            root = Path(raw_root)
            crlf_path = root / "selection-crlf.json"
            crlf_path.write_bytes(source.replace(b"\n", b"\r\n"))
            self.assertEqual(selection_sha256(), selection_sha256(crlf_path))
            validate_lock(lock, selection_path=crlf_path)

            changed = load_selection()
            changed["omissions"][0]["reason"] += " Semantic drift probe."
            changed_path = root / "selection-changed.json"
            changed_path.write_text(
                json.dumps(changed, ensure_ascii=False, indent=2, sort_keys=True)
                + "\n",
                encoding="utf-8",
                newline="\n",
            )
            with self.assertRaisesRegex(BindingFailure, "selection hash is stale"):
                validate_lock(lock, selection_path=changed_path)

            malformed_path = root / "selection-malformed.json"
            malformed_path.write_bytes(b"\xff")
            with self.assertRaisesRegex(
                BindingFailure, "cannot read raylib core selection"
            ):
                validate_lock(lock, selection_path=malformed_path)

    def test_lock_rejects_wrong_canonical_target(self) -> None:
        lock = copy.deepcopy(load_lock())
        self.assertEqual(CANONICAL_TARGET, "x86_64-unknown-linux-gnu")
        lock["extraction"]["requestedTarget"] = "aarch64-unknown-linux-gnu"
        with self.assertRaisesRegex(BindingFailure, "canonical target drifted"):
            validate_lock(lock)

    def test_lock_rejects_malformed_record_layout(self) -> None:
        lock = copy.deepcopy(load_lock())
        lock["declarations"]["records"][0]["canonicalAbi"]["size"] += 1
        lock["declarationSha256"] = digest_json(lock["declarations"])
        with self.assertRaisesRegex(BindingFailure, "canonical ABI is malformed"):
            validate_lock(lock)

    def test_lock_rejects_stale_declaration_digest(self) -> None:
        lock = copy.deepcopy(load_lock())
        lock["declarationSha256"] = "f" * 64
        with self.assertRaisesRegex(BindingFailure, "declaration digest is stale"):
            validate_lock(lock)

    def test_missing_selected_symbol_fails_closed(self) -> None:
        with self.assertRaisesRegex(BindingFailure, "missing from pinned raylib.h"):
            require_selected_node({}, "DrawCube", "function")

    def test_unsupported_selected_declaration_type_fails_closed(self) -> None:
        with self.assertRaisesRegex(BindingFailure, "unsupported selected C type"):
            type_fact(
                {"qualType": "void (*)(int)"},
                "synthetic callback",
            )

    def test_raw_window_title_rejects_embedded_nul_without_artifact(self) -> None:
        fixture = ROOT / "test/raylib_provisioning/fixtures/nul_title"
        haxe = ROOT / "node_modules/.bin/haxe"
        with tempfile.TemporaryDirectory(prefix="hxc-raylib-nul-") as raw_root:
            output = Path(raw_root) / "generated"
            environment = os.environ.copy()
            environment["HAXE_NO_SERVER"] = "1"
            environment["LC_ALL"] = "C"
            result = run_bounded_process(
                [
                    str(haxe),
                    "--cwd",
                    str(fixture),
                    "build.hxml",
                    "-D",
                    "hxc_runtime_diagnostics=off",
                    "-D",
                    "hxc_project_layout=unity",
                    "--custom-target",
                    f"c={output}",
                ],
                cwd=ROOT,
                env=environment,
                check=False,
                capture_output=True,
                text=True,
                timeout=90,
            )
            combined = result.stdout + result.stderr
            self.assertNotEqual(result.returncode, 0)
            self.assertIn("HXC3000", combined)
            self.assertIn("embedded NUL byte", combined)
            self.assertFalse((output / "src/program.c").exists())

    def test_selection_and_lock_schemas_are_closed_documents(self) -> None:
        load_selection()
        for path in (
            ROOT / "docs/specs/raylib-core-selection.schema.json",
            ROOT / "docs/specs/raylib-core-binding-lock.schema.json",
        ):
            schema = json.loads(path.read_text(encoding="utf-8"))
            self.assertEqual(schema["$schema"], "https://json-schema.org/draft/2020-12/schema")
            self.assertFalse(schema["additionalProperties"])
        self.assertTrue(SELECTION_PATH.is_file())
        self.assertTrue(LOCK_PATH.is_file())


if __name__ == "__main__":
    unittest.main()
