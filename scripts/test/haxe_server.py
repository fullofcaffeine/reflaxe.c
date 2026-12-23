"""Give each test runner a Haxe compiler server that is provably its own.

A runner picks a free port and then starts a server on it. Another runner can
take the same port in between. The second server then stops, but a connection
test still succeeds, because the other runner's server answers. When that runner
finishes, it stops its server, and Haxe reports success for a request that was
cut off: exit code 0 with missing output. `wait_for_server` therefore asks the
server for a token that only the servers of this process have.
"""

from __future__ import annotations

import os
import socket
import subprocess
import time
import uuid
from pathlib import Path

from scripts.test.bounded_process import effective_timeout, run as run_bounded_process


ROOT = Path(__file__).resolve().parents[2]
IDENTITY_CLASSPATH = ROOT / "scripts" / "test" / "haxe_server_identity"
TOKEN_VARIABLE = "HXC_TEST_SERVER_TOKEN"

# Runners copy `os.environ` when they start a server, so each server inherits it.
os.environ[TOKEN_VARIABLE] = uuid.uuid4().hex


def available_port() -> int:
	"""Pick a loopback port that is free now; `wait_for_server` proves the rest."""
	with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as candidate:
		candidate.bind(("127.0.0.1", 0))
		return int(candidate.getsockname()[1])


def wait_for_server(
	server: subprocess.Popen[str], port: int, haxe: str, failure: type[Exception], *, seconds: float = 20
) -> None:
	"""Wait until this runner's own server answers, or raise `failure`.

	`haxe` is the command that also started the server. The process itself cannot
	tell, because a runner can start it through a wrapper such as `nice`. The one
	limit covers the whole wait, with the start of the compiler behind the
	launcher. It follows `HXC_TEST_TIMEOUT_SCALE` like every other test limit.
	"""

	def require_running() -> None:
		if server.poll() is not None:
			stdout, stderr = server.communicate()
			raise failure(f"Haxe compiler server exited early\nstdout:\n{stdout}\nstderr:\n{stderr}")

	limit = effective_timeout(seconds)
	deadline = time.monotonic() + limit
	while True:
		require_running()
		try:
			with socket.create_connection(("127.0.0.1", port), timeout=0.2):
				break
		except OSError:
			if time.monotonic() >= deadline:
				raise failure(f"Haxe compiler server did not accept connections within {limit:g} seconds") from None
			time.sleep(0.05)

	environment = os.environ.copy()
	environment.pop("HAXE_NO_SERVER", None)
	command = [
		haxe, "--connect", str(port), "-cp", str(IDENTITY_CLASSPATH), "--macro", "ServerIdentity.print()",
	]
	# The launcher accepts connections before the compiler behind it is ready.
	# Then a request fails with a message, and the next one can succeed.
	answer = subprocess.CompletedProcess(command, 1, "", "no answer")
	while True:
		try:
			answer = run_bounded_process(
				command,
				cwd=ROOT,
				env=environment,
				capture_output=True,
				text=True,
				check=False,
				# The bounded runner applies the scale again, so remove it here.
				timeout=max(deadline - time.monotonic(), 1) / effective_timeout(1),
			)
		except subprocess.TimeoutExpired:
			raise failure(f"Haxe compiler server on port {port} did not answer a request within {limit:g} seconds") from None
		if answer.returncode == 0 and f"hxc-server:{os.environ[TOKEN_VARIABLE]}\n" in answer.stdout:
			return
		if answer.returncode == 0 and "hxc-server:" in answer.stdout:
			raise failure(f"port {port} belongs to the Haxe server of another test runner; run this suite again")
		require_running()
		if time.monotonic() >= deadline:
			raise failure(
				f"Haxe compiler server on port {port} did not identify itself: exit {answer.returncode}\n"
				f"stdout:\n{answer.stdout}\nstderr:\n{answer.stderr}"
			)
		time.sleep(0.1)
