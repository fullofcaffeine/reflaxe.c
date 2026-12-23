# Primitive function-body lowering

E2.T02 established the first compile-backed path from real pinned-Haxe
`TypedExpr` bodies through validated HxcIR to structural strict C11. E2.T03
reuses this layer for typed parameters and direct calls and packages the
admitted primitive graph as a production C project. E2.T04 adds explicit
multi-block sequencing for assignments, primitive static fields, lazy Boolean
operators, value conditionals, and unsigned increments. E2.T05 adds typed
UB-safe primitive operators, compound updates, signed updates, and `Std.int`.
E2.T06 adds statement conditionals, loops, primitive switches, and explicit
loop jumps without changing the runtime-free compiler-first boundary. E2.T08
and its bounded storage extension add nonempty literal-backed and compile-time-
sized zero-initialized `c.CArray` locals, borrowed `Span`/`ConstSpan` views,
checked indexing, and direct exact-width span iteration.
The bounded exact-width extension also admits typed `c.IntConvert.exact` and
`c.IntConvert.modulo` operations when their declared meaning needs only defined
direct C.
E3.T01 extends the same typed pipeline with closed anonymous value records,
including nested records, explicit copies, and typed field addressing and
projection. Its exact boundary is documented in [closed anonymous-record
lowering](aggregate-lowering.md).
E3.T02 adds bounded algebraic enum values, checked payload projection, and
exhaustive tag control flow. Its representation and lifetime boundary is
documented in [Haxe enum lowering](enum-lowering.md).
This document remains the contract for individual body semantics; [static function
lowering](function-lowering.md) owns graph, prototype, call, and
executable-entry behavior, while [evaluation order](evaluation-order.md) owns
the stable-value and control-flow proof.

## Admitted subset

`CBodyLowering` accepts typed functions containing:

- `Void`, `Bool`, `Int`, `UInt`, and `Float` return/local/value types, plus
  exact-width `c.Int8/16/32/64` and `c.UInt8/16/32/64` carriers at admitted
  signatures, fixed storage, span, and conversion boundaries;
- compiler-typed `TInt`, `TFloat`, and `TBool` constants plus numeric negation,
  bitwise complement, and Boolean negation;
- initialized automatic locals and local reads;
- primitive parameters and direct static calls whose typed signatures are in
  the same admitted graph;
- implicit direct primitive conversions recorded before their calls;
- local assignment and referenced primitive static-field load/store with
  captured typed initializers; the focused body unit admits constants directly,
  while production E2.T09 lowers every explicit field through a deferred
  initializer function;
- short-circuit `&&`/`||` and value-form ternary expressions through explicit
  HxcIR blocks;
- statement `if`/`else`, pre-test `while`, post-test `do-while`, and range
  `for` forms that the pinned Reflaxe preprocessing exposes as typed primitive
  loop graphs;
- nested loop `break`/`continue` through explicit target-owned jump edges;
- `Int` statement/value switches with typed integer cases and a value-form
  `default`, plus default-free exhaustive switches over closed integer-backed
  enum abstracts;
- `Int`/`UInt`/`Float` arithmetic and comparisons, Haxe division, integer and
  floating modulo, masked integer shifts, and integer bit operations;
- arithmetic compound assignment plus prefix/postfix numeric increment and
  decrement through explicit load/operation/store;
- `Std.int(Float)` through the defined saturating/truncating primitive
  conversion, with a validated direct integer-division path only for the exact
  `Std.int(Int / positiveConstant)` form;
- `c.IntConvert.exact` between admitted integer carriers when the source range
  is a subset of the inferred target range, and `c.IntConvert.modulo` when the
  inferred target is unsigned; HxcIR retains exact-versus-modulo meaning and
  the C emitter uses a structural cast;
- nonempty primitive array literals assigned directly to `c.CArray<T, N>` or
  `CArray.zero` with a positive compiler-known product within the exact element-
  size and 65,536-byte per-array storage policy, local mutable/const span
  borrows, checked element reads/writes, and `for` iteration over those views
  through explicit guarded HxcIR blocks;
- closed anonymous records containing admitted primitive or nested closed-record
  fields, fieldless ordinary enums, and admitted header-owned by-value structs,
  including object literals, local copies, direct parameters/calls/returns, and
  read-only field access;
- fieldless Haxe enums, payload enums whose fields are admitted primitive or
  enum values, distinct concrete primitive generic instances, exhaustive
  source `switch` patterns, and recursive enum values whose indirect backing
  storage remains within the constructing function;
- nested primitive blocks and parentheses;
- explicit value/void returns or an implicit final void return; and
- a bounded, statically uncaught `throw`, including a terminating arm of an
  otherwise value-producing integer, string, or enum switch.

The lowering preserves each typed instruction in Haxe evaluation order. Nested
lexical blocks may share a semantic block only while they introduce no edge;
lazy, conditional, loop, and switch forms create explicit branch/jump/switch
blocks and typed flow locals. Each Haxe switch arm has its own HxcIR target and
the target-owned control-flow plan groups identical targets, emits their region
bodies under structural C case labels, and inserts an ordinary C `break` when
the region rejoins, so one arm can never fall through into another. Locals and
globals remain addressable HxcIR places, while constants, loads, calls, and
pure operators produce immutable values.

The pinned Reflaxe pass may expose a value switch as an uninitialized temporary
followed by a switch that assigns it. The frontend admits that carrier only
after structurally proving that every case and `default` assigns the same typed
local, or after independently proving that the subject is a closed enum
abstract and every declared value assigns it. It emits a defensive typed
initialization before those stores, including structural `{0}` initialization
for a direct record. The compiler-only default of an exhaustive enum-abstract
switch calls ISO C `abort()` if an invalid underlying value was forged. Thus no
C path reads indeterminate storage, while general uninitialized Haxe locals and
open integer switches remain fail-closed.

Lazy `&&`/`||` chains can similarly arrive as one or more consecutive
compiler-generated Boolean temporaries followed by nested `if` branches that
assign them. Each temporary is admitted only when the same sequence proves
that exact variable is assigned on every path before any read. Consecutive
carriers are proved independently, then defensively initialized in HxcIR;
their presence does not admit an authored uninitialized local.

Return validity is checked twice. Frontend lowering maps the typed function and
return expression independently, then `HxcIRValidator` rejects missing values,
values on `Void` returns, and value/type mismatches as internal invariants. The
C body emitter consumes only validated IR.

Direct optional/default calls are completed by the function layer before this
body pipeline consumes their arguments. Rest parameters, optional/default
constructors, indirect calls, arbitrary collection/iterator lowering, general
Haxe arrays, escaping spans, string/Float switches, guarded
patterns outside the admitted enum form, recursive enum parameters/returns,
reference or aggregate enum payloads, payload enums embedded in direct records,
mutable/open/reflective records, record identity/equality or payload-enum
equality, strings, closures, general allocation, caught exceptions,
`try`/`catch`/`finally`, exception-payload transport, ABI-width
integer conversions, checked conversions, and signed-target
integer conversions that require reconstruction helpers remain outside this
primitive slice. `exact` also rejects a non-contained source range, while
`modulo` rejects a signed target. Those rejected operations produce
source-positioned `HXC1001` without an artifact; `c.IntConvert` never silently
selects `hxrt`. Concrete class
references/fields and bounded nonescaping constructors are separately admitted
by E3.T04/E3.T05. The first
unsupported typed node fails with `HXC1001` at its exact Haxe range; lowering
never substitutes `Dynamic`, `Any`, reflection, raw C, or an invented value.
Source that remains after a terminating return or loop jump receives the same
stable source-positioned `HXC1001` family.

A managed temporary created while evaluating a loop condition or inside one
iteration belongs to that iteration, not to the whole function. HxcIR releases
condition temporaries before choosing the body/exit edge, and releases body
locals before the back edge, `continue`, or `break`. A return or failure edge
still runs the complete active cleanup list. This matters because the later C
temporary is lexically inside the loop: postponing its release until function
exit would both retain it too long and generate a reference outside its C
scope.

## Bounded uncaught `throw`

A typed (non-`Dynamic`) `throw` with no catch of the identical type in its own
function is lowered as uncaught. “Uncaught” means no Haxe code can receive the
thrown value and continue. The generated program therefore:

1. evaluates the payload exactly once, preserving any calls or other observable
   work in that expression;
2. releases every active owned value in reverse cleanup order, including a
   fresh managed payload that must be stabilized before cleanup; and
3. calls ISO C `abort()` to stop the process.

For example, `return switch choice { case 0: 41; case 1: throw payload(); }`
keeps the ordinary `Int` return type. The throwing arm calls `payload()` and
then stops; it does not invent an `Int`, store a switch result, or jump to the
value join. Other arms still produce and return their normal values.

HxcIR records this as `IRTThrow` with an exception failure edge whose target is
`IRFTAbort`. The edge carries the cleanup plan, so the C emitter follows an
already-validated decision rather than discovering exception behavior while
printing. Constructor lowering keeps its earlier `IRFTPropagate` status path
because a constructor caller already owns that explicit failure contract.

This is deliberately not full exception support. Today an exception reaches a
handler in two cases only:

- a typed throw reaches a catch of the identical type in the same function,
  through ordinary C control flow; and
- a `Dynamic` throw reaches the nearest `Dynamic` catch-all
  (`catch (e:Dynamic)`), even in a calling function, through the contained
  exception runtime. Only a catch-all pushes the runtime frame, so a typed
  catch between the throw and that frame is skipped. A `break` or `continue`
  out of a catch-all inside a loop currently leaves its frame behind, so a
  later `Dynamic` throw can reach the wrong handler; that defect is tracked
  by `haxe_c-53k.16`, and the check below assumes balanced frames.

A `Dynamic` throw can pass through functions that have no `try`. The runtime
jumps straight to the handler, so their remaining C code does not run. A function
that such a throw can leave therefore registers each value that it owns, and its
collector root frame, with the exception runtime (`haxe_c-53k.21`). The throw
releases them in reverse order, and a normal return releases them and removes
their registration. Functions that no caught `Dynamic` throw can leave keep plain
releases. A typed throw that the same function catches, and a constructor that
reports a failure, release registered owners through the runtime too, so it never
keeps a pointer to a finished owner. `CBodyEscapingThrowAnalysis` finds these
functions.

A typed throw does not travel between functions: ordinary calls carry no
exception failure edge and gain no hidden status return, and a caller in an
ordinary function turns a failable constructor's failure status into
`abort()`. So some calls would compile to C that aborts, or runs the wrong
handler, where Haxe runs a caller's catch. haxe.c rejects each such call with
source-positioned `HXC1001` before lowering, instead of compiling it
(`CBodyEscapingThrowAnalysis`, `haxe_c-53k.10`):

- `cross-function-exception-propagation`: a call or `new` inside a `try` that
  can reach a body that lets a typed throw escape, directly or through the
  bodies it calls outside a `try`;
- `cross-function-Dynamic-exception-to-typed-catch`: a call whose innermost
  `try` has typed catches and that can reach a body that lets a `Dynamic`
  throw escape.

The check covers functions, constructors, class and static initializers, and
each function literal or local function inside them. It is conservative:

- it does not compare exception and catch types;
- an instance call may reach a same-named method whose owner is related to the
  receiver's static class: the class, an ancestor, a subclass or
  implementation, or an owner that shares a subclass with it (a class can take
  a method from one parent and an interface from another);
- a body runs through a function value when it is a function literal, or a
  method or constructor that some body uses as a value instead of calling it.
  A call through a function value, and any call that passes a function
  argument (a built-in such as `Array.sort` may call it; an enum constructor
  does not), counts as throwing whenever such a body lets a throw escape
  (`indirect` and `function-argument` in the diagnostic);
- a `dynamic` method's declared body is its initial value, so calling or
  reading the method may run it, and a replaced value counts as a function
  value;
- a call or read by name on a `Dynamic` or anonymous value (`d.go()`) may
  reach every lowered function of that name, because the call graph can
  resolve it to a class method;
- `trace` is lowered by the compiler and runs no Haxe body, so it never
  counts as throwing.

A Haxe catch that merely accepts the thrown value (an `Int` thrown into a
`Float` catch in the same function) is not identical, so the lowering still
stops there; that local gap is tracked by `haxe_c-53k.14`. Carrying
a typed throw to a caller's handler, typed catches for `Dynamic` payloads,
general exception frames, and `finally` completion remain owned by E4.T09. The focused cleanup fixture
creates an owned Haxe array, throws after reading it, and proves under strict C
and AddressSanitizer/UndefinedBehaviorSanitizer builds that the array is
released before the final fail-stop.

## Names, source mapping, and C shape

Every function, global, local, stable-value temporary, generated label, and
selected program-local helper is registered in the per-compilation
`CSymbolRegistry` before names are finalized. A local request includes its
lexical source ordinal and function namespace, so two shadowed Haxe variables
with the same spelling receive distinct deterministic C identifiers. Input
order reversal and repeated renders must produce identical HxcIR, C, and symbol
records.

Haxe compiler positions become normalized, repository-relative, one-based
HxcIR spans. Validated HxcIR CFGs pass through the typed structural region plan
described in [HxcIR-to-C control-flow
structuralization](control-flow-structuralization.md). Reducible control flow
is source-shaped before CAST printing; the printer does not discover joins,
loops, or switch ownership. The C body emitter has two structural modes:
ordinary output and output with typed `#line` statement/declaration nodes. It
never interpolates a raw directive. Production lowering constructs only the
ordinary body because current project emission does not request `#line`
output. The focused body fixture opts into a second mapped copy and compiles
both forms; this keeps source-map evidence without doubling every normal
function-body traversal. A future production source-map mode must request the
mapped form explicitly and route it through project planning—it must not make
the diagnostic copy unconditional again. Both forms are strict C11 and use
only the required standard headers. Selected arithmetic helpers may add
`<math.h>` or `<stdint.h>`, and floating modulo adds the exact `m` build fact.

Fixed arrays use structural C array declarators; zero storage uses the C11
aggregate initializer `{ 0 }` without allocation or `memset`. Span borrows use
typed pointers plus `size_t` element counts, and array access uses structural subscripting.
Static and loop-dominance proofs remove only redundant checks; all other
admitted indexes retain an explicit negative/upper-bound fail-stop check. See
[fixed arrays and span-based iteration](span-lowering.md) for the complete
profile/build matrix and overflow/lifetime proof.

Fieldless enums use structural C enum definitions. Payload enums use a
structural discriminant enum, per-constructor payload structs, a payload union,
and an outer value struct. Payload reads compare the tag before accessing the
union member and call the registered C `abort` symbol on mismatch. Exhaustive
HxcIR tag switches become structural C switches, and recursive local values use
typed pointers to allocator-backed uniquely owned children. Copies clone the
tree and cleanup destroys it through the active tag; cyclic graphs remain
outside this bounded ownership model.

Bounded constructor sites use structural automatic class storage, explicit
default initialization, and ordinary private C constructor calls. HxcIR keeps
the `initializing`/`initialized` transitions, status failure convention, and
ordered cleanup edges visible before C emission. See [bounded constructor
lowering](constructor-lowering.md); escaping references and general object
allocation remain fail-closed.

Every local/global read first remains an explicit typed HxcIR instruction, so
the semantic order is reviewable before C syntax is chosen. The C emitter may
then *coalesce* a value—write the read directly at its one use—only for a
private compiler-owned local or field when a closed proof finds no intervening
read, write, call, failure, or lifetime change. Multiple-use, cross-block,
global, indexed, pointer, imported, and otherwise observable reads keep a
temporary. An unused read becomes an explicit `(void)temporary` statement so
source order is retained without native warnings. See
[evaluation order](evaluation-order.md) for the complete safety matrix.

The emitted body slice selects no runtime feature, header, source, define, or
symbol. Compiler-owned helpers remain private `static inline` declarations;
the C math library fact is a build requirement, not an `hxrt` feature.
Portable and metal use the same representation and operation semantics.

## Production boundary

`CCompiler` locates the real typed static `main`, including the Haxe case where
the normalized module array omits its class but retains the typed entry-point
call. It then collects the reachable direct-static graph before lowering any
body. A wholly admitted direct-value graph now emits an owned private header,
source, `int main(void)` wrapper, and analyzed runtime/ABI/stdlib sidecars.

Production remains fail-closed outside that exact slice. An unsupported body,
signature, or call emits source-positioned `HXC1001` and no artifact. The broad
`HXC1000` scaffold diagnostic remains a distinct capability family but is no
longer the successful primitive-body terminus. The focused body fixture's
translation-unit render is still useful snapshot evidence; the production
project and entry point are independently checked by both this suite and the
function-lowering suite.

## Evidence and compatibility

Run:

```sh
npm run test:body-lowering
npm run test:evaluation-order
npm run test:arithmetic-semantics
npm run test:span-lowering
npm run test:aggregate-lowering
npm run test:constructor-lowering
npm run test:enum-lowering
npm run snapshots:check
```

The focused body and evaluation suites render twice, reverse function discovery
order, compare portable with metal, check exact HxcIR/C/symbol snapshots, prove
shadow-safe names, exact unsupported/unreachable diagnostic ranges, nested loop jumps,
non-fallthrough switches, and exact-once short-circuit/switch evaluation. They
compile/run mapped and unmapped C with
available GCC and Clang at `-O0` and `-O2` under
`-std=c11 -Wall -Wextra -Werror -Wconversion -Wsign-conversion` and
`-pedantic-errors`. Required CI lanes pin each compiler family and verify its
command identity before compiling the checked-in generated snapshots. The enum
suite additionally pairs each required C compiler with its C++17 companion to
verify private tagged-union and recursive layout.

This slice has no public C ABI, broad standard-library support, general object
allocation, or `hxrt` dependency. The one admitted `Std.int` intrinsic is compiler lowering,
not a general stdlib claim. Standard-library parity remains the E5 feature
graph: direct idiomatic C first, program-local specialization next, and only
the narrowest justified optimized runtime slice last.
