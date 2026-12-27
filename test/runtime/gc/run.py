#!/usr/bin/env python3
"""Build and run the precise collector contract under strict native lanes."""

from __future__ import annotations

import argparse
import concurrent.futures
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from collections.abc import Callable
from dataclasses import dataclass
from functools import partial
from pathlib import Path


ROOT = Path(__file__).resolve().parents[3]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from scripts.test.bounded_process import run as run_bounded_process  # noqa: E402
from scripts.test.compiler_discovery import sanitizer_execution_environment  # noqa: E402
from scripts.test.runtime_plan import expanded_reasons  # noqa: E402

INCLUDE = ROOT / "runtime/hxrt/include"
SOURCES = (
    ROOT / "runtime/hxrt/src/allocator.c",
    ROOT / "runtime/hxrt/src/object.c",
    ROOT / "runtime/hxrt/src/gc.c",
)
CONTRACT = ROOT / "runtime/hxrt/test/gc_contract.c"
INTERVAL_OBSERVER = ROOT / "runtime/hxrt/test/interval_observer.c"
INTERVAL_CONTRACT = ROOT / "runtime/hxrt/test/interval_observer_contract.c"
INTERVAL_HOOKS = ROOT / "runtime/hxrt/test/interval_observer_hooks.h"
FREESTANDING = ROOT / "runtime/hxrt/test/gc_freestanding.c"
SCALING = ROOT / "runtime/hxrt/test/gc_scaling.c"
CPP_HEADER = ROOT / "runtime/hxrt/test/gc_header_cpp.cpp"
GENERATED_ROOT_HARNESS = ROOT / "runtime/hxrt/test/generated_root_frame_harness.c"
GENERATED_ROOT_HXML = ROOT / "test/runtime/gc/generated_root_frame.hxml"
GENERATED_ROOT_PREFIX = "HXC_GENERATED_ROOT_FRAME="
IGNORED_RESULT_MODES = ("auto", "all")

# All Haxe compiles, C builds, and test programs of this suite share these workers.
# More would mostly compete with the other suites on the same computer.
WORKERS = 4

C_FLAGS = (
    "-std=c11",
    "-Wall",
    "-Wextra",
    "-Werror",
    "-pedantic",
    "-Wshadow",
    "-Wconversion",
    "-Wsign-conversion",
    "-Wstrict-prototypes",
    "-Wmissing-prototypes",
    "-Wundef",
    "-Wformat=2",
    "-Wimplicit-fallthrough",
    "-Wcast-align",
    "-Wcast-qual",
)
CXX_FLAGS = (
    "-std=c++17",
    "-Wall",
    "-Wextra",
    "-Werror",
    "-pedantic",
    "-Wshadow",
    "-Wconversion",
    "-Wsign-conversion",
    "-Wundef",
    "-Wformat=2",
    "-Wimplicit-fallthrough",
    "-Wcast-align",
    "-Wcast-qual",
)


class GcTestFailure(RuntimeError):
    pass


class Work:
    """Run independent checks on a few workers, and report them in a fixed order.

    Each check writes only its own files, so the order of the work does not matter.
    ``finish`` waits for the checks in the order in which they were added. The first
    failure in that order is therefore the reported one, whichever check fails first.
    A check must not add more work or wait for another check; the main thread does both.
    """

    def __init__(self) -> None:
        self.pool = concurrent.futures.ThreadPoolExecutor(max_workers=WORKERS, thread_name_prefix="gc-suite")
        self.checks: list[concurrent.futures.Future[None]] = []

    def __enter__(self) -> Work:
        return self

    def __exit__(self, *_: object) -> None:
        # After a failure, work that has not started would only delay the report.
        self.pool.shutdown(cancel_futures=True)

    def add(self, *checks: Callable[[], None]) -> None:
        self.checks.extend(self.pool.submit(check) for check in checks)

    def finish(self) -> None:
        for check in self.checks:
            check.result()


@dataclass(frozen=True)
class Toolchain:
    family: str
    cc: str
    cxx: str


def run(command: list[str], *, timeout: int = 30, environment: dict[str, str] | None = None) -> subprocess.CompletedProcess[str]:
    return run_bounded_process(
        command,
        cwd=ROOT,
        env=environment,
        check=False,
        capture_output=True,
        text=True,
        timeout=timeout,
    )


def compiler_family(command: str) -> str:
    result = run([command, "--version"])
    if result.returncode != 0:
        return "unknown"
    version = (result.stdout + result.stderr).lower()
    if "clang" in version:
        return "clang"
    if "free software foundation" in version or "gcc" in version or "g++" in version:
        return "gcc"
    return "unknown"


def resolve(requested: str) -> list[Toolchain]:
    names = (("gcc", "gcc", "g++"), ("clang", "clang", "clang++"))
    found: list[Toolchain] = []
    for family, cc_name, cxx_name in names:
        if requested != "auto" and requested != family:
            continue
        cc = shutil.which(cc_name)
        cxx = shutil.which(cxx_name)
        if cc is None or cxx is None or compiler_family(cc) != family or compiler_family(cxx) != family:
            if requested == family:
                raise GcTestFailure(f"requested {family} C/C++ toolchain is unavailable or misidentified")
            print(f"gc-runtime: SKIP optional {family}: unavailable or command identity mismatch")
            continue
        found.append(Toolchain(family, cc, cxx))
    if not found:
        raise GcTestFailure("no identified GCC or Clang C/C++ toolchain is available")
    return found


def require_success(result: subprocess.CompletedProcess[str], label: str) -> None:
    if result.returncode != 0:
        raise GcTestFailure(
            f"{label} failed with exit {result.returncode}\n"
            f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
        )


def render_generated_root_frame(
    label: str,
) -> tuple[str, list[dict[str, object]]]:
    """Render compiler-owned root operations in an isolated Haxe process."""
    haxe = ROOT / "node_modules/.bin/haxe"
    if not haxe.is_file():
        raise GcTestFailure("generated root-frame evidence requires pinned Haxe")
    environment = os.environ.copy()
    # This is a cold determinism probe, not the interactive warm-server lane.
    environment["HAXE_NO_SERVER"] = "1"
    result = run_bounded_process(
        [str(haxe), str(GENERATED_ROOT_HXML)],
        cwd=ROOT,
        env=environment,
        check=False,
        capture_output=True,
        text=True,
        timeout=30,
    )
    require_success(result, label)
    lines = [
        line
        for line in result.stdout.splitlines()
        if line.startswith(GENERATED_ROOT_PREFIX)
    ]
    if len(lines) != 1 or result.stderr:
        raise GcTestFailure(
            f"{label} emitted an invalid report envelope\n"
            f"stdout:\n{result.stdout}stderr:\n{result.stderr}"
        )
    try:
        report = json.loads(lines[0][len(GENERATED_ROOT_PREFIX) :])
    except json.JSONDecodeError as error:
        raise GcTestFailure(f"{label} emitted invalid JSON: {error}") from error
    source = report.get("source") if isinstance(report, dict) else None
    if not isinstance(source, str) or not source.endswith("\n"):
        raise GcTestFailure(f"{label} omitted normalized structural C source")
    if str(ROOT) in source or "\\" in source:
        raise GcTestFailure(f"{label} leaked a machine-local path")
    projects = report.get("projects") if isinstance(report, dict) else None
    if not isinstance(projects, list):
        raise GcTestFailure(f"{label} omitted project-layout evidence")
    validate_generated_projects(projects, label)
    return source, projects


def render_generated_root_frames(
    executor: concurrent.futures.Executor,
) -> list[concurrent.futures.Future[tuple[str, list[dict[str, object]]]]]:
    """Start two isolated cold samples side by side, in the order of their labels."""
    return [
        executor.submit(render_generated_root_frame, label)
        for label in ("first generated root-frame render", "second generated root-frame render")
    ]


def validate_generated_projects(
    projects: list[object],
    label: str,
) -> None:
    layouts: list[str] = []
    for project in projects:
        if not isinstance(project, dict) or set(project) != {"layout", "headers", "sources"}:
            raise GcTestFailure(f"{label} emitted an invalid project record")
        layout = project.get("layout")
        headers = project.get("headers")
        sources = project.get("sources")
        if not isinstance(layout, str) or not isinstance(headers, list) or not isinstance(sources, list):
            raise GcTestFailure(f"{label} emitted malformed project fields")
        layouts.append(layout)
        for collection_name, collection in (("headers", headers), ("sources", sources)):
            paths: list[str] = []
            for item in collection:
                if (
                    not isinstance(item, dict)
                    or set(item) != {"path", "content"}
                    or not isinstance(item.get("path"), str)
                    or not isinstance(item.get("content"), str)
                ):
                    raise GcTestFailure(f"{label} emitted an invalid {collection_name} record")
                path = item["path"]
                content = item["content"]
                if (
                    path.startswith("/")
                    or "\\" in path
                    or any(part in ("", ".", "..") for part in path.split("/"))
                    or str(ROOT) in content
                    or "\\" in content
                ):
                    raise GcTestFailure(f"{label} emitted a non-portable project artifact")
                paths.append(path)
            if len(paths) != len(set(paths)) or not paths:
                raise GcTestFailure(f"{label} emitted duplicate or empty {collection_name}")
    if layouts != ["unity", "split", "package"]:
        raise GcTestFailure(f"{label} project layouts drifted: {layouts!r}")


def generated_root_frame_lane(
    toolchain: Toolchain,
    build: Path,
    source: Path,
) -> None:
    """Run emitted root frames against the independent runtime observer."""
    for optimization in ("O0", "O2"):
        executable = build / f"generated-root-frame-{optimization}"
        command = [
            toolchain.cc,
            *C_FLAGS,
            f"-{optimization}",
            f"-I{INCLUDE}",
            *(str(path) for path in SOURCES),
            str(source),
            str(GENERATED_ROOT_HARNESS),
            "-o",
            str(executable),
        ]
        require_success(
            run(command),
            f"{toolchain.family} {optimization} generated root-frame build",
        )
        result = run([str(executable)])
        require_success(
            result,
            f"{toolchain.family} {optimization} generated root-frame run",
        )
        if result.stderr or result.stdout != "generated-root-frame: OK finalizers=2\n":
            raise GcTestFailure(
                f"{toolchain.family} {optimization} generated root-frame report drifted\n"
                f"stdout:\n{result.stdout}stderr:\n{result.stderr}"
            )


def generated_project_lane(
    toolchain: Toolchain,
    build: Path,
    projects: list[dict[str, object]],
) -> None:
    """Compile, execute, and C++-consume all collector-owning project layouts."""
    for project in projects:
        layout = project["layout"]
        if not isinstance(layout, str):
            raise GcTestFailure("validated project layout lost its text identity")
        project_root = build / f"project-{layout}"
        source_paths: list[Path] = []
        for item in [*project["headers"], *project["sources"]]:
            if not isinstance(item, dict):
                raise GcTestFailure("validated project artifact lost its record shape")
            relative = item["path"]
            content = item["content"]
            if not isinstance(relative, str) or not isinstance(content, str):
                raise GcTestFailure("validated project artifact lost path/content text")
            destination = project_root / relative
            destination.parent.mkdir(parents=True, exist_ok=True)
            destination.write_text(content, encoding="utf-8", newline="\n")
            if relative.endswith(".c"):
                source_paths.append(destination)

        executable = project_root / "managed-project"
        require_success(
            run(
                [
                    toolchain.cc,
                    *C_FLAGS,
                    "-O2",
                    f"-I{INCLUDE}",
                    f"-I{project_root / 'include'}",
                    *(str(path) for path in SOURCES),
                    *(str(path) for path in source_paths),
                    "-o",
                    str(executable),
                ]
            ),
            f"{toolchain.family} {layout} managed project build",
        )
        result = run([str(executable)])
        require_success(result, f"{toolchain.family} {layout} managed project run")
        if result.stdout or result.stderr:
            raise GcTestFailure(f"{toolchain.family} {layout} managed project wrote unexpected output")

        cpp_consumer = project_root / "header-consumer.cpp"
        cpp_consumer.write_text(
            '#include "hxc/program.h"\nint main() { return 0; }\n',
            encoding="utf-8",
            newline="\n",
        )
        require_success(
            run(
                [
                    toolchain.cxx,
                    *CXX_FLAGS,
                    f"-I{INCLUDE}",
                    f"-I{project_root / 'include'}",
                    str(cpp_consumer),
                    "-o",
                    str(project_root / "header-consumer"),
                ]
            ),
            f"{toolchain.family} {layout} managed project C++17 header",
        )


def render_leaf_getters(root: Path, *, keep_all_frames: bool = False) -> Path:
    """Compile real Haxe and check both frame omission and retained caller roots.

    With `keep_all_frames`, build with `hxc_gc_root_frames=all` and require the
    functions that normally have no frame to have one.
    """
    generated = root / ("all-root-frames" if keep_all_frames else "leaf-getters")
    require_success(
        run([
            str(ROOT / "node_modules/.bin/haxe"),
            "-cp", "test/runtime/gc", "-lib", "reflaxe.c",
            "-main", "LeafGetterFixture", "-D", "hxc_runtime=auto",
            "-D", "hxc_runtime_diagnostics=off", "-D", "hxc_project_layout=unity",
            *(("-D", "hxc_gc_root_frames=all") if keep_all_frames else ()),
            "--custom-target", f"c={generated}",
        ]),
        "leaf getter Haxe compilation",
    )
    source = (generated / "src/program.c").read_text(encoding="utf-8")
    def body(suffix: str) -> str:
        matches = re.findall(
            rf"\bhxc_[A-Za-z0-9_]*{re.escape(suffix)}\([^\n]*\)\n\{{(.*?)\n\}}",
            source, re.DOTALL,
        )
        if len(matches) != 1:
            raise GcTestFailure(f"expected one generated body for {suffix}, found {len(matches)}")
        return matches[0]
    for method in ("value", "view", "add", "addTwice"):
        if ("hxc_gc_root_frame_push" in body(f"LeafGetterOwner_{method}")) != keep_all_frames:
            raise GcTestFailure(
                f"collection-free method {method} has the wrong root frame (keep_all_frames={keep_all_frames})"
            )
    # The factory allocates, but its new object exists only after that last
    # possible collection, so nothing in it needs a slot.
    if ("hxc_gc_root_frame_push" in body("LeafGetterFixture_makeOwner")) != keep_all_frames:
        raise GcTestFailure(f"factory makeOwner has the wrong root frame (keep_all_frames={keep_all_frames})")
    for caller in (
        "LeafGetterFixture_consumeAfterPressure",
        "LeafGetterFixture_changeAroundPressure", "LeafGetterFixture_main",
    ):
        for operation in ("hxc_gc_root_frame_push", "hxc_gc_root_frame_pop"):
            if operation not in body(caller):
                raise GcTestFailure(f"collecting/calling control {caller} lost {operation}")
    fixture = (ROOT / "test/runtime/gc/LeafGetterFixture.hx").read_text(encoding="utf-8")
    getter_lines = {
        fixture[:match.start()].count("\n") + 1
        for match in re.finditer(r"public function (?:value|view|add|addTwice)\(", fixture)
    }
    if len(getter_lines) != 4:
        raise GcTestFailure("leaf getter source locations became ambiguous")
    plan = json.loads((generated / "hxc.runtime-plan.json").read_text(encoding="utf-8"))
    frame_reasons = [reason for reason in expanded_reasons(plan) if reason["operationId"] == "root-frame"]
    if not frame_reasons:
        raise GcTestFailure("runtime report lost the calling controls' physical frames")
    if any(reason["source"]["start"]["line"] in getter_lines for reason in frame_reasons) != keep_all_frames:
        raise GcTestFailure("runtime report disagrees with the emitted frames of the collection-free methods")
    return generated


def leaf_getter_lane(toolchain: Toolchain, build: Path, generated: Path) -> None:
    """Read a returned span after observed pressure collection under native sanitizers."""
    sources = sorted(generated.rglob("*.c"))
    observer = ROOT / "runtime/hxrt/test/leaf_getter_observer.c"
    for optimization, sanitized in (("O0", False), ("O2", False), ("O1", True)):
        executable = build / f"leaf-getter-{optimization}"
        sanitizers = ["-fsanitize=address,undefined", "-fno-omit-frame-pointer"] if sanitized else []
        command = [
            toolchain.cc, *C_FLAGS, f"-{optimization}", *sanitizers,
            f"-I{generated / 'include'}", f"-I{generated / 'runtime/include'}",
            f"-I{ROOT / 'runtime/hxrt/test'}", *(str(path) for path in sources),
            str(observer), "-o", str(executable),
        ]
        require_success(run(command), f"{toolchain.family} {optimization} leaf getter build")
        # Like every other sanitized run here, give the child the sanitizer
        # runtime that ships with the selected Clang.
        result = run([str(executable)], environment=sanitizer_execution_environment(
            toolchain.cc, toolchain.family, command
        ))
        require_success(result, f"{toolchain.family} {optimization} leaf getter run")
        if result.stderr or not re.fullmatch(r"LeafGetterFixture.hx:[0-9]+: leaf-getter: OK\n", result.stdout):
            raise GcTestFailure(
                f"{toolchain.family} {optimization} leaf getter pressure/lifetime failed\n"
                f"stdout:\n{result.stdout}stderr:\n{result.stderr}"
            )


def compile_and_run(
    toolchain: Toolchain,
    build: Path,
    *,
    optimization: str,
    sanitizer: bool,
) -> None:
    suffix = f"{optimization}{'-san' if sanitizer else ''}"
    executable = build / f"gc-contract-{suffix}"
    command = [toolchain.cc, *C_FLAGS, f"-{optimization}", f"-I{INCLUDE}"]
    if sanitizer:
        command.extend(("-g", "-fsanitize=address,undefined", "-fno-omit-frame-pointer"))
    command.extend(str(path) for path in (*SOURCES, CONTRACT))
    command.extend(("-o", str(executable)))
    require_success(run(command), f"{toolchain.family} {suffix} collector build")
    result = run([str(executable)], environment=sanitizer_execution_environment(
            toolchain.cc, toolchain.family, command
        ))
    require_success(result, f"{toolchain.family} {suffix} collector run")
    if result.stderr or result.stdout.strip() != (
        "gc-contract: OK allocations=265 collections=137 reclaimed=265 pause_ticks=980"
    ):
        raise GcTestFailure(
            f"{toolchain.family} {suffix} collector report drifted\n"
            f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
        )


def interval_observer_lanes(toolchain: Toolchain, build: Path) -> None:
    """Check runtime entry attempts independently, without changing normal objects.

    The native contract owns failure, callback ordering and sticky interval
    expectations. Hooks enter only the three instrumented binaries. Separate O0
    objects prove ordinary allocator/collector code has no observer references
    even before an optimizer can remove unused work.
    """
    for optimization, sanitizer in (("O0", False), ("O2", False), ("O1", True)):
        suffix = f"{optimization}{'-san' if sanitizer else ''}"
        executable = build / f"interval-observer-{suffix}"
        command = [toolchain.cc, *C_FLAGS, f"-{optimization}", f"-I{INCLUDE}",
                   "-include", str(INTERVAL_HOOKS)]
        if sanitizer:
            command.extend(("-g", "-fsanitize=address,undefined", "-fno-omit-frame-pointer"))
        command.extend(str(path) for path in (*SOURCES, INTERVAL_OBSERVER, INTERVAL_CONTRACT))
        command.extend(("-o", str(executable)))
        require_success(run(command), f"{toolchain.family} {suffix} interval observer build")
        result = run([str(executable)], environment=sanitizer_execution_environment(
            toolchain.cc, toolchain.family, command
        ))
        require_success(result, f"{toolchain.family} {suffix} interval observer run")
        if result.stderr or result.stdout != "interval-observer: OK\n":
            raise GcTestFailure(
                f"{toolchain.family} {suffix} interval observer report drifted\n"
                f"stdout:\n{result.stdout}\nstderr:\n{result.stderr}"
            )

    nm = shutil.which("nm")
    if nm is None:
        raise GcTestFailure("default runtime hook evidence requires nm")
    for source in (SOURCES[0], SOURCES[-1]):
        output = build / f"{source.stem}-default-hooks.o"
        require_success(
            run([toolchain.cc, *C_FLAGS, "-O0", f"-I{INCLUDE}",
                 "-c", str(source), "-o", str(output)]),
            f"{toolchain.family} default {source.stem} object",
        )
        symbols = run([nm, str(output)])
        require_success(symbols, f"{toolchain.family} default {source.stem} symbol scan")
        if any(line.split() and line.split()[-1].lstrip("_").startswith("caxecraft_test_interval_")
               for line in symbols.stdout.splitlines()):
            raise GcTestFailure(
                f"{toolchain.family} default {source.stem} retained interval observer symbols"
            )


def freestanding_lane(toolchain: Toolchain, build: Path) -> None:
    executable = build / "gc-freestanding"
    command = [
        toolchain.cc,
        *C_FLAGS,
        "-O2",
        "-DHXC_FREESTANDING",
        f"-I{INCLUDE}",
        *(str(path) for path in (*SOURCES, FREESTANDING)),
        "-o",
        str(executable),
    ]
    require_success(run(command), f"{toolchain.family} freestanding collector build")
    result = run([str(executable)])
    require_success(result, f"{toolchain.family} freestanding collector run")
    if result.stderr or result.stdout != "gc-freestanding: OK\n":
        raise GcTestFailure(f"{toolchain.family} freestanding collector report drifted")

    gc_object = build / "gc-freestanding.o"
    require_success(
        run(
            [
                toolchain.cc,
                *C_FLAGS,
                "-O2",
                "-DHXC_FREESTANDING",
                f"-I{INCLUDE}",
                "-c",
                str(SOURCES[-1]),
                "-o",
                str(gc_object),
            ]
        ),
        f"{toolchain.family} freestanding collector object",
    )
    nm = shutil.which("nm")
    if nm is None:
        raise GcTestFailure("freestanding collector evidence requires nm")
    symbols = run([nm, "-u", str(gc_object)])
    require_success(symbols, f"{toolchain.family} freestanding collector symbol scan")
    forbidden = {"malloc", "calloc", "realloc", "free", "aligned_alloc", "posix_memalign"}
    observed = {
        line.split()[-1].lstrip("_").split("@", 1)[0]
        for line in symbols.stdout.splitlines()
        if line.split()
    }
    if forbidden & observed:
        raise GcTestFailure(
            f"{toolchain.family} freestanding collector retained hosted allocation symbols"
        )


def scaling_lane(toolchain: Toolchain, build: Path) -> None:
    """Prove exact tracing uses bounded hash probes, while reporting raw timing."""
    executable = build / "gc-scaling"
    require_success(
        run(
            [
                toolchain.cc,
                *C_FLAGS,
                "-O2",
                f"-I{INCLUDE}",
                *(str(path) for path in (*SOURCES, SCALING)),
                "-o",
                str(executable),
            ]
        ),
        f"{toolchain.family} collector scaling build",
    )
    result = run([str(executable)])
    require_success(result, f"{toolchain.family} collector scaling run")
    if result.stderr:
        raise GcTestFailure(f"{toolchain.family} collector scaling wrote stderr:\n{result.stderr}")
    pattern = re.compile(
        r"^gc-scaling: objects=(\d+) repetitions=(\d+) clock_ticks=(\d+) "
        r"index_bytes=(\d+) lookups=(\d+) probes=(\d+) fallbacks=(\d+)$"
    )
    expected = ((256, 200), (1024, 50), (4096, 5))
    lines = result.stdout.splitlines()
    if len(lines) != len(expected):
        raise GcTestFailure(f"{toolchain.family} collector scaling report count drifted")
    for line, (expected_objects, expected_repetitions) in zip(lines, expected, strict=True):
        match = pattern.fullmatch(line)
        if match is None:
            raise GcTestFailure(f"{toolchain.family} collector scaling report drifted: {line!r}")
        objects, repetitions, _ticks, index_bytes, lookups, probes, fallbacks = (
            int(value) for value in match.groups()
        )
        expected_lookups = repetitions * (objects + 1)
        if (
            (objects, repetitions) != (expected_objects, expected_repetitions)
            or index_bytes == 0
            or lookups != expected_lookups
            or not (lookups <= probes <= lookups * 8)
            or fallbacks != 0
        ):
            raise GcTestFailure(f"{toolchain.family} collector scaling bounds failed: {line}")


def cpp_lane(toolchain: Toolchain, build: Path) -> None:
    executable = build / "gc-header-cpp"
    result = run(
        [
            toolchain.cxx,
            *CXX_FLAGS,
            f"-I{INCLUDE}",
            str(CPP_HEADER),
            "-o",
            str(executable),
        ]
    )
    require_success(result, f"{toolchain.family} C++17 collector header")
    require_success(run([str(executable)]), f"{toolchain.family} C++17 collector header run")


def render_interface_roots(root: Path) -> Path:
    """Compile the interface fixture and check that mixed classes are told apart."""
    generated = root / "interface-roots"
    require_success(
        run([
            str(ROOT / "node_modules/.bin/haxe"),
            "-cp", "test/runtime/gc", "-lib", "reflaxe.c",
            "-main", "InterfaceRootFixture", "-D", "hxc_runtime=auto",
            "-D", "hxc_runtime_diagnostics=off", "-D", "hxc_project_layout=unity",
            "--custom-target", f"c={generated}",
        ]),
        "interface root Haxe compilation",
    )
    source = (generated / "src/program.c").read_text(encoding="utf-8")
    updates = [
        line for line in source.splitlines()
        if "hxc_l_gc_roots[" in line and ".object" in line
    ]
    if not updates:
        raise GcTestFailure("no interface value publishes its object as a root")
    for line in updates:
        if ".table == &" not in line or "BoxedScore" not in line or "StackScore" in line:
            raise GcTestFailure(f"interface root does not select only the managed class: {line.strip()}")
    return generated


def render_ignored_result(root: Path, mode: str) -> Path:
    """Compile calls with ignored managed results in one root-frame mode."""
    generated = root / f"ignored-results-{mode}"
    require_success(
        run([
            str(ROOT / "node_modules/.bin/haxe"),
            "-cp", "test/runtime/gc", "-lib", "reflaxe.c",
            "-main", "IgnoredResultFixture", "-D", "hxc_runtime=auto",
            "-D", "hxc_runtime_diagnostics=off", "-D", "hxc_project_layout=unity",
            "-D", f"hxc_gc_root_frames={mode}", "--custom-target", f"c={generated}",
        ]),
        f"ignored result Haxe compilation ({mode})",
    )
    return generated


def check_fixture(
    toolchain: Toolchain, build: Path, generated: Path, fixture: str, name: str, optimization: str, sanitized: bool,
) -> None:
    """Build and run one generated fixture under real collection pressure."""
    label = f"{toolchain.family} {optimization} {generated.name}"
    executable = build / f"{generated.name}-{optimization}"
    sanitizers = ["-fsanitize=address,undefined", "-fno-omit-frame-pointer"] if sanitized else []
    command = [
        toolchain.cc, *C_FLAGS, f"-{optimization}", *sanitizers,
        f"-I{generated / 'include'}", f"-I{generated / 'runtime/include'}",
        *(str(path) for path in sorted(generated.rglob("*.c"))), "-o", str(executable),
    ]
    require_success(run(command), f"{label} build")
    result = run([str(executable)], environment=sanitizer_execution_environment(
        toolchain.cc, toolchain.family, command
    ))
    require_success(result, f"{label} run")
    if result.stderr or not re.fullmatch(rf"{fixture}\.hx:[0-9]+: {name}: OK\n", result.stdout):
        raise GcTestFailure(f"{label} failed\nstdout:\n{result.stdout}stderr:\n{result.stderr}")


def fixture_checks(toolchain: Toolchain, build: Path, generated: Path, fixture: str, name: str) -> list[Callable[[], None]]:
    """The three builds of one fixture share only their input files."""
    return [
        partial(check_fixture, toolchain, build, generated, fixture, name, optimization, sanitized)
        for optimization, sanitized in (("O0", False), ("O2", False), ("O1", True))
    ]


def interface_root_checks(toolchain: Toolchain, build: Path, generated: Path) -> list[Callable[[], None]]:
    """Keep objects alive that only an interface value holds."""
    return fixture_checks(toolchain, build, generated, "InterfaceRootFixture", "interface-roots")


def ignored_result_checks(toolchain: Toolchain, build: Path, projects: list[Path]) -> list[Callable[[], None]]:
    """Compile and run ignored managed results without a C warning in either mode."""
    return [
        check for generated in projects
        for check in fixture_checks(toolchain, build, generated, "IgnoredResultFixture", "ignored-results")
    ]


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--toolchain", choices=("auto", "gcc", "clang"), default="auto")
    focused = parser.add_mutually_exclusive_group()
    focused.add_argument(
        "--interval-observer-only", action="store_true",
        help="check native interval hooks without unrelated Haxe generation or collector lanes",
    )
    focused.add_argument("--leaf-getters-only", action="store_true", help="check getter frames and native pressure lifetime only")
    focused.add_argument("--interface-roots-only", action="store_true", help="check objects held only through an interface value")
    focused.add_argument("--ignored-results-only", action="store_true", help="check calls whose managed result is ignored")
    arguments = parser.parse_args()
    toolchains = resolve(arguments.toolchain)
    if arguments.leaf_getters_only:
        with tempfile.TemporaryDirectory(prefix="haxe-c-leaf-getters-") as temporary:
            root = Path(temporary)
            generated = render_leaf_getters(root)
            render_leaf_getters(root, keep_all_frames=True)
            for toolchain in toolchains:
                build = root / toolchain.family
                build.mkdir()
                leaf_getter_lane(toolchain, build, generated)
        print("gc-runtime: leaf getters: OK: emitted frames, runtime reports, pressure lifetime, and sanitizers")
        return 0
    if arguments.interface_roots_only:
        with tempfile.TemporaryDirectory(prefix="haxe-c-interface-roots-") as temporary:
            root = Path(temporary)
            generated = render_interface_roots(root)
            with Work() as work:
                for toolchain in toolchains:
                    build = root / toolchain.family
                    build.mkdir()
                    work.add(*interface_root_checks(toolchain, build, generated))
                work.finish()
        print("gc-runtime: interface roots: OK: managed and stack classes, pressure lifetime, and sanitizers")
        return 0
    if arguments.ignored_results_only:
        with tempfile.TemporaryDirectory(prefix="haxe-c-ignored-results-") as temporary:
            root = Path(temporary)
            projects = [render_ignored_result(root, mode) for mode in IGNORED_RESULT_MODES]
            with Work() as work:
                for toolchain in toolchains:
                    build = root / toolchain.family
                    build.mkdir()
                    work.add(*ignored_result_checks(toolchain, build, projects))
                work.finish()
        print("gc-runtime: ignored results: OK: every call form, both root-frame modes, strict warnings, and sanitizers")
        return 0
    if arguments.interval_observer_only:
        with tempfile.TemporaryDirectory(prefix="haxe-c-interval-observer-") as temporary:
            for toolchain in toolchains:
                build = Path(temporary) / toolchain.family
                build.mkdir()
                interval_observer_lanes(toolchain, build)
        print("gc-runtime: interval observer O0/O2, sanitizers and default hooks passed ("
              + ", ".join(toolchain.family for toolchain in toolchains) + ")")
        return 0
    with tempfile.TemporaryDirectory(prefix="haxe-c-gc-runtime-") as temporary, Work() as work:
        root = Path(temporary)
        # The Haxe compiles take longest and most checks need their output, so they start first.
        cold_renders = render_generated_root_frames(work.pool)
        leaf_getters = work.pool.submit(render_leaf_getters, root)
        all_frames = work.pool.submit(render_leaf_getters, root, keep_all_frames=True)
        interface_roots = work.pool.submit(render_interface_roots, root)
        ignored_results = [work.pool.submit(render_ignored_result, root, mode) for mode in IGNORED_RESULT_MODES]
        for toolchain in toolchains:
            build = root / toolchain.family
            build.mkdir(parents=True)
            work.add(
                partial(compile_and_run, toolchain, build, optimization="O0", sanitizer=False),
                partial(compile_and_run, toolchain, build, optimization="O2", sanitizer=False),
                partial(compile_and_run, toolchain, build, optimization="O1", sanitizer=True),
                partial(interval_observer_lanes, toolchain, build),
                partial(freestanding_lane, toolchain, build),
                partial(scaling_lane, toolchain, build),
                partial(cpp_lane, toolchain, build),
            )
        first, second = (render.result() for render in cold_renders)
        if first != second:
            raise GcTestFailure("generated root-frame C was not byte-identical across cold renders")
        generated_root_source = root / "generated-root-frame.c"
        generated_root_source.write_text(first[0], encoding="utf-8", newline="\n")
        all_frames.result()
        projects = [render.result() for render in ignored_results]
        for toolchain in toolchains:
            build = root / toolchain.family
            work.add(
                partial(generated_root_frame_lane, toolchain, build, generated_root_source),
                partial(generated_project_lane, toolchain, build, first[1]),
                partial(leaf_getter_lane, toolchain, build, leaf_getters.result()),
                *interface_root_checks(toolchain, build, interface_roots.result()),
                *ignored_result_checks(toolchain, build, projects),
            )
        work.finish()
    families = ", ".join(toolchain.family for toolchain in toolchains)
    print(
        "gc-runtime: OK: precise cycles, exact stack/global/thread roots, pins, "
        "pressure, indexed scaling, reports, generated root lifetimes, leaf getter lifetime, interface roots, ignored results, interval hooks, freestanding allocation, "
        f"C++17, and sanitizers passed ({families})"
    )
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except GcTestFailure as error:
        print(f"gc-runtime: ERROR: {error}")
        raise SystemExit(1)
