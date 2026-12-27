# What works today

This page is the exact answer to "what can reflaxe.c do now?". The short
answer is on the [front page](../README.md#state-of-the-project). The table
below is the long one.

## How to read the table

Each row is one part of the project with one of four states:

- `implemented`: tests in this repository cover the part, inside the limit that
  the row names. It says nothing about a neighbouring part.
- `scaffold-only`: a plan, a type, or a test input exists, but you cannot use
  the part in a program yet.
- `experimental`: you can turn the part on, but it can change or break.
- `unsupported`: the part is absent, or the compiler refuses it on purpose.

Many rows are not language features. They describe the tools that keep the
project honest, such as tests, licence checks, and pinned versions of the
compiler.

Below the table, the *claim gates* are the large promises that the project does
not make yet, for example "supports the whole standard library" or "is ready
for production".

People write the rows. The check is simple: it makes sure that each row names
files that exist, that this page equals its source, and that the front page
and this page do not use a short list of phrases such as "production-ready".
It cannot judge whether a sentence is true, so a row can be out of date. If you
find one, please report it.

## Where the table comes from

The table is generated. Its source is
[`docs/specs/bootstrap-inventory.json`](specs/bootstrap-inventory.json), which
also names the test files that prove each row. To change a row, change that
file, and then write the table again:

```sh
python3 scripts/ci/check_capability_manifest.py --write-capabilities
npm run test:capabilities
```

The check fails when this page and the source file differ.

## The table

<!-- BEGIN GENERATED BOOTSTRAP CAPABILITIES -->
> Generated from [`docs/specs/bootstrap-inventory.json`](specs/bootstrap-inventory.json) by `scripts/ci/check_capability_manifest.py`; edit the manifest, not this block.

**Project stage:** `experimental-scaffold-with-bounded-executable-slices` (`M0`).

This inventory combines product capability boundaries with repository infrastructure and evidence machinery. Governance, quality, and toolchain rows are not Haxe-to-C language or runtime features.

| Status | Count | Meaning |
| --- | ---: | --- |
| `implemented` | 42 | The exact bounded scope has executable repository evidence. This does not confer support on adjacent Haxe semantics or make a release promise. |
| `scaffold-only` | 3 | A typed contract, seed, fixture, or plan exists, but it is not evidence of an available user-program capability. |
| `experimental` | 2 | The surface is explicit and opt-in, remains unstable, and has not passed a supported-release capability gate. |
| `unsupported` | 8 | The surface is absent, deliberately fails closed, or lacks the evidence needed for a product claim. |

| Inventory item | Status | Current boundary |
| --- | --- | --- |
| `beads-bootstrap` | `implemented` | Repository governance tooling validates and previews the checked-in Beads plan deterministically; this is not compiler or runtime functionality. |
| `bindgen` | `experimental` | The hxc bindgen command captures deterministic declarations and target ABI facts from Clang. |
| `bootstrap-capability-manifest` | `implemented` | A schema-checked M0 product, infrastructure, and limitation inventory drives the generated capability table. |
| `build-adapter-seeds` | `implemented` | One typed neutral executable plan deterministically drives optional CMake and Meson files plus a direct argument-array consumer. |
| `c-ast-printer` | `implemented` | Target-owned AST corpora deterministically emit and native-run single-file and header/source C projects. |
| `c-export` | `unsupported` | No Haxe export analyzer, public-header generator, library packaging, or ABI diff workflow exists. |
| `c23-internal-dialect` | `experimental` | The c23 internal dialect spelling is explicit and opt-in but has no support-matrix claim. |
| `class-layout` | `implemented` | Concrete non-generic Haxe classes emit private base-prefix structs with checked nullable-reference operations and safe upcasts. |
| `closed-anonymous-record-lowering` | `implemented` | A bounded closed anonymous-record graph emits deduplicated private value structs and runs as runtime-free strict C11. |
| `configuration-policies` | `implemented` | A target-neutral typed core strictly parses schema-1 hxc.json, resolves six precedence layers, and reports every effective value with provenance. |
| `constructor-lowering` | `implemented` | Concrete non-generic Haxe classes support bounded local and immediate-receiver stack construction, validated factories and other returned references through stable collector storage, final inline or traced child ownership, by-value closed-record, literal-backed nominal String, and unmanaged-enum arguments, plus call-only or retained interface arguments with exact order and cleanup. |
| `declaration-planner` | `implemented` | Structural declaration planning handles complete types, forward declarations, includes, and private boundaries deterministically. |
| `diagnostics` | `implemented` | Thirteen typed diagnostic IDs and deterministic schema-1 records are registry- and drift-checked. |
| `direct-c-import` | `implemented` | Reached hand-authored extern declarations directly consume an authoritative C header and library through structural generated C. |
| `example-portfolio` | `implemented` | Repository-owned hello and Caxecraft examples compile ordinary Haxe through generated C; Caxecraft now includes a directly linked Raylib feasibility executable plus exact domain and presentation differentials. |
| `fixture-snapshot-policy` | `implemented` | Eight evidence lanes and centrally owned deterministic snapshots have fail-closed policy checks. |
| `general-haxe-lowering` | `unsupported` | General Haxe programs are not supported and stop at the first unsupported typed construct. |
| `generated-file-ownership` | `implemented` | Admitted projects use deterministic content-addressed artifacts and Reflaxe-owned stale-file handling. |
| `generic-specialization` | `implemented` | Reachable closed generic static functions over admitted primitives, enums, and selected direct records share deterministic program-local instances and emit a bounded code-size report. |
| `governance-and-provenance` | `implemented` | Contribution, disclosure, license, vendoring, provenance, and future release responsibilities are drift-checked. |
| `hxc-cli` | `implemented` | The Eval bootstrap exposes deterministic project templates, stable command routing, help/version behavior, exit categories, schema-2 JSON responses with schema-1 diagnostic events, inspection, and schema-4 Clang semantic and ABI lock capture. |
| `hxc-doctor` | `unsupported` | The hxc doctor human and JSON command is not implemented. |
| `hxc-inspect` | `implemented` | The Eval bootstrap validates compiler manifests and exposes versioned human and JSON views of configuration, semantic lowering, runtime, build, declaration, ABI, and size evidence. |
| `hxc-ir` | `implemented` | Schema-28 HxcIR structurally records values, tagged cases, concrete and header-owned nominal types, reachable class/interface layouts, slots and tables, distinct caller-owned class and interface borrows, receiver-tied read-only span returns, call-scoped mutable C-string buffers, exact native dispatch/constants, binary32 rounding/binary64 widening, strings, ordering, control flow, failures, cleanup, managed roots, unmanaged branch carriers, managed-enum ownership joins, and runtime intent. |
| `literal-backed-string-values` | `implemented` | Immutable Haxe String values backed by source literals can flow through direct typed values without allocation. |
| `literal-string-output` | `implemented` | Hosted Sys.println accepts String, Int, Bool, Float, and String-valued conditionals; default trace accepts compiler-known literals. Output preserves exact UTF-8/NUL bytes and explicit failure handling. |
| `native-interop-fixtures` | `scaffold-only` | Independent C-library and C++ extern-C shim inputs validate interop boundary shapes. |
| `native-smoke` | `implemented` | Strict GCC/G++ and Clang/Clang++ CI lanes compile and run the declared structural, generated, runtime, import, aggregate/class/constructor/dispatch/enum-layout, generic-specialization, hello, and Caxecraft-domain corpus. |
| `performance-evidence` | `unsupported` | No compiler-time, C-compile-time, runtime, size, allocation, FFI, or agent benchmark claim is validated. |
| `platform-support-matrix` | `implemented` | One data-owned Tier 1 plan drives non-skippable native and emulated qualification jobs and a fail-closed release evidence aggregate. |
| `primitive-executable-lowering` | `implemented` | A bounded primitive static-function graph with deterministic initialization, typed direct exact/modulo integer conversions, selective mutable-parameter locals, and literal or bounded zero-initialized local or nonescaping class-owned fixed-array/span storage plus nonescaping internal span parameters and receiver-tied read-only span returns emits and runs runtime-free strict C11. |
| `primitive-semantics` | `implemented` | A typed schema-3 primitive representation, nullability, conversion, and operation contract has independent and generated C evidence. |
| `public-c-abi` | `unsupported` | No generated public C header, stable export symbol set, ownership boundary, or ABI compatibility promise exists. |
| `raylib-raw-core` | `implemented` | A version-locked public raylib.raw core is generated from Clang declaration facts and consumed directly by generated Haxe/C. |
| `raylib-semantic-core` | `implemented` | A curated raylib facade adds typed domains, direct value constructors, named colors, and inline forwarding with zero runtime cost. |
| `reflaxe-adapter` | `implemented` | The Reflaxe adapter captures complete typed modules and routes admitted output through request-local compiler state. |
| `release-artifacts` | `unsupported` | No publishable compiler package, signed reproducible archive, supported version, or release automation exists. |
| `runtime-array-contract` | `implemented` | The bounded array slice provides checked native storage plus a first compiler-selected ordinary-Haxe Array path. |
| `runtime-bytes-contract` | `implemented` | A bounded ordinary-Haxe haxe.io.Bytes slice provides shared fixed-length binary storage, checked UTF-8 text snapshots, and compiler-owned lifetimes. |
| `runtime-collector-contract` | `implemented` | A selective precise, non-moving collector backend reclaims cyclic managed graphs through exact roots and descriptors. |
| `runtime-feature-planning` | `implemented` | A typed deterministic feature graph resolves exact runtime closure under a versioned, provenance-locked internal ABI contract. |
| `runtime-hxrt-seed` | `scaffold-only` | Hardened allocator, UTF-8 scalar string, typed array, Bytes, status, hosted output, object descriptor, collector, and Dynamic carrier slices coexist with other provisional runtime seeds. |
| `runtime-string-contract` | `implemented` | The bounded native string slice enforces valid UTF-8, scalar indexing, allocation-aware ownership, and explicit CString lifetimes. |
| `standard-library` | `unsupported` | General Haxe standard-library parity is not implemented. |
| `standard-library-ledger` | `implemented` | The exact pinned Haxe public standard-library surface has a deterministic ownership and parity ledger. |
| `symbol-registry` | `implemented` | Per-compilation C namespace ownership and deterministic exact/generated symbol finalization are implemented. |
| `tagged-enum-lowering` | `implemented` | A bounded Haxe enum graph emits private native enums or tagged unions and runs as runtime-free strict C11. |
| `target-activation` | `implemented` | The pinned Haxe 5 CustomTarget(c) carrier configures scalar Unicode facts and exactly-once target registration. |
| `target-c-api` | `scaffold-only` | Typed c.* pointer, span, ownership, integer, Float32, layout, linkage, and metadata contracts type-check. |
| `threading-and-atomics` | `unsupported` | No Haxe threading, synchronization, TLS, or atomic capability is advertised or implemented. |
| `toolchain-metadata` | `implemented` | Haxe 5.0.0-preview.1, Reflaxe, Lix, package metadata, checksums, and provenance are pinned and verified. |
| `typed-ast-input` | `implemented` | Complete typed-module capture and deterministic normalized ownership survive order changes and compiler-server reuse. |
| `typed-boundary-governance` | `implemented` | Repository-owned Haxe has a source-exact guard against unreviewed untyped compiler seams. |
| `typed-c-contract-validation` | `implemented` | Namespaced typed-C declaration and build metadata produce a deterministic validated structural snapshot. |
| `virtual-dispatch` | `implemented` | Reachable ordinary class and interface methods support deterministic minimal closed-world dispatch while statically known class calls remain direct. |

**Hard claim gates not passed:** `full-standard-library`, `general-haxe-to-c`, `performance-validated`, `production-ready`, `public-abi-stability`, `supported-platforms`, `supported-release`.

**`hxc doctor`:** `unsupported`; implementation is absent and owned by `E8.T06`. Use the documented repository validation commands today. E8.T06 must make future human and JSON doctor output consume these inventory IDs rather than maintaining a second status list.
<!-- END GENERATED BOOTSTRAP CAPABILITIES -->
