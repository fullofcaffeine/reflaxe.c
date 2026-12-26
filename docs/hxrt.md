# hxrt architecture and source guide

This document is the normative guide for deciding whether generated-program
semantics belong in direct C, a program-local specialization, or `hxrt`. It also
explains how to inspect a build's runtime plan and how every checked-in runtime
source is intended to be used.

The short rule is:

1. emit direct, idiomatic, structurally validated C when static facts make that
   correct;
2. emit a program-local, type/value-specialized helper when shared machinery is
   unnecessary;
3. select the narrowest dependency-closed `hxrt` feature only for semantics that
   genuinely need shared runtime-value, ownership, failure, platform, or ABI
   machinery;
4. fail with a source-positioned diagnostic when none of the admitted choices
   preserves Haxe semantics.

`hxrt` is therefore a selective semantic runtime, not a portability tax and not
an unconditional core. A runtime-free program contains no `hxrt` feature,
header, source, define, library, or symbol. This policy comes from
[ADR 0001](adr/0001-direct-c-and-selective-runtime.md); the exact graph and
packaging algorithm are described in
[runtime feature planning](runtime-feature-planning.md).

## Why hxrt exists

Haxe programs sometimes need behavior that C syntax alone cannot safely or
compactly express at each call site. Examples include ownership shared across
an ABI boundary, runtime-sized storage, fallible platform services, or a future
collector whose state must be coordinated across functions. A small shared C
slice can be the right implementation for those cases.

That does not make shared runtime code the default. Known representations,
constant work, bounded storage, static dispatch, devirtualization, lifetime
facts, and dead-feature elimination belong in the compiler. Moving those facts
into a generic helper would lose optimization opportunities, enlarge binaries,
and make `hxc_runtime=none` less useful. A repeated program-local helper may
eventually justify a feature, but only after measurements and semantic evidence
show that sharing is better than specialization.

The checked-in runtime is deliberately incomplete. Generated Haxe can select
the hosted literal-output closure plus bounded ordinary-Haxe Array,
`Map<Int, Bool>`, `Map<String, V>`, `haxe.io.Bytes`, scalar String inspection,
and owned String construction/lifetime closures. Collections select
allocator-backed storage transitively. StringMap also selects Iterator.
StringMap and Bytes select the literal carrier for admitted String inputs. `String.length`,
`charAt`, `charCodeAt`, and `substring` use the allocation-free scalar slice.
`String.fromCharCode`, concatenation, and copies that outlive their source
select the reference-counted String owner. The compiler may
also select immutable object
descriptors and the precise collector when a managed-representation plan
explicitly needs them; ordinary direct classes remain header-free. Unlisted
String methods, status-name, and ABI-query slices remain fail-closed or
native-seed-only. This is not a claim that general
allocation, arbitrary Map key/value families, `Array`, `Bytes`, escaping
classes, or general `String` lowering works.

## Selection pipeline

The runtime decision occurs after typed semantics and before project files are
written:

```text
TypedExpr reachable program
        |
        v
representation, escape/lifetime, specialization, and direct-C decisions
        |
        v
validated HxcIR with IRIStatic / IRIProgramLocal / IRIRuntime intent
        |
        v
RuntimeRequirementAnalyzer
  reconciles reachable IRIRuntime(feature) operations with typed source reasons
        |
        v
root feature reasons + source spans
        |
        v
RuntimeFeaturePlanner
  checks purpose/profile/environment/policy and closes dependencies
        |
        v
hxc.runtime-plan.json
  roots, propagated reason IDs, edges, files, symbols, build facts, or proof
        |
        v
RuntimeFeaturePackager -> validated GeneratedFile values -> CProjectEmitter
```

The boundaries are intentional:

- Seeing a type or import during typed-AST collection selects nothing.
- `TypedExpr` lowering must first choose and record direct, program-local, or
  named runtime intent in HxcIR. It cannot infer a runtime from a C fragment.
- Every reachable runtime intent needs a source-rooted candidate, and every
  candidate must still exist in reachable HxcIR. A source span is a location,
  not a unique operation ID, so several real operations may share it. The
  analyzer deduplicates exact reasons and admits distinct reasons only up to the
  number of matching HxcIR operations at that location. Missing, orphaned, or
  excess reasons are internal compiler errors, not permission to guess.
- The planner propagates each root reason through every dependency edge. A
  transitive feature never invents a second warning or appear without a reason.
- The packager rereads only the selected files, checks their registered hashes,
  converts them to normal `GeneratedFile` values, and lets Reflaxe's output
  ownership perform all writes and stale deletion.

HxcIR is useful here because runtime intent, failure edges, cleanup, ownership,
and evaluation order must survive before C syntax is chosen. It is not a
universal cross-target IR; see [the HxcIR design](hxc-ir.md) for that distinction.

## The feature catalog is the authority

[`runtime/hxrt/features.json`](../runtime/hxrt/features.json) is generated from
the typed `RuntimeFeatureCatalog`; it is not hand-edited. Schema 3 places each
feature's explanation beside its dependencies, artifacts, symbols, and source
hashes. Every feature record contains:

- a semantic contract and every admitted selection-root kind;
- direct-C and program-local alternatives that were considered;
- the reason a shared runtime slice is still justified;
- the exact dependency list, owned files, public runtime symbols, libraries,
  defines, environment set, and availability;
- a documentation reference and executable evidence paths.

The runtime-feature gate rejects a missing documentation record, missing
evidence file, stale documentation marker, unowned production header/source,
unregistered public `HXC_API` symbol, dependency drift, source-hash drift, and
catalog/schema drift. Update the typed catalog first, then regenerate with:

```sh
npm run snapshots:update -- --suite runtime-feature-graph
npm run test:runtime-features
```

Never edit `runtime/hxrt/features.json` or its hashes directly.

## Reading `hxc.runtime-plan.json`

Every successful generated program has a runtime plan, including a program that
uses no runtime. Read it in this order:

1. `requestedPolicy`, `resolvedPolicy`, and `policyProvenance` show which policy
   was requested and where it came from.
2. `status` is `analyzed-runtime-free` or `analyzed-runtime-features` for a
   compiler program. `analyzed-native-seed-features` belongs only to independent
   native fixtures.
3. `rootReasons` answers *why*. Each record names the feature, exact operation,
   semantic kind, typed surface, owning Haxe declaration, source places, and any
   safe alternative. `reasonOwners` gives the file and first line of each owner.
   A place such as `+3:12..+3:40` counts lines from that first line; see
   [stable reason names](runtime-feature-planning.md#stable-reason-names).
4. `selectedFeatures` answers *what*. `root: true` identifies direct semantic
   requests; `root: false` identifies propagated dependencies. `reasonIds`
   links both back to `rootReasons`.
5. `dependencyEdges` shows why each transitive feature was added.
6. `artifactDetails`, `symbols`, `libraries`, and `defines` are the exact native
   packaging/build effects.
7. `directDecisions` and `programLocalHelpers` explain work intentionally kept
   outside `hxrt`.

The default `-D hxc_runtime_report=full` form provides that complete
source-positioned explanation. Large interactive programs may opt into
`-D hxc_runtime_report=summary`: `rootReasons` and selected-feature/dependency
reason lists then become exact counts. The summary still shows what was
selected and which native artifacts are packaged, but it deliberately does not
reserialize or rehash every omitted source span. Use a full audit build when
you need to trace one selection back to its exact Haxe source location.

For example, a literal `Sys.println` root selects `io`. The plan then shows
`status`, `string-literal`, and `runtime-base` as dependency-propagated features.
Removing a dependency from the link command would break the validated feature
contract; to remove it safely, eliminate or change the source root.

An empty plan is not an unexamined empty list. Its `noRuntimeProof` records the
reachable module/type/function/block/instruction/cleanup counts, zero surviving
runtime intents, direct decisions, program-local helper IDs, and explicit empty
feature/include/source/define/library/symbol sets. Project emission validates
that proof again before accepting the plan.

## Requesting and minimizing a runtime-free build

Use the normal production carrier and request the hard policy:

```sh
haxe -lib reflaxe.c -main Main \
  -D hxc_runtime=none \
  --custom-target c=build/c
```

`none` is a semantic constraint, not a linker switch. The compiler succeeds only
when whole-program analysis proves complete runtime absence. Otherwise HXC2000
lists every deduplicated blocker with its source span, operation, feature, every
root-to-leaf dependency chain, and a semantics-preserving alternative when one
is known. It never silently drops required behavior.

To reduce a nonempty plan safely:

1. Start with `rootReasons`, not the transitive feature list.
2. Locate the source span and read its `operationId`, `surface`, and `alternative`.
3. Ask whether representation, lifetime, value, dispatch, or capacity is now
   statically knowable. If so, implement or use the direct compiler lowering.
4. If the operation remains runtime-dependent but is closed over one type/value
   family, consider a bounded program-local helper.
5. Recompile and confirm that the root disappeared, its dependency-only features
   disappeared when no other root needs them, and native behavior still matches
   the Haxe oracle.

Do not delete packaged C, add raw `__c__`, hand-edit the plan, or use a manual
forbid as a substitute for semantics. Manual constraints can confirm inferred
work or reject it; they cannot invent a missing implementation or make required
runtime behavior disappear.

`auto` admits the exact implemented closure. `minimal` additionally requires
every selected feature to be on the reviewed narrow allowlist. The portable
profile defaults to `auto + summary`; metal defaults to `minimal + warn`.
Explicit policy remains orthogonal to the profile.

## Cross-cutting runtime boundaries

### Ownership, allocation, and lifetime

Runtime owners are private, move-only-by-convention C records. Their allocator
identity and context lifetime travel with their storage. Empty storage is
canonical, size arithmetic is checked, and fallible mutation publishes outputs
only after success. Borrowed string and array pointers never extend owner
lifetime and may be invalidated by mutation. These layouts are forbidden in
application exports; a future stable C API must define its own explicit handles,
allocators, nullability, and failure rules.

Direct stack values, fixed arrays, and nonescaping spans do not use `alloc`.
The compiler must complete escape and lifetime analysis before requesting any
allocation feature.

### Failure and cleanup

Current C runtime entry points return the closed `hxc_status` vocabulary when
they can fail. Outputs are unchanged on failure unless a function's documented
contract says otherwise. Destructors do not fail. Generated literal output
checks `hxc_io_println` and uses the compiler's admitted fail-stop policy.

Future exceptions cannot be hidden in an ordinary helper call. HxcIR preserves
failure and cleanup edges until a validated result/status or contained-unwinding
strategy is selected, as required by
[ADR 0006](adr/0006-explicit-failure-edges-and-contained-unwinding.md).

### Stress and failure evidence

Run `npm run test:runtime-stress` for the bounded cross-feature native stress
lane. One fixed seed and limit exercise String growth, Array growth, a deep
cyclic collector graph, repeated exception cleanup, and malformed inputs. The
runner sweeps each observed allocator callback attempt. Every failed attempt
must leave no live block or partially published owner.

The runner prints the compiler identity, runtime ABI, selected feature set,
seed, limit, and phase when a check fails. It compares strict C11 `O0`, `O2`,
AddressSanitizer, and UndefinedBehaviorSanitizer reports. LeakSanitizer also
runs when the platform compiler provides it. ThreadSanitizer evidence for the
separate POSIX synchronization slice runs in its focused thread contract.

### ABI and versioning

The runtime ABI is internal and versioned, currently 0.20.0. Generated
runtime-using C emits a structural C11 `_Static_assert` for the required major.
Minor and patch changes within the same major are compatible by current policy;
a major mismatch fails native compilation. Runtime-free output contains no
runtime version macro or assertion.

This is not a stable application ABI. `hxc_runtime.h` and the feature headers
must not be installed or advertised as a supported user ABI, and runtime-owned
structs must not cross public application exports.

### Threads and collection

The optional `thread` slice provides POSIX mutexes, condition variables,
counting semaphores, and thread-local keys. C11 atomics are direct generated C
and do not select this slice. The selected `gc` slice implements the precise non-moving single-thread
collector from [ADR 0005](adr/0005-precise-nonmoving-collector.md), including
explicit root chains and exact pins instead of arbitrary foreign/interior
pointer rooting. It can trace several registered execution-context chains, but
collector synchronization and a stop-the-world handshake remain separate work.

### Environments and external dependencies

The generated `io` and `thread` roots are hosted-only. The `thread` root also
requires the explicit POSIX platform backend and carries its own `pthread`
link requirement. The `io` source has a defensive freestanding
branch that returns `HXC_STATUS_IO_ERROR`, but the planner rejects selecting it
for a freestanding compiler program. The native allocator seed supports a
caller-supplied allocator in freestanding evidence; its hosted default uses the
standard C allocator. Current feature records add no third-party library.
Compiler toolchains, the host C library, and test oracles are external evidence,
not packaged runtime artifacts.

## Registered feature contracts

The prose below orients readers; the generated feature catalog owns the exact
paths, hashes, dependencies, and symbol lists.

<!-- hxrt-feature:runtime-base -->
### `runtime-base`

Dependency-only header foundation for fixed-width types, ABI version macros,
visibility, and C/C++ alignment spelling. It has no function, allocation,
failure, lifetime, or thread behavior. Every selected runtime header depends on
it directly or transitively; runtime-free programs omit it.

<!-- hxrt-feature:runtime-abi -->
### `runtime-abi`

Native-seed-only query for the linked internal runtime version. Generated C uses
the compile-time major assertion instead, so this feature is evidence machinery
and never a generated semantic root.

<!-- hxrt-feature:status -->
### `status`

Dependency-only closed status definitions for fallible runtime C boundaries.
The header stores no last-error state, allocates nothing, and has no source file.

<!-- hxrt-feature:status-name -->
### `status-name`

Native-seed-only symbolic name lookup used by smoke diagnostics. Generated code
branches on typed statuses directly and does not select this convenience helper.

<!-- hxrt-feature:dynamic -->
### `dynamic`

Private tagged carrier for values whose source semantics require `Dynamic`.
Null, `Bool`, `Int`, and `Float` stay inline. Every managed payload is a
non-owning pointer to either its exact collector allocation base or a generated
wrapper whose fields retain their precise C types. A function pointer therefore
stays in a typed wrapper field; it never passes through `void *` or an integer.

Constructors and readers validate both the immutable type descriptor and the
active payload tag before inspecting a union member. Invalid tags, mismatched
descriptor categories, null wrappers, and wrong readers return
`HXC_STATUS_INVALID_ARGUMENT` without changing the caller's output. A value of
zero bytes has no descriptor but is a valid null, because new object storage is
zero: a `Dynamic` field reads as null until the program assigns it. The scalar
carrier closure is exactly `runtime-base + status + dynamic`; it allocates
nothing and does not select object descriptors or collection.

The bounded E4.T07 source slice lowers exact `Dynamic` operations through
schema-28 HxcIR and generated per-type adapters. Each surviving box, cast,
field, call, and equality operation adds a source-positioned `dynamic` reason
to the full `hxc.runtime-plan.json` report. `auto` and `minimal` select the same
justified package. `none` reports every blocker and leaves no output.

The compiler keeps neighboring typed code outside this carrier. It can also
remove an exact `Dynamic` round trip when no Dynamic behavior is observable.

For example, the differential fixture restores one `Array<Int>` immediately,
so HxcIR keeps its direct values and records no false boxing reason.

A call through `Dynamic` returns the exact type of its target, and boxing that
result is a separate HxcIR instruction. The separation matters for memory
safety: boxing can allocate a wrapper, which can start a collection, and the
result must already be registered with the collector at that point. The case
`test/differential/dynamic-runtime/results` checks this under real pressure.

A null String, Array, or object keeps its own type inside the carrier. A
comparison with null therefore looks at the stored value. Two values of
different types are equal when both are null. The `null` literal gets the type
of the String, Array, or class-object field or parameter that receives it. Any
other field or parameter stops with `HXC1001`. The case
`test/differential/dynamic-runtime/nulls` compares these answers with Eval.

A method call through `Dynamic` finds only instance methods that the class
declares itself. A call of an inherited method stops with `HXC1001`.

A `Dynamic` value read from an enum payload has no known exact type. The program
can store it, pass it on, or read it into a typed local, which checks the value.
A field access, a call, or a comparison with another value is rejected with
`HXC1001`. A comparison with the literal `null` always works, because it needs no
exact type: generated C checks for a null object and for a null String, Array, or
function of each type that the program stores. The case
`test/differential/dynamic-runtime/unknown-null` compares the answers with Eval.

A `Dynamic` local can hold different types after a branch, a loop, or a `try`.
For each read, the compiler finds every assignment that can supply the value. A
comparison then tests each pair of types that can be equal. When the type of one
assignment is not known, for example the first value of a parameter, the
compiler rejects the comparison with `HXC1001`. The case
`test/differential/dynamic-runtime/flows` compares these answers with Eval. A
local that holds a record on one path and an object on another is also rejected,
because a record has no identity in the carrier.

A field access, method call, or function call needs one exact type. The compiler
uses the only possible type that has the member. When two possible types have
it, the compiler rejects the program with `HXC1001`, because generated C cannot
choose between them yet. It also rejects a member that generated C cannot use
yet, such as `length`, when one of several possible types is a String or an
Array. To use such a value, read it into a typed local in each
branch. The case `test/differential/dynamic-runtime/reads` compares the accepted
programs with Eval, and `negative/ambiguous-member` and
`negative/unsupported-member` check the rejections.

A typed read checks the value itself. An Int becomes a Float when the target is
`Float`, and an object is accepted when it was stored as a subclass of the
target. Any other type that does not match stops the program. The carrier keeps
the declared type of the stored expression. A subclass object that is stored
through a variable of the base class therefore cannot be read back as the
subclass yet, and that read stops the program. Eval accepts it.

Reading a member of a null object stops the program before any memory is read.
This is a deliberate difference: Eval returns null for a field read through a
null `Dynamic` value, but generated C has no exact typed value to return. The
case `test/differential/dynamic-runtime/null-member` checks the stop. The same
is true when a branch leaves an object whose class does not declare the member:
Eval returns null for the field, and generated C stops the program.

A method call on a null object stops before its arguments run, as in Haxe. The
case `null-method` in the same folder checks that order.

The null literal has a type of its own in the carrier. A typed read of it gives
null when the target is a String, Array, or object. A target without a null
value, such as `Bool` or a function, stops the program instead. The cases
`test/differential/dynamic-runtime/null-scalar` and `null-function` in the same
folder check that stop.

An Int and a Float in `Dynamic` compare by value, as in Haxe. The case
`test/differential/dynamic-runtime/numbers` compares these answers with Eval.

A record is a C value, so each conversion to `Dynamic` copies it into a new
wrapper. Generated C then cannot tell whether two wrappers hold one Haxe object.
The compiler rejects the comparison of two such values with `HXC1001`, because
the answer could be false for one object. Compare the fields instead.

A write through `Dynamic` would change only one copy. When a program writes a
field of a record type through `Dynamic`, the compiler therefore stops with
`HXC1001` at each place that copies that record type into or out of `Dynamic`.
A new object literal can still be stored: no other variable holds it, so later
writes and reads through `Dynamic` use the same record. A record that comes from
a function call is also rejected, because the function could keep it elsewhere.
A typed write to a record that was read from `Dynamic` is rejected by the general
rule for record writes in [aggregate lowering](aggregate-lowering.md).

The admitted slice covers exact primitives, managed String, null, one mutable
record, one concrete class, one fieldless enum, non-capturing functions, and
opaque type values. Managed globals, computed names, bound methods, open
generics, Dynamic map keys, payload-enum equality, and unresolved polymorphic
identities still fail before C emission.

<!-- hxrt-feature:exception -->
### `exception`

Compiler-selectable same-thread frames for a throw/catch region that cannot use
ordinary result or status control flow without changing Haxe behavior. The
generated function owns each `setjmp` call. The runtime owns the active frame
chain, a non-owning `hxc_value` payload, reverse cleanup callbacks, and the
final `longjmp` to an active frame on the same thread.

C may forget a change to an ordinary local when `longjmp` returns to the
function. For each local that is declared before such a `try` and written inside
it, generated C therefore writes a second, `volatile` copy, with `kept` in its
name. The handler reads that copy back first. Other locals have no copy.

A copy cannot follow a change that goes through an address, as with a class
object on the stack, a borrowed record, or a fixed array. Generated C pins such a
local: it writes the address to a `volatile` pointer, so the C compiler keeps the
last value in memory before each call. This is the behavior of real compilers,
not a promise of the C standard. The fixtures `kept_locals` and `kept_arrays` in
`test/exception_lowering/fixtures` check both methods with optimization.

The frame's payload carrier and presence flag are volatile because the runtime
changes them after `setjmp` and the generated handler reads them after
`longjmp`. Generated root and state slots follow the same rule; ordinary
automatic locals are never assumed to retain a changed value across the jump.

A frame can publish the managed object hidden in its payload to a
compiler-supplied root slot. Taking the payload transfers that slot to the
handler's ordinary generated root frame before the exception frame is popped.
Throwing callees register their collector root frames as reverse-order exception
cleanups, so a non-local transfer cannot leave an automatic root frame linked.

Inside such a `try`, every reference-counted local is registered in the same
way. This includes hidden locals that keep a temporary result alive while a
later argument is computed. A callback receives the address of the C variable,
releases the value, and then clears the variable. Records, enums, and optionals
use a small generated callback around their destroy function. The fixture
`test/exception_lowering/fixtures/owners` checks each type with an allocation
count, with and without a throw.

A raise without an active frame, a managed
payload without a root slot, stale cleanup state, or a failing cleanup returns
a status to the generated fail-stop boundary instead of making an unchecked
transfer.

The frame and jump token remain private runtime types. Generated export and
callback wrappers must catch and translate before control returns to foreign C;
non-local transfer never crosses a public ABI, foreign frame, signal handler,
or thread boundary. The default metal `minimal` policy rejects this feature.
Closed exact-type regions keep explicit HxcIR failure edges and direct C labels,
so they remain valid under `hxc_runtime=none`.

The current generated runtime path accepts one catch-all `Dynamic` handler per
region. It transports scalar values and exact managed references across direct
generated calls. Runtime-owned Array, Bytes, String, map, iterator, and collector
root owners have standardized unwind callbacks. A region that would need a
program-local record, enum, or optional destructor still fails before C emission.
Other runtime-typed catch lists remain unsupported. Generated exports, callback
trampolines, signals, and cross-thread transfer are also outside this slice.

<!-- hxrt-feature:alloc -->
### `alloc`

Dependency-only checked allocator and move-only allocation-owner contract. It
supports hosted and caller-supplied allocator evidence, aligned storage,
failure-atomic resize, and checked size arithmetic. The bounded Array slice may
select it transitively; arbitrary generated allocation remains unsupported. See
[allocator ownership](allocator-abi.md).

<!-- hxrt-feature:array -->
### `array`

Compiler-selectable resizable unboxed array storage built on `alloc`. The first
ordinary-Haxe slice adds shared identity, local retain/release ownership,
literals, length, checked indexing, push, ownership-transferring `pop` and
`shift`, signed-index `insert`, arbitrary-range splice, typed resize, shallow
copy, in-place sort, and source-order iteration for admitted elements. Generated
Bytes elements and closed records containing Bytes use typed program-local
copy/assign/destroy callbacks; they remain unboxed and do not select reflection
or a collector. `pop` moves the last live element and `shift` moves the first
one into the caller's nullable result without invoking those callbacks.
`shift` then relocates the remaining suffix left while keeping its order.
Splice copies the complete returned range before mutating the source, and resize
uses the compiler-supplied exact static default for growth. `insert` clamps
negative and oversized positions exactly as Haxe specifies, and a failed
growth or managed-element copy leaves every
alias unchanged. Fixed
arrays and spans stay direct and runtime-free. See
[array runtime](array-runtime.md).

<!-- hxrt-feature:array-join -->
### `array-join`

Compiler-selectable composition for ordinary `Array<String>.join(separator)`.
It depends on the exact managed `array` and `string` slices, reads both the
elements and separator as immutable borrows, and appends their valid UTF-8 bytes
to one checked builder in source order. Completion transfers that builder
allocation into a fresh reference-counted Haxe String, avoiding the quadratic
copying caused by repeatedly concatenating an ever-growing prefix.

The feature is separate because neither ordinary Array storage nor unrelated
String construction needs this cross-feature operation. Allocation failure
disposes the private partial builder and leaves the output unpublished. Current
compiler admission is deliberately limited to managed `Array<String>` with an
explicit non-null String separator; other element families still fail at the
`Array.join` owner.

<!-- hxrt-feature:int-map -->
### `int-map`

Compiler-selectable shared storage for the first ordinary-Haxe
`Map<Int, Bool>` specialization. Haxe presents that source type as
`haxe.ds.IntMap<Bool>` in the typed program. Haxe.c recognizes both identities
as one closed family before the generic `haxe.IMap` interface can erase the
exact key and value types.

The generated representation is a private `struct hxc_int_bool_map_ref *`.
Keys remain signed 32-bit Haxe `Int` values, and Bool values remain native C
`bool`. A separate occupied flag distinguishes a stored false value from a
missing key. `get(Int)` returns a tagged `Null<Bool>` for the same reason.

Assigning the map to a new local retains the same mutable table. Changes
through either alias are visible through the other. The admitted Bool
specialization supports construction, `set`, `exists`, `get`, `remove`,
`clear`, `copy`, `iterator`, `keys`, `keyValueIterator`, and `toString`. A copy
has its own table: later changes do not affect the source.

Each iterator captures the current entries before it returns. Value, key, and
key/value iterators use the same table order and keep one shared cursor across
aliases. Later map changes do not change that snapshot. This is a safe,
documented haxe.c rule for mutation during iteration; code that requires
another target's live-mutation details is not portable Haxe. `toString` uses
the Eval punctuation and scalar spellings. Multi-entry order follows the map's
iteration order and is not a sorted-map promise.

The table compares keys as exact signed 32-bit values and hashes their bit
patterns with a fixed 32-bit avalanche mixer. The table uses open addressing:
it hashes a key to a slot and checks later
slots after a collision. A removed slot keeps a tombstone marker, so later keys
in the same collision chain remain reachable. Capacity is always a power of
two, and the table keeps an empty slot. Thus, each lookup terminates. Growth
builds replacement storage before it publishes that storage. If allocation
fails, each alias still observes the old valid table.

This runtime slice is selected only for a mutable, run-time-sized map whose
shared identity is observable. A compiler-known immutable lookup can remain
direct constant C, while a proven small key range may later use a
program-local bitset or table. The independent C fixture forces allocation
failure at the private ABI; the ordinary-Haxe fixture separately compares Eval
with generated strict C, so the runtime and compiler are not merely checking
matching assumptions.

<!-- hxrt-feature:typed-map -->
### `typed-map`

Compiler-selectable table mechanics for exact ObjectMap and EnumValueMap
specializations. The runtime owns checked open addressing, collision chains,
tombstones, growth, copying, and failure-atomic replacement. Generated C owns
each key's Haxe equality and hash rules. It also owns the exact key and value
size, alignment, copy, destroy, and trace rules. Keys and values stay unboxed.

The compiler allocates each ordinary map as one collector object. The table
traces only occupied keys and values that contain collector references. A copy
has a new outer table. Aliases to the original map still share one table.

Insertion and replacement prepare every fallible copy before publication. If a
copy or allocation fails, the old entry remains visible. When equal keys have
different stored representations, a successful replacement publishes both the
new key and the new value. It then destroys the old pair exactly once.

Value, key, and key/value iterators copy the current entries into independent
snapshots. The iterator registers exact roots for collector references inside
those snapshots. Later map mutation cannot change the snapshot, and the source
map can become unreachable without invalidating it.

The runtime is private infrastructure. A program selects it only through an
admitted typed map family. Generated application C does not use a universal
boxed map, dynamic comparison, reflection, or a generic pointer key contract.

<!-- hxrt-feature:object-map -->
### `object-map`

Compiler-selectable `haxe.ds.ObjectMap<K, V>` support for admitted class keys.
Two keys are equal only when they are the same Haxe object. Equal fields do not
make distinct objects equal. The private hash uses that stable identity, and
collision resolution always confirms equality before it accepts a match.

The current value slice admits `Bool`, `Int`, and collector-managed class
references. It supports construction, `set`, `exists`, `get`, `remove`,
`clear`, `copy`, `iterator`, `keys`, and `keyValueIterator`. Exact tracing keeps
live class keys and values reachable without boxing them.

Interface keys, `Dynamic` keys, and other open or erased key shapes fail with a
source-positioned diagnostic. Other value families remain unsupported until
they have complete copy, failure, and trace contracts.

<!-- hxrt-feature:enum-value-map -->
### `enum-value-map`

Compiler-selectable `haxe.ds.EnumValueMap<K, V>` support for finite admitted
enum keys. Equality first compares the active constructor. It then compares
active `Bool` and `Int` payloads by value, nested enum payloads recursively,
and class payloads by object identity. The hash follows the same active path.

The current value slice admits `Bool`, `Int`, and collector-managed class
references. It supports construction, `set`, `exists`, `get`, `remove`,
`clear`, `copy`, `iterator`, and `keys`. Standard-library forwarding may build
a key/value traversal from those admitted operations without changing map
equality.

Float payloads, recursive enums, interfaces, `Dynamic`, and other open key
shapes fail before C emission. The diagnostic names the first unsupported key
path. This bounded rule prevents plausible C from silently using the wrong
equality.

<!-- hxrt-feature:iterator -->
### `iterator`

Compiler-selectable storage for an exact standard Haxe `Iterator<T>` value. It
depends on `array` because standard Array cursors retain and read their live
source container. Each iterator owns one cursor that all aliases share. Thus, a
call through one alias advances the position that every alias sees.

Map iterators own a snapshot that keeps each `T` value unboxed. The compiler
supplies its exact size, alignment, copy operation, and destroy operation.
`next()` moves one snapshot element owner to the caller. Final release destroys
only the elements that the program did not consume.

The producer fills the complete snapshot before the runtime publishes the
iterator. If a fill operation fails, the runtime destroys the completed prefix.
It also frees the unpublished storage. The caller still owns the producer
anchor after this error.

Collector-backed typed maps add exact snapshot roots during construction. The
iterator keeps the root-table registration, not a pointer to the temporary
trace callback context. Final release unregisters those roots after it destroys
all remaining snapshot elements.

An iterator can keep a producer anchor alive. StringMap iterators use this
anchor for the map's value callback policy. Array iterators instead retain the
same reference-counted Array and read its current length on every `hasNext()`.
Their `next()` copies the current element and advances only after success.
Therefore, a later Array push can extend an active iteration and a shrink can
end it earlier. A key/value Array cursor writes the current `Int` index and
copied value into one compiler-validated pair layout. The final iterator release
drops either anchor after all element work finishes.

The current compiler recognizes the exact standard `Iterator<T>` typedef. It
supports `hasNext()` and `next()` across locals, aliases, calls, and returns.
Unrelated records with methods of the same names do not receive this runtime
representation.

<!-- hxrt-feature:string-map -->
### `string-map`

Compiler-selectable shared storage for admitted ordinary-Haxe
`Map<String, V>` specializations. `V` is not erased: the compiler records the
exact key and value types in HxcIR and emits a typed
`struct hxc_string_map_ref *`. The runtime stores each value directly at its
proven `sizeof(V)` and `_Alignof(V)`; it is not a `Dynamic` map and does not box
every value behind a separately allocated pointer.

The currently generated value families are `Bool`, Haxe `Int`, payload-free
Haxe enums, Haxe `String`, and finite closed records. The compiler preserves
the exact nominal type of a String-backed abstract. It does not unwrap that
value to a generic string or integer slot.

Bool, Int, and payload-free enums have no owned children. The compiler uses
the original size-and-alignment constructor, and the runtime copies their bytes
directly. Their types are still exact: `Int` is the validated signed `int32_t`
mapping, and each fieldless Haxe enum remains its own nominal native C enum.

A runtime-backed String is reference-counted. The compiler therefore gives its
map specialization an exact copy/assign/destroy callback trio. The callbacks
retain before publication and release the replaced or removed owner exactly
once. A literal-backed String remains allocation-free through the same typed
slot contract.

A record may contain other admitted direct values, including nested Arrays,
Bytes, tagged optionals, and finite enums, as long as none of them needs
collector tracing. If the record owns a reference-counted child, the compiler
also generates one type-specific callback trio and creates the map with
`hxc_string_map_ref_create_with_ops`. These callbacks roll back earlier retains
if a later retain fails, and release owned fields in reverse order. The runtime
knows when to call the policy. The generated functions know the exact type.

Keeping `hxc_string_map_ref_create(allocator, size, alignment, out_map)` is an
intentional compatibility decision. Previously generated trivial maps continue
to compile against the same-major runtime ABI. The additive
`create_with_ops` entry point is selected only when the stored value really
needs lifetime work.

Keys are compared by canonical UTF-8 contents and copied into table-owned
storage, so a temporary String view cannot leave a dangling pointer.
Initializing another local from a map retains the same mutable table. A map,
`Bytes` or iterator local that owns its object can also get a new value:
generated C keeps the new object first, then releases the old one. The
assignment must be its own statement, and no larger expression may enclose it,
as for an Array local. An explicit
`Null<Map<String, V>>` uses the same pointer carrier: `NULL` is absence, map
identity equality compares pointers, and retain/release treat `NULL` as a
successful no-op so ordinary cleanup needs no special branch. Operations that
need a table still reject `NULL`. Most `get` operations return a tagged nullable
value, so an absent key is distinct from every valid stored value, including
`false`. A managed String result instead uses its exact nullable String carrier:
`NULL` means missing, and a present result owns one retained String reference.
Discarding either result still performs the required cleanup. A present managed
record result owns its copied nested values until optional cleanup releases
them. Empty keys are valid String values and do not need a sentinel.

Growth and insertion are checked and failure-atomic: an allocation or value-copy
failure does not publish a partial entry, and a failed replacement preserves the
old value. Rehashing relocates the table's existing bytes without logically
copying or destroying their owners; it is the same ownership move a
handwritten C table performs when replacing its slot block.

String keys compare their canonical UTF-8 bytes and use fixed FNV-1a hashing
over those bytes. Hashing and equality therefore agree for empty, ASCII, and
multibyte keys without depending on a C locale or process-specific seed.

`copy` creates a new table with the same allocator and value policy. Keys and
direct scalar values are copied into that table. Managed values use their exact
copy callback, so a shallow Haxe copy retains nested owners such as Strings or
Arrays without sharing the outer map. The result is published only after every
entry succeeds. If allocation or a value callback fails, the runtime destroys
the partial copy and leaves the source unchanged.

`iterator()`, `keys()`, and `keyValueIterator()` create typed snapshots at call
time. Iterator aliases share one cursor, but later map changes do not change
the snapshot. Key snapshots copy each UTF-8 key into an independent managed
String. Pair snapshots own both that key and the exact value copy. Thus, a
yielded key or pair remains valid after the iterator and source map are gone.
The snapshot retains the source map as its value-policy anchor. This keeps
nested Strings, Arrays, and other admitted owned values valid after the source
map local ends.

Primitive Bool and Int maps also support `toString()` with Eval-compatible
punctuation and scalar spelling. Entry order is the same order observed by the
three iterator producers; it is intentionally not a sorted-map contract.
Other admitted managed value families still receive a precise formatting
diagnostic until their ordinary `Std.string` operation is available.

Tagged payload enums remain unsupported as top-level map values because their
active union member needs a typed ownership policy. Float, class values,
abstracts with unsupported underlying storage, and unrelated reference families
remain outside this intentionally bounded specialization.

The Haxe fixture proves language semantics through generated C. The separate
handwritten-C native fixture injects allocator and callback failures directly,
so code generation and hxrt cannot accidentally validate the same bug
together. Records with collector-managed children use the separate
`gc-string-map` representation below. Other unsupported value families and
assignments that replace a map owned by a field still require their own typed
lifetime contracts.

<!-- hxrt-feature:gc-iterator -->
### `gc-iterator`

An Array whose elements can refer to collected objects belongs to the garbage
collector. For example, `nodes.iterator()` can be returned from a function after
the last other reference to `nodes` is gone. The collector counts no references,
so it would free the Array while the iterator still reads it.

This feature creates the same live cursor as `iterator` and registers the Array
as one exact root. The last release of the iterator removes the root. The next
collection can then free the Array. If the root cannot be registered, creation
returns the error and publishes no iterator. The compiler selects this feature
only for a collector-owned Array; other Arrays keep the plain cursor.

<!-- hxrt-feature:gc-string-map -->
### `gc-string-map`

A StringMap can store a record whose children need garbage collection. For
example, a record can combine a recursive enum containing an Array with a
Bytes buffer. The map keeps the enum graph alive, while its value callbacks
retain and release the Bytes buffer.

The compiler selects one representation from the complete Haxe source types.
This decision precedes recursive layout preparation, so function signatures
and local variables use the same carrier. Scalar maps and records without
collector-managed children keep the smaller `string-map` representation.

Collected maps reuse `hxc_typed_map_ref`, its descriptor, and its existing
failure-atomic table operations. Generated Haxe-to-C callbacks supply UTF-8 key
hashing and equality, exact value tracing, and copy and destroy operations.
Keys and record values remain unboxed. An alias shares table identity;
`copy()` creates independent membership while preserving shared child values.
The feature selects the owned String runtime for key copies, even when all
source keys are literals.

Value and pair snapshots register their exact collector children as roots.
Their generated lifetime callbacks also own copied Strings, Bytes, and other
reference-counted fields. Snapshot cleanup releases remaining values and
unregisters those roots. The existing bounded map snapshot contract still
applies; this does not claim unrestricted mutation-during-iteration parity
with every Haxe target.

Run the focused contract with:

```sh
python3 test/differential/string-map/run.py --collector-record-only --toolchain clang
```

It checks Eval expectations,
generated C at O0/O2, sanitizers, collection under pressure, reclamation, and
the compiler's abort policy when map allocation fails. Full Caxecraft
integration remains tracked by `haxe_c-3zuz` until its application gate passes.

<!-- hxrt-feature:bytes -->
### `bytes`

Compiler-selectable fixed-length binary storage for ordinary
`haxe.io.Bytes`. It preserves shared mutable identity, checks every position
and range, and releases storage after the final owner. `sub` creates an
independent copy, while overlapping `blit` behaves as if the source bytes were
saved before the destination changes. The slice depends on `alloc` for
run-time-sized ownership and on `string-literal` for the immutable String
carrier consumed by `Bytes.ofString`. Runtime-created sources select their own
construction and cleanup features independently. See
[Bytes runtime](bytes-runtime.md). The same feature also owns the checked
`hxc_bytes_ref_borrow_mutable_cstring` boundary: it publishes a mutable
`char *` only for live, non-empty storage containing a NUL byte. Schema-21
HxcIR restricts that pointer to one direct imported-C call; the typed binding
remains responsible for the foreign API's separate capacity convention.

<!-- hxrt-feature:bytes-string -->
### `bytes-string`

Selected when ordinary Haxe calls `Bytes.getString(position, length)` or
`Bytes.toString()`. This composition first checks that the requested byte range
exists, then validates that the complete range is well-formed UTF-8, and
finally copies it into a separately owned immutable Haxe `String`. Mutating or
releasing the original `Bytes` value cannot change the returned text.

When a helper returns that decoded String, haxe.c selects the managed String
return convention before it lowers either the helper or its callers. The helper
moves the new owner across the call; the caller becomes responsible for its
eventual release. The `bytes-string` root also selects the scalar String
dependency used to validate and describe that immutable text, while the plan's
`directDecisions` still distinguishes compiler-owned literal bytes from a
runtime-created String. Project emission compares those two independently
derived views and reports both lists if they disagree.

Keeping this work outside the basic `bytes` feature matters for binary-only
programs: storing images, packets, or world data does not pull in String
allocation and UTF-8 decoding merely because it uses `Bytes`. Explicit
`Encoding.RawNative` remains unsupported because its platform-dependent
meaning needs a separate target contract; it is not silently treated as UTF-8.
See [Bytes runtime](bytes-runtime.md) for the source API, ownership steps, and
failure evidence.

<!-- hxrt-feature:string-literal -->
### `string-literal`

Dependency-only, allocation-free carrier for compiler-owned valid UTF-8 literal
bytes, byte length, and trailing-NUL fact. Embedded NUL remains ordinary String
content. It is intentionally separate from the full string feature.

<!-- hxrt-feature:string-scalar -->
### `string-scalar`

Compiler-selectable, allocation-free inspection of immutable valid-UTF-8
String views. Admitted ordinary-Haxe roots are `length`, `charAt`,
`charCodeAt`, `substring`, `indexOf`, and `lastIndexOf`. Every index and result
position counts Unicode scalar values rather than UTF-8 bytes. `charAt` and
`substring` return borrowed views into the receiver; “borrowed” means the view
shares the receiver's immutable byte lifetime and owns nothing to free. Both
search operations allocate nothing: canonical UTF-8 lets them compare bytes
while advancing only across scalar boundaries and returning the corresponding
scalar position.

The slice also owns checked validation, scalar length/access, borrowed slicing,
comparison, and hashing used by the broader native String seed. A private
header-only decoder keeps those operations on one UTF-8 implementation without
creating another link-time feature. Selecting any admitted scalar operation
packages `string_scalar.c`, `string_scalar.h`, `string_decode.h`,
`string_literal.h`, `status.h`, and `base.h`; it packages neither `allocator.c`
nor `string.c`. Unlisted ordinary Haxe String methods still fail at the String
lowering boundary.
See [string runtime](string-runtime.md) and
[ADR 0004](adr/0004-utf8-scalar-string-contract.md).

<!-- hxrt-feature:string -->
### `string`

Compiler-selectable owned UTF-8 construction, reference-counted aliases,
builders, lossy decoding, locale-independent signed 32-bit and unsigned 64-bit decimal formatting,
and explicit CString conversion above `string-scalar`. A direct native call can
borrow already terminated text or receive one temporary terminated copy for an
interior view; generated code disposes that copy as soon as the call returns.
The integer formatter
is selected by the `from-int` HxcIR root used for `Std.string(Int)` and integer
interpolation; it preserves the existing allocator, failure-atomic output, and
owned String lifetime contracts. The `from-uint64` root provides the same ownership
and failure behavior for `c.UInt64` through `Std.string`, `Sys.println`, and
interpolation. It preserves every digit through `18446744073709551615` without
converting the value to Haxe Int or Float. Literal emission, `Std.string(Bool)`,
`Std.string(String)`, and allocation-free scalar operations do not select it.
`Std.string` with a String input reuses the input carrier and its ownership
plan. This operation is an identity, not an `hxrt` call. See
[string runtime](string-runtime.md) and
[ADR 0004](adr/0004-utf8-scalar-string-contract.md).

### `string-lower-case`

Compiler-selectable, locale-independent `String.toLowerCase()` conversion. It
depends on `string`, publishes a fresh managed String, and keeps its generated
Haxe Eval mapping table out of programs that do not convert case. It preserves
embedded NUL and changes only one scalar into one scalar. See
[lowercase conversion](string-runtime.md#lowercase-conversion).

<!-- hxrt-feature:string-float -->
### `string-float`

Compiler-selectable hosted formatting for `Std.string(Float)` and Float
interpolation. The `from-float` HxcIR root selects this feature. It depends on
`string` for allocation and ownership. It uses 12, 15, or 18 significant
digits and accepts the first text that parses to the original binary64 value.
It also changes the locale decimal separator to a dot. Freestanding programs
reject this feature because they do not provide the required formatter and
parser. See [string runtime](string-runtime.md#float-formatting).

<!-- hxrt-feature:string-split -->
### `string-split`

Compiler-selectable composition for ordinary Haxe `String.split`. It depends
on `array` and `string`, scans only valid Unicode-scalar boundaries, and stores
borrowed substring views in a managed `Array<String>`. Compiler-generated
element callbacks retain the source owner for every stored view and release it
when the Array element is destroyed. Partial allocation failure destroys the
partly built Array before returning an error. The separate feature keeps Array
support out of String programs that never split.

<!-- hxrt-feature:io -->
### `io`

One generated-Haxe semantic root family. Reachable `sys-println-literal`,
`sys-println-string`, and `trace-literal` HxcIR operations select this hosted
exact-length write-and-flush service. It depends on `status` and
`string-literal` and exposes only `hxc_io_println`. Literal-only programs still
pull in neither allocation nor full strings; runtime-String programs select
their separate String dependencies according to the expression that produced
the value.

<!-- hxrt-feature:thread -->
### `thread`

Compiler-selectable hosted POSIX synchronization. It owns recursive mutexes,
condition variables with an internal mutex, counting semaphore waits, bounded
timeouts, and isolated native thread-local keys. Every operation reports a
closed `hxc_status`; callers must dispose objects only after all users stop.
Selecting this feature adds `pthread`, while C11 atomic-only programs remain
runtime-free and have no pthread symbols.

<!-- hxrt-feature:thread-gc -->
### `thread-gc`

Compiler-selectable stop-the-world coordination for programs that combine
POSIX threads with collector-owned values. Each managed thread registers one
exact root chain and reaches generated safepoints. Collection and allocation
park every peer before the unchanged precise collector reads roots. This slice
depends on both `gc` and `thread`; neither standalone slice gains the other's
linkage or state.

<!-- hxrt-feature:object -->
### `object`

Compiler-selectable, collector-neutral payload descriptors. A descriptor
records exact `sizeof`/alignment expressions plus optional typed trace and
finalizer callbacks; a small validated runtime-owned header points to it.
Direct and nonescaping class storage does not select this feature, and the
slice contains no allocator, mark bit, root scanner, reflection table, or
collector. See [object and type descriptors](object-descriptors.md).

<!-- hxrt-feature:gc -->
### `gc`

Compiler-selectable precise, non-moving mark-and-sweep collection. It depends
on `alloc` and `object`, follows only exact descriptor fields and registered
stack/global/execution-context roots, provides explicit foreign pins, and
reports allocation/collection/pause counters. It does not scan arbitrary C
memory or add headers to direct classes. See [precise non-moving
collection](gc-runtime.md).

## Checked-in source classification

### Feature-owned production slices

Files below `runtime/hxrt/include/hxrt/` and `runtime/hxrt/src/` are the exact
feature-owned source inventory. They are production-quality C for their bounded
contracts, but availability still controls whether generated Haxe may select
them.

| File | Purpose and selection |
| --- | --- |
| `include/hxrt/base.h` | Dependency-only shared C types, visibility, alignment, and internal ABI macros. |
| `include/hxrt/abi.h`, `src/abi.c` | Native-seed ABI version query. No ownership or failure state. |
| `include/hxrt/status.h` | Dependency-only status vocabulary. No source or mutable state. |
| `include/hxrt/status_name.h`, `src/status.c` | Native-seed status-name evidence helper. |
| `include/hxrt/allocator.h`, `src/allocator.c` | Dependency-only allocator callbacks, owner lifecycle, checked arithmetic, and aligned hosted implementation; selected transitively by managed collections. |
| `include/hxrt/array.h`, `src/array.c` | Compiler-selectable resizable typed storage, shared Array identity, and element lifecycle. |
| `include/hxrt/int_map.h`, `src/int_map.c` | Compiler-selectable Int-keyed shared `Map<Int, Bool>` storage with exact unboxed keys, values, and membership. |
| `include/hxrt/iterator.h`, `src/iterator.c` | Compiler-selectable typed map snapshots and live Array cursors with one position shared by all standard Haxe Iterator aliases. |
| `include/hxrt/gc_iterator.h`, `src/gc_iterator.c` | Compiler-selectable live Array cursors that keep a collector-owned Array rooted. |
| `include/hxrt/string_map.h`, `src/string_map.c` | Compiler-selectable String-keyed shared map storage with copied keys and exact unboxed values. |
| `include/hxrt/typed_map.h`, `src/typed_map.c` | Compiler-selectable exact-layout storage shared by ObjectMap identity and EnumValueMap recursive-value specializations. |
| `include/hxrt/bytes.h`, `src/bytes.c` | Compiler-selectable fixed-length mutable byte storage, shared identity, checked ranges, and overlap-safe copying. |
| `include/hxrt/bytes_string.h`, `src/bytes_string.c` | Compiler-selectable checked UTF-8 decoding from mutable Bytes into a separately owned String. |
| `include/hxrt/gc.h`, `src/gc.c` | Compiler-selectable precise non-moving collector, exact roots/pins, pressure policy, and observable reports. |
| `include/hxrt/thread.h`, `src/thread.c` | Compiler-selectable hosted POSIX mutex, condition, semaphore, and TLS adapter. |
| `include/hxrt/thread_gc.h`, `src/thread_gc.c` | Compiler-selectable stop-the-world composition for managed POSIX threads. |
| `include/hxrt/object.h`, `src/object.c` | Compiler-selectable immutable managed-payload descriptors and exact trace/finalizer dispatch; no allocation or collection. |
| `include/hxrt/string_literal.h` | Compiler-selectable dependency-only direct literal layout. |
| `include/hxrt/string_scalar.h`, `include/hxrt/string_decode.h`, `src/string_scalar.c` | Compiler-selectable allocation-free UTF-8 scalar inspection, including ordinary Haxe `String.charAt`; the decoder header is an internal implementation shared with the broader String seed. |
| `include/hxrt/string_split.h`, `src/string_split.c` | Compiler-selectable Unicode-scalar `String.split` composition over managed Array storage and retained String slices. |
| `include/hxrt/string.h`, `src/string.c` | Native-seed owned UTF-8 construction, builders, lossy decoding, and CString machinery. |
| `include/hxrt/io.h`, `src/io.c` | Hosted compiler-selectable length-delimited String output and explicit status. |

Each file begins with a local source contract naming its feature, selection
mode, callers, dependencies, and important ownership/failure/thread/ABI effects.
Inline comments explain implementation choices that are easy to accidentally
make undefined, non-atomic, alias-unsafe, or semantically broader.

### Provisional umbrella

`runtime/hxrt/include/hxc_runtime.h` is a native-smoke umbrella over all seed
headers plus legacy inline Int32 helpers. It is intentionally absent from the
feature artifact graph, is never copied by selective compiler packaging, and is
not a stable public header. New generated code must include exact feature
headers or use direct/program-local compiler output; it must not select this
umbrella as a hidden core.

### Test fixtures

Everything under `runtime/hxrt/test/` is independent native input, never
generated C and never a packaged runtime source. In particular,
`public_header_cpp.cpp` is C++ because it proves that the provisional C header
surface is consumable under C++17 and that `extern "C"`, layout, and alignment
contracts survive a C++ compiler. It does not mean the compiler emits C++ or
that a stable public C++ API exists.

The differential and feature-graph files under `test/` are executable evidence,
not runtime implementation. They may request `native-seed-fixture` planning for
unconnected slices or compile ordinary Haxe through the production planner for
the explicitly compiler-selectable closures.

### Generated and external files

When a plan is nonempty, copies appear under the generated project's
`runtime/include/` and `runtime/src/` paths. Those copies are normal Reflaxe-
owned generated artifacts and must not be edited. The source of truth remains
the checked-in feature-owned file whose digest is recorded in the catalog.

System headers, libc implementations, GCC/Clang, Haxe or Eval oracles, Raylib,
and future platform SDKs are external dependencies or test authorities. They do
not become `hxrt` features merely because a fixture links them.

## Adding or changing a runtime feature

A runtime change is complete only when all of the following move together:

- the semantic gap is shown to resist direct C and reasonable bounded
  program-local specialization;
- HxcIR carries a named runtime intent and explicit failure/cleanup effects;
- the typed catalog defines stable roots, dependencies, exact files, symbols,
  environments, policy eligibility, rationale, documentation, and evidence;
- every new header/source has a file-level source contract and comments for
  non-obvious lifetime, aliasing, overflow, failure-atomicity, or platform code;
- the source-positioned requirement analyzer and plan snapshot prove root and
  dependency provenance;
- native and differential tests cover semantics, warnings, failure paths,
  allocations, code size, and performance where the feature is hot;
- runtime-free neighboring cases still prove complete `hxrt` absence;
- the manifest/schema snapshots, focused documents, capability claims, and ABI
  version are reviewed intentionally.

Reserved IDs are not empty implementations. Until their owner task supplies all
of this evidence, requesting them must continue to fail closed.
