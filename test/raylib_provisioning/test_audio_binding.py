#!/usr/bin/env python3
"""Adversarial tests for Caxecraft's precise pinned Raylib audio slice."""

from __future__ import annotations

import copy
import json
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from scripts.raylib.audio_binding import (  # noqa: E402
    BindingFailure,
    LOCK_PATH,
    PROBE_PATH,
    SELECTION_PATH,
    load_lock,
    load_selection,
    render_abi_probe,
    render_files,
    validate_lock,
    validate_selection,
)
from scripts.raylib.core_binding import SEPARATE_GENERATED_FILES, load_lock as load_core_lock  # noqa: E402


class RaylibAudioBindingTests(unittest.TestCase):
    def test_repository_lock_and_generated_files_are_current(self) -> None:
        lock = load_lock()
        rendered = render_files(lock)
        self.assertEqual(rendered, render_files(lock))
        self.assertEqual(set(rendered), {"RaylibAudio.hx", "Sound.hx"})
        for name, value in rendered.items():
            self.assertEqual((ROOT / "src/raylib/raw" / name).read_text(encoding="utf-8"), value)
            self.assertIn(name, SEPARATE_GENERATED_FILES)
        self.assertEqual(PROBE_PATH.read_text(encoding="utf-8"), render_abi_probe(lock))

    def test_slice_is_exact_and_stays_out_of_the_core(self) -> None:
        self.assertEqual(
            load_selection()["functions"],
            [
                "CloseAudioDevice",
                "InitAudioDevice",
                "IsAudioDeviceReady",
                "IsSoundPlaying",
                "IsSoundValid",
                "LoadSound",
                "PlaySound",
                "SetMasterVolume",
                "SetSoundPitch",
                "SetSoundVolume",
                "UnloadSound",
            ],
        )
        core = load_core_lock()["declarations"]
        core_names = {item["name"] for kind in ("records", "functions") for item in core[kind]}
        self.assertFalse(core_names & (set(load_selection()["functions"]) | {"Sound"}))

    def test_rendered_source_has_no_escape_hatch_and_tells_the_ownership_rule(self) -> None:
        rendered = "\n".join(render_files(load_lock()).values())
        for forbidden in ("Dynamic", "untyped", "__c__", "@:native", "@:c.name(", "new "):
            self.assertNotIn(forbidden, rendered)
        self.assertIn("LoadSound(fileName:c.CStringRef):Sound", rendered)
        self.assertIn("extern class Sound {}", rendered)
        self.assertIn("Call `UnloadSound` exactly once before closing the audio device.", rendered)
        self.assertIn("The mixer thread reads the native sample data after this call returns", rendered)

    def test_selection_and_lock_drift_fail_closed(self) -> None:
        lock = copy.deepcopy(load_lock())
        lock["selection"]["sha256"] = "0" * 64
        with self.assertRaisesRegex(BindingFailure, "selection hash is stale"):
            validate_lock(lock)

        lock = copy.deepcopy(load_lock())
        lock["declarations"]["functions"][0]["name"] = "PlayMusicStream"
        with self.assertRaisesRegex(BindingFailure, "declaration inventory is stale"):
            validate_lock(lock)

        lock = copy.deepcopy(load_lock())
        lock["declarations"]["records"][0]["canonicalAbi"]["size"] = 48
        with self.assertRaisesRegex(BindingFailure, "declaration digest is stale"):
            validate_lock(lock)

        selection = copy.deepcopy(load_selection())
        selection["resourceContracts"][0]["unload"] = "CloseWindow"
        with self.assertRaisesRegex(BindingFailure, "names an unselected function"):
            validate_selection(selection)

    def test_selection_and_lock_schemas_are_closed_documents(self) -> None:
        for path in (
            ROOT / "docs/specs/raylib-audio-selection.schema.json",
            ROOT / "docs/specs/raylib-audio-binding-lock.schema.json",
        ):
            schema = json.loads(path.read_text(encoding="utf-8"))
            self.assertEqual(schema["$schema"], "https://json-schema.org/draft/2020-12/schema")
            self.assertFalse(schema["additionalProperties"])
        self.assertTrue(SELECTION_PATH.is_file())
        self.assertTrue(LOCK_PATH.is_file())


if __name__ == "__main__":
    unittest.main()
