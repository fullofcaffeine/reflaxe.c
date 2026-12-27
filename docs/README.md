# Documentation map

The [front page](../README.md) says what reflaxe.c is. This page helps you find
the document that answers your question. Start with the group that fits you.

## You want to see what it does

- [What works today](capabilities.md): the generated table of every part and
  its state.
- [Haxe next to C](haxe-next-to-c.md): three small programs in both languages,
  with the numbers, and a comparison with hxcpp, the Haxe compiler for C++.
- [The hello example](../examples/hello/): the smallest program, with the C
  that the compiler writes for it.

## You want to play or build Caxecraft

Caxecraft is the voxel game in this repository. It is also the largest test of
the compiler.

- [Caxecraft guide](../examples/caxecraft/): how to start the game, and its
  controls.
- [Creator and modding guide](caxecraft-modding.md): how to change levels,
  text, and content without a new build.
- [Level editor](caxecraft-editor.md)
- [CAXEMAP 1 scenario format](caxemap-1.md): the file format of a level.
- [Game design](caxecraft-game-design.md) and [the first act](caxecraft-act1.md)
- [Caxecraft runtime architecture](caxecraft-architecture.md),
  [deterministic domain](caxecraft-domain.md),
  [outdoor world envelope](caxecraft-world-envelope.md), and
  [deterministic game pilot](caxecraft-game-pilot.md)
- Raylib is the C library that draws the game:
  [provisioning](raylib-provisioning.md), [raw core binding](raylib-raw-core.md),
  [semantic core](raylib-semantic-core.md), and [RayguiHx](raygui-hx.md) for
  the tool windows.

## You want to write Haxe that is close to C

- [Typed C authoring contract](typed-c-authoring.md): pointers, structs,
  headers, and C libraries from Haxe.
- [Configuration contract](configuration.md): the `portable` and `metal`
  profiles, the runtime policy, and every `-D` setting.
- [hxc command](hxc-cli.md): the optional command for new projects, inspection,
  and bindings.
- [Runtime feature planning and selective packaging](runtime-feature-planning.md):
  how the compiler decides which helper code a program gets.
- [hxrt architecture, inspection, and source guide](hxrt.md): `hxrt` is the
  small runtime library that holds this helper code.
- [Deterministic C symbol naming](symbol-naming.md): how Haxe names become C
  names.
- [Allocator ownership contract](allocator-abi.md): who frees memory that
  crosses between Haxe and C.

## You want to understand the compiler

Read these in order. Each later document covers one step in more detail.

- [Architecture](architecture.md)
- [Typed-AST input](typed-ast-input.md): what the compiler receives from Haxe.
- [HxcIR semantic contract](hxc-ir.md): the compiler's own middle form of a
  program, between Haxe and C.
- [Primitive function-body lowering](body-lowering.md)
- [Static function and direct-call lowering](function-lowering.md)
- [Explicit Haxe evaluation order](evaluation-order.md)
- [Deterministic static initialization](static-initialization.md)
- [HxcIR-to-C control-flow structuralization](control-flow-structuralization.md)
- [Fixed arrays and span-based iteration](span-lowering.md)
- [Retained C view research](retained-c-views.md)
- [Project emission](project-emission.md): how the C files are written.
- [Generated-C maintainability evidence](generated-c-maintainability.md)
- [Diagnostics](diagnostics.md): the error codes.

How each kind of Haxe value becomes C:

- Numbers: [primitive semantic contract](primitive-semantics.md),
  [UB-safe arithmetic and integer conversions](arithmetic-semantics.md), and
  the [seeded primitive differential suite](primitive-differential.md)
- [Closed anonymous-record lowering](aggregate-lowering.md)
- [Haxe enum lowering](enum-lowering.md)
- Classes: [instance layouts](class-layout.md),
  [constructor lowering](constructor-lowering.md),
  [closed-world virtual dispatch](virtual-dispatch.md), and
  [object and type descriptors](object-descriptors.md)
- [Deterministic generic specialization](generic-specialization.md)

The standard library and the runtime:

- [Standard-library ledger](stdlib-ledger.md): which parts of the Haxe standard
  library work, one row for each public API entry.
- [UTF-8 scalar string runtime](string-runtime.md),
  [typed resizable arrays](array-runtime.md),
  [`haxe.io.Bytes`](bytes-runtime.md), and [date and time](date-time.md)
- [Precise non-moving collector](gc-runtime.md): the garbage collector.
- [Haxe code and game-engine architecture learning guide](haxe-code-architecture.md)

The reasons behind the large decisions are in the
[architecture decisions](adr/README.md) and the
[product requirements](PRD.md). There is also a
[cross-target semantics research bundle](research/cross-target-semantics-bundle.md).

## You want to contribute

- [Contributing](../CONTRIBUTING.md), [security policy](../SECURITY.md), and
  [agent rules](../AGENTS.md)
- [Pinned toolchain and update procedure](toolchain.md): the exact versions of
  Haxe and the other tools, and how to install them.
- [Fixture and snapshot policy](testing.md): how tests are organized, and
  commands for focused suites. The
  [testing-strategy audit of 2026-07-31](testing-strategy-audit-2026-07-31.md)
  records one review of that policy.
- [Test feedback-loop performance](test-performance.md): how to run only the
  tests that you need.
- [Typed Haxe boundary policy](typed-boundaries.md)
- [Beads plan](BEADS_PLAN.md) and the [Beads toolchain](beads-toolchain.md):
  Beads is the issue tracker of this project.
- [Third-party notices and provenance](../THIRD_PARTY_NOTICES.md)
