#!/usr/bin/env python3
"""Decide whether a host is quiet enough to measure, and wait until it is.

Why this exists: a compile-time sample from a busy machine measures the
contention, not the compiler. The profilers therefore classify each sample
from the one-minute load average. A sample is "representative" when the
highest load seen during it is at most half of the logical CPUs. Otherwise
it is "contended", and a reader must not compare it with other samples.

The first hosted compile-time baseline produced no usable macOS numbers
(haxe_c-wlap.25). Every macOS job started to measure one to two minutes after
the runner booted, at a one-minute load of 39 to 122 on 3 to 5 CPUs. The
profiler classed every sample "contended". At the end of each job, the load
was about 2.

How it works: this module owns the one rule, `host_condition`, which both
profilers import. Before a baseline job measures, the workflow runs this file
as a command. The command reads the load every `--poll-seconds` until the
load meets the rule or `--max-seconds` pass. Then it prints `key=value` lines
for the job's runner.txt: the outcome, the wait, the threshold, and the first
and last load. A timeout is not an error. The job measures anyway, the
profiler still classifies each sample, and runner.txt shows why the samples
are contended. The wait cannot remove the load of the measured compile
itself: on a 3-CPU runner that load alone can be more than the threshold.
"""

from __future__ import annotations

import argparse
import os
import sys
import time
from collections.abc import Callable, Sequence
from dataclasses import dataclass

# A sample is representative when its highest one-minute load is at most this
# fraction of the logical CPUs.
REPRESENTATIVE_LOAD_RATIO = 0.5

LoadReader = Callable[[], "float | None"]


def load_average() -> float | None:
    """Return the one-minute load average, or None where the host has none."""

    try:
        value = float(os.getloadavg()[0])
    except (AttributeError, OSError):
        return None
    return round(value, 3)


def host_condition(loads: Sequence[float | None], logical_cpus: int) -> str:
    """Classify a sample from the loads read during it.

    Returns "representative", "contended", or "load-unavailable" when no
    load could be read.
    """

    available = [load for load in loads if load is not None]
    if not available:
        return "load-unavailable"
    return (
        "representative"
        if max(available) / logical_cpus <= REPRESENTATIVE_LOAD_RATIO
        else "contended"
    )


@dataclass(frozen=True)
class SettleResult:
    """What one pre-measurement wait saw.

    `outcome` is "settled", "timed-out", or "load-unavailable".
    `waited_seconds` is the time from the first reading to the result. It
    includes the readings, so it can pass the bound by a few milliseconds.
    """

    outcome: str
    waited_seconds: float
    start_load: float | None
    end_load: float | None
    threshold_load: float


def wait_until_representative(
    logical_cpus: int,
    *,
    max_seconds: float,
    poll_seconds: float,
    read_load: LoadReader = load_average,
    clock: Callable[[], float] = time.monotonic,
    sleep: Callable[[float], None] = time.sleep,
    progress: Callable[[str], None] | None = None,
) -> SettleResult:
    """Sleep until the load meets `host_condition`, for at most `max_seconds`.

    The clock, the sleep, and the load reader are parameters, so the tests
    can drive the wait without sleeping. The last sleep is shortened to the
    time that remains, and the reading after it still counts. Each reading
    prints one progress line to `progress`, standard error by default, so a
    long wait stays visible in a CI log while standard output keeps only the
    report.
    """

    threshold = logical_cpus * REPRESENTATIVE_LOAD_RATIO
    report = progress if progress is not None else (
        lambda line: print(line, file=sys.stderr, flush=True)
    )
    started = clock()
    start_load = read_load()
    report(f"host-load: one-minute load {start_load} (threshold {threshold!r})")
    if start_load is None:
        return SettleResult("load-unavailable", 0, None, None, threshold)
    load = start_load
    while host_condition((load,), logical_cpus) != "representative":
        remaining = max_seconds - (clock() - started)
        if remaining <= 0:
            return SettleResult("timed-out", clock() - started, start_load, load, threshold)
        sleep(min(poll_seconds, remaining))
        current = read_load()
        report(
            f"host-load: one-minute load {current} after {round(clock() - started)} s "
            f"(threshold {threshold!r})"
        )
        if current is None:
            return SettleResult("load-unavailable", clock() - started, start_load, None, threshold)
        load = current
    return SettleResult("settled", clock() - started, start_load, load, threshold)


def report_lines(result: SettleResult) -> list[str]:
    """Format the result as the `key=value` lines that runner.txt keeps."""

    def number(value: float | None) -> str:
        return "unavailable" if value is None else repr(value)

    return [
        f"settle_result={result.outcome}",
        f"settle_wait_seconds={round(result.waited_seconds)}",
        f"settle_threshold_load={result.threshold_load!r}",
        f"settle_load_start={number(result.start_load)}",
        f"settle_load_end={number(result.end_load)}",
    ]


def bounded_seconds(minimum: float, maximum: float) -> Callable[[str], float]:
    """Make an argparse type that accepts seconds from `minimum` to `maximum`."""

    def parse(text: str) -> float:
        value = float(text)
        if not minimum <= value <= maximum:
            raise argparse.ArgumentTypeError(f"must be from {minimum:g} through {maximum:g} seconds")
        return value

    return parse


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Wait, for a bounded time, until the host load allows a representative measurement."
    )
    parser.add_argument("--max-seconds", type=bounded_seconds(0, 3600), default=900)
    parser.add_argument("--poll-seconds", type=bounded_seconds(1, 300), default=15)
    arguments = parser.parse_args(argv)
    result = wait_until_representative(
        os.cpu_count() or 1,
        max_seconds=arguments.max_seconds,
        poll_seconds=arguments.poll_seconds,
    )
    print("\n".join(report_lines(result)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
