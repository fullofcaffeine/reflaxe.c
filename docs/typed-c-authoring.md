# Typed C authoring contract

This document defines the first executable Haxe-facing contract for authoring C
declarations in `reflaxe.c` and its first target-owned dependency planner. It
refines [ADR 0002](adr/0002-haxe-first-typed-c-authoring.md) without claiming
arbitrary `c.*` lowering or production public-header emission.

## Current status

The M0 contract plus M1 declaration-planning slice do five things:

1. type-checks zero-runtime `c.*` contracts for exact-width integers, pointers,
   references, spans, arrays, C strings, ownership, allocators, volatility, and
   atomics;
2. validates canonical `@:c.*` declaration and build metadata after Haxe typing;
3. produces a deterministic structural `TypedCContractSnapshot` whose schema 2
   build facts retain sorted declaration provenance;
4. reports `HXC5002` at the originating Haxe span for the validation slice it
   understands; and
5. computes a typed, deterministic `CDeclarationPlan` for header/source
   placement, includes, portable guards, forward declarations, and complete-type
   ordering before any file is emitted.

The declaration-contract report itself does **not** lower types, emit C, prove
an ABI layout, expose raw C, or make `c.Unsafe` operational; its explicit status
remains `contract-seed-no-lowering`. Production lowering now consumes three
separate bounded surfaces. E2.T08 and its bounded storage extension admit
nonempty literal-backed `CArray<T, N>` plus positive compile-time-sized
`CArray.zero` automatic storage and local `Span<T>`/`ConstSpan<T>` borrowing,
indexing, and iteration. The exact-width storage extension also admits the
direct, non-failing subset of `c.IntConvert.exact` and
`c.IntConvert.modulo`. The first E6 vertical slice admits reached hand-authored
extern C declarations with exact names and headers for scalars, typedefs,
fieldless enums/constants, by-value structs, explicit binary32 `c.Float32`
values, and statically selected borrowed `CString` arguments. An ordinary
closed Haxe record may contain one of those already admitted by-value structs;
the imported header still owns its layout, and the containing generated record
remains a private Haxe implementation detail. For an example of sorting these
records, see [imported C values in Arrays](array-runtime.md#imported-c-values).

A direct imported call may also
receive `c.Ref.to(localOrField)` for one mutable scalar out-parameter whose C
callee uses the address only until that call returns. A runtime-backed call may
use `c.CStringRef.to(text)` to lend one immutable Haxe String to exactly one
non-retaining imported C call. It validates NUL termination and embedded NUL
through the existing String runtime without copying. Use
`c.CStringArg.to(text)` when an interior String view must also work. That
carrier borrows terminated storage and otherwise owns one temporary copy only
until the native call returns. A mutable text API may
similarly use `c.CStringBufferRef.to(bytes)` to lend one managed byte allocation
as mutable text to exactly one direct imported call; unlike `c.Ref`, that
carrier selects the narrow Bytes runtime and never exposes a general pointer.
Other `c.*` operations remain fail-closed. `c.Syntax` and `c.Unsafe` are
deliberately empty authority markers until their owning safety and inspection
work is complete.

Profile-aware validation now rejects `@:c.pack(...)` on a
`@:c.layout(c.Layout.Struct|Union)` declaration in `metal` with `HXC5002`.
Packing remains unavailable until a target-ABI probe and structural packed C
declaration can prove it. This does not affect E3.T01's ordinary private closed
anonymous records, which use strict C11 layout and no typed-C metadata.

## Choosing Haxe or C-shaped semantics

`portable` and `metal` use one compiler pipeline. A profile changes which
representations and fallbacks are allowed; it does not silently redefine an
ordinary Haxe operation. For example, `Array<T>` keeps Haxe's shared identity
on assignment in both profiles, and `Array.copy()` means a shallow copy into a
different Array in both profiles. The compiler may select more direct C when it
can prove that doing so preserves those observations, but it may not turn the
copy into a pointer alias merely because the build selected `metal`.

The source type is how a developer asks for genuinely C-shaped behavior:

| Intent | Haxe-facing type | Observable contract |
| --- | --- | --- |
| Familiar growable Haxe collection | `Array<T>` | Assignment aliases the same Array; `copy()` creates a different Array while shallow-copying its elements; the compiler owns the required lifetime work. |
| Fixed inline C storage | `c.CArray<T, N>` | The compile-time length is part of the type and admitted values lower to direct C array storage without a resizable-Array runtime object. |
| Mutable borrowed view | `c.Span<T>` | A pointer and element count allow bounded access to caller-owned storage; the span does not extend the storage lifetime. |
| Read-only borrowed view | `c.ConstSpan<T>` | The same bounded borrow without mutation through the view. |
| Foreign C declarations and calls | typed externs plus `@:c.*` metadata | The authoritative C header owns the ABI; haxe.c validates and calls that declared surface instead of recreating it as raw text. |

“Borrowed” means the view may use storage during a proven lifetime but does not
own or free it. “Shallow copy” means the new collection receives copied element
values without recursively cloning objects or nested collections. For a
reference-like element, both collections may therefore still refer to the same
object even though resizing or destroying one collection cannot invalidate the
other.

This gives application code two complementary styles:

1. Start with ordinary Haxe and let the compiler choose readable, efficient C
   that preserves Haxe behavior.
2. Choose a typed `c.*` carrier at a focused boundary when fixed layout,
   borrowing, explicit ownership, or a foreign ABI is itself part of the
   program's meaning.

The second style is explicit rather than inferred from performance folklore.
Current production evidence admits only the bounded `CArray`, span, exact-width
integer, and extern surfaces described in this document. Other low-level forms
remain fail-closed until their typed lowering and lifetime checks exist.

## Declaration planning boundary

`CDeclarationPlanner` consumes the snapshot without consulting filesystem,
process, locale, runtime, or compiler-server state. It applies these rules:

- a complete-type edge orders declarations in one header or adds the target's
  generated header when the definitions are separated;
- a pointer-only edge adds a typed struct/union/opaque forward declaration and
  never adds an include merely for convenience;
- a headerless opaque declaration with an authored include is treated as an
  external authority, so that include is propagated to consumers instead of
  guessing the foreign tag/typedef shape;
- identical includes and source reasons are merged, with system includes before
  local includes and both groups sorted by UTF-8 bytes;
- public headers cannot acquire complete private definitions, while an opaque
  pointer may intentionally hide a private implementation; and
- generated guards use a readable uppercase path such as
  `HXC_CAXECRAFT_DOMAIN_BLOCK_COORD_H_INCLUDED`; only two paths that normalize
  to the same guard base receive distinct compact hash suffixes.

Impossible complete-type cycles, complete source-only dependencies from a
header, missing finalized forward names, mixed header visibility, and conflicting
include kinds fail with actionable `HXC5002` errors. The plan retains every
include reason so later inspection can explain both authored build facts and
derived complete/external dependencies.

The checked-in `test/declaration_plan` adapter renders a narrow structural C AST
corpus from this plan. Its headers are compiled independently and together by
the native matrix. That is executable planning evidence, not the production
E1.T07 output writer, export ABI, or proof of arbitrary Haxe declaration
lowering. Planning selects no `hxrt` feature.

## Exact-width integer conversion boundary

Exact-width carriers intentionally do not inherit Haxe `Int` arithmetic or
implicit lossy conversions. Application code states its intended value rule
through a typed compiler contract:

```haxe
final red:c.UInt8 = c.IntConvert.modulo(sourceRed);
final redForMath:Int = c.IntConvert.exact(red);
```

The assignment, return, or argument context infers the target type. `exact`
requires every source value to be representable by that target. `modulo`
requires an unsigned target and retains the low target-width bits. Lowering
accepts only non-failing direct-C decisions between Haxe `Int`/`UInt` and the
exact-width `c.Int*`/`c.UInt*` family. It records the conversion in HxcIR and
emits a structural C cast without allocation, a helper, or `hxrt`.

An invalid mode, a signed reconstruction helper, a checked/failing conversion,
or a target-ABI integer reports source-positioned `HXC1001` and leaves no
artifact. Haxe `cast` is not an alternative conversion API: it is an unchecked
type assertion and remains forbidden in repository-owned Haxe. See
[UB-safe primitive arithmetic and typed integer conversions](arithmetic-semantics.md)
for the executable matrix and exact boundary.

## Direct import boundary

`CImportRegistry` consumes the same typed snapshot together with the real
typed-AST declaration graph. It prepares every reached import before symbol
finalization, then lowers exact names only through `CSymbolRegistry`. A valid
import has these properties:

- every reached type, constant, field, and function resolves one exact external
  C name. A header-owned `extern` declaration defaults to its identical Haxe
  type/field spelling; `@:c.name` is required only when the native spelling
  differs;
- an authoritative `@:c.include` supplies the definition; generated C never
  recreates the foreign struct, enum, or typedef;
- an imported enum name is the header's typedef use-site spelling, so anonymous
  `typedef enum { ... } Name` declarations remain usable without inventing a tag;
- a direct one-level typedef alias to an imported struct preserves its exact C
  typedef identity in the import plan while sharing the target struct's HxcIR
  value representation. This needs no wrapper or conversion; alias chains,
  cycles, and cross-family aliases remain fail-closed;
- functions are static extern, fixed-arity, non-callback C calls whose admitted
  parameter and result types are exact scalars or by-value imported values.
  One direct scalar or complete imported-struct parameter may instead use the
  call-scoped `c.Ref` contract described below. An explicitly marked variadic
  declaration may be called with its fixed prefix only;
- imported struct fields are ordinary typed HxcIR places, so reads and writes
  stay structural rather than becoming C fragments;
- a `String` literal, or a conditional/switch whose every reachable result is a
  literal, can construct the program-local `c.CString` carrier. Helpers and
  locals may propagate that proven carrier to a direct native call. The
  compiler validates every literal's UTF-8 byte length, rejects embedded NUL,
  emits immutable translation-unit storage, and performs no allocation.
  Runtime-created `String` values use the separate explicit `c.CStringRef` or
  `c.CStringArg` contract below. Retained foreign pointers remain rejected; and
- reached include, logical library, pkg-config, and framework facts are
  deduplicated with declaration provenance in the neutral build plan. Merely
  declaring an unused extern selects no fact and no runtime feature.

### Call-scoped mutable out parameters

Some C functions return a small result by changing storage supplied by their
caller. Haxe names that intent explicitly:

```haxe
extern class NativeToggle {
	public static function update(active:c.Ref<Bool>):Void;
}

var active = false;
NativeToggle.update(c.Ref.to(active));
```

`c.Ref.to(active)` does not allocate a pointer wrapper. haxe.c proves that
`active` is a mutable local, field, or indexed element with the exact C carrier,
emits its address with C's `&` operator, and lets the imported function use that
address until the call returns. The Haxe value remains the owner of the
storage. The same rule admits a fully initialized, complete imported struct
such as a header-owned `struct stat`; the callee may update it during that call
but may not retain its address.

Here is that struct form from the [C import test](../test/c_import/). The Haxe
declaration names a struct that a C header owns, and the call lends one local
value to a C function:

```haxe
@:c.layout(c.Layout.Struct)
@:c.name("pointlib_point")
@:c.include("pointlib.h", c.IncludeKind.Local)
extern class Point {
	public var x:Coord; // a 32-bit integer, named in the C header
	public var y:Coord;
}

PointLib.translateInPlace(c.Ref.to(inPlace), PointLib.one, PointLib.five);
```

The [generated C](../test/c_import/expected/program.c) uses the struct, the
function, and the constants of the C header directly:

```c
struct pointlib_point *hxc_l_tmp_native_call_ref_n3 = &hxc_l_inPlace;
pointlib_point_translate_in_place(hxc_l_tmp_native_call_ref_n3, POINTLIB_COORD_ONE, POINTLIB_COORD_FIVE);
```

The extra pointer variable is noise that we want to remove.

This first contract is intentionally smaller than a general borrow checker.
The reference cannot be stored in another Haxe value, returned, passed through
an indirect function, made from a temporary such as `c.Ref.to(true)`, or used
for a managed value. Ordinary Haxe records and partial or uninitialized
imported structs are not admitted. A binding generator must also record the
callee's call-only lifetime explicitly: Clang can prove that a header says
`bool *`, but C type spelling alone cannot prove that the library does not keep
the pointer.

### Call-scoped immutable text

Runtime data such as a localized UI label is an ordinary Haxe `String`, but a
non-retaining C drawing function receives `const char *`. The boundary remains
explicit at the call:

```haxe
extern class NativeLabel {
	public static function draw(text:c.CStringRef):Void;
}

final label = runtimeCatalog.text(locale, message);
NativeLabel.draw(c.CStringRef.to(label));
```

`CStringRef.to(label)` creates no Haxe object and does not widen `String` to a
general pointer. haxe.c keeps the String owner alive, asks hxrt to validate a
stable trailing NUL and reject embedded NUL, passes only the checked `const
char *` to one direct imported call, then resumes normal String cleanup. HxcIR
rejects storing, returning, forwarding, branching with, or consuming that
pointer twice. Static text should continue to use `c.CString`; C functions that
retain text need a separately owned conversion and are not admitted by this
call-scoped carrier.

Use `c.CStringArg` when the same non-retaining C function must also accept an
interior String view:

```haxe
extern class NativeLabel {
	public static function draw(text:c.CStringArg):Void;
}

NativeLabel.draw(c.CStringArg.to(label.substring(0, 8)));
```

The compiler first evaluates every Haxe argument. Immediately before the C
call, hxrt borrows text that already has a trailing NUL or creates one exact
temporary terminated copy. HxcIR requires the native call to consume the
pointer once and requires disposal immediately after that call. Embedded NUL
fails before C runs. Use `CStringRef` when allocation must be forbidden; use
`CStringArg` when accepting a safe interior view is more important.

### Call-scoped mutable text buffers

C text editors such as Raygui's text box receive a mutable `char *` plus a byte
capacity. The C function edits storage supplied by its caller and promises not
to retain the pointer. Haxe keeps that storage under an ordinary `Bytes` owner:

```haxe
extern class NativeText {
	public static function edit(text:c.CStringBufferRef, capacity:Int):Bool;
}

final text = haxe.io.Bytes.alloc(64);
// Initialize valid UTF-8 and leave a NUL byte inside the allocation.
NativeText.edit(c.CStringBufferRef.to(text), text.length);
```

`CStringBufferRef.to(text)` is a compiler intrinsic: it describes a lowering
operation and creates no Haxe wrapper at run time. haxe.c emits a checked hxrt
call that validates the live, non-empty `Bytes` owner and finds a NUL byte
inside its bounds. HxcIR then permits that `char *` result as exactly one
argument to the direct imported C call. It cannot become a local field, return
value, control-flow argument, indirect-call receiver, or second call argument.
The owner and its normal cleanup remain unchanged, so Haxe reads the native
mutation through the same `Bytes` value after the call.

This low-level carrier proves storage and call lifetime; it cannot infer an
arbitrary C API's capacity convention. The typed library wrapper must reserve
space for the final NUL, pass the allocation's exact byte length, preserve
valid UTF-8, and document that the native function does not retain the pointer.
Passing a larger capacity than the real allocation is an unsafe wrapper bug.
A binding generator must therefore record the pointer/capacity relationship
from the reviewed API contract instead of treating any neighboring integer as
proof. The focused Bytes fixture uses an independent C implementation that
checks this relationship and runs under strict C11, C++17 header consumption,
AddressSanitizer, and UndefinedBehaviorSanitizer.

### Exact C `float` values

Haxe `Float` deliberately remains binary64 `double`, so a foreign C `float`
must use the distinct `c.Float32` carrier in constants, fields, parameters, and
results. Conversion is explicit at the Haxe/C seam:

```haxe
final nativeScale:c.Float32 = c.Float32.fromFloat(scale);
final scaleForHaxe:Float = nativeScale.toFloat();
```

Narrowing is round-to-nearest, ties-to-even; widening is exact. NaN stays NaN
without a payload guarantee, infinities and signed zero preserve their sign,
subnormals are supported, and finite overflow narrows to same-signed infinity.
No implicit `Float`/`c.Float32` coercion exists, so ordinary Haxe arithmetic
does not silently become single precision. Reachable Float32 projects emit
structural target-side binary32 assertions and select no helper or `hxrt`.
See [ADR 0008](adr/0008-primitive-representations-and-conversions.md) for the
full rounding and foreign floating-environment contract.

For example, the executable point-library fixture uses ordinary Haxe declarations:

```haxe
@:c.layout(c.Layout.Struct)
@:c.name("pointlib_point")
@:c.include("pointlib.h", c.IncludeKind.Local)
extern class Point {
  @:c.name("x") public var x:Coord;
  @:c.name("y") public var y:Coord;
}

@:c.include("pointlib.h", c.IncludeKind.Local)
@:c.link("pointlib")
extern class PointLib {
  @:c.name("pointlib_point_translate")
  public static function translate(point:Point, dx:Coord, dy:Coord):Point;
}
```

The same fixture also proves a transparent native alias:

```haxe
@:c.name("pointlib_point_alias")
@:c.include("pointlib.h", c.IncludeKind.Local)
extern typedef PointAlias = Point;
```

Calls may use `PointAlias` exactly where the C header does while field/place
semantics reuse `Point`'s imported layout. The compiler does not synthesize a C
typedef or an adapter because the authoritative header already owns both.
Raylib's `Camera` alias uses this same reusable path; see
[the raw core binding](raylib-raw-core.md).

### Header-owned struct values

Use `c.StructInit.make` when ordinary Haxe code must construct a struct whose
definition belongs to an imported C header. The result type comes from the
surrounding assignment or return, while the argument must be one direct closed
object literal. The compiler checks every imported field and type, preserves
Haxe evaluation order, and emits a designated C compound literal. It is not a
general cast, allocation, wrapper, or raw-C escape hatch.

This intrinsic exists because Haxe cannot otherwise express “this object
literal has the exact nominal layout owned by that C header” without an
unchecked cast or duplicated ABI declaration. See the runtime-free use in
[the Raylib semantic core](raylib-semantic-core.md).

Use `c.StructInit.zero()` when a system function needs initialized storage but
the Haxe implementation does not know or care about each header-owned field:

```haxe
var facts:PosixStat = c.StructInit.zero();
PosixSystem.inspectDescriptor(descriptor, c.Ref.to(facts));
```

haxe.c emits the structural C initializer `(struct stat){0}`. This gives every
field a defined zero value before the system call without pretending that Haxe
may read uninitialized memory. The intrinsic is restricted to complete,
wholly unmanaged imported structs. It does not zero ordinary Haxe records,
managed fields, opaque structs, pointers to unknown storage, or arbitrary byte
ranges. Schema-22 HxcIR records the operation explicitly as `zero-aggregate`,
so validation and later analyses see the lifetime-safe initialization rather
than an opaque C fragment.

### Calls to variadic declarations without optional arguments

Some system declarations use C's `...` even when a particular mode needs no
optional argument, such as `open(path, O_RDONLY)`. Mark that reviewed header
fact explicitly:

```haxe
@:c.variadic
public static function openPath(path:c.CStringBufferRef, flags:Int):Int;
```

The Haxe signature names only the fixed prefix. haxe.c admits a direct call with
exactly those arguments and emits the header-owned variadic call unchanged.
Passing even one optional argument remains unsupported because C's default
argument promotions and the optional value's ownership still need a typed
contract. Haxe rest parameters are not an alternative: they describe a Haxe
collection, not the C ABI.

The identity default is still an exact ABI fact, not a generated-name
heuristic. `CSymbolRegistry` validates it against C spelling, reserved names,
and namespace collisions and records it as the requested external name. A
default C calling convention on a header-owned fixed-arity function is likewise
implicit; non-default conventions remain explicit metadata. This is why a raw
binding can write `public static function BeginDrawing():Void` without repeating
either `@:c.name("BeginDrawing")` or `@:c.callingConvention(C)`.

Callbacks, optional variadic arguments, native pointers, retained strings, opaque resource
ownership, unions, bit fields, packed layouts, source preprocessor definitions,
C++, and inferred or exported ABI remain outside this slice. They fail with source-positioned `HXC3000` and
leave no plausible artifact; adding an unsafe cast or raw C string is not an
escape hatch.

## C concepts expressed in Haxe

| C concept | Haxe-facing form | Why this form |
| --- | --- | --- |
| Functions, modules, enums, constants | Ordinary typed Haxe declarations | Haxe already models them and supplies IDE/type-checker support. |
| Exact integer widths and `size_t`-class types | `c.Int8` through `c.UInt64`, `c.Size`, `c.PtrDiff`, `c.IntPtr`, `c.UIntPtr` | They must not inherit Haxe `Int` semantics or an assumed host width. |
| Exact C binary32 value | `c.Float32`, with explicit `fromFloat`/`toFloat` | Haxe `Float` remains binary64; a lossy foreign narrowing must be visible and target-qualified. |
| Integer value conversion | `c.IntConvert.exact(value)`, `c.IntConvert.modulo(value)` | Conversion intent stays distinct from an unchecked type assertion; the inferred target is admitted only when the compiler proves the named direct semantics. |
| Pointers and qualifiers | `c.Ptr<T>`, `ConstPtr<T>`, `NullablePtr<T>`, `Ref<T>`, `ConstRef<T>`, `RestrictPtr<T>`, `VolatilePtr<T>` | Nullability, borrow shape, mutability, and aliasing obligations stay visible in types. |
| Function pointers, arrays, and views | `c.FunctionPtr<T>`, `CArray<T, N>`, `Span<T>`, `ConstSpan<T>`, `CString`, `CStringRef`, `CStringArg`, `CStringBufferRef`, `StringView` | Application code does not reconstruct declarators or pointer/length pairs as strings. The admitted fixed-array slice preserves `N` for direct nonempty literals and bounded compiler-known `CArray.zero` storage, then lowers local span views without runtime objects. `CStringRef.to(text)` is a checked allocation-free String borrow; `CStringArg.to(text)` may make one call-scoped copy for an interior view; `CStringBufferRef.to(bytes)` is the separate runtime-backed mutable-text borrow. Broader forms remain reserved. |
| Ownership and allocation | `c.Owned<T>`, `Borrowed<T>`, `Allocator`, `Arena`, `Result<T, E>` | Ownership and failure cannot disappear behind a convenient call. |
| Struct, union, enum, or opaque intent | ordinary declaration plus `@:c.layout(c.Layout.*)` | Layout is a declaration fact that Haxe syntax alone cannot state. |
| Header group and stable native name | `@:c.header("path.h", c.Header.Public\|Private)` and `@:c.name("symbol")` | The compiler can derive guards, forward declarations, dependencies, and ordering. |
| Packing, alignment, bit fields | `@:c.pack(n)`, `@:c.align(n)`, `@:c.bitField(n)` | Literal validation is source-local; native `_Static_assert` and ABI probes remain authoritative. |
| Linkage, visibility, convention, section | `@:c.linkage(c.Linkage.*)`, `@:c.visibility(c.Visibility.*)`, `@:c.callingConvention(c.CallingConvention.*)`, `@:c.section("...")` | These are explicit, inspectable target boundaries and can be rejected against capabilities. |
| External build inputs | `@:c.include`, `@:c.link`, `@:c.define`, `@:c.pkgConfig`, `@:c.framework` | Literal facts enter one neutral manifest; optional CMake/Meson files derive from its typed values and never concatenate shell or raw preprocessor code. |
| Compile-time invariant | `c.StaticAssert.require(literalBool, "reason")` | It gives an immediate Haxe diagnostic. Native size/alignment facts still require emitted C assertions. |

Empty `c.Lib`, `c.Build`, or `c.Export` marker objects were not added merely to
mirror nouns from the PRD. Build and export intent belongs on typed declarations
through validated metadata until a concrete use case demonstrates that a value
API is clearer.

## Canonical metadata

The M0 spellings are namespaced and case-sensitive:

```haxe
@:c.layout(c.Layout.Opaque)
@:c.name("widget_storage")
extern class WidgetStorage {}

@:c.layout(c.Layout.Struct)
@:c.header("widget.h", c.Header.Public)
@:c.name("widget_config")
@:c.align(8)
extern class WidgetConfig {
  public var capacity:c.Size;
  public var storage:c.NullablePtr<WidgetStorage>;
}

@:c.header("widget.h", c.Header.Public)
extern class WidgetApi {
  @:c.export
  @:c.name("widget_recommended_capacity")
  @:c.linkage(c.Linkage.External)
  @:c.callingConvention(c.CallingConvention.C)
  public static function recommendedCapacity(config:c.ConstRef<WidgetConfig>):c.Size;
}

@:c.layout(c.Layout.Opaque)
@:c.include("sqlite3.h", c.IncludeKind.System)
@:c.link("sqlite3")
@:c.define("SQLITE_THREADSAFE", 1)
@:c.pkgConfig("sqlite3")
extern class SQLite3 {}
```

Metadata enum parameters must use their canonical `c.*` value, not an
unconstrained string. Paths, names, integer values, and build values must be
compile-time literals. Unknown `@:c.*` metadata is an error so a typo cannot
silently change a header or ABI contract.

Header paths are normalized relative `.h` paths. Includes are normalized
relative paths. Link, package, and framework entries are logical names, not
flags or shell fragments. Sysroots, target triples, arbitrary compiler options,
and platform capability selection belong to the resolved build model rather
than source metadata.

Explicit C identifiers may not use C keywords, underscore-prefixed or
double-underscore implementation-reserved forms, or the `hxc_` / `hxrt_`
namespaces. Exact `@:c.name` values are never rewritten. Duplicate checks follow
C namespaces: tags are separate from ordinary symbols and members are separate
per aggregate. The [deterministic symbol registry](symbol-naming.md) supplies
documented `hxc_api_` public defaults when a name is omitted and records every
generated collision; the spelling is still pre-1.0 because E7 and E10.T09 own
public ABI stabilization and compatibility policy.

## Verification layers

The current Haxe macro validates only facts it can know soundly: metadata shape
and literals, normalized paths/names, declaration/layout compatibility,
power-of-two pack/alignment syntax, duplicate explicit symbols, opaque values
embedded by value, and impossible by-value declaration cycles. It also derives
typed declaration dependencies, including forward-declarable pointer edges.
Resolved-profile checks additionally reject the currently unsupported metal
packing combination before a declaration snapshot can be mistaken for layout
evidence.

The declaration planner now owns complete-versus-forward dependency structure,
header/source grouping, include provenance, and the complete-type/public-private
conflicts described above. Later compiler analyses still own broader qualifier
and ownership consistency, callback lifetime, exported-ABI leakage, variadics,
target capabilities, and non-include build-fact conflicts. The bounded
direct-import registry validates and reaches the exact supported subset; native
authority remains separate:

- Clang-derived facts define imported declarations and layouts;
- generated `_Static_assert` checks size, alignment, offset, and configuration;
- C and C++ consumers compile generated public headers independently; and
- ABI probes and manifests compare actual symbols and layouts.

The macro never writes files. `TypedCNameFinalizer` consumes its schema-2
snapshot without reparsing metadata, preserves exact names, assigns deterministic
defaults, and supplies finalized names to declaration planning. During M0, the
implementation-only
`reflaxe_c_contract_report` define prints its deterministic JSON payload for the
compile-backed snapshot test. The whole-program compiler now consumes the same
snapshot for the bounded reached direct-import slice and emits its C, build
plan, and runtime-free proof through Reflaxe output ownership. General typed-C
declaration emission and `hxc inspect macros` remain later E6/E7/E8 work.

The fixture compiles equivalent roots in opposite reference orders and runs a
valid/invalid/valid sequence through one Haxe compiler server. The reports must
remain byte-identical and the failed request must not contaminate its successor.

## Admission record

Two compile-time mechanisms are admitted by this slice:

- `TypedCContractMacro` exists because ordinary Haxe cannot express header,
  layout, linkage, or build facts. Its input is typed declarations plus a
  constrained canonical metadata vocabulary; its output is a typed structural
  snapshot. Expansion is deterministic and its M0 effects are allocation
  `none`, ownership `declarative-only`, unsafe `none`, C-target-only portability,
  and an empty runtime-feature list.
- `c.StaticAssert.require` exists for a local, source-positioned compile-time
  invariant. It accepts a Bool literal and literal explanation, expands to no
  runtime operation, and selects no runtime feature.

No application DSL and no raw-C macro is admitted by this slice. A future DSL
must separately show why ordinary Haxe, this metadata vocabulary, and existing
typed abstractions are insufficient; add positive, negative, determinism,
inspection, and no-runtime evidence; and document ownership and unsafe effects.

## Downstream ownership

- E0.T04 integrates the complete compiler/macro and non-macro type-check gate;
  E0.T06 owns diagnostic catalog machinery.
- E1.T01 and E1.T03 provide structural C declarators plus typed
  include/forward/complete declaration planning; E1.T04 now supplies the
  deterministic symbol registry/default-name finalizer, and E1.T07 owns
  production multi-file emission of its manifest shape.
- E2.T08 owns the narrow fixed-array/span operational slice documented in
  [fixed arrays and span-based iteration](span-lowering.md).
- E3 owns aggregate representation, pointer/ownership operations, and unsafe
  lexical enforcement.
- E6.T03-E6.T05 and E6.T09 now have the bounded hand-authored direct-import
  vertical slice described above. Full qualifiers, layouts, callbacks,
  variadics, deterministic Clang derivation, and broad build inputs remain with
  their original E6 owners.
- E7 owns export discovery, ABI-safe type validation, generated public headers,
  and independent consumers.
- E1.T08 owns the executable-only schema-1 neutral build plan and optional
  CMake/Meson seeds; E8.T04 and E8.T07 own the full toolchain plan and
  inspection product.
- E9 owns application DSL admission and examples; E10.T09 owns stable public ABI
  spellings.
