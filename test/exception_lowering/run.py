#!/usr/bin/env python3
"""Prove closed try/catch/rethrow lowering with Eval and strict native C."""

from __future__ import annotations

import json
import os
import re
import shutil
import socket
import subprocess
import sys
import tempfile
import time
from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]
HERE = Path(__file__).resolve().parent
if str(ROOT) not in sys.path:
	sys.path.insert(0, str(ROOT))

from scripts.test.bounded_process import run as run_bounded_process  # noqa: E402


class ExceptionLoweringFailure(RuntimeError):
	"""One focused exception contract did not hold."""


def development_tool(name: str) -> str:
	if name == "haxe" and os.environ.get("HXC_TEST_HAXE"):
		return os.environ["HXC_TEST_HAXE"]
	local = ROOT / "node_modules" / ".bin" / name
	return str(local) if local.is_file() else name


def run(
	command: list[str], *, cwd: Path, timeout: int = 120, server: bool = False
) -> subprocess.CompletedProcess[str]:
	environment = os.environ.copy()
	if server:
		environment.pop("HAXE_NO_SERVER", None)
	else:
		environment["HAXE_NO_SERVER"] = "1"
	return run_bounded_process(
		command,
		cwd=cwd,
		env=environment,
		check=False,
		capture_output=True,
		text=True,
		timeout=timeout,
	)


def require_success(result: subprocess.CompletedProcess[str], label: str) -> None:
	if result.returncode != 0:
		raise ExceptionLoweringFailure(
			f"{label} failed with {result.returncode}\nstdout:\n{result.stdout}\nstderr:\n{result.stderr}"
		)


def reported_hxcir(result: subprocess.CompletedProcess[str], label: str) -> str:
	"""Read the semantic report emitted by the compiler's existing inspection path."""
	prefix = "HXC_STATIC_INITIALIZATION="
	lines = [line for line in result.stdout.splitlines() if line.startswith(prefix)]
	if len(lines) != 1:
		raise ExceptionLoweringFailure(f"{label} omitted its single HxcIR report")
	payload = json.loads(lines[0][len(prefix) :])
	hxcir = payload.get("hxcir") if isinstance(payload, dict) else None
	if not isinstance(hxcir, str):
		raise ExceptionLoweringFailure(f"{label} emitted a malformed HxcIR report")
	return hxcir


def prove_eval_oracle() -> None:
	result = run([development_tool("haxe"), "oracle.hxml"], cwd=HERE, timeout=30)
	require_success(result, "Haxe Eval exception oracle")
	if result.stderr or result.stdout.strip() != "body|inner-int:7|outer-int:8|after":
		raise ExceptionLoweringFailure(
			f"Eval exception order drifted\nstdout:\n{result.stdout}\nstderr:\n{result.stderr}"
		)


def prove_cpp_header(output: Path) -> None:
	"""Prove that the private frame types remain consumable from C++17."""
	compilers = [compiler for compiler in (shutil.which("clang++"), shutil.which("g++")) if compiler]
	if not compilers:
		raise ExceptionLoweringFailure("exception header proof requires Clang++ or G++")
	for compiler in compilers:
		result = run(
			[
				compiler,
				"-std=c++17",
				"-Wall",
				"-Wextra",
				"-Werror",
				"-pedantic",
				"-I",
				str(ROOT / "runtime/hxrt/include"),
				"-c",
				str(ROOT / "runtime/hxrt/test/exception_header_cpp.cpp"),
				"-o",
				str(output / f"exception-header-{Path(compiler).name}.o"),
			],
			cwd=ROOT,
			timeout=30,
		)
		require_success(result, f"{Path(compiler).name} exception header compile")


def prove_generated_c(output: Path, connect: str) -> None:
	compile_result = run(
		[
			development_tool("haxe"),
			"--connect",
			connect,
			"generated.hxml",
			"--custom-target",
			f"c={output}",
		],
		cwd=HERE,
		server=True,
	)
	require_success(compile_result, "runtime-free exception generation")
	if "exception-strategy=closed-result" not in reported_hxcir(compile_result, "runtime-free exception generation"):
		raise ExceptionLoweringFailure("closed exception lowering did not report its selected strategy")

	plan = json.loads((output / "hxc.runtime-plan.json").read_text(encoding="utf-8"))
	if plan.get("selectedFeatures") != [] or plan.get("artifacts") != []:
		raise ExceptionLoweringFailure("closed exception region selected hxrt despite hxc_runtime=none")

	module = (output / "src" / "modules" / "Main.c").read_text(encoding="utf-8")
	for marker in (
		"hxc_Main_nestedCatchAndRethrow",
		"hxc_l_tmp_catch_number",
		"goto hxc_tmp_catch_1",
		"goto hxc_tmp_catch_0",
	):
		if marker not in module:
			raise ExceptionLoweringFailure(f"generated C omitted exception marker {marker!r}")
	if "catch_message" in module or "hxrt" in module.lower():
		raise ExceptionLoweringFailure("incompatible unused catch introduced payload storage or hxrt")

	sources = [output / "src" / "hxc" / "main.c", output / "src" / "modules" / "Main.c"]
	compilers = [compiler for compiler in (shutil.which("clang"), shutil.which("gcc")) if compiler]
	if not compilers:
		raise ExceptionLoweringFailure("strict native exception proof requires Clang or GCC")
	for compiler in compilers:
		for optimization in ("-O0", "-O2"):
			executable = output / f"exception-{Path(compiler).name}-{optimization[1:]}"
			result = run(
				[
					compiler,
					"-std=c11",
					optimization,
					"-Wall",
					"-Wextra",
					"-Werror",
					"-pedantic",
					"-I",
					str(output / "include"),
					*[str(source) for source in sources],
					"-o",
					str(executable),
				],
				cwd=ROOT,
				timeout=30,
			)
			require_success(result, f"{Path(compiler).name} {optimization} exception compile")
			require_success(run([str(executable)], cwd=ROOT, timeout=10), f"{Path(compiler).name} {optimization} exception execution")


def prove_cleanup_before_catch(output: Path, connect: str) -> None:
	compile_result = run(
		[
			development_tool("haxe"),
			"--connect",
			connect,
			"cleanup.hxml",
			"--custom-target",
			f"c={output}",
		],
		cwd=HERE,
		server=True,
	)
	require_success(compile_result, "managed cleanup exception generation")

	plan = json.loads((output / "hxc.runtime-plan.json").read_text(encoding="utf-8"))
	selected = [entry.get("id") for entry in plan.get("selectedFeatures", [])]
	if "array" not in selected or "exception" in selected:
		raise ExceptionLoweringFailure(
			f"closed cleanup region selected the wrong runtime features: {selected!r}"
		)

	module = (output / "src" / "modules" / "Main.c").read_text(encoding="utf-8")
	release = module.find("hxc_array_ref_release")
	catch_jump = module.find("goto hxc_tmp_catch_0", release)
	if release == -1 or catch_jump == -1 or release > catch_jump:
		raise ExceptionLoweringFailure("managed Array release did not precede the catch continuation")
	if module.count("hxc_array_ref_release") != 2:
		raise ExceptionLoweringFailure("normal and exceptional Array cleanup paths drifted")

	compiler = shutil.which("clang") or shutil.which("gcc")
	if compiler is None:
		raise ExceptionLoweringFailure("managed cleanup proof requires Clang or GCC")
	sources = sorted((output / "src").rglob("*.c")) + sorted((output / "runtime" / "src").glob("*.c"))
	executable = output / "exception-cleanup"
	result = run(
		[
			compiler,
			"-std=c11",
			"-O2",
			"-Wall",
			"-Wextra",
			"-Werror",
			"-pedantic",
			"-I",
			str(output / "include"),
			"-I",
			str(output / "runtime" / "include"),
			*[str(source) for source in sources],
			"-o",
			str(executable),
		],
		cwd=ROOT,
		timeout=30,
	)
	require_success(result, "managed cleanup strict native compile")
	require_success(run([str(executable)], cwd=ROOT, timeout=10), "managed cleanup native execution")


def prove_balanced_execution(output: Path, name: str, first_label: str, expected: str | None = None) -> None:
	"""Match Eval and free every allocation, with and without a throw.

	A fixture that uses C-only types cannot run on Eval; it passes `expected`.
	"""
	fixture = HERE / "fixtures" / name
	counter = ROOT / "test/function_lowering/native/count_allocations.c"
	if expected is None:
		oracle = run([development_tool("haxe"), "-cp", str(fixture), "-main", "Main", "--interp"], cwd=ROOT)
		require_success(oracle, f"{name} Eval oracle")
		expected = oracle.stdout
	if not expected.startswith(first_label):
		raise ExceptionLoweringFailure(f"{name} expected output drifted: {expected!r}")
	require_success(
		run(
			[
				development_tool("haxe"), "-cp", str(fixture), "-lib", "reflaxe.c", "-main", "Main",
				"-D", "hxc_runtime=auto", "-D", "hxc_runtime_diagnostics=off", "--custom-target", f"c={output}",
			],
			cwd=ROOT,
		),
		f"{name} generation",
	)
	compiler = shutil.which("clang") or shutil.which("gcc")
	if compiler is None:
		raise ExceptionLoweringFailure(f"{name} proof requires Clang or GCC")
	sources = sorted((output / "src").rglob("*.c")) + sorted((output / "runtime" / "src").glob("*.c"))
	for build, flags in (("o2", ["-O2"]), ("sanitized", ["-O1", "-fno-omit-frame-pointer", "-fsanitize=address,undefined"])):
		executable = output / f"{name}-{build}"
		require_success(
			run(
				[
					compiler, "-std=c11", *flags, "-Wall", "-Wextra", "-Werror", "-pedantic",
					"-Dmalloc=hxc_counted_malloc", "-Dfree=hxc_counted_free",
					"-I", str(output / "include"), "-I", str(output / "runtime" / "include"),
					*(str(source) for source in sources), str(counter), "-o", str(executable),
				],
				cwd=ROOT,
				timeout=60,
			),
			f"{name} {build} native compile",
		)
		result = run([str(executable)], cwd=ROOT, timeout=10)
		balanced = re.fullmatch(r"allocations: [0-9]+, live at exit: 0\n", result.stderr)
		if result.returncode != 0 or result.stdout != expected or balanced is None:
			raise ExceptionLoweringFailure(
				f"{name} {build}: exit={result.returncode} stdout={result.stdout!r} stderr={result.stderr[:2000]!r}"
			)


def prove_runtime_cross_call(output: Path, connect: str) -> None:
	"""Prove one contained Dynamic transfer across a generated call boundary."""
	compile_result = run(
		[
			development_tool("haxe"),
			"--connect",
			connect,
			"runtime.hxml",
			"--custom-target",
			f"c={output}",
		],
		cwd=HERE,
		server=True,
	)
	require_success(compile_result, "contained runtime exception generation")
	if "exception-strategy=contained-runtime" not in reported_hxcir(compile_result, "contained runtime exception generation"):
		raise ExceptionLoweringFailure("contained exception lowering did not report its selected strategy")

	plan = json.loads((output / "hxc.runtime-plan.json").read_text(encoding="utf-8"))
	selected = [entry.get("id") for entry in plan.get("selectedFeatures", [])]
	for required in ("array", "dynamic", "exception", "gc"):
		if required not in selected:
			raise ExceptionLoweringFailure(
				f"contained exception omitted runtime feature {required!r}: {selected!r}"
			)

	module = (output / "src" / "modules" / "Main.c").read_text(encoding="utf-8")
	for marker in (
		"HXC_EXCEPTION_SETJMP",
		"hxc_exception_frame_push",
		"hxc_exception_frame_take_payload",
		"hxc_exception_frame_pop",
		"hxc_exception_cleanup_push",
		"hxc_exception_cleanup_run",
		"hxc_exception_cleanup_discard",
		"hxc_exception_raise",
		"hxc_exception_root_slot_update",
		"hxc_gc_root_frame_pop_cleanup",
		"hxc_array_ref_release_slot",
		"hxc_string_release_slot",
	):
		if marker not in module:
			raise ExceptionLoweringFailure(
				f"generated contained exception omitted marker {marker!r}"
			)

	compiler = shutil.which("clang") or shutil.which("gcc")
	if compiler is None:
		raise ExceptionLoweringFailure("contained exception proof requires Clang or GCC")
	sources = sorted((output / "src").rglob("*.c")) + sorted(
		(output / "runtime" / "src").glob("*.c")
	)
	executable = output / "exception-runtime"
	result = run(
		[
			compiler,
			"-std=c11",
			"-O2",
			"-Wall",
			"-Wextra",
			"-Werror",
			"-pedantic",
			"-I",
			str(output / "include"),
			"-I",
			str(output / "runtime" / "include"),
			*[str(source) for source in sources],
			"-o",
			str(executable),
		],
		cwd=ROOT,
		timeout=30,
	)
	require_success(result, "contained exception strict native compile")
	require_success(
		run([str(executable)], cwd=ROOT, timeout=10),
		"contained exception native execution",
	)


def prove_runtime_policy_rejection(output: Path, connect: str) -> None:
	"""Prove that a required contained frame cannot bypass runtime=none."""
	result = run(
		[
			development_tool("haxe"),
			"--connect",
			connect,
			"runtime-none.hxml",
			"--custom-target",
			f"c={output}",
		],
		cwd=HERE,
		server=True,
	)
	if result.returncode == 0:
		raise ExceptionLoweringFailure("contained exception unexpectedly bypassed hxc_runtime=none")
	combined = result.stdout + result.stderr
	if "runtime policy `none`" not in combined or "runtime.exception.general-exception-region" not in combined:
		raise ExceptionLoweringFailure(
			"runtime policy rejection omitted the exception selection reason\n" + combined
		)


def prove_constructor_diagnostic(root: Path, connect: str) -> None:
	"""Keep unsupported construction distinct from the additional no-runtime restriction."""
	for policy in ("auto", "none"):
		output = root / policy
		result = run(
			[development_tool("haxe"), "--connect", connect, "-cp", "fixtures/constructor",
			 "-lib", "reflaxe.c", "-main", "ExceptionConstructor", "-D", f"hxc_runtime={policy}",
			 "--custom-target", f"c={output}"],
			cwd=HERE, server=True,
		)
		message = result.stdout + result.stderr
		if (result.returncode == 0 or "HXC1001" not in message
			or "new haxe.Exception (unsupported constructor representation" not in message
			or ("hxc_runtime=none also forbids collector-managed storage" in message) != (policy == "none")
			or any(path.is_file() for path in output.rglob("*"))):
			raise ExceptionLoweringFailure(f"unexpected constructor diagnostic under {policy}\n{message}")


CROSS_FUNCTION_PROPAGATION = "cross-function-exception-propagation"
CROSS_FUNCTION_DYNAMIC = "cross-function-Dynamic-exception-to-typed-catch"

# Each program would compile to C that aborts where Haxe runs a caller's catch
# (haxe_c-53k.10). The value is the exact unsupported node the compiler must
# report; every case lives in fixtures/cross_function as its own main class.
CROSS_FUNCTION_REJECTIONS = (
	("StaticCall", f"TCall({CROSS_FUNCTION_PROPAGATION}:StaticCall.boom)"),
	("ChainedCall", f"TCall({CROSS_FUNCTION_PROPAGATION}:ChainedCall.middle)"),
	("CatchBodyThrow", f"TCall({CROSS_FUNCTION_PROPAGATION}:CatchBodyThrow.relay)"),
	("InstanceCall", f"TCall({CROSS_FUNCTION_PROPAGATION}:InstanceThrower.boom)"),
	("ValueCall", f"TCall({CROSS_FUNCTION_PROPAGATION}:indirect)"),
	("ConstructorThrow", f"TNew({CROSS_FUNCTION_PROPAGATION}:ThrowingBox)"),
	("ConstructorCall", f"TNew({CROSS_FUNCTION_PROPAGATION}:CallingBox)"),
	("ConstructorTry", f"TCall({CROSS_FUNCTION_PROPAGATION}:ConstructorTry.boom)"),
	("LiteralTry", f"TCall({CROSS_FUNCTION_PROPAGATION}:LiteralTry.boom)"),
	("LocalFunctionTry", f"TCall({CROSS_FUNCTION_PROPAGATION}:LocalFunctionTry.boom)"),
	("InitializerTry", f"TCall({CROSS_FUNCTION_PROPAGATION}:InitializerTry.boom)"),
	("DynamicToTypedCatch", f"TCall({CROSS_FUNCTION_DYNAMIC}:DynamicToTypedCatch.raise)"),
	("ArraySortCallback", f"TCall({CROSS_FUNCTION_PROPAGATION}:function-argument)"),
	("InheritedInterfaceMethod", f"TCall({CROSS_FUNCTION_PROPAGATION}:InheritedBase.go)"),
	("MethodValueCall", f"TCall({CROSS_FUNCTION_PROPAGATION}:indirect)"),
	("DynamicReceiverCall", f"TCall({CROSS_FUNCTION_PROPAGATION}:DynamicReceiverTarget.go)"),
	("DynamicStaticMethod", f"TCall({CROSS_FUNCTION_PROPAGATION}:DynamicStaticMethod.boom)"),
	("DynamicMethodValue", f"TCall({CROSS_FUNCTION_PROPAGATION}:indirect)"),
)

# Programs whose catches never need a callee's exception, with the output Eval
# prints for each: an uncaught throw beside a catch around a call that cannot
# throw, a catch around a call to an unrelated class's method that merely
# shares a throwing method's name, a compiler-lowered `trace`, a call through a
# function value when no body reachable that way throws, and an `Any` throw
# that the contained runtime carries to a caller's catch-all. Each must compile
# and print the same output natively. The one difference is the `trace` file
# name: Eval prints `fixtures/cross_function/TraceInTry.hx`, and haxe.c prints
# the name without the class-path prefix (haxe_c-aml.7 owns that decision).
CROSS_FUNCTION_ACCEPTED = (
	("Allowed", "3\n"),
	("UnrelatedMethodName", "1\n3\n"),
	("TraceInTry", "TraceInTry.hx:16: guarded\n3\n"),
	("ValueCallWithoutThrowingValue", "3\n"),
	("AnyThrowToDynamicCatch", "100\n1\n"),
)


def compile_cross_function_case(main: str, output: Path, connect: str) -> subprocess.CompletedProcess[str]:
	return run(
		[development_tool("haxe"), "--connect", connect, "-cp", "fixtures/cross_function",
		 "-lib", "reflaxe.c", "-main", main, "--custom-target", f"c={output}"],
		cwd=HERE, server=True,
	)


def prove_cross_function_rejections(root: Path, connect: str) -> None:
	"""Reject every call whose callee's throw only a caller's catch would handle.

	haxe.c cannot yet carry these exceptions from a called body to its
	caller's handler, so compiling them would produce C that aborts where
	Haxe runs the catch. The compiler must fail closed with HXC1001 at the
	call, name the exact reason and callee, and write no project.
	"""
	for main, node in CROSS_FUNCTION_REJECTIONS:
		output = root / main
		result = compile_cross_function_case(main, output, connect)
		message = result.stdout + result.stderr
		if (result.returncode == 0 or "HXC1001" not in message or node not in message
			or any(path.is_file() for path in output.rglob("*"))):
			raise ExceptionLoweringFailure(f"{main}: expected HXC1001 {node} and no output\n{message}")


def prove_cross_function_accepted(root: Path, connect: str) -> None:
	"""Keep accepting programs whose catches never need a callee's exception.

	Each program must compile, build as strict C11, and print the recorded
	Eval output, so an accepted program is also a correct one.
	"""
	compiler = shutil.which("clang") or shutil.which("gcc")
	if compiler is None:
		raise ExceptionLoweringFailure("cross-function acceptance proof requires Clang or GCC")
	for main, expected in CROSS_FUNCTION_ACCEPTED:
		output = root / main
		require_success(compile_cross_function_case(main, output, connect), f"cross-function case {main}")
		sources = sorted((output / "src").rglob("*.c")) + sorted((output / "runtime" / "src").glob("*.c"))
		includes = ["-I", str(output / "include")]
		if (output / "runtime" / "include").is_dir():
			includes += ["-I", str(output / "runtime" / "include")]
		executable = output / "program"
		require_success(
			run([compiler, "-std=c11", "-O2", "-Wall", "-Wextra", "-Werror", "-pedantic", *includes,
				 *[str(source) for source in sources], "-o", str(executable), "-lm"], cwd=ROOT, timeout=60),
			f"cross-function case {main} strict native compile",
		)
		result = run([str(executable)], cwd=HERE, timeout=10)
		require_success(result, f"cross-function case {main} native execution")
		if result.stdout != expected:
			raise ExceptionLoweringFailure(
				f"cross-function case {main} printed {result.stdout!r}; expected {expected!r}"
			)


def available_port() -> int:
	with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as candidate:
		candidate.bind(("127.0.0.1", 0))
		return int(candidate.getsockname()[1])


def wait_for_server(server: subprocess.Popen[str], port: int) -> None:
	deadline = time.monotonic() + 10
	while time.monotonic() < deadline:
		if server.poll() is not None:
			stdout, stderr = server.communicate()
			raise ExceptionLoweringFailure(
				f"Haxe server exited early\nstdout:\n{stdout}\nstderr:\n{stderr}"
			)
		try:
			with socket.create_connection(("127.0.0.1", port), timeout=0.2):
				return
		except OSError:
			time.sleep(0.05)
	raise ExceptionLoweringFailure("Haxe server did not accept connections")


def main() -> int:
	server: subprocess.Popen[str] | None = None
	try:
		prove_eval_oracle()
		with tempfile.TemporaryDirectory(prefix="hxc-exception-header-") as temporary:
			prove_cpp_header(Path(temporary))
		endpoint = os.environ.get("HXC_TEST_HAXE_CONNECT")
		if endpoint is None:
			port = available_port()
			endpoint = str(port)
			environment = os.environ.copy()
			environment.pop("HAXE_NO_SERVER", None)
			server = subprocess.Popen(
				[development_tool("haxe"), "--wait", endpoint],
				cwd=ROOT,
				env=environment,
				stdout=subprocess.PIPE,
				stderr=subprocess.PIPE,
				text=True,
			)
			wait_for_server(server, port)
		with tempfile.TemporaryDirectory(prefix="hxc-exception-lowering-") as temporary:
			root = Path(temporary)
			prove_generated_c(root / "generated", endpoint)
			prove_cleanup_before_catch(root / "cleanup", endpoint)
			prove_runtime_cross_call(root / "runtime", endpoint)
			prove_balanced_execution(root / "owners", "owners", "temporaries:")
			prove_balanced_execution(root / "kept-locals", "kept_locals", "total:")
			prove_balanced_execution(root / "kept-arrays", "kept_arrays", "arrays:", "arrays:22:100:40:1\n")
			prove_runtime_policy_rejection(root / "runtime-none", endpoint)
			prove_constructor_diagnostic(root / "constructor", endpoint)
			prove_cross_function_rejections(root / "cross-function", endpoint)
			prove_cross_function_accepted(root / "cross-function-accepted", endpoint)
	except (ExceptionLoweringFailure, subprocess.TimeoutExpired, OSError, json.JSONDecodeError) as error:
		print(f"exception-lowering: ERROR: {error}", file=sys.stderr)
		return 1
	finally:
		if server is not None:
			server.terminate()
			try:
				server.wait(timeout=5)
			except subprocess.TimeoutExpired:
				server.kill()
				server.wait(timeout=5)
	print("exception-lowering: OK")
	return 0


if __name__ == "__main__":
	raise SystemExit(main())
