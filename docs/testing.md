# Behavior, fixture, and product-surface test policy

This document is the human-readable contract for HXC-COMP-014, HXC-QA-001,
and HXC-QA-007. The machine-readable join point is
[`fixture-taxonomy.json`](specs/fixture-taxonomy.json); individual cases
use [`fixture-case.schema.json`](specs/fixture-case.schema.json). Claim-bearing
evidence is indexed separately by
[`test-surface-scorecards.json`](specs/test-surface-scorecards.json). The
capability manifest remains the authority for whether a product capability is
implemented, experimental, scaffold-only, or unsupported.

The taxonomy describes evidence. It does not promote a seed into a supported
compiler capability. Direct HxcIR/C AST fixtures and independent native C/C++
inputs do not prove typed-Haxe lowering. The body-lowering suite is narrower
real TypedExpr-to-HxcIR/C evidence. The function-lowering suite extends it to a
production-emitted primitive private header/source/entry project. The
evaluation-order suite now adds E2.T06 primitive statement/control-flow
evidence; the arithmetic suite adds generated UB-safe operation, sanitizer,
and optimized-shape evidence. The primitive-differential suite adds a
reproducible generated corpus, exact Eval comparison, mismatch reduction,
ledgered target refinements, and combined ASan/UBSan evidence. The span suite
adds literal and bounded zero-initialized fixed storage, local mutable/const
views, size/bounds policy, and runtime-free exact-width iteration evidence.
The aggregate suite adds real closed-record structural deduplication, ordered
construction, explicit copy/address semantics, private layout assertions, and
independent C/C++17 layout agreement.
The enum suite adds real fieldless and payload enum lowering, checked exhaustive
tag operations, bounded concrete primitive specialization, finite recursive
local layout, and independent C/C++17 layout agreement.
The class-layout suite adds private nominal structs, embedded base prefixes,
explicit nullable-reference checks, inherited field access, identity, safe
upcasts, structural assertions, and independent C/C++17 layout agreement.
The constructor-lowering suite adds real `new`/`super`/field/body ordering,
default automatic storage, ordinary C constructor functions, trivial-chain
elision, status propagation, partial-initialization cleanup, fresh managed
record arguments with separate caller/callee ownership, escape/cycle negatives,
and strict C11/C++17 native evidence. Its focused
`test:constructor-managed-record-argument` command proves named, immediate,
inline-child, `super`, collector-managed, and throwing paths without rebuilding
unrelated constructor families.
The virtual-dispatch suite adds reachable ordinary instance methods,
direct-call preservation, deterministic hierarchy slots, root-only minimal
tables, representation-checked override adapters, a production explanation
sidecar, and runtime-free strict C11/C++17 evidence.
The direct-import suite adds exact header-owned scalar/typedef/enum/constant and
by-value struct calls, structural field access, allocation-free literal
`CString` borrowing, reached-only build facts, compiled ABI probes, and
runtime-free strict C11 evidence.
The Raylib provisioning suite composes that bounded compiler slice with an
immutable Raylib 6.0 source authority. It adds adversarial archive and
pkg-config checks, five neutral build-plan snapshots, real Linux/macOS/Windows
compile/link jobs, and one deterministic Linux memory/software lane that runs
both the focused binding probe and Caxecraft's real movement/edit application
pilot. Isolated GCC and Clang variants compile every generated game C file and
the final link with address and undefined-behavior checks enabled.
The fixture-local extern subset is integration evidence, not yet the public
RaylibHx raw binding.
The generic-specialization suite adds full semantic-key sharing, closed
primitive/function/enum instances, closed generic class and abstract owners,
recursive worklist closure, bounded code-size reporting, exact
dynamic/open/multiple-target/budget rejection, and runtime-free strict-C11
execution.
The runtime-feature suite
adds deterministic graph/policy, selective provisional native-seed packaging,
and the exact compiler-selected literal-output closure. The string-runtime suite
adds a bounded native UTF-8/scalar/CString contract plus an Eval differential
trace. The array-runtime suite adds bounded native primitive/reference growth,
aliasing, lifecycle, and failure evidence plus a common Eval mutation trace.
The Vector/List differential composes those layers through unchanged pinned
Haxe source. It proves typed List nodes, mutation during traversal, the Vector
Array carrier, closed owner and constructor report identity, deterministic
project layouts, strict native execution, C++ header consumption, and
sanitizers.
The string-char-at suite adds the first ordinary-Haxe scalar String method. It
compares ASCII, a non-BMP character, embedded NUL, empty input, and invalid
indices with Eval; then it checks split/package/unity output, exact
allocation-free runtime selection, strict optimized C, and sanitizers. Its
negative case proves that an unsupported neighboring String method stops at
the String intrinsic boundary instead of being mistaken for a virtual class
call.
The string-null suite proves Haxe's default reference-null behavior rather
than treating explicit `Null<String>` as a separate wrapper. It checks that
plain and explicitly nullable Strings cross calls and returns with one carrier,
that null remains different from the empty String, and that nominal abstracts
keep the same semantics. It also switches over a String-backed enum abstract
stored in a record, proving one-time subject evaluation, ordered content
comparison, a default branch, and a fail-stop edge for forged values in a
default-free exhaustive switch. Eval, HxcIR, strict C11, C++17 header
consumers, layout/discovery determinism, and sanitizers cover the positive
path; a nearby unsupported String-producing method remains fail-closed.
The enum suite also carries a nominal abstract-over-String literal through
construction, copy, projection, and content equality. The string-output suite
adds the narrow generated-Haxe output proof. It checks literal
`Sys.println`/default `trace`, statically typed borrowed and freshly managed
String values, one-time evaluation, and cleanup on success or output failure.
The separate `npm run test:typed-output` command covers Int/Bool/Float formatting
and direct or nested String conditionals. It compares independently specified
bytes with Eval and strict native C at O0/O2, then runs sanitizers.
Both commands run in the core CI shard; the existing output deadline stays unchanged.
It does not claim Dynamic formatting or general
`Sys.print`. The declared `examples/hello` product proof composes that
same reusable compiler slice into the first ordinary Haxe-to-C executable. The
declared `examples/caxecraft` domain proof adds a realistic 16 KiB finite voxel
world, deterministic terrain/edits/DDA/fixed-step collision, a shared Eval
oracle, 32 seeded properties, cold/reversed/locale/warm-server determinism, and
allocation-free strict/sanitized generated C. The dedicated `project-layout`
suite proves that default source-shaped split output, package-coalesced output,
and optional unity output come from one semantic/declaration plan, have exact
manifests, remain deterministic across request variants, compile with
GCC/Clang, and clean stale owned files without deleting a user file. It also
distinguishes embedded/native hard header edges from forward-declarable
prototype/`extern` soft edges with a C-valid mixed cycle. None proves broader language,
standard-library, public ABI, general String, or general `hxrt` support.

## Canonical lanes

| Lane | Canonical directory | Required evidence | Current state |
| --- | --- | --- | --- |
| Positive | `test/positive/` | Success exit plus exact semantic assertions and declared artifacts/effects | Active through mapped M0/E3/E6 suites and the declared hello and Caxecraft-domain examples, including primitive body, static-function, aggregate, class-layout/constructor/virtual dispatch, direct C import, locked Raylib provisioning, enum, generic specialization, evaluation-order, arithmetic/differential, fixed-array/span, generated-C project layouts, and literal-output lowering |
| Negative | `test/negative/` | Failure exit, stable diagnostic ID/essential fields/source span, and no plausible output | Active through exact `HXC1001`/`HXC3000` unsupported boundaries including body/signature/argument, aggregate/class/constructor/dispatch/enum/generic/span/string forms, malformed direct imports, fail-closed Raylib authorities, and invalid build configuration |
| AST/IR | `test/ast/` | Deterministic structural model, validator result, and native compile/run when C is produced | Active through `c_ast`, `declaration_plan`, `project_emitter`, `hxc_ir`, and lowering snapshots |
| Snapshot | `test/snapshot/` | Byte-exact text or semantic JSON, deterministic rerender, and reviewable diff | Active; existing focused trees plus the hello and source-shaped Caxecraft generated baselines are mapped explicitly |
| Runtime | `test/runtime/` | Exit/stdout/stderr, runtime-plan effects, strict native build, and sanitizers where eligible | Runtime-free generated-body/span/direct-import/Caxecraft execution, a zero-`hxrt` Raylib integration plan plus real headless CI execution, fixed arithmetic UBSan, seeded primitive/Caxecraft ASan/UBSan, selective native-seed packages, allocator/string/array native contracts, generated literal output, and the hello executable |
| Differential | `test/differential/` | Named oracle, normalized oracle/target traces, deterministic seed, and allowed normalizations | Active for evaluation order, fixed and seeded arithmetic, static initialization, native string scalars and array mutation, generated literal output, exact hello stdout, and exact Caxecraft domain traces against pinned Haxe oracles |
| ABI | `test/abi/` | Headers, symbols/layouts, ownership/calling convention, and external consumers | Hardened internal allocator, array lifecycle, borrowed/owned CString seeds, and compiled pointlib import layout/constant probes plus independent C++ interop seed; no generated public ABI |
| Performance | `test/performance/` | Versioned measurements, units, inputs/toolchain/hardware/variance, baseline, and budget decision | Contract only |

The canonical directories are stable homes for new cases. Existing focused
suites stay in their current paths and are mapped by the catalog; moving them
would create noise without improving their evidence.

The exhaustive reference lane, focused developer shards, isolated GitHub
matrix, timeout policy, safe/unsafe parallelism rules, and measured optimization
sequence are documented in [test feedback-loop and CI performance](test-performance.md).
Speed changes must preserve every evidence lane and the central snapshot
ownership contract described below.

The mapped `diagnostics` suite is both positive and negative policy evidence.
It compares the typed Haxe definitions with the machine catalog, validates two
byte-identical structured renders, and proves that unregistered IDs, absolute
paths, and forbidden severity changes are rejected. It asserts stable IDs and
essential fields rather than treating complete prose as an API. See
[diagnostic contract](diagnostics.md).

## Case contract

A new case contains `case.json` conforming to the checked-in case schema. It
declares:

- a stable ID, role (`fixture` or `example`), lane, and current status;
- every Haxe/native/config source input;
- an argument-array runner command, case-relative working directory, timeout,
  and whether network access is required;
- the exact expected exit code;
- at least one semantic assertion: stdout, stderr, diagnostic IDs, artifacts,
  runtime plan, oracle output, or metrics.

For meaningful new or changed behavior, record the scenario before broad
automation. A Bead acceptance section, case manifest, or durable implementation
note must name the preconditions and input, action or compilation path,
observable result, error or edge behavior, owning product surface, and exact
claim protected. Given/When/Then wording is welcome when it helps a reader, but
this repository has no need for a separate Gherkin or Cucumber stack.

The implementation loop then starts at the lowest layer that can still expose
the defect:

1. identify the smallest faithful semantic owner;
2. run the new or identified regression and record that it is red for the
   intended reason;
3. implement the behavior, make that owner green, and refactor;
4. run the next broader contract that crosses a different real boundary.

Record the pre-fix command and concise failure in the Bead or pull request. A
separate red commit is optional. A setup failure, unrelated timeout, or failure
from a different unsupported feature is not red-state evidence for the claimed
behavior.

Every new or materially revised expectation also names its independent source:
a specification, manually authored minimum, pinned differential reference,
invariant or metamorphic property, reviewed golden with provenance, or real
consumer observation. Never use the implementation under test to generate both
actual and expected values, copy its algorithm into the assertion, or refresh a
snapshot without reviewing the semantic change. The optional
`behaviorScenario`, `oracleProvenance`, and `tracerBullet` case fields make this
record executable when a case is the durable owner; every declared example is
required to provide the applicable scenario and provenance fields.

Start a new capability with one narrow tracer bullet through authored Haxe,
haxe.c, generated C, the primary strict compiler, and a real runtime or system
observer. Expand focused positive and negative permutations only after that
path works. A high-level failure found later receives a focused deterministic
regression when a stable lower owner exists, while the representative real
boundary remains. This “double lock” is not duplicate testing: one test
diagnoses the semantic rule and the other proves that the cross-language
contract is still connected.

## Tier-1 platform qualification

`npm run test:platform-matrix` checks the release-blocking platform plan without
starting remote builds. The plan has eight exact lanes: Linux on x86_64 and
aarch64 with GCC and Clang, macOS on arm64 and x86_64 with Apple Clang, Windows
on x86_64 with clang-cl, and an emulated Cortex-M3 lane with GNU Arm Embedded
GCC. The JSON file in `docs/specs` owns these facts. The workflow does not keep
a second hand-written list.

Each CI lane first checks that its runner matches the planned operating system
and architecture. Hosted lanes compile, link, and run native C, and consume a
checked C ABI from C++. Linux also runs the required sanitizers. Windows makes
both static and dynamic libraries. The Cortex-M lane cross-compiles and links a
freestanding image, checks its linker map and reset symbol, and runs it with
QEMU semihosting.

Every lane uploads one normalized report. The aggregate job requires exactly
one passing report for every planned lane and requires one source revision in
all reports. It then archives `hxc-platform-matrix.json` as release metadata.
A cross-compile report cannot satisfy a native-run duty, and a missing job or
artifact makes the aggregate fail.

## Product-surface scorecards

Five scorecards keep independent claims from borrowing each other's green
results:

| Product surface | Current scorecard status | Boundary that must remain independent |
| --- | --- | --- |
| Explicitly admitted Haxe-to-C slices | Admitted slices only | Typed Haxe, lowering, strict C build, and runtime evidence do not imply general Haxe conformance. |
| C ABI, native/metal, and foreign functions | Partial | Native consumers do not imply generated public ABI, bindgen, or platform support. |
| Runtime, memory, ownership, and lifetime | Partial | Generated text or semantic parity does not replace native execution and applicable sanitizer/failure-path evidence. |
| Toolchain, architecture, and platform portability | Partial | One host, compiler family, sanitizer, or cross-compile does not qualify an ADR 0007 support tuple. |
| Diagnostics, source mapping, and downstream programs | Partial | Stable diagnostics or one example do not imply a CLI, general source maps, packages, or every planned flagship path. |

The machine guard requires exactly these five IDs, validates every referenced
capability, stable Beads owner, evidence path, focused/vertical/R3 package
script, strict field set, and canonical full-backstop command. The planner loads
its product-surface and R3 owner mappings from this same file; it does not infer
claims from script names. Each evidence record says both what it proves and what
it does not prove. A surface may cite the capability manifest, but may not
override its status.

Portfolio ranges are review prompts inside an admitted slice, never quotas.
Keep a broad focused semantic and diagnostic base, substantial real
Haxe-to-C-to-native integration, and selected sanitizer, platform, and
downstream system lanes. Unsupported language areas remain capability gaps,
not missing unit-test volume. Formatting, typing, schema, freshness, workflow,
security, and other static policy checks sit outside any behavior-layer ratio.
Review unique failure yield, escaped defects, diagnosis time, claim coverage,
selector misses, and high-level failures converted to focused regressions—not
assertion count or CI minutes alone.

Compiler representation, runtime, ABI, package publication, security,
migration, and public-claim changes require a review pass distinct from
implementation. Record whether the reviewer challenged assertion sensitivity,
oracle independence, negative cases, mocked boundaries, selector omissions,
scorecard leakage, and overbroad claims, plus the disposition of every finding.

Runners execute from the declared working directory, default to no network,
use bounded timeouts, preserve stdout/stderr/exit status separately, and never
silently skip a required toolchain. Normalization is permitted only when the
case names the field and the underlying Haxe contract permits it.

Expected outputs are owned by the test case, not by generated-output caches.
Generated scratch/output trees stay ignored. A snapshot asserts source shape;
runtime or differential behavior requires its own lane assertion as well.

## Test logic and host orchestration

Put a product's correctness assertions in the language that implements the
product. For Caxecraft, Haxe tests decide whether water spreads correctly,
inventory transfers preserve items, a parser rejects malformed data, or a
scenario reaches the intended state. Reachable target-neutral tests run on
Eval and through haxe.c so the two executions can be compared without teaching
the host runner the game rule a second time.

A host runner coordinates tools that the program under test cannot yet own. It
may create isolated temporary roots, invoke Haxe and native compilers, enforce
timeouts, run sanitizers, capture process output, or drive a window. It checks
a small closed result protocol and process-level facts; it does not recompute
the expected product state. Caxecraft uses the shared
`examples/caxecraft/run_haxe_c_test.py` runner for focused Haxe-authored cases
instead of adding one Python semantics runner per mechanic.
The inventory, gameplay, editor, CaxeFlow, CaxeMap model, and CaxeMap
determinism commands all route through that runner. Their npm names remain
separate because each is still a useful focused behavior owner; separate
Python files are not needed to preserve that selection.
Its default selects one available compiler to keep the local loop short. When a
host exposes a second compiler under a versioned name, pass it explicitly—for
example, `python3 examples/caxecraft/run_haxe_c_test.py aquatics --cc gcc-16`.
The exhaustive CI lanes still own the required identity-checked GCC/Clang
matrix.

These roles provide different evidence:

- a Haxe unit or property test proves the reusable rule directly;
- Eval/native differential execution detects target disagreements;
- a small independent C harness proves the generated calling boundary;
- sanitizers detect invalid memory and undefined C behavior;
- a PilotScript journey proves that representative behavior is connected in
  the real interactive game;
- a generated-C snapshot proves intended compiler structure, not gameplay.

Do not require a full graphical build merely to diagnose a pure simulation
rule, and do not claim a playable feature from a unit test. Keep both the fast
owner test and the narrowest end-to-end path that proves the layers work
together.

## Snapshot workflow

The normal exhaustive toolchain runs each focused owner once, then validates
the complete registry/package/canonical-sequence relationship without another
compiler render:

```sh
npm run snapshots:catalog
```

Independently re-render and check every registered expected tree without
writing:

```sh
npm run snapshots:check
```

Regenerate one suite intentionally:

```sh
npm run snapshots:update -- --suite c-ast
```

After writing, the updater normally invokes the suite's ordinary runner. A
cataloged `snapshotValidationRunner` may provide a narrower post-update command
for an unusually expensive suite when the updater has already rendered it
twice. That command must still regenerate and compare the written bytes and run
the edit-time semantic/native evidence; it never replaces the ordinary full
runner in the canonical toolchain or hosted CI.

An intentional full refresh requires the visibly broader command:

```sh
npm run snapshots:update -- --all
```

The updater renders twice, rejects nondeterministic output, prints a unified
semantic diff before any write, and then updates only catalog-owned expected
roots with per-file atomic replacements. JSON comparisons ignore object-key
formatting but display a canonical structural diff. C, headers, and HxcIR remain
exact text. Stale files
inside a managed expected root are shown as deletions. Update mode refuses to
run when `CI` is set.

Never hand-edit an expected file merely to make a failure disappear. Review the
printed semantic change, update through the command, inspect `git diff`, and run
the owning suite plus every required native/oracle gate. CI only checks; it
never blesses output.

The required Governance lane uses the first path because every focused suite
has already generated and compared its own bytes. The full cold path runs when
snapshot infrastructure or a focused runner changes, weekly, and by manual
GitHub dispatch. The catalog guard fails on a
missing or duplicate focused owner, absent or overlapping expected roots,
catalog/generator drift, or a canonical sequence that omits an owner. See
[test feedback-loop and CI performance](test-performance.md) for the executable
de-duplication and timing contract.

The registered snapshot selectors are:

- `bootstrap`
- `hxc-configuration`
- `typed-c`
- `c-import`
- `raylib-provisioning`
- `typed-ast`
- `c-ast`
- `declaration-plan`
- `symbol-registry`
- `project-emitter`
- `hxc-ir`
- `primitive-semantics`
- `stdlib-ledger`
- `body-lowering`
- `function-lowering`
- `aggregate-lowering`
- `class-layout`
- `constructor-lowering`
- `virtual-dispatch`
- `enum-lowering`
- `generic-specialization`
- `evaluation-order`
- `static-initialization`
- `arithmetic-semantics`
- `primitive-differential`
- `runtime-feature-graph`
- `string-output`
- `hello`
- `caxecraft-domain`
- `span-lowering`

List them from the executable registry with:

```sh
python3 scripts/test/snapshots.py --list
```

The `typed-ast` suite is the compile-backed frontend boundary. It captures real
custom-target input, classifies modules/declarations/externs/typedefs/abstracts,
metadata, fields, expressions, and the entry point, and compares forward,
reversed, repeated, cold, and compiler-server reports. Its expected JSON is a
pre-body-lowering inventory; it does not itself prove HxcIR or C lowering. The
internal report and reverse-order defines are test/diagnostic seams, not
user-facing compiler configuration. See [typed-AST input boundary](typed-ast-input.md).

`test/c_ast` is the direct AST fixture-compiler and native round-trip boundary.
One typed Haxe macro constructs declarations, precedence expressions,
initializers, control flow, an explicit GNU-attribute unit, and a guarded
header/source/consumer project, then writes the complete tree through Reflaxe
ownership. Two unrelated absolute output roots must be byte-identical and match
the centrally owned snapshots. The canonical case is
`test/ast/c-ast-roundtrip/case.json`.

The shared `scripts/test/c_fixture_harness.py` consumes closed project records,
never shell command strings. It verifies the requested `gcc` or `clang`
identity, compiles each source independently with the strict C11 warning floor,
links, runs, and captures a schema-1 report containing the compiler version,
normalized argument arrays, input hashes, exit codes, stdout, and stderr. Save
that report explicitly when reproducing a native result:

```sh
python3 test/c_ast/run.py --toolchain clang --report /tmp/c-ast-report.json
python3 test/c_ast/run.py --native-only --toolchain gcc
```

`--native-only` consumes the checked-in AST outputs and is the entry used by
the required native matrix. Local `auto` mode runs every available
identity-matching family and requires at least one. Report normalization names
only `${CC}`, `${FIXTURE_ROOT}`, `${BUILD_ROOT}`, and `${REPOSITORY_ROOT}`;
native compiler versions remain deliberately factual. This harness is reusable
by later lowering suites, but direct AST construction still proves no
typed-Haxe lowering semantics.

`test/primitive_semantics` is the focused positive/snapshot contract for
ADR 0008. A typed initialization macro classifies real pinned-compiler fields
in portable and metal, while a second typed fixture renders the exact mapping,
conversion, floating, nullability, and zero-runtime table twice. Its independent
strict-C11 probe runs under available GCC and Clang at O0/O2. That probe proves
the accepted algorithms and target prerequisites only; it is not generated
Haxe output. E2.T02 separately wires the admitted primitives into real bodies.
See the
[primitive semantic contract](primitive-semantics.md).

`test/stdlib_ledger` is the focused positive/negative/snapshot contract for the
pinned standard-library inventory. It renders the real C common surface and the
separately labeled thread/atomic declaration-only surface twice, then requires
exactly one ownership rule for every applicable source module and a stable row
for every public typed API. In-memory negatives reject missing or overlapping
ownership, stale exact overrides, unknown runtime features, missing diagnostic
policy, and evidence-free partial/conformant status. The central snapshot owner
manages both the semantic JSON authority and exact generated CSV. This is
ownership and drift evidence, not generated-C stdlib behavior. See the
[standard-library ledger](stdlib-ledger.md).

`test/body_lowering` is the focused positive/negative/snapshot/runtime suite for
the first real pinned-Haxe `TypedExpr -> HxcIR -> structural C` path. It renders
twice, reverses discovery order, compares portable and metal, asserts exact
source spans and shadow-safe finalized names, and compiles/runs both optional
line-mapped and ordinary strict C11 at O0/O2. Unsupported bodies fail at the
first typed node with `HXC1001`; an admitted production body now emits the
runtime-free E2.T03 project. See
[primitive function-body lowering](body-lowering.md).

`test/function_lowering` is the focused positive/negative/snapshot/runtime suite
for typed primitive parameters, initialized local carriers for the parameters
ordinary Haxe reassigns, unchanged direct values for read-only parameters,
explicit HxcIR conversion/call order, direct static calls, direct self-tail
lowering, mutually recursive source partitioning, recursive prototype planning,
and executable entry emission. It
checks deterministic portable/metal renders, compile-time completion of direct
optional/default calls across primitive/string/record/enum/class-safe values,
scoped rest `HXC1001`, byte-identical production roots, explicit
`hxc_runtime=none`, warm-server determinism, sanitizer execution, analyzed
empty runtime/ABI/stdlib sidecars, and no `hxrt` artifact or symbol. Required CI
lanes compile and run its checked-in and production-generated strict C under GCC
and Clang. See [static function lowering](function-lowering.md).

`test/aggregate_lowering` is the focused E3.T01
positive/negative/snapshot/runtime suite. Two differently ordered aliases must
deduplicate to one C struct, nested records must emit dependency-first, and
object-literal effects must remain in source order before canonical named
construction. HxcIR snapshots distinguish by-value local copies, parameter
projections, and local field address/dereference. Generated private layout
assertions compile under strict C11, while an independent C provider and C++17
consumer compare exact size, alignment, offsets, and copies at O0/O2 under
GCC/G++ and Clang/Clang++. Production roots are byte-identical and runtime-free;
identity/equality, mutation, `Void`, `Dynamic`, and metal packed-layout cases fail
closed without artifacts. See [closed anonymous-record
lowering](aggregate-lowering.md).

`test/class_layout` is the focused E3.T04
positive/negative/snapshot/runtime suite. Ordinary non-generic classes receive
private concrete C structs with source-order own fields and a real first base
subobject; empty roots receive only the strict-C anchor needed to make storage
complete. HxcIR records nullable class pointers, same-block checked null proofs,
inherited field places, identity operations, and explicit representation-safe
upcasts. Generated structural assertions compile under strict C11, while an
independent C provider and C++17 consumer compare size, alignment, offsets,
base paths, field behavior, null preservation, and identity at O0/O2 under
GCC/G++ and Clang/Clang++. Production roots are deterministic and runtime-free
across portable, metal, and explicit runtime-none policies, retain no public
ABI exports, and fail closed on interfaces, generic classes, and downcasts.
See [concrete class instance layouts](class-layout.md).

`test/constructor_lowering` is the focused E3.T05
positive/negative/snapshot/runtime suite. It compares pinned-Haxe Eval order
with generated strict C, checks default automatic storage and ordinary private
constructor calls, proves trivial-chain elision, and validates explicit status
propagation plus reverse partial-initialization cleanup. Repeated, reversed,
portable, metal, and runtime-none builds remain byte-identical and runtime-free;
escape, cycle, conditional, native-layout, and generic boundaries fail closed.
Interface instantiation is rejected by Haxe before target lowering.
See [bounded constructor lowering](constructor-lowering.md).

`test/virtual_dispatch` is the focused E3.T06
positive/negative/snapshot/runtime suite. It discovers ordinary instance
methods from real typed calls, preserves final/private/metadata/`super` calls
as direct C calls, and emits only the one reachable hierarchy slot plus tables
for the two constructed dynamic classes. Schema-8 HxcIR retains the root
layout, table binding, receiver, and call dispatch; the conditional
`hxc.dispatch.json` sidecar explains every choice and finalized adapter.
Repeated cold builds, reversed typed modules, another locale, portable,
metal, explicit runtime-none, and a warm compiler server before and after two
rejected overrides remain deterministic and runtime-free. Exact `HXC1001`
fixtures prove that a covariant child-interface return and a contravariant
argument cannot enter incompatible C function-pointer slots. Generated C
runs under identity-verified GCC and Clang at O0/O2, and the private header
compiles as C++17. See [closed-world virtual dispatch](virtual-dispatch.md).

`test/enum_lowering` is the focused E3.T02
positive/negative/snapshot/runtime suite. It distinguishes native fieldless
enums from payload tagged unions, emits two concrete primitive generic
instances, preserves constructor operand order, and records checked projection
plus exhaustive tag-switch edges in schema-28 HxcIR. Recursive values use
allocator-backed uniquely owned tree edges, and closed records compose managed
enum fields through explicit retain/release helpers. Cycle-capable graphs,
unsupported reference payloads, and non-exhaustive source patterns fail closed
without artifacts.
Generated private layout assertions compile under strict C11; independent C
and C++17 consumers verify tags, size, alignment, offsets, construction, and
recursive layout at O0/O2 under GCC/G++ and Clang/Clang++. Unmanaged enum
programs remain runtime-free. The managed fixture also selects fresh and
borrowed collector-bearing enum values through zero-initialized,
tag-aware-rooted carriers. It covers a direct conditional and a
value-producing switch whose early return makes Haxe expose a separate result
local. It proves dependency-closed runtime selection,
normal/reversed/cold/warm-server determinism, unity/split/package execution,
and AddressSanitizer plus UndefinedBehaviorSanitizer. See [Haxe enum
lowering](enum-lowering.md).

`test/generic_specialization` is the focused E3.T03
positive/negative/snapshot/runtime suite. A real typed program shares
typedef-equivalent `identity<Int>` calls, keeps all four admitted primitive
families distinct, records a two-argument key, discovers nested and recursive
generic calls, and records a
generic enum instance plus its finite same-nominal nested instance. Its schema-2 report proves full-key/digest identity, sorted merged
source reasons, recursion, isolated function bytes and hashes, conservative
specialized enum declaration/assertion bytes, payload totals, and the
64/64/524,288 hard limits. An unrelated ordinary enum cannot consume that
specialization budget.
Separate `Box<Int>`/`Box<Payload>` fixtures prove closed class layouts,
constructors, and methods even when calls are discovered before construction.
`FirstBox<Int>` proves that a generic abstract implementation retains its owner
argument over an Array carrier. A reachable generic base and child reject the
provisional direct call because the method has two effective targets; the
compiler does not depend on graph traversal order.
Repeated isolated roots, reversed typed modules, another locale, a warm
compiler server before and after rejection, and portable/metal/runtime-none
payloads must be byte-identical; a successful non-generic same-root replacement
must remove the stale sidecar. Exact
`HXC1001` fixtures cover `Dynamic`, an unbound phantom parameter,
non-stationary function and type graphs reaching their count budgets, and
the code-size threshold without output. The generated
runtime-free project compiles and runs under strict GCC and Clang at O0/O2. See
[deterministic generic
specialization](generic-specialization.md).

The suite also protects the small facts that the compiler remembers about a
declaration during one compilation. One probe compares every remembered fact
with a fresh read. It includes a method type parameter and a constant type
argument that print the same name as a class, and asks in both orders. A warm-server case turns a class into an interface and
back between requests, and each request must judge the current source.

`test/evaluation_order` is the focused positive/snapshot/runtime/differential
suite for E2.T04 and E2.T06. It proves source-backed call arguments,
assignments, primitive static fields, lazy Boolean operators, value ternaries,
statement `if`/`else`, nested pre/post-test loops, range-loop preprocessing,
innermost `break`/`continue`, `Int` statement/value switches, and unsigned
prefix/postfix increments through explicit HxcIR and structural C. It asserts
that every C switch arm jumps to a typed target, each subject executes once,
and the production value-switch carrier cannot expose uninitialized storage.
It checks the pre-existing general indexed compound-assignment HxcIR separately
from the narrow fixed-array/span source slice, verifies the stable-value
temporary proof, compares an Eval oracle with generated projects across both
required and skipped lazy operands, and runs strict GCC/Clang at O0/O2 with a
positive zero-runtime plan.
See [explicit evaluation
order](evaluation-order.md).

`test/static_initialization` is the focused
positive/negative/snapshot/runtime/differential suite for E2.T09. Its lexically
reversed three-class graph proves source-positioned dependency reasons,
dependency-first type order, class-before-field phases, field source order,
deferred HxcIR globals, and exactly one generated bootstrap call before Haxe
entry. Repeated and reversed typed-module inputs must produce identical reports
and output roots. A two-class cycle emits the same exact `HXC1002` path with no
artifact. The pinned Haxe JavaScript generator supplies the phase-order oracle,
and an independent C harness checks the initialized result under strict GCC and
Clang at O0/O2 with portable, metal, and runtime-none no-`hxrt` evidence. See
[deterministic static initialization](static-initialization.md).

`test/arithmetic_semantics` is the focused
positive/snapshot/runtime/differential suite for E2.T05. It lowers real typed
`Int`, `UInt`, and `Float` operators, compound/update forms, and `Std.int` into
explicit HxcIR implementation decisions. Its managed snapshots show the helper
dependency closure, structural private header, direct unsigned fast paths,
exact `m` build fact, finalized symbols, and an initialized mutable local for an
`Int +=` parameter update. The generated C check proves the update writes that
local carrier rather than the immutable incoming C parameter. It compares the
common defined subset with Eval, then checks target refinements for overflow,
zero divisors, `INT32_MIN / -1`, negative and oversized shifts, bit operations,
NaN, infinities, signed zero, and floating-to-integer bounds. Required GCC and
Clang lanes run `-O0`, `-O2`, and eligible UBSan builds and reject an out-of-line
helper in optimized assembly. See [UB-safe primitive
arithmetic](arithmetic-semantics.md).

`test/primitive_differential` is the focused
positive/snapshot/runtime/differential suite for E2.T11. A versioned SplitMix64
seed deterministically builds 128 boundary-biased calls across the admitted
`Int`, `UInt`, finite `Float`, conversion, shift, bit, arithmetic, and comparison
surface. It snapshots both the corpus and ordinary generated Haxe fixture,
compares exact common-domain `Int`/`UInt`/`Bool` traces with pinned Eval, and
checks production artifacts across unrelated roots with an empty runtime plan.
Target-specific zero-modulo and positive `Std.int` overflow results are allowed
only through the schema-backed divergence ledger and remain executable on both
sides. Only the non-finite positive-infinity Eval conversion uses the ledger's
closed host-dependent-Int32 normalization; the finite overflow observation and
every generated-C value remain exact. A stored reducer regression proves that a
mismatch becomes one stable typed replay case.
Required GCC and Clang lanes consume the checked-in C without Haxe at O0/O2 and
under combined AddressSanitizer/UndefinedBehaviorSanitizer. See the
[seeded primitive differential suite](primitive-differential.md).

`test/span_lowering` is the focused positive/negative/snapshot/runtime suite for
E2.T08 and the bounded voxel-storage extension. It admits typed nonempty
`CArray` literals and positive compiler-known `CArray.zero` products, including
a 32 × 16 × 32 `UInt8` volume; mutable and const local borrows; direct indexing;
ordinary-Haxe three-dimensional linearization; and exact-width span `for`
iteration. Repeated and reversed renders cover both profiles and all three
build modes. The suite keeps zero initialization and checked/static/loop bounds
policies visible in schema-28 HxcIR, executes mutation and iteration at O0/O2,
and runs dynamic negative and upper fail-stop paths across the six-way
configuration matrix. Exact-span negatives reject zero/negative/nonconstant/
overflowing/over-budget lengths, unsupported element storage, static out-of-
bounds access, escaping borrows, general/empty arrays, and lookalike intrinsics.
It also validates `hxc_build` and inspects runtime-none artifacts and links for
no allocation or `hxrt` symbol. An unreachable String-typed function remains
absent from reachable HxcIR and the schema-3 runtime plan. See
[fixed arrays and span-based iteration](span-lowering.md).

`test/c_import` is the focused E6
positive/negative/snapshot/runtime/ABI suite for the bounded hand-authored
direct-import slice. Its Haxe fixture reaches an authoritative independent
pointlib header and source through exact names, calls scalar and by-value struct
functions in both directions, reads and writes an imported field, uses typedef
and enum/constant identities, and passes a non-ASCII borrowed `c.CString`
selected through program-local switch and conditional helpers. Repeated isolated roots plus reversed typed modules and locale
changes must produce byte-identical normal artifacts. The neutral build plan
must contain one reached header and logical library with all sorted declaration
owners, while the runtime plan records `typed-header-owned-c-imports` and no
`hxrt` features, files, or symbols; a typed but unreachable extern contributes
none of its header/library/package/framework facts. A separately compiled probe verifies the
header's size, alignment, offsets, and constant values; identity-verified GCC
and Clang link the generated program with pointlib at O0/O2. Callback return,
variadic, native-pointer return, invalid inferred external name, unsupported preprocessor
definition, embedded-NUL literal, and mixed literal/dynamic `CString` fixtures fail with
source-positioned `HXC3000` and no
plausible artifact. See [typed C authoring](typed-c-authoring.md).

`test/raylib_provisioning` is the focused positive/negative/snapshot/runtime
suite for the first real third-party framework consumer. The ordinary runner
does no networking: it validates the Raylib 6.0 archive/tree/configuration
lock, attacks extraction and authority boundaries, renders five exact neutral
plans, compares generated C across isolated roots, and proves an empty `hxrt`
selection. Separate source-authority CI jobs acquire only the immutable archive
from a previously absent cache, build static Raylib, compile the production
custom-target output with strict warnings, and link Linux GCC, Apple Clang, and
Windows clang-cl consumers. Only the Linux `PLATFORM=Memory` software renderer
executes. That job also reuses the verified library to compile and run the
complete Caxecraft movement/edit pilot twice, validate its scene and semantic
report, and preserve the software-rendered image. Both GCC and Clang game
builds stop at the first AddressSanitizer or UndefinedBehaviorSanitizer finding,
retain frame pointers for useful stack traces, and enable leak detection. The
verified Raylib library runs inside that executable, but this lane does not
rebuild Raylib itself with sanitizer flags. That job also runs a generated Haxe program through
Raylib's real audio mixer with a null device, which discards every sample, and
Caxecraft's own sound adapter with damaged and good files.
Desktop jobs make compile/link
claims only except for the separately documented Linux virtual-display
Caxecraft title-and-resize pilot. Normalized JSON evidence retains compiler targets,
argument arrays, input/output hashes, and actual claim scope without host paths. See
[Raylib 6.0 provisioning](raylib-provisioning.md).

`test/runtime/runtime-feature-graph` is the focused
positive/negative/AST/snapshot/runtime suite for E4.T01/E4.T10. It renders the typed
catalog and plans twice, reverses definition/reservation/reason input, and
checks canonical cycle and unknown-dependency failures. Every selected root,
transitive feature, and dependency edge must retain a source-reason ID. Two
compiled programs, one with unrelated edits, prove that existing reasons keep their
IDs and places, also through a warm compiler server. Policy
fixtures cover `auto|minimal|none`, portable and metal presets, manual
confirmation/forbid rules, environments, reserved features, and rejection of
native-only features from generated-Haxe planning. Runtime-none fixtures retain
all sorted blockers and root-to-leaf dependency chains, while missing,
runtime-intent-bearing, or tampered positive proofs fail with `HXC9000` before
an artifact read. The packager performs zero reads for an empty plan and materializes exact alloc-only, array, full-string, and
compiler-selected literal-I/O closures; the full focused gate proves those files
came from two byte-identical Haxe renders. Strict GCC and Clang jobs separately rebuild all closures from the
validated checked-in catalog and plan, without needing Haxe in the native-only
environment, then reject string symbols in the alloc-only link. See
[runtime feature planning and selective packaging](runtime-feature-planning.md).

`test/abi/allocator-contract` registers the E4.T02 internal allocator boundary.
The native matrix proves checked overflow and zero-size behavior, hosted
over-alignment, failure-atomic resize/out-parameters, optional-reallocate
fallback, identity-preserving owner moves, and disposal through the stored
allocator, then repeats the hosted path under address/undefined sanitizers. Its
freestanding object is inspected for undefined libc allocation symbols before
a static-arena/failure-injection fixture is linked and run. A C layout producer
and C++17 consumer compare callback types plus every allocator and owner size,
alignment, and field offset. This is an internal native-seed contract, not
generated-Haxe runtime selection or public ABI stability. See
[allocator ownership](allocator-abi.md).

`test/differential/string-runtime` registers the E4.T03 internal string
boundary across differential, runtime, and ABI evidence lanes. The pinned Haxe
Eval oracle supplies the scalar trace for BMP/non-BMP length, scalar access,
embedded NUL, composed/decomposed text, and slicing. An independent C fixture
then covers checked and maximal-subpart lossy UTF-8, scalar bounds, comparison,
stable hashing, allocation-free literals/slices/compare, exact owned allocation,
mutable-builder aliasing and failure atomicity, allocator identity, and distinct
borrowed/owned CString lifetime rules. GCC and Clang run it at O0/O2 and under
address/undefined sanitizers, and link inspection rejects object, collector,
reflection, and dynamic symbol families. This is native runtime evidence, not
generated-Haxe `String` lowering or public layout stability. See the
[string runtime contract](string-runtime.md).

`test/differential/array-runtime` registers the E4.T04 internal array boundary
across differential, runtime, ABI, and generated-Haxe evidence lanes. A static custom allocator
forces every capacity growth to relocate and injects allocation failure. The C
fixture covers primitive and reference elements, exact-slot aliasing across
growth and insertion shifts, checked capacity overflow, failure-atomic reserve,
retain-before-release assignment, balanced reverse destruction, and rollback
after failed insert/partial resize construction. GCC and Clang run it at O0/O2
and under address/undefined sanitizers, while link inspection rejects string,
object, collector, reflection, and dynamic symbol families. A pinned Eval trace
checks the common mutation sequence; static-target default initialization is
asserted directly because Eval is a dynamic target. The generated-Haxe fixture
also checks reference-counted Array conditionals and value switches: fresh arms
move one owner, borrowed arms retain one owner, and a later early return still
releases an earlier joined local. This proves the listed generated
`Array<T>` ownership paths and the native runtime slice, not full collection
parity or a public layout. See the [array runtime contract](array-runtime.md).

`test/string_output` is the focused E2.T07
positive/negative/AST/snapshot/runtime/differential suite. It lowers real
compiler-known ASCII, non-ASCII, embedded-NUL, and default-trace literals through
schema-28 HxcIR; checks exact byte lengths, runtime root reasons, stdlib reachability,
and the `runtime-base + status + string-literal + io` closure; and compares the
generated executable's raw stdout with Eval. Portable `auto` and metal `minimal`
both pass, `runtime=none` and freestanding fail before output, and diagnostic
`off|summary|warn` changes presentation only. Strict GCC/Clang O0/O2 runs prove
the bytes, while a closed stdout descriptor proves the generated caller aborts
on write/flush failure. Nonliteral String values, `Dynamic`, `Sys.print`, and
custom trace information remain exact `HXC1001` boundaries.

`examples/hello` is the focused E2.T10 product-level composition of that
literal-output support. Its ordinary `Main.hx` and `build.hxml` enter the real
custom target; no example-specific compiler branch or raw C is involved. The
runner compares exact `Hello from hxc\n` bytes with Haxe Eval, verifies that the
single `Main.hx` runtime reason reaches all four selected feature records,
compares normal artifacts across output roots, caller directories, and locales,
and checks the centrally owned readable HxcIR/header/C/runtime-plan/stdlib
baseline. Full mode builds generated output under available GCC/Clang at O0/O2;
the required native matrix uses `--native-only` to rebuild the checked-in
generated baseline under separately required GCC and Clang jobs without needing
Haxe in those jobs.

## Examples are product proofs, not implicit tests

The examples policy currently declares two immediate children. `examples/hello`
is a **capability showcase**: it proves the bounded literal-output tracer
through a real native executable. `examples/caxecraft` is the **flagship
application**, but its current case advertises only the full headless domain
slice that its runner executes; planned interactive, packaging, and release
paths remain separate claims. A future **compile-only snippet** may prove only
that it compiles or type-checks and cannot support runtime, memory, framework,
portability, or package-install claims.

Every example manifest declares its tier, portable/native-metal/mixed execution
kind, compiler and toolchain requirements, platform assumptions, runtime
expectation, sanitizer relevance, advertised claim, product surfaces, scenario,
and independent oracle provenance. Every additional immediate
`examples/<name>/` directory must meet that declaration rule before any harness
may run it.

A test harness may run an example only through that declared case. It must not
glob `examples/**`, infer success from compilation alone, or treat README prose
as an assertion. Examples may have broader product narratives, but reusable
compiler regressions belong in a focused fixture when that produces a smaller,
more diagnostic proof.

## Run one suite directly

`npm test` runs everything. When you work on one layer, run its suite alone.
First check the tools, then choose from the list:

```sh
python3 scripts/ci/check_toolchain.py --require-tools

python3 test/all_sources/run.py
python3 test/bootstrap/run.py
python3 test/typed_c/run.py
python3 test/typed_ast/run.py
python3 test/c_ast/run.py
python3 test/declaration_plan/run.py
python3 test/symbol_registry/run.py
python3 test/runtime/runtime-feature-graph/run.py
python3 test/hxc_ir/run.py
python3 test/stdlib_ledger/run.py
python3 test/body_lowering/run.py
python3 test/function_lowering/run.py
python3 test/evaluation_order/run.py
python3 examples/hello/run.py
python3 scripts/ci/runtime_smoke.py
```

These policy checks compile nothing, so they are fast:

```sh
python3 scripts/beads/validate_plan.py --json
python3 scripts/beads/bootstrap.py --json
jq empty docs/specs/*.json .haxerc haxelib.json package.json package-lock.json
python3 scripts/ci/check_fixture_policy.py
python3 scripts/ci/check_capability_manifest.py
python3 scripts/ci/check_typed_boundaries.py
python3 scripts/test/snapshots.py --catalog-check
python3 scripts/ci/check_license_policy.py
python3 scripts/ci/check_governance_policy.py
```

One snapshot command is slow, because it renders every registered artifact
again. Expect several minutes:

```sh
python3 scripts/test/snapshots.py --check
```

The catalog check is the fast integrated ownership proof after focused suites;
the full check independently re-renders all registered artifacts when snapshot
infrastructure changes and in the scheduled/manual cold workflow. For bounded
local concurrency with ordered logs, use `npm run test:toolchain:parallel`
(four workers on an idle 8+ CPU host, automatically fewer when the host is
busy). An explicit `--jobs 1..4` still wins. See
[test feedback-loop performance](test-performance.md) for the exact
resource and safe-resume rules.

## Policy validation

Run:

```sh
npm run test:fixture-policy
```

The guard validates the catalog/schema shape, all canonical directories,
registered runners and expected roots, complete ownership of existing test and
example expected files, snapshot-registry parity, the exact one-to-one focused
package owners in `test:toolchain`, the scheduled independent cold audit,
package/pre-commit/CI wiring, and the example manifest rule. It is part of
`npm test` and the pre-commit path for relevant changes.

`test/symbol_registry` is the focused positive/negative/snapshot suite for the
schema-2 `hxc.symbols.json` shape. It renders twice, reverses request and typed
declaration discovery order inside the Haxe fixture, validates readable display
identity separately from semantic identity, exact-name failures, and both
collision origins, feeds finalized defaults into declaration planning, rejects
host paths, and asserts an empty typed-contract runtime feature set. A strict
native C11 probe includes standard headers and proves `hxc_`-prefixed readable
locals/members cannot be rewritten by common `bool`, `NULL`, or `NAN` macros.
The focused suite proves naming analysis; production symbol emission and
generated-C readability are exercised by the lowering and Caxecraft suites.
Their shared [generated-C maintainability check](generated-c-maintainability.md)
uses a comment/string-safe C lexer rather than printer logic. It emits closed,
schema-validated reports for body lowering, evaluation order, and all three
Caxecraft layouts; records the first offending file/function coordinate; and
fails on unreviewed name, temporary, jump, file, or function growth. Every
admitted synthetic jump is reconciled with its typed control-flow-plan reason.
Two independent handwritten C kernels calibrate ordered calls and structured
control flow without being presented as generated-output equivalence evidence.

`test/project_emitter` is the negative/AST/snapshot/runtime suite for typed
schema-1 project packaging, neutral build planning, optional adapters, and the
Reflaxe ownership boundary. It renders fresh projects
under unrelated absolute roots, reversed discovery, a fixed locale, CRLF inputs,
and real warm compiler-server reuse. Its raw-byte comparator reports the first
UTF-8-ordered artifact difference and byte offset; normal-artifact scans reject
host paths, carriage returns, timestamps, random IDs, and unstable JSON keys.
The suite validates every SHA-256, verifies unchanged artifact mtimes, and
proves a full-to-renamed-symbol transition removes every prior owned payload
while preserving an unlisted user file. It rejects traversal, descendant
symlinks, unowned destinations, duplicate paths, malformed ownership JSON,
non-canonical line endings, adapter-sensitive source bytes, malformed or
conflicting typed build facts, and premature lowered-program status before any
partial write. Reflaxe invocation/activity metadata is validated separately. The
required GCC/Clang adapter lanes consume the same manifest through a direct
argument-array build, CMake, and Meson, then run the structural project plus
both C AST/printer corpora from paths containing spaces and apostrophes. An
adversarial string definition proves semicolons, generator-expression spelling,
quotes, and backslashes cannot become build-language syntax. The checked-in
headers and C sources also compile and run in the native matrix. They are built
directly by a test macro, so the suite remains separate from the
production generated-Haxe primitive project and exact-`HXC1001` unsupported
boundaries. See [project-emission
boundary](project-emission.md).
