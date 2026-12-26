#!/usr/bin/env python3
"""Fail closed when required toolchain and native-smoke wiring drifts."""

from __future__ import annotations

import json
import re
import sys
from pathlib import Path
from typing import Any


ROOT = Path(__file__).resolve().parents[2]
WORKFLOW = ROOT / ".github/workflows/governance.yml"
SNAPSHOT_AUDIT = ROOT / ".github/workflows/snapshot-audit.yml"
PACKAGE = ROOT / "package.json"
AGENT_POLICY = ROOT / "AGENTS.md"
TEST_PERFORMANCE = ROOT / "docs/test-performance.md"
PRE_COMMIT = ROOT / "scripts/hooks/pre-commit"
PRE_PUSH = ROOT / "scripts/hooks/pre-push"
BUILD_ADAPTER_REQUIREMENTS = ROOT / "scripts/ci/build-adapter-requirements.txt"
EXPECTED_BUILD_ADAPTER_REQUIREMENTS = """# Pure-Python Meson wheel used only by the required CI build-adapter proof.
meson==1.11.1 \\
    --hash=sha256:9b3a023657e393dbc5335b95c561337d49b7a458f5541e47ec44f2cc566e0d80
"""
PUBLIC_PREFLIGHT_COMMAND = (
    "npm run format:haxe:check && npm run security:gitleaks && "
    "npm run security:beads-current && npm run test:security-tooling && "
    "npm run test:governance"
)

REQUIRED_GATE_FILES = (
    ".gitignore",
    ".gitleaks.toml",
    ".beads/hooks/pre-commit",
    ".beads/hooks/pre-push",
    "scripts/hooks/install.sh",
    "scripts/hooks/pre-commit",
    "scripts/hooks/pre-push",
    "scripts/beads/export-passive.sh",
    "scripts/beads/push-safe.sh",
    "scripts/lint/hx_format_guard.sh",
    "scripts/lint/local_path_guard_staged.sh",
    "scripts/security/run-gitleaks.sh",
    "scripts/security/run-beads-gitleaks.sh",
    "scripts/ci/install-gitleaks.sh",
    "scripts/ci/check_security_tooling.py",
    "scripts/ci/check_agent_instruction_links.py",
    "scripts/ci/run_local_gate.py",
    "scripts/ci/run_toolchain_shard.py",
    ".github/workflows/snapshot-audit.yml",
    "test/governance/test_local_gate_evidence.py",
    "test/governance/test_toolchain_shard.py",
    "test/governance/test_caxecraft_timing.py",
    "test/governance/test_agent_instruction_links.py",
    "docs/specs/toolchain-timing.schema.json",
    "docs/specs/span-lowering-timing.schema.json",
    "docs/specs/caxecraft-timing.schema.json",
    "docs/test-performance.md",
    "CONTRIBUTING.md",
    "SECURITY.md",
    "scripts/ci/check_governance_policy.py",
    "test/governance/test_governance_policy.py",
    "docs/BEADS_PLAN.md",
    "docs/specs/beads-plan.json",
    "docs/specs/beads-plan.schema.json",
    "scripts/beads/hxc_beads_plan.py",
    "scripts/beads/validate_plan.py",
    "scripts/beads/bootstrap.py",
    "test/governance/test_beads_bootstrap.py",
    "test/governance/test_beads_toolchain.py",
    "docs/beads-toolchain.md",
    "src/reflaxe/c/CDiagnostic.hx",
    "docs/diagnostics.md",
    "docs/specs/diagnostics.json",
    "docs/specs/diagnostics.schema.json",
    "docs/specs/diagnostic-event.schema.json",
    "scripts/ci/check_diagnostic_policy.py",
    "test/diagnostics/DiagnosticGolden.hx",
    "test/diagnostics/README.md",
    "test/diagnostics/diagnostics.hxml",
    "test/diagnostics/run.py",
    "test/governance/test_diagnostic_policy.py",
    "runtime/hxrt/include/hxc_runtime.h",
    "runtime/hxrt/include/hxrt/base.h",
    "runtime/hxrt/include/hxrt/abi.h",
    "runtime/hxrt/include/hxrt/status.h",
    "runtime/hxrt/include/hxrt/status_name.h",
    "runtime/hxrt/include/hxrt/allocator.h",
    "runtime/hxrt/include/hxrt/array.h",
    "runtime/hxrt/include/hxrt/string_map.h",
    "runtime/hxrt/include/hxrt/bytes.h",
    "runtime/hxrt/include/hxrt/bytes_string.h",
    "runtime/hxrt/include/hxrt/io.h",
    "runtime/hxrt/include/hxrt/string.h",
    "runtime/hxrt/include/hxrt/string_decode.h",
    "runtime/hxrt/include/hxrt/string_literal.h",
    "runtime/hxrt/include/hxrt/string_scalar.h",
    "runtime/hxrt/src/abi.c",
    "runtime/hxrt/src/status.c",
    "runtime/hxrt/src/allocator.c",
    "runtime/hxrt/src/array.c",
    "runtime/hxrt/src/string_map.c",
    "runtime/hxrt/src/bytes.c",
    "runtime/hxrt/src/bytes_string.c",
    "runtime/hxrt/src/io.c",
    "runtime/hxrt/src/string.c",
    "runtime/hxrt/src/string_scalar.c",
    "runtime/hxrt/features.json",
    "docs/specs/runtime-features.schema.json",
    "docs/hxrt.md",
    "docs/runtime-feature-planning.md",
    "docs/allocator-abi.md",
    "docs/array-runtime.md",
    "docs/bytes-runtime.md",
    "docs/string-runtime.md",
    "runtime/hxrt/test/allocator_abi.c",
    "runtime/hxrt/test/allocator_contract.c",
    "runtime/hxrt/test/runtime_smoke.c",
    "runtime/hxrt/test/public_header_cpp.cpp",
    "test/abi/allocator-contract/case.json",
    "test/differential/array-runtime/ArrayRuntimeOracle.hx",
    "test/differential/array-runtime/array_runtime.c",
    "test/differential/array-runtime/case.json",
    "test/differential/array-runtime/oracle.hxml",
    "test/differential/array-runtime/run.py",
    "test/differential/dynamic-runtime/case.json",
    "test/differential/dynamic-runtime/fixtures/Main.hx",
    "test/differential/dynamic-runtime/scalar/Main.hx",
    "test/differential/dynamic-runtime/typed/Main.hx",
    "test/differential/dynamic-runtime/run.py",
    "test/runtime/dynamic/case.json",
    "test/runtime/dynamic/run.py",
    "test/differential/int-map/case.json",
    "test/differential/int-map/generated/Main.hx",
    "test/differential/int-map/generated/oracle.hxml",
    "test/differential/int-map/int_map_runtime.c",
    "test/differential/int-map/negative/value_type/Main.hx",
    "test/differential/int-map/run.py",
    "test/differential/string-map/case.json",
    "test/differential/string-map/generated/Main.hx",
    "test/differential/string-map/generated/oracle.hxml",
    "test/differential/string-map/run.py",
    "test/differential/string-map/string_map_runtime.c",
    "test/differential/string-char-at/case.json",
    "test/differential/string-char-at/generated/Main.hx",
    "test/differential/string-char-at/generated/oracle.hxml",
    "test/differential/string-char-at/negative/Main.hx",
    "test/differential/string-char-at/run.py",
    "test/differential/string-null/case.json",
    "test/differential/string-null/generated/Main.hx",
    "test/differential/string-null/generated/oracle.hxml",
    "test/differential/string-null/negative/Main.hx",
    "test/differential/string-null/run.py",
    "test/differential/bytes-runtime/bytes_runtime.c",
    "test/differential/bytes-runtime/case.json",
    "test/differential/bytes-runtime/generated/Main.hx",
    "test/differential/bytes-runtime/generated/oracle.hxml",
    "test/differential/bytes-runtime/return_string/Main.hx",
    "test/differential/bytes-runtime/run.py",
    "test/differential/string-runtime/StringRuntimeOracle.hx",
    "test/differential/string-runtime/case.json",
    "test/differential/string-runtime/oracle.hxml",
    "test/differential/string-runtime/run.py",
    "test/differential/string-runtime/string_runtime.c",
    "test/runtime/runtime-feature-graph/RuntimeFeatureGraphGolden.hx",
    "test/runtime/runtime-feature-graph/case.json",
    "test/runtime/runtime-feature-graph/runtime_feature_graph.hxml",
    "test/runtime/runtime-feature-graph/expected/runtime-feature-plans.json",
    "test/runtime/runtime-feature-graph/alloc_consumer.c",
    "test/runtime/runtime-feature-graph/array_consumer.c",
    "test/runtime/runtime-feature-graph/io_consumer.c",
    "test/runtime/runtime-feature-graph/string_consumer.c",
    "test/runtime/runtime-feature-graph/string_scalar_consumer.c",
    "test/runtime/runtime-feature-graph/run.py",
    "scripts/test/c_fixture_harness.py",
    "test/c_ast/ASTFixtureCompiler.hx",
    "test/c_ast/ASTFixtureCompilerProbe.hx",
    "test/c_ast/CASTFuzzCompiler.hx",
    "test/c_ast/CASTGolden.hx",
    "test/c_ast/ExpressionGolden.hx",
    "test/c_ast/c_ast.hxml",
    "test/c_ast/expression.hxml",
    "test/c_ast/fixture_compiler.hxml",
    "test/c_ast/expected/attributes.c",
    "test/c_ast/expected/declarators.c",
    "test/c_ast/expected/expressions.c",
    "test/c_ast/expected/include/hxc/ast_fixture.h",
    "test/c_ast/expected/src/ast_fixture.c",
    "test/c_ast/expected/src/main.c",
    "test/c_ast/run.py",
    "test/c_ast/run_fuzz.py",
    "test/c_ast/fuzz/README.md",
    "test/c_ast/fuzz/seeds.tsv",
    "test/c_ast/fuzz/dictionary.tsv",
    "test/c_ast/fuzz/regressions/minimizer.json",
    "test/ast/c-ast-roundtrip/case.json",
    "test/declaration_plan/DeclarationPlanGolden.hx",
    "test/declaration_plan/declaration_plan.hxml",
    "test/declaration_plan/expected/plan.json",
    "test/declaration_plan/expected/include/api.h",
    "test/declaration_plan/expected/include/detail/state.h",
    "test/declaration_plan/expected/include/nodes.h",
    "test/declaration_plan/expected/include/types/value.h",
    "test/declaration_plan/support/include/clock_api.h",
    "test/declaration_plan/support/include/project/config.h",
    "test/declaration_plan/smoke.c",
    "test/declaration_plan/run.py",
    "src/reflaxe/c/naming/CSymbolRequest.hx",
    "src/reflaxe/c/naming/CSymbolRegistry.hx",
    "src/reflaxe/c/naming/CSymbolRegistryError.hx",
    "src/reflaxe/c/naming/TypedCNameFinalizer.hx",
    "docs/symbol-naming.md",
    "test/symbol_registry/SymbolRegistryGolden.hx",
    "test/symbol_registry/symbol_registry.hxml",
    "test/symbol_registry/expected/symbol-registry.json",
    "test/symbol_registry/run.py",
    "test/project_emitter/ProjectEmitterGolden.hx",
    "test/project_emitter/ProjectEmitterProbe.hx",
    "test/project_emitter/project_emitter.hxml",
    "src/reflaxe/c/emit/CBuildPlan.hx",
    "src/reflaxe/c/emit/CBuildAdapterEmitter.hx",
    "scripts/ci/build-adapter-requirements.txt",
    "test/project_emitter/expected/hxc.manifest.json",
    "test/project_emitter/expected/cmake/CMakeLists.txt",
    "test/project_emitter/expected/meson.build",
    "test/project_emitter/expected/hxc.runtime-plan.json",
    "test/project_emitter/expected/hxc.abi.json",
    "test/project_emitter/expected/hxc.symbols.json",
    "test/project_emitter/expected/include/hxc/emitter_fixture.h",
    "test/project_emitter/expected/src/emitter_fixture.c",
    "test/project_emitter/expected/src/hxc_boot.c",
    "test/project_emitter/run.py",
    "src/reflaxe/c/CEnvironment.hx",
    "src/reflaxe/c/CRuntimeDiagnostics.hx",
    "src/reflaxe/c/CRuntimePolicy.hx",
    "src/reflaxe/c/runtime/RuntimeAbiContract.hx",
    "src/reflaxe/c/runtime/RuntimeFeatureModel.hx",
    "src/reflaxe/c/runtime/RuntimeFeatureError.hx",
    "src/reflaxe/c/runtime/RuntimeFeatureCatalog.hx",
    "src/reflaxe/c/runtime/RuntimeFeatureRegistry.hx",
    "src/reflaxe/c/runtime/RuntimeFeaturePlanner.hx",
    "src/reflaxe/c/runtime/RuntimeFeaturePackager.hx",
    "docs/runtime-feature-planning.md",
    "test/hxc_ir/HxcIRGolden.hx",
    "src/reflaxe/c/ir/HxcJsonString.hx",
    "src/reflaxe/c/ir/HxcUtf8.hx",
    "test/hxc_ir/hxc_ir.hxml",
    "test/hxc_ir/oracle.hxml",
    "test/hxc_ir/fixtures/SideEffectSupport.hx",
    "test/hxc_ir/fixtures/SideEffects.hx",
    "test/hxc_ir/fixtures/IRCoverage.hx",
    "test/hxc_ir/expected/semantic.hxcir",
    "test/hxc_ir/expected/coverage.hxcir",
    "test/hxc_ir/expected/diagnostics.json",
    "test/hxc_ir/run.py",
    "src/reflaxe/c/semantics/CPrimitiveTypes.hx",
    "src/reflaxe/c/semantics/CPrimitiveSemantics.hx",
    "src/reflaxe/c/semantics/CPrimitiveTypeMapper.hx",
    "src/reflaxe/c/semantics/CPrimitiveContract.hx",
    "docs/adr/0008-primitive-representations-and-conversions.md",
    "docs/primitive-semantics.md",
    "docs/specs/primitive-semantics.schema.json",
    "docs/specs/primitive-semantics.json",
    "test/primitive_semantics/PrimitiveFixture.hx",
    "test/primitive_semantics/PrimitiveSemanticsGolden.hx",
    "test/primitive_semantics/PrimitiveTypeProbe.hx",
    "test/primitive_semantics/native_contract.c",
    "test/primitive_semantics/primitive_semantics.hxml",
    "test/primitive_semantics/run.py",
    "test/positive/primitive-semantics/case.json",
    "test/snapshot/primitive-semantics/case.json",
    "docs/stdlib-ledger.md",
    "docs/specs/stdlib-ledger.schema.json",
    "docs/specs/stdlib-ledger.json",
    "docs/specs/stdlib-ledger.csv",
    "test/stdlib_ledger/StdlibLedgerFixture.hx",
    "test/stdlib_ledger/StdlibSurfaceProbe.hx",
    "test/stdlib_ledger/stdlibprobe/Init.hx",
    "test/stdlib_ledger/run.py",
    "test/positive/stdlib-ledger/case.json",
    "test/negative/stdlib-ledger/case.json",
    "test/snapshot/stdlib-ledger/case.json",
    "src/reflaxe/c/lowering/CBodyEmissionError.hx",
    "src/reflaxe/c/lowering/CBodyAggregate.hx",
    "src/reflaxe/c/lowering/CBodyEmitter.hx",
    "src/reflaxe/c/lowering/CBodyLowering.hx",
    "src/reflaxe/c/lowering/CBodyLoweringError.hx",
    "src/reflaxe/c/lowering/CBodyRuntimeNames.hx",
    "src/reflaxe/c/lowering/CPrimitiveHelperEmitter.hx",
    "src/reflaxe/c/lowering/HaxeSourceSpan.hx",
    "docs/body-lowering.md",
    "test/body_lowering/BodyLoweringProbe.hx",
    "test/body_lowering/body_lowering.hxml",
    "test/body_lowering/fixtures/positive/BodyFixture.hx",
    "test/body_lowering/fixtures/unsupported/Main.hx",
    "test/body_lowering/expected/body.c",
    "test/body_lowering/expected/body-lines.c",
    "test/body_lowering/expected/body.hxcir",
    "test/body_lowering/expected/symbols.json",
    "test/body_lowering/run.py",
    "test/positive/body-lowering/case.json",
    "test/negative/body-lowering/case.json",
    "test/snapshot/body-lowering/case.json",
    "test/runtime/body-lowering/case.json",
    "src/reflaxe/c/emit/CStaticFunctionProjectEmitter.hx",
    "src/reflaxe/c/emit/CProjectLayout.hx",
    "src/reflaxe/c/lowering/CStaticFunctionGraph.hx",
    "docs/function-lowering.md",
    "test/function_lowering/FunctionLoweringProbe.hx",
    "test/function_lowering/function_lowering.hxml",
    "test/function_lowering/fixtures/positive/FunctionFixture.hx",
    "test/function_lowering/fixtures/default/Main.hx",
    "test/function_lowering/fixtures/optional/Main.hx",
    "test/function_lowering/fixtures/rest/Main.hx",
    "test/function_lowering/fixtures/split_recursive/RecursiveFixture.hx",
    "test/function_lowering/native/recursive_split_entry.h",
    "test/function_lowering/native/recursive_split_harness.c",
    "test/function_lowering/expected/functions.h",
    "test/function_lowering/expected/functions.hxcir",
    "test/function_lowering/expected/nonreturn_0000.c",
    "test/function_lowering/expected/nonreturn_0001.c",
    "test/function_lowering/expected/nonreturn_0002.c",
    "test/function_lowering/expected/program.c",
    "test/function_lowering/expected/symbols.json",
    "test/function_lowering/run.py",
    "test/positive/function-lowering/case.json",
    "test/negative/function-lowering/case.json",
    "test/snapshot/function-lowering/case.json",
    "test/runtime/function-lowering/case.json",
    "docs/aggregate-lowering.md",
    "test/aggregate_lowering/AggregateLoweringProbe.hx",
    "test/aggregate_lowering/aggregate_lowering.hxml",
    "test/aggregate_lowering/fixtures/positive/AggregateFixture.hx",
    "test/aggregate_lowering/fixtures/mutation/Main.hx",
    "test/aggregate_lowering/fixtures/identity_equality/Main.hx",
    "test/aggregate_lowering/fixtures/dynamic/Main.hx",
    "test/aggregate_lowering/fixtures/void_field/Main.hx",
    "test/aggregate_lowering/native/layout_consumer.c",
    "test/aggregate_lowering/native/layout_consumer.cpp",
    "test/aggregate_lowering/native/layout_provider.c",
    "test/aggregate_lowering/expected/aggregates.hxcir",
    "test/aggregate_lowering/expected/aggregates.json",
    "test/aggregate_lowering/expected/program.h",
    "test/aggregate_lowering/expected/program.c",
    "test/aggregate_lowering/expected/symbols.json",
    "test/aggregate_lowering/run.py",
    "test/positive/aggregate-lowering/case.json",
    "test/negative/aggregate-lowering/case.json",
    "test/snapshot/aggregate-lowering/case.json",
    "test/runtime/aggregate-lowering/case.json",
    "test/typed_c/fixtures/metal_packed_struct/Main.hx",
    "src/reflaxe/c/lowering/CBodyClass.hx",
    "docs/class-layout.md",
    "test/class_layout/ClassLayoutProbe.hx",
    "test/class_layout/class_layout.hxml",
    "test/class_layout/fixtures/positive/ClassLayoutFixture.hx",
    "test/class_layout/fixtures/interface/Main.hx",
    "test/class_layout/fixtures/generic/Main.hx",
    "test/class_layout/fixtures/downcast/Main.hx",
    "test/class_layout/native/behavior_consumer.c",
    "test/class_layout/native/layout_consumer.cpp",
    "test/class_layout/native/layout_provider.c",
    "test/class_layout/expected/classes.hxcir",
    "test/class_layout/expected/classes.json",
    "test/class_layout/expected/functions.json",
    "test/class_layout/expected/program.h",
    "test/class_layout/expected/program.c",
    "test/class_layout/expected/symbols.json",
    "test/class_layout/run.py",
    "test/positive/class-layout/case.json",
    "test/negative/class-layout/case.json",
    "test/snapshot/class-layout/case.json",
    "test/runtime/class-layout/case.json",
    "src/reflaxe/c/lowering/CBodyConstructor.hx",
    "docs/constructor-lowering.md",
    "test/constructor_lowering/fixtures/positive/Main.hx",
    "test/constructor_lowering/fixtures/minimal/Main.hx",
    "test/constructor_lowering/fixtures/oracle/Main.hx",
    "test/constructor_lowering/fixtures/default_runtime/Main.hx",
    "test/constructor_lowering/fixtures/failure_runtime/Main.hx",
    "test/constructor_lowering/fixtures/conditional/Main.hx",
    "test/constructor_lowering/fixtures/cycle/Main.hx",
    "test/constructor_lowering/fixtures/borrowed_alias/Main.hx",
    "test/constructor_lowering/fixtures/borrowed_constructor/Main.hx",
    "test/constructor_lowering/fixtures/borrowed_forward/Main.hx",
    "test/constructor_lowering/fixtures/escape_alias/Main.hx",
    "test/constructor_lowering/fixtures/factory_return/Main.hx",
    "test/constructor_lowering/fixtures/generic/Main.hx",
    "test/constructor_lowering/fixtures/native_layout/Main.hx",
    "test/constructor_lowering/fixtures/owned_fallible/Main.hx",
    "test/constructor_lowering/fixtures/owned_mutable/Main.hx",
    "test/constructor_lowering/native/constructor_header_cpp.cpp",
    "test/constructor_lowering/native/factory_return_header_cpp.cpp",
    "test/constructor_lowering/expected/constructors.hxcir",
    "test/constructor_lowering/expected/constructors.json",
    "test/constructor_lowering/expected/program.h",
    "test/constructor_lowering/expected/program.c",
    "test/constructor_lowering/expected/symbols.json",
    "test/constructor_lowering/run.py",
    "test/positive/constructor-lowering/case.json",
    "test/negative/constructor-lowering/case.json",
    "test/snapshot/constructor-lowering/case.json",
    "test/runtime/constructor-lowering/case.json",
    "src/reflaxe/c/lowering/CBodyDispatch.hx",
    "src/reflaxe/c/lowering/CDispatchReport.hx",
    "docs/virtual-dispatch.md",
    "docs/specs/dispatch-report.schema.json",
    "test/virtual_dispatch/fixtures/positive/BaseWorker.hx",
    "test/virtual_dispatch/fixtures/positive/MiddleWorker.hx",
    "test/virtual_dispatch/fixtures/positive/LeafWorker.hx",
    "test/virtual_dispatch/fixtures/positive/FinalWorker.hx",
    "test/virtual_dispatch/fixtures/positive/Main.hx",
    "test/virtual_dispatch/fixtures/positive/build.hxml",
    "test/virtual_dispatch/fixtures/contravariant_argument/Main.hx",
    "test/virtual_dispatch/fixtures/contravariant_argument/build.hxml",
    "test/virtual_dispatch/fixtures/covariant_interface_return/Main.hx",
    "test/virtual_dispatch/fixtures/covariant_interface_return/build.hxml",
    "test/virtual_dispatch/native/dispatch_header_cpp.cpp",
    "test/virtual_dispatch/expected/dispatch.hxcir",
    "test/virtual_dispatch/expected/hxc.dispatch.json",
    "test/virtual_dispatch/expected/program.h",
    "test/virtual_dispatch/expected/program.c",
    "test/virtual_dispatch/expected/symbols.json",
    "test/virtual_dispatch/run.py",
    "test/positive/virtual-dispatch/case.json",
    "test/negative/virtual-dispatch/case.json",
    "test/snapshot/virtual-dispatch/case.json",
    "test/runtime/virtual-dispatch/case.json",
    "src/reflaxe/c/lowering/CBodyEnum.hx",
    "docs/enum-lowering.md",
    "test/enum_lowering/EnumLoweringProbe.hx",
    "test/enum_lowering/enum_lowering.hxml",
    "test/enum_lowering/fixtures/positive/EnumFixture.hx",
    "test/enum_lowering/fixtures/recursive_escape/Main.hx",
    "test/enum_lowering/fixtures/recursive_return/Main.hx",
    "test/enum_lowering/fixtures/reference_payload/Main.hx",
    "test/enum_lowering/fixtures/aggregate_payload/Main.hx",
    "test/enum_lowering/fixtures/nonexhaustive/Main.hx",
    "test/enum_lowering/native/layout_consumer.c",
    "test/enum_lowering/native/layout_consumer.cpp",
    "test/enum_lowering/native/layout_provider.c",
    "test/enum_lowering/expected/enums.hxcir",
    "test/enum_lowering/expected/enums.json",
    "test/enum_lowering/expected/program.h",
    "test/enum_lowering/expected/program.c",
    "test/enum_lowering/expected/symbols.json",
    "test/enum_lowering/run.py",
    "test/positive/enum-lowering/case.json",
    "test/negative/enum-lowering/case.json",
    "test/snapshot/enum-lowering/case.json",
    "test/runtime/enum-lowering/case.json",
    "src/reflaxe/c/lowering/CGenericSpecialization.hx",
    "src/reflaxe/c/lowering/CGenericSpecializationContract.hx",
    "src/reflaxe/c/lowering/CGenericSpecializationReport.hx",
    "docs/generic-specialization.md",
    "docs/specs/generic-specialization-report.schema.json",
    "test/generic_specialization/fixtures/positive/Main.hx",
    "test/generic_specialization/fixtures/positive/build.hxml",
    "test/generic_specialization/fixtures/plain/Main.hx",
    "test/generic_specialization/fixtures/plain/build.hxml",
    "test/generic_specialization/fixtures/dynamic/Main.hx",
    "test/generic_specialization/fixtures/dynamic/build.hxml",
    "test/generic_specialization/fixtures/open/Main.hx",
    "test/generic_specialization/fixtures/open/build.hxml",
    "test/generic_specialization/fixtures/budget/Main.hx",
    "test/generic_specialization/fixtures/budget/build.hxml",
    "test/generic_specialization/fixtures/type_budget/Main.hx",
    "test/generic_specialization/fixtures/type_budget/build.hxml",
    "test/generic_specialization/fixtures/code_size/Main.hx",
    "test/generic_specialization/fixtures/code_size/build.hxml",
    "test/generic_specialization/expected/hxc.specializations.json",
    "test/generic_specialization/run.py",
    "test/positive/generic-specialization/case.json",
    "test/negative/generic-specialization/case.json",
    "test/snapshot/generic-specialization/case.json",
    "test/runtime/generic-specialization/case.json",
    "docs/evaluation-order.md",
    "test/evaluation_order/EvaluationOrderProbe.hx",
    "test/evaluation_order/evaluation_order.hxml",
    "test/evaluation_order/oracle.hxml",
    "test/evaluation_order/fixtures/EvaluationFixture.hx",
    "test/evaluation_order/expected/evaluation.hxcir",
    "test/evaluation_order/expected/program.h",
    "test/evaluation_order/expected/program.c",
    "test/evaluation_order/expected/symbols.json",
    "test/evaluation_order/run.py",
    "test/positive/evaluation-order/case.json",
    "test/snapshot/evaluation-order/case.json",
    "test/runtime/evaluation-order/case.json",
    "test/differential/evaluation-order/case.json",
    "src/reflaxe/c/plan/CStaticInitializationModel.hx",
    "src/reflaxe/c/plan/CStaticInitializationPlanner.hx",
    "src/reflaxe/c/plan/CStaticInitializationError.hx",
    "docs/static-initialization.md",
    "test/static_initialization/fixtures/positive/AStaticInitDependent.hx",
    "test/static_initialization/fixtures/positive/MStaticInitTrace.hx",
    "test/static_initialization/fixtures/positive/ZStaticInitPrerequisite.hx",
    "test/static_initialization/fixtures/positive/StaticInitializationFixture.hx",
    "test/static_initialization/fixtures/cycle/StaticInitializationCycleA.hx",
    "test/static_initialization/fixtures/cycle/StaticInitializationCycleB.hx",
    "test/static_initialization/fixtures/cycle/StaticInitializationCycleFixture.hx",
    "test/static_initialization/expected/initialization-plan.json",
    "test/static_initialization/expected/initialization.hxcir",
    "test/static_initialization/expected/program.h",
    "test/static_initialization/expected/program.c",
    "test/static_initialization/expected/native-symbols.json",
    "test/static_initialization/run.py",
    "test/positive/static-initialization/case.json",
    "test/negative/static-initialization/case.json",
    "test/snapshot/static-initialization/case.json",
    "test/runtime/static-initialization/case.json",
    "test/differential/static-initialization/case.json",
    "docs/arithmetic-semantics.md",
    "std/c/IntConvert.hx",
    "test/arithmetic_semantics/ArithmeticSemanticsProbe.hx",
    "test/arithmetic_semantics/arithmetic_semantics.hxml",
    "test/arithmetic_semantics/oracle.hxml",
    "test/arithmetic_semantics/fixtures/ArithmeticFixture.hx",
    "test/arithmetic_semantics/fixtures/ExactModuloRequiredFixture.hx",
    "test/arithmetic_semantics/fixtures/SignedNarrowingConversionFixture.hx",
    "test/arithmetic_semantics/fixtures/SignedModuloTargetFixture.hx",
    "test/arithmetic_semantics/fixtures/UnsignedToSignedConversionFixture.hx",
    "test/arithmetic_semantics/expected/arithmetic.hxcir",
    "test/arithmetic_semantics/expected/contract.json",
    "test/arithmetic_semantics/expected/program.h",
    "test/arithmetic_semantics/expected/program.c",
    "test/arithmetic_semantics/expected/symbols.json",
    "test/arithmetic_semantics/run.py",
    "test/positive/arithmetic-semantics/case.json",
    "test/negative/arithmetic-semantics/case.json",
    "test/snapshot/arithmetic-semantics/case.json",
    "test/runtime/arithmetic-semantics/case.json",
    "test/differential/arithmetic-semantics/case.json",
    "docs/primitive-differential.md",
    "docs/specs/primitive-divergences.schema.json",
    "docs/specs/primitive-divergences.json",
    "test/primitive_differential/seed.json",
    "test/primitive_differential/regressions/minimizer-regression.json",
    "test/primitive_differential/expected/PrimitiveDifferentialFixture.hx",
    "test/primitive_differential/expected/corpus.json",
    "test/primitive_differential/expected/divergence-oracle.txt",
    "test/primitive_differential/expected/oracle.txt",
    "test/primitive_differential/expected/program.h",
    "test/primitive_differential/expected/program.c",
    "test/primitive_differential/expected/runtime-plan.json",
    "test/primitive_differential/expected/symbols.json",
    "test/primitive_differential/run.py",
    "test/positive/primitive-differential/case.json",
    "test/snapshot/primitive-differential/case.json",
    "test/runtime/primitive-differential/case.json",
    "test/differential/primitive-differential/case.json",
    "src/reflaxe/c/CBuildMode.hx",
    "src/reflaxe/c/BuildModeResolver.hx",
    "std/c/CArray.hx",
    "std/c/Span.hx",
    "std/c/ConstSpan.hx",
    "docs/span-lowering.md",
    "test/span_lowering/SpanLoweringProbe.hx",
    "test/span_lowering/span_lowering.hxml",
    "test/span_lowering/fixtures/Length4.hx",
    "test/span_lowering/fixtures/SpanFixture.hx",
    "test/span_lowering/fixtures/NonLiteralFixture.hx",
    "test/span_lowering/fixtures/LookalikeFixture.hx",
    "test/span_lowering/fixtures/ZeroLengthFixture.hx",
    "test/span_lowering/fixtures/UpperBoundsFixture.hx",
    "test/span_lowering/fixtures/NegativeBoundsFixture.hx",
    "test/span_lowering/expected/span.hxcir",
    "test/span_lowering/expected/program.h",
    "test/span_lowering/expected/program.c",
    "test/span_lowering/expected/symbols.json",
    "test/span_lowering/expected/program-symbols.json",
    "test/span_lowering/run.py",
    "test/positive/span-lowering/case.json",
    "test/negative/span-lowering/case.json",
    "test/snapshot/span-lowering/case.json",
    "test/runtime/span-lowering/case.json",
    "test/string_output/fixtures/positive/Main.hx",
    "test/string_output/fixtures/nonliteral/Main.hx",
    "test/string_output/fixtures/nonstring/Main.hx",
    "test/string_output/fixtures/sys_print/Main.hx",
    "test/string_output/fixtures/trace_custom/Main.hx",
    "test/string_output/expected/output.hxcir",
    "test/string_output/expected/program.h",
    "test/string_output/expected/program.c",
    "test/string_output/expected/runtime-plan.json",
    "test/string_output/expected/stdlib-report.json",
    "test/string_output/run.py",
    "test/positive/string-output/case.json",
    "test/negative/string-output/case.json",
    "test/snapshot/string-output/case.json",
    "test/runtime/string-output/case.json",
    "test/differential/string-output/case.json",
    "examples/hello/Main.hx",
    "examples/hello/build.hxml",
    "examples/hello/oracle.hxml",
    "examples/hello/README.md",
    "examples/hello/case.json",
    "examples/hello/run.py",
    "examples/hello/expected/hello.hxcir",
    "examples/hello/expected/include/hxc/program.h",
    "examples/hello/expected/src/program.c",
    "examples/hello/expected/hxc.runtime-plan.json",
    "examples/hello/expected/hxc.stdlib-report.json",
    "examples/caxecraft/README.md",
    "examples/caxecraft/assets/README.md",
    "examples/caxecraft/assets/manifest.json",
    "examples/caxecraft/assets/atlases/adventure-characters.png",
    "examples/caxecraft/assets/atlases/adventure-items.png",
    "examples/caxecraft/assets/atlases/adventure-terrain.png",
    "examples/caxecraft/assets/atlases/cutscene-editor.png",
    "examples/caxecraft/assets/atlases/entities.png",
    "examples/caxecraft/assets/atlases/hud.png",
    "examples/caxecraft/assets/atlases/items.png",
    "examples/caxecraft/assets/atlases/ivvy.png",
    "examples/caxecraft/assets/atlases/terrain.png",
    "examples/caxecraft/assets/branding/caxecraft-wordmark.png",
    "examples/caxecraft/assets/fonts/AtkinsonHyperlegible-OFL.txt",
    "examples/caxecraft/assets/fonts/AtkinsonHyperlegible-Regular.ttf",
    "examples/caxecraft/assets/showcase/title-panorama.png",
    "examples/caxecraft/build.hxml",
    "examples/caxecraft/play.hxml",
    "examples/caxecraft/terrain-atlas.hxml",
    "examples/caxecraft/play.py",
    "examples/caxecraft/check_assets.py",
    "examples/caxecraft/assets/sounds/cues.json",
    "examples/caxecraft/tools/CaxecraftSounds.hx",
    "examples/caxecraft/test/caxecraft/qa/SoundProbe.hx",
    "examples/caxecraft/packs/caxecraft/base/content.json",
    "examples/caxecraft/packs/caxecraft/base/README.md",
    "examples/caxecraft/test/caxecraft/qa/FocusedContentFixture.hx",
    "examples/caxecraft/oracle.hxml",
    "examples/caxecraft/case.json",
    "examples/caxecraft/run.py",
    "examples/caxecraft/src/caxecraft/app/CaxecraftPalette.hx",
    "examples/caxecraft/src/caxecraft/app/HudDigits.hx",
    "examples/caxecraft/src/caxecraft/app/Main.hx",
    "examples/caxecraft/src/caxecraft/app/TerrainAtlas.hx",
    "examples/caxecraft/src/caxecraft/app/TerrainRenderer.hx",
    "examples/caxecraft/src/caxecraft/domain/AxisMove.hx",
    "examples/caxecraft/src/caxecraft/domain/BlockCoord.hx",
    "examples/caxecraft/src/caxecraft/domain/BlockKind.hx",
    "examples/caxecraft/src/caxecraft/domain/CaxecraftTrace.hx",
    "examples/caxecraft/src/caxecraft/domain/CharacterPhysics.hx",
    "examples/caxecraft/src/caxecraft/domain/CharacterBody.hx",
    "examples/caxecraft/src/caxecraft/domain/RaycastHit.hx",
    "examples/caxecraft/src/caxecraft/domain/StepInput.hx",
    "examples/caxecraft/src/caxecraft/domain/VoxelRaycast.hx",
    "examples/caxecraft/src/caxecraft/domain/World.hx",
    "examples/caxecraft/src/caxecraft/domain/WorldCells.hx",
    "examples/caxecraft/src/caxecraft/domain/WorldStorage.hx",
    "examples/caxecraft/src/caxecraft/domain/WorldVolume.hx",
    "examples/caxecraft/test/caxecraft/qa/DomainProbe.hx",
    "examples/caxecraft/test/caxecraft/qa/TerrainAtlasProbe.hx",
    "examples/caxecraft/test/native/domain_harness.c",
    "examples/caxecraft/test/native/generated_program.c",
    "examples/caxecraft/expected/include/hxc/detail/program_types.h",
    "examples/caxecraft/expected/include/hxc/modules/caxecraft/domain/AxisMove.h",
    "examples/caxecraft/expected/include/hxc/modules/caxecraft/domain/BlockCoord.h",
    "examples/caxecraft/expected/include/hxc/modules/caxecraft/domain/BlockKind.h",
    "examples/caxecraft/expected/include/hxc/modules/caxecraft/domain/CharacterBody.h",
    "examples/caxecraft/expected/include/hxc/modules/caxecraft/domain/RaycastHit.h",
    "examples/caxecraft/expected/include/hxc/modules/caxecraft/domain/StepInput.h",
    "examples/caxecraft/expected/include/hxc/modules/caxecraft/domain/World.h",
    "examples/caxecraft/expected/include/hxc/program.h",
    "examples/caxecraft/expected/src/hxc/main.c",
    "examples/caxecraft/expected/src/modules/caxecraft/domain/World.c",
    "examples/caxecraft/expected/package/include/hxc/packages/caxecraft/domain/package.h",
    "examples/caxecraft/expected/package/src/packages/caxecraft/domain/package.c",
    "examples/caxecraft/expected/hxc.runtime-plan.json",
    "examples/caxecraft/expected/method-symbols.json",
    "examples/caxecraft/expected/maintainability-package.json",
    "examples/caxecraft/expected/maintainability-split.json",
    "examples/caxecraft/expected/maintainability-unity.json",
    "examples/caxecraft/expected/unity/include/hxc/program.h",
    "examples/caxecraft/expected/unity/src/program.c",
    "examples/caxecraft/expected/oracle.txt",
    "examples/caxecraft/run_haxe_c_test.py",
    "examples/caxecraft/aquatics.hxml",
    "examples/caxecraft/aquatics-c.hxml",
    "examples/caxecraft/water.hxml",
    "examples/caxecraft/water-c.hxml",
    "examples/caxecraft/src/caxecraft/domain/CharacterIntent.hx",
    "examples/caxecraft/src/caxecraft/domain/AquaticProfile.hx",
    "examples/caxecraft/src/caxecraft/domain/AquaticState.hx",
    "examples/caxecraft/src/caxecraft/domain/AquaticStep.hx",
    "examples/caxecraft/src/caxecraft/domain/Aquatics.hx",
    "examples/caxecraft/src/caxecraft/domain/Character.hx",
    "examples/caxecraft/src/caxecraft/domain/CharacterDamagePolicy.hx",
    "examples/caxecraft/src/caxecraft/domain/CharacterStep.hx",
    "examples/caxecraft/src/caxecraft/domain/EntityId.hx",
    "examples/caxecraft/src/caxecraft/domain/EntityStore.hx",
    "examples/caxecraft/src/caxecraft/domain/GameSession.hx",
    "examples/caxecraft/src/caxecraft/domain/Immersion.hx",
    "examples/caxecraft/src/caxecraft/domain/AquaticMedium.hx",
    "examples/caxecraft/src/caxecraft/domain/PlayerAgent.hx",
    "examples/caxecraft/src/caxecraft/domain/Vitals.hx",
    "examples/caxecraft/src/caxecraft/domain/VitalsState.hx",
    "examples/caxecraft/src/caxecraft/domain/WaterCellCodec.hx",
    "examples/caxecraft/src/caxecraft/domain/WaterCellState.hx",
    "examples/caxecraft/src/caxecraft/domain/WaterLevel.hx",
    "examples/caxecraft/src/caxecraft/domain/WaterPendingCells.hx",
    "examples/caxecraft/src/caxecraft/domain/WaterPendingStorage.hx",
    "examples/caxecraft/src/caxecraft/domain/WaterSimulation.hx",
    "examples/caxecraft/src/caxecraft/domain/WaterTickResult.hx",
    "examples/caxecraft/test/caxecraft/qa/WaterProbe.hx",
    "examples/caxecraft/test/native/water_harness.c",
    "examples/caxecraft/test/caxecraft/qa/AquaticsProbe.hx",
    "examples/caxecraft/test/native/aquatics_harness.c",
    "examples/caxecraft/expected/playable/hxc.manifest.json",
    "examples/caxecraft/expected/playable/hxc.runtime-plan.json",
    "examples/caxecraft/expected/playable/include/hxc/program.h",
    "examples/caxecraft/expected/playable/include/hxc/modules/caxecraft/domain/AquaticState.h",
    "examples/caxecraft/expected/playable/include/hxc/modules/caxecraft/domain/Character.h",
    "examples/caxecraft/expected/playable/include/hxc/modules/caxecraft/domain/CharacterBody.h",
    "examples/caxecraft/expected/playable/include/hxc/modules/caxecraft/domain/CharacterIntent.h",
    "examples/caxecraft/expected/playable/include/hxc/modules/caxecraft/domain/CharacterStep.h",
    "examples/caxecraft/expected/playable/include/hxc/modules/caxecraft/domain/EntityStore.h",
    "examples/caxecraft/expected/playable/include/hxc/modules/caxecraft/domain/GameSession.h",
    "examples/caxecraft/expected/playable/include/hxc/modules/caxecraft/domain/PlayerAgent.h",
    "examples/caxecraft/expected/playable/include/hxc/modules/caxecraft/domain/VitalsState.h",
    "examples/caxecraft/expected/playable/src/modules/caxecraft/app/HudDigits.c",
    "examples/caxecraft/expected/playable/src/modules/caxecraft/app/Main.c",
    "examples/caxecraft/expected/playable/src/modules/caxecraft/app/TerrainAtlas.c",
    "examples/caxecraft/expected/playable/src/modules/caxecraft/app/TerrainRenderer.c",
    "examples/caxecraft/expected/playable/src/modules/caxecraft/domain/Aquatics.c",
    "examples/caxecraft/expected/playable/src/modules/caxecraft/domain/Character.c",
    "examples/caxecraft/expected/playable/src/modules/caxecraft/domain/EntityStore.c",
    "examples/caxecraft/expected/playable/src/modules/caxecraft/domain/GameSession.c",
    "examples/caxecraft/expected/playable/src/modules/caxecraft/domain/PlayerAgent.c",
    "examples/caxecraft/expected/playable/src/modules/caxecraft/domain/Vitals.c",
    "scripts/test/generated_c_maintainability.py",
    "docs/generated-c-maintainability.md",
    "docs/specs/generated-c-maintainability.schema.json",
    "docs/specs/generated-c-maintainability-policy.schema.json",
    "docs/specs/generated-c-maintainability-policy.json",
    "test/governance/test_generated_c_maintainability.py",
    "test/governance/fixtures/generated_c_maintainability/ordered_calls.c",
    "test/governance/fixtures/generated_c_maintainability/structured_control_flow.c",
    "docs/caxecraft-domain.md",
    "docs/caxecraft-game-design.md",
    "src/hxc/config/HxcProjectLayout.hx",
    "test/project_layout/LayoutPlannerProbe.hx",
    "test/project_layout/build.hxml",
    "test/project_layout/oracle.hxml",
    "test/project_layout/planner.hxml",
    "test/project_layout/fixtures/src/layout/Main.hx",
    "test/project_layout/fixtures/src/layout/math/Numbers.hx",
    "test/project_layout/fixtures/src/layout/model/Left.hx",
    "test/project_layout/fixtures/src/layout/model/Phase.hx",
    "test/project_layout/fixtures/src/layout/model/Point.hx",
    "test/project_layout/fixtures/src/layout/model/Right.hx",
    "test/project_layout/fixtures/src/layout/model/State.hx",
    "test/project_layout/fixtures/src/layout/platform/Device.hx",
    "test/project_layout/native/entry.h",
    "test/project_layout/native/harness.c",
    "test/project_layout/run.py",
    "test/positive/project-layout/case.json",
    "test/negative/project-layout/case.json",
    "test/runtime/project-layout/case.json",
    "test/differential/project-layout/case.json",
    "src/reflaxe/c/frontend/TypedProgramInput.hx",
    "src/reflaxe/c/frontend/TypedAstNormalizer.hx",
    "src/reflaxe/c/frontend/TypedAstInventory.hx",
    "docs/typed-ast-input.md",
    "test/typed_ast/README.md",
    "test/typed_ast/fixtures/rich/Main.hx",
    "test/typed_ast/fixtures/rich/FixtureTypes.hx",
    "test/typed_ast/fixtures/isolation/Main.hx",
    "test/typed_ast/expected/typed-ast-inventory.json",
    "test/typed_ast/run.py",
    "test/positive/README.md",
    "test/negative/README.md",
    "test/ast/README.md",
    "test/snapshot/README.md",
    "test/runtime/README.md",
    "test/differential/README.md",
    "test/abi/README.md",
    "test/performance/README.md",
    "docs/testing.md",
    "docs/specs/fixture-case.schema.json",
    "docs/specs/fixture-taxonomy.schema.json",
    "docs/specs/fixture-taxonomy.json",
    "scripts/test/snapshots.py",
    "scripts/ci/check_fixture_policy.py",
    "test/governance/test_fixture_policy.py",
    "docs/specs/bootstrap-inventory.json",
    "docs/specs/bootstrap-inventory.schema.json",
    "scripts/ci/check_capability_manifest.py",
    "test/governance/test_capability_manifest.py",
    "docs/typed-boundaries.md",
    "docs/specs/typed-boundaries.json",
    "docs/specs/typed-boundaries.schema.json",
    "scripts/ci/check_typed_boundaries.py",
    "test/governance/test_typed_boundaries.py",
    "test/native/pointlib/include/pointlib.h",
    "test/native/pointlib/src/pointlib.c",
    "test/native/pointlib/smoke.c",
    "test/c_import/expected/program.h",
    "test/c_import/expected/program.c",
    "test/c_import/expected/build.json",
    "test/c_import/expected/runtime-plan.json",
    "test/c_import/native/abi_probe.c",
    "test/c_import/run.py",
    "test/native/cpp_shim/include/counter_shim.h",
    "test/native/cpp_shim/src/counter_shim.cpp",
    "test/native/cpp_shim/smoke.c",
    "docs/raylib-provisioning.md",
    "docs/raylib-raw-core.md",
    "docs/raylib-semantic-core.md",
    "docs/specs/raylib-provisioning-lock.json",
    "docs/specs/raylib-provisioning-lock.schema.json",
    "docs/specs/raylib-core-selection.json",
    "docs/specs/raylib-core-selection.schema.json",
    "docs/specs/raylib-core-binding-lock.json",
    "docs/specs/raylib-core-binding-lock.schema.json",
    "docs/specs/raylib-audio-selection.json",
    "docs/specs/raylib-audio-selection.schema.json",
    "docs/specs/raylib-audio-binding-lock.json",
    "docs/specs/raylib-audio-binding-lock.schema.json",
    "docs/specs/raylib-rlgl-selection.json",
    "docs/specs/raylib-rlgl-selection.schema.json",
    "docs/specs/raylib-rlgl-binding-lock.json",
    "docs/specs/raylib-rlgl-binding-lock.schema.json",
    "docs/specs/raygui-core-selection.json",
    "docs/specs/raygui-core-selection.schema.json",
    "docs/specs/raygui-core-binding-lock.json",
    "docs/specs/raygui-core-binding-lock.schema.json",
    "scripts/raylib/provision.py",
    "scripts/raylib/core_binding.py",
    "scripts/raylib/audio_binding.py",
    "scripts/raylib/rlgl_binding.py",
    "scripts/raygui/core_binding.py",
    "scripts/raygui/provision.py",
    "src/raygui/raw/Raygui.hx",
    "src/raygui/GuiControl.hx",
    "src/raygui/GuiControlProperty.hx",
    "src/raygui/GuiDefaultProperty.hx",
    "src/raygui/GuiResult.hx",
    "src/raygui/GuiState.hx",
    "src/raygui/GuiTextBoxState.hx",
    "src/raygui/Raygui.hx",
    "src/raylib/raw/BoundingBox.hx",
    "src/raylib/raw/Camera.hx",
    "src/raylib/raw/Camera3D.hx",
    "src/raylib/raw/CameraProjection.hx",
    "src/raylib/raw/Color.hx",
    "src/raylib/raw/ConfigFlags.hx",
    "src/raylib/raw/GamepadAxis.hx",
    "src/raylib/raw/GamepadButton.hx",
    "src/raylib/raw/KeyboardKey.hx",
    "src/raylib/raw/MouseButton.hx",
    "src/raylib/raw/Ray.hx",
    "src/raylib/raw/RayCollision.hx",
    "src/raylib/raw/Raylib.hx",
    "src/raylib/raw/RaylibAudio.hx",
    "src/raylib/raw/Rlgl.hx",
    "src/raylib/raw/Sound.hx",
    "src/raylib/raw/TraceLogLevel.hx",
    "src/raylib/raw/Vector2.hx",
    "src/raylib/raw/Vector3.hx",
    "src/raylib/BoundingBox.hx",
    "src/raylib/Camera3D.hx",
    "src/raylib/CameraProjection.hx",
    "src/raylib/Color.hx",
    "src/raylib/Colors.hx",
    "src/raylib/ConfigFlags.hx",
    "src/raylib/GamepadAxis.hx",
    "src/raylib/GamepadButton.hx",
    "src/raylib/KeyboardKey.hx",
    "src/raylib/MouseButton.hx",
    "src/raylib/Ray.hx",
    "src/raylib/RayCollision.hx",
    "src/raylib/Raylib.hx",
    "src/raylib/Rlgl.hx",
    "src/raylib/TraceLogLevel.hx",
    "src/raylib/Vector2.hx",
    "src/raylib/Vector3.hx",
    "std/c/StructInit.hx",
    "test/raylib_provisioning/fixtures/smoke/Main.hx",
    "test/raylib_provisioning/fixtures/smoke/SmokeConstants.hx",
    "test/raylib_provisioning/fixtures/smoke/SmokeValues.hx",
    "test/raylib_provisioning/fixtures/smoke/build.hxml",
    "test/raylib_provisioning/fixtures/audio/Main.hx",
    "test/raylib_provisioning/fixtures/audio/build.hxml",
    "test/raylib_provisioning/fixtures/audio_adapter/Main.hx",
    "test/raylib_provisioning/fixtures/audio_adapter/build.hxml",
    "test/raylib_provisioning/fixtures/nul_title/Main.hx",
    "test/raylib_provisioning/fixtures/nul_title/NulConstants.hx",
    "test/raylib_provisioning/fixtures/nul_title/build.hxml",
    "test/raylib_provisioning/fixtures/semantic/Main.hx",
    "test/raylib_provisioning/fixtures/semantic/build.hxml",
    "test/raylib_provisioning/fixtures/semantic_color_range/Main.hx",
    "test/raylib_provisioning/fixtures/semantic_color_range/build.hxml",
    "test/raylib_provisioning/fixtures/semantic_dimension_type/Main.hx",
    "test/raylib_provisioning/fixtures/semantic_dimension_type/build.hxml",
    "test/raylib_provisioning/fixtures/semantic_enum_misuse/Main.hx",
    "test/raylib_provisioning/fixtures/semantic_enum_misuse/build.hxml",
    "test/raylib_provisioning/fixtures/semantic_nul/Main.hx",
    "test/raylib_provisioning/fixtures/semantic_nul/build.hxml",
    "test/raylib_provisioning/fixtures/semantic_resource_omitted/Main.hx",
    "test/raylib_provisioning/fixtures/semantic_resource_omitted/build.hxml",
    "test/raylib_provisioning/support/include/hxc_raylib_smoke_constants.h",
    "test/raylib_provisioning/native/audio_call_observer.c",
    "test/raylib_provisioning/native/core_abi_probe.c",
    "test/raylib_provisioning/native/core_consumer.cpp",
    "test/raylib_provisioning/native/audio_abi_probe.c",
    "test/raylib_provisioning/native/rlgl_abi_probe.c",
    "test/raylib_provisioning/test_audio_binding.py",
    "test/raylib_provisioning/test_rlgl_binding.py",
    "test/raylib_provisioning/expected/include/hxc/program.h",
    "test/raylib_provisioning/expected/src/program.c",
    "test/raylib_provisioning/expected/hxc.runtime-plan.json",
    "test/raylib_provisioning/expected/build-linux-memory.json",
    "test/raylib_provisioning/expected/build-linux-desktop.json",
    "test/raylib_provisioning/expected/build-macos-desktop.json",
    "test/raylib_provisioning/expected/build-windows-desktop.json",
    "test/raylib_provisioning/expected/build-system-desktop.json",
    "test/raylib_provisioning/expected/semantic/include/hxc/program.h",
    "test/raylib_provisioning/expected/semantic/src/program.c",
    "test/raylib_provisioning/expected/semantic/hxc.runtime-plan.json",
    "test/raylib_provisioning/test_core_binding.py",
    "test/raylib_provisioning/test_provision.py",
    "test/raylib_provisioning/run.py",
    "test/raygui_binding/fixtures/semantic/Main.hx",
    "test/raygui_binding/fixtures/semantic/build.hxml",
    "test/raygui_binding/fixtures/text_state/Main.hx",
    "test/raygui_binding/fixtures/text_state/build.hxml",
    "test/raygui_binding/native/core_consumer.c",
    "test/raygui_binding/native/core_consumer.cpp",
    "test/raygui_binding/native.py",
    "test/raygui_binding/test_binding.py",
    "test/positive/raylib-provisioning/case.json",
    "test/negative/raylib-provisioning/case.json",
    "test/snapshot/raylib-provisioning/case.json",
    "test/runtime/raylib-provisioning/case.json",
    "test/abi/raylib-provisioning/case.json",
    "docs/specs/platform-support-matrix.json",
    "docs/specs/platform-support-matrix.schema.json",
    "scripts/ci/platform_matrix.py",
    "test/platform_matrix/run.py",
    "test/platform_matrix/test_platform_matrix.py",
    "test/platform_matrix/fixtures/hosted/hello_consumer.cpp",
    "test/platform_matrix/fixtures/windows/library.h",
    "test/platform_matrix/fixtures/windows/library.c",
    "test/platform_matrix/fixtures/windows/consumer.c",
    "test/platform_matrix/fixtures/windows/consumer.cpp",
    "test/platform_matrix/fixtures/cortex_m3/smoke.c",
    "test/platform_matrix/fixtures/cortex_m3/link.ld",
    "scripts/ci/runtime_smoke.py",
)

REQUIRED_WORKFLOW_SNIPPETS = (
    "on:\n  pull_request:\n  push:\n    branches:\n      - main\n  workflow_dispatch:\n\npermissions:\n",
    "concurrency:\n  group: governance-${{ github.workflow }}-${{ github.ref }}\n  cancel-in-progress: true\n",
    "  secret-scan:\n",
    "  haxe-format:\n",
    "  toolchain-shards:\n    name: Pinned toolchain (${{ matrix.shard }})\n    runs-on: ubuntu-latest\n    timeout-minutes: 30\n",
    "      max-parallel: 5\n",
    "          - contracts\n",
    "          - runtime\n",
    "          - lowering-objects\n",
    "          - lowering-semantics\n",
    "          - caxecraft\n",
    '          --timing-report "$RUNNER_TEMP/toolchain-${{ matrix.shard }}-timing.json"\n',
    "      - name: Preserve toolchain suite timings\n",
    "          name: toolchain-${{ matrix.shard }}-timings\n",
    "  pinned-toolchain:\n    runs-on: ubuntu-latest\n    timeout-minutes: 5\n    needs:\n      - toolchain-shards\n    if: ${{ always() }}\n",
    "          TOOLCHAIN_SHARDS_RESULT: ${{ needs['toolchain-shards'].result }}\n",
    "  native-smoke:\n",
    "  platform-matrix-plan:\n",
    "  platform-matrix:\n",
    "  platform-matrix-aggregate:\n",
    "  build-adapters:\n",
    "  raylib-headless:\n",
    "  raylib-desktop:\n",
    "          python3 test/raygui_binding/native.py \\\n",
    "          clang --version\n",
    "            --clang clang \\\n",
    "  license-and-provenance:\n",
    "      fail-fast: false\n",
    "        toolchain:\n",
    "          - gcc\n",
    "          - clang\n",
    "fetch-depth: 0",
    "bash scripts/ci/install-gitleaks.sh --install-dir",
    "bash scripts/security/run-gitleaks.sh",
    "npx --no-install haxelib install formatter 1.18.0 --quiet",
    "npm run format:haxe:check",
    'python3 scripts/ci/runtime_smoke.py --toolchain "${{ matrix.toolchain }}"',
    'python3 scripts/ci/platform_matrix.py plan --github-output "$GITHUB_OUTPUT"',
    "python3 scripts/ci/platform_matrix.py execute",
    "python3 scripts/ci/platform_matrix.py aggregate",
    "matrix: ${{ fromJSON(needs.platform-matrix-plan.outputs.matrix) }}",
    "gcc-arm-none-eabi",
    "qemu-system-arm",
    "name: hxc-platform-matrix",
    "retention-days: 90",
    'python3 test/primitive_semantics/run.py --native-only --toolchain "${{ matrix.toolchain }}"',
    'python3 test/body_lowering/run.py --native-only --toolchain "${{ matrix.toolchain }}"',
    'python3 test/function_lowering/run.py --native-only --toolchain "${{ matrix.toolchain }}"',
    'python3 test/aggregate_lowering/run.py --native-only --toolchain "${{ matrix.toolchain }}"',
    'python3 test/class_layout/run.py --native-only --toolchain "${{ matrix.toolchain }}"',
    'python3 test/constructor_lowering/run.py --native-only --toolchain "${{ matrix.toolchain }}"',
    'python3 test/virtual_dispatch/run.py --native-only --toolchain "${{ matrix.toolchain }}"',
    'python3 test/enum_lowering/run.py --native-only --toolchain "${{ matrix.toolchain }}"',
    'python3 test/generic_specialization/run.py --native-only --toolchain "${{ matrix.toolchain }}"',
    'python3 test/evaluation_order/run.py --native-only --toolchain "${{ matrix.toolchain }}"',
    'python3 test/static_initialization/run.py --native-only --toolchain "${{ matrix.toolchain }}"',
    'python3 test/arithmetic_semantics/run.py --native-only --toolchain "${{ matrix.toolchain }}"',
    'python3 test/span_lowering/run.py --native-only --toolchain "${{ matrix.toolchain }}"',
    'python3 examples/caxecraft/run.py --native-only --toolchain "${{ matrix.toolchain }}"',
    "python3 examples/caxecraft/play.py \\",
    "python3 examples/caxecraft/benchmark_renderer.py \\",
    "--prebuilt-raylib-cache",
    "--prebuilt-raylib-build",
    "--prebuilt-raylib-report",
    "--optimization 0 \\",
    "--optimization 2 \\",
    'if [ "${{ matrix.platform }}" = linux ]; then',
    'xvfb-run --auto-servernum --server-args="-screen 0 1280x720x24"',
    "--pilot resize-layout \\",
    "      - name: Preserve Caxecraft graphical pilot evidence\n",
    "          name: caxecraft-pilot-${{ matrix.name }}\n",
    "linux-split-pilot-resize-layout/bin/caxecraft-pilot-report.json\n",
    "linux-split-pilot-resize-layout/bin/caxecraft-pilot-resize.png\n",
    "            xvfb \\",
    "            xauth\n",
    "--require-hashes",
    "--no-input",
    "--only-binary=:all:",
    "-r scripts/ci/build-adapter-requirements.txt",
    'npm run test:build-adapters -- --toolchain "${{ matrix.toolchain }}"',
    "actions/upload-artifact@ea165f8d65b6e75b540449e92b4886f43607fa02",
    "--authority pinned-source",
    "--configuration memory-software",
    "--raylib-configuration memory-software",
    "--pilot move-jump-edit",
    "--sanitizers",
    'caxecraft-renderer-comparison-${{ matrix.name }}.json',
    "linux-memory-software-split-pilot-move-jump-edit-benchmark/bin/caxecraft-pilot-report.json",
    "linux-memory-software-split-pilot-move-jump-edit-immediate-baseline-benchmark/bin/caxecraft-pilot-report.json",
    'ASAN_OPTIONS="detect_leaks=1:halt_on_error=1:strict_string_checks=1"',
    'UBSAN_OPTIONS="halt_on_error=1:print_stacktrace=1"',
    "name: linux-clang",
    "name: raylib-headless-${{ matrix.name }}-${{ matrix.part }}",
    "caxecraft-headless/variants/linux-memory-software-split-sanitized-pilot-move-jump-edit/bin/caxecraft-pilot-report.json",
    "caxecraft-headless/variants/linux-memory-software-split-sanitized-pilot-move-jump-edit/bin/caxecraft-pilot-move.png",
    "--configuration desktop",
    "--platform linux",
    ' --platform "${{ matrix.platform }}"',
    "--allow-network",
    "--run",
    "Raylib clean-cache lane found a pre-existing cache",
    "name: linux-gcc",
    "name: macos-apple-clang",
    "name: windows-clang-cl",
    "python3 scripts/beads/validate_plan.py --json",
    "python3 scripts/beads/bootstrap.py --json",
    "python3 scripts/ci/check_governance_policy.py",
    "python3 scripts/ci/check_capability_manifest.py",
    "python3 scripts/ci/check_typed_boundaries.py",
    "python3 scripts/ci/check_ci_policy.py",
)

REQUIRED_SNAPSHOT_AUDIT_SNIPPETS = (
    "name: Cold snapshot audit\n",
    "  pull_request:\n",
    "  push:\n",
    '      - "scripts/test/snapshots.py"\n',
    '      - "test/**/run.py"\n',
    "  schedule:\n",
    '    - cron: "17 6 * * 1"\n',
    "  workflow_dispatch:\n",
    "  cold-snapshots:\n",
    "    timeout-minutes: 30\n",
    "actions/checkout@9c091bb21b7c1c1d1991bb908d89e4e9dddfe3e0",
    "actions/setup-node@249970729cb0ef3589644e2896645e5dc5ba9c38",
    "        run: npm ci\n",
    '        run: npm run snapshots:check -- --evidence-dir "${{ runner.temp }}/snapshot-evidence"\n',
    "      - name: Retain failed snapshot evidence\n"
    "        if: failure()\n"
    "        uses: actions/upload-artifact@ea165f8d65b6e75b540449e92b4886f43607fa02 # v4.6.2\n"
    "        with:\n"
    "          name: cold-snapshot-evidence\n"
    "          path: ${{ runner.temp }}/snapshot-evidence\n"
    "          if-no-files-found: error\n"
    "          retention-days: 7\n",
)


def load_json(path: Path, errors: list[str]) -> dict[str, Any]:
    try:
        value = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, UnicodeError, json.JSONDecodeError) as error:
        errors.append(f"cannot read {path.relative_to(ROOT)}: {error}")
        return {}
    if not isinstance(value, dict):
        errors.append(f"{path.relative_to(ROOT)} must contain a JSON object")
        return {}
    return value


def read_text(path: Path, errors: list[str]) -> str:
    try:
        return path.read_text(encoding="utf-8")
    except (OSError, UnicodeError) as error:
        errors.append(f"cannot read {path.relative_to(ROOT)}: {error}")
        return ""


def check_headless_pilot_upload(workflow: str, errors: list[str]) -> None:
    """Keep both compilers' headless evidence in two parts that each fit the job limit.

    The renderer comparison alone fills most of a 30-minute job (haxe_c-wlap.22),
    so every compiler runs it in a ``renderer-comparison`` part and runs the
    sanitizer pilot and the reloadable journey in a parallel ``pilots`` part.
    Inside the pilots part the completed sanitizer pilot is uploaded before the
    journey starts, so a journey timeout cannot erase it. Neither part may be
    narrowed to one compiler.
    """
    job = re.search(r"^  raylib-headless:\n(.*?)(?=^  [\w-]+:|\Z)", workflow, re.M | re.S)
    if job is None:
        errors.append("cannot check pilot artifacts without the raylib-headless job")
        return
    matrix, *steps = job[1].split("\n      - name: ")
    if "\n      fail-fast: false\n" not in matrix:
        errors.append("raylib-headless parts must not cancel each other: keep fail-fast: false")
    for lane, cc, cxx in (("linux-gcc", "gcc", "g++"), ("linux-clang", "clang", "clang++")):
        for part in ("renderer-comparison", "pilots"):
            entry = f"- name: {lane}\n            cc: {cc}\n            cxx: {cxx}\n            part: {part}\n"
            if entry not in matrix + "\n":
                errors.append(f"raylib-headless must run the {lane} {part} part with its native compilers")

    pilot_dir = (
        "${{ runner.temp }}/caxecraft-headless/variants/"
        "linux-memory-software-split-sanitized-pilot-move-jump-edit/bin"
    )
    pilot_contract = ("python3 examples/caxecraft/play.py ", "--pilot move-jump-edit ", "--sanitizers ")
    upload_contract = (
        "        uses: actions/upload-artifact@ea165f8d65b6e75b540449e92b4886f43607fa02",
        "          name: caxecraft-sanitized-pilot-${{ matrix.name }}\n",
        f"            {pilot_dir}/caxecraft-pilot-report.json\n",
        f"            {pilot_dir}/caxecraft-pilot-move.png\n",
        "          if-no-files-found: error\n",
        "          retention-days: 14\n",
    )

    def step_index(*required: str) -> int | None:
        return next(
            (index for index, step in enumerate(steps) if all(part in step for part in required)),
            None,
        )

    def condition(index: int) -> str | None:
        found = re.search(r"^        if: *(.*)$", steps[index], re.M)
        return found[1].strip() if found else None

    pilot = step_index(*pilot_contract)
    upload = step_index(*upload_contract)
    journey = step_index("python3 examples/caxecraft/play.py ", "--pilot adventure-journey ")
    benchmark = step_index("python3 examples/caxecraft/benchmark_renderer.py ")
    if None in (pilot, upload, journey, benchmark) or not pilot < upload < journey:
        errors.append("raylib-headless must upload both completed sanitizer pilot files before starting the reloadable journey")
        return

    for index in (pilot, upload):
        if condition(index) not in ("matrix.part == 'pilots'", "${{ matrix.part == 'pilots' }}"):
            errors.append("both headless compilers must run the sanitizer pilot and upload its evidence in the pilots part")
    if condition(benchmark) not in ("matrix.part == 'renderer-comparison'",
                                    "${{ matrix.part == 'renderer-comparison' }}"):
        errors.append("both headless compilers must run the renderer comparison in its own part")
    if condition(journey) != "${{ !cancelled() && matrix.part == 'pilots' }}":
        errors.append("both headless compilers must run the reloadable journey in the pilots part")
    # The journey's evidence is uploaded by these two steps. In the comparison
    # part they upload only the failure-only observer repeat.
    observed = ("${{ !cancelled() && (matrix.part == 'pilots' "
                "|| steps.renderer-comparison.outcome != 'success') }}")
    for artifact in ("caxecraft-renderer-observation-", "caxecraft-renderer-observer-projects-"):
        upload_step = step_index(f"          name: {artifact}${{{{ matrix.name }}}}-${{{{ matrix.part }}}}\n")
        if upload_step is None or condition(upload_step) != observed:
            errors.append(f"both headless compilers must upload the journey's {artifact[:-1]} evidence")


def validate() -> list[str]:
    errors: list[str] = []
    missing_files = [path for path in REQUIRED_GATE_FILES if not (ROOT / path).is_file()]
    if missing_files:
        errors.append("required compiler/native gate files are missing: " + ", ".join(missing_files))

    package = load_json(PACKAGE, errors)
    scripts = package.get("scripts", {})
    if not isinstance(scripts, dict):
        errors.append("package.json scripts must be an object")
        scripts = {}
    if scripts.get("test:native") != "python3 scripts/ci/runtime_smoke.py":
        errors.append("package.json must retain the test:native entry point")
    if scripts.get("format:haxe:check") != "bash scripts/lint/hx_format_guard.sh":
        errors.append("package.json must retain the exact Haxe formatter gate")
    if scripts.get("security:gitleaks") != "bash scripts/security/run-gitleaks.sh":
        errors.append("package.json must retain the full-history Gitleaks gate")
    if (
        scripts.get("security:gitleaks:staged")
        != "bash scripts/security/run-gitleaks.sh --staged"
    ):
        errors.append("package.json must retain the staged Gitleaks gate")
    if (
        scripts.get("security:beads-current")
        != "bash scripts/security/run-beads-gitleaks.sh"
    ):
        errors.append("package.json must retain the current decoded Beads scan")
    if scripts.get("beads:push") != "bash scripts/beads/push-safe.sh":
        errors.append("package.json must retain the guarded Beads push entry point")
    if (
        scripts.get("test:security-tooling")
        != "python3 scripts/ci/check_security_tooling.py"
    ):
        errors.append("package.json must retain the security-tooling policy gate")
    if (
        scripts.get("test:agent-instructions")
        != "python3 scripts/ci/check_agent_instruction_links.py"
    ):
        errors.append("package.json must retain the agent-instruction symlink gate")
    if (
        scripts.get("public:preflight")
        != PUBLIC_PREFLIGHT_COMMAND
    ):
        errors.append("package.json must retain the complete public preflight gate")
    if scripts.get("test:diagnostics") != "python3 test/diagnostics/run.py":
        errors.append("package.json must retain the test:diagnostics entry point")
    if scripts.get("test:c-ast") != "python3 test/c_ast/run.py":
        errors.append("package.json must retain the test:c-ast entry point")
    if scripts.get("test:c-ast-fuzz") != "python3 test/c_ast/run_fuzz.py":
        errors.append("package.json must retain the test:c-ast-fuzz entry point")
    if scripts.get("test:c-import") != "python3 test/c_import/run.py":
        errors.append("package.json must retain the test:c-import entry point")
    if (
        scripts.get("test:raylib-provisioning")
        != "python3 test/raylib_provisioning/run.py"
    ):
        errors.append("package.json must retain the test:raylib-provisioning entry point")
    if scripts.get("test:platform-matrix") != "python3 test/platform_matrix/run.py":
        errors.append("package.json must retain the test:platform-matrix entry point")
    if scripts.get("test:raygui-binding") != "python3 test/raygui_binding/test_binding.py":
        errors.append("package.json must retain the test:raygui-binding entry point")
    if scripts.get("test:declaration-plan") != "python3 test/declaration_plan/run.py":
        errors.append("package.json must retain the test:declaration-plan entry point")
    if scripts.get("test:symbol-registry") != "python3 test/symbol_registry/run.py":
        errors.append("package.json must retain the test:symbol-registry entry point")
    if scripts.get("test:project-emitter") != "python3 test/project_emitter/run.py":
        errors.append("package.json must retain the test:project-emitter entry point")
    if (
        scripts.get("test:build-adapters")
        != "python3 test/project_emitter/run.py --build-adapters required --build-adapters-only"
    ):
        errors.append("package.json must retain the required build-adapter entry point")
    if (
        scripts.get("test:build-adapters:local")
        != "python3 test/project_emitter/run.py --build-adapters auto --build-adapters-only"
    ):
        errors.append(
            "package.json must retain the available native build-adapter local entry point"
        )
    if scripts.get("test:runtime-features") != "python3 test/runtime/runtime-feature-graph/run.py":
        errors.append("package.json must retain the test:runtime-features entry point")
    if scripts.get("test:dynamic-runtime") != "python3 test/runtime/dynamic/run.py":
        errors.append("package.json must retain the test:dynamic-runtime entry point")
    if scripts.get("test:dynamic-lowering") != "python3 test/differential/dynamic-runtime/run.py":
        errors.append("package.json must retain the test:dynamic-lowering entry point")
    if scripts.get("test:array-runtime") != "python3 test/differential/array-runtime/run.py":
        errors.append("package.json must retain the test:array-runtime entry point")
    if scripts.get("test:int-map") != "python3 test/differential/int-map/run.py":
        errors.append("package.json must retain the test:int-map entry point")
    if scripts.get("test:string-map") != "python3 test/differential/string-map/run.py":
        errors.append("package.json must retain the test:string-map entry point")
    if scripts.get("test:string-char-at") != "python3 test/differential/string-char-at/run.py":
        errors.append("package.json must retain the test:string-char-at entry point")
    if scripts.get("test:string-null") != "python3 test/differential/string-null/run.py":
        errors.append("package.json must retain the test:string-null entry point")
    if scripts.get("test:bytes-runtime") != "python3 test/differential/bytes-runtime/run.py":
        errors.append("package.json must retain the test:bytes-runtime entry point")
    if scripts.get("test:gc-runtime") != "python3 test/runtime/gc/run.py":
        errors.append("package.json must retain the test:gc-runtime entry point")
    if scripts.get("test:runtime-stress") != "python3 test/runtime_stress/run.py":
        errors.append("package.json must retain the test:runtime-stress entry point")
    if scripts.get("test:string-runtime") != "python3 test/differential/string-runtime/run.py":
        errors.append("package.json must retain the test:string-runtime entry point")
    if scripts.get("test:typed-output") != "python3 test/string_output/run.py --typed-only":
        errors.append("package.json must retain the test:typed-output entry point")
    if scripts.get("test:string-output") != "python3 test/string_output/run.py":
        errors.append("package.json must retain the test:string-output entry point")
    if scripts.get("test:hello") != "python3 examples/hello/run.py":
        errors.append("package.json must retain the test:hello entry point")
    if scripts.get("test:hxc-ir") != "python3 test/hxc_ir/run.py":
        errors.append("package.json must retain the test:hxc-ir entry point")
    if scripts.get("test:primitive-semantics") != "python3 test/primitive_semantics/run.py":
        errors.append("package.json must retain the test:primitive-semantics entry point")
    if scripts.get("test:stdlib-ledger") != "python3 test/stdlib_ledger/run.py":
        errors.append("package.json must retain the test:stdlib-ledger entry point")
    if scripts.get("test:body-lowering") != "python3 test/body_lowering/run.py":
        errors.append("package.json must retain the test:body-lowering entry point")
    if scripts.get("test:function-lowering") != "python3 test/function_lowering/run.py":
        errors.append("package.json must retain the test:function-lowering entry point")
    if scripts.get("test:aggregate-lowering") != "python3 test/aggregate_lowering/run.py":
        errors.append("package.json must retain the test:aggregate-lowering entry point")
    if scripts.get("test:class-layout") != "python3 test/class_layout/run.py":
        errors.append("package.json must retain the test:class-layout entry point")
    if (
        scripts.get("test:constructor-lowering")
        != "python3 test/constructor_lowering/run.py"
    ):
        errors.append("package.json must retain the test:constructor-lowering entry point")
    if scripts.get("test:virtual-dispatch") != "python3 test/virtual_dispatch/run.py":
        errors.append("package.json must retain the test:virtual-dispatch entry point")
    if scripts.get("test:enum-lowering") != "python3 test/enum_lowering/run.py":
        errors.append("package.json must retain the test:enum-lowering entry point")
    if (
        scripts.get("test:generic-specialization")
        != "python3 test/generic_specialization/run.py"
    ):
        errors.append("package.json must retain the test:generic-specialization entry point")
    if scripts.get("test:evaluation-order") != "python3 test/evaluation_order/run.py":
        errors.append("package.json must retain the test:evaluation-order entry point")
    if scripts.get("test:static-initialization") != "python3 test/static_initialization/run.py":
        errors.append("package.json must retain the test:static-initialization entry point")
    if scripts.get("test:arithmetic-semantics") != "python3 test/arithmetic_semantics/run.py":
        errors.append("package.json must retain the test:arithmetic-semantics entry point")
    if scripts.get("test:primitive-differential") != "python3 test/primitive_differential/run.py":
        errors.append("package.json must retain the test:primitive-differential entry point")
    if scripts.get("test:span-lowering") != "python3 test/span_lowering/run.py":
        errors.append("package.json must retain the test:span-lowering entry point")
    if scripts.get("test:project-layout") != "python3 test/project_layout/run.py":
        errors.append("package.json must retain the generated-C project-layout gate")
    if scripts.get("test:caxecraft-domain") != "python3 examples/caxecraft/run.py":
        errors.append("package.json must retain the test:caxecraft-domain entry point")
    if scripts.get("test:caxecraft-assets") != "python3 examples/caxecraft/check_assets.py":
        errors.append("package.json must retain the offline Caxecraft asset-manifest gate")
    if scripts.get("test:caxecraft-sha256") != "python3 examples/caxecraft/run_haxe_c_test.py sha256":
        errors.append("package.json must retain the Caxecraft SHA-256 content-digest gate")
    if (
        scripts.get("test:caxecraft-content-json")
        != "python3 examples/caxecraft/run_haxe_c_test.py content-json"
    ):
        errors.append("package.json must retain the bounded Caxecraft JSON codec gate")
    if (
        scripts.get("test:caxecraft-runtime-schemas")
        != "python3 examples/caxecraft/run_haxe_c_test.py runtime-schemas"
    ):
        errors.append("package.json must retain the bounded Caxecraft runtime-schema gate")
    if (
        scripts.get("test:caxecraft-actor-composition")
        != "python3 examples/caxecraft/run_haxe_c_test.py actor-composition"
    ):
        errors.append("package.json must retain the Caxecraft actor-composition gate")
    if (
        scripts.get("test:caxecraft-package-store")
        != "python3 examples/caxecraft/run_haxe_c_test.py package-store"
    ):
        errors.append("package.json must retain the Caxecraft package-store gate")
    if (
        scripts.get("test:caxecraft-resolved-level-plan")
        != "python3 examples/caxecraft/run_haxe_c_test.py resolved-level-plan"
    ):
        errors.append("package.json must retain the Caxecraft resolved-level-plan gate")
    if (
        scripts.get("test:caxecraft-content-generation")
        != "python3 examples/caxecraft/run_haxe_c_test.py content-generation"
    ):
        errors.append("package.json must retain the Caxecraft content-generation gate")
    if (
        scripts.get("test:caxecraft-runtime-level-loader")
        != "python3 examples/caxecraft/run_haxe_c_test.py runtime-level-loader"
    ):
        errors.append("package.json must retain the Caxecraft runtime-level-loader gate")
    if (
        scripts.get("test:caxecraft-runtime-content-generation")
        != "python3 examples/caxecraft/run_haxe_c_test.py runtime-content-generation"
    ):
        errors.append("package.json must retain the Caxecraft runtime-content-generation gate")
    if (
        scripts.get("test:caxecraft-campaign-runtime")
        != "python3 examples/caxecraft/run_haxe_c_test.py campaign-runtime"
    ):
        errors.append("package.json must retain the Caxecraft campaign-runtime gate")
    if (
        scripts.get("test:caxecraft-runtime-content-publication")
        != "haxe --cwd examples/caxecraft runtime-content-publication.hxml"
    ):
        errors.append("package.json must retain the Caxecraft runtime-content-publication gate")
    if scripts.get("test:caxecraft-water") != "python3 examples/caxecraft/run_haxe_c_test.py water":
        errors.append("package.json must retain the deterministic Caxecraft water gate")
    if scripts.get("test:caxecraft-aquatics") != "python3 examples/caxecraft/run_haxe_c_test.py aquatics":
        errors.append("package.json must retain the deterministic Caxecraft aquatics gate")
    if scripts.get("test:caxecraft-session") != "python3 examples/caxecraft/run_haxe_c_test.py session":
        errors.append("package.json must retain the Caxecraft game-session gate")
    if scripts.get("test:caxecraft-app-screen") != "python3 examples/caxecraft/run_haxe_c_test.py app-screen":
        errors.append("package.json must retain the Caxecraft app-screen gate")
    if scripts.get("test:caxecraft-presentation") != "python3 examples/caxecraft/run_haxe_c_test.py presentation":
        errors.append("package.json must retain the Caxecraft presentation gate")
    if scripts.get("test:caxecraft-player-camera") != "python3 examples/caxecraft/run_haxe_c_test.py player-camera":
        errors.append("package.json must retain the Caxecraft player-camera gate")
    if scripts.get("test:caxecraft-terrain-chunks") != "python3 examples/caxecraft/run_haxe_c_test.py terrain-chunks":
        errors.append("package.json must retain the Caxecraft terrain-chunk gate")
    if scripts.get("test:caxecraft-domain:full") != "python3 examples/caxecraft/run.py --full":
        errors.append("package.json must retain the exhaustive Caxecraft CI entry point")
    if scripts.get("test:caxecraft-playable") != "python3 examples/caxecraft/play.py --check-snapshots":
        errors.append("package.json must retain the focused Caxecraft playable snapshot gate")
    if scripts.get("test:caxecraft-pilot") != "python3 examples/caxecraft/check_pilot.py":
        errors.append("package.json must retain the deterministic Caxecraft pilot contract gate")
    if scripts.get("caxecraft:play") != "python3 examples/caxecraft/play.py":
        errors.append("package.json must retain the one-command Caxecraft developer workflow")
    if scripts.get("benchmark:caxecraft-renderer") != "python3 examples/caxecraft/benchmark_renderer.py":
        errors.append("package.json must retain the Caxecraft renderer comparison workflow")
    beads_plan_script = str(scripts.get("test:beads-plan", ""))
    for required_beads_command in (
        "python3 scripts/beads/validate_plan.py",
        "python3 scripts/beads/bootstrap.py",
        "test_beads_bootstrap.py",
    ):
        if required_beads_command not in beads_plan_script:
            errors.append(
                "package.json test:beads-plan must execute "
                + required_beads_command
            )
    if scripts.get("test:typed-ast") != "python3 test/typed_ast/run.py":
        errors.append("package.json must retain the test:typed-ast entry point")
    if (
        scripts.get("test:incremental-backend")
        != "python3 test/typed_ast/run.py --invalidation-matrix"
    ):
        errors.append(
            "package.json must retain the test:incremental-backend entry point"
        )
    if scripts.get("test:fixture-policy") != "python3 scripts/ci/check_fixture_policy.py":
        errors.append("package.json must retain the test:fixture-policy entry point")
    if (
        scripts.get("test:capabilities")
        != "python3 scripts/ci/check_capability_manifest.py"
    ):
        errors.append("package.json must retain the capability manifest entry point")
    if (
        scripts.get("test:typed-boundaries")
        != "python3 scripts/ci/check_typed_boundaries.py"
    ):
        errors.append("package.json must retain the typed-boundary guard entry point")
    if (
        scripts.get("test:governance-policy")
        != "python3 scripts/ci/check_governance_policy.py"
    ):
        errors.append("package.json must retain the governance policy entry point")
    if scripts.get("snapshots:check") != "python3 scripts/test/snapshots.py --check":
        errors.append("package.json must retain the snapshots:check entry point")
    if (
        scripts.get("snapshots:catalog")
        != "python3 scripts/test/snapshots.py --catalog-check"
    ):
        errors.append("package.json must retain the snapshots:catalog entry point")
    if scripts.get("snapshots:update") != "python3 scripts/test/snapshots.py --update":
        errors.append("package.json must retain the explicit snapshots:update entry point")
    if (
        scripts.get("test:plan")
        != "python3 scripts/ci/select_pre_commit_route.py --plan"
    ):
        errors.append("package.json must retain the explain-only agent test-plan command")
    if (
        scripts.get("test:local-gate")
        != "python3 scripts/ci/run_local_gate.py"
    ):
        errors.append("package.json must retain exact local-gate evidence reuse")
    if (
        scripts.get("test:toolchain-shards")
        != "python3 scripts/ci/run_toolchain_shard.py --check"
    ):
        errors.append("package.json must retain the exact toolchain-shard coverage guard")
    if (
        scripts.get("test:toolchain:shard")
        != "python3 scripts/ci/run_toolchain_shard.py --run"
    ):
        errors.append("package.json must retain the focused toolchain-shard runner")
    if (
        scripts.get("test:toolchain:parallel")
        != "python3 scripts/ci/run_toolchain_shard.py --run-all"
    ):
        errors.append("package.json must retain the bounded parallel toolchain runner")
    if "npm run test:c-ast" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:c-ast")
    if "npm run test:c-ast-fuzz" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:c-ast-fuzz")
    if "npm run test:diagnostics" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:diagnostics")
    if "npm run test:declaration-plan" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:declaration-plan")
    if "npm run test:symbol-registry" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:symbol-registry")
    if "npm run test:project-emitter" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:project-emitter")
    if "npm run test:runtime-features" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:runtime-features")
    if "npm run test:dynamic-runtime" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:dynamic-runtime")
    if "npm run test:dynamic-lowering" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:dynamic-lowering")
    if "npm run test:array-runtime" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:array-runtime")
    if "npm run test:int-map" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:int-map")
    if "npm run test:string-map" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:string-map")
    if "npm run test:string-char-at" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:string-char-at")
    if "npm run test:string-null" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:string-null")
    if "npm run test:bytes-runtime" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:bytes-runtime")
    if "npm run test:gc-runtime" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:gc-runtime")
    if "npm run test:runtime-stress" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:runtime-stress")
    if "npm run test:string-runtime" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:string-runtime")
    if "npm run test:typed-output" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:typed-output")
    if "npm run test:string-output" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:string-output")
    if "npm run test:hello" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:hello")
    if "npm run test:hxc-ir" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:hxc-ir")
    if "npm run test:primitive-semantics" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:primitive-semantics")
    if "npm run test:stdlib-ledger" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:stdlib-ledger")
    if "npm run test:body-lowering" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:body-lowering")
    if "npm run test:function-lowering" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:function-lowering")
    if "npm run test:aggregate-lowering" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:aggregate-lowering")
    if "npm run test:class-layout" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:class-layout")
    if "npm run test:constructor-lowering" not in str(
        scripts.get("test:toolchain", "")
    ):
        errors.append("package.json test:toolchain must execute test:constructor-lowering")
    if "npm run test:virtual-dispatch" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:virtual-dispatch")
    if "npm run test:enum-lowering" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:enum-lowering")
    if "npm run test:generic-specialization" not in str(
        scripts.get("test:toolchain", "")
    ):
        errors.append("package.json test:toolchain must execute test:generic-specialization")
    if "npm run test:evaluation-order" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:evaluation-order")
    if "npm run test:static-initialization" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:static-initialization")
    if "npm run test:arithmetic-semantics" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:arithmetic-semantics")
    if "npm run test:primitive-differential" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:primitive-differential")
    if "npm run test:span-lowering" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:span-lowering")
    if "npm run test:project-layout" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:project-layout")
    if "npm run test:caxecraft-content-json" not in str(
        scripts.get("test:toolchain", "")
    ):
        errors.append("package.json test:toolchain must execute test:caxecraft-content-json")
    if "npm run test:caxecraft-runtime-schemas" not in str(
        scripts.get("test:toolchain", "")
    ):
        errors.append("package.json test:toolchain must execute test:caxecraft-runtime-schemas")
    if "npm run test:caxecraft-actor-composition" not in str(
        scripts.get("test:toolchain", "")
    ):
        errors.append(
            "package.json test:toolchain must execute test:caxecraft-actor-composition"
        )
    if "npm run test:caxecraft-package-store" not in str(
        scripts.get("test:toolchain", "")
    ):
        errors.append("package.json test:toolchain must execute test:caxecraft-package-store")
    if "npm run test:caxecraft-resolved-level-plan" not in str(
        scripts.get("test:toolchain", "")
    ):
        errors.append(
            "package.json test:toolchain must execute test:caxecraft-resolved-level-plan"
        )
    if "npm run test:caxecraft-content-generation" not in str(
        scripts.get("test:toolchain", "")
    ):
        errors.append(
            "package.json test:toolchain must execute test:caxecraft-content-generation"
        )
    if "npm run test:caxecraft-runtime-level-loader" not in str(
        scripts.get("test:toolchain", "")
    ):
        errors.append(
            "package.json test:toolchain must execute test:caxecraft-runtime-level-loader"
        )
    if "npm run test:caxecraft-runtime-content-generation" not in str(
        scripts.get("test:toolchain", "")
    ):
        errors.append(
            "package.json test:toolchain must execute test:caxecraft-runtime-content-generation"
        )
    if "npm run test:caxecraft-campaign-runtime" not in str(
        scripts.get("test:toolchain", "")
    ):
        errors.append(
            "package.json test:toolchain must execute test:caxecraft-campaign-runtime"
        )
    if "npm run test:caxecraft-runtime-content-publication" not in str(
        scripts.get("test:toolchain", "")
    ):
        errors.append(
            "package.json test:toolchain must execute test:caxecraft-runtime-content-publication"
        )
    if "npm run test:caxecraft-water" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:caxecraft-water")
    if "npm run test:caxecraft-aquatics" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:caxecraft-aquatics")
    if "npm run test:caxecraft-session" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:caxecraft-session")
    if "npm run test:caxecraft-app-screen" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:caxecraft-app-screen")
    if "npm run test:caxecraft-presentation" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:caxecraft-presentation")
    if "npm run test:caxecraft-player-camera" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:caxecraft-player-camera")
    if "npm run test:caxecraft-terrain-chunks" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:caxecraft-terrain-chunks")
    if "npm run test:caxecraft-domain:full" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:caxecraft-domain:full")
    if "npm run test:typed-ast" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:typed-ast")
    if "npm run test:incremental-backend" not in str(
        scripts.get("test:toolchain", "")
    ):
        errors.append(
            "package.json test:toolchain must execute test:incremental-backend"
        )
    if "npm run test:c-import" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:c-import")
    if "npm run test:raylib-provisioning" not in str(
        scripts.get("test:toolchain", "")
    ):
        errors.append(
            "package.json test:toolchain must execute test:raylib-provisioning"
        )
    if "npm run test:raygui-binding" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:raygui-binding")
    if "npm run test:beads-plan" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute test:beads-plan")
    if "npm run snapshots:catalog" not in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must execute snapshots:catalog")
    if "npm run snapshots:check" in str(scripts.get("test:toolchain", "")):
        errors.append("package.json test:toolchain must not repeat cold snapshot renders")
    if "npm run test:native" not in str(scripts.get("test", "")):
        errors.append("package.json test must execute test:native")
    if "python3 scripts/ci/check_ci_policy.py" not in str(
        scripts.get("test:governance", "")
    ):
        errors.append("package.json test:governance must execute the CI policy guard")
    if "npm run test:security-tooling" not in str(
        scripts.get("test:governance", "")
    ):
        errors.append(
            "package.json test:governance must execute the security-tooling guard"
        )
    if "npm run test:agent-instructions" not in str(
        scripts.get("test:governance", "")
    ):
        errors.append(
            "package.json test:governance must execute the agent-instruction symlink guard"
        )
    if "npm run test:fixture-policy" not in str(
        scripts.get("test:governance", "")
    ):
        errors.append(
            "package.json test:governance must execute the public fixture policy guard"
        )
    if "npm run test:governance-policy" not in str(
        scripts.get("test:governance", "")
    ):
        errors.append(
            "package.json test:governance must execute the contribution and "
            "security policy guard"
        )
    if "npm run test:capabilities" not in str(scripts.get("test:governance", "")):
        errors.append(
            "package.json test:governance must execute the capability manifest guard"
        )
    if "npm run test:typed-boundaries" not in str(
        scripts.get("test:governance", "")
    ):
        errors.append(
            "package.json test:governance must execute the typed-boundary guard"
        )
    if "npm run test:toolchain-shards" not in str(
        scripts.get("test:governance", "")
    ):
        errors.append(
            "package.json test:governance must validate exact toolchain-shard coverage"
        )

    agent_policy = read_text(AGENT_POLICY, errors)
    for directive in (
        "## Developer Feedback-Loop Performance",
        "Parallelize independent lanes",
        "Never parallelize a lane whose purpose depends on warm compiler-server reuse",
        "A timeout increase is containment",
    ):
        if directive not in agent_policy:
            errors.append(
                "AGENTS.md lost the developer feedback-loop directive: " + directive
            )

    performance_policy = read_text(TEST_PERFORMANCE, errors)
    for contract in (
        "## AI-agent test loop",
        "## Current evidence and qualification gaps",
        "## Current lane topology",
        "## Snapshot de-duplication contract",
        "## Parallelization safety rule",
        "## Budgets and observability",
        "## Optimization sequence",
        "haxe_c-xge.25",
        "npm run test:toolchain:parallel",
    ):
        if contract not in performance_policy:
            errors.append(
                "test performance policy lost required contract: " + contract
            )
    normalized_performance_policy = re.sub(r"\s+", " ", performance_policy)
    for contract in (
        ".cache/local-gates/",
        "same staged tree, unstaged and relevant untracked inputs",
        "A missing, expired, corrupt, incomplete, or mismatched receipt",
        "Performance/timing owners are never reused.",
        "The hook reuses only an exact duplicate R0/R1 owner.",
    ):
        if contract not in normalized_performance_policy:
            errors.append(
                "test performance local-evidence policy lost required contract: "
                + contract
            )

    workflow = read_text(WORKFLOW, errors)
    check_headless_pilot_upload(workflow, errors)
    for snippet in REQUIRED_WORKFLOW_SNIPPETS:
        if snippet not in workflow:
            errors.append(f"governance workflow is missing required CI contract: {snippet.strip()}")

    snapshot_audit = read_text(SNAPSHOT_AUDIT, errors)
    for snippet in REQUIRED_SNAPSHOT_AUDIT_SNIPPETS:
        if snippet not in snapshot_audit:
            errors.append(
                "snapshot audit workflow is missing required CI contract: "
                + snippet.strip()
            )

    if read_text(BUILD_ADAPTER_REQUIREMENTS, errors) != EXPECTED_BUILD_ADAPTER_REQUIREMENTS:
        errors.append("build-adapter Meson version and wheel SHA-256 pin drifted")

    pre_commit = read_text(PRE_COMMIT, errors)
    if "scripts/security/run-gitleaks.sh\" --staged" not in pre_commit:
        errors.append("pre-commit must scan staged content for secrets")
    if 'git diff --cached --name-only --diff-filter=ACMRD' not in pre_commit:
        errors.append("pre-commit test routing must include staged deletions")
    if "scripts/lint/hx_format_guard.sh\" --tool-only" not in pre_commit:
        errors.append("pre-commit must require the exact Haxe formatter")
    if "scripts/ci/runtime_smoke.py" not in pre_commit:
        errors.append("pre-commit must run the native smoke harness for relevant changes")
    if "scripts/ci/check_ci_policy.py" not in pre_commit:
        errors.append("pre-commit must validate required CI wiring")
    if "npm run test:agent-instructions" not in pre_commit:
        errors.append("pre-commit must validate canonical agent-instruction links")
    if "test/c_ast/run.py" not in pre_commit:
        errors.append("pre-commit must run the structural C AST golden test")
    if "c_fixture_harness" not in pre_commit or "c-ast-roundtrip" not in pre_commit:
        errors.append(
            "pre-commit must route reusable C fixture harness and canonical AST case changes"
        )
    if "test/diagnostics/run.py" not in pre_commit:
        errors.append("pre-commit must run the typed diagnostic policy test")
    if "test/declaration_plan/run.py" not in pre_commit:
        errors.append("pre-commit must run the declaration planning golden test")
    if "test/symbol_registry/run.py" not in pre_commit:
        errors.append("pre-commit must run the deterministic symbol registry test")
    if "run_local_gate --hook test:project-emitter" not in pre_commit:
        errors.append("pre-commit must run the deterministic project emitter test")
    if "npm run test:build-adapters:local" not in pre_commit:
        errors.append("pre-commit must run native build-adapter execution")
    if "test/runtime/runtime-feature-graph/run.py" not in pre_commit:
        errors.append("pre-commit must run the selective runtime feature test")
    if "test/differential/array-runtime/run.py" not in pre_commit:
        errors.append("pre-commit must run the typed array runtime test")
    if "test/differential/int-map/run.py" not in pre_commit:
        errors.append("pre-commit must run the typed IntMap runtime test")
    if "test/differential/string-map/run.py" not in pre_commit:
        errors.append("pre-commit must run the typed StringMap runtime test")
    if "test/differential/string-char-at/run.py" not in pre_commit:
        errors.append("pre-commit must run the ordinary String.charAt differential test")
    if "test/differential/string-null/run.py" not in pre_commit:
        errors.append("pre-commit must run the legacy-nullable String differential test")
    if "test/differential/bytes-runtime/run.py" not in pre_commit:
        errors.append("pre-commit must run the fixed-length Bytes runtime test")
    if "test/differential/string-runtime/run.py" not in pre_commit:
        errors.append("pre-commit must run the UTF-8 scalar string runtime test")
    if "test/string_output/run.py" not in pre_commit:
        errors.append("pre-commit must run the generated literal-output test")
    if 'python3 "$ROOT_DIR/examples/hello/run.py"' not in pre_commit:
        errors.append("pre-commit must run the generated hello product example")
    if "examples/caxecraft/run.py" not in pre_commit:
        errors.append("pre-commit must run the generated Caxecraft domain example")
    if "run_local_gate --hook test:hxc-ir" not in pre_commit:
        errors.append("pre-commit must run the HxcIR semantic golden test")
    if "test/primitive_semantics/run.py" not in pre_commit:
        errors.append("pre-commit must run the typed primitive semantic test")
    if "test/stdlib_ledger/run.py" not in pre_commit:
        errors.append("pre-commit must run the pinned stdlib ledger test")
    if "test/body_lowering/run.py" not in pre_commit:
        errors.append("pre-commit must run the typed body-lowering test")
    if "test/function_lowering/run.py" not in pre_commit:
        errors.append("pre-commit must run the typed function-lowering test")
    if "test/aggregate_lowering/run.py" not in pre_commit:
        errors.append("pre-commit must run the closed aggregate-lowering test")
    if "test/class_layout/run.py" not in pre_commit:
        errors.append("pre-commit must run the concrete class-layout test")
    if "test/constructor_lowering/run.py" not in pre_commit:
        errors.append("pre-commit must run the bounded constructor-lowering test")
    if "test/virtual_dispatch/run.py" not in pre_commit:
        errors.append("pre-commit must run the closed-world virtual-dispatch test")
    if "test/enum_lowering/run.py" not in pre_commit:
        errors.append("pre-commit must run the Haxe enum-lowering test")
    if "test/generic_specialization/run.py" not in pre_commit:
        errors.append("pre-commit must run the generic-specialization test")
    if "test/evaluation_order/run.py" not in pre_commit:
        errors.append("pre-commit must run the explicit evaluation-order test")
    if "test/static_initialization/run.py" not in pre_commit:
        errors.append("pre-commit must run the deterministic static-initialization test")
    if "test/arithmetic_semantics/run.py" not in pre_commit:
        errors.append("pre-commit must run the primitive arithmetic semantic test")
    if "test/primitive_differential/run.py" not in pre_commit:
        errors.append("pre-commit must run the seeded primitive differential test")
    if "test/span_lowering/run.py" not in pre_commit:
        errors.append("pre-commit must run the fixed-array/span lowering test")
    if "test/typed_ast/run.py" not in pre_commit:
        errors.append("pre-commit must run the typed-AST normalization test")
    if "test/c_import/run.py" not in pre_commit:
        errors.append("pre-commit must run the generated direct C-import test")
    if "test/raylib_provisioning/run.py" not in pre_commit:
        errors.append("pre-commit must run the locked Raylib provisioning test")
    if "scripts/ci/check_fixture_policy.py" not in pre_commit:
        errors.append("pre-commit must validate the fixture and example policy")
    if "scripts/ci/check_capability_manifest.py" not in pre_commit:
        errors.append("pre-commit must validate bootstrap capability claims")
    if "scripts/ci/check_typed_boundaries.py" not in pre_commit:
        errors.append("pre-commit must reject unreviewed untyped Haxe boundaries")
    if "scripts/test/snapshots.py" not in pre_commit:
        errors.append("pre-commit must check registered snapshot ownership and drift")
    if (
        "scripts/ci/select_pre_commit_route.py" not in pre_commit
        or "Unknown cross-cutting infrastructure still runs that smoke" not in pre_commit
        or "local commit must not launch the complete repository matrix" not in pre_commit
        or "npm run test:toolchain:parallel" in pre_commit
    ):
        errors.append(
            "pre-commit must run fail-closed conservative smoke for unknown "
            "cross-cutting changes without launching the complete matrix"
        )
    if (
        "Running conservative local smoke; focused owners remain task evidence"
        not in pre_commit
        or 'select_pre_commit_route.py" --smoke-owners' not in pre_commit
        or 'run_local_gate --hook "$owner_script"' not in pre_commit
        or 'npm run "$owner_script"' not in pre_commit
        or "npm run test:governance" not in pre_commit
        or "complete cold coverage remains required in CI" not in pre_commit
    ):
        errors.append(
            "pre-commit must run bounded conservative smoke while retaining "
            "focused task evidence and complete cold CI evidence"
        )
    if "npm run test:beads-plan" not in pre_commit:
        errors.append("pre-commit must validate the reproducible Beads graph")
    if "npm run test:governance-policy" not in pre_commit:
        errors.append(
            "pre-commit must validate contribution, disclosure, and release policy"
        )

    pre_push = read_text(PRE_PUSH, errors)
    if "scripts/security/run-gitleaks.sh\"" not in pre_push or "--staged" in pre_push:
        errors.append("pre-push must scan every reachable Git revision for secrets")
    if "scripts/ci/check_security_tooling.py" not in pre_push:
        errors.append("pre-push must validate security-tool and workflow pins")

    raylib_provisioner = read_text(ROOT / "scripts/raylib/provision.py", errors)
    for required_raylib_provisioning_contract in (
        "hxc-path-size-content-sha256-v1",
        "safe_extract_archive",
        "pinned-source",
        "offline-source",
        "system-pkg-config",
        "network access was not explicitly enabled",
        "system-pkg-config authority cannot prove PLATFORM_MEMORY",
        "normalizedCompileCommandsSha256",
        "assert_report_redacted",
    ):
        if required_raylib_provisioning_contract not in raylib_provisioner:
            errors.append(
                "raylib provisioner lost a fail-closed contract: "
                + required_raylib_provisioning_contract
            )
    raylib_runner = read_text(ROOT / "test/raylib_provisioning/run.py", errors)
    for required_raylib_runner_contract in (
        "STRICT_C_FLAGS",
        "STRICT_CLANG_CL_FLAGS",
        "EXPECTED_HEADLESS_STDOUT",
        "validate_build_plan",
        "validate_runtime_free",
        "cacheAuthorityExplicit",
        "networkAfterProvision",
        "--integration",
        "--run",
    ):
        if required_raylib_runner_contract not in raylib_runner:
            errors.append(
                "raylib integration runner lost required evidence: "
                + required_raylib_runner_contract
            )

    runner = read_text(ROOT / "scripts/ci/runtime_smoke.py", errors)
    for required_flag in ("-std=c11", "-std=c++17", "-Werror", "-pedantic"):
        if required_flag not in runner:
            errors.append(f"native smoke runner lost strict flag {required_flag}")
    if "required toolchain" not in runner or "SKIP" not in runner:
        errors.append("native smoke runner must distinguish required failures from optional skips")
    for required_c_ast_lane in (
        "C_AST_RUNNER",
        "structural-c-ast-golden-run",
        "expression-precedence-golden-run",
        "c-ast-attribute-run",
        "c-ast-header-source-run",
    ):
        if required_c_ast_lane not in runner:
            errors.append(
                "native smoke runner lost reusable C AST lane: "
                + required_c_ast_lane
            )
    for required_import_lane in ("C_IMPORT", "generated-direct-c-import-run"):
        if required_import_lane not in runner:
            errors.append(
                "native smoke runner lost generated direct C-import lane: "
                + required_import_lane
            )
    if "declaration-header-independent-compile" not in runner or "declaration-plan-header-run" not in runner:
        errors.append("native smoke runner must independently compile and execute declaration-plan headers")
    if "project-emitter-header-independent-compile" not in runner or "project-emitter-structural-run" not in runner:
        errors.append("native smoke runner must independently compile and execute project-emitter output")
    if "runtime-feature-selective-packaging" not in runner or "RUNTIME_FEATURE_GRAPH" not in runner:
        errors.append("native smoke runner must execute selective runtime packaging in each toolchain lane")
    if "array-runtime-contract" not in runner or "ARRAY_RUNTIME" not in runner:
        errors.append("native smoke runner must execute the typed array contract in each toolchain lane")
    if "int-map-runtime-contract" not in runner or "INT_MAP" not in runner:
        errors.append("native smoke runner must execute the typed IntMap contract in each toolchain lane")
    if "string-map-runtime-contract" not in runner or "STRING_MAP" not in runner:
        errors.append("native smoke runner must execute the typed StringMap contract in each toolchain lane")
    if "bytes-runtime-contract" not in runner or "BYTES_RUNTIME" not in runner:
        errors.append("native smoke runner must execute the fixed-length Bytes contract in each toolchain lane")
    if "string-runtime-contract" not in runner or "STRING_RUNTIME" not in runner:
        errors.append("native smoke runner must execute the UTF-8 scalar string contract in each toolchain lane")
    if "generated-hello-example-run" not in runner or "HELLO_EXAMPLE" not in runner:
        errors.append("native smoke runner must execute the generated hello example in each toolchain lane")
    if "primitive-differential-sanitizer-run" not in runner or "PRIMITIVE_DIFFERENTIAL" not in runner:
        errors.append("native smoke runner must execute the seeded primitive sanitizer corpus in each toolchain lane")
    if '"--native-only"' not in runner:
        errors.append("native smoke must consume checked-in runtime plans without requiring Haxe")

    c_ast_runner = read_text(ROOT / "test/c_ast/run.py", errors)
    for required_c_ast_contract in (
        "ASTFixtureCompiler.run",
        "run_c_fixture_corpus",
        "validate_report",
        "REQUIRED_COVERAGE",
        "--native-only",
        "--report",
    ):
        if required_c_ast_contract not in c_ast_runner:
            errors.append(
                "C AST fixture compiler lost reproducibility contract: "
                + required_c_ast_contract
            )

    c_fixture_harness = read_text(ROOT / "scripts/test/c_fixture_harness.py", errors)
    for required_harness_contract in (
        "C11_STRICT_FLAGS",
        "compiler_identity",
        "arguments",
        "versionLine",
        "sha256",
        "stdout",
        "stderr",
    ):
        if required_harness_contract not in c_fixture_harness:
            errors.append(
                "reusable C fixture harness lost recorded field: "
                + required_harness_contract
            )

    build_adapter_runner = read_text(ROOT / "test/project_emitter/run.py", errors)
    for required_build_adapter_contract in (
        "--build-adapters",
        "compiler_identity",
        "direct_manifest_build",
        "cmake_build",
        "meson_build",
        "BUILD_ADAPTER_CASES",
    ):
        if required_build_adapter_contract not in build_adapter_runner:
            errors.append(
                "project-emitter runner lost required build-adapter contract "
                + required_build_adapter_contract
            )

    runtime_feature_runner = read_text(
        ROOT / "test/runtime/runtime-feature-graph/run.py", errors
    )
    for required_runtime_feature_contract in (
        "-std=c11",
        "-Werror",
        "-pedantic",
        "-Wconversion",
        "-Wsign-conversion",
        "--toolchain",
        "--native-only",
        "compiler_identity",
        "render_reports",
        "sourceSetSha256",
        "hxc_string_",
        "nm",
    ):
        if required_runtime_feature_contract not in runtime_feature_runner:
            errors.append(
                "runtime feature runner lost selective native evidence: "
                + required_runtime_feature_contract
            )

    string_runtime_runner = read_text(
        ROOT / "test/differential/string-runtime/run.py", errors
    )
    for required_string_runtime_contract in (
        "-std=c11",
        "-Werror",
        "-pedantic",
        "-Wconversion",
        "-Wsign-conversion",
        "--toolchain",
        "--native-only",
        "run_oracle",
        "-fsanitize=address,undefined",
        "hxc_string_concat",
        "hxc_gc",
        "nm",
    ):
        if required_string_runtime_contract not in string_runtime_runner:
            errors.append(
                "string runtime runner lost UTF-8/allocator/selective-link evidence: "
                + required_string_runtime_contract
            )

    array_runtime_runner = read_text(
        ROOT / "test/differential/array-runtime/run.py", errors
    )
    for required_array_runtime_contract in (
        "-std=c11",
        "-Werror",
        "-pedantic",
        "-Wconversion",
        "-Wsign-conversion",
        "--toolchain",
        "--native-only",
        "run_oracle",
        "-fsanitize=address,undefined",
        "hxc_array_insert_copy",
        "hxc_gc",
        "nm",
    ):
        if required_array_runtime_contract not in array_runtime_runner:
            errors.append(
                "array runtime runner lost growth/alias/lifecycle/selective-link evidence: "
                + required_array_runtime_contract
            )

    string_map_runner = read_text(
        ROOT / "test/differential/string-map/run.py", errors
    )
    for required_string_map_contract in (
        "-std=c11",
        "-Werror",
        "-pedantic",
        "-Wconversion",
        "-Wsign-conversion",
        "--toolchain",
        "--native-only",
        "run_eval_oracle",
        "-fsanitize=address,undefined",
        "hxc_string_map_ref_get_copy",
        "hxc_string_map_ref_copy",
        'runtime(feature="string-map",operation="copy")',
        "allocation rollback",
        "hxc_gc",
        "nm",
    ):
        if required_string_map_contract not in string_map_runner:
            errors.append(
                "StringMap runner lost typed map/ownership/failure/selective-link evidence: "
                + required_string_map_contract
            )

    int_map_runner = read_text(
        ROOT / "test/differential/int-map/run.py", errors
    )
    for required_int_map_contract in (
        "-std=c11",
        "-Werror",
        "-pedantic",
        "-Wconversion",
        "-Wsign-conversion",
        "--toolchain",
        "--native-only",
        "run_eval_oracle",
        "render_server_pair",
        "-fsanitize=address,undefined",
        "hxc_int_bool_map_ref_exists",
        "hxc_int_bool_map_ref_get",
        "hxc_int_bool_map_ref_remove",
        "hxc_int_bool_map_ref_clear",
        "hxc_int_bool_map_ref_copy",
        "runtime-none",
        'runtime(feature="int-map",operation="get")',
        'runtime(feature="int-map",operation="copy")',
        "nm",
    ):
        if required_int_map_contract not in int_map_runner:
            errors.append(
                "IntMap runner lost typed map/ownership/failure/selective-link evidence: "
                + required_int_map_contract
            )

    string_char_at_runner = read_text(
        ROOT / "test/differential/string-char-at/run.py", errors
    )
    for required_string_char_at_contract in (
        "-std=c11",
        "-Werror",
        "-pedantic",
        "-Wconversion",
        "-Wsign-conversion",
        "--toolchain",
        "run_eval_oracle",
        "render_server_pair",
        "-fsanitize=address,undefined",
        "hxc_string_char_at",
        "hxc_runtime=none",
        "toUpperCase:not-yet-admitted",
        "nm",
    ):
        if required_string_char_at_contract not in string_char_at_runner:
            errors.append(
                "String.charAt runner lost Eval/layout/runtime-policy/sanitizer evidence: "
                + required_string_char_at_contract
            )

    bytes_runtime_runner = read_text(
        ROOT / "test/differential/bytes-runtime/run.py", errors
    )
    for required_bytes_runtime_contract in (
        "-std=c11",
        "-Werror",
        "-pedantic",
        "-Wconversion",
        "-Wsign-conversion",
        "--toolchain",
        "--native-only",
        "run_eval_oracle",
        "-fsanitize=address,undefined",
        "hxc_bytes_ref_blit",
        "hxc_gc",
        "nm",
    ):
        if required_bytes_runtime_contract not in bytes_runtime_runner:
            errors.append(
                "Bytes runtime runner lost binary/ownership/selective-link evidence: "
                + required_bytes_runtime_contract
            )

    primitive_runner = read_text(ROOT / "test/primitive_semantics/run.py", errors)
    for required_primitive_flag in (
        "-std=c11",
        "-pedantic-errors",
        "-Werror",
        "-Wconversion",
        "-Wsign-conversion",
        "-fno-fast-math",
        "-O0",
        "-O2",
    ):
        if required_primitive_flag not in primitive_runner:
            errors.append(
                "primitive semantic runner lost strict flag "
                + required_primitive_flag
            )
    if "--native-only" not in primitive_runner:
        errors.append("primitive semantic runner must expose the native matrix seam")
    if (
        "command identity mismatch" not in primitive_runner
        or '"--version"' not in primitive_runner
    ):
        errors.append(
            "primitive semantic runner must verify required compiler-family identity"
        )

    body_runner = read_text(ROOT / "test/body_lowering/run.py", errors)
    for required_body_flag in (
        "-std=c11",
        "-pedantic-errors",
        "-Werror",
        "-Wconversion",
        "-Wsign-conversion",
        "-O0",
        "-O2",
    ):
        if required_body_flag not in body_runner:
            errors.append(
                "body-lowering native runner lost strict flag " + required_body_flag
            )
    if "--native-only" not in body_runner or "--toolchain" not in body_runner:
        errors.append("body-lowering runner must expose the required native matrix seam")
    if "command identity mismatch" not in body_runner or '"--version"' not in body_runner:
        errors.append(
            "body-lowering runner must verify required compiler-family identity"
        )

    function_runner = read_text(ROOT / "test/function_lowering/run.py", errors)
    for required_function_flag in (
        "-std=c11",
        "-pedantic-errors",
        "-Werror",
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
        "-O0",
        "-O2",
    ):
        if required_function_flag not in function_runner:
            errors.append(
                "function-lowering native runner lost strict flag "
                + required_function_flag
            )
    if "--native-only" not in function_runner or "--toolchain" not in function_runner:
        errors.append("function-lowering runner must expose the required native matrix seam")
    if "command identity" not in function_runner or '"--version"' not in function_runner:
        errors.append(
            "function-lowering runner must verify required compiler-family identity"
        )

    aggregate_runner = read_text(ROOT / "test/aggregate_lowering/run.py", errors)
    for required_aggregate_contract in (
        "C11_STRICT_FLAGS",
        "-std=c++17",
        "-pedantic",
        "-Werror",
        "-O0",
        "-O2",
        "run_c_fixture_corpus",
        "layout_consumer.cpp",
        "_Static_assert(",
    ):
        if required_aggregate_contract not in aggregate_runner:
            errors.append(
                "aggregate-lowering runner lost strict native/layout contract "
                + required_aggregate_contract
            )
    if "--native-only" not in aggregate_runner or "--toolchain" not in aggregate_runner:
        errors.append(
            "aggregate-lowering runner must expose the required native matrix seam"
        )
    if "compiler_identity" not in aggregate_runner or '"--version"' not in aggregate_runner:
        errors.append(
            "aggregate-lowering runner must verify required compiler-family identity"
        )

    class_runner = read_text(ROOT / "test/class_layout/run.py", errors)
    for required_class_contract in (
        "C11_STRICT_FLAGS",
        "-std=c++17",
        "-pedantic",
        "-Werror",
        "-O0",
        "-O2",
        "run_c_fixture_corpus",
        "layout_consumer.cpp",
        "_Static_assert(",
        "null-preserving-upcast",
        "analyzed-no-public-exports",
    ):
        if required_class_contract not in class_runner:
            errors.append(
                "class-layout runner lost strict semantic/native contract "
                + required_class_contract
            )
    if "--native-only" not in class_runner or "--toolchain" not in class_runner:
        errors.append("class-layout runner must expose the required native matrix seam")
    if "compiler_identity" not in class_runner or '"--version"' not in class_runner:
        errors.append(
            "class-layout runner must verify required compiler-family identity"
        )

    constructor_runner = read_text(ROOT / "test/constructor_lowering/run.py", errors)
    for required_constructor_contract in (
        "C11_STRICT_FLAGS",
        "-std=c++17",
        "-pedantic",
        "-Werror",
        "-O0",
        "-O2",
        "run_c_fixture_corpus",
        "constructor_header_cpp.cpp",
        "bounded-stack-construction",
        "failure=status(exception)",
        "reflaxe_c_constructor_lowering_report",
    ):
        if required_constructor_contract not in constructor_runner:
            errors.append(
                "constructor-lowering runner lost strict semantic/native contract "
                + required_constructor_contract
            )
    if "--native-only" not in constructor_runner or "--toolchain" not in constructor_runner:
        errors.append(
            "constructor-lowering runner must expose the required native matrix seam"
        )
    if "resolve_toolchains" not in constructor_runner:
        errors.append(
            "constructor-lowering runner must verify required compiler-family identity"
        )

    virtual_dispatch_runner = read_text(ROOT / "test/virtual_dispatch/run.py", errors)
    for required_virtual_dispatch_contract in (
        "C11_STRICT_FLAGS",
        "-std=c++17",
        "-pedantic",
        "-Werror",
        'for optimization in ("-O0", "-O2")',
        "run_c_fixture_corpus",
        "dispatch_header_cpp.cpp",
        "hxc.dispatch.json",
        "dispatch-report",
        "reflaxe_c_virtual_dispatch_report",
        "virtual-override-representation-mismatch",
        "reachable-class-vtables-and-per-interface-itables-only",
        "warm server after rejected override requests",
    ):
        if required_virtual_dispatch_contract not in virtual_dispatch_runner:
            errors.append(
                "virtual-dispatch runner lost strict semantic/native contract "
                + required_virtual_dispatch_contract
            )
    if (
        "--native-only" not in virtual_dispatch_runner
        or "--toolchain" not in virtual_dispatch_runner
    ):
        errors.append(
            "virtual-dispatch runner must expose the required native matrix seam"
        )
    if "resolve_toolchains" not in virtual_dispatch_runner:
        errors.append(
            "virtual-dispatch runner must verify required compiler-family identity"
        )

    enum_runner = read_text(ROOT / "test/enum_lowering/run.py", errors)
    for required_enum_contract in (
        "C11_STRICT_FLAGS",
        "-std=c++17",
        "-pedantic",
        "-Werror",
        "-O0",
        "-O2",
        "run_c_fixture_corpus",
        "layout_consumer.cpp",
        "_Static_assert(",
        "checked-abort",
        "payload-enum-equality-requires-structural-semantics",
        "check_recursive_collector_payload(requested_toolchain=args.toolchain)",
        "check_recursive_collector_observer(",
        "enum-recursive-collector-sanitized",
    ):
        if required_enum_contract not in enum_runner:
            errors.append(
                "enum-lowering runner lost strict semantic/native contract "
                + required_enum_contract
            )
    if "--native-only" not in enum_runner or "--toolchain" not in enum_runner:
        errors.append(
            "enum-lowering runner must expose the required native matrix seam"
        )
    if "compiler_identity" not in enum_runner or '"--version"' not in enum_runner:
        errors.append(
            "enum-lowering runner must verify required compiler-family identity"
        )

    generic_runner = read_text(ROOT / "test/generic_specialization/run.py", errors)
    for required_generic_contract in (
        "STRICT_FLAGS",
        "-std=c11",
        "-pedantic-errors",
        "-Werror",
        'for optimization in ("O0", "O2")',
        "hxc.specializations.json",
        "generic-specialization-budget:64",
        "generic-specialization-code-size-budget",
        "hashlib.sha256(emitted_definition)",
        "check_server_isolation",
        "check_conditional_sidecar_ownership",
    ):
        if required_generic_contract not in generic_runner:
            errors.append(
                "generic-specialization runner lost bounded semantic/native contract "
                + required_generic_contract
            )
    if "--native-only" not in generic_runner or "--toolchain" not in generic_runner:
        errors.append(
            "generic-specialization runner must expose the required native matrix seam"
        )
    compiler_discovery = read_text(
        ROOT / "scripts/test/compiler_discovery.py", errors
    )
    shared_generic_compiler_identity = (
        "from scripts.test.compiler_discovery import compiler_family, resolve_compiler"
        in generic_runner
        and "def compiler_family" in compiler_discovery
        and "def resolve_compiler" in compiler_discovery
        and '"--version"' in compiler_discovery
        and 'base = "g++" if language == "c++" else "gcc"' in compiler_discovery
    )
    local_generic_compiler_identity = (
        "def compiler_family" in generic_runner and '"--version"' in generic_runner
    )
    if not (shared_generic_compiler_identity or local_generic_compiler_identity):
        errors.append(
            "generic-specialization runner must verify required compiler-family identity"
        )

    vector_list_runner = read_text(
        ROOT / "test/differential/vector-list/run.py", errors
    )
    for required_vector_list_toolchain_contract in (
        "from scripts.test.compiler_discovery import resolve_compiler",
        'resolve_compiler(family, "c++")',
        'choices=("auto", *TOOLCHAINS)',
        "toolchain.cpp_compiler",
    ):
        if required_vector_list_toolchain_contract not in vector_list_runner:
            errors.append(
                "Vector/List runner lost identity-matching C/C++ toolchain contract "
                + required_vector_list_toolchain_contract
            )

    evaluation_runner = read_text(ROOT / "test/evaluation_order/run.py", errors)
    for required_evaluation_flag in (
        "-std=c11",
        "-pedantic-errors",
        "-Werror",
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
        "-O0",
        "-O2",
    ):
        if required_evaluation_flag not in evaluation_runner:
            errors.append(
                "evaluation-order native runner lost strict flag "
                + required_evaluation_flag
            )
    if "--native-only" not in evaluation_runner or "--toolchain" not in evaluation_runner:
        errors.append("evaluation-order runner must expose the required native matrix seam")
    if "compiler_identity" not in evaluation_runner or '"--version"' not in evaluation_runner:
        errors.append(
            "evaluation-order runner must verify required compiler-family identity"
        )

    static_initialization_runner = read_text(
        ROOT / "test/static_initialization/run.py", errors
    )
    for required_static_initialization_flag in (
        "-std=c11",
        "-pedantic-errors",
        "-Werror",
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
        "-O0",
        "-O2",
    ):
        if required_static_initialization_flag not in static_initialization_runner:
            errors.append(
                "static-initialization native runner lost strict flag "
                + required_static_initialization_flag
            )
    if (
        "--native-only" not in static_initialization_runner
        or "--toolchain" not in static_initialization_runner
    ):
        errors.append(
            "static-initialization runner must expose the required native matrix seam"
        )
    if (
        "compiler_identity" not in static_initialization_runner
        or '"--version"' not in static_initialization_runner
    ):
        errors.append(
            "static-initialization runner must verify required compiler-family identity"
        )

    arithmetic_runner = read_text(ROOT / "test/arithmetic_semantics/run.py", errors)
    for required_arithmetic_flag in (
        "-std=c11",
        "-pedantic-errors",
        "-Werror",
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
        "-fsanitize=undefined,float-divide-by-zero",
        "-O0",
        "-O2",
    ):
        if required_arithmetic_flag not in arithmetic_runner:
            errors.append(
                "arithmetic semantic native runner lost strict flag "
                + required_arithmetic_flag
            )
    if "--native-only" not in arithmetic_runner or "--toolchain" not in arithmetic_runner:
        errors.append("arithmetic semantic runner must expose the required native matrix seam")
    if "compiler_identity" not in arithmetic_runner or '"--version"' not in arithmetic_runner:
        errors.append(
            "arithmetic semantic runner must verify required compiler-family identity"
        )

    primitive_differential_runner = read_text(
        ROOT / "test/primitive_differential/run.py", errors
    )
    for required_primitive_differential_contract in (
        "SplitMix64",
        "splitmix64-v1",
        "host-dependent-int32",
        "minimize_first_mismatch",
        "primitive-divergences.json",
        "run_c_fixture_corpus",
        "-fsanitize=address,undefined",
        "-O0",
        "-O2",
        "--native-only",
        "--toolchain",
    ):
        if required_primitive_differential_contract not in primitive_differential_runner:
            errors.append(
                "primitive differential runner lost reproducibility/sanitizer contract: "
                + required_primitive_differential_contract
            )

    span_runner = read_text(ROOT / "test/span_lowering/run.py", errors)
    for required_span_flag in (
        "-std=c11",
        "-pedantic-errors",
        "-Werror",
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
        "-O0",
        "-O2",
    ):
        if required_span_flag not in span_runner:
            errors.append(
                "span-lowering native runner lost strict flag " + required_span_flag
            )
    if "--native-only" not in span_runner or "--toolchain" not in span_runner:
        errors.append("span-lowering runner must expose the required native matrix seam")
    if "compiler_identity" not in span_runner or '"--version"' not in span_runner:
        errors.append(
            "span-lowering runner must verify required compiler-family identity"
        )

    return errors


def main() -> int:
    errors = validate()
    if errors:
        for error in errors:
            print(f"ci-policy: ERROR: {error}", file=sys.stderr)
        return 1
    print("ci-policy: OK")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
