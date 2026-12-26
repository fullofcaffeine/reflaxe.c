# Runtime feature planning and selective packaging

The runtime planner implements the compiler-first policy from
[ADR 0001](adr/0001-direct-c-and-selective-runtime.md): preserve semantics with
direct idiomatic C first, then use a program-local specialization, and request
the narrowest dependency-closed `hxrt` slice only when neither compiler-owned
option is feasible. There is no unconditional `core` feature.

This is a bounded M0 capability. The graph, reachability-based requirement
analysis, policy checks, no-runtime eligibility proof, reason propagation, and
exact packager are implemented for the admitted generated-program slice.
Primitive, fixed-array/span, aggregate, bounded enum, concrete-class, and
bounded nonescaping constructor programs remain runtime-free. E2.T07
additionally admits compiler-known String literals passed to hosted
`Sys.println` or default `trace`; that edge selects only the literal carrier and
minimal output closure. A statically typed runtime String passed to
`Sys.println` adds the same `io` edge while retaining the exact String features
that produced it. The allocator, managed String, and resizable-Array
storage began as native-only evidence and now have separately bounded
ordinary-Haxe slices. The first ordinary-Haxe Array lowering selects `array`
and its transitive `alloc` dependency. A literal-backed `Bytes.ofString`
selects `bytes`, `alloc`, and the literal carrier. If its source expression
creates a String through an admitted operation such as concatenation or
`Array<String>.join`, that source operation also selects only its exact String
or Array dependencies; the Bytes copy does not request a generic text runtime
itself. E2.T10 composes exactly the output edge in
`examples/hello`, while the Array and Bytes fixtures independently prove their
managed-storage closures without broadening those capabilities. E4.T05 adds a
collector-neutral `object` slice for immutable payload descriptors and exact
trace/finalizer dispatch. No ordinary class selects it merely by existing;
managed-object representation remains a later owner. E4.T06 registers the
precise non-moving `gc` backend and its exact root/pin contract; ordinary-Haxe
class integration remains fail-closed until its HxcIR representation selects
that backend.

Admitted ordinary classes now select those exact object and collector
contracts. ObjectMap and EnumValueMap select them through the private typed-map
dependency. The current E4.T07 carrier slice registers the private `dynamic`
feature and its strict native contract. Ordinary Haxe `Dynamic` operations
remain fail-closed until E4.T07's lowering/adapters child supplies validated
HxcIR operations and exact generated adapters. Other managed shapes remain
fail-closed.

## Typed graph contract

`RuntimeFeatureCatalog` supplies a fresh `RuntimeFeatureRegistry` for each
compilation. Every definition has a validated stable ID, availability,
environment set, minimal-policy eligibility, dependencies, owned headers and C
sources with reviewed SHA-256 digests, symbols, libraries, and defines. The
registry rejects duplicate IDs, artifacts, or symbols; unavailable dependencies;
invalid paths or hashes; and dependency cycles before planning. Canonical UTF-8
ordering makes the catalog independent of discovery and map iteration order.

The machine-readable review view is
[`runtime/hxrt/features.json`](../runtime/hxrt/features.json), validated against
[`runtime-features.schema.json`](specs/runtime-features.schema.json). Its current
graph is:

```text
runtime-base
├── status
├── string-literal
└── runtime-abi                   (native seed only)

io -> status + string-literal    (compiler selectable, hosted only)
dynamic -> status               (compiler selectable, private carrier)
alloc -> status                  (compiler-selectable dependency only)
array -> alloc                   (compiler selectable, bounded Haxe Array)
bytes -> alloc + string-literal  (compiler selectable, bounded haxe.io.Bytes)
object -> runtime-base           (compiler selectable, managed descriptors)
gc -> alloc + object             (compiler selectable, precise collection)
iterator -> alloc + array        (compiler selectable, exact shared cursors)
int-map -> alloc + iterator + string
string-map -> alloc + iterator + string + string-literal
typed-map -> gc + iterator       (compiler selectable, exact typed tables)
object-map -> typed-map          (compiler selectable, identity keys)
enum-value-map -> typed-map      (compiler selectable, recursive enum keys)
thread -> status                 (compiler selectable, hosted POSIX synchronization)
thread-gc -> gc + thread         (compiler selectable, stop-the-world coordination)
string -> alloc + string-literal (native seed only)
status-name -> status            (native seed only)
```

These components are split into independently owned `hxrt/*.h` and `.c` files.
The header-only `string-literal` slice owns only the private byte pointer, byte
length, and trailing-NUL fact. It does not pull allocator or general string
symbols into a literal-output program.
The graph also reserves separate IDs for reflection, platform services, and other planned
features. Reservations fail closed and name the task that must implement them;
they are not empty features and cannot be selected. Registered `dynamic`,
`object`, and `gc` C contracts do not by themselves prove that ordinary Haxe
source already produces the required HxcIR roots and exact adapters.

The catalog is the machine-diffable internal schema-3
`hxc-runtime-feature-graph-v3` contract. In addition to graph and packaging
facts, every feature records its selection roots, semantic contract, rejected
direct/program-local alternatives, shared-runtime rationale, documentation, and
executable evidence. It records internal ABI version 0.20.0, same-major
generated-code compatibility, the exact application-export exclusion for
runtime-owned types, every artifact digest, one digest over the sorted source
set, and the strict C11/C++17 header build baselines. The runtime plan remains
internal schema 3 (`hxc-runtime-plan-v3`), with a nested schema-1
`hxc-no-runtime-eligibility-v1` proof for empty plans.

Every nonempty closure includes `runtime-base`, so every selected public runtime
header sees `HXC_RUNTIME_ABI_MAJOR`. The generated private program header emits
one structural `_Static_assert` against the compiler's required major. Equal
major versions—including a different minor or patch—compile and link; a changed
major fails during native compilation with the assertion message. Runtime-free
output contains neither the version macro nor the assertion.

## Source reasons and closure

A semantic analyzer requests a feature with a `RuntimeRequirementReason` that
contains:

- a stable reason ID, owning Haxe declaration, and feature ID;
- the exact reachable runtime operation ID;
- the semantic reason kind and consumed typed surface;
- every normalized repository-relative Haxe source span with this meaning;
- an optional typed alternative that can avoid the fallback without changing
  semantics.

`RuntimeRequirementAnalyzer` first walks the complete reachable, validated
HxcIR. It recognizes explicit runtime calls, runtime implementations on
operations/allocation/lifetime work, runtime-managed representations, and
runtime cleanup actions. Each observed intent needs a typed source candidate,
and every candidate must match reachable IR.

A **source span** is only a location--a file plus a range of characters. It is
not a unique operation ID. One Haxe expression can produce several semantic
operations at the same location. For example, copying a record can retain a
local String and separately retain that String for the new record field. The
analyzer groups observations by feature, operation, and source span, then
compares counts:

- exact duplicate source reasons collapse;
- distinct source reasons remain visible when the validated HxcIR contains
  enough matching operations at that location;
- a missing reason, a reason with no surviving operation, or more distinct
  reasons than operations is an internal compiler error.

This count-based rule preserves useful diagnostic details such as the consumed
typed surface without pretending that character positions identify compiler
operations. A type or import that was merely seen in typed input still cannot
select a helper because it creates no reachable HxcIR runtime intent.

`RuntimeFeaturePlanner` retains the reconciled roots separately from dependency edges.
Every selected root and every transitive feature inherits at least one root
reason ID, so a dependency can never appear as unexplained runtime work. The
resolved plan records dependency-first feature order plus exact artifacts,
symbols, libraries, and defines. Input root order does not affect the result.

An empty request is accepted only with a positive compiler-owned no-runtime
proof. The admitted compiler path uses this same planner after direct
representations, request-local helpers, and static initialization have been
decided. Bounded constructor graphs retain the
`bounded-stack-construction` direct decision rather than selecting an object or
allocator feature. The structured proof records reachable module/type-instance/function/
block/instruction/cleanup counts, zero runtime intents, the exact direct
decisions and program-local helper IDs, and empty feature/include/source/define/
library/symbol sets. Project emission and packaging validate the proof again
before accepting or reading an artifact.

Literal output is a nonempty request rooted at each admitted source call. It
selects `runtime-base`, `status`, `string-literal`, and `io` in dependency order,
packages one C source, and exposes only `hxc_io_println`. The exact plan records
the direct UTF-8 literal decision before this hosted side-effect fallback.

Unsupported source still fails during lowering rather than being mislabeled as a
runtime blocker. As later semantic lowerings admit new runtime intent, they must
add the matching typed candidate; an unexplained intent is `HXC9000`, never a
silent feature selection or a guessed fallback.

### Stable reason names

The committed plan is reviewed as a text difference. An edit must therefore
change only the records that it concerns. Three rules do this:

- **The ID names the meaning.** Its form is
  `runtime.<feature>.<operation>.h<16 hex digits>`. The digits are the first 64
  bits of an MD5 digest of the owner, feature, operation, kind, surface, and
  alternative. No counter, file path, or line number is a part of it. The digest
  only makes a short name; content hashes and provenance use SHA-256. For 25,000
  reasons the chance of a collision is about 2 in 10^11, and a collision stops
  the build with `HXC9000`. The digest and its length are a part of schema 3:
  a change of either one renames every reason and needs a new schema version.
- **Equal reasons are one record.** One record lists every place with the same
  meaning in `places`. One more equal operation adds one place, not a new ID.
- **Lines count from the owner.** `reasonOwners` stores the file and the first line
  of each owner once. The place `+3:12..+3:40` starts three lines below that
  line, at column 12. A comment above a function changes one number in
  `reasonOwners` and no reason. A place in another file is written in full, for
  example `game/Map.hx:30:2..30:9`.

The **owner** is the Haxe declaration that the compiler lowers, not a generated
C function. All copies of a generic function have one owner. A local function
and a callback adapter use the declaration that they come from. Inlined code has
the position of its call, so it belongs to the calling function. `Array` and the
other library representations that the program shares are their own owners and
have no file or line: a new module that uses them must not take over the reason.

Records with equal fields are one C type, whatever typedefs name them. The owner
of such a type is its shape: `record(code,text).hd8b540845c01d57d` shows up to
four field names and the first 16 digits of the shape digest. Its file and line
are those of the first typedef that the compiler sees. A new typedef with the
same fields can thus change the file and line in `reasonOwners` and the places of
these reasons, but no ID.

The compiler makes a small record for a callback and one for the variables that a
closure uses. These can be owners too, for example `shop.Owners.StackClosure` and
`shop.Owners.callback.LambdaEnvironment`. Several closures of one module or
function can share such a name.

A renamed declaration gets new IDs, because its identity changed. Line numbers
are the ones that the compiler reports; this form does not correct them.
`scripts/test/runtime_plan.py` gives back absolute positions for tests.

`HXC2000` messages and source warnings always show real line numbers. An error
of the policy `none` lists every place and points to the first one that Haxe can
show. A stored field, for example, has no such position.

## Policy and manual constraints

The planner applies the resolved profile, environment, runtime policy, and
diagnostic mode without changing their recorded provenance:

- `auto` admits the exact closure of implemented, purpose-appropriate features;
- `minimal` additionally rejects a definition outside the versioned narrow
  allowlist;
- `none` rejects every semantic root and requires the positive empty-plan proof.
  One deterministic `HXC2000` lists every deduplicated blocker by stable reason
  ID, operation, kind, consumed surface, normalized source spans, all root-to-leaf
  dependency chains, and a semantics-preserving alternative when one exists.

Manual feature controls are constraints over compiler-inferred semantics, not
a way to smuggle code into the build. `require` may confirm only a feature
already selected by a semantic root, while `forbid` fails if reachable semantics
need that feature. Duplicate, conflicting, unavailable, environment-ineligible,
or policy-incompatible controls fail with `HXC2000`. The current typed override
model is an internal planning seam; no user-facing feature-override spelling is
published at M0.

Native-seed fixtures use the separate `native-seed-fixture` planning purpose.
The production `compiler-program` purpose rejects `runtime-abi`, `status-name`,
direct `alloc`, and full `string` requests even under `auto`; `array` and
`bytes` are admitted only through their exact compiler-owned operations. This
prevents independent C evidence from becoming a generated-Haxe support claim.

## Compatibility boundary

| Axis | Current effect |
| --- | --- |
| Portable/metal | One planner serves both. Portable defaults to `auto + summary`; metal defaults to `minimal + warn`; explicit valid combinations remain available. |
| Runtime policy | `auto`, `minimal`, and `none` are enforced after direct C and program-local decisions, with provenance retained in every plan. `none` either records the structured whole-program proof or reports every blocker before output/native linking. |
| Environment | Literal output is hosted-only and fails planning for freestanding, WASI, or Emscripten. The native allocator retains hosted execution and freestanding custom-allocator/no-libc-allocation evidence. |
| Generated C | Admitted runtime-free graphs, including bounded stack constructors, remain byte-stable and contain no `hxrt` artifact or symbol. Literal output, Array, Bytes, object descriptors, and GC package only their declared dependency closures through normal Reflaxe ownership. Every runtime-using program checks ABI major 0 structurally. |
| Public ABI | Runtime 0.19.0 is a versioned internal same-major contract. The manifest marks all runtime-owned layouts forbidden in application exports; generated application exports remain unsupported and E7/E10.T09 own their future admission and stabilization. |

## Exact packaging

`RuntimeFeaturePackager` accepts only a validated plan and a narrow typed
artifact source. It materializes exactly the selected artifact records as
`GeneratedFile` values in canonical order. Before its first read, it checks the
dependency order and every source/output/kind tuple against the validated
registry, so a fabricated plan cannot select another repository file. An empty
plan returns no files and does not even consult the artifact source.
Compiler-selected runtime output passes those values through normal Reflaxe
output ownership; the packager never writes or deletes output itself.
For a nonempty plan, each read must also match its registered SHA-256 before the
first corresponding `GeneratedFile` is admitted. `hxc.manifest.json` then hashes
the packaged artifact and records the exact neutral source/include/build plan,
linking release output back to the schema-3 catalog without copying unselected
runtime metadata into the project.

The canonical fixture proves an `alloc` native request packages only
`runtime-base + status + alloc`; an `array` request adds only its header/source;
an allocation-free `string-scalar` request adds only the UTF-8 decoder, literal
carrier, scalar header, scalar source, and their status dependency; and a full
native `string` request additionally adds allocation and the owned-string
header, source, and symbols. Its compiler literal-output request packages
exactly `runtime-base + status + string-literal + io`. It compiles and runs all
five packages under strict GCC and Clang lanes and inspects narrower links for
symbols that belong only to wider features. It also covers cycle,
unknown-dependency, policy, override, environment, reserved-feature, and
native-only availability failures.

The separate [allocator ownership contract](allocator-abi.md) defines the
E4.T02 zero-size, alignment, checked-size, out-parameter, failure-atomicity, and
identity rules. Required native lanes additionally run the alloc slice against
a static custom arena in `HXC_FREESTANDING` mode, reject undefined libc
allocation symbols, and compare C and C++ layout facts. `alloc` is now
compiler-selectable only when another admitted feature needs runtime-sized
storage; it is never a direct source root.

The [UTF-8 scalar string contract](string-runtime.md) defines the E4.T03 valid
immutable representation, maximal-subpart lossy decoding, scalar-indexed
operations, builder failure atomicity, allocation accounting, and distinct
borrowed/owned CString lifetimes. The compiler-selectable allocation-free
closure is `runtime-base + status + string-literal + string-scalar`; ordinary
Haxe `String.charAt` uses it to return a view of existing bytes rather than
allocate a copy. The full native-only closure adds `alloc + string` for owned
values and builders. Required native links reject object, GC, reflection, and
dynamic symbol families. This evidence proves only the bounded `charAt`
lowering, not general Haxe `String` support. E2.T07 uses only the independently
owned literal carrier and likewise does not prove general String lowering.

The [typed resizable-array contract](array-runtime.md) defines the E4.T04
contiguous unboxed owner, checked deterministic growth, exact-slot alias
handling, and optional copy/assign/destroy lifecycle strategy. Its exact closure
is `runtime-base + status + alloc + array`; required native links reject string,
object, GC, reflection, and dynamic symbol families. The feature remains
compiler-selectable for the documented acyclic, byte-copy-safe element and
ownership slice. Fixed C arrays/spans retain a separately proven empty runtime
plan.

The [object-descriptor contract](object-descriptors.md) defines E4.T05's
immutable payload size/alignment, exact trace callback, optional finalizer, and
versioned runtime-owned header. Its exact closure is `runtime-base + object`.
An empty descriptor plan emits nothing, while a nonempty plan emits sorted
`static const` descriptors whose layout expressions remain structural C AST.
The descriptor contains neither reflection data nor collector-private mark
state. General managed allocation and root tracing remain E4.T06 work.

The focused Haxe gate renders and packages twice before comparing the canonical
snapshots. Native CI then uses `--native-only` to validate the checked-in catalog
and plan against one another, reread exactly their selected `runtime/hxrt`
artifacts, and compile them with the required C compiler. This keeps native jobs
independent of Haxe installation while preserving the full typed-render proof in
the pinned-toolchain job.

Run the focused evidence with:

```sh
npm run test:runtime-features
npm run test:array-runtime
npm run test:string-char-at
npm run test:string-output
npm run test:primitive-differential
npm run test:span-lowering
npm run test:hello
npm run snapshots:check
npm run test:native
```

This evidence proves deterministic reachability reconciliation and no-runtime
eligibility, selective packaging, generated-Haxe literal-output and bounded
`String.charAt` selection, the bounded hello product composition, exact runtime
source/build provenance, and compatible-versus-incompatible internal ABI
versions. The
separate E4.T02/E4.T03/E4.T04/E4.T05 fixtures prove their bounded native
allocator, string, array, and object-descriptor contracts. None of this proves
broad `String`/`Array` lowering, neighboring String methods, general I/O, managed object graphs,
exceptions, reflection, broad standard-library support, a generated
public application ABI, or a supported release.

For the contributor decision framework, complete source classification, and a
user-oriented walkthrough of `hxc.runtime-plan.json` and `hxc_runtime=none`, see
the normative [hxrt architecture and source guide](hxrt.md).
