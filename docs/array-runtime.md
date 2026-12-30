# Typed resizable-array runtime contract

This document records both the bounded E4.T04 native `hxrt` array storage and
the first E5.T03 ordinary-Haxe lowering that selects it. A program can now use
empty or nonempty `Array<T>` literals, aliases, `length`, checked indexing,
`push`, `pop`, `shift`, arbitrary-range `splice`, `copy`, typed `resize`,
in-place `sort`, and live value or key/value iteration for the admitted element
types described below. The C target's typed Haxe standard-library override also
provides `concat`, `reverse`, `slice`, `unshift`, `remove`, `contains`,
`indexOf`, `lastIndexOf`, `map`, and `filter` through those same operations. An
exact managed
`Array<String>` also supports
`join(separator)` with one explicit String separator. Its `toString()` method
reuses that typed join and adds Eval-compatible square brackets. Elements may
now be plain direct values,
`haxe.io.Bytes`, another
managed Array, a tagged enum with managed Array payloads, a closed record
that recursively contains those values, or a concrete mutable class reference.
Such a record may also contain
the direct, unmanaged `Null<Record>` representation documented in
[aggregate lowering](aggregate-lowering.md). This is deliberately not
general collection parity: unsupported callback shapes, escaping element-copy
ownership, other managed element families, and remaining standard-library
behavior still fail before C is written. An Array uses the precise collector
when its element-type graph can return to that Array or reach a managed class.
This includes cycles that pass through records and active enum payloads.
Structurally acyclic value families keep the smaller reference-counted path.

The original typed storage advanced the provisional same-major runtime
Application Binary Interface (ABI) from 0.4.0 to 0.5.0. Adding the
compiler-used shared-identity container advanced it to 0.6.0. The two public
copy entry points advanced the internal marker from 0.10.0 to 0.11.0. Adding
the compiler-used in-place sort entry point advances the marker to 0.12.0.
Adding the ownership-transferring `pop` entry points advances it to 0.13.0, and
the corresponding front-removing `shift` entry points advance the marker to
0.14.0. The discarded one-element `splice` entry point advances the current
marker to 0.15.0. Hosted Float formatting later advanced the marker to 0.16.0.
Live Array cursors and arbitrary-range splice/resize advanced the marker to
0.17.0. The separate lowercase String feature advances the current marker to
0.18.0. The private tagged Dynamic carrier advances the current marker to
0.19.0 without changing the Array layout.
Other intervening additions are recorded in their owning
runtime documents. The bounded `resize(0)` lowering reuses the existing
`hxc_array_resize` entry point, so it does not add a new ABI symbol or advance
that marker. These are internal compatibility markers, not a stable
application ABI or supported-release promise.

## Representation and specialization boundary

`hxc_array` owns one contiguous `hxc_allocation`, a logical length, a capacity,
and one `hxc_array_element_ops` strategy. Elements are unboxed fixed-width
values. The strategy supplies exact size and alignment plus either:

- three null callbacks for trivial byte-relocatable primitives; or
- a complete copy/assign/destroy callback trio for values with logical
  ownership, including references.

The callbacks do not turn every value into a generic box. A compiler may emit a
concrete typed wrapper or direct program-local operations around this storage,
and should omit `hxrt` entirely for bounded/static arrays. The shared slice is
only the last step in the required direct-C, specialized-helper, selective-
runtime order.

The starting rule is Haxe behavior, not a preference internal to this
repository. An ordinary Haxe Array has shared identity: after
`alias = values`, a `push` through either name must be visible through both.
`values.copy()`, by contrast, creates a different Array whose later `push`,
indexed assignment, or resize does not change `values`. The copy is *shallow*:
it copies the element values but does not recursively clone an object, nested
Array, or other reference stored in a slot.

For example:

```haxe
final original = [player];
final copied = original.copy();

copied.push(enemy);       // changes only `copied`
copied[0].health -= 10;   // both Arrays still refer to the same `player`
```

This distinction determines the C ownership plan. Assignment keeps one shared
Array container alive. `Array.copy()` must instead allocate a distinct
container and backing buffer, then shallow-copy each slot using that element
type's checked copy or retain rule. Resizing or destroying either container
must not invalidate the other. If a slot copy fails, the compiler/runtime must
destroy the successfully copied prefix and leave the source unchanged. The
compiler and runtime implement that contract for the exact element families
listed below. The focused ordinary-Haxe, direct-runtime, native-compiler, and
sanitizer evidence is described under
[Executable evidence](#executable-evidence). Other element families remain
unsupported rather than receiving a weaker copy.

The compiler therefore represents an admitted ordinary alias as an
`hxc_array_ref *`, not a by-value copy of `hxc_array`. `hxc_array_ref` owns the
one move-only buffer plus a local reference count. Assigning an admitted local
alias retains that container; leaving its scope releases it; the final release
destroys the elements and frees both storage layers. The current evidence
covers acyclic graphs, where this small ownership mechanism is sufficient.

Haxe's explicit `Null<Array<T>>` spelling uses that same `hxc_array_ref *`
carrier. A present value points at the shared container and an absent value is
plain C `NULL`; the compiler does not wrap the pointer in another
`{ has_value, value }` record. Direct null checks therefore become pointer
comparisons. When a function call creates the value used directly by a null
check, the caller keeps that fresh result alive through the comparison and
releases its one owner afterward. A returned Array transfers its fresh or local
owner to the caller; returning a borrowed Array first retains it. The matching
runtime retain and release operations treat `NULL` as a successful no-op, while
still rejecting a malformed non-null reference. This makes cleanup of a
dynamically nullable local safe without turning null into an empty Array.

Some Array type graphs cannot use that local reference count. For example, an
enum can contain a record whose `next` field is an Array of the same enum.
Source mutation can connect those values into a cycle, so no reference count
reaches zero. A class and Array can form the same shape. The compiler walks the
closed element-type graph before it emits C. If that graph returns to the same
Array specialization or reaches a managed class, the compiler asks the precise
collector for stable outer Array storage. The resizable backing buffer still
uses the same checked `hxc_array` implementation. Two matching operations make
the ownership boundary explicit:

- `hxc_array_ref_init_in_place` initializes a zeroed Array payload that the
  collector already owns; and
- `hxc_array_ref_dispose_in_place` releases only the backing buffer when the
  collector sweeps that payload. It never frees the collector-owned outer
  address.

The Array descriptor walks each live element. It follows record fields and
switches on an enum tag before it reads that tag's payload. It reports only
the managed references in the active payload. Growth moves pointer values, not
managed objects, so aliases keep observing the same instances.

Every admitted element representation is byte-relocatable: moving the same live
value to another correctly aligned address preserves it without invoking a
logical copy or destructor. Logical copies, assignments, and destruction still
use callbacks when present. A future representation that is not byte-
relocatable must choose another typed plan; it cannot silently enter this
slice.

`hxc_array`, `hxc_array_ref`, and `hxc_array_element_ops` are private runtime
structs. The schema-3 ABI manifest explicitly forbids all three in generated
application exports. Fixed
`c.CArray<T>`, `c.Span<T>`, and `c.ConstSpan<T>` remain separate direct,
non-owning representations and select no array feature.

That separation is intentional in both compiler profiles. Choosing `metal`
does not silently change the meaning of ordinary Haxe `Array<T>` assignment or
`Array.copy()`: the same source operation keeps its Haxe behavior. A developer
who wants fixed storage or a borrowed pointer-and-length view chooses the
visible typed `c.CArray<T>`, `c.Span<T>`, or `c.ConstSpan<T>` API instead.
This keeps low-level lifetime decisions explicit in the source while allowing
ordinary Haxe code to remain portable. The currently admitted forms and their
fail-closed limits are listed in
[the typed C authoring contract](typed-c-authoring.md#choosing-haxe-or-c-shaped-semantics).

The compiler accepts non-string scalars, [plain imported C values](#imported-c-values),
`haxe.io.Bytes`, managed Arrays, tag-aware managed enums, and closed records
whose fields recursively contain those values. A nested `Null<Record>` is also
admitted when that optional payload is itself recursively unmanaged; copying
the enclosing record copies its explicit
presence flag and inline payload like any other direct value. Scalars use the
null-callback byte-copy strategy. A Bytes element or a
record containing managed fields gets one program-local, element-specialized
copy/assign/destroy callback trio. In plain terms, the generated functions know
the exact record shape and do three jobs:

1. copying keeps each shared buffer alive and undoes an incomplete copy
   if a later retain fails;
2. assignment keeps the replacement alive before releasing the old value; and
3. destruction releases the fields in reverse order.

The record remains an unboxed, statically typed C struct. Another Array field
uses `hxc_array_ref_retain`/`release`; a tagged enum delegates to its own helper,
which switches on the discriminant and visits only the active union arm. This
is important: reading every union member would inspect inactive storage and
could release a pointer that was never constructed. The callbacks do not
introduce reflection, a generic box, or a tracing collector.

An exact managed String is admitted as an Array element when the reachable
program has selected managed String representation. Its specialized element
callbacks retain, assign, and release the immutable shared owner just like a
normal Haxe String local.

Array construction and `push` use those callbacks for both ordinary source
syntax and comprehensions. Haxe represents a comprehension as a loop that
pushes each produced value, so it does not need a compiler-only collection
operation. A borrowed String can be passed directly because the callback
retains a new owner for the slot before the borrow ends. A fresh String, such
as the result of `String.fromCharCode`, first enters a hidden caller-owned
temporary. The callback copies and retains it into the slot; the caller then
releases its temporary. This short-lived owner is necessary because allocation
or element copying can fail: without it, either the new String could leak or
its bytes could be released before the Array owns them.

The narrower `Array<String>.join` method reads those owned elements, appends
every element and separator to one checked UTF-8 builder, then moves that
allocation into one fresh managed String owner. This makes runtime work linear
in the output bytes and preserves embedded NUL bytes without repeated
whole-result copying. `Array<String>.toString()` is an inline target-Haxe
algorithm over the same join plus two managed String concatenations. It avoids
a duplicate runtime formatter and matches Eval for empty, singleton, Unicode,
embedded-NUL, and aliased Arrays. Other element types remain fail-closed until
their exact `Std.string` conversions are available. Other unsupported managed
values remain rejected. A
class element is admitted only through the exact traced representation: direct
nonescaping classes remain stack-shaped C values, while every class reachable
from the admitted `Array<Class>` graph receives stable collector storage and a
descriptor. Each additional managed family still needs a complete lifetime
rule before it can broaden the support claim.

### Imported C values

An Array can store an imported C point together with a Haxe sort key.
`push` copies the whole record, including its point. Changing the original
point later leaves that copy intact. Sorting moves the key and point together.

In [ValueArray.hx](../test/c_import/fixtures/array_values/ValueArray.hx),
the first push stores a point with `x = 7` and key 1. The second stores
`x = 3` and key 0. After sorting by key, the program prints `3` and `7`.
It then calls `resize(0)` and prints the length, `0`.
The [C import test](../test/c_import/run.py) checks this output.

[FloatPoint.hx](../test/c_import/fixtures/positive/FloatPoint.hx) declares
the two fields that [pointlib.h](../test/native/pointlib/include/pointlib.h)
defines as C floats. The generated record contains the C struct itself.
The Array uses the size and alignment of the whole record. The build needs
the header even though this example calls no pointlib function.

The compiler uses [`plainImportedValue`](../src/reflaxe/c/lowering/CBodyArray.hx)
to check the declared fields recursively before it allows a plain copy.
It follows imported type aliases and accepts scalar fields and imported
enums. In the [hidden point example](../test/c_import/fixtures/hidden_array/Main.hx),
the header hides the fields from Haxe. The compiler rejects the Array
because it cannot prove that copying the point is safe. It also rejects
borrowed addresses that could expire while the Array still holds the record.

## In-place sorting and typed comparators

`Array.sort(compare)` changes the existing Array rather than creating another
one. Haxe defines the comparator by the sign of its result: a negative result
places the first value before the second, zero treats them as equal for this
comparison, and a positive result places the first value after the second.
Like Haxe's `Array.sort` contract, this implementation is deliberately
unstable: values that compare equal are not promised to retain their earlier
relative order. Code that needs that stronger promise should use a stable-sort
API when haxe.c admits one.

The current compiler slice accepts an exact, non-capturing comparator such as
`(left:Int, right:Int) -> left - right`. “Non-capturing” means the function does
not read a local variable or `this` from the surrounding function. The compiler
lowers an inline function literal of that shape to a private, typed HxcIR
function. The Array lowering then emits a small typed adapter: the runtime hands
the adapter two addresses, and the adapter reads them as the exact element type
before calling the Haxe comparator. This keeps the erased byte-storage detail
inside the runtime boundary; ordinary application code and HxcIR retain
`(T, T) -> Int`.

The adapter receives its comparator through an explicit context pointer. That
context is the address of a local variable whose type is the exact C function
pointer. This avoids process-global comparator state, preserves nested or
concurrent sorts, and does not perform the undefined conversion between a C
function pointer and an object pointer. The receiver and comparator expressions
are each evaluated once, and every alias still observes the same reordered
Array.

`hxrt` uses an allocation-free heap sort. It swaps the bytes of already-live,
relocatable slots and does not call element copy, assignment, destruction,
retain, or release callbacks while ordering them. That distinction matters for
managed elements such as Strings and class references: sorting moves their
existing owners between slots without creating or dropping ownership. Native
tests check that allocation and lifetime counters remain unchanged.

The implementation does not use the C library's `qsort`. Portable C `qsort`
cannot carry a caller-owned context into its comparator, so using it would
require global mutable state or a non-portable callback cast. The local heap
sort is slightly more code, but it keeps the Haxe semantics deterministic and
reentrant across strict C11 platforms.

Capturing comparators and element types without an admitted Array storage plan
fail with source-positioned `HXC1001` before C is written. They are not silently
copied, boxed, or routed through raw C. General closure environments remain
owned by `haxe_c-ckk.3` under E3.T08; function-valued Array element storage is
tracked separately by `haxe_c-7d0.7`.

## Growth and ownership invariants

Initialization retains the supplied allocator identity without allocating.
Capacity begins at zero, then grows deterministically from four slots by
doubling until the requested minimum fits. Both the capacity bound and
`capacity * element_size` use checked arithmetic. A request beyond the
representable byte size returns `HXC_STATUS_SIZE_OVERFLOW` before an allocator
callback.

Reserve and allocator-backed growth are failure-atomic:

- a failed allocation leaves the original pointer, byte size, length, capacity,
  and live elements unchanged;
- successful relocation preserves element bytes and invalidates prior borrowed
  slot pointers;
- capacity may remain larger after a later element-copy callback fails, but the
  logical length and sequence remain unchanged; and
- move transfers the unique storage owner and resets the source to
  `HXC_ARRAY_INITIALIZER`.

Disposal destroys live elements from the end toward the beginning and then
releases storage through the allocator stored in `hxc_allocation`. A canonical
initializer can be disposed repeatedly. Copying a live `hxc_array` struct would
duplicate one owner and is invalid; use `hxc_array_move`.

## Mutation, aliasing, and lifecycle rules

`push_copy`, `insert_copy`, `set_copy`, `remove_at`, and `resize` preserve the
logical source order. Exact existing-slot sources are supported:

- push records a source index before reserve and resolves it again after a
  possible relocation;
- insert shifts the suffix as byte-relocated values, adjusts a shifted source
  index, and restores the old sequence if copy construction fails;
- assignment of a slot to itself is a no-op; reference-like assignment must
  retain the replacement before releasing the prior destination; and
- remove destroys exactly the removed element and relocates the suffix left.

An indexed write has one additional pinned-Haxe boundary. An index below the
current length assigns an existing slot. An index exactly equal to the length
appends one element through the same checked copy path as `push`; an index above
the length returns `HXC_STATUS_OUT_OF_RANGE`. The append is failure-atomic: a
failed allocation or element copy leaves the old length, sequence, and element
ownership unchanged. The unchanged generic-target implementation of
`Vector.toArray()` depends on this rule because it creates an empty Array and
writes each result at the next index. No Vector-specific runtime operation is
needed.

The compiler-used `pop` operation is deliberately a move, not a copy followed
by removal. A nonempty pop byte-relocates the last live element into separate,
correctly aligned output storage, shortens the Array, and does not call the
element copy, assignment, or destruction callbacks. The output becomes the
one owner of that value. This matters for a record that contains `Bytes`,
another Array, or a managed enum: copying and then destroying the slot would
perform extra retain/release work, while merely returning a pointer into the
slot would leave a dangling reference after later Array growth or destruction.

An empty pop leaves the output payload untouched and reports absence. HxcIR
keeps that result shape explicit before C is selected: value-shaped elements
use a tagged optional `{ present, value }`, while a managed pointer carrier may
use its exact null value. The generated caller initializes the tagged optional
as absent, passes its payload and presence fields to
`hxc_array_ref_pop_move`, and owns the result only when the operation reports a
present element. Aliases still observe the shortened shared Array because pop
mutates the existing container rather than creating a copy.

`shift` applies the same ownership rule to the first live element. A present
call moves that element into the caller's nullable result, then byte-relocates
the remaining live slots one position toward the front. Copying toward the
front in increasing byte order is overlap safe, so the suffix keeps its exact
order without temporary allocation. The old tail bytes are outside the new
live range and are never read or destroyed. This matters for managed elements:
running a copy callback would create an extra owner, and running a destroy
callback would release the owner that the caller just received.
`hxc_array_ref_shift_move` therefore performs neither operation. Empty Arrays
use the same absent-result contract as `pop`, and aliases observe the shortened
shared container.

`values.splice(position, length)` accepts a runtime `Int` length and preserves
Haxe's shared-container mutation. A negative position counts backward from the
end and clamps to zero. A position beyond the end, a nonpositive length, or an
empty normalized range is a successful no-op. An ignored result uses the
allocation-free discard path, which destroys the removed range and shifts the
suffix once. The literal one-element case keeps its smaller specialized entry
point.

When source code uses the returned Array, the runtime first shallow-copies the
normalized removed range into a fresh exact `Array<T>`. Only a complete copy
may shorten the source. If allocation or an element copy fails, the partial
result is destroyed and the source Array remains unchanged. This order gives
managed String, Bytes, nested Array, enum, and record elements the same
failure-atomic ownership contract as `Array.copy()`.

A lifecycle copy constructs into uninitialized storage. On failure it must
leave no live destination. Assignment operates on one live destination and is
failure-atomic: a non-OK result leaves source and destination unchanged.
Destruction cannot fail. Callback context outlives the array, and callbacks may
not re-enter or mutate that array. These rules make rollback reviewable without
requiring object, collector, reflection, or dynamic-value machinery.

`values.resize(length)` accepts a runtime `Int`. Shrinking destroys the removed
suffix in reverse order, so every alias observes the new length and every nested
owner is released once. Growth copy-constructs each new slot from the exact
static Haxe default after representation selection: `0`, `0.0`, `false`, or a
valid null carrier. If one copy fails, the runtime destroys the newly created
suffix and restores the old logical length. It never guesses an element type or
uses a generic box.

An unboxed record or enum whose C representation has no null carrier still
fails before C is written when resize could grow. That source-level Haxe default
is `null`, which cannot be represented honestly by a non-nullable by-value C
record. Literal `resize(0)` remains a smaller operation and works for those
families because it can only shrink.

### Replacing a whole Array

Haxe code can give a variable or a field a different list:

```haxe
var values = [1, 2, 3];
values = [4];     // a fresh list moves in
values = other;   // a shared list is retained
```

An ordinary Array value is a pointer to a shared, reference-counted container.
Each owner holds one reference. A replacement changes which container one owner
holds, in this order:

1. take ownership of the new container: move a fresh one in, or retain a shared
   one;
2. release the old container;
3. store the new pointer.

The new reference exists before the old one is released. As a result,
`values = aliasOfValues` stays safe when both names hold the same container.
(Haxe itself rejects `values = values` on a local.)

Two destinations use this order. A mutable instance field releases its last
container when its object is destroyed. A `var` local that holds a
reference-counted Array releases its container when its scope ends. That
cleanup releases the container that the local holds at that moment. A local
that was replaced in a loop, in one branch, or before an early return therefore
releases its newest container exactly once. A `return values` moves that
container to the caller instead.

haxe.c admits a reference-counted replacement only as a whole statement. An
assignment inside a larger expression could release a container that an
earlier operand of that expression still reads. The rule applies to fields and
locals alike, but its effect on source code differs:

- A field replacement inside a larger expression, such as
  `owner.values.push((owner.values = [2, 3]).length)` or
  `return (this.values = next).length`, fails in every build. Haxe leaves a
  nested field assignment in place, so haxe.c sees it nested.
- A local replacement such as `values.push((values = [2, 3]).length)` still
  compiles in an ordinary build. Before haxe.c sees that code, Haxe's static
  analyzer copies the first `values` operand into its own local and moves the
  assignment into a separate statement. As a result, `push` still adds to the
  old container, as on Eval. In a function marked `@:analyzer(ignore)`, the
  assignment stays nested, and haxe.c rejects it.

Write a nested field replacement as its own statement first, for example
`owner.values = [2, 3];` followed by the code that uses the new value.

A `for` loop over an Array local reads the local again on every pass. A
replacement in the loop body therefore changes the loop, as on Eval, and the
loop never reads a released container.

These shapes keep an exact `HXC1001` rejection:

- a reference-counted field replacement inside a larger expression, and a
  local one that Haxe's analyzer did not move into its own statement
  (`nested-Array-replacement-not-admitted`), as described above. This includes a
  replacement in a block or an `if` that is an operand, such as
  `use(list, { list = [4]; 5; })`.

- an `Array<Class>` local (`traced-Array-local-reassignment-not-admitted`). The
  collector traces this Array, and its roots belong to compiler values, not to
  locals. A replacement inside a loop could leave the stored container without
  a root.
- a local that borrows an enum payload in a `switch` arm
  (`unowned-Array-local-reassignment-not-admitted`). It has no owner, so a
  release would free the payload that the enum still holds.
- an Array parameter that the body assigns
  (`mutable-parameter-type-not-admitted`).
- a static field, an indexed place, or another indirect place
  (`managed-Array-reassignment-not-admitted`).

The `ArrayLocalReplacement` cases in `test/differential/array-runtime` compare
each admitted local shape with Eval on native C. They also check the order of
the ownership steps in HxcIR. The `negative/` cases check each rejection.

## Live Array cursors

`iterator()` and `keyValueIterator()` retain the same reference-counted Array
container instead of copying its elements. `hasNext()` compares the cursor with
the Array's current length. A later `push` can therefore extend an active
iteration, while a shrink can end it earlier. This matches the pinned standard
`ArrayIterator` behavior and keeps aliases observable.

`next()` performs one checked typed element copy and advances the cursor only
after that copy succeeds. A managed-copy failure can therefore be retried
without skipping a value. The key/value cursor writes the current `Int` index
and copied value into the compiler's exact closed-record layout; validation
proves that the fields are aligned, in bounds, and do not overlap before the
runtime writes them. The iterator and retained Array are released together.

An Array whose elements can refer to collected objects belongs to the garbage
collector. The collector does not count references, so an iterator that only
increased a count could outlive its Array. Such an iterator also registers the
Array as one exact root and removes that root when its last alias is released.
The Array traces its own elements, so elements added later need no second
registration. The `gc-iterator` feature owns this step; other Arrays use the
plain iterator and do not link the collector.

The compiler does not yet accept an iterator in a class field or static field.
Allowing this needs another design, in which the collector traces the iterator
like any other field. The registered root is not enough: the collector cannot
remove a root while it finalizes the object that owns the iterator, and it
refuses to shut down while a root remains, so the program would abort at exit.

Borrowed pointers returned by `hxc_array_at` and `hxc_array_at_const` remain
valid only while the array stays alive and no mutation can relocate or shift
their slot. Out-of-range and invalid calls leave output pointers unchanged.
The compiler-used checked-copy operation converts an invalid index into its
explicit fail-stop edge. A future borrowed-element or nullable lookup API must
define its own source-positioned lifetime and result policy.

Generated checked indexing returns a logical element copy, not a pointer into
the resizable buffer. For a managed element, HxcIR first creates a hidden owned
temporary, then lends that value to the surrounding expression, and finally
runs the matching typed destroy callback on every normal exit. “Lends” means
the expression may read the temporary while the compiler keeps ownership of
it. For example, `history[index].after.get(0)` may read the copied record and
its Bytes field, after which the temporary record is cleaned up.

Returning that borrowed value or passing it somewhere that could keep it is
still rejected before C is emitted. Those operations need an explicit transfer
of ownership; accepting them without that rule would either leak the copy or
destroy it while another user still refers to it.

A fresh Array literal passed to a known direct function or method has a simpler
boundary. Ordinary Haxe callees borrow an Array argument for the duration of
the call; they do not consume the caller's owner. Because an expression such as
`readLength([1, 2])` has no source local to own the new Array, HxcIR creates one
hidden automatic local in the caller, initializes it with the fresh Array,
passes a loaded borrow to the callee, and registers one exactly-once release for
normal and abrupt cleanup. If the callee stores the Array, that destination
takes its own retain under the ordinary assignment rule. This applies to
statically known functions and methods, where haxe.c can validate the exact
signature. A function value is still rejected for a fresh Array argument:
indirect calls need a separately modeled callable ownership contract before the
compiler can know whether the hidden target only borrows the value.

An ordinary Haxe `for (item in array)` is represented by the pinned Haxe
compiler as a checked indexed read inside a `while` body. That body is now an
explicit ownership boundary for managed record and managed enum elements.
Each iteration owns its copied element, nested loops and calls may borrow from
that owner, and the compiler releases it exactly once before a back edge,
`continue`, `break`, or early function return. The release keeps the source span
of the expression that created the owner; the loop decides when cleanup runs,
but it is not a new reason for selecting a runtime operation.

An enum-pattern binding such as `case Schedule(arguments)` is different: the
binding borrows the Array from the still-live enum owner for that switch arm.
The compiler therefore does not retain it merely because Haxe gives the payload
a local name. This keeps the generated C cleanup in the correct lexical scope.
The borrow is allowed only when the owner is a local or parameter that the
function never assigns. If an assignment to that enum local exists, it could
release the payload during the arm, so the binding retains its own reference.
It also does so when the owner is not a local, such as a field or an element.

A value read from an object field follows a similar rule. In
`use(box.list, box.reset())` the second argument can replace the field, which
releases the Array before `use` reads it. The expression keeps its own reference
when some code in the program replaces that field and the expression can start
such code. Other field reads only borrow the value. The same rule covers String,
record, enum, and optional fields. `CBodyFieldReplacement` makes both decisions.

A String, record, enum, or optional variable follows the same rule when a
callback, or an assignment inside the expression, can replace it. In
`text + run(() -> text = "new")` the expression keeps its own reference to the
old text. A parameter that a callback assigns becomes a variable with its own
reference at function entry, because the caller still owns the passed value. An
Array variable that a callback replaces is still rejected with `HXC1001`.

An owned managed-element copy created only inside an `if` or switch arm remains
fail-closed. Those sibling paths do not yet have independent typed cleanup
scopes, so adding the arm-local owner to the function-wide cleanup list could
release an uninitialized value on the other path.

An Array selected by a conditional or value switch has a different lifetime:
the selected value must continue after the branches rejoin. HxcIR declares an
empty managed carrier before the split. A fresh Array moves its owner into that
carrier, while a caller-owned or enum-owned Array is borrowed and retained.
Exactly one continuing arm can fill the carrier, and the join moves that one
owner into the result. When the result initializes a local, haxe.c immediately
transfers it into a cleanup-owned local. A later statement can then return
early without leaking the earlier Array, even when source code never reads it.
The HxcIR validator rejects missing, duplicate, mismatched, or abandoned
ownership before C syntax is selected. This protocol applies to
reference-counted Arrays. A collector-owned Array uses precise roots and does
not pretend to have the same retain/release lifecycle.

## Feature and capability boundary

The `array` feature is compiler-selectable and depends exactly on `alloc`, whose
closure adds `status` and `runtime-base`. A reachable admitted Haxe Array
selects:

```text
runtime-base + status + alloc + array
```

No string, object, collector, dynamic, reflection, exception, or thread source
is selected for those value-only Arrays. A mere unreachable type mention still selects nothing. Every
reachable create/read/mutate/retain/release operation has a source-rooted reason
in `hxc.runtime-plan.json`; `hxc_runtime=none` rejects those reasons before any
artifact is written. The fixed-array/span suite continues to prove a positive
runtime-none plan and zero `hxrt` artifacts or symbols.

An admitted cyclic Array graph or `Array<Class>` graph selects the larger,
still exact closure:

```text
runtime-base + status + alloc + array + object + gc
```

`object` supplies immutable size/alignment/trace/finalizer descriptors. `gc`
supplies stable allocation, exact roots, and cycle reclamation. The compiler
emits neither feature for a direct nonescaping class fixture or an acyclic
`Array<Int>`/record/enum program. `hxc_runtime=none` rejects the traced graph
before any plausible C project is written.

## Explicit empty construction and primitive indexed updates

Ordinary Haxe offers two equivalent ways to create an empty typed Array:
`([] : Array<Int>)` and `new Array<Int>()`. haxe.c lowers the zero-argument core
`Array<T>` constructor through the same typed `array/create-literal` operation
as the empty literal. The resolved element specialization, allocation-failure
edge, fresh owner, and exactly-once cleanup are therefore identical. This is a
core Array rule, not general generic-class construction; other generic
constructors retain their existing fail-closed boundary.

A primitive indexed compound update such as `words[index] |= mask` becomes an
ordered checked read, the typed primitive operation, and a typed Array write.
The receiver and index are each evaluated once before the old element is read;
the right side runs afterward; and the final write reuses those saved values.
HxcIR records `array/get-checked`, `haxe.i32.bit-or`, and `array/set` separately,
so bounds failure and arithmetic semantics remain visible before C is selected.
This direct compound path accepts primitive elements only. Managed values keep
their separately proven read/copy/update ownership paths.

## Executable evidence

[`test/differential/array-runtime`](../test/differential/array-runtime) runs the
slice as strict C11 under GCC and Clang at `-O0`, `-O2`, and combined Address/
UndefinedBehaviorSanitizer settings. Its static custom allocator always moves
on growth and injects allocation failure without libc allocation dependencies.
The fixture proves:

- primitive `int32_t` growth, indexing, push, insert, assignment, removal,
  `pop`, `shift`, arbitrary-range splice, typed resize, owner move, and overflow
  rejection;
- distinct primitive-copy storage, independent mutation, and the in-place copy
  used when the collector owns the destination Array container;
- exact-slot aliasing across both relocation and suffix shifts;
- indexed append at exactly `length`, rejection above `length`, and unchanged
  sequence and reference counts after injected append-copy failure;
- reference-element shallow-copy retain counts, retain-before-release
  assignment, ownership-transferring `pop` and `shift` with no lifecycle
  callbacks, and
  balanced destruction;
- rollback after copy, insertion, and partial resize lifecycle failures,
  including an injected failure after the first copied reference;
- live empty and nonempty iterators, mutation through shared aliases, key/value
  record layout, retry after managed element-copy failure, and iterator
  allocation failure;
- unchanged logical contents after allocation failure; and
- absence of string, object, GC, reflection, and dynamic symbol families.

The cycle fixture uses `Array<Enum>` values whose active payload contains a
record and another Array. It proves self-cycles, mutual cycles, alias mutation,
cycle breakup, a deep chain, and pressure-triggered collection. Its independent
native driver removes the final root, forces collection, and requires zero live
objects. Generated trace functions switch on the enum tag and visit only the
active payload. A matching acyclic enum/record fixture stays reference counted
and omits the object and GC runtime features. In the reviewed Clang and GCC
renders, the cyclic C project was 102745 bytes. The acyclic project was 49476
bytes. These byte counts show selective packaging. They are not compile-time
or runtime performance measurements.

The ordinary-Haxe generated fixture additionally constructs empty `Array<Int>`
and `Array<String>` values with `new Array<T>()`, exercises the target-owned
Array algorithms and both live cursor forms, mutates both, and applies `|=` to
an indexed integer. It proves the typed creation/cleanup pair, the managed
String element lifecycle, and the checked read/primitive-operation/write
sequence in HxcIR. The same fixture proves both sides of an Array join: a fresh
literal moves its owner, while a borrowed Array is retained. A
pair of sequential value switches proves that the first joined local is
released when the second switch returns early. The same source runs under Eval
and generated native C, while the HxcIR shape check confirms the ownership
decision is made before CAST and printing.

The narrower
`python3 test/differential/array-runtime/run.py --to-string-only --toolchain clang`
lane isolates `Array<String>.toString()`. It compares pinned Eval with normal
and reversed generated projects, checks the exact Array/String runtime roots,
runs strict C11 at O0 and O2 plus AddressSanitizer and UndefinedBehaviorSanitizer,
and proves that a non-String element stops before artifacts.

The Vector/List differential reuses the same registered runtime. It proves the
unchanged pinned `Vector.toArray()` indexed-append path, including primitive
and collector-managed Array carriers, while the direct runtime fixture owns the
adversarial allocation/copy rollback and reference-count checks.

A pinned Haxe Eval trace covers the common observable mutation sequence. Eval
is a dynamic target, so the oracle pushes explicit zero values instead of using
its null-filling growth behavior; the native fixture separately supplies and
checks the static `Int` default during `resize`.

The typed runtime-feature fixture renders the dependency closure twice,
packages the exact reviewed source hashes, and compiles an independent array
consumer. The all-seed smoke lane also consumes the header from C++17 and
compiles every runtime source in hosted and freestanding modes.

The same registered suite also compiles an ordinary-Haxe executable through
the production custom target. It checks managed Array HxcIR before C syntax is
chosen, compares normal and reversed discovery for split, package, and unity
projects, and compares two split requests through one warm Haxe compilation
server byte-for-byte. It checks the exact dependency-closed runtime feature set
and source reasons, compiles the emitted project as warning-clean C11,
runs it under sanitizers, and rejects unsupported ownership or element shapes
without leaving output. The fixture includes empty and populated copies of
`Array<Int>`, managed `Array<String>`, nested Arrays, and an unboxed
Array-owning tagged enum whose payload is `Array<enum>`, a closed record
containing another Array, and a closed record containing two shared Bytes
references and a direct optional bounds record in a class-owned Array. It
copies, pops, shifts, matches, projects, and mutates the managed enum and
nested-record paths,
then mutates a Bytes value through the
original alias, observes that change through a copied Array element, and reads
the guarded optional payload. Structural checks require the typed callbacks
and the HxcIR owned-temporary, borrow, and cleanup order. Native reference
counters and sanitizers prove balanced success, replacement, rollback, and
reverse destruction.

A second ordinary-Haxe program in the same suite stores mutable
`ManagedNode` instances in `Array<ManagedNode>`. It grows and shallow-copies
the Array, proves that the two outer Arrays mutate independently while both
retain the same class instances, reads and replaces elements, retains a null
slot, mutates through an alias, and connects two nodes into a cycle. It crosses
the deterministic collector-pressure threshold and then
reads the live graph, so a missing class or Array trace edge becomes an
observable native failure. Structural assertions require managed HxcIR
allocations, exact root slots, class and Array descriptors, node-to-Array and
Array-to-node trace edges, and the in-place Array finalizer. Each node also owns an ordinary
`Array<Int>`; its generated class finalizer releases that reference-counted
field while leaving collector-owned links to tracing. After the generated
Haxe function returns and its root frame is gone, an independent C test driver
forces collection and checks the public statistics: every remaining graph
payload must be reclaimed. Strict native execution and sanitizers exercise
both paths. The same source also runs under the pinned Haxe Eval oracle, while
split, package, and unity projects compare repeated/reversed discovery bytes
and the split project compares two requests to one warm Haxe compilation
server.

Run the focused evidence with:

```sh
npm run test:array-runtime
npm run test:runtime-features
npm run test:span-lowering
npm run test:native
```

This evidence implements only the named generated-Haxe slices. Whole-reference
replacement outside the field and local shapes above, arguments that transfer
ownership, collector-owned Array
iterators, managed families beyond the admitted Array/Bytes/class graph,
remaining upstream methods, public export layout, and performance claims remain
deferred to their named owners. Array returns are
part of the implemented slice: the fixture exercises a nullable local Array
whose owner moves to the caller.
