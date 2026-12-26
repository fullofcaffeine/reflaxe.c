#!/usr/bin/env python3
"""Fail-closed license, provenance, and release-notice validation."""

from __future__ import annotations

import argparse
import hashlib
import json
import re
import sys
from datetime import date
from pathlib import Path, PurePosixPath
from typing import Any, Iterable


EXPECTED_COMPONENT_LICENSES = {
    "reflaxe-framework": "MIT",
    "lix-package-manager": "MIT",
    "gitleaks-secret-scanner": "MIT",
    "haxe-formatter": "MIT",
    "haxe-compiler": "GPL-2.0-or-later",
    "haxe-standard-library": "MIT",
    "llvm-clang-tooling": "Apache-2.0 WITH LLVM-exception",
    "meson-build-system": "Apache-2.0",
    "raylib-native-library": "Zlib",
    "atkinson-hyperlegible-font": "OFL-1.1",
}
EXPECTED_RELEASE_FILES = {
    "LICENSE",
    "THIRD_PARTY_NOTICES.md",
    "docs/specs/third-party-provenance.json",
    "LICENSES/HAXE-STDLIB-MIT.txt",
    "LICENSES/HAXE-C-OUTPUT-SUPPORT-MIT.txt",
    "vendor/reflaxe/LICENSE",
}
SHA256_RE = re.compile(r"^[0-9a-f]{64}$")
REVISION_RE = re.compile(r"^[0-9a-f]{40}$")
MESON_WHEEL_SHA256 = "9b3a023657e393dbc5335b95c561337d49b7a458f5541e47ec44f2cc566e0d80"
RAYLIB_REVISION = "dbc56a87da87d973a9c5baa4e7438a9d20121d28"
RAYLIB_ARCHIVE_SHA256 = "81b06ce7c19cf3b634b0271c23c361ba6ad8bf45fb8b036abbfeb4260ec1e126"


def sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as handle:
        for chunk in iter(lambda: handle.read(1024 * 1024), b""):
            digest.update(chunk)
    return digest.hexdigest()


def safe_relative_path(value: Any, label: str, errors: list[str]) -> PurePosixPath | None:
    if not isinstance(value, str) or not value:
        errors.append(f"{label} must be a non-empty repository-relative path")
        return None
    if "\\" in value:
        errors.append(f"{label} must use forward slashes: {value!r}")
        return None
    path = PurePosixPath(value)
    if (
        not path.parts
        or path.is_absolute()
        or path.as_posix() != value
        or any(part in ("", ".", "..") for part in path.parts)
    ):
        errors.append(f"{label} is not a normalized safe relative path: {value!r}")
        return None
    return path


def local_path(root: Path, relative: PurePosixPath, label: str, errors: list[str]) -> Path | None:
    candidate = root.joinpath(*relative.parts)
    try:
        candidate.resolve(strict=False).relative_to(root.resolve())
    except ValueError:
        errors.append(f"{label} escapes repository root: {relative.as_posix()}")
        return None
    return candidate


def require_file(
    root: Path,
    entry: Any,
    label: str,
    errors: list[str],
) -> tuple[str, Path] | None:
    if not isinstance(entry, dict):
        errors.append(f"{label} must be an object")
        return None
    relative = safe_relative_path(entry.get("path"), f"{label}.path", errors)
    if relative is None:
        return None
    path = local_path(root, relative, label, errors)
    if path is None:
        return None
    if path.is_symlink():
        errors.append(f"{label} must not be a symlink: {relative.as_posix()}")
        return None
    if not path.is_file() or path.stat().st_size == 0:
        errors.append(f"{label} is missing or empty: {relative.as_posix()}")
        return None
    expected_hash = entry.get("sha256")
    if expected_hash is not None:
        if not isinstance(expected_hash, str) or not SHA256_RE.fullmatch(expected_hash):
            errors.append(f"{label}.sha256 must be a lowercase SHA-256 digest")
        elif sha256(path) != expected_hash:
            errors.append(f"{label} hash mismatch: {relative.as_posix()}")
    return relative.as_posix(), path


def list_files(root: Path, relative: PurePosixPath, label: str, errors: list[str]) -> set[str]:
    directory = local_path(root, relative, label, errors)
    if directory is None or not directory.exists():
        return set()
    if directory.is_symlink() or not directory.is_dir():
        errors.append(f"{label} must be a real directory: {relative.as_posix()}")
        return set()
    files: set[str] = set()
    for path in sorted(directory.rglob("*")):
        if path.is_symlink():
            errors.append(f"{label} contains a symlink: {path.relative_to(root).as_posix()}")
            continue
        if path.is_file():
            files.add(path.relative_to(root).as_posix())
    return files


def is_revision(value: Any) -> bool:
    return isinstance(value, str) and REVISION_RE.fullmatch(value) is not None


def validate_component(
    root: Path,
    component: Any,
    label: str,
    errors: list[str],
    *,
    require_pinned_if_bundled: bool = True,
) -> tuple[str | None, list[str], bool]:
    if not isinstance(component, dict):
        errors.append(f"{label} must be an object")
        return None, [], False

    component_id = component.get("id")
    if not isinstance(component_id, str) or not component_id:
        errors.append(f"{label}.id must be a non-empty string")
        component_id = None

    for field in ("name", "role", "usage", "selectionStatus", "upstreamUrl", "licenseExpression", "licenseUrl"):
        value = component.get(field)
        if not isinstance(value, str) or not value:
            errors.append(f"{label}.{field} must be a non-empty string")
    for url_field in ("upstreamUrl", "licenseUrl"):
        value = component.get(url_field)
        if isinstance(value, str) and not value.startswith("https://"):
            errors.append(f"{label}.{url_field} must use https")

    for revision_field in ("sourceRevision", "observedRevision"):
        revision = component.get(revision_field)
        if revision is not None and not is_revision(revision):
            errors.append(f"{label}.{revision_field} must be null or a lowercase 40-hex revision")
    evidence_revision = component.get("sourceRevision") or component.get("observedRevision")
    license_url = component.get("licenseUrl")
    if is_revision(evidence_revision) and isinstance(license_url, str) and evidence_revision not in license_url:
        errors.append(f"{label}.licenseUrl must point at its immutable evidence revision")

    bundled = component.get("bundled")
    if not isinstance(bundled, bool):
        errors.append(f"{label}.bundled must be boolean")
        bundled = False

    raw_paths = component.get("paths")
    paths: list[str] = []
    if not isinstance(raw_paths, list):
        errors.append(f"{label}.paths must be an array")
    else:
        for index, value in enumerate(raw_paths):
            relative = safe_relative_path(value, f"{label}.paths[{index}]", errors)
            if relative is not None:
                paths.append(relative.as_posix())

    local_licenses = component.get("localLicenseFiles")
    if not isinstance(local_licenses, list):
        errors.append(f"{label}.localLicenseFiles must be an array")
        local_licenses = []
    for index, entry in enumerate(local_licenses):
        has_exact_hash = (
            isinstance(entry, dict)
            and isinstance(entry.get("sha256"), str)
            and SHA256_RE.fullmatch(entry["sha256"]) is not None
        )
        if not has_exact_hash:
            errors.append(f"{label}.localLicenseFiles[{index}] must include an exact SHA-256 digest")
        require_file(root, entry, f"{label}.localLicenseFiles[{index}]", errors)

    if bundled:
        if require_pinned_if_bundled and not is_revision(component.get("sourceRevision")):
            errors.append(f"{label} is bundled but has no immutable sourceRevision")
        if not paths:
            errors.append(f"{label} is bundled but owns no paths")
        if not local_licenses:
            errors.append(f"{label} is bundled but has no local license evidence")
    elif paths:
        errors.append(f"{label} owns repository paths but bundled is false")

    return component_id, paths, bundled


def path_is_within(path: str, root: str) -> bool:
    return path == root or path.startswith(root + "/")


def validate_policy(root: Path, policy_relative: str) -> tuple[dict[str, Any] | None, list[str]]:
    errors: list[str] = []
    relative = safe_relative_path(policy_relative, "policy path", errors)
    if relative is None:
        return None, errors
    policy_path = local_path(root, relative, "policy path", errors)
    if policy_path is None or not policy_path.is_file():
        errors.append(f"policy file is missing: {policy_relative}")
        return None, errors
    try:
        data = json.loads(policy_path.read_text(encoding="utf-8"))
    except (OSError, UnicodeError, json.JSONDecodeError) as error:
        errors.append(f"cannot read policy JSON: {error}")
        return None, errors
    if not isinstance(data, dict):
        errors.append("policy root must be an object")
        return None, errors
    if data.get("schemaVersion") != 2:
        errors.append("schemaVersion must be 2")
    evidence_checked_at = data.get("evidenceCheckedAt")
    try:
        if not isinstance(evidence_checked_at, str):
            raise ValueError
        date.fromisoformat(evidence_checked_at)
    except ValueError:
        errors.append("evidenceCheckedAt must be an ISO YYYY-MM-DD date")

    project = data.get("project")
    if not isinstance(project, dict):
        errors.append("project must be an object")
    else:
        if project.get("licenseExpression") != "GPL-3.0-only":
            errors.append("project.licenseExpression must be GPL-3.0-only")
        license_entry = {
            "path": project.get("licenseFile"),
            "sha256": project.get("licenseSha256"),
        }
        require_file(root, license_entry, "project license", errors)

    policy = data.get("policy")
    if not isinstance(policy, dict):
        errors.append("policy must be an object")
    else:
        if policy.get("externalToolsAreRedistributed") is not False:
            errors.append("policy.externalToolsAreRedistributed must be false")
        if policy.get("bundledComponentsRequireImmutableRevision") is not True:
            errors.append("policy.bundledComponentsRequireImmutableRevision must be true")
        if policy.get("unlistedReservedPaths") != "reject":
            errors.append("policy.unlistedReservedPaths must be reject")
        if policy.get("generatedOutputDecision") != "haxe_c-od2.5":
            errors.append("policy.generatedOutputDecision must retain the owning decision haxe_c-od2.5")

    generated_output = data.get("generatedOutput")
    if not isinstance(generated_output, dict):
        errors.append("generatedOutput must be an object")
    else:
        support_expression = generated_output.get("outputSupportLicenseExpression")
        support_file = generated_output.get("outputSupportLicenseFile")
        support_hash = generated_output.get("outputSupportLicenseSha256")
        compiled_rule = generated_output.get("compiledProgramWithoutUserAssertion")
        sidecar_rule = generated_output.get("compilerSidecars")
        copy_rule = generated_output.get("repositoryCopies")
        for field in ("spdxLicenseListVersion", "outputSupportLicenseExpression", "copyrightNotice"):
            if not isinstance(generated_output.get(field), str) or not generated_output[field]:
                errors.append(f"generatedOutput.{field} must be non-empty text")
        if not isinstance(compiled_rule, dict) or compiled_rule.get("licenseConcluded") != "NOASSERTION" or compiled_rule.get("projectCopyrightClaim") is not False:
            errors.append("generatedOutput compiled-program rule must preserve explained NOASSERTION and no project claim")
        if not isinstance(compiled_rule, dict) or not isinstance(compiled_rule.get("meaning"), str) or "grants no rights" not in compiled_rule["meaning"]:
            errors.append("generatedOutput compiled-program rule must explain that NOASSERTION grants no rights")
        for label, rule in (("compilerSidecars", sidecar_rule), ("repositoryCopies", copy_rule)):
            if not isinstance(rule, dict) or rule.get("licenseConcluded") != support_expression or rule.get("projectCopyrightClaim") is not True:
                errors.append(f"generatedOutput.{label} must use the output-support license and project claim")
        if generated_output.get("outputSupportContributionLicense") != support_expression:
            errors.append("output-support contributions must use the output-support license")
        if generated_output.get("contributionBackRequired") is not False:
            errors.append("generatedOutput.contributionBackRequired must be false")
        if generated_output.get("thirdPartyInputs") != "retain-declared-component-license-and-provenance":
            errors.append("generatedOutput must retain third-party terms and provenance")
        if generated_output.get("mixedOriginSource") != "split-or-reject":
            errors.append("generatedOutput must split or reject mixed-origin source")
        if generated_output.get("qualifiedRightsChainReview") != "required-before-release":
            errors.append("generatedOutput must require qualified rights-chain review before release")
        require_file(
            root,
            {
                "path": support_file,
                "sha256": support_hash,
            },
            "generated output-support license",
            errors,
        )

    release = data.get("release")
    release_entries: list[Any] = []
    if not isinstance(release, dict) or not isinstance(release.get("requiredFiles"), list):
        errors.append("release.requiredFiles must be an array")
    else:
        release_entries = release["requiredFiles"]
    release_paths: list[str] = []
    release_entries_by_path: dict[str, dict[str, Any]] = {}
    for index, entry in enumerate(release_entries):
        result = require_file(root, entry, f"release.requiredFiles[{index}]", errors)
        if result is not None:
            release_paths.append(result[0])
            if isinstance(entry, dict):
                release_entries_by_path[result[0]] = entry
    if len(release_paths) != len(set(release_paths)):
        errors.append("release.requiredFiles contains duplicate paths")
    missing_release = EXPECTED_RELEASE_FILES - set(release_paths)
    if missing_release:
        errors.append(f"release.requiredFiles is missing: {', '.join(sorted(missing_release))}")

    raw_components = data.get("components")
    components: list[Any] = raw_components if isinstance(raw_components, list) else []
    if not isinstance(raw_components, list):
        errors.append("components must be an array")
    component_map: dict[str, dict[str, Any]] = {}
    owned_paths: list[tuple[str, str]] = []
    for index, component in enumerate(components):
        component_id, paths, bundled = validate_component(
            root, component, f"components[{index}]", errors
        )
        if component_id is None:
            continue
        if component_id in component_map:
            errors.append(f"duplicate component id: {component_id}")
            continue
        component_map[component_id] = component
        if bundled:
            owned_paths.extend((path, component_id) for path in paths)
    for component_id, expected_license in EXPECTED_COMPONENT_LICENSES.items():
        component = component_map.get(component_id)
        if component is None:
            errors.append(f"required component is missing: {component_id}")
        elif component.get("licenseExpression") != expected_license:
            errors.append(f"{component_id} license must be {expected_license}")

    haxe_compiler = component_map.get("haxe-compiler", {})
    haxe_stdlib = component_map.get("haxe-standard-library", {})
    for component_id, component in (("haxe-compiler", haxe_compiler), ("haxe-standard-library", haxe_stdlib)):
        if component and component.get("version") != "5.0.0-preview.1":
            errors.append(f"{component_id} version must be 5.0.0-preview.1")
        if component and component.get("sourceRevision") != "2c1e544e0a2c7524ef4c8e103f1b0580362ea538":
            errors.append(f"{component_id} must resolve the Haxe 5.0.0-preview.1 tag commit")

    meson = component_map.get("meson-build-system", {})
    if meson and (
        meson.get("version") != "1.11.1"
        or meson.get("selectionStatus") != "version-and-wheel-content-pinned"
        or meson.get("usage") != "external-development-tool-not-redistributed"
        or meson.get("bundled") is not False
    ):
        errors.append("Meson must remain a non-redistributed 1.11.1 checksum-pinned CI tool")
    raylib = component_map.get("raylib-native-library", {})
    if raylib and (
        raylib.get("version") != "6.0.0"
        or raylib.get("sourceRevision") != RAYLIB_REVISION
        or raylib.get("observedRevision") != RAYLIB_REVISION
        or raylib.get("selectionStatus")
        != "version-revision-archive-and-source-tree-content-pinned"
        or raylib.get("usage")
        != "external-application-native-dependency-not-redistributed"
        or raylib.get("bundled") is not False
    ):
        errors.append(
            "raylib must remain the non-redistributed, revision/content-pinned 6.0.0 native dependency"
        )
    try:
        third_party_notice = (root / "THIRD_PARTY_NOTICES.md").read_text(encoding="utf-8")
    except (OSError, UnicodeError) as error:
        errors.append(f"cannot read THIRD_PARTY_NOTICES.md: {error}")
    else:
        if "| Meson |" not in third_party_notice or MESON_WHEEL_SHA256 not in third_party_notice:
            errors.append("THIRD_PARTY_NOTICES.md must retain the Meson wheel provenance and SHA-256")
        if (
            "| raylib |" not in third_party_notice
            or RAYLIB_REVISION not in third_party_notice
            or RAYLIB_ARCHIVE_SHA256 not in third_party_notice
        ):
            errors.append(
                "THIRD_PARTY_NOTICES.md must retain raylib revision and archive provenance"
            )

    raw_runtime = data.get("runtimeDependencies")
    runtime_dependencies: list[Any] = raw_runtime if isinstance(raw_runtime, list) else []
    if not isinstance(raw_runtime, list):
        errors.append("runtimeDependencies must be an array; use [] when none are selected")
    runtime_ids: set[str] = set()
    for index, dependency in enumerate(runtime_dependencies):
        dependency_id, paths, bundled = validate_component(
            root,
            dependency,
            f"runtimeDependencies[{index}]",
            errors,
        )
        if dependency_id is None:
            continue
        if dependency_id in runtime_ids or dependency_id in component_map:
            errors.append(f"duplicate dependency/component id: {dependency_id}")
        runtime_ids.add(dependency_id)
        if dependency.get("licenseExpression") in (None, "", "UNKNOWN", "NONE"):
            errors.append(f"runtime dependency {dependency_id} needs a concrete license expression")
        if bundled:
            owned_paths.extend((path, dependency_id) for path in paths)

    for component in [*components, *runtime_dependencies]:
        if not isinstance(component, dict):
            continue
        for entry in component.get("localLicenseFiles", []):
            if not isinstance(entry, dict) or not isinstance(entry.get("path"), str):
                continue
            license_path = entry["path"]
            release_entry = release_entries_by_path.get(license_path)
            if release_entry is None:
                errors.append(
                    f"component local license is absent from release.requiredFiles: {license_path}"
                )
            elif release_entry.get("sha256") != entry.get("sha256"):
                errors.append(
                    f"component and release hashes differ for local license: {license_path}"
                )

    raw_reserved = data.get("reservedThirdPartyRoots")
    reserved: list[PurePosixPath] = []
    if not isinstance(raw_reserved, list) or not raw_reserved:
        errors.append("reservedThirdPartyRoots must be a non-empty array")
    else:
        for index, value in enumerate(raw_reserved):
            relative = safe_relative_path(value, f"reservedThirdPartyRoots[{index}]", errors)
            if relative is not None:
                reserved.append(relative)
    if len({path.as_posix() for path in reserved}) != len(reserved):
        errors.append("reservedThirdPartyRoots contains duplicates")

    for owned_path, owner in owned_paths:
        if not any(path_is_within(owned_path, reserved_root.as_posix()) for reserved_root in reserved):
            errors.append(f"bundled path {owned_path} for {owner} is outside reserved third-party roots")
        owned_local = root.joinpath(*PurePosixPath(owned_path).parts)
        if not owned_local.exists():
            errors.append(f"bundled path does not exist for {owner}: {owned_path}")

    for reserved_root in reserved:
        for file_path in list_files(root, reserved_root, "reserved third-party root", errors):
            owners = [owner for owned_path, owner in owned_paths if path_is_within(file_path, owned_path)]
            if not owners:
                errors.append(f"unowned third-party file under reserved root: {file_path}")
            elif len(owners) > 1:
                errors.append(f"third-party file has multiple owners ({', '.join(owners)}): {file_path}")

    raw_derived = data.get("derivedSourcePolicies")
    derived_policies: list[Any] = raw_derived if isinstance(raw_derived, list) else []
    if not isinstance(raw_derived, list):
        errors.append("derivedSourcePolicies must be an array")
    expected_derived_root = "std/c/_std"
    matching_policies = [
        entry
        for entry in derived_policies
        if isinstance(entry, dict) and entry.get("root") == expected_derived_root
    ]
    if len(matching_policies) != 1:
        errors.append(f"derivedSourcePolicies must contain exactly one {expected_derived_root} policy")
    for policy_index, derived_policy in enumerate(derived_policies):
        if not isinstance(derived_policy, dict):
            errors.append(f"derivedSourcePolicies[{policy_index}] must be an object")
            continue
        derived_root = safe_relative_path(
            derived_policy.get("root"), f"derivedSourcePolicies[{policy_index}].root", errors
        )
        raw_files = derived_policy.get("files")
        entries: list[Any] = raw_files if isinstance(raw_files, list) else []
        if not isinstance(raw_files, list):
            errors.append(f"derivedSourcePolicies[{policy_index}].files must be an array")
        declared: set[str] = set()
        for file_index, entry in enumerate(entries):
            label = f"derivedSourcePolicies[{policy_index}].files[{file_index}]"
            if not isinstance(entry, dict):
                errors.append(f"{label} must be an object")
                continue
            relative = safe_relative_path(entry.get("path"), f"{label}.path", errors)
            if relative is None:
                continue
            path_text = relative.as_posix()
            if path_text in declared:
                errors.append(f"duplicate derived-source entry: {path_text}")
            declared.add(path_text)
            if derived_root is not None and not path_is_within(path_text, derived_root.as_posix()):
                errors.append(f"{label}.path is outside {derived_root.as_posix()}: {path_text}")
            if not isinstance(entry.get("sha256"), str) or not SHA256_RE.fullmatch(entry["sha256"]):
                errors.append(f"{label}.sha256 must record the exact derived file content")
            result = require_file(root, entry, label, errors)
            classification = entry.get("classification")
            if classification == "repository-authored":
                if entry.get("licenseExpression") != "GPL-3.0-only":
                    errors.append(f"{label} repository-authored license must be GPL-3.0-only")
            elif classification == "upstream-derived":
                upstream_id = entry.get("upstreamComponent") or derived_policy.get("defaultUpstreamComponent")
                upstream = component_map.get(upstream_id)
                if upstream is None:
                    errors.append(f"{label} names unknown upstream component: {upstream_id!r}")
                else:
                    if entry.get("licenseExpression") != upstream.get("licenseExpression"):
                        errors.append(f"{label} license does not match upstream component")
                safe_relative_path(entry.get("upstreamPath"), f"{label}.upstreamPath", errors)
                if not is_revision(entry.get("upstreamRevision")):
                    errors.append(f"{label}.upstreamRevision must be an immutable 40-hex revision")
                notice_files = entry.get("noticeFiles")
                if not isinstance(notice_files, list) or not notice_files:
                    errors.append(f"{label}.noticeFiles must retain at least one notice")
                else:
                    for notice_index, notice in enumerate(notice_files):
                        notice_path = safe_relative_path(notice, f"{label}.noticeFiles[{notice_index}]", errors)
                        if notice_path is not None:
                            local = local_path(root, notice_path, label, errors)
                            invalid_notice = local is not None and (
                                local.is_symlink()
                                or not local.is_file()
                                or local.stat().st_size == 0
                            )
                            if invalid_notice:
                                errors.append(f"{label} notice is missing or empty: {notice_path.as_posix()}")
                            if notice_path.as_posix() not in release_entries_by_path:
                                errors.append(
                                    f"{label} notice is absent from release.requiredFiles: "
                                    f"{notice_path.as_posix()}"
                                )
            else:
                errors.append(f"{label}.classification must be repository-authored or upstream-derived")
            if result is None:
                continue
        actual = list_files(root, derived_root, "derived source root", errors) if derived_root is not None else set()
        for path_text in sorted(actual - declared):
            errors.append(f"derived source is not in the provenance ledger: {path_text}")
        for path_text in sorted(declared - actual):
            errors.append(f"derived-source ledger entry has no file: {path_text}")

    return data, errors


def validate_package(
    root: Path,
    package_root: Path,
    policy: dict[str, Any],
) -> list[str]:
    errors: list[str] = []
    if package_root.is_symlink() or not package_root.is_dir():
        return [f"package root is not a real directory: {package_root}"]
    entries = policy.get("release", {}).get("requiredFiles", [])
    for index, entry in enumerate(entries):
        if not isinstance(entry, dict):
            continue
        relative = safe_relative_path(entry.get("path"), f"package requiredFiles[{index}].path", errors)
        if relative is None:
            continue
        source = local_path(root, relative, "repository release file", errors)
        packaged = local_path(package_root, relative, "package release file", errors)
        if source is None or packaged is None:
            continue
        if source.is_symlink() or not source.is_file() or source.stat().st_size == 0:
            errors.append(f"reviewed release file is missing or empty: {relative.as_posix()}")
            continue
        if packaged.is_symlink() or not packaged.is_file() or packaged.stat().st_size == 0:
            errors.append(f"release package is missing required file: {relative.as_posix()}")
            continue
        if source.read_bytes() != packaged.read_bytes():
            errors.append(f"release package file differs from reviewed copy: {relative.as_posix()}")
        expected_hash = entry.get("sha256")
        if isinstance(expected_hash, str) and SHA256_RE.fullmatch(expected_hash) and sha256(packaged) != expected_hash:
            errors.append(f"release package file hash mismatch: {relative.as_posix()}")
    return errors


def validate_generated_package(
    root: Path,
    package_root: Path,
    policy: dict[str, Any],
) -> list[str]:
    """Validate the license projection for one generated application tree."""
    errors: list[str] = []
    if package_root.is_symlink() or not package_root.is_dir():
        return [f"generated package root is not a real directory: {package_root}"]
    manifest_path = package_root / "hxc.manifest.json"
    try:
        manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
    except (OSError, UnicodeError, json.JSONDecodeError) as error:
        return [f"cannot read generated package hxc.manifest.json: {error}"]
    if not isinstance(manifest, dict) or manifest.get("schemaVersion") != 2:
        errors.append("generated package manifest must use schemaVersion 2")
        return errors

    output_policy = policy.get("generatedOutput", {})
    notice_path = output_policy.get("outputSupportLicenseFile")
    notice_relative = safe_relative_path(notice_path, "generated package notice path", errors)
    expected_manifest_license = {
        "decision": policy.get("policy", {}).get("generatedOutputDecision"),
        "spdxLicenseListVersion": output_policy.get("spdxLicenseListVersion"),
        "licenseConcluded": output_policy.get("outputSupportLicenseExpression"),
        "noticeFiles": [notice_path],
    }
    if manifest.get("licensing") != expected_manifest_license:
        errors.append("generated package manifest licensing does not match the ratified policy")

    if notice_relative is not None:
        reviewed = local_path(root, notice_relative, "reviewed generated package notice", errors)
        packaged = local_path(package_root, notice_relative, "generated package notice", errors)
        if reviewed is None or not reviewed.is_file() or reviewed.is_symlink():
            errors.append(f"reviewed generated package notice is missing or unsafe: {notice_relative.as_posix()}")
        elif packaged is None or not packaged.is_file() or packaged.is_symlink():
            errors.append(f"generated package is missing required notice: {notice_path}")
        elif reviewed.read_bytes() != packaged.read_bytes():
            errors.append(f"generated package notice differs from reviewed copy: {notice_path}")

    artifacts = manifest.get("artifacts")
    if not isinstance(artifacts, list):
        errors.append("generated package manifest artifacts must be an array")
        return errors
    copy_policy = output_policy.get("repositoryCopies", {})
    allowed_roots = copy_policy.get("allowedSourceRoots", [])
    catalog_records: dict[str, dict[str, Any]] = {}
    catalog_relative = safe_relative_path(copy_policy.get("artifactCatalog"), "generated output artifact catalog", errors)
    if catalog_relative is not None:
        catalog_path = local_path(root, catalog_relative, "generated output artifact catalog", errors)
        try:
            catalog = json.loads(catalog_path.read_text(encoding="utf-8")) if catalog_path is not None else {}
        except (OSError, UnicodeError, json.JSONDecodeError) as error:
            errors.append(f"cannot read generated output artifact catalog: {error}")
            catalog = {}
        for feature in catalog.get("features", []) if isinstance(catalog, dict) else []:
            if not isinstance(feature, dict):
                continue
            for record in feature.get("artifacts", []):
                if isinstance(record, dict) and isinstance(record.get("sourcePath"), str):
                    catalog_records[record["sourcePath"]] = record
    seen: set[str] = set()
    for index, artifact in enumerate(artifacts):
        label = f"generated artifact[{index}]"
        if not isinstance(artifact, dict):
            errors.append(f"{label} must be an object")
            continue
        relative = safe_relative_path(artifact.get("path"), f"{label}.path", errors)
        digest = artifact.get("sha256")
        provenance = artifact.get("provenance")
        licensing = artifact.get("licensing")
        if relative is None or not isinstance(digest, str) or not SHA256_RE.fullmatch(digest):
            errors.append(f"{label}.sha256 must be a lowercase SHA-256 digest")
            continue
        path_text = relative.as_posix()
        if path_text in seen:
            errors.append(f"generated package repeats artifact path: {path_text}")
            continue
        seen.add(path_text)
        packaged = local_path(package_root, relative, label, errors)
        if packaged is None or not packaged.is_file() or packaged.is_symlink():
            errors.append(f"generated package artifact is missing or unsafe: {path_text}")
        elif sha256(packaged) != digest:
            errors.append(f"generated package artifact hash mismatch: {path_text}")

        production = provenance.get("production") if isinstance(provenance, dict) else None
        if production == "compiled-program":
            if (
                artifact.get("kind") not in {"public-header", "private-header", "source"}
                or provenance != {"production": "compiled-program"}
            ):
                errors.append(f"{label} provenance contradicts its compiled-program role")
            rule = output_policy.get("compiledProgramWithoutUserAssertion", {})
            expected_license = {
                "licenseConcluded": rule.get("licenseConcluded"),
                "projectCopyrightClaim": rule.get("projectCopyrightClaim"),
                "rationale": "user-license-not-declared",
                "noticeFiles": [],
            }
        elif production == "compiler-sidecar":
            sidecar_kinds = {
                "compiler-manifest", "runtime-plan", "abi-manifest", "symbol-table",
                "stdlib-report", "specialization-report", "dispatch-report",
                "initialization-plan", "typed-inventory", "hxcir", "c-ast",
                "declaration-report", "cmake-adapter", "meson-adapter", "license-notice",
            }
            if (
                artifact.get("kind") not in sidecar_kinds
                or provenance != {"production": "compiler-sidecar"}
            ):
                errors.append(f"{label} provenance contradicts its compiler-sidecar role")
            rule = output_policy.get("compilerSidecars", {})
            expected_license = {
                "licenseConcluded": rule.get("licenseConcluded"),
                "projectCopyrightClaim": rule.get("projectCopyrightClaim"),
                "rationale": "compiler-output-support",
                "noticeFiles": [notice_path],
            }
        elif production == "repository-copy":
            if (
                artifact.get("kind") not in {"runtime-header", "runtime-source"}
                or not isinstance(provenance, dict)
                or set(provenance) != {"production", "sourcePath", "sourceSha256"}
            ):
                errors.append(f"{label} provenance contradicts its repository-copy role")
            rule = output_policy.get("repositoryCopies", {})
            expected_license = {
                "licenseConcluded": rule.get("licenseConcluded"),
                "projectCopyrightClaim": rule.get("projectCopyrightClaim"),
                "rationale": "audited-output-support-copy",
                "noticeFiles": [notice_path],
            }
            source_path = provenance.get("sourcePath") if isinstance(provenance, dict) else None
            source_hash = provenance.get("sourceSha256") if isinstance(provenance, dict) else None
            source_relative = safe_relative_path(source_path, f"{label}.provenance.sourcePath", errors)
            if source_relative is not None:
                source_text = source_relative.as_posix()
                if not any(path_is_within(source_text, allowed) for allowed in allowed_roots):
                    errors.append(f"{label} repository copy is outside the audited output-support set")
                catalog_record = catalog_records.get(source_text)
                if (
                    catalog_record is None
                    or catalog_record.get("outputPath") != path_text
                    or catalog_record.get("sourceSha256") != source_hash
                    or catalog_record.get("kind") != artifact.get("kind")
                ):
                    errors.append(f"{label} repository copy is absent from the reviewed runtime catalog")
                source = local_path(root, source_relative, label, errors)
                if source is None or not source.is_file() or sha256(source) != source_hash or source_hash != digest:
                    errors.append(f"{label} repository copy does not match its reviewed source")
        else:
            errors.append(f"{label} has unsupported or mixed origin; split or reject it")
            continue
        if licensing != expected_license:
            errors.append(f"{label} licensing does not match its validated origin")
    if isinstance(notice_path, str) and notice_path not in seen:
        errors.append("generated package manifest does not address its output-support notice")
    return errors


def parse_args(argv: Iterable[str]) -> argparse.Namespace:
    parser = argparse.ArgumentParser(description=__doc__)
    default_root = Path(__file__).resolve().parents[2]
    parser.add_argument("--root", type=Path, default=default_root, help="repository root")
    parser.add_argument(
        "--policy",
        default="docs/specs/third-party-provenance.json",
        help="policy path relative to --root",
    )
    parser.add_argument(
        "--package-root",
        type=Path,
        help="also verify required notices inside an assembled release tree",
    )
    parser.add_argument(
        "--generated-package-root",
        type=Path,
        help="also verify one generated application tree and its license projection",
    )
    parser.add_argument("--quiet", action="store_true")
    return parser.parse_args(list(argv))


def main(argv: Iterable[str] = ()) -> int:
    args = parse_args(argv)
    root = args.root.resolve()
    policy, errors = validate_policy(root, args.policy)
    if policy is not None and args.package_root is not None:
        errors.extend(validate_package(root, args.package_root.resolve(), policy))
    if policy is not None and args.generated_package_root is not None:
        errors.extend(validate_generated_package(root, args.generated_package_root.resolve(), policy))
    if errors:
        for error in errors:
            print(f"license-policy: ERROR: {error}", file=sys.stderr)
        return 1
    if not args.quiet:
        suffix = f"; package={args.package_root.resolve()}" if args.package_root is not None else ""
        if args.generated_package_root is not None:
            suffix += f"; generated-package={args.generated_package_root.resolve()}"
        print(f"license-policy: OK: root={root}{suffix}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
