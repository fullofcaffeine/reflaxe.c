# Closed-world virtual dispatch

E3.T06 admits ordinary instance methods and reachable class-hierarchy virtual
calls for the bounded concrete-class program already supported by E3.T04 and
E3.T05. The compiler discovers calls from pinned-Haxe typed expressions,
records the choice in schema-28 HxcIR, and emits program-local strict C11. The
slice works in `portable` and `metal`, selects no `hxrt` feature, and exposes no
public C ABI.

This is closed-world dispatch, not an unconditional object model. A class that
does not participate in a reachable polymorphic call keeps the header-free
layout from E3.T04. A final class called through its exact static type therefore
needs neither a virtual-table layout nor a table.

## Reachability and direct calls

`CBodyDispatchCatalog` visits only instance calls and constructed concrete
classes reached by the static-function graph. It preserves a normal direct C
call when the typed program already proves the target:

- `super` calls;
- private or `final` methods;
- inline methods;
- methods marked `@:nonVirtual`;
- calls whose receiver has a final class type; and
- methods declared by a final class.

Every other admitted ordinary overridable class method receives a hierarchy
slot. Slot IDs are rooted at the first declaration of the overridden method,
and layouts, slots, tables, and source call records use deterministic UTF-8
ordering. Reversing typed-module discovery, changing locale, changing the
resolved profile, or reusing a compiler server cannot change the selected
graph or emitted identifiers.

## Minimal layout and C emission

Schema-7 HxcIR adds an explicit program dispatch plan: hierarchy layouts,
representation-typed slots, concrete-class tables, and their implementation
entries. `IRCDVirtual` names the slot and receiver, while
`IRIOBindVirtualTable` records the table installed in newly constructed
storage. The validator proves that:

- one layout is attached to exactly one hierarchy root;
- layout slots and table entries have exact deterministic order;
- each table class descends from its layout root;
- every applicable slot has a reachable implementation with the exact slot
  representation; and
- each bind targets storage of the table's concrete class.

The C representation puts one pointer to the selected table layout at offset
zero of the hierarchy root. Derived classes continue to embed their complete
base object first, so they inherit that one pointer instead of receiving a
second header. Only reachable virtual slots appear in the table struct, and a
table is emitted only for a reachable constructed dynamic class that needs the
layout. Construction binds the table before user constructor code runs.

Instance methods are ordinary private C functions with an explicit typed
`self` parameter. A virtual slot uses the root method's receiver type. When an
override has a more-derived receiver, the compiler emits one typed program-
local adapter that converts the root pointer to the known complete object and
calls the implementation. Direct calls do not pass through these adapters.
Structural layout assertions cover the selected root header along with the
existing base and field layout checks.

## Bounded interface values

The current E3.T07 slice also admits a closed, non-generic Haxe interface when
the typed program already proves the implementing class. The generated
interface value is a compact pair:

- `object` is a pointer to the concrete instance; and
- `table` is a pointer to the program-local method table for that exact
  interface.

This is often called a *fat pointer*: “fat” only means the value carries a
second pointer with the dispatch information that a plain object pointer lacks.
It does not allocate and it does not add a general runtime object header.
HxcIR's `IRIOConstructInterface` builds the pair, while `IRCDInterface` names
the exact interface, slot, and receiver used by a call. The validator checks
that the interface instance, table, slot, object implementation, and function
signature agree before C syntax is selected.

A variable of class `X` can also hold an object of a subclass `Y`. When that
value becomes an interface value, the compiler knows only `X`, so the pair gets
the interface table of `X`. If the program creates a `Y` that overrides a
method, the entry of that method does not name one body. Its adapter reads the
body from the class table that the object carries:

```c
static int32_t thunk_I_n_slot_X_n(void *receiver)
{
  return ((struct X *)receiver)->vtable->slot_X_n((struct X *)receiver);
}
```

The field `objectSlotId` of the entry names this class slot in HxcIR and in the
report. Other entries stay fixed. If no created subclass overrides an interface
method, the objects need no table pointer for it. The validator rejects a fixed
entry when a subclass has another body.

A program can use values of a class that it never creates, such as an abstract
class. If it creates a subclass, the declared class still gets an interface
table. No object has exactly that class, so an entry that reads the object has
no `implementationFunctionId`. The class gets no class table of its own.

The class slot belongs to the topmost class that declares the method with the
same result class. [Override results](#override-representation-boundary) below
explain why an override can start a slot of its own.

An ordinary child-interface value can also flow to a declared parent
interface. For example, a `CounterView` that extends `ReadableView` may be
passed to a function expecting `ReadableView`. The object is already correct,
but the two interface types use different method-table layouts. Schema-23
HxcIR therefore records an `IRIOUpcastInterface` operation with a complete
closed-world mapping:

```text
Counter implementation:
  CounterView table -> ReadableView table

AlternateCounter implementation:
  CounterView table -> ReadableView table
```

Generated C keeps the object pointer and selects the parent table belonging to
that same concrete class. With more than one reachable implementation the
selection is a readable conditional over immutable program-local table
addresses; it is not an unchecked struct-pointer cast, allocation, or general
runtime type lookup. Validation independently rejects a missing table, a table
for the wrong interface, or a mapping that changes the concrete class.

The reverse conversion is different. A `ReadableView` value does not prove
that its object also implements `CounterView`, and an unrelated interface has
no nominal relationship at all. Those conversions still need the future
runtime-checked cast machinery and currently fail at the exact Haxe `cast`
with `HXC1001`, leaving no output.

A constructor or static helper may accept this interface pair by value when its
complete direct-call path proves that the pair remains a short-lived borrow.
For example, a helper that only calls `source.score(2)` records
`ownership=borrowed-interface`. A helper that passes `source` to another static
function may keep that label only when the receiving parameter is also
call-bounded.

The compiler settles these labels from callees back to callers before it lowers
either body. If the receiving helper stores the interface in an object, its
parameter owns the value for that operation, and every direct forwarding helper
becomes `owned-or-value` as well. This backward propagation matters because the
outer caller must then keep collector-managed storage alive; treating the outer
parameter as a borrow could leave the retained interface pointing at expired
storage. Unknown and generic call targets remain conservative rather than
inventing a borrow contract. See
[bounded constructor lowering](constructor-lowering.md#c-function-and-elision-model)
for the lifetime reason and generated-C example.

A constructor may also retain the pair in its own interface field. This is a
different ownership plan, not a longer borrow. The owner and every reachable
concrete implementation for that interface become collector-managed; the
owner's generated trace callback visits `field.object`, while `field.table`
continues to point at immutable program-local data. Interface dispatch accepts
both direct call-only implementations and `managed(gc)` retained
implementations because the method table and thunk signatures are identical.
The first implementation is conservative: once an interface field is retained,
all reachable concrete tables for that interface select managed storage.
Finer per-construction escape analysis can reduce allocations later without
changing the interface value or tracing contract.

## Override representation boundary

An override can return a subclass of the inherited result:

```haxe
class Shop { public function make():Part return new Part(1); }
class GearShop extends Shop { override public function make():Gear return new Gear(2); }
```

A call through `GearShop` expects a `Gear`, which the slot of `Shop.make`
cannot promise. `GearShop.make` therefore starts a second slot. In the slot of
`Shop.make`, a typed adapter calls the same method and returns the object as a
`Part`. This needs no conversion at run time, because the base object is the
first member of the subclass object. The same adapter serves an interface that
declares only `Part`.

The pinned Haxe compiler also admits other changes of a signature, such as a
contravariant argument or a child-interface return. Those source relationships
do not make incompatible C function-pointer types interchangeable. Before C
naming or emission, the dispatch preparer compares every other override argument and return using the
target's full semantic representation key. A mismatch reports
source-positioned `HXC1001` with the slot, implementation, position, expected
representation, and actual representation, then leaves no output tree.

This admitted slice also requires non-generic, non-overloaded, infallible
normal methods. It does not erase an unsupported signature into `void *`, a
varargs function, boxing, or a runtime descriptor.

## Explanatory report

When at least one instance call is reachable, production output includes
`hxc.dispatch.json`. The schema-1
`hxc-closed-world-instance-dispatch-v2` report is validated by
`docs/specs/dispatch-report.schema.json` and content-addressed in
`hxc.manifest.json` as `dispatch-report`. It records:

- every reachable call, its normalized source span, direct/virtual choice, and
  reason;
- finalized layout tags, slot members, and slot representations;
- selected concrete tables and implementation IDs;
- generated adapter names; and
- exact call/layout/slot/table/adapter counts plus an empty runtime-feature
  set.

The sidecar is conditional: a program with no reachable instance calls emits
no dispatch report and does not reserve an object header. The report explains
compiler decisions; it is not a stable public ABI map.

## Remaining boundaries

E3.T07 remains in progress: proven class-to-interface construction, inherited
interface slots, multiple interface views, child-interface to parent-interface
upcasts, interface calls, and call-bounded constructor parameters are
implemented; runtime-checked downcasts, unrelated-interface casts, dynamic type
tests, and broader retained interface ownership remain fail-closed. Function
values and closures remain E3.T08. Generic classes or methods, dynamic instance
methods, escaping/heap objects, reflection, general exception-bearing virtual
methods, public class layouts, and stable exported method ABI remain
fail-closed. E3.T09 owns later devirtualization and escape analysis; E4 owns
general allocation, ownership, tracing, and descriptor policy.

## Evidence

Run:

```sh
npm run test:virtual-dispatch
npm run test:constructor-lowering
npm run test:class-layout
npm run test:hxc-ir
npm run test:typed-boundaries
npm run test:all-sources
npm run snapshots:check
```

The focused fixture proves three indirect calls across a three-class override
chain—including normalization of a statically derived receiver to its root
slot—while six final/private/metadata/`super` calls remain direct. It proves
that an unrelated final class receives no table, snapshots HxcIR, the report,
the generated header/source, and finalized symbols, and compares cold,
reversed-input, locale, profile, explicit-runtime-none, and warm-server builds.
The interface fixture exercises two concrete child-interface implementations,
so generated C must select both corresponding parent tables while preserving
the object. Negative fixtures cover argument and return representation
variance, unsafe interface downcasts, and unrelated-interface casts with exact
no-output diagnostics. Required native lanes compile and run the generated C
under identity-verified GCC and Clang at `-O0` and `-O2` and compile the private
header as C++17. The `.cpp` file is only an independent header consumer; it is
not generated output or C++ target evidence.
