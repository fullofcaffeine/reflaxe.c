"""Guard scripts must not pipe text into a reader that can stop early.

Under `set -o pipefail`, a pipeline fails if any command in it fails. When
`printf`/`echo` writes text into `grep -q`, `awk '... exit'`, or `head`, the
reader can stop at its first match while the writer is still writing. The
writer then gets SIGPIPE ("printf: write error: Broken pipe"), the pipeline
counts as failed even though the reader found its match, and the hook stops.
It happens at random and more often on a loaded host: haxe_c-wlap.29 records
the formatter check failing this way on 2026-12-09, and the gitleaks check
blocking a merge commit twice on 2026-12-19. Match the text without a pipe
instead, for example with `[[ ... =~ ... ]]` or a here-string.
"""

from __future__ import annotations

import re
import subprocess
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SCRIPT_ROOTS = (ROOT / "scripts", ROOT / ".beads" / "hooks")
# A pipe into a reader that can stop before its writer finishes: grep with
# -q/-m/-l (alone or combined, short or long form), head, awk with exit, or
# sed ending with q. Any writer counts, because every writer can get SIGPIPE.
EARLY_EXIT_READER = re.compile(
    r"\|\s*(?:"
    r"grep\b(?:\s+-[^\s-]*[qml][^\s]*|\s+--(?:quiet|silent|max-count|files-with-matches)\b|\s+-[^\s]+)*?"
    r"(?:\s+-[^\s-]*[qml][^\s]*|\s+--(?:quiet|silent|max-count|files-with-matches)\b)"
    r"|head\b|awk\b[^|\n]*\bexit\b|sed\b[^|\n]*\d*q\b)"
)


def tracked_files() -> list[Path]:
    """List tracked files under the script roots, so local untracked files do not matter."""

    listed = subprocess.run(
        ["git", "ls-files", "-z", "--", *(str(root.relative_to(ROOT)) for root in SCRIPT_ROOTS)],
        cwd=ROOT, check=True, capture_output=True,
    ).stdout.decode("utf-8").split("\0")
    return sorted(ROOT / name for name in listed if name)


def logical_lines(text: str) -> list[tuple[int, str]]:
    """Join a line that ends in a pipe or a backslash with the line after it."""

    joined: list[tuple[int, str]] = []
    pending: tuple[int, str] | None = None
    for number, line in enumerate(text.splitlines(), 1):
        if line.lstrip().startswith("#"):
            continue
        start, current = pending if pending is not None else (number, "")
        current = current + " " + line.strip() if current else line.strip()
        if current.endswith("|") or current.endswith("\\"):
            pending = (start, current.rstrip("\\"))
            continue
        pending = None
        joined.append((start, current))
    if pending is not None:
        joined.append(pending)
    return joined


def pipefail_scripts() -> list[Path]:
    scripts: list[Path] = []
    for root in SCRIPT_ROOTS:
        for path in tracked_files():
            if root not in path.parents:
                continue
            if not path.is_file() or path.is_symlink():
                continue
            try:
                text = path.read_text(encoding="utf-8")
            except (UnicodeDecodeError, OSError):
                continue
            first = text.split("\n", 1)[0]
            if (path.suffix == ".sh" or first.startswith("#!") and "sh" in first) and "pipefail" in text:
                scripts.append(path)
    return scripts


class PipefailReaderTest(unittest.TestCase):
    def test_pattern_catches_the_known_shapes(self) -> None:
        for line in (
            "if printf '%s' \"$HELP\" | grep -q '\\<git\\>'; then",
            "v=\"$(printf '%s\\n' \"$help\" | awk '/^X / {print $3; exit}')\"",
            "echo \"$text\" | head -1",
            "git ls-files | grep -E -q '^src/'",
            "cat \"$file\" | grep --quiet needle",
            "printf '%s' \"$x\" | grep -l x",
            "printf '%s' \"$x\" | sed 1q",
        ):
            with self.subTest(line=line):
                self.assertRegex(line, EARLY_EXIT_READER)
        for line in (
            "if [[ \"$HELP\" =~ (^|[^[:alnum:]_])git([^[:alnum:]_]|$) ]]; then",
            "v=\"$(awk '/^X / && !found {print $3; found = 1}' <<<\"$help\")\"",
            "printf '%s\\n' \"$text\" | sort",
        ):
            with self.subTest(line=line):
                self.assertNotRegex(line, EARLY_EXIT_READER)

    def test_a_pipe_split_across_lines_is_joined(self) -> None:
        joined = logical_lines("printf '%s' \"$x\" |\n  grep -q x\n")
        self.assertEqual(len(joined), 1)
        self.assertRegex(joined[0][1], EARLY_EXIT_READER)

    def test_no_pipefail_script_pipes_into_an_early_exit_reader(self) -> None:
        scripts = pipefail_scripts()
        self.assertTrue(scripts, "expected at least one pipefail guard script")
        offenders = []
        for path in scripts:
            for number, line in logical_lines(path.read_text(encoding="utf-8")):
                if EARLY_EXIT_READER.search(line):
                    offenders.append(f"{path.relative_to(ROOT)}:{number}: {line.strip()}")
        self.assertEqual(offenders, [], "early-exit readers under pipefail:\n" + "\n".join(offenders))


if __name__ == "__main__":
    unittest.main()
