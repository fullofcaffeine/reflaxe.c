"""Prove that a test runner accepts only its own Haxe compiler server."""

from __future__ import annotations

import os
import socket
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]
if str(ROOT) not in sys.path:
	sys.path.insert(0, str(ROOT))

from scripts.test.bounded_process import server_process  # noqa: E402
from scripts.test.haxe_server import TOKEN_VARIABLE, available_port, wait_for_server  # noqa: E402


class HaxeServerTest(unittest.TestCase):
	"""Use a small stand-in for the `haxe` command, so each answer is exact."""

	def setUp(self) -> None:
		self.listener = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
		self.listener.bind(("127.0.0.1", 0))
		self.listener.listen()
		self.addCleanup(self.listener.close)
		self.port = int(self.listener.getsockname()[1])
		temporary = tempfile.TemporaryDirectory(prefix="hxc-haxe-server-")
		self.addCleanup(temporary.cleanup)
		self.root = Path(temporary.name)

	def start(self, answer: str, lifetime: str = "time.sleep(60)") -> subprocess.Popen[str]:
		command = self.root / "haxe"
		command.write_text(
			f"#!{sys.executable}\nimport os, sys, time\n"
			f"if '--wait' in sys.argv:\n\t{lifetime}\nelse:\n\t{answer}\n",
			encoding="utf-8",
		)
		command.chmod(0o755)
		server = subprocess.Popen(
			[str(command), "--wait", str(self.port)], stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True
		)

		def stop() -> None:
			server.kill()
			server.communicate()

		self.addCleanup(stop)
		self.command = str(command)
		return server

	def test_accepts_the_token_of_this_runner(self) -> None:
		server = self.start(f"print('hxc-server:' + os.environ['{TOKEN_VARIABLE}'])")
		wait_for_server(server, self.port, self.command, RuntimeError, seconds=20)

	def test_rejects_the_server_of_another_runner(self) -> None:
		server = self.start("print('hxc-server:another-runner')")
		with self.assertRaisesRegex(ValueError, "belongs to the Haxe server of another test runner"):
			wait_for_server(server, self.port, self.command, ValueError, seconds=20)

	def test_retries_while_the_compiler_starts(self) -> None:
		marker = self.root / "asked"
		server = self.start(
			f"ready = os.path.exists({str(marker)!r}); open({str(marker)!r}, 'w').close(); "
			f"print('hxc-server:' + os.environ['{TOKEN_VARIABLE}']) if ready else sys.exit('Failed to connect')"
		)
		wait_for_server(server, self.port, self.command, RuntimeError, seconds=20)
		self.assertTrue(marker.exists())

	def test_empty_success_is_not_an_answer(self) -> None:
		server = self.start("pass")
		with self.assertRaisesRegex(RuntimeError, "did not identify itself: exit 0"):
			wait_for_server(server, self.port, self.command, RuntimeError, seconds=1)

	def test_reports_a_server_that_lost_its_port(self) -> None:
		server = self.start("pass", "sys.exit('EADDRINUSE')")
		server.wait(timeout=20)
		with self.assertRaisesRegex(RuntimeError, "exited early[\\s\\S]*EADDRINUSE"):
			wait_for_server(server, self.port, self.command, RuntimeError, seconds=20)

	def test_real_server_answers_with_its_own_environment(self) -> None:
		"""Start two real servers; only the one with this process's token is ours."""
		haxe = ROOT / "node_modules" / ".bin" / ("haxe.cmd" if os.name == "nt" else "haxe")
		if not haxe.is_file():
			self.skipTest("the pinned Haxe command is not installed; run npm ci")
		environment = os.environ.copy()
		environment.pop("HAXE_NO_SERVER", None)
		for token, accepted in ((environment[TOKEN_VARIABLE], True), ("another-runner", False)):
			port = available_port()
			with server_process(
				[str(haxe), "--wait", str(port)], cwd=ROOT, env={**environment, TOKEN_VARIABLE: token},
				stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
			) as server:
				if accepted:
					wait_for_server(server, port, str(haxe), RuntimeError)
				else:
					with self.assertRaisesRegex(RuntimeError, "belongs to the Haxe server of another test runner"):
						wait_for_server(server, port, str(haxe), RuntimeError)


if __name__ == "__main__":
	unittest.main()
