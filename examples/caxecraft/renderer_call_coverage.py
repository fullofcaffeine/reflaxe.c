"""Check direct-call coverage of a supplied final-C interval, without admitting a benchmark.

Clang owns C parsing. Extraction rejects variable-length types and binds the
source, transitive headers, compiler, command and AST before graph traversal.
Compiler-owned preprocessing expands pragma operators. Diagnostic control
instructions are blanked in a retained copy; semantic pragmas and line markers
stay visible. A separate parser input can omit a certified GNU forwarding tail,
but its declaration is excluded from every graph role before traversal.
Native compilation continues to use the original source and warning policy.
Unknown calls, indirect dispatch, atomic operations and implicit cleanup fail.
Two closed name sets below are the only bodiless calls admitted without a
caller-supplied review: abort on fail-stop edges and three IEEE builtins.
Callers still own complete project/native input selection and reviewed foreign
contracts. This module does not establish C ABI compatibility, library identity,
or full-game coverage; the existing benchmark gate remains authoritative.
"""
from __future__ import annotations

from collections.abc import Callable, Sequence
from concurrent.futures import ProcessPoolExecutor
from concurrent.futures.process import BrokenProcessPool
from contextlib import contextmanager
from dataclasses import dataclass, field
from typing import Iterator, TypeVar
import gzip
import hashlib
import json
import multiprocessing
from pathlib import Path
import re
import shlex
import subprocess
import sys
import time
import zlib

from renderer_diagnostics import PARSER_POLICY_VERSION, PROOF_FLAGS, matching_library
import renderer_diagnostics
import renderer_compatibility
from dev_build_state import sha256_file as _sha
from dev_native_cache import NativeBuildPins

from scripts.test.bounded_process import run as run_bounded_process
from scripts.test.c_fixture_harness import C11_STRICT_FLAGS


class CoverageFailure(ValueError):
    """The supplied AST cannot establish complete interval coverage."""


# The measured interval may reach abort, the C standard library's abnormal
# termination, although it has no body to walk. haxe.c emits it on fail-stop
# edges: a null receiver, an index out of bounds, an impossible switch value.
# abort runs no atexit handlers and does not return to its caller unless a
# SIGABRT handler jumps away. Inspection on 2026-12-09 found no signal-handler
# registration in the generated Caxecraft sources, runtime/hxrt, the interval
# observer, or pinned Raylib dbc56a87's selected units, and extraction rejects
# sanitizer flags. An aborted run exits nonzero before the interval's end marker
# and play.py rejects that run, so an admitted measurement only ever describes
# the success path, and the walk still checks every call on that path. A
# program-defined abort has a body and is walked like any other function; a
# weak or aliased declaration stays unsafe. exit, quick_exit, longjmp, raise,
# and __builtin_abort stay unreviewed. Removing the guards themselves is
# compiler work (non-null contracts in haxe_c-oogu.4 on the haxe_c-oogu.2
# dataflow framework, bounds proofs in haxe_c-oogu.9), not part of this audit.
FAIL_STOP_TERMINALS = frozenset({"abort"})

# Clang builtins that compile to a constant or an inline sign-bit test, with no
# call, memory access, or allocation. They are what glibc's NAN, INFINITY, and
# signbit macros become inside haxe.c's hxc_f64_divide_zero_safe helper, which
# keeps Haxe's IEEE results for a zero divisor. __builtin_nanf qualifies only
# with glibc's exact empty tag "": the compiler folds it to a constant only for
# a valid numeric tag and otherwise emits a call to the nanf library function,
# even for a string literal such as "abc". The macOS SDK spells these macros
# differently (__builtin_huge_valf and inline __inline_signbit* functions), so
# terrain coverage on macOS still fails closed. Every other builtin stays
# unreviewed.
REVIEWED_INTRINSICS = frozenset({"__builtin_inff", "__builtin_nanf", "__builtin_signbit"})


def _call_free_intrinsic(name: str, call: Node) -> bool:
    """Whether this call to a reviewed builtin folds to a constant or inline code."""
    if name not in REVIEWED_INTRINSICS:
        return False
    if name != "__builtin_nanf":
        return True
    arguments = call.children[1:]
    if len(arguments) != 1:
        return False
    argument = arguments[0]
    while argument.kind in {"ImplicitCastExpr", "ParenExpr"} and len(argument.children) == 1:
        argument = argument.children[0]
    return argument.kind == "StringLiteral" and argument.literal == '""'


@dataclass(frozen=True)
class Node:
    kind: str
    identifier: str
    name: str
    storage: str
    tls: str
    reference: str
    reference_kind: str
    atomic: bool
    children: tuple[Node, ...]
    # Clang's quoted spelling of a StringLiteral (for example '""'); empty for
    # every other node. Only the __builtin_nanf tag check reads it.
    literal: str = ""


def decode(value: object) -> Node:
    """Narrow the JSON boundary before any call-graph work."""
    if not isinstance(value, dict):
        raise CoverageFailure("AST node must be an object")
    def field(owner: dict, key: str) -> str:
        item = owner.get(key, "")
        if not isinstance(item, str):
            raise CoverageFailure(f"AST {key} must be text")
        return item
    inner = value.get("inner", [])
    reference = value.get("referencedDecl", {})
    if not isinstance(inner, list) or not isinstance(reference, dict):
        raise CoverageFailure("invalid AST children or declaration reference")
    atomic = False
    # Clang puts sizeof's operand type in argType, separate from its result type.
    # This defense cannot see adjusted parameter bounds; extraction additionally
    # strips diagnostic controls after preprocessing and requires Clang's VLA error.
    for owner in ("type", "argType"):
        # An absent record has no spelling to inspect. Present records, including
        # malformed null/empty values, still pass through the same typed boundary.
        if owner not in value:
            continue
        raw_type = value[owner]
        if not isinstance(raw_type, dict):
            raise CoverageFailure("AST type must be an object")
        for name in ("qualType", "desugaredQualType"):
            spelling = field(raw_type, name)
            if "_Atomic" in spelling:
                atomic = atomic or re.search(r"\b_Atomic\b", spelling) is not None
            if "[" in spelling or "]" in spelling:
                remainder = re.sub(r"\[\s*[0-9]*\s*\]", "", spelling)
                if "[" in remainder or "]" in remainder:
                    raise CoverageFailure("array dimension is not a decimal constant or incomplete")
    if value.get("isVariablyModified") is True or field(value, "kind") == "VariableArrayType":
        raise CoverageFailure("variably modified AST type is unsupported")
    atomic = atomic or field(value, "castKind") in {"AtomicToNonAtomic", "NonAtomicToAtomic"}
    kind = field(value, "kind")
    return Node(kind, field(value, "id"),
                field(value, "name"), field(value, "storageClass"), field(value, "tls"),
                field(reference, "id"), field(reference, "kind"), atomic,
                tuple(decode(child) for child in inner),
                field(value, "value") if kind == "StringLiteral" else "")


def walk(node: Node) -> Iterator[Node]:
    yield node
    for child in node.children:
        yield from walk(child)


# A static function belongs to one translation unit; external symbols are shared.
Key = tuple[str, str]


class _Program:
    def __init__(self):
        self.declarations: dict[tuple[str, str], Key] = {}
        self.bodies: dict[Key, list[tuple[str, Node]]] = {}
        self.unsafe_declarations: set[Key] = set()
        self.tls_variables: set[tuple[str, str]] = set()

    def add_unit(self, unit: str, raw_ast: object) -> None:
        """Validate a whole unit, retaining only graph indices and function bodies.

        Decode and inspect every node before releasing the translation-unit root.
        Bodies remain available for global marker search, including unreachable
        definitions; unrelated declarations need not keep the full tree alive.
        The caller must add every unit before asking for interval coverage.
        """
        ast = decode(raw_ast)
        if ast.kind != "TranslationUnitDecl":
            raise CoverageFailure("expected complete translation unit")
        for node in walk(ast):
            # Ordinary atomic loads/stores need not be CallExpr or AtomicExpr.
            # Reject the TU until implicit helper effects have their own proof.
            if node.atomic or node.kind == "AtomicExpr":
                raise CoverageFailure("atomic types or operations have no implicit-call proof")
            if node.kind == "VarDecl" and node.tls:
                self.tls_variables.add((unit, node.identifier))
            if node.kind != "FunctionDecl":
                continue
            if not node.identifier or not node.name:
                raise CoverageFailure("function identity is missing")
            key = (unit if node.storage == "static" else "", node.name)
            self.declarations[unit, node.identifier] = key
            # Name-only admission is invalid for linker aliases and weak or
            # resolver-backed functions. Keep unknown attributes closed too;
            # these admitted attributes affect optimization/diagnostics only.
            # ColdAttr selects infrequent-code optimization in LLVM 21.1.8
            # CodeGenModule::SetLLVMFunctionAttributesForDefinition. It neither
            # changes linker identity nor grants a leaf: bodies are still walked.
            # LeafAttr is GCC's promise that the callee never calls back into
            # this unit (LLVM's nocallback); glibc adds it to __THROW functions
            # such as abort when GCC preprocesses. It is likewise an optimizer
            # promise: bodies are still walked and bodiless calls still need review.
            harmless = {"BuiltinAttr", "NoThrowAttr", "NoReturnAttr",
                        "WarnUnusedResultAttr", "AlwaysInlineAttr", "NoInlineAttr",
                        "ConstAttr", "PureAttr", "VisibilityAttr", "ColdAttr", "LeafAttr"}
            if any(child.kind.endswith("Attr") and child.kind not in harmless
                   for child in node.children):
                self.unsafe_declarations.add(key)
            bodies = [child for child in node.children if child.kind == "CompoundStmt"]
            if bodies:
                if len(bodies) != 1:
                    raise CoverageFailure(f"ambiguous definition: {key}")
                self.bodies.setdefault(key, []).append((unit, bodies[0]))

    def merge(self, part: _Program) -> None:
        """Add another unit's part of the graph, built separately by _unit_graph.

        Declarations, static function bodies and thread-local variables are
        keyed by the unit's name, and the effect sets only grow, so parts never
        overwrite each other. Bodies of external functions share one
        ``("", name)`` key across units; their lists are joined in merge order.
        Merging parts in unit order therefore leaves the same indices, in the
        same order, as adding the units one by one, which keeps the ambiguity
        checks and the interval search reporting the same first problem.
        """
        self.declarations.update(part.declarations)
        for key, definitions in part.bodies.items():
            self.bodies.setdefault(key, []).extend(definitions)
        self.unsafe_declarations.update(part.unsafe_declarations)
        self.tls_variables.update(part.tls_variables)

    def callee(self, unit: str, call: Node) -> Key:
        if call.kind != "CallExpr" or not call.children:
            raise CoverageFailure("malformed call")
        target = call.children[0]
        while target.kind in {"ImplicitCastExpr", "ParenExpr", "ConstantExpr"}:
            if len(target.children) != 1:
                raise CoverageFailure("ambiguous callee conversion")
            target = target.children[0]
        if target.kind != "DeclRefExpr" or target.reference_kind != "FunctionDecl":
            raise CoverageFailure("indirect call has no complete target proof")
        try:
            key = self.declarations[unit, target.reference]
            if key in self.unsafe_declarations:
                raise CoverageFailure(f"unproved declaration effects or linker identity: {key}")
            return key
        except KeyError as error:
            raise CoverageFailure("callee declaration is absent") from error

    def interval(self, begin: str, end: str) -> tuple[str, tuple[Node, ...]]:
        """Require exactly one pair of plain calls in the same statement block.

        This rejects a marker hidden behind a branch or inside an argument. The
        markers must not themselves prepare rendering arguments before observation.
        """
        markers: list[tuple[str, str]] = []
        matches: list[tuple[str, tuple[Node, ...]]] = []
        # Inspect every definition for markers, including unreachable header bodies.
        # Only the measured owner and reachable calls need a unique body.
        for owner, definitions in self.bodies.items():
            for unit, body in definitions:
                for node in walk(body):
                    if node.kind == "CallExpr":
                        # An unrelated indirect call outside observation is allowed.
                        try:
                            target = self.callee(unit, node)
                        except CoverageFailure:
                            continue
                        if target in {("", begin), ("", end)}:
                            if len(definitions) != 1:
                                raise CoverageFailure(f"ambiguous interval owner: {owner}")
                            # The measured owner bypasses callee traversal, but
                            # its declaration must satisfy the same effect policy.
                            if owner in self.unsafe_declarations:
                                raise CoverageFailure(f"unproved interval owner effects or linker identity: {owner}")
                            if len(self.bodies.get(target, [])) > 1:
                                raise CoverageFailure(f"ambiguous interval marker: {target}")
                            markers.append((unit, target[1]))
                            if len(node.children) != 1:
                                raise CoverageFailure("interval markers must have no arguments")
                    if node.kind == "CompoundStmt":
                        positions: dict[str, int] = {}
                        for index, statement in enumerate(node.children):
                            if statement.kind == "CallExpr":
                                try:
                                    target = self.callee(unit, statement)
                                except CoverageFailure:
                                    continue
                                if target in {("", begin), ("", end)}:
                                    positions[target[1]] = index
                        if begin in positions and end in positions:
                            if any(child.kind in {"GotoStmt", "IndirectGotoStmt", "AddrLabelExpr", "CleanupAttr"}
                                   for child in walk(body)):
                                raise CoverageFailure("enclosing function has unproved control flow or cleanup")
                            first, last = positions[begin], positions[end]
                            if first >= last:
                                raise CoverageFailure("interval markers are reversed")
                            if any(child.kind in {"ReturnStmt", "BreakStmt", "ContinueStmt"}
                                   for statement in node.children[first + 1:last]
                                   for child in walk(statement)):
                                raise CoverageFailure("control flow can leave the interval")
                            matches.append((unit, node.children[first + 1:last]))
        if len(markers) != 2 or len(matches) != 1:
            raise CoverageFailure("need one complete interval in one block")
        return matches[0]

    def prove(self, begin: str, end: str, forbidden: set[str],
              reviewed_leaves: set[str]) -> dict[str, object]:
        """Explore a closure; leaf admission here is an input, not provenance proof."""
        unit, statements = self.interval(begin, end)
        pending = [(unit, node, f"interval in {unit}") for node in statements]
        visited: set[Key] = set()
        leaves: set[str] = set()
        terminals: set[str] = set()
        intrinsics: set[str] = set()
        while pending:
            unit, statement, caller = pending.pop()
            for node in walk(statement):
                if (node.kind == "DeclRefExpr" and node.reference_kind == "VarDecl"
                        and (unit, node.reference) in self.tls_variables):
                    raise CoverageFailure("thread-local access needs native runtime proof")
                if (node.kind in {"GCCAsmStmt", "MSAsmStmt", "CleanupAttr", "AtomicExpr"}
                        or node.kind.startswith("CXX")):
                    raise CoverageFailure(f"unsupported implicit operation: {node.kind}")
                if node.kind != "CallExpr":
                    continue
                key = self.callee(unit, node)
                if key[1] in forbidden:
                    raise CoverageFailure(f"prohibited call: {key[1]}")
                # Whether a reviewed builtin stays call-free depends on its
                # arguments, so check every call site before the visited
                # short-cut below can skip a later one.
                if (not key[0] and key[1] in REVIEWED_INTRINSICS
                        and not _call_free_intrinsic(key[1], node)):
                    raise CoverageFailure(f"unreviewed external call: {key} from {caller}")
                definitions = self.bodies.get(key, [])
                if len(definitions) > 1:
                    raise CoverageFailure(f"ambiguous definition: {key}")
                if key in visited:
                    continue
                visited.add(key)
                if definitions:
                    target_unit, body = definitions[0]
                    pending.append((target_unit, body, f"{key[1]} in {target_unit}"))
                elif not key[0] and key[1] in FAIL_STOP_TERMINALS:
                    terminals.add(key[1])
                elif not key[0] and key[1] in REVIEWED_INTRINSICS:
                    intrinsics.add(key[1])
                elif not key[0] and key[1] in reviewed_leaves:
                    leaves.add(key[1])
                else:
                    raise CoverageFailure(f"unreviewed external call: {key} from {caller}")
        return {"functions": sorted(visited), "foreignLeaves": sorted(leaves),
                "failStopTerminals": sorted(terminals), "reviewedIntrinsics": sorted(intrinsics),
                "claim": "coverage of supplied validated C translation units only; not full-game admission"}


@dataclass(frozen=True)
class ExtractedUnit:
    """Trusted extraction receipt identity, returned only after a complete parse."""
    receipt: Path
    sha256: str
    # This unit's part of the call graph, when the extraction was asked to build
    # it from the syntax tree it had just certified, with the name it was built
    # for. It never identifies the unit.
    graph: tuple[str, _Program] | None = field(default=None, compare=False, repr=False)


def _store_ast(path: Path, data: bytes) -> dict[str, object]:
    """Write one syntax tree compressed; return the receipt fields that name it.

    A syntax tree is about 57 MB of repetitive JSON, and every later evidence
    check reads the stored file again. The fastest gzip level makes it about 14
    times smaller, and gunzip still restores it. astSha256 and astBytes name the
    original bytes, which are what the certificates and the call graph describe.
    astStoredSha256 names the compressed file for those later checks.
    """
    stored = gzip.compress(data, compresslevel=1, mtime=0)
    path.write_bytes(stored)
    return {"ast": str(path), "astSha256": hashlib.sha256(data).hexdigest(), "astBytes": len(data),
            "astStoredSha256": hashlib.sha256(stored).hexdigest()}


def _stored_ast(record: dict[str, object]) -> bytes:
    """Return the original bytes of a stored syntax tree, or fail.

    The compressed file must have its recorded hash and unpack to exactly the
    recorded size and hash. Unpacking stops one byte after the recorded size, so
    a changed file cannot fill the memory. Bytes after the gzip data also fail.
    """
    size = record.get("astBytes")
    if type(size) is not int or size < 0:
        raise CoverageFailure("extracted AST has no recorded size")
    stored = Path(str(record.get("ast"))).read_bytes()
    if hashlib.sha256(stored).hexdigest() != record.get("astStoredSha256"):
        raise CoverageFailure("extracted AST identity changed")
    unpacker = zlib.decompressobj(wbits=zlib.MAX_WBITS | 16)
    try:
        data = unpacker.decompress(stored, size + 1)
    except zlib.error as error:
        raise CoverageFailure(f"extracted AST cannot be unpacked: {error}") from error
    if len(data) != size or not unpacker.eof or unpacker.unused_data:
        raise CoverageFailure("extracted AST does not unpack to its recorded size")
    if hashlib.sha256(data).hexdigest() != record.get("astSha256"):
        raise CoverageFailure("extracted AST identity changed")
    return data


def _flags(flags: tuple[str, ...]) -> None:
    """Keep this C extraction subset explicit; never silently discard build flags."""
    index = 0
    while index < len(flags):
        flag = flags[index]
        if flag in {"-I", "-isystem", "-isysroot", "-arch", "-include"}:
            index += 1
            if index == len(flags) or not flags[index] or flags[index].startswith("-"):
                raise CoverageFailure("missing extraction flag argument")
        elif (flag.startswith(("-I", "-D", "-U")) and len(flag) > 2):
            pass
        elif flag in C11_STRICT_FLAGS or flag in {"-pedantic-errors", "-std=c11", "-std=gnu99", "-std=gnu11", "-ffreestanding",
                      "-fno-strict-aliasing", "-O0", "-O1", "-O2", "-O3", "-g",
                      "-Wall", "-Wextra", "-Werror", "-pedantic",
                      "-Werror=implicit-function-declaration", "-Werror=pointer-arith"}:
            pass
        else:
            raise CoverageFailure(f"unsupported extraction flag: {flag}")
        index += 1


def _dependencies(text: str, cwd: Path) -> tuple[Path, ...]:
    """Read Clang's one-target Make dependency record, including system headers."""
    if not text.startswith("coverage:") or "$" in text or "\r" in text:
        raise CoverageFailure("unsupported compiler dependency record")
    names = shlex.split(text[len("coverage:"):].replace("\\\n", " "))
    if not names:
        raise CoverageFailure("compiler dependency record is empty")
    paths = tuple(sorted({(cwd / name).absolute() for name in names}, key=str))
    if any(not path.is_file() for path in paths):
        raise CoverageFailure("compiler dependency is missing")
    return paths


_NATIVE_QUALITY_FLAGS = frozenset(C11_STRICT_FLAGS) - {"-std=c11"} | frozenset({
    "-pedantic-errors", "-Wall", "-Wextra", "-Werror", "-pedantic",
    "-Werror=implicit-function-declaration", "-Werror=pointer-arith",
})


def _semantic_flags(flags: tuple[str, ...]) -> tuple[str, ...]:
    """Separate preprocessing-only options; retain dialect/target/codegen policy."""
    result = []
    index = 0
    while index < len(flags):
        flag = flags[index]
        if flag in {"-I", "-isystem", "-include"}:
            index += 2
            continue
        if flag.startswith(("-I", "-D", "-U")):
            index += 1
            continue
        # Native compilation already owns these closed quality diagnostics.
        # Parsing has its own proof profile; unclassified diagnostics still fail.
        if flag in _NATIVE_QUALITY_FLAGS:
            index += 1
            continue
        result.append(flag)
        if flag in {"-isysroot", "-arch"}:
            index += 1
            result.append(flags[index])
        index += 1
    return tuple(result)


def diagnostic_neutral_text(raw: str) -> tuple[str, list[dict[str, object]]]:
    """Blank emitted warning-control directives, preserving every physical line.

    Input must be compiler-owned -E output, not arbitrary authored C. Clang
    expands macros, splices and _Pragma first. Preserve pack, attributes and
    other semantic pragmas, as well as source/system line markers. Unexpected
    continued diagnostic directives fail instead of guessing their extent.
    """
    lines = raw.split("\n")
    removed = []
    for index, line in enumerate(lines):
        if re.match(r"^[ \t]*#[ \t]*pragma[ \t]+(?:clang|GCC)[ \t]+diagnostic(?:[ \t]|$)", line):
            if line.rstrip().endswith("\\"):
                raise CoverageFailure("continued emitted diagnostic directive is unsupported")
            removed.append({"line": index + 1, "directive": line})
            lines[index] = ""
    return "\n".join(lines), removed


@dataclass(frozen=True)
class DiagnosticTools:
    """Per-build immutable tool identities; standalone extraction prepares its own."""
    compiler: Path
    library: Path
    reader: Path
    identities: tuple[tuple[str, str], ...]

    def __post_init__(self) -> None:
        expected_reader = Path(renderer_diagnostics.__file__).resolve()
        expected = {str(self.library.resolve()), str(expected_reader),
                    str(Path(sys.executable).resolve()), str(Path(__file__).resolve()),
                    str(Path(renderer_compatibility.__file__).resolve())}
        if (self.library != matching_library(self.compiler).resolve() or self.reader != expected_reader or len(self.identities) != len(expected)
                or {path for path, _ in self.identities} != expected
                or any(re.fullmatch(r"[0-9a-f]{64}", digest) is None for _, digest in self.identities)):
            raise CoverageFailure("incomplete diagnostic tool identity")

    def verify(self) -> None:
        if any(_sha(Path(path)) != digest for path, digest in self.identities):
            raise CoverageFailure("diagnostic tooling identity changed")


def prepare_diagnostic_tools(compiler: Path) -> DiagnosticTools:
    compiler = compiler.resolve()
    library = matching_library(compiler).resolve()
    reader = Path(renderer_diagnostics.__file__).resolve()
    paths = (library, reader, Path(sys.executable).resolve(), Path(__file__).resolve(),
             Path(renderer_compatibility.__file__).resolve())
    return DiagnosticTools(compiler, library, reader, tuple((str(path), _sha(path)) for path in paths))


def extract_unit(source: Path, *, compiler: Path, flags: tuple[str, ...],
                 cwd: Path, evidence: Path, preprocessor: Path | None = None,
                 diagnostic_tools: DiagnosticTools | None = None,
                 native_build_pins: NativeBuildPins | None = None,
                 graph_name: str | None = None) -> ExtractedUnit:
    """Extract one C TU with 20-second tree-cleaned commands and immutable evidence.

    With graph_name, also build the unit's part of the call graph under that
    name, from the syntax tree in memory. prove_interval then need not load and
    certify the tree again; see ExtractedUnit.graph and _unit_graph.

    The native build's compiler owns preprocessing; Clang owns AST parsing.
    Keeping those roles separate preserves GCC-specific conditional branches
    instead of silently inspecting Clang's version of the program. The default
    uses the parser for both roles for existing Clang-only controls.
    A dependency pass pins headers before preprocessing. The -E pass emits a
    second dependency list; additions/removals or byte changes fail. Paired
    -include is applied by the native preprocessor during these passes and its resolved headers
    join the same pinned dependency set; it is not reapplied to cpp-output. Warning controls are blanked before parsing. Closed GNU forwarding tails may
    also be blanked in a separate parser input, but their declarations must be
    certified and excluded from the graph. Original preprocessing stays retained. This
    detects stale inputs, not malicious concurrent mutation.
    Evidence must be a new directory; callers retain it after failures.
    """
    unit_started = time.perf_counter()
    evidence = evidence.absolute()
    evidence.mkdir(parents=True, exist_ok=False)
    source, compiler, cwd = source.absolute(), compiler.absolute(), cwd.absolute()
    preprocessor = (preprocessor or compiler).absolute()
    receipt = evidence / "receipt.json"
    record: dict[str, object] = {"schemaVersion": 2, "status": "failed", "commands": [],
                                "source": str(source), "compiler": str(compiler),
                                "preprocessor": str(preprocessor), "flags": list(flags)}
    # Seconds of this process's own work, by step. Like the command times,
    # they only diagnose slow CI lanes; the proof never reads them.
    work: dict[str, float] = {}
    graph: tuple[str, _Program] | None = None
    stored_ast: dict[str, object] = {}

    @contextmanager
    def timed(step: str) -> Iterator[None]:
        started = time.perf_counter()
        try:
            yield
        finally:
            work[step] = work.get(step, 0.0) + time.perf_counter() - started

    def command(arguments: list[str], name: str) -> str:
        nonlocal stored_ast
        stdout, stderr, code = b"", b"", None
        outcome = "failed"
        started = time.perf_counter()
        try:
            result = run_bounded_process(arguments, cwd=cwd, capture_output=True, timeout=20,
                                         phase=f"C coverage {name}")
            stdout, stderr, code = result.stdout, result.stderr, result.returncode
            outcome = "success" if code == 0 else "failed"
        except subprocess.TimeoutExpired as error:
            stdout, stderr = error.output or b"", error.stderr or b""
            outcome = "timeout"
        finally:
            # A complete syntax tree is stored compressed below; partial output
            # of a failed parse stays readable as it is.
            if name != "ast" or outcome != "success":
                (evidence / f"{name}.stdout").write_bytes(stdout)
            (evidence / f"{name}.stderr").write_bytes(stderr)
            record["commands"].append({"name": name, "argv": arguments, "cwd": str(cwd), "timeout": 20,
                                       "returncode": code, "outcome": outcome,
                                       "seconds": round(time.perf_counter() - started, 3)})
        if outcome != "success":
            # CI logs need the compiler's reason even when no report was produced.
            # Keep the complete byte stream above; bound only its inline preview.
            preview = stderr[:4096].decode("utf-8", errors="replace").strip()
            if len(stderr) > 4096:
                preview += "\n[stderr truncated; complete stream retained]"
            detail = f"\n{preview}" if preview else ""
            raise CoverageFailure(f"C coverage {name} {outcome}; retained diagnostics: {evidence}{detail}")
        if name == "ast":
            # Name the bytes that are parsed below, not what the file holds later.
            with timed("ast-storage"):
                stored_ast = _store_ast(evidence / "ast.json.gz", stdout)
        with timed("output-decode"):
            return stdout.decode("utf-8")

    try:
        _flags(flags)
        with timed("input-hashing"):
            initial = {str(path): _sha(path) for path in (source, compiler, preprocessor)}
        record["initialInputs"] = initial
        # Preserve native warning policy while expanding headers: system headers
        # may use preprocessing extensions accepted by the actual build. The
        # diagnostic-neutral AST pass below owns mandatory VLA rejection.
        prefix = [str(preprocessor), "-x", "c", *flags]
        dependencies = _dependencies(command([*prefix, "-M", "-MT", "coverage", str(source)], "dependencies"), cwd)
        if source not in dependencies:
            raise CoverageFailure("dependency record omitted the source")
        with timed("input-hashing"):
            pins = {str(path): _sha(path) for path in (*dependencies, compiler, preprocessor)}
        if any(pins.get(path) != digest for path, digest in initial.items()):
            raise CoverageFailure("source or compiler changed during dependency discovery")
        record["inputs"] = pins
        semantic = _semantic_flags(flags)
        record["semanticFlags"] = list(semantic)
        record["preprocessingFlags"] = list(flags)
        depfile = evidence / "preprocessed.d"
        raw = command([*prefix, "-E", "-MD", "-MF", str(depfile), "-MT", "coverage",
                       str(source)], "preprocess")
        if _dependencies(depfile.read_text(), cwd) != dependencies:
            raise CoverageFailure("preprocess dependency set differs from discovery")
        with timed("input-hashing"):
            if any(_sha(Path(path)) != digest for path, digest in pins.items()):
                raise CoverageFailure("extraction input changed during preprocessing")
        with timed("neutral-text"):
            derived, removed = diagnostic_neutral_text(raw)
        derived_path = evidence / "diagnostic-neutral.i"
        derived_path.write_bytes(derived.encode("utf-8"))
        ledger = evidence / "removed-diagnostics.json"
        ledger.write_text(json.dumps(removed, indent=2) + "\n")
        try:
            with timed("parser-input"):
                parser_bytes, forwarding = renderer_compatibility.prepare_parser_input(derived_path.read_bytes())
        except ValueError as error:
            raise CoverageFailure(str(error)) from error
        parser_path = evidence / "parser-input.i"
        parser_path.write_bytes(parser_bytes)
        forwarding_path = evidence / "forwarding-edits.json"
        forwarding_path.write_text(json.dumps([
            {"bodyRange": [edit.body_start, edit.body_end],
             "removedRange": [edit.start, edit.end]} for edit in forwarding
        ], indent=2) + "\n")
        with timed("input-hashing"):
            artifacts = {str(path): _sha(path) for path in
                         (evidence / "preprocess.stdout", derived_path, ledger, depfile,
                          parser_path, forwarding_path)}
        record["preprocessingArtifacts"] = artifacts
        record["removedDiagnosticDirectives"] = len(removed)
        tools = diagnostic_tools or prepare_diagnostic_tools(compiler)
        if tools.compiler != compiler.resolve():
            raise CoverageFailure("diagnostic tools belong to another compiler installation")
        library, reader = tools.library, tools.reader
        record["diagnosticTools"] = dict(tools.identities)
        record["proofDiagnosticFlags"] = list(PROOF_FLAGS)
        record["parserPolicyVersion"] = PARSER_POLICY_VERSION
        float128_header = None
        parser_extra: list[str] = []
        origins: tuple[str, ...] = ()
        # Only the verified GCC native build can request this parser-only alias.
        # Standalone/Clang extraction keeps its prior no-extra-header behavior.
        if native_build_pins is not None and not isinstance(native_build_pins, NativeBuildPins):
            raise CoverageFailure("Float128 requires verified native build evidence")
        float128_needed = False
        if native_build_pins is not None:
            # Every native build scans its parser input; only GCC builds that
            # use the type continue to the Float128 steps below.
            with timed("float128-scan"):
                float128_needed = (bool(renderer_compatibility.float128_offsets(parser_bytes))
                                   and "clang" not in native_build_pins.compiler_version.lower())
        if float128_needed:
            if (native_build_pins.compiler != preprocessor.resolve()
                    or source.resolve() not in {path for _, path in native_build_pins.sources}
                    or native_build_pins.flags != flags):
                raise CoverageFailure("Float128 requires the selected verified native build")
            target = renderer_compatibility.float128_target(
                native_build_pins.compiler_target, native_build_pins.compiler_version, semantic)
            float128_header = Path(renderer_compatibility.__file__).with_name("renderer_float128.h").resolve()
            header_bytes = float128_header.read_bytes()
            renderer_compatibility.require_float128_header(header_bytes)
            with timed("float128-origins"):
                origins = renderer_diagnostics.main_buffer_origins(parser_bytes, parser_path, float128_header)
            artifacts[str(float128_header)] = hashlib.sha256(header_bytes).hexdigest()
            parser_extra = ["-target", target, "-Xclang", "-include", "-Xclang", str(float128_header)]
            record["float128Compatibility"] = {
                "header": str(float128_header), "headerSha256": artifacts[str(float128_header)],
                "nativeTarget": native_build_pins.compiler_target,
                "nativeVersion": native_build_pins.compiler_version,
                "parserTarget": target, "mainOrigins": list(origins),
            }
        else:
            record["float128Compatibility"] = None
        serialized = evidence / "ast.dia"
        ast_text = command([str(compiler), "-x", "cpp-output", *semantic, *PROOF_FLAGS, *parser_extra,
                            "-serialize-diagnostics", str(serialized), "-Xclang", "-ast-dump=json",
                            "-fsyntax-only", str(parser_path)], "ast")
        with timed("input-hashing"):
            serialized_hash = _sha(serialized)
        diagnostic_text = command([sys.executable, str(reader),
                                   *(["--retain-origins"] if float128_header is not None else []),
                                   str(compiler), str(library),
                                   str(serialized)], "diagnostics")
        try:
            with timed("output-decode"):
                ast = json.loads(ast_text)
            if not isinstance(ast, dict) or ast.get("kind") != "TranslationUnitDecl":
                raise CoverageFailure("compiler output is not a complete translation unit")
            with timed("output-decode"):
                diagnostic_value = json.loads(diagnostic_text)
            if float128_header is not None:
                # Version admission is still enforced by the reader and the
                # unchanged diagnostic certificate, including an empty list.
                with timed("float128-certificate"):
                    diagnostic_value = renderer_diagnostics.main_buffer_diagnostics(
                        diagnostic_value, origins, len(parser_bytes))
                    record["float128Compatibility"]["certificate"] = renderer_compatibility.certify_float128(
                        parser_bytes, ast, float128_header)
            with timed("diagnostic-certificate"):
                decisions, exclusions = renderer_compatibility.certify_diagnostics(
                    derived_path.read_bytes(), parser_bytes, ast, diagnostic_value)
        except (ValueError, TypeError, KeyError, IndexError) as error:
            raise CoverageFailure(str(error)) from error
        record["compatibilityExclusions"] = exclusions
        decisions_path = evidence / "diagnostic-decisions.json"
        with timed("input-hashing"):
            parser_hash = _sha(parser_path)
        decisions_path.write_text(json.dumps({"inputSha256": parser_hash, "decisions": decisions,
                                              "exclusions": exclusions}, indent=2) + "\n")
        with timed("input-hashing"):
            if _sha(serialized) != serialized_hash:
                raise CoverageFailure("serialized diagnostics changed during admission")
            record["diagnosticArtifacts"] = {str(path): _sha(path) for path in
                                             (serialized, evidence / "diagnostics.stdout", decisions_path)}
        if diagnostic_tools is None:
            tools.verify()
        with timed("input-hashing"):
            if any(_sha(Path(path)) != digest for path, digest in {**pins, **artifacts}.items()):
                raise CoverageFailure("extraction input changed during parsing")
        with timed("ast-storage"):
            # Read the file back: later checks compare only its compressed bytes.
            _stored_ast(stored_ast)
        record.update(stored_ast)
        if graph_name is not None:
            with timed("call-graph"):
                try:
                    graph = (graph_name, _graph_part(graph_name, ast, exclusions))
                except CoverageFailure:
                    # The extraction itself is valid. Without a part,
                    # prove_interval verifies this unit from its evidence and
                    # reports the same failure in unit order.
                    graph = None
        record["status"] = "success"
    except Exception as error:
        record["error"] = str(error)
        raise
    finally:
        # Timing is diagnostic evidence for slow CI lanes, never proof input.
        # The command entries above carry each tool's share; the remainder is
        # this process's own parsing and certification work, split by step in
        # inProcessSeconds. Steps that did not run have no entry. Of the
        # Float128 steps, every native build records the scan; only GCC units
        # that spell _Float128 record origins and certificate. A step that is
        # first to tokenize a shared input also pays for that tokenization.
        record["inProcessSeconds"] = {step: round(seconds, 3) for step, seconds in work.items()}
        record["seconds"] = round(time.perf_counter() - unit_started, 3)
        receipt.write_text(json.dumps(record, indent=2) + "\n")
        # The shared tokens of this unit's two inputs (tens of MB) are not
        # needed by the next unit; free them before its syntax tree loads.
        renderer_compatibility._input_tokens.cache_clear()
        renderer_compatibility.float128_offsets.cache_clear()
    return ExtractedUnit(receipt, _sha(receipt), graph)


_Result = TypeVar("_Result")


def _require_workers(workers: object, purpose: str) -> None:
    """Accept only a positive int worker count (``True`` is not a count)."""
    if isinstance(workers, bool) or not isinstance(workers, int) or workers < 1:
        raise CoverageFailure(f"coverage {purpose} needs a positive worker count, not {workers!r}")


def _run_in_order(function: Callable[..., _Result], calls: Sequence[tuple[tuple, dict]], *,
                  workers: int, purpose: str) -> tuple[_Result, ...]:
    """Run independent calls of one function, in parallel when workers > 1.

    Each call is ``(args, kwargs)``. Results come back in call order. On
    failure, the first failing call in that order is reported, as a
    sequential loop would report it. Once the in-order wait reaches that
    failure, queued calls are cancelled; calls already running or already
    handed to a worker finish first, so they may still leave evidence behind.

    Workers are separate processes because the work is mostly Python parsing
    and checking, which threads would serialize on the GIL. The ``spawn``
    start method is used on every platform: it does not copy the parent
    process, which is safe with macOS system frameworks and with any thread.
    Each worker starts a fresh interpreter and re-runs the main script's top
    level under the name ``__mp_main__`` (for play.py, imports and constants
    only: well under a second), but never its ``main()``. Arguments and
    results must therefore be picklable. With one worker, or fewer than two
    calls, everything runs in this process. If a worker process dies (for
    example out of memory), the pool reports that crash, even when an earlier
    call had already failed with its own, more specific error.
    """
    if workers == 1 or len(calls) < 2:
        return tuple(function(*args, **kwargs) for args, kwargs in calls)
    pool = ProcessPoolExecutor(max_workers=min(workers, len(calls)),
                               mp_context=multiprocessing.get_context("spawn"))
    try:
        futures = [pool.submit(function, *args, **kwargs) for args, kwargs in calls]
        return tuple(future.result() for future in futures)
    except BrokenProcessPool as error:
        raise CoverageFailure(f"a coverage {purpose} worker stopped unexpectedly: {error}") from error
    finally:
        pool.shutdown(wait=True, cancel_futures=True)


def extract_units(jobs: Sequence[tuple[Path, Path]], *, workers: int,
                  compiler: Path, flags: tuple[str, ...], cwd: Path,
                  preprocessor: Path | None = None,
                  diagnostic_tools: DiagnosticTools | None = None,
                  native_build_pins: NativeBuildPins | None = None,
                  graph_names: Sequence[str] | None = None) -> tuple[ExtractedUnit, ...]:
    """Extract independent translation units, in parallel when workers > 1.

    Each job is ``(source, evidence)``; every unit is extracted by the unchanged
    extract_unit, with the same options and its own new evidence directory, so
    parallelism changes when work happens but not what any receipt proves.
    Results and the first failure follow job order (see _run_in_order); a later
    unit that was already running may still leave a complete evidence folder.
    With ``workers == 1`` extraction runs in this process, exactly as before.
    ``graph_names`` has one name for each job when the caller also wants every
    unit's part of the call graph.
    """
    _require_workers(workers, "extraction")
    options = {"compiler": compiler, "flags": flags, "cwd": cwd, "preprocessor": preprocessor,
               "diagnostic_tools": diagnostic_tools, "native_build_pins": native_build_pins}
    names = [None] * len(jobs) if graph_names is None else graph_names
    return _run_in_order(extract_unit, [((source,), {"evidence": evidence, "graph_name": name, **options})
                                        for (source, evidence), name in zip(jobs, names, strict=True)],
                         workers=workers, purpose="extraction")


def verified_ast(unit: ExtractedUnit, diagnostic_tools: DiagnosticTools | None = None) -> object:
    """Reject changed receipts, source/header/compiler bytes or AST bytes."""
    if _sha(unit.receipt) != unit.sha256:
        raise CoverageFailure("extraction receipt changed")
    record = json.loads(unit.receipt.read_text())
    if record.get("parserPolicyVersion") != PARSER_POLICY_VERSION:
        raise CoverageFailure("unsupported parser diagnostic policy")
    if record.get("status") != "success":
        raise CoverageFailure("extraction did not succeed")
    if any(_sha(Path(path)) != digest for path, digest in record["inputs"].items()):
        raise CoverageFailure("extraction input identity changed")
    if any(_sha(Path(path)) != digest for path, digest in record["preprocessingArtifacts"].items()):
        raise CoverageFailure("preprocessing artifact identity changed")
    if diagnostic_tools is not None and record["diagnosticTools"] != dict(diagnostic_tools.identities):
        raise CoverageFailure("diagnostic tooling differs between translation units")
    for category in (("diagnosticArtifacts",) if diagnostic_tools is not None else ("diagnosticTools", "diagnosticArtifacts")):
        if any(_sha(Path(path)) != digest for path, digest in record[category].items()):
            raise CoverageFailure("diagnostic evidence identity changed")
    ast = json.loads(_stored_ast(record))
    if "float128Compatibility" not in record:
        raise CoverageFailure("missing Float128 parser policy record")
    compatibility = record["float128Compatibility"]
    expected_header = Path(renderer_compatibility.__file__).with_name("renderer_float128.h").resolve()
    if (str(expected_header) in record["preprocessingArtifacts"]) != (compatibility is not None):
        raise CoverageFailure("missing or unexpected Float128 certificate")
    if compatibility is not None:
        try:
            header = Path(compatibility["header"])
            parser = Path(unit.receipt.parent / "parser-input.i")
            if (header != expected_header
                    or record["preprocessingArtifacts"].get(str(header)) != compatibility["headerSha256"]):
                raise CoverageFailure("Float128 header identity changed")
            renderer_compatibility.require_float128_header(header.read_bytes())
            source = parser.read_bytes()
            origins = renderer_diagnostics.main_buffer_origins(source, parser, header)
            if (list(origins) != compatibility["mainOrigins"]
                    or renderer_compatibility.float128_target(compatibility["nativeTarget"],
                        compatibility["nativeVersion"], _semantic_flags(tuple(record["flags"]))) != compatibility["parserTarget"]
                    or renderer_compatibility.certify_float128(source, ast, header) != compatibility["certificate"]):
                raise CoverageFailure("Float128 certificate changed")
            renderer_diagnostics.main_buffer_diagnostics(
                json.loads((unit.receipt.parent / "diagnostics.stdout").read_text()), origins, len(source))
        except (ValueError, KeyError, TypeError, OSError) as error:
            raise CoverageFailure("invalid Float128 parser certificate: " + str(error)) from error
    return ast


def _graph_part(name: str, ast: object, exclusions: object) -> _Program:
    """Return one verified unit's own part of the call graph.

    A part depends only on its unit: declarations are keyed by the unit's
    name, its static functions belong to it, and its compatibility exclusions
    name its own declaration IDs. So parts can be built in any process, then
    merged in unit order with _Program.merge. The unit's whole syntax tree is
    released when this returns; only its function bodies stay in the part.
    """
    program = _Program()
    program.add_unit(name, ast)
    # Bind the certificate's AST declaration ID again to the graph's linkage
    # identity; an external declaration remains excluded across translation
    # units once the parts merge, before any traversal.
    if not isinstance(exclusions, list):
        raise CoverageFailure("invalid compatibility exclusion list")
    for excluded in exclusions:
        if (not isinstance(excluded, dict)
                or any(not isinstance(excluded.get(field), str) or not excluded[field]
                       for field in ("name", "declarationId"))
                or excluded.get("storage") not in ("", "static", "extern")):
            raise CoverageFailure("invalid compatibility exclusion identity")
        key = (name if excluded["storage"] == "static" else "", excluded["name"])
        if program.declarations.get((name, excluded["declarationId"])) != key:
            raise CoverageFailure("compatibility declaration identity changed")
        program.unsafe_declarations.add(key)
    return program


def _unit_graph(name: str, unit: ExtractedUnit,
                diagnostic_tools: DiagnosticTools | None) -> _Program:
    """Verify one unit's stored evidence and build its graph part from it."""
    ast = verified_ast(unit, diagnostic_tools)
    if _sha(unit.receipt) != unit.sha256:
        raise CoverageFailure("extraction receipt changed")
    return _graph_part(name, ast, json.loads(unit.receipt.read_text()).get("compatibilityExclusions"))


def prove_interval(units: dict[str, ExtractedUnit], *, begin: str, end: str,
                   forbidden: set[str], reviewed_leaves: set[str],
                   diagnostic_tools: DiagnosticTools | None = None,
                   workers: int = 1) -> dict[str, object]:
    """Prove only the supplied units; reviewed leaf semantics remain caller-owned.

    A unit whose extraction already built its graph part under the same name
    supplies that part. Its stored files are not read again here, so a caller
    that passes such units must compare every file with its recorded hash before
    it reports success; build_terrain_coverage does that right after this call.
    Every other unit is verified and loaded from its evidence.

    Verifying a unit and loading its syntax tree (a Caxecraft unit's tree is
    tens of megabytes of JSON) is independent per unit, so with workers > 1 it
    runs in worker processes (see _run_in_order). Their parts merge in unit
    order, and the first failure in that order is reported, so the proof and
    its errors match a single-process run. The traversal itself runs here.
    """
    _require_workers(workers, "proof")
    if diagnostic_tools is not None:
        diagnostic_tools.verify()
    parts = {name: unit.graph[1] for name, unit in units.items()
             if unit.graph is not None and unit.graph[0] == name}
    missing = [(name, unit) for name, unit in units.items() if name not in parts]
    parts.update(zip((name for name, _ in missing), _run_in_order(
        _unit_graph, [((name, unit, diagnostic_tools), {}) for name, unit in missing],
        workers=workers, purpose="proof"), strict=True))
    program = _Program()
    for name in units:
        program.merge(parts[name])
    return program.prove(begin, end, forbidden, reviewed_leaves)
