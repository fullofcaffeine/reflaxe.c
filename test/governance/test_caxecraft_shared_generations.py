#!/usr/bin/env python3
"""Prove that worktrees can share finished compiles without trusting the store.

The store is one folder that several launcher processes use at the same time.
These tests therefore start real processes for writers, readers, and removal.
A small C project stands in for the generated game; no compiler runs here.
"""

from __future__ import annotations

import errno
import json
import os
import re
import signal
import subprocess
import sys
import tempfile
import textwrap
import unittest
from pathlib import Path
from unittest.mock import patch


ROOT = Path(__file__).resolve().parents[2]
CASE = ROOT / "examples/caxecraft"
sys.path.insert(0, str(CASE))

import dev_build_state  # noqa: E402
import dev_generation  # noqa: E402
import play  # noqa: E402
from dev_build_state import canonical_digest, remove_owned_directory  # noqa: E402
from dev_generation import (  # noqa: E402
    RECEIPT_FILE,
    GenerationFailure,
    PublishedGeneration,
    begin_transaction,
    current_generation,
    finalize_transaction,
    generation_mismatch,
    share_generation,
    shared_store,
    take_shared_generation,
    write_generation_receipt,
)

FILES = 12

# Every child process builds its project with this text, so parent and children
# agree on what the C of one source name must be.
CHILD = f"""
import os, shutil, sys, time
from pathlib import Path
sys.path[:0] = [{str(CASE)!r}, {str(Path(__file__).parent)!r}]
import dev_generation
from test_caxecraft_shared_generations import compiled, request, check
store, work = Path(sys.argv[1]), Path(sys.argv[2])
"""


def request(source: str) -> dict[str, object]:
    body: dict[str, object] = {
        "configuration": {}, "environment": {}, "tools": [],
        "files": [{"path": "Main.hx", "sha256": source}],
    }
    return {**body, "sha256": canonical_digest(body)}


def compiled(variant: Path, source: str, text: str = "") -> PublishedGeneration:
    """Stand in for one finished compile with its receipt."""

    variant.mkdir(parents=True, exist_ok=True)
    transaction = begin_transaction(variant)
    for index in range(FILES):
        path = transaction.generated / f"src/{index}.c"
        path.parent.mkdir(exist_ok=True)
        path.write_text(f"/* {source} {index} {text} */\n" * 50, encoding="utf-8")
    generation = finalize_transaction(variant, transaction)
    write_generation_receipt(generation, request(source))
    return generation


def check(generation: PublishedGeneration, source: str) -> None:
    """Reject a taken project that is mixed, partial, or of another source."""

    files = sorted((generation.generated / "src").iterdir())
    if len(files) != FILES or generation_mismatch(generation, request(source)) is not None:
        raise SystemExit(f"wrong project for {source}")
    for path in files:
        if path.read_text(encoding="utf-8") != f"/* {source} {path.stem}  */\n" * 50:
            raise SystemExit(f"wrong bytes for {source}: {path.name}")


class SharedGenerationTests(unittest.TestCase):
    def setUp(self) -> None:
        temporary = tempfile.TemporaryDirectory(prefix="hxc-caxecraft-shared-")
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name).resolve()
        self.store = self.root / "store"
        self.one = self.root / "one"
        self.two = self.root / "two"

    def child(self, body: str, name: str) -> subprocess.Popen[str]:
        process = subprocess.Popen(
            [sys.executable, "-B", "-c", CHILD + textwrap.dedent(body), str(self.store), str(self.root / name)],
            stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True,
        )
        self.addCleanup(lambda: (process.poll() is None and process.kill(), process.communicate()))
        return process

    def entry(self, source: str) -> Path:
        return self.store / "entries" / str(request(source)["sha256"])

    def share(self, source: str, *, text: str = "", variant: str = "one", **options) -> None:
        share_generation(self.store, compiled(self.root / variant, source, text), **options)

    def assert_miss(self, source: str, reason: str) -> None:
        with self.assertRaisesRegex(GenerationFailure, reason):
            take_shared_generation(self.store, self.two, request(source))
        self.assertEqual(list((self.two / "transactions").glob("*")), [])

    def test_other_worktree_gets_an_own_checked_copy(self) -> None:
        self.share("a")
        self.two.mkdir()
        taken = take_shared_generation(self.store, self.two, request("a"))
        check(taken, "a")
        self.assertEqual(current_generation(self.two).generated, taken.generated)
        # An edit in one worktree must reach neither the store nor another one.
        (taken.generated / "src/0.c").write_text("edited\n", encoding="utf-8")
        third = self.root / "three"
        third.mkdir()
        check(take_shared_generation(self.store, third, request("a")), "a")

    def personal_folder(self, name: str = "personal") -> Path:
        """Files that a cleanup must never reach."""

        folder = self.root / name
        for relative in ("Documents/thesis.txt", f"{'a' * 64}/mine.txt", f"{'b' * 32}/mine.txt", "photo.jpg"):
            (folder / relative).parent.mkdir(parents=True, exist_ok=True)
            (folder / relative).write_text("mine\n", encoding="utf-8")
        folder.chmod(0o700)
        return folder

    def assert_untouched(self, folder: Path) -> None:
        found = {p.relative_to(folder).as_posix() for p in folder.rglob("*") if p.is_file()}
        self.assertEqual(
            found, {"Documents/thesis.txt", f"{'a' * 64}/mine.txt", f"{'b' * 32}/mine.txt", "photo.jpg"}
        )

    def test_linked_store_folders_never_lose_foreign_files(self) -> None:
        self.two.mkdir()
        for name in ("entries", "transactions", ""):
            with self.subTest(linked=name or "store"):
                personal = self.personal_folder(f"personal-{name}")
                self.store = self.root / f"store-{name}"
                if name:
                    self.store.mkdir(mode=0o700)
                (self.store / name if name else self.store).symlink_to(personal)
                for source in "ab":
                    with self.assertRaisesRegex(GenerationFailure, "real directory"):
                        self.share(source, limit_bytes=1)
                self.assert_untouched(personal)
        self.store = self.root / "store-entries"
        self.assert_miss("a", "real directory|no shared compile")

    def test_cleanup_ignores_everything_that_is_not_an_entry(self) -> None:
        personal = self.personal_folder()
        self.share("a")
        entries, transactions = self.store / "entries", self.store / "transactions"
        for folder in (entries, transactions):
            (folder / ".DS_Store").write_text("stray\n", encoding="utf-8")
            (folder / "Documents").mkdir()
            (folder / "Documents/thesis.txt").write_text("mine\n", encoding="utf-8")
        (entries / ("c" * 64)).symlink_to(personal)
        (transactions / ("c" * 32)).symlink_to(personal)
        (entries / ("d" * 64)).write_text("a file\n", encoding="utf-8")
        abandoned = transactions / ("d" * 32)
        abandoned.mkdir()
        (abandoned / "link").symlink_to(personal)
        for path in entries.iterdir():
            os.utime(path, ns=(1, 1), follow_symlinks=False)
        self.share("b", limit_bytes=1)
        self.assertFalse(self.entry("a").exists())
        self.assertTrue(self.entry("b").is_dir())
        self.assertFalse(abandoned.exists())
        for folder in (entries, transactions):
            self.assertTrue((folder / ".DS_Store").is_file())
            self.assertTrue((folder / "Documents/thesis.txt").is_file())
        self.assertTrue((entries / ("c" * 64)).is_symlink())
        self.assert_untouched(personal)

    def test_linked_entry_is_a_miss_and_stays(self) -> None:
        personal = self.personal_folder()
        self.two.mkdir()
        self.share("a")
        self.entry("a").rename(self.root / "moved")
        self.entry("a").symlink_to(personal)
        self.assert_miss("a", "real directory")
        with self.assertRaisesRegex(GenerationFailure, "real directory"):
            self.share("a")
        self.assertTrue(self.entry("a").is_symlink())
        self.assert_untouched(personal)

    @unittest.skipIf(os.name == "nt", "folders cannot be opened there")
    def test_removal_does_not_follow_a_folder_that_became_a_link(self) -> None:
        """A check before use is not enough: the link can appear in between."""

        personal = self.personal_folder()
        for parent_is_link in (False, True):
            outer = self.root / f"outer-{parent_is_link}"
            if parent_is_link:
                outer.symlink_to(self.root / "real-outer")
                (self.root / "real-outer").mkdir()
                folder = outer / "entries"
                folder.mkdir()
                (folder / ("a" * 64)).mkdir()
            else:
                outer.mkdir()
                folder = outer / "entries"
                folder.symlink_to(personal)
            for link_was_seen in (True, False):
                with (
                    self.subTest(parent_is_link=parent_is_link, link_was_seen=link_was_seen),
                    patch.object(dev_build_state, "is_link", dev_build_state.is_link if link_was_seen else lambda _path: False),
                    self.assertRaises(OSError),
                ):
                    remove_owned_directory(folder, "a" * 64, re.compile("a{64}"))
        with self.assertRaises(OSError):
            remove_owned_directory(personal, "Documents", re.compile("[0-9a-f]{64}"))
        self.assert_untouched(personal)

    @unittest.skipIf(os.name == "nt", "folders cannot be opened there")
    def test_library_rebuild_does_not_delete_through_a_linked_cache(self) -> None:
        key = "a" * 16
        foreign = self.root / "foreign" / key
        foreign.mkdir(parents=True)
        state = {"schemaVersion": 1, "raylibCommit": play.provision.PINNED_COMMIT}
        (foreign / "hxc-caxecraft-raylib.json").write_text(json.dumps(state), encoding="utf-8")
        cache = self.root / "cache"
        cache.mkdir()
        (cache / "build").symlink_to(foreign.parent)
        with patch.object(play, "raylib_cache_key", return_value=key), self.assertRaises(OSError) as refusal:
            play.provision_raylib(
                authority="pinned-source", platform_name="macos", raylib_configuration="desktop",
                source=None, cache_root=cache, cc="cc", cxx="c++", cmake="cmake",
                generator="Ninja", allow_network=False, rebuild=True,
            )
        self.assertIn(f"{cache / 'build'} is a link", str(refusal.exception))
        self.assertTrue((foreign / "hxc-caxecraft-raylib.json").is_file())

    def test_staging_refuses_a_linked_bin_and_keeps_foreign_files(self) -> None:
        for stage in (play.stage_runtime_assets, play.stage_content_catalogs):
            with self.subTest(stage=stage.__name__):
                variant = play.prepare_output_root(self.root / stage.__name__)
                personal = self.root / f"personal-{stage.__name__}"
                for relative in ("content/mine.txt", "assets/mine.png"):
                    (personal / relative).parent.mkdir(parents=True)
                    (personal / relative).write_text("mine", encoding="utf-8")
                (variant / "bin").symlink_to(personal)
                with self.assertRaisesRegex(play.PlayFailure, "bin is a link"):
                    stage(variant / "bin")
                self.assertEqual(
                    sorted(p.relative_to(personal).as_posix() for p in personal.rglob("*") if p.is_file()),
                    ["assets/mine.png", "content/mine.txt"],
                )

    @unittest.skipIf(os.name == "nt", "folders cannot be opened there")
    def test_raygui_rebuild_does_not_delete_through_a_linked_cache(self) -> None:
        source, foreign, cache = self.root / "raylib", self.root / "foreign", self.root / "cache"
        (source / "src").mkdir(parents=True)
        (source / "src/raylib.h").write_text("", encoding="utf-8")
        cache.mkdir()
        (cache / "build").symlink_to(foreign)
        identity = {
            "schemaVersion": 1, "authority": "pinned-source",
            "rayguiSourceTreeSha256": play.raygui_provision.PINNED_TREE[0],
            "rayguiProvisionerSha256": "hash", "raylibHeaderSha256": "hash",
            "compiler": "cc", "compilerVersion": "1", "archiver": {},
        }
        state = foreign / canonical_digest(identity)[:16] / "hxc-caxecraft-raygui.json"
        state.parent.mkdir(parents=True)
        state.write_text(json.dumps({"schemaVersion": 1, "identity": identity}), encoding="utf-8")
        with (
            patch.object(play.raygui_provision, "pinned_source", return_value=source),
            patch.object(play.raygui_provision, "sha256_file", return_value="hash"),
            patch.object(play.raygui_provision, "tool_file_identity", return_value={}),
            patch.object(play, "tool_version", return_value="1"),
            self.assertRaises(OSError) as refusal,
        ):
            play.provision_raygui(
                raylib_source=source, source=None, cache_root=cache, cc="cc",
                archiver="ar", allow_network=False, rebuild=True,
            )
        self.assertIn(f"{cache / 'build'} is a link", str(refusal.exception))
        self.assertTrue(state.is_file())

    def test_store_of_another_user_is_refused(self) -> None:
        if os.name == "nt":
            self.skipTest("Windows has no user numbers")
        self.share("a")
        self.two.mkdir()
        with patch.object(dev_generation.os, "getuid", return_value=os.getuid() + 1):
            self.assert_miss("a", "private")

    def test_taken_project_gets_the_receipt_of_this_request(self) -> None:
        """The same C can already be here with the receipt of another request."""

        self.share("a")
        local = compiled(self.two, "a")
        write_generation_receipt(local, request("b"))
        taken = take_shared_generation(self.store, self.two, request("a"))
        self.assertEqual(taken.generation_id, local.generation_id)
        self.assertIsNone(generation_mismatch(current_generation(self.two), request("a")))

    def test_store_is_private_to_the_user(self) -> None:
        self.share("a")
        if os.name != "nt":
            self.assertEqual(self.store.stat().st_mode & 0o777, 0o700)
            self.store.chmod(0o755)
            self.two.mkdir()
            self.assert_miss("a", "private")

    def test_missing_damaged_and_foreign_entries_are_misses(self) -> None:
        self.two.mkdir()
        self.assert_miss("a", "no shared compile")
        self.assertFalse(self.store.exists())
        other = self.root / "other.c"
        other.write_text("other\n", encoding="utf-8")

        def replace_receipt(entry: Path) -> None:
            receipt = compiled(self.root / "b", "b").root / RECEIPT_FILE
            (entry / RECEIPT_FILE).write_bytes(receipt.read_bytes())

        def link(entry: Path) -> None:
            (entry / "generated/src/0.c").unlink()
            (entry / "generated/src/0.c").symlink_to(other)

        damages = {
            "edited file": lambda e: (e / "generated/src/0.c").write_text("x\n", encoding="utf-8"),
            "missing file": lambda e: (e / "generated/src/0.c").unlink(),
            "added file": lambda e: (e / "generated/extra.c").write_text("x\n", encoding="utf-8"),
            "missing receipt": lambda e: (e / RECEIPT_FILE).unlink(),
            "half receipt": lambda e: (e / RECEIPT_FILE).write_text("{", encoding="utf-8"),
            "nested receipt": lambda e: (e / RECEIPT_FILE).write_text("[" * 200_000, encoding="utf-8"),
            "foreign receipt": replace_receipt,
            "symbolic link": link,
        }
        if hasattr(os, "mkfifo"):
            damages["pipe"] = lambda e: os.mkfifo(e / "generated/pipe.c")
        for name, damage in damages.items():
            with self.subTest(damage=name):
                self.share("a")
                damage(self.entry("a"))
                self.assert_miss("a", "shared compile")
                # The next finished compile repairs the entry.
                self.share("a", variant=f"repair-{name}")
                check(take_shared_generation(self.store, self.root / f"repair-{name}", request("a")), "a")

    def test_equal_inputs_with_different_c_are_never_shared(self) -> None:
        self.share("a")
        with self.assertRaisesRegex(GenerationFailure, "different C"):
            self.share("a", text="unstable")
        self.assertFalse(self.entry("a").exists())

    def test_worktree_path_is_never_stored(self) -> None:
        for options in (
            {"worktree_paths": ("/work/tree",)},
            {"worktree_paths": ("/other", "/work/tree")},
            {"home": "/work"},
        ):
            with self.subTest(options=options):
                with self.assertRaisesRegex(GenerationFailure, "names a private path"):
                    self.share("a", text="/work/tree/x", **options)
                self.assertFalse(self.entry("a").exists())
        self.share("a", text="/", home="/")
        self.assertTrue(self.entry("a").is_dir())

    def test_full_disk_leaves_no_entry_and_no_rest(self) -> None:
        generation = compiled(self.one, "a")
        real = dev_generation.shutil.copyfile
        calls = 0

        def full(source, target, **options):
            nonlocal calls
            calls += 1
            if calls > 3:
                raise OSError(errno.ENOSPC, "no space left on device")
            return real(source, target, **options)

        with patch.object(dev_generation.shutil, "copyfile", full):
            with self.assertRaises(OSError):
                share_generation(self.store, generation)
        self.assertFalse(self.entry("a").exists())
        self.assertEqual(list((self.store / "transactions").iterdir()), [])
        share_generation(self.store, generation)
        self.two.mkdir()
        calls = 0
        with patch.object(dev_generation.shutil, "copyfile", full), self.assertRaisesRegex(
            GenerationFailure, "no space left"
        ):
            take_shared_generation(self.store, self.two, request("a"))
        self.assertEqual(list((self.two / "transactions").iterdir()), [])
        check(take_shared_generation(self.store, self.two, request("a")), "a")

    def test_size_limit_removes_the_longest_unused_entry(self) -> None:
        self.two.mkdir()
        for index, source in enumerate("abc"):
            self.share(source)
            os.utime(self.entry(source), ns=(index, index))
        take_shared_generation(self.store, self.two, request("a"))
        # The store counts folders too. They are tiny on macOS and 4 KiB on Linux.
        size = sum(p.lstat().st_size for p in self.entry("a").rglob("*"))
        self.share("d", limit_bytes=int(size * 3.5))
        self.assertEqual(
            [source for source in "abcd" if self.entry(source).exists()], ["a", "c", "d"]
        )
        self.share("e", limit_bytes=1)
        self.assertEqual([source for source in "acde" if self.entry(source).exists()], ["e"])

    def test_killed_writer_leaves_no_entry_and_no_lock(self) -> None:
        writer = self.child(
            """
            generation = compiled(work, "a")
            real, count = shutil.copyfile, 0
            def slow(source, target, **options):
                global count
                count += 1
                if count == 5:
                    print("copying", flush=True)
                    time.sleep(60)
                return real(source, target, **options)
            shutil.copyfile = slow
            dev_generation.share_generation(store, generation)
            """,
            "writer",
        )
        self.assertEqual(writer.stdout.readline(), "copying\n")
        self.assertEqual(len(list((self.store / "transactions").iterdir())), 1)
        writer.send_signal(signal.SIGKILL if os.name != "nt" else signal.SIGTERM)
        writer.wait(timeout=30)
        self.two.mkdir()
        self.assert_miss("a", "no shared compile")
        self.share("a")
        self.assertEqual(list((self.store / "transactions").iterdir()), [])
        check(take_shared_generation(self.store, self.two, request("a")), "a")

    def test_busy_store_is_a_miss_after_a_limited_wait(self) -> None:
        self.share("a")
        holder = self.child(
            """
            with dev_generation.VariantLock(store / "store.lock"):
                print("held", flush=True)
                time.sleep(60)
            """,
            "holder",
        )
        self.assertEqual(holder.stdout.readline(), "held\n")
        self.two.mkdir()
        with patch.object(dev_generation, "SHARED_STORE_WAIT_SECONDS", 0.2):
            self.assert_miss("a", "busy")
            with self.assertRaisesRegex(GenerationFailure, "busy"):
                self.share("b")

    def test_writers_readers_and_removal_in_real_processes(self) -> None:
        """No reader may see a partial project or lose one while it copies."""

        writer = """
            for turn in range(12):
                source = "abc"[turn % 3]
                dev_generation.share_generation(store, compiled(work / str(turn), source))
            """
        reader = """
            hits = 0
            work.mkdir()
            deadline = time.monotonic() + 60
            while hits < 25 and time.monotonic() < deadline:
                for source in "abc":
                    try:
                        check(dev_generation.take_shared_generation(store, work, request(source)), source)
                        hits += 1
                    except dev_generation.GenerationFailure as error:
                        if "no shared compile" not in str(error):
                            raise
            print(hits)
            """
        remover = """
            for turn in range(20):
                dev_generation.share_generation(store, compiled(work / str(turn), "d"), limit_bytes=1)
                time.sleep(0.01)
            """
        self.share("a")
        processes = [self.child(writer, f"writer-{i}") for i in range(3)]
        processes += [self.child(remover, "remover")]
        readers = [self.child(reader, f"reader-{i}") for i in range(3)]
        # Removal can empty the store after the last writer; keep hits possible.
        for process in processes:
            _, errors = process.communicate(timeout=120)
            self.assertEqual((process.returncode, errors), (0, ""))
        for source in "abc":
            self.share(source)
        for process in readers:
            output, errors = process.communicate(timeout=120)
            self.assertEqual((process.returncode, errors), (0, ""))
            self.assertGreaterEqual(int(output), 25)
        self.assertEqual(list((self.store / "transactions").iterdir()), [])
        for entry in (self.store / "entries").iterdir():
            self.assertTrue((entry / RECEIPT_FILE).is_file())

    def test_place_of_the_store(self) -> None:
        home = {"HOME": str(self.root), "LOCALAPPDATA": str(self.root / "local")}
        name = Path("haxe.c/caxecraft-compiles-v1")
        for platform_name, variables, expected in (
            ("macos", {}, self.root / "Library/Caches"),
            ("linux", {}, self.root / ".cache"),
            ("linux", {"XDG_CACHE_HOME": str(self.root / "xdg")}, self.root / "xdg"),
            ("windows", {}, self.root / "local"),
            ("macos", {"CAXECRAFT_SHARED_COMPILES": str(self.root / "own")}, self.root / "own"),
        ):
            with self.subTest(platform=platform_name, variables=variables):
                self.assertEqual(shared_store({**home, **variables}, platform_name), expected / name)
        for variables, reason in (
            ({"CAXECRAFT_SHARED_COMPILES": "off"}, "off"),
            ({"CI": "true"}, "CI"),
            ({"CI": "1", "CAXECRAFT_SHARED_COMPILES": str(self.root)}, "CI"),
            ({"CAXECRAFT_SHARED_COMPILES": "relative"}, "absolute"),
            ({"CAXECRAFT_SHARED_COMPILES": str(CASE)}, "repository"),
            ({"HOME": ""}, "HOME"),
        ):
            with self.subTest(variables=variables):
                with self.assertRaisesRegex(GenerationFailure, reason):
                    shared_store({**home, **variables}, "macos")
        self.assertEqual(shared_store({**home, "CI": "false"}, "macos").name, name.name)

    def test_store_path_below_the_chosen_folder_is_not_in_a_repository(self) -> None:
        name = "haxe.c/caxecraft-compiles-v1"
        for number, marker in enumerate(("haxe.c/.git", f"{name}/.git", "linked")):
            base = self.root / f"base-{number}"
            if marker == "linked":
                (self.root / "checkout/.git").mkdir(parents=True)
                base.mkdir()
                (base / "haxe.c").symlink_to(self.root / "checkout")
            else:
                (base / marker).mkdir(parents=True)
            with self.subTest(marker=marker), self.assertRaisesRegex(GenerationFailure, "repository"):
                shared_store({"CAXECRAFT_SHARED_COMPILES": str(base)}, "macos")


if __name__ == "__main__":
    unittest.main()
