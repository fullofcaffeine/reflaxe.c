#!/usr/bin/env python3
"""Focused safety tests for Caxecraft's unchanged-build state."""

from __future__ import annotations

import io
import json
import re
import shutil
import sys
import tempfile
import unittest
from contextlib import redirect_stderr
from unittest.mock import patch
from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]
CASE = ROOT / "examples/caxecraft"
sys.path.insert(0, str(CASE))

from dev_build_state import (  # noqa: E402
    ExternalFile,
    InputPath,
    atomic_write_state,
    build_state,
    output_snapshot,
    request_snapshot,
    validate_reuse,
)
import play  # noqa: E402
from play import (  # noqa: E402
    PlayFailure,
    haxe_generation_inputs,
    haxe_module_path_inventory,
    hosted_content_haxe_defines,
    main as play_main,
    parse_args,
    play_build_inputs,
    runtime_content_files,
    stage_content_catalogs,
    stage_runtime_assets,
    tool_identity,
    validate_content_platform_output,
)


class CaxecraftBuildStateTests(unittest.TestCase):
    """Prove hits, precise misses, corruption rejection, and atomic publication."""

    def setUp(self) -> None:
        self.temporary = tempfile.TemporaryDirectory(prefix="hxc-caxecraft-build-state-")
        self.root = Path(self.temporary.name)
        self.source = self.root / "source"
        self.source.mkdir()
        (self.source / "Main.hx").write_text("class Main {}\n", encoding="utf-8")

        self.output_root = self.root / "variant"
        generated = self.output_root / "generated"
        generated.mkdir(parents=True)
        (generated / "main.c").write_text("int main(void) { return 0; }\n", encoding="utf-8")
        self.executable = self.output_root / "bin/caxecraft"
        self.executable.parent.mkdir(parents=True)
        self.executable.write_bytes(b"native-executable")
        (self.executable.parent / "assets").mkdir()
        (self.executable.parent / "assets/hud.png").write_bytes(b"asset")
        (self.executable.parent / "content").mkdir()
        (self.executable.parent / "content/world.caxemap").write_text("world\n", encoding="utf-8")

        self.raylib = self.root / "libraylib.a"
        self.raygui = self.root / "libraygui.a"
        self.raylib.write_bytes(b"raylib")
        self.raygui.write_bytes(b"raygui")
        self.state_path = self.output_root / "hxc-play-build-state.json"
        self.publish()

    def tearDown(self) -> None:
        self.temporary.cleanup()

    def request(
        self,
        *,
        layout: str = "split",
        tool_digest: str = "a" * 64,
    ) -> dict[str, object]:
        return request_snapshot(
            configuration={"layout": layout, "optimization": "2"},
            inputs=[InputPath("repo/source", self.source)],
            tools=[{"name": "c-compiler", "sha256": tool_digest}],
            environment={},
        )

    def publish(self) -> None:
        state = build_state(
            request=self.request(),
            outputs=output_snapshot(self.output_root / "generated", self.executable),
            external_native_files=[
                ExternalFile("raylib/library", self.raylib),
                ExternalFile("raygui/library", self.raygui),
            ],
        )
        atomic_write_state(self.state_path, state)

    def decision(self, request: dict[str, object] | None = None):
        return validate_reuse(
            state_path=self.state_path,
            current_request=request or self.request(),
            generated=self.output_root / "generated",
            executable=self.executable,
        )

    def test_exact_state_is_a_hit(self) -> None:
        decision = self.decision()
        self.assertTrue(decision.hit)
        self.assertEqual(decision.reason, "request and every reusable output match")
        self.assertFalse(any(self.state_path.parent.glob(f".{self.state_path.name}.*.tmp")))

    def test_source_edit_names_the_first_changed_input(self) -> None:
        (self.source / "Main.hx").write_text("class Main { static var changed = true; }\n", encoding="utf-8")
        decision = self.decision(self.request())
        self.assertFalse(decision.hit)
        self.assertEqual(decision.reason, "build input changed: repo/source/Main.hx")

    def test_added_module_cannot_hide_behind_an_old_request(self) -> None:
        (self.source / "Added.hx").write_text("class Added {}\n", encoding="utf-8")
        decision = self.decision(self.request())
        self.assertFalse(decision.hit)
        self.assertEqual(decision.reason, "build input added: repo/source/Added.hx")

    def test_haxe_server_identity_tracks_module_paths_not_body_bytes(self) -> None:
        nested = self.source / "gameplay"
        nested.mkdir()
        module = nested / "Actor.hx"
        module.write_text("class Actor {}\n", encoding="utf-8")
        baseline = haxe_module_path_inventory(self.source)

        module.write_text(
            "class Actor { public static function changed():Bool return true; }\n",
            encoding="utf-8",
        )
        self.assertEqual(haxe_module_path_inventory(self.source), baseline)

        renamed = nested / "RenamedActor.hx"
        module.rename(renamed)
        self.assertNotEqual(haxe_module_path_inventory(self.source), baseline)
        self.assertEqual(
            haxe_module_path_inventory(self.source),
            ["Main.hx", "gameplay/RenamedActor.hx"],
        )

    def test_configuration_and_tool_changes_are_misses(self) -> None:
        configuration = self.decision(self.request(layout="unity"))
        self.assertFalse(configuration.hit)
        self.assertEqual(configuration.reason, "configuration changed: layout")

        tool = self.decision(self.request(tool_digest="b" * 64))
        self.assertFalse(tool.hit)
        self.assertEqual(tool.reason, "native or launcher tool identity changed")

    def test_no_build_tool_identity_reads_bytes_without_starting_the_tool(self) -> None:
        with patch("play.tool_version", side_effect=AssertionError("tool process started")):
            identity = tool_identity("python-test", sys.executable, report_version=False)
        self.assertEqual(identity["path"], str(Path(sys.executable).resolve()))
        self.assertNotIn("version", identity)

    def test_content_feedback_miss_never_enters_a_build_path(self) -> None:
        """A creator command must fail instead of compiling behind their back."""
        empty_output = self.root / "content-feedback"
        with (
            patch("play.compile_haxe", side_effect=AssertionError("Haxe compilation started")),
            patch("play.compile_native", side_effect=AssertionError("native compilation started")),
            redirect_stderr(io.StringIO()),
        ):
            result = play_main(
                [
                    "--content-feedback",
                    "--validate-only",
                    "--raylib-configuration",
                    "memory-software",
                    "--output-root",
                    str(empty_output),
                ]
            )
        self.assertEqual(result, 1)
        self.assertFalse((empty_output / "variants").exists())

    def test_generated_or_executable_corruption_never_launches(self) -> None:
        (self.output_root / "generated/main.c").write_text("corrupt\n", encoding="utf-8")
        generated = self.decision()
        self.assertFalse(generated.hit)
        self.assertEqual(generated.reason, "build output changed: generated/main.c")

        self.publish()
        self.executable.write_bytes(b"corrupt")
        executable = self.decision()
        self.assertFalse(executable.hit)
        self.assertEqual(executable.reason, "build output changed: native/executable")

    def test_runtime_content_is_republished_instead_of_invalidating_the_build(self) -> None:
        staged = self.executable.parent / "content/world.caxemap"
        staged.write_text("new authored world\n", encoding="utf-8")
        decision = self.decision()
        self.assertTrue(decision.hit)

    def test_runtime_asset_receipt_preserves_every_selected_atlas_grid(self) -> None:
        """Sprite, icon, and tile atlases keep their authored cell geometry."""
        destination = self.root / "runtime-stage"
        destination.mkdir()
        stage_runtime_assets(destination)
        self.assertEqual(
            (destination / "assets/manifest.json").read_bytes(),
            (CASE / "assets/manifest.json").read_bytes(),
        )
        manifest = json.loads((CASE / "assets/manifest.json").read_text(encoding="utf-8"))
        report = json.loads(
            (destination / "assets/caxecraft-runtime-assets.json").read_text(
                encoding="utf-8"
            )
        )
        selected_ids = set(manifest["runtimeIntegration"]["packagedPrimaryAssets"])
        expected = {
            asset["id"]: (
                asset.get("grid", {}).get("columns", 1),
                asset.get("grid", {}).get("rows", 1),
            )
            for asset in manifest["assets"]
            if asset["id"] in selected_ids
        }
        actual = {
            asset["id"]: (asset["columns"], asset["rows"])
            for asset in report["assets"]
        }
        self.assertEqual(actual, expected)
        self.assertEqual(report["schemaVersion"], 2)
        for asset in report["assets"]:
            count = asset["columns"] * asset["rows"] if asset["kind"] == "sprite-atlas" else 0
            self.assertEqual(len(asset["frames"]), count)
        frames = {asset["id"]: asset["frames"] for asset in report["assets"]}
        # The NPC's boots cross the nominal 512px seam. Keep the complete boots
        # in its own picture and out of the creature directly below it.
        npc, creature = frames["entities"][4], frames["entities"][8]
        self.assertEqual(npc["y"] + npc["height"], 521)
        self.assertEqual(creature["y"], 551)
        self.assertEqual(creature["y"] + creature["height"], 746)
        charge, sweep = frames["adventure-characters"][13:15]
        self.assertLessEqual(charge["x"] + charge["width"], sweep["x"])

    def test_alternate_runtime_content_is_staged_from_its_exact_source_bytes(self) -> None:
        source_root = self.root / "content-source"
        for relative in (
            "campaigns/first-adventure/campaign.json",
            "locales/ui.json",
            "packs/caxecraft/base/content.json",
            "packs/caxecraft/base/runtime-content.json",
            "scenarios/first-adventure/western-falls.caxemap",
            "scenarios/first-playable/map.caxemap",
        ):
            source = CASE / relative
            target = source_root / relative
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(source, target)
        alternate_level = source_root / "scenarios/alternate.caxemap"
        alternate_level.write_bytes(
            (source_root / "scenarios/first-adventure/western-falls.caxemap").read_bytes()
        )
        selected_pilot = source_root / "pilots/selected.piloscript"
        selected_pilot.parent.mkdir(parents=True)
        selected_pilot.write_text("PILOSCRIPT 1\nname selected\nframes 1\nend\n", encoding="utf-8")
        entries = [
            {"kind": "campaign", "path": "campaigns/first-adventure/campaign.json"},
            {"kind": "localization", "path": "locales/ui.json"},
            {"kind": "content-pack", "path": "packs/caxecraft/base/content.json"},
            {"kind": "runtime-content", "path": "packs/caxecraft/base/runtime-content.json"},
            {"kind": "level", "path": "scenarios/alternate.caxemap"},
            {"kind": "level", "path": "scenarios/first-adventure/western-falls.caxemap"},
            {"kind": "level", "path": "scenarios/first-playable/map.caxemap"},
        ]
        (source_root / "caxecraft.package.json").write_text(
            json.dumps({"entries": entries}) + "\n",
            encoding="utf-8",
        )
        (self.output_root / ".hxc-caxecraft-play-root.json").write_text(
            json.dumps({"kind": "caxecraft-play-output", "schemaVersion": 1}) + "\n",
            encoding="utf-8",
        )
        published = stage_content_catalogs(
            self.executable.parent,
            source_root=source_root,
            runtime_pilot="pilots/selected.piloscript",
        )
        self.assertIsNone(published)
        self.assertEqual(
            (self.executable.parent / "content/locales/ui.json").read_bytes(),
            (source_root / "locales/ui.json").read_bytes(),
        )
        self.assertEqual(
            (
                self.executable.parent
                / "content/scenarios/alternate.caxemap"
            ).read_bytes(),
            (source_root / "scenarios/alternate.caxemap").read_bytes(),
        )
        self.assertEqual(
            (
                self.executable.parent
                / "content/scenarios/first-adventure/western-falls.caxemap"
            ).read_bytes(),
            (source_root / "scenarios/first-adventure/western-falls.caxemap").read_bytes(),
        )
        self.assertEqual(
            (self.executable.parent / "content/pilots/active.piloscript").read_bytes(),
            (source_root / "pilots/selected.piloscript").read_bytes(),
        )
        self.assertEqual(
            (self.executable.parent / "content/packs/caxecraft/base/runtime-content.json").read_bytes(),
            (source_root / "packs/caxecraft/base/runtime-content.json").read_bytes(),
        )

    def test_runtime_content_manifest_selection_fails_closed(self) -> None:
        source_root = self.root / "manifest-source"
        source_root.mkdir()
        manifest = source_root / "caxecraft.package.json"

        def publish(entries: object) -> None:
            manifest.write_text(json.dumps({"entries": entries}) + "\n", encoding="utf-8")

        publish(
            [
                {"kind": "asset", "path": "assets/terrain.png"},
                {"kind": "level", "path": "scenarios/frostmere.caxemap"},
            ]
        )
        self.assertEqual(
            runtime_content_files(source_root),
            (
                "caxecraft.package.json",
                "scenarios/frostmere.caxemap",
                "pilots/active.piloscript",
            ),
        )

        rejected = (
            ("not-an-array", "entries must be an array"),
            ([{"kind": "level", "path": "../escape.caxemap"}], "normalized relative path"),
            (
                [
                    {"kind": "level", "path": "scenarios/a.caxemap"},
                    {"kind": "level", "path": "scenarios/a.caxemap"},
                ],
                "repeats path",
            ),
            ([{"kind": "unknown", "path": "scenarios/a.caxemap"}], "unknown kind"),
        )
        for entries, message in rejected:
            publish(entries)
            with self.subTest(message=message):
                with self.assertRaisesRegex(PlayFailure, message):
                    runtime_content_files(source_root)

    def test_windows_generation_selects_typed_unsupported_package_capability(
        self,
    ) -> None:
        self.assertEqual(
            hosted_content_haxe_defines("linux"),
            ("caxecraft_posix_hosted",),
        )
        self.assertEqual(
            hosted_content_haxe_defines("macos"),
            ("caxecraft_posix_hosted", "caxecraft_posix_darwin"),
        )
        self.assertEqual(hosted_content_haxe_defines("windows"), ())

        generated = self.root / "windows-generated"
        source = generated / "src/program.c"
        source.parent.mkdir(parents=True)
        source.write_text(
            "/* typed ContentPackageError_UnsupportedCapability */\n",
            encoding="utf-8",
        )
        manifest: dict[str, object] = {
            "build": {"sources": ["src/program.c"]},
            "files": [{"path": "src/program.c"}],
        }
        validate_content_platform_output(generated, manifest, "windows")

        source.write_text(
            "#include <unistd.h>\nint bad(void) { return openat(0, \"x\", 0); }\n",
            encoding="utf-8",
        )
        with self.assertRaisesRegex(
            PlayFailure,
            "generated Windows Caxecraft sources contain POSIX package calls",
        ):
            validate_content_platform_output(generated, manifest, "windows")

    def test_generated_level_bridge_cannot_reenter_the_play_build(self) -> None:
        removed_paths = (
            CASE / "src/caxecraft/content/FirstPlayableLevel.hx",
            CASE / "src/caxecraft/content/FirstPlayableSessionLoader.hx",
            CASE / "toolsrc/caxecraft/tool/FirstPlayableLevelGenerator.hx",
            CASE / "level-adapter.hxml",
            CASE / "level_adapter.py",
        )
        self.assertFalse(any(path.exists() for path in removed_paths))
        self.assertNotIn("content_authority", vars(parse_args([])))

        scripts = json.loads((ROOT / "package.json").read_text(encoding="utf-8"))[
            "scripts"
        ]
        self.assertNotIn("test:caxecraft-level-adapter", scripts)

    def test_local_haxe_timeout_is_explicit_and_bounded_by_the_launcher(self) -> None:
        """Keep the normal budget while allowing one declared slow-host diagnostic."""
        self.assertEqual(parse_args([]).haxe_timeout_seconds, 120)
        self.assertEqual(
            parse_args(["--haxe-timeout-seconds", "600"]).haxe_timeout_seconds,
            600,
        )

    def test_playable_product_reads_pack_mechanics_and_ui_text_from_runtime_data(self) -> None:
        """Keep generated content facts out of every production Haxe module."""
        product_sources = sorted((CASE / "src").rglob("*.hx"))
        forbidden = (
            "import caxecraft.content.BaseContentPack",
            "BaseContentPack.",
            "FirstPlayableCatalog",
            "UiCatalog.text(",
        )
        violations = []
        for source in product_sources:
            text = source.read_text(encoding="utf-8")
            for marker in forbidden:
                if marker in text:
                    violations.append(f"{source.relative_to(ROOT)}: {marker}")
        self.assertEqual(
            violations,
            [],
            "playable product source still has a generated content authority:\n"
            + "\n".join(violations),
        )

        removed_catalog_tools = (
            CASE / "check_localization.py",
            CASE / "localization.hxml",
            CASE / "localization_catalog.py",
            CASE / "src/caxecraft/localization/FirstPlayableCatalog.hx",
            CASE / "test/caxecraft/qa/LocalizationProbe.hx",
        )
        self.assertFalse(
            any(path.exists() for path in removed_catalog_tools),
            "the compiled first-playable catalog or its generator returned",
        )

    def test_removed_content_pack_fixture_cannot_return(self) -> None:
        """Keep the deleted test-only mirror from becoming a second authority again."""
        old_fixture = CASE / "test/caxecraft/content/BaseContentPack.hx"
        self.assertFalse(old_fixture.exists())

        haxe_sources = sorted((CASE / "src").rglob("*.hx")) + sorted(
            (CASE / "test").rglob("*.hx")
        )
        stale_references = [
            str(source.relative_to(ROOT))
            for source in haxe_sources
            if "BaseContentPack" in source.read_text(encoding="utf-8")
        ]
        self.assertEqual(
            stale_references,
            [],
            "Caxecraft Haxe still references the removed content-pack fixture:\n"
            + "\n".join(stale_references),
        )

    def test_external_native_change_is_a_miss(self) -> None:
        self.raylib.write_bytes(b"changed-raylib")
        decision = self.decision()
        self.assertFalse(decision.hit)
        self.assertEqual(decision.reason, "external native input changed: raylib/library")

    def test_malformed_or_tampered_state_is_never_a_hit(self) -> None:
        self.state_path.write_text("{not json", encoding="utf-8")
        malformed = self.decision()
        self.assertFalse(malformed.hit)
        self.assertEqual(malformed.reason, "state file is unreadable or malformed")

        self.publish()
        value = json.loads(self.state_path.read_text(encoding="utf-8"))
        value["kind"] = "tampered"
        self.state_path.write_text(json.dumps(value), encoding="utf-8")
        tampered = self.decision()
        self.assertFalse(tampered.hit)
        self.assertEqual(tampered.reason, "state schema or kind is not supported")

    def test_missing_state_or_output_is_a_visible_miss(self) -> None:
        self.state_path.unlink()
        missing_state = self.decision()
        self.assertFalse(missing_state.hit)
        self.assertEqual(missing_state.reason, "state file is missing")

        self.publish()
        self.executable.unlink()
        missing_output = self.decision()
        self.assertFalse(missing_output.hit)
        self.assertEqual(missing_output.reason, "generated, staged, or executable output is missing")

    def covering_input(self, path: Path, inputs: list[InputPath]) -> str | None:
        """Name the input that owns one repository file, if any does."""

        for item in inputs:
            root = item.path
            if path == root or (root.is_dir() and path.is_relative_to(root)):
                return item.logical_name
        return None

    def test_output_license_policy_is_a_generation_input(self) -> None:
        """The compiler copies this policy into generated reports and notices."""

        policy = ROOT / "docs/specs/third-party-provenance.json"
        output = json.loads(policy.read_text(encoding="utf-8"))["generatedOutput"]
        for path in (policy, ROOT / output["outputSupportLicenseFile"]):
            with self.subTest(path=path.name):
                self.assertIsNotNone(self.covering_input(path, haxe_generation_inputs()))

    def test_native_include_directory_is_a_build_input(self) -> None:
        """A changed game header must not reuse the previous executable."""

        header = CASE / "native/include/caxecraft_posix_openat.h"
        self.assertIsNotNone(self.covering_input(header, play_build_inputs(parse_args([]))))

    def test_generation_key_is_the_part_of_the_build_key_that_reaches_haxe(self) -> None:
        """An edit after the Haxe step must not repeat the Haxe step."""

        generation = haxe_generation_inputs()
        build = play_build_inputs(parse_args([]))
        self.assertEqual(
            {item.logical_name for item in generation},
            {
                "repo/.haxerc", "repo/extraParams.hxml", "repo/haxelib.json", "repo/haxe_libraries",
                "repo/compiler/src", "repo/compiler/std", "repo/compiler/runtime",
                "repo/compiler/output-policy.json", "repo/compiler/licenses", "repo/vendor/reflaxe",
                "repo/caxecraft/play.hxml", "repo/caxecraft/src", "tooling/haxeshim.js",
                "haxe/compiler", "haxe/std",
            },
        )
        self.assertLessEqual(set(generation), set(build))
        self.assertEqual(
            {
                item.logical_name
                for item in set(build) - set(generation)
                if not item.logical_name.startswith(
                    ("repo/caxecraft/tooling/", "repo/raylib-tooling/", "repo/raygui-tooling/")
                )
            },
            {
                "repo/package.json",
                "repo/package-lock.json",
                "repo/caxecraft/pilot-catalog.json",
                "repo/caxecraft/native-include",
            },
        )

    def test_every_compiler_file_reader_has_a_reviewed_input(self) -> None:
        """A known way to read outside Haxe needs an owner in the reuse key.

        Haxe tracks the modules that it types. It does not track a file, a
        process, or an environment variable that a macro reads by itself. Each
        module that can do so is listed with its number of file reads and with
        files that the key must cover. This is a text search: it finds the
        ordinary spellings and imports, not a read through a new helper type.
        """

        reviewed: dict[str, tuple[int, tuple[str, ...]]] = {
            "src/reflaxe/c/emit/COutputLicensePolicy.hx": (2, (
                "docs/specs/third-party-provenance.json",
                "LICENSES/HAXE-C-OUTPUT-SUPPORT-MIT.txt",
            )),
            # This reader rejects every path outside runtime/hxrt.
            "src/reflaxe/c/runtime/RuntimeFeaturePackager.hx": (1, ("runtime/hxrt/features.json",)),
            # These two read the source files of modules that Haxe already typed.
            "src/reflaxe/c/frontend/NamedRecordSourceProvenance.hx": (
                1, ("examples/caxecraft/src/caxecraft/app/Main.hx",),
            ),
            "src/reflaxe/c/frontend/TypedFunctionSourceProvenance.hx": (
                1, ("examples/caxecraft/src/caxecraft/app/Main.hx",),
            ),
            # This starts a hash helper and rejects it if its self-check is wrong.
            "src/reflaxe/c/NativeSha256.hx": (0, ()),
            # This asks only whether the user set the memory cleanup of the Haxe process.
            # These settings change speed and memory use, never the generated files.
            "src/reflaxe/c/CompilerCollector.hx": (0, ()),
            # These read only files that the same request writes to its own output.
            "src/reflaxe/c/emit/ReflaxeOutputWriter.hx": (1, ()),
            "vendor/reflaxe/src/reflaxe/output/OutputManager.hx": (2, ()),
            "vendor/reflaxe/src/reflaxe/output/StringOrBytes.hx": (2, ()),
        }
        comments = re.compile(r"/\*.*?\*/|//[^\n]*", re.DOTALL)
        access = re.compile(
            r"\bsys\.io\.(?:File|Process)\b|\bsys\.(?:io\.)?\*"
            r"|\bFile\.(?:getContent|getBytes|read)\b|\bnew\s+Process\b"
            r"|\bgetEnv\b|\bSys\.(?:environment|command)\b"
        )
        reads = re.compile(r"\bgetContent\(|\bgetBytes\(|\bFile\.read\(")
        found: dict[str, int] = {}
        # src/hxc is the separate command-line tool; the game does not import it.
        for root in ("src", "std", "vendor/reflaxe/src", "examples/caxecraft/src"):
            for source in (ROOT / root).rglob("*.hx"):
                name = source.relative_to(ROOT).as_posix()
                code = comments.sub("", source.read_text(encoding="utf-8"))
                game = root == "examples/caxecraft/src"
                if name.startswith("src/hxc/") or (game and not re.search(r"\bmacro\b", code)):
                    continue
                if access.search(code):
                    found[name] = len(reads.findall(code))
        self.assertEqual(found, {name: count for name, (count, _) in reviewed.items()})
        inputs = haxe_generation_inputs()
        for reader, (_, paths) in reviewed.items():
            for path in paths:
                with self.subTest(reader=reader, path=path):
                    self.assertTrue((ROOT / path).is_file())
                    self.assertIsNotNone(self.covering_input(ROOT / path, inputs))

    def test_library_files_use_only_the_scope_folder_variable(self) -> None:
        """The Haxe shim replaces any ${NAME} with an environment variable."""

        names = {
            name
            for path in (*(ROOT / "haxe_libraries").glob("*.hxml"), CASE / "play.hxml")
            for name in re.findall(r"\$\{([^}]+)\}", path.read_text(encoding="utf-8"))
        }
        self.assertEqual(names, {"SCOPE_DIR"})

    def test_scope_folder_variable_cannot_select_another_checkout(self) -> None:
        with patch.dict("os.environ", {"SCOPE_DIR": "/other/checkout"}):
            resolved = play.resolve_haxe_arguments(["play.hxml"], locale="C")
            observed = play.run(
                [sys.executable, "-c", "import os; print(os.environ.get('SCOPE_DIR'))"],
                cwd=ROOT, timeout=30, label="environment probe",
            )
            pinned = play.pinned_haxe_environment("C", play.pinned_haxe_installation())
        self.assertFalse([item for item in resolved if "/other/checkout" in item])
        self.assertEqual(observed.stdout.strip(), "None")
        self.assertNotIn("SCOPE_DIR", pinned)

    def test_hashed_standard_library_is_the_one_that_haxe_uses(self) -> None:
        """The shim and the direct client both replace HAXE_STD_PATH."""

        with patch.dict("os.environ", {"HAXE_STD_PATH": str(self.source)}):
            installation = play.pinned_haxe_installation()
            paths = {item.logical_name: item.path for item in play.haxe_install_inputs()}
        self.assertEqual(
            paths,
            {"haxe/compiler": installation.compiler, "haxe/std": installation.standard_library},
        )

    def test_modules_in_the_haxe_working_folder_are_inputs(self) -> None:
        """Haxe also searches the folder in which it runs, after its class paths."""

        case = self.root / "case"
        for name in ("src/Main.hx", "test/Probe.hx", "tools/Tool.hx", "_build/Old.hx",
                     "Stray.hx", "haxe/Stray.hx", "assets/picture.png"):
            (case / name).parent.mkdir(parents=True, exist_ok=True)
            (case / name).write_text("", encoding="utf-8")
        with patch.object(play, "CASE", case):
            found = {item.logical_name for item in play.haxe_working_folder_inputs()}
            (case / ".haxerc").write_text("{}", encoding="utf-8")
            with self.assertRaisesRegex(PlayFailure, r"\.haxerc"):
                play.haxe_working_folder_inputs()
        self.assertEqual(
            found, {"repo/caxecraft/cwd/Stray.hx", "repo/caxecraft/cwd/haxe/Stray.hx"}
        )
        self.assertEqual(play.haxe_working_folder_inputs(), [])
        stray = InputPath("repo/caxecraft/cwd/Stray.hx", case / "Stray.hx")
        with patch.object(play, "haxe_working_folder_inputs", return_value=[stray]):
            self.assertIn(stray, play.haxe_generation_inputs())

    def test_game_code_never_names_the_skipped_working_folders(self) -> None:
        """test/ and tools/ are left out because no package path reaches them."""

        package = re.compile(r"(?<![\w.\"'/])(?:test|tools)\.[A-Za-z_]")
        comments = re.compile(r"/\*.*?\*/|//[^\n]*", re.DOTALL)
        named = [
            source.relative_to(ROOT).as_posix()
            for root in ("src/reflaxe", "std", "examples/caxecraft/src")
            for source in (ROOT / root).rglob("*.hx")
            if package.search(comments.sub("", source.read_text(encoding="utf-8")))
        ]
        self.assertEqual(named, [])

    def test_playable_wires_every_semantic_input_family(self) -> None:
        inputs = play_build_inputs(parse_args([]))
        logical_names = {item.logical_name for item in inputs}
        required_roots = {
            "repo/extraParams.hxml",
            "repo/compiler/src",
            "repo/compiler/std",
            "repo/compiler/runtime",
            "repo/vendor/reflaxe",
            "repo/caxecraft/play.hxml",
            "repo/caxecraft/src",
            "repo/caxecraft/tooling/play.py",
            "repo/caxecraft/tooling/dev_build_state.py",
            "repo/caxecraft/tooling/dev_generation.py",
            "repo/caxecraft/tooling/dev_haxe_server.py",
            "repo/caxecraft/tooling/dev_native_cache.py",
            "repo/raylib-tooling/provision.py",
            "repo/raylib-tooling/patches",
            "repo/raylib-tooling/provisioning-lock.json",
            "repo/raygui-tooling/provision.py",
            "repo/raygui-tooling/core-binding-lock.json",
            "tooling/haxeshim.js",
            "haxe/compiler",
            "haxe/std",
        }
        self.assertTrue(required_roots.issubset(logical_names))
        self.assertNotIn("repo/caxecraft/assets", logical_names)
        self.assertNotIn("repo/caxecraft/locales", logical_names)
        self.assertNotIn("repo/caxecraft/packs", logical_names)
        self.assertNotIn("repo/caxecraft/scenarios", logical_names)
        self.assertFalse(
            any("__pycache__" in name or name.endswith(".pyc") for name in logical_names)
        )


if __name__ == "__main__":
    unittest.main()
