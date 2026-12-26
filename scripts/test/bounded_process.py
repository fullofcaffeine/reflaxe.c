#!/usr/bin/env python3
"""Run a bounded command without leaving its child processes active.

Python's ``subprocess.run`` stops only the process that it started when a
timeout expires. A command wrapper can leave its compiler child active. This
module starts each bounded command in a separate operating-system process
group and stops that complete group after a timeout.

Successful commands return the same ``CompletedProcess`` data as
``subprocess.run``. POSIX hosts use a new session as the process group.
Windows hosts use a new process group and ``taskkill /T /F``.

``run`` owns one command. ``run_stages`` owns a build: several commands at
once, then the next stage, all under one shared time limit.
"""

from __future__ import annotations

import math
import os
import re
import signal
import subprocess
import sys
import tempfile
import time
from collections.abc import Iterator, Mapping, Sequence
from contextlib import contextmanager
from pathlib import Path
from typing import IO, Any, NamedTuple

from scripts.test.compiler_progress import compiler_timeout_suffix


TIMEOUT_SCALE_ENV = "HXC_TEST_TIMEOUT_SCALE"
# The commit hook hides the normal factor from the governance suite, because that
# suite also tests deliberately short deadlines. It passes the same number under
# this second name, and only a test that calls ``native_tool_timeout`` uses it.
LOCAL_TIMEOUT_SCALE_ENV = "HXC_LOCAL_TIMEOUT_SCALE"
# A real hang must still end soon, so a factor never raises one limit past this.
MAX_SCALED_TIMEOUT_SECONDS = 15 * 60
TIMEOUT_SCALE_PATTERN = re.compile(r"(?:[1-9]|[12][0-9]|30)")
# Four workers match a standard hosted runner. More would mostly compete with
# the other suites that share the same computer.
PARALLEL_COMMAND_LIMIT = 4
STAGE_POLL_SECONDS = 0.005


class ProcessTreeTimeout(subprocess.TimeoutExpired):
    """Report which bounded phase stopped and how long it was allowed to run."""

    def __init__(
        self,
        command: Sequence[str | os.PathLike[str]] | str | os.PathLike[str],
        timeout: float,
        *,
        phase: str,
        output: str | bytes | None,
        stderr: str | bytes | None,
        detail_suffix: str = "",
    ) -> None:
        super().__init__(command, timeout, output=output, stderr=stderr)
        self.phase = phase
        self.detail_suffix = detail_suffix

    def __str__(self) -> str:
        return (
            f"{self.phase} timed out after {self.timeout} seconds: {self.cmd!r}"
            f"{self.detail_suffix}"
        )


def effective_timeout(timeout: float) -> float:
    """Apply one explicit bounded slowdown factor to a test deadline.

    The default remains exact. A busy local host can select an integer from 1
    through 30. Invalid values stop before the child process starts, so a typo
    cannot silently remove or shorten the bound. A scaled limit is at most 15
    minutes; a longer checked-in limit stays as it is.
    """

    return _scaled_timeout(timeout, os.environ.get(TIMEOUT_SCALE_ENV))


def native_tool_timeout(label: str, timeout: float) -> float:
    """Return the limit for one test that starts real native tools.

    Such a test may also use the factor that the commit hook passes under its
    second name. Print the limit when a factor applies, so that the log of a
    busy computer states it. Standard error keeps a child's result readable.
    """

    raw_scale = os.environ.get(TIMEOUT_SCALE_ENV, os.environ.get(LOCAL_TIMEOUT_SCALE_ENV))
    limit = _scaled_timeout(timeout, raw_scale)
    if raw_scale is not None:
        print(f"{label}: limit {limit:g} s ({timeout:g} s x {raw_scale}, "
              f"at most {MAX_SCALED_TIMEOUT_SECONDS} s)", file=sys.stderr, flush=True)
    return limit


def _scaled_timeout(timeout: float, raw_scale: str | None) -> float:
    """Validate one factor and apply it below the common upper bound."""

    if raw_scale is None:
        return timeout
    if TIMEOUT_SCALE_PATTERN.fullmatch(raw_scale) is None:
        raise ValueError(f"{TIMEOUT_SCALE_ENV} must be an integer from 1 through 30")
    return max(timeout, min(timeout * int(raw_scale), MAX_SCALED_TIMEOUT_SECONDS))


def _windows_creation_flags(existing: int, new_process_group: int) -> int:
    """Keep caller flags and add the Windows process-group ownership flag."""

    return existing | new_process_group


def _terminate_windows_tree(process: subprocess.Popen[Any], *, timeout: float = 10) -> str:
    """Stop one Windows process and all descendants that still belong to it."""

    try:
        result = subprocess.run(
            ["taskkill", "/PID", str(process.pid), "/T", "/F"],
            check=False,
            capture_output=True,
            timeout=timeout,
        )
    except (OSError, subprocess.TimeoutExpired):
        result = None
    if (result is None or result.returncode != 0) and process.poll() is None:
        process.kill()
    return "" if result is not None and result.returncode == 0 else "Windows tree termination was not confirmed"


def _terminate_process_tree(process: subprocess.Popen[Any], *, timeout: float = 10) -> str:
    """Stop the process group created for one bounded command."""

    if os.name == "nt":
        return _terminate_windows_tree(process, timeout=timeout)
    try:
        os.killpg(process.pid, signal.SIGKILL)
    except ProcessLookupError:
        pass
    return ""


def _stop_and_drain(
    process: subprocess.Popen[Any], failure: subprocess.TimeoutExpired,
    *, cleanup_timeout: float,
) -> tuple[str | bytes | None, str | bytes | None, str]:
    """Keep timeout cleanup finite even if an escaped child holds a pipe open.

    The original deadline has already failed. This separate allowance only
    stops owned processes, drains output, and reaps the immediate child.
    Detached descendants are outside the process-group contract; report a
    failed drain instead of waiting indefinitely for their output pipes.
    """

    end = time.monotonic() + cleanup_timeout
    problems: list[str] = []
    try:
        problem = _terminate_process_tree(process, timeout=cleanup_timeout)
        if problem:
            problems.append(problem)
    except OSError as error:
        problems.append(f"tree termination failed: {type(error).__name__}")
    stdout, stderr = failure.output, failure.stderr
    try:
        stdout, stderr = process.communicate(timeout=max(0, end - time.monotonic()))
    except (subprocess.TimeoutExpired, OSError, UnicodeError) as error:
        if isinstance(error, subprocess.TimeoutExpired):
            # communicate retains accumulated output; do not concatenate it twice.
            stdout = error.output if error.output is not None else stdout
            stderr = error.stderr if error.stderr is not None else stderr
            problems.append("output drain exceeded the cleanup allowance")
        else:
            # Text decoding can fail after the child exits. Keep the original
            # timeout's raw bytes instead of replacing it with a decode error.
            problems.append(f"output drain failed: {type(error).__name__}")
        try:
            process.wait(timeout=max(0, end - time.monotonic()))
        except subprocess.TimeoutExpired:
            problems.append("immediate child was not reaped")
    return stdout, stderr, "; ".join(problems)


def _start_process_group(
    command: Sequence[str | os.PathLike[str]] | str | os.PathLike[str],
    **popen_arguments: Any,
) -> subprocess.Popen[Any]:
    if os.name == "nt":
        existing_flags = int(popen_arguments.pop("creationflags", 0))
        new_process_group = subprocess.CREATE_NEW_PROCESS_GROUP  # type: ignore[attr-defined]
        popen_arguments["creationflags"] = _windows_creation_flags(
            existing_flags, new_process_group
        )
    else:
        popen_arguments["start_new_session"] = True

    return subprocess.Popen(command, **popen_arguments)


@contextmanager
def server_process(command: Sequence[str], **popen_arguments: Any) -> Iterator[subprocess.Popen[Any]]:
    """Keep the test server's family owned even if its launcher exits first."""
    if os.name == "nt":
        launcher = Path(__file__).with_name("windows_job_launcher.py")
        command = [sys.executable, "-I", str(launcher), *command]
    process = _start_process_group(command, **popen_arguments)

    def stop() -> None:
        if os.name == "nt":
            # This handle identifies the supervisor even after its PID exits.
            # Killing the supervisor closes the private job and its entire tree.
            process.kill()
        else:
            _terminate_process_tree(process)
        process.wait(timeout=5)

    try:
        yield process
    except BaseException as error:
        try:
            stop()
        except (OSError, subprocess.TimeoutExpired) as cleanup_error:
            error.add_note(f"Server process cleanup failed: {cleanup_error}")
        raise
    else:
        stop()


def run(
    command: Sequence[str | os.PathLike[str]] | str | os.PathLike[str],
    *,
    phase: str = "bounded command",
    timeout: float,
    input: str | bytes | None = None,
    capture_output: bool = False,
    check: bool = False,
    compiler_progress: bool = False,
    honor_timeout_scale: bool = True,
    cleanup_timeout: float = 5,
    **popen_arguments: Any,
) -> subprocess.CompletedProcess[Any]:
    """Run one command and stop its complete process group after ``timeout``.

    A caller that requests haxe.c's lightweight progress define can set
    ``compiler_progress``. Timeout text then names the last active compiler
    phase, or states that the request never left the Haxe frontend.

    Transport contracts can set ``honor_timeout_scale=False`` to keep their
    exact deadline without changing the child environment. After expiration,
    cleanup has its own fixed allowance and can never turn failure into success.
    """

    if not math.isfinite(cleanup_timeout) or cleanup_timeout <= 0:
        raise ValueError("cleanup_timeout must be finite and positive")
    deadline = effective_timeout(timeout) if honor_timeout_scale else timeout

    if input is not None:
        if "stdin" in popen_arguments:
            raise ValueError("stdin and input arguments cannot both be used")
        popen_arguments["stdin"] = subprocess.PIPE
    if capture_output:
        if "stdout" in popen_arguments or "stderr" in popen_arguments:
            raise ValueError(
                "stdout and stderr arguments cannot be used with capture_output"
            )
        popen_arguments["stdout"] = subprocess.PIPE
        popen_arguments["stderr"] = subprocess.PIPE

    process = _start_process_group(command, **popen_arguments)
    drained = False
    try:
        try:
            stdout, stderr = process.communicate(input, timeout=deadline)
            drained = True
        except subprocess.TimeoutExpired as failure:
            stdout, stderr, cleanup_problem = _stop_and_drain(
                process, failure, cleanup_timeout=cleanup_timeout,
            )
            drained = not cleanup_problem
            detail_suffix = (
                compiler_timeout_suffix(
                    stdout,
                    stderr,
                    missing_status=(
                        "no haxe.c phase marker; request remained in Haxe frontend or server startup"
                    ),
                )
                if compiler_progress
                else ""
            )
            if cleanup_problem:
                detail_suffix += f"; cleanup incomplete: {cleanup_problem}"
            raise ProcessTreeTimeout(
                command,
                deadline,
                phase=phase,
                output=stdout,
                stderr=stderr,
                detail_suffix=detail_suffix,
            ) from None
        except BaseException as failure:
            # An interrupted caller still owns the subprocess it started.
            _, _, cleanup_problem = _stop_and_drain(
                process, subprocess.TimeoutExpired(command, deadline),
                cleanup_timeout=cleanup_timeout,
            )
            drained = not cleanup_problem
            if cleanup_problem:
                failure.add_note(f"process cleanup incomplete: {cleanup_problem}")
            raise

        return_code = process.poll()
        if check and return_code:
            raise subprocess.CalledProcessError(
                return_code, command, output=stdout, stderr=stderr
            )
    finally:
        # A Popen context manager would wait without a deadline here. On POSIX,
        # communicate has no reader threads and closing these streams is safe.
        # Windows reader threads may still own a stream after a failed drain;
        # retain it for that reader rather than block on its stream lock.
        if drained or os.name != "nt":
            for stream in (process.stdin, process.stdout, process.stderr):
                if stream is not None:
                    stream.close()
    return subprocess.CompletedProcess(command, return_code, stdout, stderr)


def parallel_command_count() -> int:
    """Return how many commands one build may run at once: 1 to 4, never more than the CPUs."""

    return max(1, min(PARALLEL_COMMAND_LIMIT, os.cpu_count() or 1))


class _RunningCommand(NamedTuple):
    """One started command and the files that collect its output.

    Files, unlike pipes, cannot fill up and block a command while the
    scheduler looks at another one, so no reader threads are needed.
    """

    process: subprocess.Popen[Any]
    stdout: IO[bytes]
    stderr: IO[bytes]

    def finish(self, command: Sequence[str], return_code: int) -> subprocess.CompletedProcess[str]:
        """Collect the output of a command that has ended."""

        texts = []
        for stream in (self.stdout, self.stderr):
            stream.seek(0)
            texts.append(stream.read().decode("utf-8", errors="replace"))
            stream.close()
        return subprocess.CompletedProcess(command, return_code, texts[0], texts[1])


def _start_command(command: Sequence[str], popen_arguments: Mapping[str, Any]) -> _RunningCommand:
    """Start one command in its own process group, or leave no open file behind."""

    stdout, stderr = tempfile.TemporaryFile(), tempfile.TemporaryFile()
    try:
        process = _start_process_group(
            command, stdin=subprocess.DEVNULL, stdout=stdout, stderr=stderr, **popen_arguments
        )
    except BaseException:
        stdout.close()
        stderr.close()
        raise
    return _RunningCommand(process, stdout, stderr)


def _stop_commands(commands: Sequence[_RunningCommand], cleanup_timeout: float) -> str:
    """Stop the complete process groups of running commands and reap the commands.

    All groups are stopped first and then share one cleanup allowance. The
    result is empty on success or names what could not be cleaned up.
    """

    end = time.monotonic() + cleanup_timeout
    problems: list[str] = []
    refused: dict[int, str] = {}
    for command in commands:
        if command.process.returncode is not None:
            continue
        try:
            problem = _terminate_process_tree(command.process, timeout=cleanup_timeout)
            if problem:
                problems.append(problem)
        except OSError as error:
            # macOS refuses to signal a group that has just ended by itself.
            # Only a command that is still alive below makes this a problem.
            refused[command.process.pid] = f" ({type(error).__name__})"
    for command in commands:
        try:
            command.process.wait(timeout=max(0, end - time.monotonic()))
        except subprocess.TimeoutExpired:
            pid = command.process.pid
            problems.append(f"process {pid} was not reaped{refused.get(pid, '')}")
        command.stdout.close()
        command.stderr.close()
    return "; ".join(problems)


def _run_stage(
    commands: Sequence[Sequence[str]], *, phase: str, deadline: float, end: float,
    workers: int, cleanup_timeout: float, popen_arguments: Mapping[str, Any],
) -> list[subprocess.CompletedProcess[str]]:
    """Run the commands of one stage; see ``run_stages`` for the contract."""

    running: dict[int, _RunningCommand] = {}
    finished: dict[int, subprocess.CompletedProcess[str]] = {}
    following = 0
    # Commands from this position on are no longer needed. A failure lowers it.
    needed = len(commands)
    try:
        while following < needed or running:
            if time.monotonic() >= end:
                failed = finished.get(needed)
                raise ProcessTreeTimeout(
                    commands[min(running, default=following)],
                    deadline,
                    phase=phase,
                    output=failed.stdout if failed is not None else None,
                    stderr=failed.stderr if failed is not None else None,
                    detail_suffix=f"; {len(finished)} of {len(commands)} commands in this stage had ended",
                )
            while following < needed and len(running) < workers:
                running[following] = _start_command(commands[following], popen_arguments)
                following += 1
            for position in sorted(running):
                return_code = running[position].process.poll()
                if return_code is None:
                    continue
                result = running.pop(position).finish(commands[position], return_code)
                finished[position] = result
                if return_code != 0:
                    needed = position
                    # Keep them in `running` until they are stopped, so that
                    # an interruption at this point still finds them below.
                    later = [other for other in sorted(running) if other > position]
                    problem = _stop_commands([running[other] for other in later], cleanup_timeout)
                    for other in later:
                        del running[other]
                    if problem:
                        result.stderr += f"\nprocess cleanup incomplete: {problem}\n"
                    break
            if running:
                time.sleep(STAGE_POLL_SECONDS)
    except BaseException as failure:
        problem = _stop_commands(list(running.values()), cleanup_timeout)
        if problem:
            failure.add_note(f"process cleanup incomplete: {problem}")
        raise
    return [finished[position] for position in range(min(needed + 1, len(commands)))]


def run_stages(
    stages: Sequence[Sequence[Sequence[str]]],
    *,
    phase: str = "bounded build",
    timeout: float,
    workers: int,
    cleanup_timeout: float = 5,
    **popen_arguments: Any,
) -> list[subprocess.CompletedProcess[str]]:
    """Run a build of several stages, such as "compile all files" and "link".

    Commands inside one stage run at the same time, at most ``workers`` of
    them. The next stage starts only after every command of the present stage
    succeeded. ``timeout`` limits the complete build, not each command.

    The result lists the commands in the given order and ends with the first
    failure, if there is one. "First" means the order of the list, not the
    clock: commands start in list order, so when one fails, the later ones are
    stopped and the few earlier ones may still end. A broken build therefore
    reports the same error on every run, as a one-by-one build does.

    A timeout raises ``ProcessTreeTimeout``. After a timeout, a failed start,
    or an interruption, the complete process group of each running command is
    stopped before the error leaves this function.
    """

    if workers < 1:
        raise ValueError("workers must be positive")
    if not math.isfinite(cleanup_timeout) or cleanup_timeout <= 0:
        raise ValueError("cleanup_timeout must be finite and positive")
    deadline = effective_timeout(timeout)
    end = time.monotonic() + deadline
    results: list[subprocess.CompletedProcess[str]] = []
    for commands in stages:
        results += _run_stage(
            commands, phase=phase, deadline=deadline, end=end, workers=workers,
            cleanup_timeout=cleanup_timeout, popen_arguments=popen_arguments,
        )
        if results and results[-1].returncode != 0:
            break
    return results
