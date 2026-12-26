#!/usr/bin/env python3
"""Choose one local pre-commit evidence route and its focused owners.

The hook normally maps each changed file to a small set of focused owners.
Known compiler-wide semantic layers use a deliberately bounded ``affected``
route: one reviewable set of source/semantic/integration sentinels plus focused
owners selected by the staged paths. The complete cold matrix remains a
separate pull-request, nightly, release, and explicit local command.

Unknown cross-cutting compiler or test-infrastructure paths fail closed to the
same conservative base sentinels. They do not silently select no evidence, but
they also do not make a local commit wait for the complete repository matrix.
Hosted CI keeps that cold exhaustive responsibility. The selector never caches
a test or changes the canonical CI partition.
"""

from __future__ import annotations

import json
import re
import sys
from collections.abc import Iterable
from dataclasses import dataclass
from pathlib import Path
from typing import Any


FOCUSED = "focused"
AFFECTED = "affected"
PLAN_SCHEMA_VERSION = 3
HOSTED_REQUIRED_CHECK = "Governance"
OFFICIAL_HAXE_READINESS_OWNER = "haxe_c-6k7"
LOCALLY_REUSABLE_SCRIPTS = frozenset(
    ("test:all-sources", "test:hxc-ir", "test:project-emitter")
)
ROOT = Path(__file__).resolve().parents[2]
PACKAGE_JSON = ROOT / "package.json"
SURFACE_SCORECARDS_JSON = ROOT / "docs/specs/test-surface-scorecards.json"

KNOWN_AFFECTED_PATH = re.compile(
    r"^(?:"
    r"docs/(?:test-performance|testing|testing-strategy-audit-2026-07-31)\.md"
    r"|docs/specs/(?:fixture-(?:case|taxonomy)|test-surface-scorecards)(?:\.schema)?\.json"
    r"|scripts/ci/"
    r"|scripts/hooks/"
    r"|scripts/test/"
    r"|test/governance/"
    r"|examples/caxecraft/"
    r"|docs/caxecraft-"
    r"|docs/raygui-hx\.md"
    r"|docs/specs/raygui-core-(?:binding-lock|selection)(?:\.schema)?\.json"
    r"|scripts/raygui/"
    r"|src/raygui/"
    r"|std/c/Ref\.hx"
    r"|test/(?:c_import|raygui_binding)/"
    r"|src/reflaxe/c/(?:CCompiler|CPhaseTiming|CUtf8Order|CReflaxeCompiler|CompilationContext)\.hx"
    r"|src/reflaxe/c/(?:ast|emit|frontend|interop|ir|lowering|macros|naming|plan|runtime|semantics)/"
    r")"
)

UNKNOWN_CROSS_CUTTING_PATH = re.compile(
    r"^(?:"
    r"\.github/workflows/"
    r"|package(?:-lock)?\.json"
    r"|docs/specs/(?:caxecraft-timing|toolchain-timing)\.json"
    r"|src/reflaxe/c/"
    r"|std/c/"
    r")"
)


@dataclass(frozen=True)
class AffectedOwner:
    """One focused package-script owner and the staged family that selected it."""

    script: str
    reason: str


# Order is part of the local evidence contract: cheap structural checks run
# first, then increasingly integrated semantic/product checks.
AFFECTED_BASE_OWNERS = (
    AffectedOwner("test:all-sources", "all target-owned Haxe must still type-check"),
    AffectedOwner("test:hxc-ir", "validated semantic IR is the compiler boundary"),
    AffectedOwner("test:hello", "a compact generated-C product must still compile and run"),
    AffectedOwner("snapshots:catalog", "checked expected outputs retain one registered owner"),
)

FOCUSED_CONTENT_FIXTURE_PATH = re.compile(
    r"^examples/caxecraft/test/caxecraft/qa/FocusedContentFixture\.hx$"
)

AFFECTED_OWNER_RULES = (
    (
        re.compile(
            r"^(?:docs/(?:testing|testing-strategy-audit-2026-07-31)\.md"
            r"|docs/specs/(?:fixture-(?:case|taxonomy)|test-surface-scorecards)(?:\.schema)?\.json"
            r"|scripts/ci/check_fixture_policy\.py)"
        ),
        AffectedOwner(
            "test:fixture-policy",
            "behavior scenarios, product-surface scorecards, examples, or their policy guard changed",
        ),
    ),
    (
        re.compile(r"^(?:src/reflaxe/c/ir/|test/hxc_ir/|docs/hxc-ir\.md)"),
        AffectedOwner(
            "test:hxc-ir",
            "the validated semantic IR or its focused evidence changed",
        ),
    ),
    (
        re.compile(
            r"^(?:src/reflaxe/c/lowering/(?:CBodyLowering|CBodyFunctionReplayCache)\.hx"
            r"|test/typed_ast/(?:run\.py|fixtures/incremental/))"
        ),
        AffectedOwner(
            "test:incremental-backend",
            "semantic-function replay or its complete invalidation matrix changed",
        ),
    ),
    (
        re.compile(r"^src/reflaxe/c/(?:ast/|lowering/|CCompiler\.hx)"),
        AffectedOwner("test:body-lowering", "C body construction or its semantic input changed"),
    ),
    (
        re.compile(
            r"^(?:src/reflaxe/c/(?:emit/|plan/|CCompiler\.hx)"
            r"|test/project_emitter/)"
        ),
        AffectedOwner("test:project-emitter", "project or artifact planning changed"),
    ),
    (
        re.compile(
            r"^(?:src/reflaxe/c/(?:emit/|plan/|CCompiler\.hx)"
            r"|test/project_emitter/)"
        ),
        AffectedOwner(
            "test:build-adapters:local",
            "generated projects must still compile through native build consumers",
        ),
    ),
    (
        re.compile(r"^src/reflaxe/c/CUtf8Order\.hx"),
        AffectedOwner("test:project-emitter", "shared deterministic compiler ordering changed"),
    ),
    (
        re.compile(r"^src/reflaxe/c/(?:frontend/|CReflaxeCompiler\.hx|CompilationContext\.hx)"),
        AffectedOwner("test:typed-ast", "typed-source capture or request context changed"),
    ),
    (
        re.compile(
            r"^(?:src/reflaxe/c/interop/|std/c/Ref\.hx|test/c_import/)"
        ),
        AffectedOwner(
            "test:c-import",
            "typed direct-C imports or call-scoped native references changed",
        ),
    ),
    (
        re.compile(r"^src/reflaxe/c/naming/"),
        AffectedOwner("test:symbol-registry", "deterministic C naming changed"),
    ),
    (
        re.compile(r"^src/reflaxe/c/CUtf8Order\.hx"),
        AffectedOwner("test:symbol-registry", "shared deterministic compiler ordering changed"),
    ),
    (
        re.compile(r"^src/reflaxe/c/macros/"),
        AffectedOwner("test:typed-c", "typed C macro contract capture changed"),
    ),
    (
        re.compile(r"^src/reflaxe/c/semantics/"),
        AffectedOwner("test:primitive-semantics", "primitive semantic planning changed"),
    ),
    (
        re.compile(
            r"^(?:src/reflaxe/c/(?:ir/HxcIR|lowering/CBodyDynamic|lowering/CBodyEmitter|lowering/CBodyLowering|runtime/RuntimeRequirementAnalyzer)\.hx"
            r"|runtime/hxrt/(?:include/hxrt/dynamic\.h|src/dynamic\.c|test/dynamic_(?:contract\.c|header_cpp\.cpp))"
            r"|test/(?:differential/dynamic-runtime|runtime/dynamic)/)"
        ),
        AffectedOwner(
            "test:dynamic-lowering",
            "exact Dynamic carriers, adapters, roots, or fail-closed boundaries changed",
        ),
    ),
    (
        re.compile(r"^src/reflaxe/c/runtime/|^runtime/hxrt/"),
        AffectedOwner("test:runtime-features", "runtime requirement or packaging logic changed"),
    ),
    (
        re.compile(
            r"^(?:std/c/(?:CArray|ConstSpan|Span)\.hx"
            r"|src/reflaxe/c/(?:ir|lowering)/"
            r"|test/span_lowering/"
            r"|docs/span-lowering\.md)"
        ),
        AffectedOwner("test:span-lowering", "fixed-array/span semantics may have changed"),
    ),
    (
        re.compile(
            r"^src/reflaxe/c/lowering/(?:CBodyEnum|CGenericSpecialization)\.hx"
        ),
        AffectedOwner(
            "test:generic-specialization",
            "generic function or enum specialization ownership changed",
        ),
    ),
    (
        re.compile(
            r"^examples/caxecraft/(?:"
            r"content-refresh(?:-test)?\.hxml"
            r"|src/caxecraft/content/(?:ContentJsonWriter|ContentPackageRefresh|ContentReceipt|RuntimeContentReceiptWriter)\.hx"
            r"|src/caxecraft/tools/(?:ContentRefreshMain|UiCatalogUse|UiTextUse|UiTextUseMain)\.hx"
            r"|src/caxecraft/localization/(?:RuntimeUiCatalog|UiTypes)\.hx"
            r"|locales/ui\.json"
            r"|scenarios/starters/[^/]+\.caxemap"
            r"|test/caxecraft/qa/(?:ContentPackageRefreshProbe|UiTextUseProbe)\.hx"
            r")$"
        ),
        AffectedOwner(
            "test:caxecraft-content-refresh",
            "content canonicalization, text limits, or the package receipt dependency graph changed",
        ),
    ),
    (
        re.compile(
            r"^examples/caxecraft/(?:"
            r"package-manifest(?:-c)?\.hxml"
            r"|src/caxecraft/content/(?:ContentJson|ContentPackageManifest|ContentPackageModel|ContentPackagePath)\.hx"
            r"|test/caxecraft/qa/ContentPackageManifestProbe\.hx"
            r"|test/native/content_package_manifest_harness\.c"
            r"|caxecraft\.package\.json"
            r")$"
        ),
        AffectedOwner(
            "test:caxecraft-package-manifest",
            "semantic package roles, receipts, or bounded decoding changed",
        ),
    ),
    (
        re.compile(
            r"^examples/caxecraft/(?:"
            r"sound(?:-c)?\.hxml"
            r"|src/caxecraft/audio/[^/]+\.hx"
            r"|test/caxecraft/qa/SoundProbe\.hx"
            r"|test/native/sound_harness\.c"
            r"|tools/CaxecraftSounds\.hx"
            r"|assets/sounds/.+"
            r")$"
        ),
        AffectedOwner(
            "test:caxecraft-sound",
            "sound rules, recipes, or generated sound files changed",
        ),
    ),
    (
        re.compile(
            r"^examples/caxecraft/(?:"
            r"package-zip-source(?:-c)?\.hxml"
            r"|src/caxecraft/content/(?:ContentPackageManifest|ContentPackageModel|ContentPackagePath|ContentPackageZipSource)\.hx"
            r"|test/caxecraft/qa/ContentPackageZipSourceProbe\.hx"
            r"|test/native/content_package_zip_source_harness\.c"
            r"|test/fixtures/package-zip/[^/]+\.zip"
            r")$"
        ),
        AffectedOwner(
            "test:caxecraft-package-zip-source",
            "bounded stored-ZIP parsing or its frozen compatibility fixtures changed",
        ),
    ),
    (
        re.compile(
            r"^examples/caxecraft/(?:"
            r"package-zip-export(?:-c)?\.hxml"
            r"|src/caxecraft/content/(?:ContentJson|ContentPackageAssetClosure|ContentPackageManifest|ContentPackageModel|ContentPackagePath|ContentPackageZipExport|ContentPackageZipSource)\.hx"
            r"|test/caxecraft/qa/ContentPackageZipExportProbe\.hx"
            r"|test/native/content_package_zip_export_harness\.c"
            r"|caxecraft\.package\.json"
            r"|assets/(?:manifest\.json|sounds/.+|.+\.png)"
            r")$"
        ),
        AffectedOwner(
            "test:caxecraft-package-zip-export",
            "complete package closure, deterministic ZIP bytes, or isolated handoff changed",
        ),
    ),
    (
        re.compile(
            r"^examples/caxecraft/(?:"
            r"content-json(?:-c)?\.hxml"
            r"|src/caxecraft/(?:content/ContentJson|text/Utf8Decoder)\.hx"
            r"|test/caxecraft/qa/ContentJsonProbe\.hx"
            r"|test/native/content_json_harness\.c"
            r")$"
        ),
        AffectedOwner(
            "test:caxecraft-content-json",
            "bounded content JSON semantics or its shared byte decoder changed",
        ),
    ),
    (
        re.compile(
            r"^examples/caxecraft/(?:"
            r"runtime-schemas(?:-c)?\.hxml"
            r"|src/caxecraft/(?:content/(?:ContentJson|RuntimeAssetInventory|RuntimeContentPack|RuntimeSchema)|text/Utf8Decoder|localization/RuntimeUiCatalog)\.hx"
            r"|test/caxecraft/qa/RuntimeSchemasProbe\.hx"
            r"|test/native/runtime_schemas_harness\.c"
            r"|packs/caxecraft/base/content\.json"
            r"|locales/ui\.json"
            r")$"
        ),
        AffectedOwner(
            "test:caxecraft-runtime-schemas",
            "runtime content or UI schema semantics and their JSON dependencies changed",
        ),
    ),
    (
        re.compile(
            r"^examples/caxecraft/(?:"
            r"runtime-content-generation(?:-c)?\.hxml"
            r"|src/caxecraft/content/(?:ActiveRuntimeContent|RuntimeContentDigest|RuntimeContentGeneration|RuntimeLevelLoader)\.hx"
            r"|test/caxecraft/qa/RuntimeContentGenerationProbe\.hx"
            r"|test/native/runtime_content_generation_harness\.c"
            r"|packs/caxecraft/base/runtime-content\.json"
            r"|packs/caxecraft/base/content\.json"
            r"|locales/ui\.json"
            r"|scenarios/first-playable/map\.caxemap"
            r")$"
        ),
        AffectedOwner(
            "test:caxecraft-runtime-content-generation",
            "atomic package receipt, digest, decoding, or generation semantics changed",
        ),
    ),
    (
        re.compile(
            r"^examples/caxecraft/(?:"
            r"runtime-piloscript(?:-c)?\.hxml"
            r"|src/caxecraft/pilot/RuntimePilotScript\.hx"
            r"|test/caxecraft/qa/RuntimePilotScriptProbe\.hx"
            r"|test/native/runtime_piloscript_harness\.c"
            r"|pilots/[^/]+\.piloscript"
            r")$"
        ),
        AffectedOwner(
            "test:caxecraft-runtime-piloscript",
            "runtime Piloscript syntax, bounds, actions, or semantic observations changed",
        ),
    ),
    (
        re.compile(
            r"^examples/caxecraft/(?:"
            r"campaign-runtime(?:-c)?\.hxml"
            r"|src/caxecraft/app/ActivePlayableLevel\.hx"
            r"|src/caxecraft/content/(?:CampaignManifest|CampaignRuntime|RuntimeSchema|RuntimeLevelLoader|ActiveContent)\.hx"
            r"|test/caxecraft/qa/CampaignRuntimeProbe\.hx"
            r"|test/native/campaign_runtime_harness\.c"
            r"|campaigns/first-adventure/campaign\.json"
            r"|scenarios/first-adventure/western-falls\.caxemap"
            r"|scenarios/first-playable/map\.caxemap"
            r")$"
        ),
        AffectedOwner(
            "test:caxecraft-campaign-runtime",
            "campaign schema, level selection, or atomic transition behavior changed",
        ),
    ),
    (
        re.compile(
            r"^examples/caxecraft/(?:"
            r"runtime-content-publication\.hxml"
            r"|src/caxecraft/content/ActiveRuntimeContent\.hx"
            r"|test/caxecraft/qa/RuntimeContentPublicationProbe\.hx"
            r")$"
        ),
        AffectedOwner(
            "test:caxecraft-runtime-content-publication",
            "complete runtime generation publication semantics changed",
        ),
    ),
    (
        FOCUSED_CONTENT_FIXTURE_PATH,
        AffectedOwner(
            "test:caxecraft-actor-composition",
            "the shared focused actor mechanics oracle changed",
        ),
    ),
    (
        FOCUSED_CONTENT_FIXTURE_PATH,
        AffectedOwner(
            "test:caxecraft-resolved-level-plan",
            "the shared focused level-resolution oracle changed",
        ),
    ),
    (
        FOCUSED_CONTENT_FIXTURE_PATH,
        AffectedOwner(
            "test:caxecraft-content-generation",
            "the shared focused content-generation oracle changed",
        ),
    ),
    (
        FOCUSED_CONTENT_FIXTURE_PATH,
        AffectedOwner(
            "test:caxecraft-runtime-level-loader",
            "the shared focused runtime-level oracle changed",
        ),
    ),
    (
        FOCUSED_CONTENT_FIXTURE_PATH,
        AffectedOwner(
            "test:caxecraft-session",
            "the shared focused session profile oracle changed",
        ),
    ),
    (
        FOCUSED_CONTENT_FIXTURE_PATH,
        AffectedOwner(
            "test:caxecraft-gameplay",
            "the shared focused gameplay profile oracle changed",
        ),
    ),
    (
        re.compile(
            r"^(?:examples/caxecraft/(?!"
            r"(?:(?:profile_(?:compiler|incremental_edit)|host_(?:cpu|load))\.py"
            r"|content-json(?:-c)?\.hxml"
            r"|src/caxecraft/content/ContentJson\.hx"
            r"|test/caxecraft/qa/ContentJsonProbe\.hx"
            r"|test/native/content_json_harness\.c"
            r"|package-(?:manifest|zip-source|zip-export)(?:-c)?\.hxml"
            r"|src/caxecraft/content/(?:ContentPackageAssetClosure|ContentPackageManifest|ContentPackageModel|ContentPackagePath|ContentPackageZipExport|ContentPackageZipSource)\.hx"
            r"|test/caxecraft/qa/ContentPackage(?:Manifest|ZipSource|ZipExport)Probe\.hx"
            r"|test/native/content_package_(?:manifest|zip_source|zip_export)_harness\.c"
            r"|test/fixtures/package-zip/[^/]+\.zip"
            r"|caxecraft\.package\.json"
            r"|assets/(?:manifest\.json|sounds/.+|.+\.png)"
            r"|runtime-schemas(?:-c)?\.hxml"
            r"|src/caxecraft/(?:content/(?:RuntimeAssetInventory|RuntimeContentPack|RuntimeSchema)|localization/RuntimeUiCatalog)\.hx"
            r"|test/caxecraft/qa/RuntimeSchemasProbe\.hx"
            r"|test/native/runtime_schemas_harness\.c"
            r"|runtime-content-generation(?:-c)?\.hxml"
            r"|src/caxecraft/content/(?:RuntimeContentDigest|RuntimeContentGeneration)\.hx"
            r"|test/caxecraft/qa/RuntimeContentGenerationProbe\.hx"
            r"|test/native/runtime_content_generation_harness\.c"
            r"|packs/caxecraft/base/runtime-content\.json"
            r"|runtime-piloscript(?:-c)?\.hxml"
            r"|src/caxecraft/pilot/RuntimePilotScript\.hx"
            r"|test/caxecraft/qa/RuntimePilotScriptProbe\.hx"
            r"|test/native/runtime_piloscript_harness\.c"
            r"|pilots/[^/]+\.piloscript"
            r"|campaign-runtime(?:-c)?\.hxml"
            r"|src/caxecraft/content/(?:CampaignManifest|CampaignRuntime)\.hx"
            r"|test/caxecraft/qa/CampaignRuntimeProbe\.hx"
            r"|test/native/campaign_runtime_harness\.c"
            r"|campaigns/first-adventure/campaign\.json"
            r"|scenarios/first-adventure/western-falls\.caxemap"
            r"|runtime-content-publication\.hxml"
            r"|src/caxecraft/content/ActiveRuntimeContent\.hx"
            r"|test/caxecraft/qa/RuntimeContentPublicationProbe\.hx"
            r")$"
            r")|docs/caxecraft-)"
        ),
        AffectedOwner("test:caxecraft-domain", "the flagship compiler/product path changed"),
    ),
    (
        re.compile(
            r"^(?:docs/raygui-hx\.md"
            r"|docs/specs/raygui-core-(?:binding-lock|selection)(?:\.schema)?\.json"
            r"|scripts/raygui/"
            r"|src/raygui/"
            r"|test/raygui_binding/)"
        ),
        AffectedOwner(
            "test:raygui-binding",
            "the generated raw binding or typed Raygui surface changed",
        ),
    ),
    (
        re.compile(r"^examples/hello/"),
        AffectedOwner(
            "test:hello",
            "the generated hello product example or its exact expectation changed",
        ),
    ),
    (
        re.compile(
            r"^(?:docs/test-performance\.md"
            r"|package(?:-lock)?\.json"
            r"|scripts/ci/(?:check_ci_policy|run_local_gate|select_pre_commit_route)\.py"
            r"|test/governance/test_(?:local_gate_evidence|toolchain_shard)\.py)"
        ),
        AffectedOwner(
            "test:governance",
            "test selection, local-loop policy, or its fail-closed guard changed",
        ),
    ),
)


def select_route(paths: Iterable[str]) -> str:
    """Return the one route required by the complete staged path set."""
    saw_affected = False
    for raw_path in paths:
        path = raw_path.strip()
        if not path:
            continue
        if KNOWN_AFFECTED_PATH.match(path):
            saw_affected = True
            continue
        if UNKNOWN_CROSS_CUTTING_PATH.match(path):
            # Unknown central paths still run the conservative base owners.
            # The pull-request matrix, rather than a developer's commit hook,
            # owns the complete exhaustive replay.
            saw_affected = True
    return AFFECTED if saw_affected else FOCUSED


def select_affected_owners(paths: Iterable[str]) -> tuple[AffectedOwner, ...]:
    """Return deterministic deduplicated owners for a known affected change."""
    normalized = tuple(path.strip() for path in paths if path.strip())
    if select_route(normalized) != AFFECTED:
        raise ValueError("affected owners require the affected pre-commit route")
    owners = list(AFFECTED_BASE_OWNERS)
    selected_scripts = {owner.script for owner in owners}
    for pattern, owner in AFFECTED_OWNER_RULES:
        if any(pattern.match(path) for path in normalized):
            if owner.script not in selected_scripts:
                owners.append(owner)
                selected_scripts.add(owner.script)
    return tuple(owners)


def select_smoke_owners(paths: Iterable[str]) -> tuple[AffectedOwner, ...]:
    """Return the fixed bounded owners that every central local change runs."""
    normalized = tuple(path.strip() for path in paths if path.strip())
    if select_route(normalized) != AFFECTED:
        raise ValueError("smoke owners require the affected pre-commit route")
    return AFFECTED_BASE_OWNERS


def select_task_owners(paths: Iterable[str]) -> tuple[AffectedOwner, ...]:
    """Return focused owners for both narrow and conservative routes."""
    normalized = tuple(path.strip() for path in paths if path.strip())
    owners: list[AffectedOwner] = []
    selected_scripts: set[str] = set()
    paths_with_explicit_owners: set[str] = set()
    for pattern, owner in AFFECTED_OWNER_RULES:
        matched_paths = tuple(path for path in normalized if pattern.match(path))
        if not matched_paths:
            continue
        paths_with_explicit_owners.update(matched_paths)
        if owner.script not in selected_scripts:
            owners.append(owner)
            selected_scripts.add(owner.script)

    # A test fixture should name its own package-script owner even when it uses
    # the narrow route. Deriving these prefixes from package.json avoids a
    # second hand-maintained test-directory catalog. More specific exceptional
    # paths, such as incremental typed-AST fixtures, are handled above.
    package_scripts = json.loads(PACKAGE_JSON.read_text(encoding="utf-8"))["scripts"]
    runner_owners: dict[str, tuple[str, bool]] = {}
    for script, command in package_scripts.items():
        if not script.startswith("test:"):
            continue
        match = re.match(r"^python3 (test/\S+)", command)
        if match is None:
            continue
        runner = match.group(1)
        prefix = runner.rsplit("/", 1)[0] + "/"
        unqualified = command == f"python3 {runner}"
        candidate = (script, unqualified)
        current = runner_owners.get(prefix)
        if current is None:
            runner_owners[prefix] = candidate
            continue
        if (unqualified and not current[1]) or (
            unqualified == current[1] and script < current[0]
        ):
            runner_owners[prefix] = candidate

    for path in normalized:
        # An explicitly routed fixture can stay with its narrow special mode,
        # but edits to the shared runner itself must also run the unqualified
        # package command. For example, typed_ast/run.py owns both the normal
        # suite and its incremental-backend mode.
        if path in paths_with_explicit_owners and not path.endswith("/run.py"):
            continue
        matching_prefixes = tuple(
            prefix for prefix in runner_owners if path.startswith(prefix)
        )
        if not matching_prefixes:
            continue
        prefix = max(matching_prefixes, key=len)
        script = runner_owners[prefix][0]
        if script not in selected_scripts:
            owners.append(
                AffectedOwner(
                    script,
                    "the changed focused-test directory is owned by this package script",
                )
            )
            selected_scripts.add(script)
    return tuple(owners)


def load_surface_ownership() -> tuple[
    dict[str, tuple[str, ...]], dict[str, tuple[str, ...]], frozenset[str]
]:
    """Load semantic-owner and R3 mappings from the checked scorecard authority."""
    scorecards = json.loads(SURFACE_SCORECARDS_JSON.read_text(encoding="utf-8"))
    package_scripts = json.loads(PACKAGE_JSON.read_text(encoding="utf-8"))["scripts"]
    owner_surfaces: dict[str, list[str]] = {}
    extended_by_surface: dict[str, tuple[str, ...]] = {}
    for surface in scorecards["surfaces"]:
        surface_id = surface["id"]
        for field in (
            "focusedOwners",
            "verticalOwners",
            "systemOwners",
            "affectedExtendedOwners",
        ):
            for script in surface[field]:
                if script not in package_scripts:
                    continue
                owner_surfaces.setdefault(script, []).append(surface_id)
        extended_by_surface[surface_id] = tuple(surface["affectedExtendedOwners"])
    return (
        {
            script: tuple(dict.fromkeys(surfaces))
            for script, surfaces in owner_surfaces.items()
        },
        extended_by_surface,
        frozenset(scorecards["policyOnlyOwners"]),
    )


def product_surfaces_for_script(script: str) -> tuple[str, ...]:
    """Return only scorecard-declared claims for one semantic test owner."""
    owner_surfaces, _, _ = load_surface_ownership()
    return owner_surfaces.get(script, ())


def build_test_plan(paths: Iterable[str]) -> dict[str, Any]:
    """Describe local and hosted evidence without executing any test."""
    normalized = tuple(path.strip() for path in paths if path.strip())
    route = select_route(normalized)
    task_owners = select_task_owners(normalized)
    owner_surfaces, extended_by_surface, policy_only_scripts = load_surface_ownership()
    selected_surfaces = tuple(
        sorted(
            {
                surface
                for owner in task_owners
                for surface in owner_surfaces.get(owner.script, ())
            }
        )
    )
    selected_extended: dict[str, set[str]] = {}
    for surface in selected_surfaces:
        for script in extended_by_surface[surface]:
            selected_extended.setdefault(script, set()).add(surface)
    unmapped_scripts = sorted(
        {
            owner.script
            for owner in task_owners
            if owner.script not in policy_only_scripts
            and not owner_surfaces.get(owner.script)
        }
    )
    full_backstop_reasons: list[str] = []
    if normalized and not task_owners:
        full_backstop_reasons.append("no semantic task owner was inferred")
    if unmapped_scripts:
        full_backstop_reasons.append(
            "task owners lack scorecard mapping: " + ", ".join(unmapped_scripts)
        )
    local_smoke = (
        (
            AffectedOwner(
                "test:governance",
                "test policy, selection, provenance, and repository wiring agree",
            ),
            *AFFECTED_BASE_OWNERS,
        )
        if route == AFFECTED
        else ()
    )
    return {
        "schemaVersion": PLAN_SCHEMA_VERSION,
        "route": route,
        "changedPaths": list(normalized),
        "taskOwners": [
            {
                "script": owner.script,
                "reason": owner.reason,
                "productSurfaces": list(owner_surfaces.get(owner.script, ())),
                "localCommand": (
                    f"npm run --silent test:local-gate -- {owner.script}"
                    if owner.script in LOCALLY_REUSABLE_SCRIPTS
                    else f"npm run {owner.script}"
                ),
            }
            for owner in task_owners
        ],
        "taskOwnerSelection": (
            "mapped"
            if task_owners
            else "required-from-owning-issue-or-nearest-package-script"
        ),
        "localCommitSmoke": [
            {
                "script": owner.script,
                "reason": owner.reason,
                "productSurfaces": list(owner_surfaces.get(owner.script, ())),
                "localCommand": (
                    f"npm run --silent test:local-gate -- --hook {owner.script}"
                    if owner.script in LOCALLY_REUSABLE_SCRIPTS
                    else f"npm run {owner.script}"
                ),
            }
            for owner in local_smoke
        ],
        "hostedRequired": {
            "check": HOSTED_REQUIRED_CHECK,
            "scope": (
                "four complete toolchain shards plus independent native, build, "
                "platform, provenance, and security jobs"
            ),
        },
        "affectedExtended": {
            "status": (
                "observation-only-selected"
                if selected_surfaces
                else "no-claim-bearing-surface"
            ),
            "productSurfaces": list(selected_surfaces),
            "owners": [
                {
                    "script": script,
                    "command": f"npm run {script}",
                    "productSurfaces": sorted(surfaces),
                }
                for script, surfaces in selected_extended.items()
            ],
            "scope": (
                "secondary compilers, sanitizers, platform profiles, and downstream "
                "owners selected directly from the affected scorecards; selection "
                "remains observation-only while R2 stays exhaustive"
            ),
        },
        "fullBackstop": {
            "localCommand": "npm run test:toolchain:parallel -- --with-native",
            "hostedCheck": HOSTED_REQUIRED_CHECK,
            "scope": "complete cold active suite plus native backstop and selector-miss audit",
            "required": bool(full_backstop_reasons),
            "reasons": full_backstop_reasons,
        },
        "releaseQualification": {
            "status": "unimplemented-not-a-pass",
            "command": None,
            "owners": ["E10.T07", "E10.T08", "E10.T11", "E10.T12"],
        },
        "coldSnapshotAudit": {
            "schedule": "path-triggered, weekly, or explicit dispatch",
            "script": "snapshots:check",
        },
        "officialHaxeQualification": {
            "status": "readiness-only-not-a-pass",
            "owner": OFFICIAL_HAXE_READINESS_OWNER,
        },
    }


def print_human_plan(plan: dict[str, Any]) -> None:
    """Print the smallest useful agent-facing explanation of a test plan."""
    print(f"route: {plan['route']}")
    print("R0 focused task evidence:")
    task_owners = plan["taskOwners"]
    if task_owners:
        for owner in task_owners:
            print(f"  {owner['localCommand']}  # {owner['reason']}")
    else:
        print(
            "  choose the owning issue's narrow package script; "
            "no changed-path owner is inferred"
        )
    print("R1 local commit smoke:")
    local_smoke = plan["localCommitSmoke"]
    if local_smoke:
        for owner in local_smoke:
            print(f"  {owner['localCommand']}  # {owner['reason']}")
    else:
        print("  use the existing path-specific pre-commit checks")
    print("R2 hosted required evidence:")
    hosted = plan["hostedRequired"]
    print(f"  {hosted['check']}: {hosted['scope']}")
    affected = plan["affectedExtended"]
    affected_surfaces = ", ".join(affected["productSurfaces"]) or "no claim-bearing surface inferred"
    print(f"R3 affected extended: {affected_surfaces}")
    print(f"  {affected['scope']}")
    for owner in affected["owners"]:
        surfaces = ", ".join(owner["productSurfaces"])
        print(f"  {owner['command']}  # {surfaces}")
    full = plan["fullBackstop"]
    requirement = "required" if full["required"] else "available"
    print(f"R4 full/main/nightly backstop ({requirement}): {full['localCommand']}")
    for reason in full["reasons"]:
        print(f"  reason: {reason}")
    cold = plan["coldSnapshotAudit"]
    print(
        "  cold snapshot authority: "
        f"npm run {cold['script']} ({cold['schedule']})"
    )
    release = plan["releaseQualification"]
    print(
        "R5 release qualification: "
        f"{release['status']} (owners {', '.join(release['owners'])})"
    )
    official = plan["officialHaxeQualification"]
    print(
        "official Haxe suite: "
        f"{official['status']} (owner {official['owner']})"
    )


def main(arguments: Iterable[str] | None = None) -> int:
    selected_arguments = tuple(sys.argv[1:] if arguments is None else arguments)
    paths = tuple(sys.stdin)
    if selected_arguments == ("--owners",):
        for owner in select_affected_owners(paths):
            print(f"{owner.script}\t{owner.reason}")
        return 0
    if selected_arguments == ("--smoke-owners",):
        for owner in select_smoke_owners(paths):
            print(f"{owner.script}\t{owner.reason}")
        return 0
    if selected_arguments == ("--plan",):
        print_human_plan(build_test_plan(paths))
        return 0
    if selected_arguments in (("--plan", "--json"), ("--json", "--plan")):
        print(
            json.dumps(
                build_test_plan(paths),
                ensure_ascii=True,
                indent=2,
                sort_keys=True,
            )
        )
        return 0
    if selected_arguments:
        raise SystemExit(
            "usage: select_pre_commit_route.py "
            "[--owners|--smoke-owners|--plan [--json]]"
        )
    print(select_route(paths))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
