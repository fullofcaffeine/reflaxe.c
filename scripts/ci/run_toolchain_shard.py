#!/usr/bin/env python3
"""Validate or run one isolated shard of the canonical toolchain gate."""

from __future__ import annotations

import argparse
import concurrent.futures
import hashlib
import json
import math
import os
import platform
import shlex
import shutil
import subprocess
import sys
import tempfile
import time
from collections.abc import Mapping
from dataclasses import dataclass
from pathlib import Path
from typing import Iterable, TextIO


ROOT = Path(__file__).resolve().parents[2]
PACKAGE = ROOT / "package.json"
SNAPSHOT_CATALOG = ROOT / "docs/specs/fixture-taxonomy.json"

# Keep these as contiguous slices of package.json's canonical test:toolchain
# sequence. validate_partition() rejects missing, duplicated, unknown, or
# reordered entries before any suite executes.
SHARD_ORDER = (
    "contracts",
    "runtime",
    "lowering-objects",
    "lowering-semantics",
    "caxecraft",
)

SHARDS: dict[str, tuple[str, ...]] = {
    "contracts": (
        "deps:verify",
        "test:beads-plan",
        "test:diagnostics",
        "test:hxc-config",
        "test:hxc-cli",
        "test:hxc-new",
        "test:hxc-inspect",
        "test:hxc-bindgen",
        "test:all-sources",
        "test:content-digest",
        "test:bootstrap",
        "test:typed-c",
        "test:c-import",
        "test:raylib-provisioning",
        "test:raygui-binding",
        "test:typed-ast",
        "test:incremental-backend",
        "test:c-ast",
        "test:c-ast-fuzz",
        "test:declaration-plan",
        "test:symbol-registry",
        "test:project-emitter",
        "test:runtime-features",
        "test:thread-runtime",
        "test:dynamic-runtime",
        "test:dynamic-lowering",
    ),
    "runtime": (
        # These suites were the second half of contracts. Together the two
        # halves passed the 30-minute job limit on a hosted runner
        # (haxe_c-5sd.12).
        "test:array-runtime",
        "test:int-map",
        "test:string-map",
        "test:string-char-at",
        "test:string-null",
        "test:bytes-runtime",
        "test:gc-runtime",
        "test:runtime-stress",
        "test:string-runtime",
        "test:date-time",
        "test:string-output",
        "test:typed-output",
        "test:hello",
        "test:hxc-ir",
        "test:primitive-semantics",
        "test:stdlib-ledger",
    ),
    "lowering-objects": (
        "test:body-lowering",
        "test:atomic-lowering",
        "test:exception-lowering",
        "test:function-lowering",
        "test:aggregate-lowering",
        "test:class-layout",
        "test:constructor-lowering",
    ),
    "lowering-semantics": (
        # These three object suites run here because this shard has time to
        # spare. With them, lowering-objects reached the 30-minute job limit
        # on a slow hosted runner (haxe_c-33dw).
        "test:virtual-dispatch",
        "test:enum-lowering",
        "test:generic-specialization",
        "test:evaluation-order",
        "test:static-initialization",
        "test:arithmetic-semantics",
        "test:primitive-differential",
        "test:object-enum-map",
        "test:vector-list",
        "test:span-lowering",
        "test:project-layout",
        # Two fast Caxecraft checks that no other CI job runs. They sit at the
        # end of this slice, just before the caxecraft shard, because this
        # shard has far more time to spare; docs/test-performance.md gives
        # the hosted timings (haxe_c-wlap.23).
        "test:caxecraft-assets",
        "test:caxecraft-sha256",
    ),
    "caxecraft": (
        "test:caxecraft-renderer-interval",
        "test:caxecraft-content-json",
        "test:caxecraft-runtime-schemas",
        "test:caxecraft-actor-composition",
        "test:caxecraft-package-store",
        "test:caxecraft-creator-worlds",
        "test:caxecraft-package-manifest",
        "test:caxecraft-sound",
        "test:caxecraft-content-refresh",
        "test:caxecraft-package-zip-source",
        "test:caxecraft-package-zip-export",
        "test:caxecraft-resolved-level-plan",
        "test:caxecraft-content-generation",
        "test:caxecraft-runtime-level-loader",
        "test:caxecraft-runtime-content-generation",
        "test:caxecraft-runtime-piloscript",
        "test:caxecraft-campaign-runtime",
        "test:caxecraft-runtime-content-publication",
        "test:caxecraft-cross-target-adapter",
        "test:caxecraft-eval-assisted-loop-profile",
        "test:caxecraft-water",
        "test:caxecraft-aquatics",
        "test:caxecraft-session",
        "test:caxecraft-app-screen",
        "test:caxecraft-presentation",
        "test:caxecraft-player-camera",
        "test:caxecraft-terrain-chunks",
        "test:caxecraft-inventory",
        "test:caxecraft-gameplay",
        "test:caxecraft-pilot",
        "test:caxecraft-scenario-model",
        "test:caxecraft-caxeflow",
        "test:caxecraft-editor",
        "test:caxecraft-scenario-determinism",
        "test:caxecraft-domain:full",
        "snapshots:catalog",
    ),
}

# Each admitted local-parallel shard writes normal test output only below
# suite-owned TemporaryDirectory roots, binds compiler servers to ephemeral
# loopback ports, and treats repository inputs as read-only. Tests that rely on
# warm server reuse or stale-output transitions remain serial inside a shard.
LOCAL_PARALLEL_ISOLATION: dict[str, str] = {
    "contracts": "temporary-roots+ephemeral-ports",
    "runtime": "temporary-roots+ephemeral-ports",
    "lowering-objects": "temporary-roots+ephemeral-ports",
    "lowering-semantics": "temporary-roots+ephemeral-ports",
    "caxecraft": "temporary-roots+ephemeral-ports",
}

# This limit protects a developer's computer. It does not grow with the number
# of shards: a shard without a free worker waits for one.
MAX_LOCAL_JOBS = 4
EVIDENCE_SCHEMA_VERSION = 2
EVIDENCE_MARKER_SCHEMA_VERSION = 1
PARALLEL_REPORT_SCHEMA_VERSION = 3
EVIDENCE_TTL_SECONDS = 24 * 60 * 60
DEFAULT_EVIDENCE_DIR = ROOT / ".cache" / "toolchain-shards"
EVIDENCE_MARKER = ".hxc-toolchain-evidence.json"
EVIDENCE_MARKER_PAYLOAD = {
    "schemaVersion": EVIDENCE_MARKER_SCHEMA_VERSION,
    "owner": "reflaxe.c-local-toolchain-shards",
}
CAXECRAFT_SCRIPT = "test:caxecraft-domain:full"
NATIVE_LANE = "native"
NATIVE_SCRIPT = "test:native"
CAXECRAFT_TIMING_ENV = "HXC_CAXECRAFT_TIMING_REPORT"
SNAPSHOT_CONTENT_PREFIX = "snapshotContent:"
CAXECRAFT_FULL_PHASES = (
    ("asset-contracts", 0),
    ("eval-oracle", 1),
    ("backend-render", 3),
    ("cold-determinism", 4),
    ("warm-server", 4),
    ("snapshot-validation", 0),
    ("native-build-run", 0),
)

# These locks are called out separately in the evidence record so a reviewer
# can see which dependency contracts participated in the key. The staged Git
# tree also covers them, but that broad hash is intentionally not the only
# explanation for why old evidence stopped matching.
EVIDENCE_LOCK_PATHS = (
    Path(".haxerc"),
    Path("package-lock.json"),
    Path("docs/specs/toolchain-lock.json"),
    Path("docs/specs/raylib-provisioning-lock.json"),
    Path("docs/specs/raylib-core-binding-lock.json"),
    Path("docs/specs/raygui-core-binding-lock.json"),
)

# Shards inherit the runner's complete environment, so an arbitrary variable
# may select a Python module, Node behavior, SDK, compiler, or build mode. Only
# these three values are proven not to change shard semantics: one controls
# outer worker count, one changes only bounded deadlines, and the last is
# replaced with a private report path before the Caxecraft command starts.
EVIDENCE_ENVIRONMENT_EXCLUSIONS = frozenset(
    ("HXC_TEST_JOBS", "HXC_TEST_TIMEOUT_SCALE", CAXECRAFT_TIMING_ENV)
)

# The shard family invokes these tools directly or through its focused
# runners. Missing tools are identities too: a later installation must
# invalidate a cached success instead of inheriting it.
EVIDENCE_TOOLS = (
    "bash",
    "git",
    "python3",
    "node",
    "npm",
    "haxe",
    "haxelib",
    "lix",
    "cc",
    "gcc",
    "g++",
    "clang",
    "clang++",
    "cmake",
    "make",
    "meson",
    "nm",
    "ninja",
    "pkg-config",
    "jq",
    "locale",
)

RELEVANT_UNTRACKED_ROOTS = (
    ".github",
    "docs/specs",
    "examples",
    "haxe_libraries",
    "runtime",
    "scripts",
    "src",
    "std",
    "test",
    "vendor",
)


@dataclass(frozen=True)
class JobSelection:
    jobs: int
    source: str
    logical_cpus: int
    one_minute_load: float | None
    reason: str


@dataclass(frozen=True)
class SnapshotOutput:
    """One catalog-owned expected-output root and its focused npm owner.

    Expected bytes are inputs to the suite that compares them, but they are
    not compiler inputs to unrelated suites. Keeping that distinction explicit
    lets a reviewed snapshot correction invalidate its owner without throwing
    away independent Caxecraft or compiler-shard evidence. Path inventory
    and file modes remain common inputs, so additions, deletions, renames, and
    symlinks still fail closed across the complete catalog.
    """

    root: Path
    owner_script: str
    directory: bool


@dataclass(frozen=True)
class SnapshotRerun:
    """The exact focused work that can refresh one prior shard receipt."""

    scripts: tuple[str, ...]
    prior_evidence_age_seconds: int
    prior_evidence_key: str


class ToolchainShardFailure(Exception):
    """Raised when the shard contract or one of its commands fails."""


def canonical_json_bytes(value: object) -> bytes:
    return json.dumps(
        value,
        ensure_ascii=False,
        sort_keys=True,
        separators=(",", ":"),
    ).encode("utf-8")


def sha256_bytes(value: bytes) -> str:
    return hashlib.sha256(value).hexdigest()


def digest_files(paths: Iterable[Path]) -> str:
    digest = hashlib.sha256()
    for relative in sorted(paths, key=lambda item: item.as_posix().encode("utf-8")):
        path = ROOT / relative
        try:
            payload = path.read_bytes()
        except OSError as error:
            raise ToolchainShardFailure(
                f"cannot hash evidence input {relative.as_posix()}: {error}"
            ) from error
        encoded = relative.as_posix().encode("utf-8")
        digest.update(len(encoded).to_bytes(8, "big"))
        digest.update(encoded)
        digest.update(len(payload).to_bytes(8, "big"))
        digest.update(payload)
    return digest.hexdigest()


def git_bytes(arguments: list[str]) -> bytes:
    try:
        result = subprocess.run(
            ["git", *arguments],
            cwd=ROOT,
            check=False,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
        )
    except OSError as error:
        raise ToolchainShardFailure(f"cannot run git {' '.join(arguments)}: {error}") from error
    if result.returncode != 0:
        detail = result.stderr.decode("utf-8", errors="replace").strip()
        raise ToolchainShardFailure(
            f"git {' '.join(arguments)} failed with exit {result.returncode}: {detail}"
        )
    return result.stdout


def path_is_below(relative: Path, root: Path, *, directory: bool) -> bool:
    if relative == root:
        return True
    if not directory:
        return False
    try:
        relative.relative_to(root)
        return True
    except ValueError:
        return False


def snapshot_output_for_path(
    relative: Path, outputs: Iterable[SnapshotOutput]
) -> SnapshotOutput | None:
    for output in outputs:
        if path_is_below(relative, output.root, directory=output.directory):
            return output
    return None


def staged_tree_identity(outputs: Iterable[SnapshotOutput] = ()) -> str:
    """Hash the staged execution state without cross-owning snapshot bytes.

    Git's ordinary tree identity is deliberately too broad for reusable test
    evidence: changing one expected JSON byte changes every shard key. For a
    catalog-owned expected output, this digest retains the index mode, stage,
    and path but delegates content bytes to the owning shard's separate
    ``snapshotContentDigest``. Every other staged blob remains exact.
    """

    selected_outputs = tuple(outputs)
    records = git_bytes(["ls-files", "--stage", "-z", "--"]).split(b"\0")
    digest = hashlib.sha256()
    for record in records:
        if not record:
            continue
        try:
            metadata, encoded_name = record.split(b"\t", 1)
            relative = Path(encoded_name.decode("utf-8", errors="strict"))
        except (ValueError, UnicodeDecodeError) as error:
            raise ToolchainShardFailure(
                "git ls-files returned a malformed staged entry"
            ) from error
        output = snapshot_output_for_path(relative, selected_outputs)
        selected_metadata = metadata
        if output is not None:
            fields = metadata.split(b" ")
            if len(fields) != 3:
                raise ToolchainShardFailure(
                    f"staged snapshot entry is malformed: {relative.as_posix()}"
                )
            selected_metadata = b"snapshot-output " + fields[0] + b" " + fields[2]
        digest.update(len(selected_metadata).to_bytes(8, "big"))
        digest.update(selected_metadata)
        digest.update(len(encoded_name).to_bytes(8, "big"))
        digest.update(encoded_name)
    return digest.hexdigest()


def is_reviewed_instruction_link(name: str, tracked_names: set[str]) -> bool:
    """Admit only the repository's required CLAUDE.md compatibility links.

    AGENTS.md is the one maintained instruction file. Repository policy keeps a
    same-directory CLAUDE.md symlink for tools that look for the older name.
    The staged tree records the link itself, while the tracked AGENTS.md target
    and the unstaged Git diff cover its contents. Every other symlink remains
    rejected because its execution input may live outside the hashed roots.
    """

    relative = Path(name)
    path = ROOT / relative
    target_relative = relative.parent / "AGENTS.md"
    target_name = target_relative.as_posix()
    if target_name.startswith("./"):
        target_name = target_name[2:]
    try:
        return (
            relative.name == "CLAUDE.md"
            and os.readlink(path) == "AGENTS.md"
            and target_name in tracked_names
            and not (ROOT / target_relative).is_symlink()
            and (ROOT / target_relative).is_file()
        )
    except OSError:
        return False


def relevant_worktree_digest(outputs: Iterable[SnapshotOutput] = ()) -> str:
    """Hash execution inputs that are not represented by the staged tree.

    Pre-commit runs against the working checkout, so an unstaged compiler edit
    must invalidate earlier evidence even though the staged Git tree did not
    change. Relevant untracked files are included too; unrelated root-level
    scratch artifacts do not make an otherwise identical retry expensive.
    """

    digest = hashlib.sha256()
    tracked = git_bytes(["ls-files", "-z", "--", *RELEVANT_UNTRACKED_ROOTS])
    encoded_tracked_names = tuple(name for name in tracked.split(b"\0") if name)
    tracked_names: set[str] = set()
    for encoded_name in encoded_tracked_names:
        try:
            name = encoded_name.decode("utf-8", errors="strict")
        except UnicodeDecodeError as error:
            raise ToolchainShardFailure(
                "relevant tracked input path is not valid UTF-8"
            ) from error
        tracked_names.add(name)
    for name in tracked_names:
        if (ROOT / name).is_symlink() and not is_reviewed_instruction_link(
            name, tracked_names
        ):
            raise ToolchainShardFailure(
                f"relevant tracked input must not be a symlink: {name}"
            )
    selected_outputs = tuple(outputs)
    changed = git_bytes(["diff", "--name-only", "-z", "--", "."])
    changed_names = sorted(
        (name for name in changed.split(b"\0") if name),
        key=lambda item: item,
    )
    for encoded_name in changed_names:
        try:
            name = encoded_name.decode("utf-8", errors="strict")
        except UnicodeDecodeError as error:
            raise ToolchainShardFailure(
                "relevant changed input path is not valid UTF-8"
            ) from error
        relative = Path(name)
        path = ROOT / relative
        output = snapshot_output_for_path(relative, selected_outputs)
        digest.update(len(encoded_name).to_bytes(8, "big"))
        digest.update(encoded_name)
        if not path.exists() and not path.is_symlink():
            digest.update(b"missing")
            continue
        try:
            mode = path.lstat().st_mode
            digest.update(mode.to_bytes(8, "big"))
            if output is not None:
                digest.update(b"snapshot-output")
                continue
            if path.is_symlink():
                if not is_reviewed_instruction_link(name, tracked_names):
                    raise ToolchainShardFailure(
                        f"relevant tracked input must not be a symlink: {name}"
                    )
                payload = os.readlink(path).encode("utf-8")
                kind = b"symlink"
            else:
                payload = path.read_bytes()
                kind = b"file"
        except ToolchainShardFailure:
            raise
        except (OSError, UnicodeError) as error:
            raise ToolchainShardFailure(
                f"cannot hash relevant changed input {name}: {error}"
            ) from error
        digest.update(kind)
        digest.update(len(payload).to_bytes(8, "big"))
        digest.update(payload)

    untracked = git_bytes(
        [
            "ls-files",
            "-z",
            "--others",
            "--exclude-standard",
            "--",
            *RELEVANT_UNTRACKED_ROOTS,
        ]
    )
    names = sorted(
        (name for name in untracked.split(b"\0") if name),
        key=lambda item: item,
    )
    for encoded_name in names:
        try:
            name = encoded_name.decode("utf-8", errors="strict")
        except UnicodeDecodeError as error:
            raise ToolchainShardFailure(
                "relevant untracked input path is not valid UTF-8"
            ) from error
        path = ROOT / name
        relative = Path(name)
        try:
            if path.is_symlink():
                raise ToolchainShardFailure(
                    f"relevant untracked input must not be a symlink: {name}"
                )
            output = snapshot_output_for_path(relative, selected_outputs)
            payload = b"" if output is not None else path.read_bytes()
            mode = path.lstat().st_mode
            kind = b"file"
        except ToolchainShardFailure:
            raise
        except (OSError, UnicodeError) as error:
            raise ToolchainShardFailure(
                f"cannot hash relevant untracked input {name}: {error}"
            ) from error
        digest.update(len(encoded_name).to_bytes(8, "big"))
        digest.update(encoded_name)
        digest.update(mode.to_bytes(8, "big"))
        if output is not None:
            digest.update(b"snapshot-output")
        digest.update(kind)
        digest.update(len(payload).to_bytes(8, "big"))
        digest.update(payload)
    return digest.hexdigest()


def environment_digest(environment: Mapping[str, str]) -> str:
    values = {
        name: sha256_bytes(value.encode("utf-8"))
        for name, value in sorted(environment.items())
        if name not in EVIDENCE_ENVIRONMENT_EXCLUSIONS
    }
    return sha256_bytes(canonical_json_bytes(values))


def host_identity_digest() -> str:
    locale_executable = shutil.which("locale")
    locale_inventory: dict[str, object]
    if locale_executable is None:
        locale_inventory = {"available": False}
    else:
        try:
            result = subprocess.run(
                [locale_executable, "-a"],
                cwd=ROOT,
                check=False,
                stdout=subprocess.PIPE,
                stderr=subprocess.STDOUT,
                timeout=10,
            )
        except (OSError, subprocess.TimeoutExpired) as error:
            raise ToolchainShardFailure(
                f"cannot identify installed locale inventory: {error}"
            ) from error
        locale_inventory = {
            "available": True,
            "exitCode": result.returncode,
            "outputSha256": sha256_bytes(result.stdout),
        }
    return sha256_bytes(
        canonical_json_bytes(
            {
                "osName": os.name,
                "sysPlatform": sys.platform,
                "machine": platform.machine(),
                "pythonImplementation": platform.python_implementation(),
                "pythonVersion": platform.python_version(),
                "localeInventory": locale_inventory,
            }
        )
    )


def resolve_evidence_tool(
    tool: str,
    environment: Mapping[str, str] | None = None,
) -> str | None:
    """Resolve a tool the same way an npm script does.

    npm prepends this checkout's `node_modules/.bin` directory to PATH. The
    evidence key must therefore describe the pinned local Haxe/Lix shim rather
    than an unrelated global command with the same name.
    """

    local_executable = ROOT / "node_modules/.bin" / tool
    selected_path = None if environment is None else environment.get("PATH")
    return (
        str(local_executable)
        if local_executable.is_file()
        else shutil.which(tool, path=selected_path)
    )


def digest_evidence_tree(root: Path) -> str:
    """Hash one immutable tool tree by relative path, mode, and file bytes."""
    if root.is_symlink() or not root.is_dir():
        raise ToolchainShardFailure(
            f"evidence tool tree is missing or unsafe: {root}"
        )
    digest = hashlib.sha256()
    paths = sorted(
        (path for path in root.rglob("*") if path.is_file() or path.is_symlink()),
        key=lambda path: path.relative_to(root).as_posix().encode("utf-8"),
    )
    for path in paths:
        relative = path.relative_to(root).as_posix()
        if path.is_symlink():
            raise ToolchainShardFailure(
                f"evidence tool tree must not contain a symlink: {path}"
            )
        try:
            payload = path.read_bytes()
            mode = path.lstat().st_mode
        except OSError as error:
            raise ToolchainShardFailure(
                f"cannot hash evidence tool input {path}: {error}"
            ) from error
        encoded = relative.encode("utf-8")
        digest.update(len(encoded).to_bytes(8, "big"))
        digest.update(encoded)
        digest.update(mode.to_bytes(8, "big"))
        digest.update(len(payload).to_bytes(8, "big"))
        digest.update(payload)
    return digest.hexdigest()


def lix_haxe_installation_identity(
    environment: Mapping[str, str],
) -> dict[str, object]:
    """Identify the real compiler and standard library selected by Lix."""
    try:
        configuration = json.loads((ROOT / ".haxerc").read_text(encoding="utf-8"))
    except (OSError, UnicodeError, json.JSONDecodeError) as error:
        raise ToolchainShardFailure(f"cannot read scoped Haxe selection: {error}") from error
    version = configuration.get("version") if isinstance(configuration, dict) else None
    if not isinstance(version, str) or not version:
        raise ToolchainShardFailure("scoped Haxe selection has no version")

    roots = [
        Path(value).expanduser()
        for name in ("HAXE_ROOT", "HAXESHIM_ROOT")
        if (value := environment.get(name))
    ]
    home_name = "APPDATA" if os.name == "nt" else "HOME"
    home = environment.get(home_name)
    if home:
        roots.append(Path(home) / "haxe")
    if not roots:
        raise ToolchainShardFailure(
            f"cannot resolve Lix Haxe root without {home_name}, "
            "HAXE_ROOT, or HAXESHIM_ROOT"
        )

    executable_name = "haxe.exe" if os.name == "nt" else "haxe"
    installation: Path | None = None
    for root in roots:
        # The Lix shim treats each configured root as a version scope, even
        # when the path itself happens to contain a Haxe executable. Mirror
        # that selection exactly so a nested or stale compiler cannot stand in
        # for the one the owner process actually executes.
        candidate = root / "versions" / version
        if (candidate / executable_name).is_file():
            installation = candidate
            break
    if installation is None:
        raise ToolchainShardFailure(
            f"cannot locate the Lix-pinned Haxe {version} installation"
        )

    compiler = installation / executable_name
    # Lix's local shim selects this installation and then supplies its own
    # standard-library path to Haxe. A caller's HAXE_STD_PATH remains part of
    # the environment identity, but it must not replace the effective Lix std
    # tree here or a changed installation could reuse stale evidence.
    standard_library = installation / "std"
    if compiler.is_symlink() or not compiler.is_file():
        raise ToolchainShardFailure(
            f"selected Haxe compiler is missing or unsafe: {compiler}"
        )
    try:
        compiler_digest = sha256_bytes(compiler.read_bytes())
    except OSError as error:
        raise ToolchainShardFailure(
            f"cannot hash selected Haxe compiler {compiler}: {error}"
        ) from error
    return {
        "version": version,
        "compilerPath": str(compiler.resolve()),
        "compilerSha256": compiler_digest,
        "standardLibraryPath": str(standard_library.resolve()),
        "standardLibrarySha256": digest_evidence_tree(standard_library),
    }


def tool_identity_digest(
    environment: Mapping[str, str] | None = None,
) -> str:
    selected_environment = os.environ if environment is None else environment
    identities: dict[str, object] = {}
    for tool in EVIDENCE_TOOLS:
        executable = resolve_evidence_tool(tool, selected_environment)
        if executable is None:
            identities[tool] = {"available": False}
            continue
        resolved = Path(executable).resolve()
        try:
            executable_digest = sha256_bytes(resolved.read_bytes())
        except OSError as error:
            raise ToolchainShardFailure(f"cannot hash tool {tool}: {error}") from error
        version_argument = "--version"
        try:
            result = subprocess.run(
                [executable, version_argument],
                cwd=ROOT,
                env=dict(selected_environment),
                check=False,
                stdout=subprocess.PIPE,
                stderr=subprocess.STDOUT,
                timeout=10,
            )
        except (OSError, subprocess.TimeoutExpired) as error:
            raise ToolchainShardFailure(f"cannot identify tool {tool}: {error}") from error
        identities[tool] = {
            "available": True,
            "binarySha256": executable_digest,
            "versionExitCode": result.returncode,
            "versionOutputSha256": sha256_bytes(result.stdout),
        }
        if tool == "haxe" and (ROOT / "node_modules/.bin/haxe").is_file():
            identities[tool]["lixInstallation"] = lix_haxe_installation_identity(
                selected_environment
            )
        if tool in ("cc", "gcc", "g++", "clang", "clang++"):
            try:
                target = subprocess.run(
                    [executable, "-dumpmachine"],
                    cwd=ROOT,
                    env=dict(selected_environment),
                    check=False,
                    stdout=subprocess.PIPE,
                    stderr=subprocess.STDOUT,
                    timeout=10,
                )
            except (OSError, subprocess.TimeoutExpired) as error:
                raise ToolchainShardFailure(
                    f"cannot identify native target for {tool}: {error}"
                ) from error
            identities[tool]["targetExitCode"] = target.returncode
            identities[tool]["targetOutputSha256"] = sha256_bytes(target.stdout)
    return sha256_bytes(canonical_json_bytes(identities))


def command_definition_digest(shard: str, scripts: dict[str, str]) -> str:
    registry = [
        {
            "shard": registered_shard,
            "isolation": LOCAL_PARALLEL_ISOLATION[registered_shard],
            "commands": [
                {"script": script, "command": scripts[script]}
                for script in SHARDS[registered_shard]
            ],
        }
        for registered_shard in SHARD_ORDER
    ]
    return sha256_bytes(
        canonical_json_bytes(
            {
                "selectedShard": shard,
                "canonicalSequence": list(canonical_sequence(scripts)),
                "registry": registry,
            }
        )
    )


def is_expected_output_root(relative: Path) -> bool:
    """Return whether a catalog root is only reviewed expected output.

    Snapshot generators also own source bindings and ledgers. Those are real
    inputs to multiple suites and must remain in the common fingerprint. Only
    conventional ``expected`` paths receive owner-scoped content treatment.
    """

    return any(part == "expected" for part in relative.parts)


def load_snapshot_outputs(scripts: dict[str, str]) -> tuple[SnapshotOutput, ...]:
    """Load exact expected-output ownership from the validated catalog."""

    try:
        catalog = json.loads(SNAPSHOT_CATALOG.read_text(encoding="utf-8"))
    except (OSError, UnicodeError, json.JSONDecodeError) as error:
        raise ToolchainShardFailure(f"cannot read snapshot catalog: {error}") from error
    if not isinstance(catalog, dict):
        raise ToolchainShardFailure("snapshot catalog must be a JSON object")
    raw_suites = catalog.get("suites")
    policy = catalog.get("snapshotPolicy")
    if not isinstance(raw_suites, list) or not isinstance(policy, dict):
        raise ToolchainShardFailure("snapshot catalog ownership sections are malformed")
    suite_runners: dict[str, tuple[str, ...]] = {}
    for suite in raw_suites:
        if not isinstance(suite, dict):
            raise ToolchainShardFailure("snapshot catalog contains a malformed suite")
        identifier = suite.get("id")
        runner = suite.get("runner")
        if (
            isinstance(identifier, str)
            and isinstance(runner, list)
            and runner
            and all(isinstance(part, str) and part for part in runner)
        ):
            suite_runners[identifier] = tuple(runner)
    managed = policy.get("managedSuites")
    if not isinstance(managed, list):
        raise ToolchainShardFailure("snapshot catalog has no managed suite list")
    outputs: list[SnapshotOutput] = []
    for entry in managed:
        if not isinstance(entry, dict) or not isinstance(entry.get("id"), str):
            raise ToolchainShardFailure("snapshot catalog has a malformed managed suite")
        identifier = entry["id"]
        runner = suite_runners.get(identifier)
        if runner is None:
            raise ToolchainShardFailure(
                f"snapshot suite {identifier} has no exact validation runner"
            )
        owners = [
            script
            for script, command in scripts.items()
            if parse_package_command(command, script) == runner
        ]
        if len(owners) != 1:
            raise ToolchainShardFailure(
                f"snapshot suite {identifier} must have one package owner; "
                f"found {owners!r}"
            )
        roots = entry.get("expectedRoots")
        if not isinstance(roots, list) or not roots:
            raise ToolchainShardFailure(
                f"snapshot suite {identifier} has no expected roots"
            )
        for value in roots:
            if not isinstance(value, str) or "\\" in value:
                raise ToolchainShardFailure(
                    f"snapshot suite {identifier} has an invalid expected root"
                )
            relative = Path(value)
            if relative.is_absolute() or any(
                part in ("", ".", "..") for part in relative.parts
            ):
                raise ToolchainShardFailure(
                    f"snapshot suite {identifier} expected root escapes the repository"
                )
            if not is_expected_output_root(relative):
                continue
            path = ROOT / relative
            outputs.append(
                SnapshotOutput(
                    root=relative,
                    owner_script=owners[0],
                    directory=path.is_dir(),
                )
            )
    return tuple(
        sorted(
            outputs,
            key=lambda item: (
                item.root.as_posix().encode("utf-8"),
                item.owner_script,
            ),
        )
    )


def parse_package_command(command: str, script: str) -> tuple[str, ...]:
    """Parse one package command with an actionable fail-closed diagnostic."""

    try:
        return tuple(shlex.split(command))
    except ValueError as error:
        raise ToolchainShardFailure(
            f"package script {script} cannot be parsed for snapshot ownership: {error}"
        ) from error


def snapshot_content_digest(
    outputs: Iterable[SnapshotOutput], owner_scripts: Iterable[str]
) -> str:
    """Hash expected bytes only for the focused owners in one shard."""

    selected_scripts = set(owner_scripts)
    digest = hashlib.sha256()
    for output in outputs:
        if output.owner_script not in selected_scripts:
            continue
        root = ROOT / output.root
        if output.directory:
            paths = (
                sorted(
                    (path for path in root.rglob("*") if path.is_file()),
                    key=lambda path: path.relative_to(ROOT).as_posix().encode("utf-8"),
                )
                if root.is_dir()
                else []
            )
        else:
            paths = [root] if root.is_file() else []
        if not paths:
            encoded = output.root.as_posix().encode("utf-8")
            digest.update(len(encoded).to_bytes(8, "big"))
            digest.update(encoded)
            digest.update(b"missing")
            continue
        for path in paths:
            if path.is_symlink():
                raise ToolchainShardFailure(
                    "snapshot expected output must not be a symlink: "
                    + path.relative_to(ROOT).as_posix()
                )
            relative = path.relative_to(ROOT)
            payload = path.read_bytes()
            encoded = relative.as_posix().encode("utf-8")
            digest.update(len(encoded).to_bytes(8, "big"))
            digest.update(encoded)
            digest.update(path.lstat().st_mode.to_bytes(8, "big"))
            digest.update(len(payload).to_bytes(8, "big"))
            digest.update(payload)
    return digest.hexdigest()


def build_evidence_inputs(
    shard: str,
    scripts: dict[str, str],
    *,
    staged_tree: str,
    worktree_digest: str,
    locks_digest: str,
    tools_digest: str,
    env_digest: str,
    runner_digest: str,
    hook_digest: str,
    host_digest: str,
    snapshot_digests: Mapping[str, str],
) -> dict[str, str]:
    inputs = {
        "stagedTree": staged_tree,
        "worktreeDigest": worktree_digest,
        "commandDigest": command_definition_digest(shard, scripts),
        "locksDigest": locks_digest,
        "toolsDigest": tools_digest,
        "environmentDigest": env_digest,
        "runnerDigest": runner_digest,
        "hookDigest": hook_digest,
        "hostDigest": host_digest,
    }
    for script, digest in sorted(snapshot_digests.items()):
        inputs[SNAPSHOT_CONTENT_PREFIX + script] = digest
    return inputs


def evidence_key(inputs: dict[str, str]) -> str:
    return sha256_bytes(canonical_json_bytes(inputs))


def load_scripts() -> dict[str, str]:
    try:
        package = json.loads(PACKAGE.read_text(encoding="utf-8"))
    except (OSError, UnicodeError, json.JSONDecodeError) as error:
        raise ToolchainShardFailure(f"cannot read package.json: {error}") from error
    if not isinstance(package, dict) or not isinstance(package.get("scripts"), dict):
        raise ToolchainShardFailure("package.json scripts must be an object")
    scripts = package["scripts"]
    if not all(isinstance(name, str) and isinstance(value, str) for name, value in scripts.items()):
        raise ToolchainShardFailure("package.json scripts must map strings to strings")
    return scripts


def canonical_sequence(scripts: dict[str, str]) -> tuple[str, ...]:
    command = scripts.get("test:toolchain")
    if not isinstance(command, str) or not command:
        raise ToolchainShardFailure("package.json has no canonical test:toolchain command")

    sequence: list[str] = []
    for position, part in enumerate(command.split(" && "), start=1):
        prefix = "npm run "
        if not part.startswith(prefix):
            raise ToolchainShardFailure(
                f"canonical command {position} is not an npm script invocation: {part!r}"
            )
        script = part[len(prefix) :]
        if not script or any(character.isspace() for character in script):
            raise ToolchainShardFailure(
                f"canonical command {position} has unsupported arguments: {part!r}"
            )
        sequence.append(script)
    return tuple(sequence)


def validate_partition(scripts: dict[str, str]) -> tuple[str, ...]:
    if tuple(SHARDS) != SHARD_ORDER:
        raise ToolchainShardFailure("SHARDS keys must exactly follow SHARD_ORDER")

    flattened = tuple(script for shard in SHARD_ORDER for script in SHARDS[shard])
    canonical = canonical_sequence(scripts)
    if flattened != canonical:
        missing = [script for script in canonical if script not in flattened]
        extra = [script for script in flattened if script not in canonical]
        duplicate = sorted(
            script for script in set(flattened) if flattened.count(script) > 1
        )
        details = []
        if missing:
            details.append("missing=" + ",".join(missing))
        if extra:
            details.append("extra=" + ",".join(extra))
        if duplicate:
            details.append("duplicate=" + ",".join(duplicate))
        if not details:
            mismatch = next(
                index
                for index, (actual, expected) in enumerate(
                    zip(flattened, canonical), start=1
                )
                if actual != expected
            )
            details.append(
                f"order[{mismatch}]={flattened[mismatch - 1]!r},"
                f"expected={canonical[mismatch - 1]!r}"
            )
        raise ToolchainShardFailure(
            "toolchain shards do not exactly partition test:toolchain: "
            + "; ".join(details)
        )

    unknown = sorted(script for script in flattened if script not in scripts)
    if unknown:
        raise ToolchainShardFailure(
            "toolchain shards reference unknown package scripts: " + ", ".join(unknown)
        )
    if tuple(LOCAL_PARALLEL_ISOLATION) != SHARD_ORDER:
        raise ToolchainShardFailure(
            "local parallel isolation declarations must exactly cover SHARD_ORDER"
        )
    return canonical


def elapsed_milliseconds(start_ns: int) -> int:
    return max(0, (time.monotonic_ns() - start_ns + 500_000) // 1_000_000)


def write_timing_report(path: Path, payload: dict[str, object]) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    descriptor, temporary_name = tempfile.mkstemp(
        dir=path.parent,
        prefix=f".{path.name}.",
        suffix=".tmp",
        text=True,
    )
    temporary = Path(temporary_name)
    try:
        with os.fdopen(descriptor, "w", encoding="utf-8", newline="") as handle:
            json.dump(payload, handle, ensure_ascii=False, indent=2)
            handle.write("\n")
            handle.flush()
            os.fsync(handle.fileno())
        os.replace(temporary, path)
    finally:
        if temporary.exists():
            temporary.unlink()


def collect_evidence_inputs(
    scripts: dict[str, str],
) -> dict[str, dict[str, str]]:
    snapshot_outputs = load_snapshot_outputs(scripts)
    common = {
        "staged_tree": staged_tree_identity(snapshot_outputs),
        "worktree_digest": relevant_worktree_digest(snapshot_outputs),
        "locks_digest": digest_files(EVIDENCE_LOCK_PATHS),
        "tools_digest": tool_identity_digest(),
        "env_digest": environment_digest(os.environ),
        "runner_digest": sha256_bytes(Path(__file__).read_bytes()),
        "hook_digest": sha256_bytes((ROOT / "scripts/hooks/pre-commit").read_bytes()),
        "host_digest": host_identity_digest(),
    }
    inputs: dict[str, dict[str, str]] = {}
    snapshot_owner_scripts = {output.owner_script for output in snapshot_outputs}
    for shard in SHARD_ORDER:
        per_owner = {
            script: snapshot_content_digest(snapshot_outputs, (script,))
            for script in SHARDS[shard]
            if script in snapshot_owner_scripts
        }
        inputs[shard] = build_evidence_inputs(
            shard,
            scripts,
            snapshot_digests=per_owner,
            **common,
        )
    return inputs


def evidence_record(
    shard: str,
    inputs: dict[str, str],
    *,
    now: int,
    report_digest: str = "0" * 64,
    basis: dict[str, object] | None = None,
) -> dict[str, object]:
    selected_basis = {"kind": "full"} if basis is None else basis
    return {
        "schemaVersion": EVIDENCE_SCHEMA_VERSION,
        "shard": shard,
        "outcome": "passed",
        "key": evidence_key(inputs),
        "reportDigest": report_digest,
        "basis": selected_basis,
        "createdAtUnix": now,
        "expiresAtUnix": now + EVIDENCE_TTL_SECONDS,
        "inputs": inputs,
    }


def validate_reusable_evidence(
    payload: object,
    shard: str,
    inputs: dict[str, str],
    *,
    now: int,
) -> tuple[bool, str, int | None]:
    if not isinstance(payload, dict):
        return False, "record is not a JSON object", None
    expected_fields = {
        "schemaVersion",
        "shard",
        "outcome",
        "key",
        "reportDigest",
        "basis",
        "createdAtUnix",
        "expiresAtUnix",
        "inputs",
    }
    if set(payload) != expected_fields:
        return False, "record fields do not match the closed schema", None
    if payload.get("schemaVersion") != EVIDENCE_SCHEMA_VERSION:
        return False, "record schema version does not match", None
    if payload.get("shard") != shard or payload.get("outcome") != "passed":
        return False, "record does not describe a passing result for this shard", None
    created = payload.get("createdAtUnix")
    expires = payload.get("expiresAtUnix")
    if (
        not isinstance(created, int)
        or isinstance(created, bool)
        or not isinstance(expires, int)
        or isinstance(expires, bool)
        or expires != created + EVIDENCE_TTL_SECONDS
    ):
        return False, "record lifetime is malformed", None
    if created > now:
        return False, "record comes from the future", None
    if expires <= now:
        return False, "record has expired", None
    if payload.get("inputs") != inputs:
        return False, "one or more evidence inputs changed", None
    expected_key = evidence_key(inputs)
    if payload.get("key") != expected_key:
        return False, "record key does not match its current inputs", None
    report_digest = payload.get("reportDigest")
    if (
        not isinstance(report_digest, str)
        or len(report_digest) != 64
        or any(character not in "0123456789abcdef" for character in report_digest)
    ):
        return False, "record report digest is malformed", None
    basis = payload.get("basis")
    if not isinstance(basis, dict):
        return False, "record basis is malformed", None
    kind = basis.get("kind")
    if kind == "full":
        if set(basis) != {"kind"}:
            return False, "full record basis has unexpected fields", None
    elif kind == "snapshot-refresh":
        if set(basis) != {"kind", "priorEvidenceKey", "scripts"}:
            return False, "snapshot-refresh basis fields are malformed", None
        prior_key = basis.get("priorEvidenceKey")
        scripts = basis.get("scripts")
        if (
            not isinstance(prior_key, str)
            or len(prior_key) != 64
            or any(character not in "0123456789abcdef" for character in prior_key)
            or not isinstance(scripts, list)
            or not scripts
            or not all(isinstance(script, str) and script for script in scripts)
            or len(set(scripts)) != len(scripts)
        ):
            return False, "snapshot-refresh basis is malformed", None
    else:
        return False, "record basis kind is unknown", None
    return True, "exact passing evidence is reusable", now - created


def read_reusable_evidence(
    path: Path,
    shard: str,
    inputs: dict[str, str],
    *,
    now: int,
) -> tuple[bool, str, int | None]:
    if path.is_symlink():
        return False, "record path is a symlink", None
    try:
        payload = json.loads(path.read_text(encoding="utf-8"))
    except FileNotFoundError:
        return False, "record is missing", None
    except (OSError, UnicodeError, json.JSONDecodeError) as error:
        return False, f"record cannot be read: {error}", None
    return validate_reusable_evidence(payload, shard, inputs, now=now)


def read_snapshot_only_rerun(
    path: Path,
    shard: str,
    inputs: dict[str, str],
    *,
    now: int,
) -> tuple[SnapshotRerun | None, str]:
    """Admit a prior shard receipt when only owned expected bytes changed.

    The stored record is first validated against its own inputs, including its
    cryptographic key and lifetime. We then compare it with the current inputs.
    A partial rerun is legal only when every difference is an existing
    ``snapshotContent:<script>`` field owned by this shard. New or removed
    owners, compiler changes, fixture changes, path inventory drift, or any
    other difference reject the shortcut.
    """

    if path.is_symlink():
        return None, "record path is a symlink"
    try:
        payload = json.loads(path.read_text(encoding="utf-8"))
    except FileNotFoundError:
        return None, "record is missing"
    except (OSError, UnicodeError, json.JSONDecodeError) as error:
        return None, f"record cannot be read: {error}"
    if not isinstance(payload, dict) or not isinstance(payload.get("inputs"), dict):
        return None, "record has no closed input map"
    stored_inputs = payload["inputs"]
    if not all(
        isinstance(name, str) and isinstance(value, str)
        for name, value in stored_inputs.items()
    ):
        return None, "record input map is malformed"
    valid, reason, age = validate_reusable_evidence(
        payload, shard, stored_inputs, now=now
    )
    if not valid:
        return None, reason
    if set(stored_inputs) != set(inputs):
        return None, "snapshot owner inventory changed"
    changed_fields = tuple(
        name
        for name in sorted(inputs)
        if stored_inputs[name] != inputs[name]
    )
    if not changed_fields or any(
        not name.startswith(SNAPSHOT_CONTENT_PREFIX) for name in changed_fields
    ):
        return None, "changes are not limited to owned snapshot bytes"
    scripts = tuple(
        name[len(SNAPSHOT_CONTENT_PREFIX) :] for name in changed_fields
    )
    if any(script not in SHARDS[shard] for script in scripts):
        return None, "snapshot owner is outside this shard"
    assert age is not None
    prior_key = payload.get("key")
    assert isinstance(prior_key, str)
    return (
        SnapshotRerun(
            scripts=scripts,
            prior_evidence_age_seconds=age,
            prior_evidence_key=prior_key,
        ),
        "only owned snapshot bytes changed",
    )


def write_success_evidence(
    path: Path,
    shard: str,
    inputs: dict[str, str],
    *,
    now: int,
    report_digest: str,
    basis: dict[str, object] | None = None,
) -> None:
    write_timing_report(
        path,
        evidence_record(
            shard,
            inputs,
            now=now,
            report_digest=report_digest,
            basis=basis,
        ),
    )


def reject_symlink_ancestry(path: Path) -> None:
    absolute = path.absolute()
    current = Path(absolute.anchor)
    for part in absolute.parts[1:]:
        current /= part
        if current.is_symlink():
            raise ToolchainShardFailure(
                f"toolchain evidence path has a symlink ancestor: {current}"
            )


def prepare_evidence_directory(path: Path) -> None:
    reject_symlink_ancestry(path)
    if path.exists() and not path.is_dir():
        raise ToolchainShardFailure("toolchain evidence path is not a directory")
    path.mkdir(parents=True, exist_ok=True)
    allowed = {EVIDENCE_MARKER, *(f"{shard}.json" for shard in SHARD_ORDER)}
    entries = sorted(path.iterdir(), key=lambda item: item.name.encode("utf-8"))
    marker = path / EVIDENCE_MARKER
    if not marker.exists():
        if entries:
            raise ToolchainShardFailure(
                "toolchain evidence directory is nonempty but has no ownership marker"
            )
        write_timing_report(marker, EVIDENCE_MARKER_PAYLOAD)
        entries = [marker]
    if marker.is_symlink():
        raise ToolchainShardFailure("toolchain evidence ownership marker is a symlink")
    try:
        marker_payload = json.loads(marker.read_text(encoding="utf-8"))
    except (OSError, UnicodeError, json.JSONDecodeError) as error:
        raise ToolchainShardFailure(
            f"cannot validate toolchain evidence ownership marker: {error}"
        ) from error
    if marker_payload != EVIDENCE_MARKER_PAYLOAD:
        raise ToolchainShardFailure("toolchain evidence ownership marker does not match")
    for entry in entries:
        if entry.name not in allowed:
            raise ToolchainShardFailure(
                f"toolchain evidence directory contains unowned entry: {entry.name}"
            )
        if entry.is_symlink():
            raise ToolchainShardFailure(
                f"toolchain evidence directory contains a symlink: {entry.name}"
            )


def classify_reusable_evidence(
    evidence_dir: Path,
    inputs_by_shard: dict[str, dict[str, str]],
    *,
    now: int,
) -> tuple[dict[str, tuple[int, str]], dict[str, str]]:
    reused: dict[str, tuple[int, str]] = {}
    rejected: dict[str, str] = {}
    for shard in SHARD_ORDER:
        reusable, reason, age = read_reusable_evidence(
            evidence_dir / f"{shard}.json",
            shard,
            inputs_by_shard[shard],
            now=now,
        )
        if reusable:
            assert age is not None
            reused[shard] = (age, evidence_key(inputs_by_shard[shard]))
        else:
            rejected[shard] = reason
    return reused, rejected


def classify_resume_evidence(
    evidence_dir: Path,
    inputs_by_shard: dict[str, dict[str, str]],
    *,
    now: int,
) -> tuple[
    dict[str, tuple[int, str]],
    dict[str, SnapshotRerun],
    dict[str, str],
]:
    """Classify full reuse, snapshot-owner reruns, and full shard reruns."""

    reused: dict[str, tuple[int, str]] = {}
    snapshot_reruns: dict[str, SnapshotRerun] = {}
    rejected: dict[str, str] = {}
    for shard in SHARD_ORDER:
        path = evidence_dir / f"{shard}.json"
        reusable, reason, age = read_reusable_evidence(
            path,
            shard,
            inputs_by_shard[shard],
            now=now,
        )
        if reusable:
            assert age is not None
            reused[shard] = (age, evidence_key(inputs_by_shard[shard]))
            continue
        snapshot_rerun, snapshot_reason = read_snapshot_only_rerun(
            path,
            shard,
            inputs_by_shard[shard],
            now=now,
        )
        if snapshot_rerun is not None:
            snapshot_reruns[shard] = snapshot_rerun
        else:
            rejected[shard] = (
                reason
                if snapshot_reason == "changes are not limited to owned snapshot bytes"
                else snapshot_reason
            )
    return reused, snapshot_reruns, rejected


def pending_shards(reused: Iterable[str]) -> tuple[str, ...]:
    reused_set = set(reused)
    return tuple(shard for shard in SHARD_ORDER if shard not in reused_set)


def validate_caxecraft_timing_prefix(payload: object) -> dict[str, object]:
    """Validate a path-free full-suite phase prefix, including failures."""

    if not isinstance(payload, dict):
        raise ToolchainShardFailure("Caxecraft timing report is not a JSON object")
    expected_fields = {
        "schemaVersion",
        "suite",
        "mode",
        "outcome",
        "durationMs",
        "summary",
        "phases",
    }
    duration = payload.get("durationMs")
    if (
        set(payload) != expected_fields
        or payload.get("schemaVersion") != 1
        or payload.get("suite") != "caxecraft-domain"
        or payload.get("mode") != "full"
        or payload.get("outcome") not in ("passed", "failed")
        or not isinstance(duration, int)
        or isinstance(duration, bool)
        or duration < 0
    ):
        raise ToolchainShardFailure(
            "Caxecraft timing report does not describe a full-suite phase prefix"
        )
    summary = payload.get("summary")
    phases = payload.get("phases")
    if not isinstance(phases, list) or len(phases) > len(CAXECRAFT_FULL_PHASES):
        raise ToolchainShardFailure(
            "Caxecraft timing report contains an invalid phase-prefix length"
        )
    phase_fields = {"name", "outcome", "durationMs", "haxeRequests"}
    observed_requests = 0
    saw_failed_phase = False
    for (expected_name, expected_phase_requests), phase in zip(
        CAXECRAFT_FULL_PHASES, phases
    ):
        if not isinstance(phase, dict) or set(phase) != phase_fields:
            raise ToolchainShardFailure(
                f"Caxecraft timing phase {expected_name} is malformed"
            )
        phase_duration = phase.get("durationMs")
        phase_outcome = phase.get("outcome")
        if (
            phase.get("name") != expected_name
            or phase_outcome not in ("passed", "failed")
            or phase.get("haxeRequests") != expected_phase_requests
            or not isinstance(phase_duration, int)
            or isinstance(phase_duration, bool)
            or phase_duration < 0
        ):
            raise ToolchainShardFailure(
                f"Caxecraft timing phase {expected_name} does not match its contract"
            )
        if saw_failed_phase:
            raise ToolchainShardFailure(
                "Caxecraft timing report contains work after a failed phase"
            )
        saw_failed_phase = phase_outcome == "failed"
        observed_requests += expected_phase_requests
    summary_requests = (
        summary.get("haxeRequests") if isinstance(summary, dict) else None
    )
    if (
        not isinstance(summary, dict)
        or set(summary) != {"haxeRequests"}
        or not isinstance(summary_requests, int)
        or isinstance(summary_requests, bool)
        or summary_requests != observed_requests
    ):
        raise ToolchainShardFailure("Caxecraft timing request summary is malformed")
    if payload.get("outcome") == "passed" and saw_failed_phase:
        raise ToolchainShardFailure(
            "Caxecraft timing report marks a failed phase as overall success"
        )
    return payload


def validate_caxecraft_timing_report(payload: object) -> dict[str, object]:
    """Require the complete successful full-suite phase/request contract."""

    validated = validate_caxecraft_timing_prefix(payload)
    phases = validated["phases"]
    if validated.get("outcome") != "passed" or len(phases) != len(
        CAXECRAFT_FULL_PHASES
    ):
        raise ToolchainShardFailure(
            "Caxecraft timing report does not describe a complete passing full run"
        )
    return validated


def run_shard(
    shard: str,
    scripts: dict[str, str],
    *,
    timing_report: Path | None = None,
    stream: TextIO | None = None,
    selected_commands: tuple[str, ...] | None = None,
    keep_going: bool = False,
) -> None:
    """Run the commands of one shard in order; any failure makes the shard fail.

    Normally the shard ends at the first failure, which is the fast answer on a
    developer's machine. With ``keep_going`` it runs the other commands too and
    names every failed one at the end. A hosted run can wait for hours, so it
    must not hide the later failures.
    """

    if shard not in SHARDS:
        raise ToolchainShardFailure(
            f"unknown shard {shard!r}; choose one of: {', '.join(SHARD_ORDER)}"
        )
    registered_commands = SHARDS[shard]
    commands = registered_commands if selected_commands is None else selected_commands
    if (
        not commands
        or any(script not in registered_commands for script in commands)
        or tuple(script for script in registered_commands if script in commands)
        != commands
    ):
        raise ToolchainShardFailure(
            f"selected commands do not form a canonical subset of shard {shard}"
        )
    shard_start = time.monotonic_ns()
    records: list[dict[str, object]] = []
    failure: ToolchainShardFailure | None = None
    failures: list[str] = []
    for index, script in enumerate(commands, start=1):
        print(
            f"toolchain-shard: {shard}: [{index}/{len(commands)}] npm run {script}",
            file=stream,
            flush=True,
        )
        command_start = time.monotonic_ns()
        phase_timing: dict[str, object] | None = None
        with tempfile.TemporaryDirectory(
            prefix="hxc-toolchain-command-detail-"
        ) as detail_directory:
            command_environment = os.environ.copy()
            caxecraft_timing_path: Path | None = None
            if script == CAXECRAFT_SCRIPT:
                caxecraft_timing_path = Path(detail_directory) / "caxecraft-timing.json"
                command_environment[CAXECRAFT_TIMING_ENV] = str(
                    caxecraft_timing_path
                )
            try:
                result = subprocess.run(
                    ["npm", "run", script],
                    cwd=ROOT,
                    check=False,
                    stdout=stream,
                    stderr=subprocess.STDOUT if stream is not None else None,
                    env=command_environment,
                )
                exit_code: int | None = result.returncode
            except OSError as error:
                exit_code = None
                failure = ToolchainShardFailure(
                    f"shard {shard} could not start {script}: {error}"
                )
            if caxecraft_timing_path is not None:
                if caxecraft_timing_path.is_file():
                    try:
                        raw_phase_timing = json.loads(
                            caxecraft_timing_path.read_text(encoding="utf-8")
                        )
                        phase_timing = (
                            validate_caxecraft_timing_report(raw_phase_timing)
                            if exit_code == 0
                            else validate_caxecraft_timing_prefix(raw_phase_timing)
                        )
                    except (OSError, UnicodeError, json.JSONDecodeError) as error:
                        failure = ToolchainShardFailure(
                            f"Caxecraft timing report cannot be read: {error}"
                        )
                    except ToolchainShardFailure as error:
                        failure = error
                elif exit_code == 0:
                    failure = ToolchainShardFailure(
                        "Caxecraft passed without writing its required timing report"
                    )
        duration_ms = elapsed_milliseconds(command_start)
        outcome = "passed" if exit_code == 0 and failure is None else "failed"
        record: dict[str, object] = {
            "script": script,
            "outcome": outcome,
            "exitCode": exit_code,
            "durationMs": duration_ms,
        }
        if phase_timing is not None:
            record["phaseTiming"] = phase_timing
        records.append(record)
        print(
            f"toolchain-shard: {shard}: {script}: {outcome} in {duration_ms}ms",
            file=stream,
            flush=True,
        )
        if failure is None and exit_code != 0:
            failure = ToolchainShardFailure(
                f"shard {shard} stopped at {script} with exit {result.returncode}"
            )
        if failure is not None:
            if not keep_going:
                break
            failures.append(f"{script} (exit {exit_code}): {failure}")
            failure = None
    if failures:
        failure = ToolchainShardFailure(
            f"shard {shard}: {len(failures)} of {len(commands)} command(s) failed: "
            + "; ".join(failures)
        )

    payload: dict[str, object] = {
        "schemaVersion": 1,
        "shard": shard,
        "outcome": "failed" if failure is not None else "passed",
        "durationMs": elapsed_milliseconds(shard_start),
        "commands": records,
    }
    if timing_report is not None:
        write_timing_report(timing_report, payload)
    if failure is not None:
        raise failure
    print(
        f"toolchain-shard: OK: {shard}: {len(commands)} command(s) in "
        f"{payload['durationMs']}ms",
        file=stream,
        flush=True,
    )


def probe_one_minute_load() -> float | None:
    try:
        load, _, _ = os.getloadavg()
    except (AttributeError, OSError):
        return None
    if not math.isfinite(load) or load < 0:
        return None
    return load


def effective_cpu_count() -> int:
    process_cpu_count = getattr(os, "process_cpu_count", None)
    if callable(process_cpu_count):
        count = process_cpu_count()
        if isinstance(count, int) and not isinstance(count, bool) and count > 0:
            return count
    affinity = getattr(os, "sched_getaffinity", None)
    if callable(affinity):
        try:
            count = len(affinity(0))
        except OSError:
            count = 0
        if count > 0:
            return count
    return max(1, os.cpu_count() or 1)


def resolve_job_selection(
    value: int | None,
    *,
    environment: Mapping[str, str] | None = None,
    logical_cpus: int | None = None,
    one_minute_load: float | None = None,
    load_was_probed: bool = False,
) -> JobSelection:
    selected_environment = os.environ if environment is None else environment
    source = "automatic"
    if value is None and "HXC_TEST_JOBS" in selected_environment:
        raw = selected_environment["HXC_TEST_JOBS"]
        try:
            value = int(raw)
        except ValueError as error:
            raise ToolchainShardFailure(
                f"HXC_TEST_JOBS must be an integer, got {raw!r}"
            ) from error
        source = "HXC_TEST_JOBS"
    elif value is not None:
        source = "--jobs"

    cpu_count = logical_cpus if logical_cpus is not None else effective_cpu_count()
    cpu_count = max(1, cpu_count)
    if value is not None:
        if value < 1 or value > MAX_LOCAL_JOBS:
            raise ToolchainShardFailure(
                f"parallel jobs must be between 1 and {MAX_LOCAL_JOBS}, got {value}"
            )
        return JobSelection(
            jobs=value,
            source=source,
            logical_cpus=cpu_count,
            one_minute_load=None,
            reason="explicit override",
        )

    if not load_was_probed:
        one_minute_load = probe_one_minute_load()
    if one_minute_load is None:
        jobs = 2 if cpu_count >= 4 else 1
        return JobSelection(
            jobs=jobs,
            source="automatic-fallback",
            logical_cpus=cpu_count,
            one_minute_load=None,
            reason="system load is unavailable; using the portable conservative fallback",
        )
    if not math.isfinite(one_minute_load) or one_minute_load < 0:
        jobs = 2 if cpu_count >= 4 else 1
        return JobSelection(
            jobs=jobs,
            source="automatic-fallback",
            logical_cpus=cpu_count,
            one_minute_load=None,
            reason="system load is invalid; using the portable conservative fallback",
        )
    load_per_cpu = one_minute_load / cpu_count
    free_capacity = cpu_count - one_minute_load
    if cpu_count >= 8 and load_per_cpu <= 0.5 and free_capacity >= 4:
        jobs = 4
        reason = "idle multicore host has capacity for four isolated shards at once"
    elif cpu_count >= 4 and load_per_cpu <= 0.85 and free_capacity >= 2:
        jobs = 2
        reason = "moderate host capacity supports two isolated shards"
    else:
        jobs = 1
        reason = "host load leaves too little safe headroom for parallel compiler work"
    return JobSelection(
        jobs=jobs,
        source="automatic",
        logical_cpus=cpu_count,
        one_minute_load=one_minute_load,
        reason=reason,
    )


def requested_jobs(value: int | None) -> int:
    return resolve_job_selection(value).jobs


def validate_successful_shard_report(
    payload: object,
    shard: str,
    expected_scripts: tuple[str, ...] | None = None,
) -> dict[str, object]:
    if not isinstance(payload, dict):
        raise ToolchainShardFailure(f"{shard} timing report is not a JSON object")
    expected_fields = {"schemaVersion", "shard", "outcome", "durationMs", "commands"}
    if set(payload) != expected_fields:
        raise ToolchainShardFailure(f"{shard} timing report fields are malformed")
    duration = payload.get("durationMs")
    if (
        payload.get("schemaVersion") != 1
        or payload.get("shard") != shard
        or payload.get("outcome") != "passed"
        or not isinstance(duration, int)
        or isinstance(duration, bool)
        or duration < 0
    ):
        raise ToolchainShardFailure(
            f"{shard} timing report does not describe a complete passing shard"
        )
    selected_scripts = SHARDS[shard] if expected_scripts is None else expected_scripts
    commands = payload.get("commands")
    if not isinstance(commands, list) or len(commands) != len(selected_scripts):
        raise ToolchainShardFailure(
            f"{shard} timing report does not contain every expected command"
        )
    command_fields = {"script", "outcome", "exitCode", "durationMs"}
    for expected_script, command in zip(selected_scripts, commands):
        expected_command_fields = (
            command_fields | {"phaseTiming"}
            if expected_script == CAXECRAFT_SCRIPT
            else command_fields
        )
        if not isinstance(command, dict) or set(command) != expected_command_fields:
            raise ToolchainShardFailure(
                f"{shard} timing report contains a malformed command record"
            )
        command_duration = command.get("durationMs")
        if (
            command.get("script") != expected_script
            or command.get("outcome") != "passed"
            or command.get("exitCode") != 0
            or not isinstance(command_duration, int)
            or isinstance(command_duration, bool)
            or command_duration < 0
        ):
            raise ToolchainShardFailure(
                f"{shard} timing report command {expected_script} did not pass exactly"
            )
        if expected_script == CAXECRAFT_SCRIPT:
            validate_caxecraft_timing_report(command.get("phaseTiming"))
    return payload


def run_all_shards(
    scripts: dict[str, str],
    *,
    jobs: int,
    selection: JobSelection | None = None,
    timing_dir: Path | None = None,
    resume: bool = False,
    evidence_dir: Path | None = None,
    include_native: bool = False,
) -> None:
    parallel_start = time.monotonic_ns()
    if selection is None:
        selection = JobSelection(
            jobs=jobs,
            source="caller",
            logical_cpus=effective_cpu_count(),
            one_minute_load=None,
            reason="worker count supplied by caller",
        )
    work_order = (*SHARD_ORDER, *((NATIVE_LANE,) if include_native else ()))
    print(
        "toolchain-parallel: starting "
        f"{len(work_order)} isolated lane(s) with {jobs} worker(s); "
        f"{selection.reason}",
        flush=True,
    )
    failures: dict[str, str] = {}
    auxiliary_records: dict[str, dict[str, object]] = {}
    initial_evidence_inputs: dict[str, dict[str, str]] = {}
    reused: dict[str, tuple[int, str]] = {}
    snapshot_reruns: dict[str, SnapshotRerun] = {}
    selected_evidence_dir = evidence_dir or DEFAULT_EVIDENCE_DIR
    if resume:
        prepare_evidence_directory(selected_evidence_dir)
        initial_evidence_inputs = collect_evidence_inputs(scripts)
        reused, snapshot_reruns, rejected = classify_resume_evidence(
            selected_evidence_dir,
            initial_evidence_inputs,
            now=int(time.time()),
        )
        for shard in SHARD_ORDER:
            if shard in reused:
                age = reused[shard][0]
                print(
                    f"toolchain-parallel: {shard}: reused exact passing evidence "
                    f"({age}s old)",
                    flush=True,
                )
            elif shard in snapshot_reruns:
                snapshot_rerun = snapshot_reruns[shard]
                print(
                    f"toolchain-parallel: {shard}: will rerun only changed "
                    f"snapshot owner(s) {', '.join(snapshot_rerun.scripts)} "
                    f"({snapshot_rerun.prior_evidence_age_seconds}s-old "
                    "shard evidence)",
                    flush=True,
                )
            else:
                print(
                    f"toolchain-parallel: {shard}: will execute ({rejected[shard]})",
                    flush=True,
                )
    active_shards = pending_shards(reused)

    with tempfile.TemporaryDirectory(prefix="hxc-toolchain-parallel-") as temporary:
        temporary_root = Path(temporary)
        log_paths = {
            lane: temporary_root / f"{index:02d}-{lane}.log"
            for index, lane in enumerate(work_order)
        }
        if timing_dir is not None:
            report_paths = {
                shard: timing_dir / f"toolchain-{shard}-timing.json"
                for shard in SHARD_ORDER
            }
        else:
            report_paths = {
                shard: temporary_root / f"toolchain-{shard}-timing.json"
                for shard in SHARD_ORDER
            }

        def worker(shard: str) -> str | None:
            try:
                with log_paths[shard].open("w", encoding="utf-8", newline="") as log:
                    if shard == NATIVE_LANE:
                        native_start = time.monotonic_ns()
                        result = subprocess.run(
                            ["npm", "run", NATIVE_SCRIPT],
                            cwd=ROOT,
                            check=False,
                            stdout=log,
                            stderr=subprocess.STDOUT,
                        )
                        auxiliary_records[NATIVE_LANE] = {
                            "lane": NATIVE_LANE,
                            "script": NATIVE_SCRIPT,
                            "outcome": (
                                "passed" if result.returncode == 0 else "failed"
                            ),
                            "exitCode": result.returncode,
                            "durationMs": elapsed_milliseconds(native_start),
                        }
                        if result.returncode != 0:
                            raise ToolchainShardFailure(
                                f"native lane stopped with exit {result.returncode}"
                            )
                    else:
                        run_shard(
                            shard,
                            scripts,
                            timing_report=report_paths[shard],
                            stream=log,
                            selected_commands=(
                                snapshot_reruns[shard].scripts
                                if shard in snapshot_reruns
                                else None
                            ),
                        )
                return None
            except (ToolchainShardFailure, OSError) as error:
                return str(error)

        active_lanes = (*active_shards, *((NATIVE_LANE,) if include_native else ()))
        if active_lanes:
            with concurrent.futures.ThreadPoolExecutor(
                max_workers=min(jobs, len(active_lanes))
            ) as executor:
                futures = {
                    executor.submit(worker, lane): lane for lane in active_lanes
                }
                pending = set(futures)
                while pending:
                    done, pending = concurrent.futures.wait(
                        pending,
                        timeout=30,
                        return_when=concurrent.futures.FIRST_COMPLETED,
                    )
                    if not done:
                        waiting = ", ".join(
                            lane
                            for lane in work_order
                            if any(futures[future] == lane for future in pending)
                        )
                        print(f"toolchain-parallel: waiting: {waiting}", flush=True)
                        continue
                    for future in sorted(
                        done, key=lambda item: work_order.index(futures[item])
                    ):
                        shard = futures[future]
                        error = future.result()
                        if error is not None:
                            failures[shard] = error
                            outcome = "failed"
                        else:
                            outcome = "passed"
                        print(
                            f"toolchain-parallel: {shard}: {outcome}", flush=True
                        )

        reports: list[dict[str, object]] = []
        report_digests: dict[str, str] = {}
        for shard in SHARD_ORDER:
            print(f"\n===== toolchain shard: {shard} =====", flush=True)
            if shard in reused:
                print("toolchain-shard: reused exact prior passing evidence", flush=True)
                continue
            try:
                print(log_paths[shard].read_text(encoding="utf-8"), end="", flush=True)
            except OSError as error:
                failures[shard] = f"cannot read isolated log: {error}"
            try:
                report = json.loads(report_paths[shard].read_text(encoding="utf-8"))
            except (OSError, UnicodeError, json.JSONDecodeError) as error:
                failures[shard] = f"cannot read timing report: {error}"
            else:
                if isinstance(report, dict):
                    reports.append(report)
                    if shard not in failures:
                        try:
                            validated = validate_successful_shard_report(
                                report,
                                shard,
                                (
                                    snapshot_reruns[shard].scripts
                                    if shard in snapshot_reruns
                                    else None
                                ),
                            )
                        except ToolchainShardFailure as error:
                            failures[shard] = str(error)
                        else:
                            report_digests[shard] = sha256_bytes(
                                canonical_json_bytes(validated)
                            )
                else:
                    failures[shard] = "timing report is not a JSON object"
        if include_native:
            print(f"\n===== auxiliary lane: {NATIVE_LANE} =====", flush=True)
            try:
                print(
                    log_paths[NATIVE_LANE].read_text(encoding="utf-8"),
                    end="",
                    flush=True,
                )
            except OSError as error:
                failures[NATIVE_LANE] = f"cannot read isolated log: {error}"

        if resume:
            try:
                final_evidence_inputs = collect_evidence_inputs(scripts)
            except ToolchainShardFailure as error:
                failures["evidence"] = str(error)
                final_evidence_inputs = {}
            if final_evidence_inputs != initial_evidence_inputs:
                failures["evidence"] = (
                    "evidence inputs changed while the shards were running; "
                    "no result was cached"
                )
            else:
                evidence_now = int(time.time())
                for shard in active_shards:
                    if shard in failures:
                        continue
                    write_success_evidence(
                        selected_evidence_dir / f"{shard}.json",
                        shard,
                        initial_evidence_inputs[shard],
                        now=evidence_now,
                        report_digest=report_digests[shard],
                        basis=(
                            {
                                "kind": "snapshot-refresh",
                                "priorEvidenceKey": snapshot_reruns[
                                    shard
                                ].prior_evidence_key,
                                "scripts": list(snapshot_reruns[shard].scripts),
                            }
                            if shard in snapshot_reruns
                            else None
                        ),
                    )

        if timing_dir is not None:
            write_timing_report(
                timing_dir / "toolchain-parallel-summary.json",
                {
                    "schemaVersion": PARALLEL_REPORT_SCHEMA_VERSION,
                    "outcome": "failed" if failures else "passed",
                    "durationMs": elapsed_milliseconds(parallel_start),
                    "jobs": jobs,
                    "workerSelection": {
                        "source": selection.source,
                        "logicalCpuCount": selection.logical_cpus,
                        "oneMinuteLoad": selection.one_minute_load,
                        "reason": selection.reason,
                    },
                    "executedShards": reports,
                    "reusedShards": [
                        {
                            "shard": shard,
                            "evidenceAgeSeconds": reused[shard][0],
                            "evidenceKey": reused[shard][1],
                        }
                        for shard in SHARD_ORDER
                        if shard in reused
                    ],
                    "snapshotOnlyReruns": [
                        {
                            "shard": shard,
                            "scripts": list(snapshot_reruns[shard].scripts),
                            "priorEvidenceAgeSeconds": snapshot_reruns[
                                shard
                            ].prior_evidence_age_seconds,
                        }
                        for shard in SHARD_ORDER
                        if shard in snapshot_reruns
                    ],
                    "auxiliaryLanes": [
                        auxiliary_records[lane]
                        for lane in (NATIVE_LANE,)
                        if lane in auxiliary_records
                    ],
                },
            )

    if failures:
        failure_order = (*SHARD_ORDER, NATIVE_LANE, "evidence")
        details = "; ".join(
            f"{shard}: {failures[shard]}" for shard in failure_order if shard in failures
        )
        raise ToolchainShardFailure("parallel toolchain failure: " + details)
    print(
        f"toolchain-parallel: OK: {len(work_order)} lane(s), {jobs} worker(s)",
        flush=True,
    )


def parse_args(argv: Iterable[str]) -> argparse.Namespace:
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument("--check", action="store_true", help="validate exact partition coverage")
    mode.add_argument("--list", action="store_true", help="list shards and commands")
    mode.add_argument("--run", metavar="SHARD", help="run one validated shard")
    mode.add_argument(
        "--run-all",
        action="store_true",
        help="run every isolation-approved shard with bounded local concurrency",
    )
    parser.add_argument(
        "--timing-report",
        type=Path,
        help="write an ordered machine-readable timing report for --run",
    )
    parser.add_argument(
        "--keep-going",
        action="store_true",
        help="for --run: run the other commands after a failure and name every failed one",
    )
    parser.add_argument(
        "--jobs",
        type=int,
        help="worker count for --run-all (default: resource-aware, 1-4)",
    )
    parser.add_argument(
        "--timing-dir",
        type=Path,
        help="preserve per-shard and aggregate timing JSON for --run-all",
    )
    parser.add_argument(
        "--resume",
        action="store_true",
        help="reuse exact, unexpired local passing shard evidence for --run-all",
    )
    parser.add_argument(
        "--with-native",
        action="store_true",
        help="schedule test:native in the same bounded worker pool for --run-all",
    )
    return parser.parse_args(list(argv))


def main(argv: Iterable[str] = ()) -> int:
    args = parse_args(argv)
    try:
        scripts = load_scripts()
        canonical = validate_partition(scripts)
        if args.timing_report is not None and args.run is None:
            raise ToolchainShardFailure("--timing-report requires --run SHARD")
        if (
            args.jobs is not None
            or args.timing_dir is not None
            or args.resume
            or args.with_native
        ) and not args.run_all:
            raise ToolchainShardFailure(
                "--jobs, --timing-dir, --resume, and --with-native require --run-all"
            )
        if args.list:
            for shard in SHARD_ORDER:
                print(f"{shard}: {' '.join(SHARDS[shard])}")
            return 0
        if args.check:
            print(
                "toolchain-shards: OK: "
                f"{len(canonical)} command(s) in {len(SHARD_ORDER)} exact shard(s)"
            )
            return 0
        if args.run_all:
            selection = resolve_job_selection(args.jobs)
            run_all_shards(
                scripts,
                jobs=selection.jobs,
                selection=selection,
                timing_dir=args.timing_dir,
                resume=args.resume,
                include_native=args.with_native,
            )
            return 0
        run_shard(
            args.run,
            scripts,
            timing_report=args.timing_report,
            keep_going=args.keep_going,
        )
        return 0
    except (ToolchainShardFailure, OSError) as error:
        print(f"toolchain-shards: ERROR: {error}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
