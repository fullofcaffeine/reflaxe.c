#!/usr/bin/env python3
"""Name the CPU model of the machine that runs a compile-time measurement.

Why this exists: GitHub-hosted runners with the same image and CPU count can
sit on different processors. In the hosted compile-time baseline, one
Caxecraft build took 68 s on one run and 116 s on a later run, with the same
allocated bytes, peak memory, and work counters. A slower processor is the
likely explanation, but the reports could not show it, because Python's
`platform.processor()` returns an empty string on Linux (haxe_c-wlap.31).

How it works: each operating system has one place that names the processor.
Linux has the `model name` line in /proc/cpuinfo, with `lscpu` as a fallback
for ARM kernels that print no such line. macOS has the `machdep.cpu.brand_string`
sysctl. Windows has `ProcessorNameString` in the registry. When none of them
answers, the probe returns "unknown" instead of an empty string, so a reader
can tell a failed probe from a missing field. Two "unknown" values never
count as a match.

The profilers record the result as `host.cpuModel`, and the baseline workflow
writes it to runner.txt by running this file. Compare two baseline numbers
only when their CPU models match (docs/test-performance.md).

The probe records the model name only, not a clock frequency. Hosted virtual
machines often hide the frequency files, and the model name already
identifies the processor part.
"""

from __future__ import annotations

import subprocess
import sys
from collections.abc import Callable

UNKNOWN_CPU_MODEL = "unknown"

# Each reader returns None when its source is missing or fails. The probe
# takes them as parameters so the tests can supply fixed samples.
TextReader = Callable[[str], "str | None"]
CommandRunner = Callable[[tuple[str, ...]], "str | None"]
RegistryReader = Callable[[], "str | None"]


def clean_model(value: str | None) -> str | None:
    """Collapse runs of whitespace; return None for a missing or blank name.

    `lscpu` prints "-" for a field that it cannot fill, so "-" is no name.
    """

    if value is None:
        return None
    collapsed = " ".join(value.split())
    return collapsed if collapsed not in ("", "-") else None


def field_value(text: str, field: str) -> str | None:
    """Return the first `field: value` (or `field<TAB>: value`) value in text."""

    for line in text.splitlines():
        name, separator, value = line.partition(":")
        if separator and name.strip() == field:
            model = clean_model(value)
            if model is not None:
                return model
    return None


def model_from_cpuinfo(text: str) -> str | None:
    """Read the first `model name` line of Linux /proc/cpuinfo."""

    return field_value(text, "model name")


def model_from_lscpu(text: str) -> str | None:
    """Read the `Model name:` line that `lscpu` prints."""

    return field_value(text, "Model name")


def read_text_file(path: str) -> str | None:
    try:
        with open(path, encoding="utf-8", errors="replace") as handle:
            return handle.read()
    except OSError:
        return None


def run_command(command: tuple[str, ...]) -> str | None:
    """Run a short read-only command; return its stdout, or None on failure."""

    try:
        completed = subprocess.run(
            command,
            check=False,
            capture_output=True,
            # Decode leniently: a decode error here would discard a profile
            # that took minutes to measure.
            encoding="utf-8",
            errors="replace",
            timeout=10,
            env={"LC_ALL": "C", "PATH": "/usr/sbin:/usr/bin:/sbin:/bin"},
        )
    except (OSError, subprocess.SubprocessError):
        return None
    return completed.stdout if completed.returncode == 0 else None


def read_windows_registry() -> str | None:
    try:
        import winreg  # Only present on Windows.
    except ImportError:
        return None
    try:
        with winreg.OpenKey(
            winreg.HKEY_LOCAL_MACHINE,
            r"HARDWARE\DESCRIPTION\System\CentralProcessor\0",
        ) as key:
            value, _kind = winreg.QueryValueEx(key, "ProcessorNameString")
    except OSError:
        return None
    return value if isinstance(value, str) else None


def cpu_model(
    *,
    platform_name: str = sys.platform,
    read_text: TextReader = read_text_file,
    run: CommandRunner = run_command,
    read_registry: RegistryReader = read_windows_registry,
) -> str:
    """Return this machine's CPU model name, or "unknown" when no source answers."""

    model: str | None = None
    if platform_name.startswith("linux"):
        cpuinfo = read_text("/proc/cpuinfo")
        if cpuinfo is not None:
            model = model_from_cpuinfo(cpuinfo)
        if model is None:
            lscpu = run(("lscpu",))
            if lscpu is not None:
                model = model_from_lscpu(lscpu)
    elif platform_name == "darwin":
        model = clean_model(run(("sysctl", "-n", "machdep.cpu.brand_string")))
    elif platform_name == "win32":
        model = clean_model(read_registry())
    return model or UNKNOWN_CPU_MODEL


if __name__ == "__main__":
    print(cpu_model())
