from __future__ import annotations

import json
import re
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[2]
SCRIPT = ROOT / "scripts/ci/check_capability_manifest.py"
MANIFEST = "docs/specs/bootstrap-inventory.json"
CAPABILITIES = "docs/capabilities.md"
README_LINK = re.compile(r"\]\(([^)\s]+)\)|(?:href|src|srcset)=\"([^\"]+)\"")


def json_text_object(text: str, label: str) -> dict[str, object]:
    raw: object = json.loads(text)
    if not isinstance(raw, dict):
        raise AssertionError(f"{label} did not contain an object")
    result: dict[str, object] = {}
    for key, value in raw.items():
        if not isinstance(key, str):
            raise AssertionError(f"{label} contained a non-string key")
        result[key] = value
    return result


def json_object(path: Path) -> dict[str, object]:
    return json_text_object(path.read_text(encoding="utf-8"), str(path))


def object_list(document: dict[str, object], key: str) -> list[dict[str, object]]:
    raw = document.get(key)
    if not isinstance(raw, list):
        raise AssertionError(f"{key} was not a list")
    result: list[dict[str, object]] = []
    for index, value in enumerate(raw):
        if not isinstance(value, dict):
            raise AssertionError(f"{key}[{index}] was not an object")
        item: dict[str, object] = {}
        for item_key, item_value in value.items():
            if not isinstance(item_key, str):
                raise AssertionError(f"{key}[{index}] had a non-string key")
            item[item_key] = item_value
        result.append(item)
    return result


class CapabilityManifestTests(unittest.TestCase):
    def run_policy(
        self, root: Path = ROOT, *arguments: str
    ) -> subprocess.CompletedProcess[str]:
        command = [sys.executable, str(SCRIPT), "--root", str(root)]
        if arguments:
            command.extend(arguments)
        else:
            command.append("--quiet")
        return subprocess.run(
            command,
            text=True,
            capture_output=True,
            check=False,
        )

    def make_policy_root(self, destination: Path) -> None:
        copied = (
            "AGENTS.md",
            "README.md",
            "docs/PRD.md",
            "docs/specs/beads-plan.json",
            MANIFEST,
            "docs/specs/bootstrap-inventory.schema.json",
        )
        for relative in copied:
            target = destination / relative
            target.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(ROOT / relative, target)
        # The front-page rules read every document under docs/ and follow
        # every local link of README.md, so the copy needs those files too.
        for source in (ROOT / "docs").glob("*.md"):
            shutil.copyfile(source, destination / "docs" / source.name)
        readme = (ROOT / "README.md").read_text(encoding="utf-8")
        for match in README_LINK.finditer(readme):
            relative = (match.group(1) or match.group(2)).split("#", 1)[0]
            source = ROOT / relative
            target = destination / relative
            if not relative or ":" in relative or target.exists():
                continue
            if source.is_dir():
                target.mkdir(parents=True)
            else:
                target.parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(source, target)

        document = json_object(ROOT / MANIFEST)
        paths: set[str] = set()
        for capability in object_list(document, "capabilities"):
            evidence = capability.get("evidence")
            if not isinstance(evidence, list):
                raise AssertionError("capability evidence was not a list")
            for value in evidence:
                if not isinstance(value, str):
                    raise AssertionError("capability evidence was not a string")
                paths.add(value)
        for ledger in object_list(document, "ledgers"):
            value = ledger.get("path")
            if not isinstance(value, str):
                raise AssertionError("ledger path was not a string")
            paths.add(value)
        for relative in paths:
            target = destination / relative
            if not target.exists():
                target.parent.mkdir(parents=True, exist_ok=True)
                target.write_text("test evidence\n", encoding="utf-8")

    def write_manifest(self, root: Path, document: dict[str, object]) -> None:
        (root / MANIFEST).write_text(
            json.dumps(document, ensure_ascii=False, indent=2) + "\n",
            encoding="utf-8",
        )

    def test_repository_manifest_passes(self) -> None:
        result = self.run_policy()
        self.assertEqual(result.returncode, 0, result.stderr)

    def test_doctor_contract_is_derived_and_explicitly_unavailable(self) -> None:
        result = self.run_policy(ROOT, "--print-doctor-contract")
        self.assertEqual(result.returncode, 0, result.stderr)
        contract = json_text_object(result.stdout, "doctor contract")
        self.assertEqual(contract["command"], "hxc doctor")
        self.assertEqual(contract["status"], "unsupported")
        self.assertIs(contract["implemented"], False)
        self.assertEqual(contract["ownerBeads"], "E8.T06")
        self.assertIs(contract["manifestConsumerRequired"], True)

    def test_unknown_manifest_field_is_rejected(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.make_policy_root(root)
            document = json_object(root / MANIFEST)
            document["futureGuess"] = True
            self.write_manifest(root, document)
            result = self.run_policy(root)
            self.assertNotEqual(result.returncode, 0)
            self.assertIn("manifest has unknown fields: futureGuess", result.stderr)

    def test_schema_and_checker_statuses_cannot_drift(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.make_policy_root(root)
            schema_path = root / "docs/specs/bootstrap-inventory.schema.json"
            schema = json_object(schema_path)
            definitions = schema.get("$defs")
            self.assertIsInstance(definitions, dict)
            capability = definitions.get("capability")
            self.assertIsInstance(capability, dict)
            properties = capability.get("properties")
            self.assertIsInstance(properties, dict)
            status = properties.get("status")
            self.assertIsInstance(status, dict)
            status["enum"] = [
                "implemented",
                "scaffold-only",
                "preview",
                "unsupported",
            ]
            schema_path.write_text(
                json.dumps(schema, ensure_ascii=False, indent=2) + "\n",
                encoding="utf-8",
            )
            result = self.run_policy(root)
            self.assertNotEqual(result.returncode, 0)
            self.assertIn("status enum drifted from the checker", result.stderr)

    def test_invalid_status_disposition_pair_is_rejected(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.make_policy_root(root)
            document = json_object(root / MANIFEST)
            capabilities = object_list(document, "capabilities")
            target = next(item for item in capabilities if item.get("id") == "bindgen")
            target["status"] = "implemented"
            document["capabilities"] = capabilities
            self.write_manifest(root, document)
            result = self.run_policy(root)
            self.assertNotEqual(result.returncode, 0)
            self.assertIn(
                "status implemented cannot use disposition opt-in",
                result.stderr,
            )

    def test_unknown_capability_area_is_rejected(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.make_policy_root(root)
            document = json_object(root / MANIFEST)
            capabilities = object_list(document, "capabilities")
            capabilities[0]["area"] = "wishful-thinking"
            document["capabilities"] = capabilities
            self.write_manifest(root, document)
            result = self.run_policy(root)
            self.assertNotEqual(result.returncode, 0)
            self.assertIn(
                "capabilities[0].area is invalid: wishful-thinking",
                result.stderr,
            )

    def test_missing_evidence_file_is_rejected(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.make_policy_root(root)
            missing = "test/governance/test_capability_manifest.py"
            (root / missing).unlink()
            result = self.run_policy(root)
            self.assertNotEqual(result.returncode, 0)
            self.assertIn(f"does not name a real repository file: {missing}", result.stderr)

    def test_table_drift_is_rejected_and_writer_repairs_it(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.make_policy_root(root)
            page = root / CAPABILITIES
            text = page.read_text(encoding="utf-8")
            old = (
                "Repository governance tooling validates and previews the checked-in "
                "Beads plan deterministically"
            )
            self.assertIn(old, text)
            page.write_text(text.replace(old, "The plan probably works"), encoding="utf-8")
            rejected = self.run_policy(root)
            self.assertNotEqual(rejected.returncode, 0)
            self.assertIn(f"{CAPABILITIES} capability block drifted", rejected.stderr)
            repaired = self.run_policy(root, "--write-capabilities")
            self.assertEqual(repaired.returncode, 0, repaired.stderr)

    def test_premature_product_claim_is_rejected(self) -> None:
        for relative in ("README.md", CAPABILITIES):
            with self.subTest(relative), tempfile.TemporaryDirectory() as temporary:
                root = Path(temporary)
                self.make_policy_root(root)
                with (root / relative).open("a", encoding="utf-8") as output:
                    output.write("\nThis compiler is production-ready.\n")
                result = self.run_policy(root)
                self.assertNotEqual(result.returncode, 0)
                self.assertIn(f"{relative} contains premature claim", result.stderr)

    def check_front_page(
        self, addition: str = "", remove: str = ""
    ) -> subprocess.CompletedProcess[str]:
        """Run the check on a copy whose README.md was changed."""
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.make_policy_root(root)
            readme = root / "README.md"
            text = readme.read_text(encoding="utf-8")
            if remove:
                self.assertIn(remove, text)
                text = text.replace(remove, "")
            readme.write_text(text + addition, encoding="utf-8")
            return self.run_policy(root)

    def breach_front_page(self, addition: str = "", remove: str = "") -> str:
        result = self.check_front_page(addition, remove)
        self.assertNotEqual(result.returncode, 0)
        return result.stderr

    def test_front_page_over_its_word_budget_is_rejected(self) -> None:
        errors = self.breach_front_page("\n" + "One more word. " * 100 + "\n")
        self.assertIn("words of visible text; the front page budget is", errors)
        self.assertIn("docs/README.md", errors)

    def test_front_page_budget_does_not_count_code_or_comments(self) -> None:
        code = "\n````text\n" + "word " * 500 + "\n```\nstill code\n````\n"
        comment = "\n<!-- " + "word " * 500 + "-->\n"
        result = self.check_front_page(code + comment)
        self.assertEqual(result.returncode, 0, result.stderr)

    def test_front_page_without_the_release_sentence_is_rejected(self) -> None:
        errors = self.breach_front_page(remove="there is no supported release")
        self.assertIn("README.md must say that there is no supported release", errors)

    def test_front_page_broken_link_is_rejected(self) -> None:
        for link in (
            "[Gone](docs/no-such-page.md)",
            '[Gone](docs/no-such-page.md "With a title")',
            "[Gone][later]\n\n[later]: docs/no-such-page.md",
            '<a href="docs/no-such-page.md">Gone</a>',
        ):
            with self.subTest(link):
                errors = self.breach_front_page(f"\n{link}\n")
                self.assertIn(
                    "README.md links to a missing file: docs/no-such-page.md", errors
                )

    def test_front_page_link_with_wrong_letter_case_is_rejected(self) -> None:
        errors = self.breach_front_page("\n[Wrong case](docs/Capabilities.md)\n")
        self.assertIn(
            "README.md links to a missing file: docs/Capabilities.md", errors
        )

    def test_front_page_links_shown_as_code_are_not_followed(self) -> None:
        shown = (
            "\n`[inline](docs/no-such-page.md)`\n"
            "\n````md\n[fenced](docs/no-such-page.md)\n```\n````\n"
            "\n<!-- [hidden](docs/no-such-page.md) -->\n"
        )
        result = self.check_front_page(shown)
        self.assertEqual(result.returncode, 0, result.stderr)

    def test_front_page_footnote_is_not_a_link(self) -> None:
        result = self.check_front_page("\nA note.[^1]\n\n[^1]: Some words\n")
        self.assertEqual(result.returncode, 0, result.stderr)

    def test_front_page_without_the_table_link_is_rejected(self) -> None:
        errors = self.breach_front_page(remove="](docs/capabilities.md)")
        self.assertIn("README.md must link to docs/capabilities.md", errors)

    def test_second_generated_block_is_rejected(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.make_policy_root(root)
            page = root / CAPABILITIES
            text = page.read_text(encoding="utf-8")
            begin = text.index("<!-- BEGIN GENERATED")
            page.write_text(text + "\n" + text[begin:], encoding="utf-8")
            result = self.run_policy(root)
            self.assertNotEqual(result.returncode, 0)
            self.assertIn(
                f"{CAPABILITIES} must contain exactly one generated capability block",
                result.stderr,
            )

    def test_front_page_broken_anchor_is_rejected(self) -> None:
        errors = self.breach_front_page("\n[Gone](docs/capabilities.md#no-such-heading)\n")
        self.assertIn(
            "README.md links to a missing heading: docs/capabilities.md#no-such-heading",
            errors,
        )

    def test_front_page_paragraph_copied_from_docs_is_rejected(self) -> None:
        paragraph = (
            "This paragraph is long enough to count as copied text. It stands in "
            "a document under docs and must not also stand on the front page, "
            "because two copies of one fact stop agreeing after the next change to either."
        )
        self.assertGreater(len(paragraph), 200)
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.make_policy_root(root)
            for relative in ("README.md", "docs/architecture.md"):
                with (root / relative).open("a", encoding="utf-8") as output:
                    output.write(f"\n{paragraph}\n")
            result = self.run_policy(root)
            self.assertNotEqual(result.returncode, 0)
            self.assertIn(
                "README.md repeats a paragraph of docs/architecture.md", result.stderr
            )

    def test_unsupported_cli_contract_rejects_cli_source(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.make_policy_root(root)
            document = json_object(root / MANIFEST)
            capabilities = object_list(document, "capabilities")
            cli = next(item for item in capabilities if item.get("id") == "hxc-cli")
            cli["status"] = "unsupported"
            cli["disposition"] = "not-exposed"
            document["capabilities"] = capabilities
            self.write_manifest(root, document)
            cli = root / "src/Run.hx"
            cli.parent.mkdir(parents=True, exist_ok=True)
            cli.write_text("class Run {}\n", encoding="utf-8")
            result = self.run_policy(root)
            self.assertNotEqual(result.returncode, 0)
            self.assertIn(
                "src/Run.hx and the implemented hxc-cli capability must exist together",
                result.stderr,
            )

    def test_implemented_cli_contract_requires_cli_source(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.make_policy_root(root)
            (root / "src/Run.hx").unlink()
            result = self.run_policy(root)
            self.assertNotEqual(result.returncode, 0)
            self.assertIn(
                "src/Run.hx and the implemented hxc-cli capability must exist together",
                result.stderr,
            )

    def test_m0_claim_gate_cannot_be_enabled(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.make_policy_root(root)
            document = json_object(root / MANIFEST)
            gates = object_list(document, "claimGates")
            gates[0]["claimed"] = True
            document["claimGates"] = gates
            self.write_manifest(root, document)
            result = self.run_policy(root)
            self.assertNotEqual(result.returncode, 0)
            self.assertIn(
                "claim gate cannot be claimed at M0: full-standard-library",
                result.stderr,
            )

    def test_capability_order_is_deterministic(self) -> None:
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            self.make_policy_root(root)
            document = json_object(root / MANIFEST)
            capabilities = object_list(document, "capabilities")
            capabilities[0], capabilities[1] = capabilities[1], capabilities[0]
            document["capabilities"] = capabilities
            self.write_manifest(root, document)
            result = self.run_policy(root)
            self.assertNotEqual(result.returncode, 0)
            self.assertIn("capabilities must be sorted by stable ID", result.stderr)


if __name__ == "__main__":
    unittest.main()
