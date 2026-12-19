"""Tests for the CPU-model probe used by the compile-time profilers.

The hosted compile-time baseline once showed the same Caxecraft build at 68 s
and at 116 s, with identical work counters, and nothing in the reports could
say whether the runner hardware differed (haxe_c-wlap.31). These tests pin how
the probe reads each operating system's answer, using fixed samples so they do
not depend on the machine that runs them.
"""

from __future__ import annotations

import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "examples/caxecraft"))

import host_cpu  # noqa: E402

# A trimmed /proc/cpuinfo from a GitHub-hosted Ubuntu runner (x86_64).
LINUX_X86_CPUINFO = """\
processor\t: 0
vendor_id\t: AuthenticAMD
cpu family\t: 25
model\t\t: 1
model name\t: AMD EPYC 7763 64-Core Processor
stepping\t: 1
cpu MHz\t\t: 3243.502

processor\t: 1
vendor_id\t: AuthenticAMD
model name\t: AMD EPYC 7763 64-Core Processor
"""

# Many ARM Linux kernels print no "model name" line, so the probe must fall
# back to lscpu, which names the core instead.
LINUX_ARM_CPUINFO = """\
processor\t: 0
BogoMIPS\t: 50.00
Features\t: fp asimd evtstrm aes pmull sha1 sha2 crc32
CPU implementer\t: 0x41
CPU part\t: 0xd0c
"""

LSCPU_ARM = """\
Architecture:                       aarch64
CPU(s):                             4
Vendor ID:                          ARM
Model name:                         Neoverse-N1
Thread(s) per core:                 1
"""


class CpuModelParsingTest(unittest.TestCase):
    def test_linux_reads_the_first_model_name_line(self) -> None:
        self.assertEqual(
            host_cpu.model_from_cpuinfo(LINUX_X86_CPUINFO),
            "AMD EPYC 7763 64-Core Processor",
        )

    def test_linux_without_a_model_name_line_gives_no_answer(self) -> None:
        self.assertIsNone(host_cpu.model_from_cpuinfo(LINUX_ARM_CPUINFO))

    def test_lscpu_model_name_is_the_linux_fallback(self) -> None:
        self.assertEqual(host_cpu.model_from_lscpu(LSCPU_ARM), "Neoverse-N1")
        self.assertIsNone(host_cpu.model_from_lscpu("Architecture: x86_64\n"))

    def test_spacing_is_normalized_and_blank_answers_are_rejected(self) -> None:
        self.assertEqual(
            host_cpu.clean_model("  Intel(R)  Xeon(R)   CPU E5-2673 v4 @ 2.30GHz \n"),
            "Intel(R) Xeon(R) CPU E5-2673 v4 @ 2.30GHz",
        )
        self.assertIsNone(host_cpu.clean_model(" \t\n"))
        self.assertIsNone(host_cpu.clean_model(None))

    def test_lscpu_placeholder_dash_is_not_a_model(self) -> None:
        # Some ARM parts make lscpu print "Model name: -"; that names nothing.
        self.assertIsNone(host_cpu.clean_model(" - "))
        self.assertIsNone(host_cpu.model_from_lscpu("Model name:   -\n"))

    def test_undecodable_command_output_cannot_escape(self) -> None:
        # The profilers call the probe after a long measurement, so a decode
        # error must not discard the finished report.
        # sys.executable is an absolute path, so the probe's restricted PATH
        # does not matter here.
        invalid_byte = "import sys; sys.stdout.buffer.write(bytes([255]))"
        self.assertEqual(
            host_cpu.run_command((sys.executable, "-c", invalid_byte)),
            "\ufffd",
        )


class CpuModelProbeTest(unittest.TestCase):
    """The probe picks one source per operating system and never returns ''."""

    def probe(self, platform_name: str, answers: dict[str, str | None]) -> str:
        calls: list[str] = []

        def read_text(path: str) -> str | None:
            calls.append(path)
            return answers.get(path)

        def run(command: tuple[str, ...]) -> str | None:
            key = " ".join(command)
            calls.append(key)
            return answers.get(key)

        def read_registry() -> str | None:
            calls.append("registry")
            return answers.get("registry")

        self.calls = calls
        return host_cpu.cpu_model(
            platform_name=platform_name,
            read_text=read_text,
            run=run,
            read_registry=read_registry,
        )

    def test_linux_prefers_proc_cpuinfo(self) -> None:
        self.assertEqual(
            self.probe("linux", {"/proc/cpuinfo": LINUX_X86_CPUINFO}),
            "AMD EPYC 7763 64-Core Processor",
        )
        self.assertEqual(self.calls, ["/proc/cpuinfo"])

    def test_linux_falls_back_to_lscpu(self) -> None:
        self.assertEqual(
            self.probe(
                "linux",
                {"/proc/cpuinfo": LINUX_ARM_CPUINFO, "lscpu": LSCPU_ARM},
            ),
            "Neoverse-N1",
        )

    def test_macos_uses_the_sysctl_brand_string(self) -> None:
        self.assertEqual(
            self.probe(
                "darwin",
                {"sysctl -n machdep.cpu.brand_string": "Apple M1 (Virtual)\n"},
            ),
            "Apple M1 (Virtual)",
        )

    def test_windows_uses_the_registry_name(self) -> None:
        self.assertEqual(
            self.probe(
                "win32",
                {"registry": "AMD EPYC 7763 64-Core Processor                "},
            ),
            "AMD EPYC 7763 64-Core Processor",
        )

    def test_an_unanswered_probe_says_unknown_instead_of_empty(self) -> None:
        self.assertEqual(self.probe("linux", {}), host_cpu.UNKNOWN_CPU_MODEL)
        self.assertEqual(self.probe("darwin", {}), host_cpu.UNKNOWN_CPU_MODEL)
        self.assertEqual(self.probe("win32", {}), host_cpu.UNKNOWN_CPU_MODEL)
        self.assertEqual(self.probe("sunos5", {}), host_cpu.UNKNOWN_CPU_MODEL)
        self.assertEqual(host_cpu.UNKNOWN_CPU_MODEL, "unknown")

    def test_the_real_probe_returns_a_nonempty_string(self) -> None:
        model = host_cpu.cpu_model()
        self.assertIsInstance(model, str)
        self.assertTrue(model.strip())


if __name__ == "__main__":
    unittest.main()
