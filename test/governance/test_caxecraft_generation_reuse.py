#!/usr/bin/env python3
"""Prove when the launcher may use a finished Haxe-to-C compile again.

The real launcher code runs here with a counting stand-in for the Haxe compile
and small stand-ins for the native tools. The tests therefore observe which
steps the launcher chooses, without a compiler, a window, or the real game.
"""

from __future__ import annotations

import contextlib
import io
import json
import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch


ROOT = Path(__file__).resolve().parents[2]
CASE = ROOT / "examples/caxecraft"
sys.path.insert(0, str(CASE))

import play  # noqa: E402
from dev_build_state import InputPath  # noqa: E402


class CaxecraftGenerationReuseTests(unittest.TestCase):
    """Drive several launcher commands against one output folder."""

    def setUp(self) -> None:
        temporary = tempfile.TemporaryDirectory(prefix="hxc-caxecraft-reuse-")
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name).resolve()
        self.output = self.root / "output"
        self.inputs = self.root / "inputs"
        self.inputs.mkdir()
        for name in ("Main.hx", "Compiler.hx", "license.txt", "launcher.py"):
            (self.inputs / name).write_text(f"{name}\n", encoding="utf-8")
        self.library = self.root / "libfixture.a"
        self.library.write_bytes(b"library")
        self.compiles = 0
        self.links = 0
        self.launches = 0
        self.timeouts: list[int] = []
        self.defines: tuple[str, ...] = ("fixture_define",)
        self.during_compile = lambda: None
        # Most tests look at one worktree; the shared store would hide its misses.
        self.shared = "off"
        self.stage_assets = lambda bin_: (bin_ / "assets").mkdir(exist_ok=True)
        self.stage_content = lambda *_a, **_k: None

    def generation_inputs(self) -> list[InputPath]:
        return [
            InputPath(f"repo/{name}", self.inputs / name)
            for name in ("Main.hx", "Compiler.hx", "license.txt")
        ]

    def compile_haxe(self, generated: Path, **options) -> dict[str, object]:
        self.compiles += 1
        self.timeouts.append(options["haxe_timeout_seconds"])
        source = (self.inputs / "Main.hx").read_text(encoding="utf-8")
        (generated / "main.c").write_text(f"/* {source.strip()} */\n", encoding="utf-8")
        self.during_compile()
        return {}

    def compile_native(self, _generated: Path, _manifest, *, output: Path, **_options):
        self.links += 1
        output.parent.mkdir(parents=True, exist_ok=True)
        output.write_bytes(b"executable")
        return SimpleNamespace(object_hits=0, object_misses=1, link_hit=False)

    def launch(self, *_arguments, **_options) -> subprocess.CompletedProcess[str]:
        self.launches += 1
        return subprocess.CompletedProcess([], 0, "", "")

    def play(
        self, *arguments: str, server: tuple[str, ...] = ("off",), **variables: str
    ) -> tuple[int, str]:
        """Run one launcher command and return its exit code and printed text."""

        text = io.StringIO()
        environment = {k: v for k, v in os.environ.items() if k not in play.HAXE_ENVIRONMENT_KEYS}
        environment.pop("HAXE_NO_SERVER", None)
        environment.pop("CI", None)
        # Keep every per-user path of the launcher inside this temporary folder.
        environment.update({
            "HOME": str(self.root), "CAXECRAFT_SHARED_COMPILES": self.shared, **variables,
        })
        native_inputs = lambda _args: [
            *self.generation_inputs(),
            InputPath("repo/launcher.py", self.inputs / "launcher.py"),
        ]
        with (
            patch.dict(os.environ, environment, clear=True),
            patch.object(play, "host_platform", return_value="macos"),
            patch.object(play, "haxe_generation_inputs", self.generation_inputs),
            patch.object(play, "play_build_inputs", native_inputs),
            patch.object(play, "hosted_content_haxe_defines", lambda _platform: self.defines),
            patch.object(play, "tool_identity", lambda name, *_a, **_k: {"name": name}),
            patch.object(play, "compile_haxe", side_effect=self.compile_haxe),
            patch.object(play, "validate_compiled_haxe", return_value={}),
            patch.object(play, "provision_raylib", return_value=(self.root, self.library)),
            patch.object(play, "provision_raygui", return_value=(self.root, self.library)),
            patch.object(play.provision, "pinned_source", return_value=self.root),
            patch.object(play, "compile_native", side_effect=self.compile_native),
            patch.object(play, "stage_runtime_assets", self.stage_assets),
            patch.object(play, "stage_content_catalogs", self.stage_content),
            # The real step creates the player's own worlds folder.
            patch.object(play, "stage_user_folder"),
            patch.object(play.subprocess, "run", side_effect=self.launch),
            contextlib.redirect_stdout(text),
            contextlib.redirect_stderr(text),
        ):
            code = play.main([*arguments, "--haxe-server", *server, "--output-root", str(self.output)])
        return code, text.getvalue()

    def variant(self) -> Path:
        return self.output / "variants/macos-split-interactive"

    def generated_file(self) -> Path:
        pointer = json.loads((self.variant() / "hxc-play-current-generation.json").read_text())
        return self.variant() / "generations" / pointer["generationId"] / "generated/main.c"

    def edit(self, name: str) -> None:
        (self.inputs / name).write_text("changed\n", encoding="utf-8")

    def test_play_after_compile_only_calls_haxe_zero_times(self) -> None:
        self.assertEqual(self.play("--compile-only")[0], 0)
        self.assertEqual((self.compiles, self.links, self.launches), (1, 0, 0))
        code, text = self.play()
        self.assertEqual(code, 0, text)
        self.assertEqual((self.compiles, self.links, self.launches), (1, 1, 1))
        self.assertIn("reusing the finished Haxe-to-C compile", text)

    def test_build_only_compiles_when_nothing_is_published(self) -> None:
        code, text = self.play("--build-only")
        self.assertEqual(code, 0, text)
        self.assertEqual((self.compiles, self.links, self.launches), (1, 1, 0))
        self.assertIn("no generated project has been published", text)
        self.assertEqual(self.play("--build-only")[0], 0)
        self.assertEqual(self.play()[0], 0)
        self.assertEqual((self.compiles, self.launches), (1, 1))

    def test_native_choices_do_not_repeat_the_haxe_compile(self) -> None:
        """CI compiles once and then links the same C at two levels."""

        self.assertEqual(self.play("--compile-only")[0], 0)
        for optimization in ("0", "2"):
            code, text = self.play("--build-only", "--optimization", optimization, "--cc", "other-cc")
            self.assertEqual(code, 0, text)
        self.assertEqual((self.compiles, self.links), (1, 2))

    def test_unrelated_launcher_edit_keeps_the_generated_program(self) -> None:
        self.assertEqual(self.play("--build-only")[0], 0)
        self.edit("launcher.py")
        code, text = self.play()
        self.assertEqual(code, 0, text)
        self.assertEqual((self.compiles, self.links, self.launches), (1, 2, 1))
        self.assertIn("build input changed: repo/launcher.py", text)

    def test_changed_generation_input_compiles_again_and_is_named(self) -> None:
        for name in ("Main.hx", "Compiler.hx", "license.txt"):
            for command in ((), ("--build-only",)):
                with self.subTest(name=name, command=command):
                    self.assertEqual(self.play("--compile-only")[0], 0)
                    before = self.compiles
                    (self.inputs / name).write_text(f"{name} {command} edit\n", encoding="utf-8")
                    code, text = self.play(*command)
                    self.assertEqual(code, 0, text)
                    self.assertEqual(self.compiles, before + 1)
                    self.assertIn(f"build input changed: repo/{name}", text)

    def test_changed_define_compiles_again(self) -> None:
        self.assertEqual(self.play("--compile-only")[0], 0)
        self.defines = ("other_define",)
        code, text = self.play()
        self.assertEqual(code, 0, text)
        self.assertEqual(self.compiles, 2)
        self.assertIn("configuration changed: haxeArguments", text)

    def test_damaged_output_compiles_again_and_is_repaired(self) -> None:
        self.assertEqual(self.play("--compile-only")[0], 0)
        expected = self.generated_file().read_bytes()
        self.generated_file().write_text("damaged\n", encoding="utf-8")
        code, text = self.play()
        self.assertEqual(code, 0, text)
        self.assertEqual((self.compiles, self.launches), (2, 1))
        self.assertIn("missing or corrupt", text)
        self.assertEqual(self.generated_file().read_bytes(), expected)
        self.assertEqual(self.play()[0], 0)
        self.assertEqual(self.compiles, 2)

    def test_damaged_pointer_does_not_lose_the_next_compile(self) -> None:
        self.assertEqual(self.play("--compile-only")[0], 0)
        (self.variant() / "hxc-play-current-generation.json").write_text("{broken", encoding="utf-8")
        code, text = self.play("--build-only")
        self.assertEqual(code, 0, text)
        self.assertEqual(self.play()[0], 0)
        self.assertEqual(self.compiles, 2)

    def test_damaged_or_missing_receipt_is_a_miss(self) -> None:
        self.assertEqual(self.play("--compile-only")[0], 0)
        receipt = self.generated_file().parents[1] / "hxc-play-generation-inputs.json"
        value = json.loads(receipt.read_text(encoding="utf-8"))
        value["request"]["files"] = []
        receipt.write_text(json.dumps(value), encoding="utf-8")
        code, text = self.play("--build-only")
        self.assertEqual((code, self.compiles), (0, 2), text)
        self.assertIn("digest is invalid", text)
        receipt.unlink()
        code, text = self.play("--build-only")
        self.assertEqual((code, self.compiles), (0, 3), text)
        self.assertIn("missing", text)

    def test_receipt_of_another_generation_is_a_miss(self) -> None:
        name = "hxc-play-generation-inputs.json"
        self.assertEqual(self.play("--compile-only")[0], 0)
        first = (self.generated_file().parents[1] / name).read_bytes()
        original = (self.inputs / "Main.hx").read_bytes()
        self.edit("Main.hx")
        self.assertEqual(self.play("--compile-only")[0], 0)
        (self.generated_file().parents[1] / name).write_bytes(first)
        (self.inputs / "Main.hx").write_bytes(original)
        code, text = self.play("--build-only")
        self.assertEqual((code, self.compiles), (0, 3), text)
        self.assertIn("another generation", text)

    def test_input_change_during_the_compile_leaves_no_receipt(self) -> None:
        self.during_compile = lambda: self.edit("Main.hx")
        code, text = self.play("--compile-only")
        self.assertEqual(code, 0, text)
        self.assertIn("inputs changed", text)
        self.during_compile = lambda: None
        self.assertEqual(self.play("--build-only")[0], 0)
        self.assertEqual(self.compiles, 2)

    def test_second_worktree_plays_the_compile_of_the_first(self) -> None:
        self.shared = str(self.root / "shared")
        self.assertEqual(self.play("--compile-only")[0], 0)
        self.output = self.root / "output-2"
        code, text = self.play()
        self.assertEqual((code, self.compiles, self.launches), (0, 1, 1), text)
        self.assertIn("another worktree or an earlier source", text)
        code, text = self.play()
        self.assertIn("unchanged build hit", text)
        self.assertEqual((code, self.compiles, self.launches), (0, 1, 2), text)

    def test_return_to_an_earlier_source_does_not_compile_again(self) -> None:
        self.shared = str(self.root / "shared")
        first = (self.inputs / "Main.hx").read_text(encoding="utf-8")
        self.assertEqual(self.play()[0], 0)
        self.edit("Main.hx")
        self.assertEqual(self.play()[0], 0)
        (self.inputs / "Main.hx").write_text(first, encoding="utf-8")
        code, text = self.play()
        self.assertEqual((code, self.compiles, self.launches), (0, 2, 3), text)
        self.assertIn(first.strip(), self.generated_file().read_text(encoding="utf-8"))

    def test_compile_that_names_a_private_path_is_not_shared(self) -> None:
        self.shared = str(self.root / "shared")
        home = "/fixture/home"
        for number, name in enumerate(("worktree", "output", "home")):
            self.output = self.root / f"first-{number}"
            path = {"worktree": play.ROOT, "output": self.output, "home": home}[name]
            self.edit("Main.hx")
            (self.inputs / "Main.hx").write_text(f"{path}/x\n", encoding="utf-8")
            with self.subTest(path=name):
                before = self.compiles
                code, text = self.play("--compile-only", HOME=home)
                self.assertEqual(code, 0, text)
                self.assertIn("names a private path", text)
                self.output = self.root / f"second-{number}"
                self.assertEqual(self.play("--build-only", HOME=home)[0], 0)
                self.assertEqual(self.compiles, before + 2)

    def test_build_only_without_a_server_can_use_the_store(self) -> None:
        self.shared = str(self.root / "shared")
        self.assertEqual(self.play("--compile-only")[0], 0)
        self.output = self.root / "output-2"
        code, text = self.play("--build-only", HAXE_NO_SERVER="1")
        self.assertEqual((code, self.compiles), (0, 1), text)

    def linked_bin(self, name: str) -> tuple[Path, dict[str, bytes]]:
        """Link the variant's bin folder to a folder with personal files."""

        personal = self.root / name
        bin_ = self.variant() / "bin"
        if bin_.is_dir():
            bin_.rename(personal)
        for relative in ("content/mine.txt", "assets/mine.png", "photo.jpg"):
            (personal / relative).parent.mkdir(parents=True, exist_ok=True)
            (personal / relative).write_bytes(b"mine")
        bin_.symlink_to(personal)
        return personal, self.files(personal)

    def files(self, folder: Path) -> dict[str, bytes]:
        return {p.relative_to(folder).as_posix(): p.read_bytes() for p in folder.rglob("*") if p.is_file()}

    def test_linked_bin_is_refused_before_a_build_writes_or_deletes(self) -> None:
        """Use the real staging code: it deletes what it does not expect."""

        self.stage_assets, self.stage_content = play.stage_runtime_assets, play.stage_content_catalogs
        self.assertEqual(self.play("--compile-only")[0], 0)
        self.edit("Main.hx")
        personal, before = self.linked_bin("personal")
        for command in ((), ("--build-only",), ("--cold",)):
            with self.subTest(command=command):
                code, text = self.play(*command)
                self.assertEqual((code, self.compiles, self.links, self.launches), (1, 1, 0, 0), text)
                self.assertIn(f"{self.variant() / 'bin'} is a link", text)
                self.assertEqual(self.files(personal), before)

    def test_bin_that_becomes_a_link_is_refused_by_unchanged_plays(self) -> None:
        self.stage_assets, self.stage_content = play.stage_runtime_assets, play.stage_content_catalogs
        for _ in range(2):  # A real bin folder works as before.
            code, text = self.play()
            self.assertEqual(code, 0, text)
        self.assertEqual((self.compiles, self.launches), (1, 2))
        personal, before = self.linked_bin("personal")
        for command in ((), ("--content-feedback",)):
            with self.subTest(command=command):
                code, text = self.play(*command)
                self.assertEqual((code, self.launches), (1, 2), text)
                self.assertIn("is a link", text)
                self.assertEqual(self.files(personal), before)

    def test_store_problems_never_stop_a_play(self) -> None:
        self.shared = str(self.root / "shared")
        for name, options in (
            ("share_generation", {"side_effect": OSError("disk full")}),
            ("take_shared_generation", {"side_effect": OSError("unreadable")}),
        ):
            self.edit("Main.hx") if name.startswith("take") else None
            with self.subTest(call=name), patch.object(play, name, **options):
                before = self.compiles
                code, text = self.play()
                self.assertEqual((code, self.compiles), (0, before + 1), text)
                self.assertIn(str(options["side_effect"]), text)

    def test_uncertain_and_fresh_compiles_do_not_use_the_store(self) -> None:
        self.shared = str(self.root / "shared")
        self.during_compile = lambda: self.edit_and_undo(self.inputs / "Main.hx")
        self.assertEqual(self.play("--compile-only")[0], 0)
        self.during_compile = lambda: None
        self.output = self.root / "output-2"
        self.assertEqual(self.play()[0], 0)
        self.assertEqual(self.compiles, 2)
        for number, command in enumerate((("--compile-only",), ("--cold",), ("--no-build-cache",))):
            self.output = self.root / f"fresh-{number}"
            with self.subTest(command=command):
                self.assertEqual(self.play(*command)[0], 0)
                self.assertEqual(self.compiles, 3 + number)
        self.output = self.root / "ci"
        self.assertEqual(self.play(CI="true")[0], 0)
        self.assertEqual(self.compiles, 6)

    def test_change_times_are_noted_around_both_hashes(self) -> None:
        """Times first, then hashes, and the reverse at the end.

        An edit between the two steps then always falls inside the noted time.
        """

        events: list[str] = []
        real_times, real_hashes = play.input_identities, play.play_generation_request
        with (
            patch.object(play, "input_identities", lambda *a: events.append("times") or real_times(*a)),
            patch.object(play, "play_generation_request",
                         lambda *a, **k: events.append("hashes") or real_hashes(*a, **k)),
        ):
            self.assertEqual(self.play("--compile-only")[0], 0)
        self.assertEqual(events, ["times", "hashes", "hashes", "times"])
        events.clear()
        real_build = play.play_request_snapshot
        with (
            patch.object(play, "input_identities", lambda *a: events.append("times") or real_times(*a)),
            patch.object(play, "play_request_snapshot",
                         lambda *a, **k: events.append("hashes") or real_build(*a, **k)),
        ):
            self.assertEqual(self.play()[0], 0)
        self.assertEqual((events[:2], events[-2:]), (["times", "hashes"], ["hashes", "times"]))

    def test_benchmark_with_a_borrowed_server_is_refused_before_the_compile(self) -> None:
        code, text = self.play(
            "--benchmark-renderer", "--pilot", "move-jump-edit",
            server=("attach", "--haxe-server-endpoint", "127.0.0.1:1"),
        )
        self.assertEqual((code, self.compiles), (1, 0), text)
        self.assertIn("--benchmark-renderer cannot use --haxe-server attach", text)

    def edit_and_undo(self, path: Path) -> None:
        """Restore bytes and modification time, as a version-control tool can."""

        before = path.stat()
        original = path.read_bytes()
        path.write_text("temporary\n", encoding="utf-8")
        path.write_bytes(original)
        os.utime(path, ns=(before.st_atime_ns, before.st_mtime_ns))

    def test_edit_that_is_undone_during_the_compile_is_never_reused(self) -> None:
        """The C can hold the temporary text although both hashes are equal."""

        self.during_compile = lambda: self.edit_and_undo(self.inputs / "Main.hx")
        for command in (("--compile-only",), (), ("--build-only",)):
            with self.subTest(command=command):
                before = self.compiles
                code, text = self.play(*command)
                self.assertEqual((code, self.compiles), (0, before + 1), text)
                self.assertIn("Main.hx", text)
        self.assertFalse((self.variant() / play.PLAY_BUILD_STATE).exists())
        self.during_compile = lambda: None
        self.assertEqual(self.play()[0], 0)
        self.assertEqual(self.play()[0], 0)
        self.assertEqual(self.compiles, 4)

    def test_undone_edit_also_stops_the_owned_haxe_server(self) -> None:
        """A live server can still hold the temporary text in memory."""

        lease = SimpleNamespace(owned=True, connection=SimpleNamespace(endpoint="127.0.0.1:1"))
        stopped: list[object] = []
        owner = SimpleNamespace(
            state_root=self.root, connect=lambda: lease,
            stop_lease=lambda value: stopped.append(value) or True,
        )
        self.during_compile = lambda: self.edit_and_undo(self.inputs / "Main.hx")
        with (
            patch.object(play, "pinned_haxe_installation"),
            patch.object(play, "verify_pinned_haxe"),
            patch.object(play, "haxe_server_compatibility", return_value={}),
            patch.object(play, "OwnedHaxeServer", return_value=owner),
        ):
            code, text = self.play("--compile-only", server=("auto",))
            self.assertEqual((code, stopped), (0, [lease]), text)
            self.during_compile = lambda: None
            code, text = self.play("--compile-only", server=("auto",))
            self.assertEqual((code, stopped), (0, [lease]), text)

    def test_file_added_and_removed_during_the_compile_is_never_reused(self) -> None:
        package = self.inputs / "package"
        package.mkdir()
        (package / "Kept.hx").write_text("class Kept {}\n", encoding="utf-8")

        def add_and_remove() -> None:
            (package / "Added.hx").write_text("class Added {}\n", encoding="utf-8")
            (package / "Added.hx").unlink()

        inputs = self.generation_inputs
        self.generation_inputs = lambda: [*inputs(), InputPath("repo/package", package)]
        self.during_compile = add_and_remove
        self.assertEqual(self.play("--compile-only")[0], 0)
        self.during_compile = lambda: None
        self.assertEqual(self.play("--build-only")[0], 0)
        self.assertEqual(self.compiles, 2)

    def test_receipt_write_error_keeps_the_finished_compile(self) -> None:
        with patch.object(play, "write_generation_receipt", side_effect=OSError("disk full")):
            code, text = self.play("--compile-only")
        self.assertEqual(code, 0, text)
        self.assertIn("disk full", text)
        self.assertTrue(self.generated_file().is_file())
        self.assertEqual(self.play("--build-only")[0], 0)
        self.assertEqual(self.compiles, 2)

    def test_haxe_environment_change_compiles_again(self) -> None:
        self.assertEqual(self.play("--compile-only")[0], 0)
        code, text = self.play("--build-only", HAXE_LIBCACHE="/other")
        self.assertEqual((code, self.compiles), (0, 2), text)
        self.assertIn("environment added: HAXE_LIBCACHE", text)

    def test_receipt_names_the_exact_haxe_arguments(self) -> None:
        def arguments(*options: str) -> list[str]:
            args = play.parse_args(list(options))
            with patch.object(play, "haxe_generation_inputs", self.generation_inputs):
                request = play.play_generation_request(
                    args, platform_name="macos", selected_pilot=args.pilot
                )
            return request["configuration"]["haxeArguments"]

        self.assertIn("hxc_project_layout=unity", arguments("--layout", "unity"))
        self.assertIn("caxecraft_pilot", arguments("--pilot", "launch-smoke"))
        choices = [
            arguments(*options)
            for options in (
                (),
                ("--layout", "unity"),
                ("--layout", "package"),
                ("--pilot", "launch-smoke"),
                ("--pilot", "move-jump-edit"),
                ("--raylib-configuration", "memory-software"),
                ("--renderer", "immediate-baseline"),
                ("--benchmark-renderer",),
                ("--compiler-cache-report",),
            )
        ]
        self.assertEqual(len({tuple(choice) for choice in choices}), len(choices))

    def test_play_through_a_borrowed_server_leaves_no_record(self) -> None:
        borrowed = SimpleNamespace(owned=False, connection=SimpleNamespace(endpoint="127.0.0.1:1"))
        with (
            patch.object(play, "pinned_haxe_installation"),
            patch.object(play, "verify_pinned_haxe"),
            patch.object(play, "attached_server", return_value=borrowed),
        ):
            for command in (("--compile-only",), ()):
                before = self.compiles
                code, text = self.play(
                    *command, server=("attach", "--haxe-server-endpoint", "127.0.0.1:1")
                )
                self.assertEqual((code, self.compiles), (0, before + 1), text)
                self.assertIn("borrowed Haxe server", text)
        self.assertEqual(self.play()[0], 0)
        self.assertEqual(self.compiles, 3)

    def test_fresh_evidence_requests_always_compile(self) -> None:
        self.assertEqual(self.play("--compile-only")[0], 0)
        code, text = self.play(HAXE_NO_SERVER="1")
        self.assertEqual((code, self.compiles), (0, 2), text)
        self.assertEqual(self.play("--build-only", HAXE_NO_SERVER="1")[0], 0)
        self.assertEqual(self.compiles, 2)
        # The benchmark stops at its first native step; only the Haxe step matters.
        self.compile_native = lambda *_a, **_k: (_ for _ in ()).throw(play.PlayFailure("stop"))
        for expected in (3, 4):
            code, text = self.play("--benchmark-renderer", "--pilot", "move-jump-edit")
            self.assertEqual((code, self.compiles), (1, expected), text)

    def test_explicit_rebuild_options_still_compile(self) -> None:
        self.assertEqual(self.play("--compile-only")[0], 0)
        for expected, arguments in enumerate(
            (("--no-build-cache",), ("--cold",), ("--build-only", "--cold"), ("--compile-only",)),
            start=2,
        ):
            with self.subTest(arguments=arguments):
                self.assertEqual(self.play(*arguments)[0], 0)
                self.assertEqual(self.compiles, expected)

    def test_long_limit_needs_a_prepare_command(self) -> None:
        code, text = self.play("--haxe-timeout-seconds", "601")
        self.assertEqual((code, self.compiles), (1, 0))
        self.assertIn("--build-only", text)
        code, text = self.play("--build-only", "--haxe-timeout-seconds", "3601")
        self.assertEqual((code, self.compiles), (1, 0))
        code, text = self.play("--build-only", "--haxe-timeout-seconds", "1800")
        self.assertEqual((code, self.timeouts), (0, [1800]), text)
        self.assertEqual(self.play("--compile-only")[0], 0)
        self.assertEqual(self.timeouts[-1], 120)

    def test_timeout_names_the_command_that_works(self) -> None:
        def expire() -> None:
            raise play.PlayFailure("compile could not run") from subprocess.TimeoutExpired("haxe", 120)

        self.during_compile = expire
        code, text = self.play()
        self.assertEqual((code, self.launches), (1, 0))
        self.assertIn("--build-only --haxe-timeout-seconds 3600", text)
        # A pilot cannot be combined with --build-only, so it gets other advice.
        code, text = self.play("--pilot", "launch-smoke")
        self.assertEqual(code, 1)
        self.assertNotIn("--build-only", text)
        self.assertIn("--haxe-timeout-seconds up to 600", text)


if __name__ == "__main__":
    unittest.main()
