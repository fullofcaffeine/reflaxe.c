#!/usr/bin/env python3
"""Play two short journeys through a level with a mistake in the real game.

What it protects: a faulty rule or a damaged next level must never close the game
or trap the player. The probes check the rules of that promise. This check covers
the wiring between them, which lives in `CaxecraftApp` and runs only in the real
program: message, pause, menu, restart, and a talk that hides the message.

How it works: the check copies the verified game, gives it the small level
`test/fixtures/caxemap/runtime-level-problem.caxemap` as its first level, and
plays one Piloscript from `test/fixtures/pilots/`. The scripts own the screens and
counts that they expect. This file checks only which events a player could see,
because Piloscript has no word for them.

Nobody runs this for you. No npm test, commit hook, or CI lane starts it today, so it
protects nothing until a person runs it; `haxe_c-xge.20.21` owns that for all pilots.
The game is not built here. Build it first with
`play.py --pilot adventure-journey --raylib-configuration memory-software`.
The check refuses an older build. It lives in `test/`, because every script beside
`play.py` is a build input, and an edit here must not need a new build.
"""

from __future__ import annotations

import json
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

CASE = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(CASE))

import play  # noqa: E402

LEVEL = CASE / "test/fixtures/caxemap/runtime-level-problem.caxemap"
PILOTS = CASE / "test/fixtures/pilots"
RAYLIB_CONFIGURATION = "memory-software"
OBSERVATION = "CAXECRAFT_AGENT_OBSERVATION="


class LevelProblemPilotFailure(RuntimeError):
    """One journey did not go as its script or this check expects."""


def make_content(destination: Path) -> str:
    """Copy the runtime content with the small level first, and return the next level's path."""

    shutil.copytree(
        CASE,
        destination,
        ignore=shutil.ignore_patterns("_build", ".cache", "__pycache__", "expected", "src", "native"),
    )
    campaign_path = destination / "campaigns/first-adventure/campaign.json"
    campaign = json.loads(campaign_path.read_text(encoding="utf-8"))
    entry = next(level for level in campaign["levels"] if level["id"] == campaign["entryLevel"])
    following = next(level for level in campaign["levels"] if level["id"] != campaign["entryLevel"])
    shutil.copyfile(LEVEL, destination / entry["path"])
    campaign["levels"] = sorted((entry, following), key=lambda level: level["id"])
    campaign["transitions"] = [
        {
            "exit": exit_id,
            "sourceLevel": entry["id"],
            "destinationLevel": following["id"],
            "destinationEntrance": "default",
            "handoff": "loading",
            "sourceAnchor": "default",
            "required": exit_id == "exit.road",
        }
        for exit_id in ("exit.gate", "exit.road")
    ]
    campaign_path.write_text(json.dumps(campaign, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
    for pilot in PILOTS.glob("*.piloscript"):
        shutil.copyfile(pilot, destination / "pilots" / pilot.name)
    refreshed = subprocess.run(
        ["haxe", "--cwd", str(destination), "-cp", str(CASE / "src"), "--run", "caxecraft.tools.ContentRefreshMain"],
        cwd=CASE,
        capture_output=True,
        text=True,
        timeout=300,
        check=False,
    )
    if refreshed.returncode != 0:
        raise LevelProblemPilotFailure(f"the test content could not be prepared: {refreshed.stdout}{refreshed.stderr}")
    return following["path"]


def play_journey(bin_directory: Path, content: Path, run: Path, pilot: str, damaged_level: str | None) -> list[dict[str, object]]:
    """Run one script in a private copy of the game and return its observations in order."""

    shutil.copytree(bin_directory, run)
    play.stage_content_catalogs(run, source_root=content, runtime_pilot=f"pilots/{pilot}.piloscript")
    if damaged_level is not None:
        # The receipt of the package still names the good bytes, as after a broken download.
        (run / "content" / damaged_level).write_text("this is not a level\n", encoding="utf-8")
    process = play.run([str(run / "caxecraft")], cwd=run, timeout=180, label=f"level problem pilot {pilot}")
    lines = process.stdout.splitlines()
    problems = [line for line in lines if "Piloscript mismatch" in line or "CAXECRAFT_AGENT_ERROR" in line]
    if problems:
        raise LevelProblemPilotFailure(f"{pilot}: {problems[0]}")
    return [json.loads(line[len(OBSERVATION) :]) for line in lines if line.startswith(OBSERVATION)]


def expect_events(pilot: str, observations: list[dict[str, object]], expected: list[tuple[bool, bool]]) -> None:
    """Compare the visible message and the visible small sign at each checkpoint."""

    seen = [
        ("level-problem" in observation["events"], "level-stopped" in observation["events"])
        for observation in observations
    ]
    if seen != expected:
        raise LevelProblemPilotFailure(f"{pilot}: (message, sign) at the checkpoints was {seen}, expected {expected}")


def require_current_build() -> Path:
    """Ask the ordinary content path to prove that the built game matches this source."""

    command = [
        sys.executable,
        str(CASE / "play.py"),
        "--content-feedback",
        "--pilot",
        "adventure-journey",
        "--raylib-configuration",
        RAYLIB_CONFIGURATION,
    ]
    if subprocess.run(command, cwd=CASE.parents[1], check=False).returncode != 0:
        raise LevelProblemPilotFailure(
            "build the current game first: python3 examples/caxecraft/play.py --pilot adventure-journey "
            f"--raylib-configuration {RAYLIB_CONFIGURATION}"
        )
    variant = f"{play.host_platform()}-{RAYLIB_CONFIGURATION}-split-pilot-adventure-journey"
    return CASE / "_build/play/variants" / variant / "bin"


def check_journeys(bin_directory: Path) -> None:
    """Play both journeys with the given game."""

    with tempfile.TemporaryDirectory(prefix="caxecraft-level-problem-") as scratch:
        root = Path(scratch)
        content = root / "content"
        next_level = make_content(content)

        fault = "level-rule-fault"
        expect_events(
            fault,
            play_journey(bin_directory, content, root / fault, fault, None),
            [(False, False), (True, False), (False, True), (False, False)],
        )
        # The talk covers the message, so the message waits until the talk ends.
        broken_exit = "level-broken-exit"
        expect_events(
            broken_exit,
            play_journey(bin_directory, content, root / broken_exit, broken_exit, next_level),
            [(False, False), (True, False), (False, False)],
        )


def main() -> int:
    try:
        check_journeys(require_current_build())
    except (LevelProblemPilotFailure, play.PlayFailure) as error:
        print(f"level_problem_pilots: {error}", file=sys.stderr)
        return 1
    print("level_problem_pilots: a rule fault and a broken exit keep the game open")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
