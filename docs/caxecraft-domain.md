# Caxecraft deterministic domain

Caxecraft is both a growing Raylib game and haxe.c's current flagship
product-level end-to-end workload. It is the main integrated QA path used to
find reusable compiler, generated-C, runtime, interop, and tooling
improvements—not an example that may paper over those problems locally. Its
domain is kept independent of Raylib so renderer/input integration cannot make
world, ray, or collision semantics depend on frame rate, window state, native
handles, or platform facts. This document fixes the contract implemented by
`examples/caxecraft/src/caxecraft/domain`. The player-facing modes, story,
Ivvy companion, editor, localization, art direction, and release definition
live in the [Caxecraft game design document](caxecraft-game-design.md).

## Compile-time target seam: why `#if c` exists

Haxe conditional compilation is used here to select a representation at the
edge of the domain without turning the domain itself into a lowest-common-
denominator framework. In a conforming production invocation:

```text
haxe ... --custom-target c=<generated-directory>
```

the pinned Haxe compiler invokes this target's activation hook and exposes the
public `c` define after validating the custom-target platform contract. Haxe
resolves `#if c` during compilation. The inactive branch is not a runtime path:
its imports and expressions are excluded before the selected program is typed
and emitted. Consequently the generated C contains no `if (target_is_c)` test,
no dormant `Array` fallback, and no cost for the conditional.

Application code must test `#if c`, not the internal `reflaxe_c` marker or the
path-bearing `c_output` transport. Manually supplying `-D c` does not activate
or validate the custom target and is not a supported shortcut. The activation
contract is documented in [configuration](configuration.md#target-activation-and-native-tuple).

### Current target adapters

Target adapters own a value shape or a platform operation that differs by
target. Ordinary game modules call typed operations on these adapters.

| Adapter group | C representation | Portable representation | Owned difference |
| --- | --- | --- | --- |
| `WorldCells`, `WorldView`, `AuthoredItemView`, `WaterPendingCells` | typed `Span` or `ConstSpan` | an abstract over `Array<Int>` | borrowed view types |
| `SessionStorageBase`, `WaterStorageBase` | embedded fixed `CArray` values | initialized `Array<Int>` values | storage construction and lifetime |
| `WorldStorage`, `WorldViewStorage`, `WaterPendingStorage` | exact byte conversion | direct `Int` access | carrier reads and writes |
| `LocalizationText` | `CString` | `String` | presentation text carrier |
| `CaxecraftTrace` and the QA probes | fixed C test storage | portable test storage and output | test evidence only |

The complete `caxecraft.app` source set is a C adapter. It owns the Raylib
window, input, rendering, audio, resources, and native lifetime.

Raylib declarations stay behind the verified C target. A non-C build cannot
type these declarations and cannot claim a portable Raylib ABI.

`GameSession`, `WaterSimulation`, and `WorldRead` now contain no target branch.
The same rule applies to ordinary scenario and localization modules.

### Adapter architecture decision

A build selects target code through one composition root and target-specific
source roots. Each source root can provide the same Haxe module name.

The shared caller imports that module without a target branch:

```text
test/cross_target_adapter/
  shared/caxecraft/adapterprobe/AdapterRules.hx
  c/caxecraft/adapterprobe/sourceroot/AdapterPort.hx
  portable/caxecraft/adapterprobe/sourceroot/AdapterPort.hx
```

The C HXML adds `shared` and `c` to its class path. The portable HXML adds
`shared` and `portable`. Only one `AdapterPort` is visible in each build.

The production HXML files still share one `src` root. Therefore,
`SessionStorageBase` and `WaterStorageBase` contain the current small
representation conditionals. A later source-set split can provide those same
module names per target without changing `GameSession` or `WaterSimulation`.

The executable probe compares three bounded designs from the same shared rule:

| Design | Generated C evidence | Decision |
| --- | --- | --- |
| Target-specific source roots | direct function and byte conversion with no runtime feature | Default for target-owned services and storage |
| Shared structural interface | stack object, interface table, indirect call, no heap, and no `hxrt` | Use only when runtime replacement is a real requirement |
| Narrow `#if c` conversion | direct byte conversion with no runtime branch | Keep for a small closed alias or exact conversion |
| Inherited carrier base | embedded fixed array, checked span, direct field access, no heap, and no `hxrt` | Current owner seam until production source roots split |

Source roots preserve direct C calls and keep target imports out of shared
source. They also let each target own its resource and cleanup rules.

Structural interfaces give editors one shared contract. However, the current
C output uses an interface table and an indirect call. This cost is unnecessary
for fixed storage and per-frame services that the build selects once.

A conditional alias keeps one small representation boundary easy to find.
Large conditional bodies hide two implementations in one file and make drift
more likely. Therefore, an alias cannot own game rules or platform side effects.

Haxe dead-code elimination removes adapters that the selected composition root
does not reach. The custom target still activates C and the public `c` define.
Another Reflaxe compiler can use its own source root without consuming HxcIR.

A package must publish the shared source and each named target root. An IDE
must load the same class path as the selected build. This prevents duplicate
module diagnostics and gives completion for the active adapter only.

### Incremental migration

The old `GameSession` repeated target branches at each world operation. The old
`WaterSimulation` also selected its pending buffer inside the algorithm.

`SessionStorageBase` now selects the session carriers. `WaterStorageBase`
selects the scheduler marks. `GameSession` and `WaterSimulation` inherit these
fields, own their lifetime, and retain all game decisions.

The base grants `GameSession` access only to `worldStorage` and
`authoredItemStorage`. It grants `WaterSimulation` access only to the two mark
operations. These friend grants keep mutable carriers private from all other
modules. Generated C embeds each base as a direct prefix with fixed arrays.

Use these gates for each later migration:

1. Move only target representation or side effects into the adapter.
2. Keep one shared Haxe behavior probe for C and a non-C target.
3. Inspect generated C for direct calls, explicit storage, and runtime features.
4. Keep the C Raylib declarations fail-closed behind C target activation.
5. Add a source audit that rejects target branches and foreign types in ordinary modules.

### What the non-C branch proves—and does not prove

The fallback uses standard Haxe `Array<Int>` and is currently executed under
the exact pinned Eval target. Comparing its traces with generated C proves the
declared domain behavior for the exercised inputs, including integer results,
floating calculations used by ray/collision code, iteration order, and edit
rules. Eval is a differential oracle, not a second shipped Caxecraft platform.

Because the fallback is ordinary Haxe, it is a useful starting point for other
targets. It is not evidence that JavaScript, Rust, Go, or another backend can
already build the complete game. Those targets may differ in numeric edge
behavior, storage layout, ownership, clocks, input, rendering, resource
lifecycle, standard-library coverage, and backend maturity. The Raylib shell is
specifically a C adapter and is not made portable by the array fallback.

### Long-term cross-target plan

The C showcase remains first and authoritative. It should emit direct,
inspectable raylib calls, use `CArray`/`Span` and exact ABI types where useful,
avoid steady-state allocation, and never accept a slower generic abstraction
merely to make a hypothetical port look uniform. Once that path is playable,
measured, and covered by headless QA, the separate cross-target experiment will
proceed in these stages:

1. **Freeze observable domain behavior.** Retain fixed seeds, recorded inputs,
   fixed timesteps, state hashes, and explicit floating-point tolerances. These
   fixtures—not a shared backend IR—are the portable semantic contract.
2. **Name four adapter boundaries.** Keep storage/allocation, clock and input,
   window/rendering, and native-resource/build ownership separate. Raylib owns
   the first C presentation adapter; another target may choose a genuinely
   native library or browser API.
3. **Add target carriers at the edge.** A JavaScript experiment can prefer a
   typed array. Rust can prefer its backend array or slice. Use target-specific
   source roots for platform services and storage owners.
4. **Run semantic differential traces before sharing APIs.** Compare world,
   ray, edit, movement, and collision state independently of pixels. Report
   integer, float, iteration, and failure differences rather than normalizing
   them away.
5. **Keep presentation idiomatic per target.** Input events, graphics commands,
   GPU resources, and cleanup remain target-owned. Cross-platform state does
   not require a universal renderer, runtime, or Reflaxe IR.
6. **Extract only proven common abstractions.** After at least two working
   adapters expose the same stable Haxe-level contract, move that smallest
   contract into shared code. Until then, duplication at a narrow target edge
   is safer than a speculative framework.

The preferred end state has conditional-free shared domain source and a small
set of explicit adapters. A target conditional remains valid for a closed type
alias or exact conversion.

Move the code to a target source root when a branch contains an algorithm or
owns side effects. Also move it when the branch grows or changes resource lifetime.

### Guardrails for future changes

- A target branch may choose representation, conversion, test plumbing, or a
  platform adapter; it must not silently change gameplay rules.
- Every new `#if c` site needs a documented reason and differential evidence.
  Add an operation to an existing adapter instead of branching at each call site.
- C-only imports and `c.*` ABI types stay inside the selected branch or a
  C-specific adapter module. They must not become fake portable types.
- The fallback must not be described as allocation- or performance-equivalent:
  its current job is semantic oracle execution.
- Renderer screenshots are target evidence. Shared state traces are the
  cross-target oracle; GPU pixels are not assumed identical.
- HxcIR remains the C compiler's semantic lowering contract. Portable game
  semantics live in Haxe source and tests, so another backend need not consume
  HxcIR to reuse the domain.

Run `npm run test:caxecraft-cross-target-adapter` for the executable boundary
proof. The command compiles the shared probe with Eval, JavaScript, and haxe.c.
It also runs strict native C and audits ordinary source modules.

The [Eval-assisted loop experiment](research/caxecraft-eval-assisted-loop.md)
keeps this boundary honest. Eval remains a fast rule probe, while reloadable
content and the persistent native game provide creator-facing frame feedback.

## Boundary and representation

The shared algorithm layer uses ordinary Haxe records, a fieldless Haxe enum,
functions, loops, and primitive arithmetic. It does not use raw C injection,
macros, reflection, `Dynamic`, `hxrt`, or a C-shaped game DSL.

`BlockKind` is the semantic material type: `Air`, `Grass`, `Dirt`, `Stone`, and
`Bedrock`. A material is not exposed as an arbitrary integer. `WorldStorage`
alone maps those cases to stable codes 0 through 4. The C carrier stores each
code in one `UInt8`; exact widening and explicit modulo narrowing go through
`c.IntConvert`. This gives the 64 x 16 x 32 world a 32 KiB cell payload.

`WorldCells` is the central borrowed world seam:

| Build | Carrier | Purpose |
| --- | --- | --- |
| generated C | borrowed `Span<UInt8>` over a fixed `CArray` | compact, bounded, allocation-free native storage |
| Eval oracle | `Array<Int>` | execute the same domain algorithms under the pinned reference target |

The alias is not a universal runtime abstraction. A later cross-target
experiment may supply another carrier, but the current authority is efficient,
direct C. The portability value comes from keeping semantics in ordinary Haxe
and isolating representation-specific operations, not from forcing every
backend through one universal IR or one runtime container.

## Terrain presentation cache

The playable renderer divides the finite 64-by-16-by-32 world into an eight-by-
four horizontal grid. Each **chunk** is an 8-by-16-by-8 rendering group. It is
not a level, save region, gameplay area, or promise of infinite streaming. The
group exists so a frame does not need to inspect all 32,768 world cells merely
to rediscover which solid faces touch air.

`TerrainChunkCache` is a stateful class because its derived face data survives
from one rendered frame to the next. `GameSession` still owns the authoritative
world. On the first frame the cache builds all 32 chunks. A successful
terrain edit marks its owning chunk dirty. An edit on an 8-cell boundary also
marks the one face-sharing neighbor; a corner can therefore mark three chunks,
but never the diagonal chunk because diagonals share no voxel face. Before the
next draw, `prepare` rebuilds only those dirty partitions. An unchanged frame
rebuilds none.

The C representation embeds two banks for face x, y, z, and a packed
material/face code. Each bank owns 16 chunks. One chunk owns 3,072 slots. That
is not a guessed
limit: an 8-by-16-by-8 three-dimensional checkerboard contains 512 solid cells,
and every one can expose all six faces, reaching exactly 3,072. The focused
test constructs that maximum. If the proof ever drifts, the cache clears the
broken partition and reports `valid=false` instead of drawing partial geometry.
The complete cache uses 49,152 face slots and performs no steady-state heap
allocation or `hxrt` selection.

Cached faces are replayed through two opaque atlas batches, followed by the
existing water batch. This deliberately removes repeated neighbor discovery
without yet adding GPU mesh handles, allocation, cleanup, or a wider Raylib
binding. The benchmark-only `TerrainImmediateBaseline` retains the former
complete-world scan behind an explicit define so both implementations can use
the same world, atlas, face submission, and native pilot. It is not emitted in
ordinary playable builds.

Run the renderer-free Eval/native C contract with:

```sh
npm run test:caxecraft-terrain-chunks
```

It proves exact checkerboard capacity, same-chunk and boundary invalidation,
steady-frame reuse, atlas counts, warning-clean generated C, zero runtime
features, and optional AddressSanitizer/UndefinedBehaviorSanitizer execution.
The graphical `move-jump-edit` pilot separately proves that those cached faces
reach a real Raylib frame and that successful edits cause bounded rebuild work.
Timing remains an opt-in benchmark claim described in
[the pilot document](caxecraft-game-pilot.md); the presence of a cache alone is
not evidence that every platform or scene is faster.

## Bounded voxel water

`WaterSimulation` is the first target-neutral fluid slice. It models water as
cells in the same 16 KiB world buffer rather than as particles or renderer
objects. A cell is one of these typed states:

- `Source`: permanent until an authored edit removes it;
- `Flowing(level, falling)`: temporary water with one of eight strengths and an
  explicit falling bit;
- `Empty` or `Blocked`; or
- `InvalidStorage(code)`, which keeps a malformed byte visible and immovable.

`WaterCellCodec` is the one owner of byte codes. The stateful
`WaterSimulation` scheduler and read-only consumers such as player immersion
share its typed `WaterCellState` view instead of comparing magic numbers.
Sources flow down before they spread sideways. A vertical fall remains full
strength. Once supported by terrain, it spreads up to seven cells while losing
one strength per horizontal step. Removing a source makes unsupported flow
recede. Placing or removing a solid schedules the edited cell and its six
face-sharing neighbors, so opening a one-cell dam leaks and closing it repairs
the downstream water.

The scheduler owns one queued/not-queued mark per world cell beside the two
counters that summarize those marks. Keeping all three facts inside the same
`WaterSimulation` prevents a caller from accidentally pairing the counters with
another queue. It always takes the lowest marked linear index, so the order in
which edits requested work cannot change the settled result. `tick` performs at
most the caller's explicit cell budget and leaves remaining marks for later
fixed simulation steps. This prevents a large release from freezing a rendered
frame. `settle` is an offline/test helper with a second tick-count bound; the
interactive loop should not use it every frame.

The world has different ownership. `GameSession` owns the shared voxel buffer,
and each water operation receives a short-lived mutable view for that call.
This is preferable to storing a world pointer in the water object: rendering,
collision, level loading, and water all share the world, while only the water
scheduler understands its private queue. Per-call borrowing keeps mutation
visible at the API boundary and cannot leave a dangling pointer when a session
ends. Haxe.c still rejects arbitrary stored span fields; the future design
research found no current product need for one. The
[retained C view research](retained-c-views.md) records one bounded future
candidate without changing this game design.

Current limits are deliberate and executable:

- world edges are sealed;
- only authored sources are permanent—adjacent sources do not create a new
  infinite source;
- CAXEMAP may also place a finite initial volume. It writes full non-source
  cells only after validating the complete box, then schedules the six outside
  faces. A sealed pool stays full; an opening begins bounded leakage;
- the simulation updates committed cells in its documented stable order rather
  than calculating a whole second world buffer;
- `World.query` and collision still treat water bytes as passable air, while
  `WaterSimulation.cellState` and `WaterCellCodec.stateAt` preserve their exact
  fluid meaning;
- CAXEMAP source/volume placement and renderer-independent editor commands are
  implemented. The temporary generated first-playable adapter now loads the
  shipped pond from the validated CaxeMap facts at build time. A separate
  translucent quad batch draws exposed tops and sides without advancing
  simulation. Direct native CAXEMAP file loading and chunk-mesh scaling remain
  later work.

`WaterSnapshot` is the save-game handoff, not a second simulator. It captures
only exact source/flow bytes plus pending queue marks in ascending world-index
order. Restore validates the complete candidate before changing live bytes,
preserves solid terrain, clears authored water removed during play, overlays the
saved water, and asks the owning `WaterSimulation` to copy the marks into its
private queue and rebuild its two derived scheduler counters. The future full CAXESAVE codec
owned by `haxe_c-4my` will place those facts beside player, terrain, inventory,
quest, and actor state; this slice deliberately adds no private file format or
filesystem path.

The focused `test:caxecraft-water` command checks falling, landing, lateral
weakening, obstacle routing, leaking, recession, dam repair, malformed bytes,
bounded continuation, transactional initial volumes, exact snapshot restore,
continued-simulation parity after restore, rejection without live mutation, and
equal settled hashes across work budgets and enqueue orders. The assertions and
expected states are ordinary Haxe. A shared Python
host runner starts that same entry point on Eval and generated native C, checks
their small result envelope, and coordinates the strict compiler and optional
sanitizers; it does not contain a second water implementation. Eval and strict
generated C must print the same trace. The generated program selects no `hxrt`;
the native build is warning-clean and is also run under AddressSanitizer and
UndefinedBehaviorSanitizer when the compiler offers them.

## Deterministic player aquatics

`Aquatics` is the renderer-independent movement and survival layer over
the water cells. Each 50 ms simulation tick follows one fixed sequence:

1. measure the vertical share of the 1.8-unit player body covered by water;
2. choose a stable `Dry`, `Wading`, `Floating`, or `Submerged` label;
3. apply horizontal control, buoyancy, drag, and requested rise or descent;
4. pass the resulting velocity through the same player collision function used
   on land; and
5. update breath from the final head sample and report any drowning damage.

The continuous covered fraction drives forces. The named labels use different
enter and exit thresholds—called *hysteresis*—so a player resting at the
waterline does not flip between states every tick. Feet, body, and head samples
remain explicit. `cameraBlend` changes smoothly near the eye waterline; the
native adapter uses it for a visual overlay, but camera state never changes
physics or breath.

Breath is stored as integer simulation ticks, not wall-clock seconds. It falls
only while the head sample is wet, recovers after surfacing, and emits one
explicit damage request at each configured drowning interval after reaching
zero. The native game applies that request through its existing protected health
transition in Adventure and ignores it in Creative. Starting or retrying creates
a fresh full-breath state.

Movement and survival differences are supplied through a bounded
`AquaticProfile`. The engine does not look for a Tideweave item name: any
validated content item, effect, game mode, or mod may resolve to stronger
control, longer breath, underwater mining, or cold protection. This keeps
mechanics reusable and content data-owned.

A worn suit stays with the player through a level change and a defeat. The
session keeps one `AquaticEquipment` value, which pairs the item with its
profile, and `GameView` publishes it. The icon and the breath limit therefore
come from the same owner. Each level has a new session, so `PlayerBelongings`
takes the value out of the old session and puts the suit on in the new one. A
doorway level may be prepared before the player finds the suit; for that reason
level loading always uses the ordinary profile. Editor Test Play also starts
with the ordinary profile, and the ordinary game keeps its own session meanwhile.
Health travels in the same way, but breath does not: each level starts with full
breath. The header of `PlayerBelongings` lists what travels and what does not.

A companion also travels. `Companion.hx` owns its closed state and its rules, and
`GameSession` keeps the current value beside the characters. After the first
request, `PlayerBelongings` brings it through each level change with its order, and
the new session puts it at a safe place beside the player. A restart of the present
level from the menu brings it back too, with the order that it had on arrival. In a
developer build the menu can also choose another level. A jump to a later level takes
the companion along; a start of the first level from another one is a new adventure
and leaves it behind. `menuStart` makes this choice, and `CompanionProbe`, a part of
the campaign-runtime suite, checks it under Eval and as generated C.

The focused `test:caxecraft-aquatics` lane owns the behavior assertions in
Haxe. It covers dry, shallow, floating, submerged, and waterline states;
hysteresis; rising and descending; generic enhanced capabilities; breath loss,
recovery, drowning cadence, retry reset, and breaching the surface. The shared
runner executes the same probe under Eval and generated native C, checks exact
trace parity, compiles strict runtime-free C, rejects generated `goto`, and runs
available memory and undefined-behavior sanitizers. Its small C harness only
prints returned scalar results.

The playable window now advances the bounded scheduler on the fixed clock,
supports rising and Shift-to-descend swimming (both Shift keys, and they run on dry ground), draws the authored pond, blends
the underwater camera, and presents breath bubbles. Focused Eval/native tests
still own the detailed rules; the real-Raylib pilot owns presentation when a
desktop display is available. Audio, Tideweave pickup/equipment, the underwater
quest, full save-game composition, and larger authored levels remain unfinished.
This is an integrated mechanic, not a finished underwater level.

The checked linear index is:

```text
x + 32 * (y + 16 * z)
```

Bounds are proven before this arithmetic. Therefore hostile negative or large
coordinates never enter a multiplication, and the largest admitted result is
16383. `query` returns `Air` outside the finite world for convenient read-only
gameplay queries; collision separately treats every out-of-bounds AABB cell as
solid, so a player cannot leave the world. `replace`, `remove`, and `place`
return explicit success. Bedrock and air cannot be removed, bedrock/air cannot
be placed by the gameplay operation, and placement requires an in-bounds air
cell.

Terrain generation first clears every cell, then derives one height in 3...7
for each x/z column from a stable integer hash. The bottom is bedrock, the top
is grass, the two cells below are dirt when present, and the remainder is
stone. All Haxe `Int` overflow-sensitive operations lower through the compiler's
reviewed wrapping/bit helpers rather than C signed-overflow behavior.

## Voxel ray traversal

`VoxelRaycast.trace` is a bounded Amanatides-Woo traversal. It returns an
explicit `hit` bit plus:

- the solid hit cell;
- the immediately previous visited cell;
- the outward unit face normal;
- the ray parameter at entry;
- the number of visited cells.

Callers that need world-space distance pass a normalized direction. An all-zero
direction is an explicit miss unless the origin cell is already solid. Starting
inside a solid is an immediate hit at distance zero, with the origin cell also
recorded as previous and a zero normal.

The origin cell is selected with mathematical floor, including negative
values. Zero-component axes are excluded from selection and never divide by
zero, even when another component is extremely small. A negative ray beginning
exactly on an integer boundary enters the lower neighbor at distance zero.
Maximum distance is inclusive: an entry at exactly the supplied bound may hit;
the first entry greater than the bound misses. Leaving the finite world is an
explicit miss.

Ties are resolved X, then Y, then Z. Each tied plane crossing is processed as
one adjacent-cell step before the next axis, which keeps the trace deterministic
and avoids jumping directly across an edge/corner. The traversal is monotonic
and capped at `WIDTH + HEIGHT + DEPTH + 8` visits, comfortably beyond every
possible in-world path without permitting an accidental infinite loop.

## Fixed-step character collision

`CharacterBody` stores a feet-center position, three velocities, and grounded
state. The controller advances exactly 50 ms per call; wall clock and render
delta never enter the domain. Input is a small record containing horizontal
movement, a jump request, and a run wish. The Raylib shell samples real input and
feeds a fixed-step accumulator rather than changing these semantics.

A walk covers 0.20 block in one tick (4.0 blocks per second), a run 0.28 block
(5.6 blocks per second). Running changes how fast the player moves, never where the
player can go: only a body that stands on dry ground at the start of a tick runs. The
tick that jumps and all ticks in the air use the walking speed, so a jump from one
place always lands in the same place, 3.2 blocks away on level ground. Water ignores
the run wish. `CharacterPhysics` owns this rule and its two numbers.
`ranOnDryGround` in `Character.hx` answers whether one tick really used the running
speed. The boot mark beside the hotbar shows that answer and never the held key.

A session can also let its local player fly. `CharacterMovementPolicy` says whether
this is allowed; a new session refuses it, and a refused wish changes nothing.
`togglePlayerFlight` starts or ends a flight. A flying body moves 0.40 block per tick
to the side and 0.25 block up or down, with no gravity and no drift. Blocks, closed
doors, and the sides of the level stay solid.

Above such a level eight blocks of sky are free. `GameSession.freeSkyHeight` is the one
owner of this number: 8 where the player may fly, and 0 in every other session. Movement,
the camera, and the aim at a block all ask it. Enemies and the companion never get the
sky; for them the top of the level is closed. The sky belongs to the permission and not
to the flight, so a player who stops flying falls from there and can stand and jump on
the top layer. When the permission ends up there, the sky stays free until the player is
back in the level. With a closed top the body would count as stuck in a wall and would be
lifted higher in each tick. Nothing can be built in the sky, because a level stores only
16 layers. The game then says "Build a little lower". The rules of a level accept a
player up to the end of the sky (`ScenarioLimits.SKY_HEIGHT`), so they go on working.

The sky ends at the sides of the level itself. A level that is 32 blocks wide stands in
storage that is 64 wide, and the blocks behind its east side reach only the top layer.
Above them the session therefore keeps one solid box. `GameSession.levelWidth` is the one
owner of the width: the loader writes it once, and all other code asks the session.

Water neither slows a flying body nor takes its breath. Sinking onto the ground ends
the flight, and so does defeat. After any other end the body falls or swims as usual,
and no fall does harm. The
session keeps this state, not the key code, so a key and a recording meet the same rule.
`FlightControl` in `src/caxecraft/app` turns keyboard, gamepad, and recorded input into
that one wish. It counts the double press of Jump in game ticks and decides when the held
button for down counts. The application gives the policy to the session before every tick:
only Creative allows flight, never Test Play, and a recording only when it says
`allow flight`. `FlightChecks.hx` tests the rule and the controls.

The character body is an upright axis-aligned bounding box (AABB) with
half-width 0.30 and height 1.80. Movement is
resolved X, then Z, then Y, allowing wall sliding. Each axis delta is divided
into steps no larger than 0.20 world units. This is the documented tunneling
policy: it catches the one-voxel obstacles exercised by normal movement and by
the deliberately oversized QA command without requiring a continuous swept
solver. A blocked downward Y move establishes grounded state and clears
vertical velocity; a small downward overlap probe retains stable floor contact.
A grounded jump begins at 6.5 units/second and gravity contributes -18
units/second squared on later fixed ticks. Ceiling contact clears upward
velocity.

An invalid spawn is lifted by whole blocks for at most the world height. The
operation never searches horizontally or allocates. If no free vertical
position exists, the returned state remains explicit and the next collision
step stays bounded; level construction is responsible for providing a valid
spawn column.

## First shared character composition

`Character` now groups the reusable body, aquatic state and profile, and
vitals under one stable `EntityId`. `EntityStore` owns every committed character
between frames; callers read a value snapshot, run explicit systems, and commit
the newer value under the same ID. It accepts at most 64 live values, rejects
invalid or duplicate IDs, preserves insertion order, and can remove a character
without changing the order of the remaining values. `snapshots()` returns a
different Array container, so adding to that observation cannot add to the
live simulation.

`PlayerAgent` adds only the local-character ID. `GameSession` owns that binding,
installs it only after `EntityStore` accepts the character, and resolves it
inside each fixed tick. The session also owns the deterministic completed-tick
count, so artificial intelligence, saves, tests, the HUD, and telemetry share
one simulation clock regardless of rendered frame rate. `Main` therefore
carries neither a second agent value, a character ID, nor a mutable gameplay
update counter. The binding does not copy position, breath, health, input,
camera, or HUD state. The focused aquatics and session probes place a local
player and a generic non-player in the same store. Both advance through the
same `Character.step` movement, water, and health rules, while their IDs keep
the committed states independent. The probes also cover deterministic
observation order, duplicate and missing IDs, removal, and the 64-character
limit.

Validated CaxeMap actor placements can now become complete generic characters
and controller states through `ActorCompositionPlanner`, `ActorPublication`,
and the session's transactional replacement command. The first controller
scheduler is also executable: stationary interaction and
wander/chase/melee produce ordinary `CharacterIntent` values, and the session
commits them through the same character step used by the local player. It emits
typed observations for interaction, a completed attack, and a one-shot drop
request; dialogue, rewards, inventory changes, and presentation remain separate
consumers rather than hidden controller side effects.

The playable now uses that generic actor path: its checked-in CaxeMap places
both Nia and the Mossling; the temporary generated adapter preserves those
validated placements; `ActorCompositionPlanner` and `ActorPublication` resolve
and publish them through the selected content registry; and `GameSession`
advances their controllers in authored order. `CaxecraftApp` consumes typed
controller events and read-only character observations rather than owning
separate character-specific movement state. Generic interaction observations
now enter CaxeFlow, which selects authored dialogue IDs for the active level;
the HUD resolves the selected text without knowing the actor's name.

The surrounding level bridge remains first-playable-specific and build-time.
`haxe_c-xge.20.4.3.6` removes it after native package loading is proven.
Inventory setup, multi-line dialogue progression, weapons, effects, and some
HUD copy still have first-playable-specific seams; their owning
CaxeFlow/content migrations remain separate work rather than hidden inside the
controller scheduler.

### Array representation and allocation

The store uses an ordinary Haxe `Array<Character>` because a loaded level has a
variable number of characters and callers expect normal Haxe copy behavior.
With automatic runtime selection, haxe.c represents that Array as one managed
`struct hxc_array_ref *`. “Managed” means the runtime owns the resizable buffer
and releases it when its last Haxe owner leaves scope. Each `Character` remains
an unboxed C struct inside that buffer; this value contains only direct fields,
so copying an element needs no nested retain or destructor callback.

The exact selected feature closure is `runtime-base`, `status`, `alloc`, and
`array`. The aquatics and session runners reject either a missing feature or an
unexpected extra feature. Construction allocates the Array container, and
insertion can allocate when the backing buffer grows. `snapshots()` deliberately
allocates a second container and buffer because Haxe `Array.copy()` requires an
independent Array. After loading has stopped and the buffer has room,
`contains`, `read`, `replace`, `remove`, and the shared character step do not
allocate. This repeated-update period is what “steady state” means here.
Removal uses the typed discarded-result `splice(index, 1)` helper: it shifts
later elements in place and does not create the removed-values Array that the
source program chose not to observe.

The limit of 64 is a validation rule, not a promise that C stores a fixed
64-element array. Choosing the ordinary managed representation keeps the Haxe
API natural and leaves a future packed store as a measured internal
optimization rather than a requirement imposed on game code.

`GameSession.view()` is the first presentation boundary. It returns an
immutable `GameView` containing the committed local-character value and tick
count, never the entity store, water scheduler, or backing arrays. The invalid
view before binding is explicit, so rendering and telemetry can fail closed
without receiving mutation authority.

`GameSession.worldView()` is the separate shipped world-reading boundary. It
lends the fixed voxel bytes to one direct read-only consumer without a copy or
heap allocation. The C representation is `const uint8_t *` plus a checked
length, and the compiler ties its lifetime to the session receiver; assigning
that returned borrow to persistent application state is rejected. Actor and
event read models remain on the presentation migration task rather than being
implied by these two focused views.

## Determinism and executable evidence

`DomainProbe.selfCheck` returns zero or the stable number of the first failed
case. Its named checks cover:

- minimum, maximum, hostile negative, and out-of-range indexing;
- axis-aligned, diagonal, negative, zero-direction, exact-boundary,
  inside-solid, maximum-distance, world-edge, hit, and miss DDA behavior;
- query/replace/remove/place rules including immutable bedrock;
- floor contact, jump, ceiling, wall sliding, corner/world boundaries,
  spawn recovery, and substep tunneling policy.

`CaxecraftTrace` adds stable terrain/edit/ray/collision hashes and 32 seeded
property traces. Each property seed regenerates terrain, performs a bounded
edit, traverses a ray, recovers a player spawn, and advances collision state.
Eval prints the canonical lines. Generated C performs no output itself; an
independent fixture-only C consumer calls the generated functions and prints
the same signed 32-bit values. The runner compares raw stdout bytes and reports
the first exact difference—there is no normalization allowance.

The production compiler output is compared byte-for-byte across isolated
roots, repeated cold requests, reversed typed-module discovery, another
available locale, and repeated warm compiler-server requests. Reflaxe's
`_GeneratedFiles.json` activity metadata is excluded; every normal compiler
artifact is included. Centrally owned snapshots retain the default
source-shaped tree: the common types header, package/module headers and
translation units, umbrella header, small entry and support sources, runtime
plan, compact method-symbol projection, a schema-validated maintainability
report, and the Eval oracle. Unity keeps its complete header, implementation,
and report as separate exact snapshots. The reports are computed again from the
checked-in C rather than trusted as prose. They bound file/function complexity,
identifier length, and compiler-temporary pressure; require declared ownership
and source identity; and reject unexplained encoded names, digests, labels, and
`goto` statements.

Generated locals and record members retain the short compiler prefix while
keeping the source word: `x` becomes `hxc_x`, for example. This is intentionally
slightly different from a handwritten private struct. C expands preprocessor
macros before it understands local or member scope, so bare generated names can
be corrupted by current or future macros from raylib or another included header.
The prefix makes that impossible without returning to digest-heavy names.

The old counter reported 356 globally unique temporary spellings. That number
was retired because the same spelling can be declared in several functions and
because a text search can mistake comments or string contents for C syntax. The
lexer-backed report instead sees 53 functions, 514 actual `hxc_tmp_`
declarations, 757 non-declaration references, and 262 declarations per 1,000
function code lines. The longest identifier is 50 bytes and the generated
domain has no `goto`. Split mode owns 22 analyzed C/header artifacts and 2,410
physical lines; unity owns two artifacts and 2,303 physical lines while
retaining the same 53 function metrics. The QA-only `DomainProbe.selfCheck`
function and the unity implementation have exact, named size overrides rather
than wildcard exemptions. These measurements describe this fixed corpus, not a
claim that every Haxe program has the same readability.

### Haxe modules versus classes

A file that only groups stateless operations now uses Haxe module-level
functions by default. A caller imports the operation directly, usually with a
domain-specific alias such as `attemptMining`, instead of creating an empty
`class Mining` wrapper only to write `Mining.attempt(...)`. This is an important
Haxe distinction: a packed module organizes source declarations, but is not a
runtime namespace object. `Recovery`, `Mining`, and `ItemDrop` are the first
representative migration.
The focused compiler fixture in [function lowering](function-lowering.md)
proves that this ordinary Haxe form keeps source-shaped split files and emits
readable C names without exposing Haxe's hidden module-fields class.

The July 2026 audit classifies the remaining static-only Caxecraft wrappers as
follows. “Migrate by ownership slice” means the source design favors a module,
but each change still keeps the relevant Eval/C/native or editor evidence; it
does not authorize a mechanical repository-wide rewrite.

| Classification | Current types | Reason |
| --- | --- | --- |
| Migrated | `Recovery`, `Mining`, `ItemDrop`, `SwordCombat`, `CharacterPhysics`, `Aquatics`, `Character`, `Vitals`, `EditorCommandReducer`, `EditorPolicy`, `EditorScenarioFactory`, `EditorScenarioSnapshot`, and `EditorWorldGrid` | Stateless gameplay, domain, and editor operations with stable module-shaped call sites; the character and sword slices also have real non-player consumers. The editor modules keep their result types beside the functions while `EditorSession` remains the supported stateful boundary. |
| Migrate by ownership slice | `CaxecraftAtlas`, `CaxecraftPalette`, `CaxecraftTextures`, `HudDigits`, `RaylibGameInput`, `TerrainAtlas`, `TitleMenu`, `CaxecraftTrace`, `VoxelRaycast`, `World`, `WorldStorage`, `Inventory`, `Mossling`, `PilotScript`, `CaxeFlowClock`, `CaxeFlowValueReader`, `ScenarioLexer`, `ScenarioLimits`, `ScenarioTokenGrammar`, and `ScenarioWriter` | They currently expose only stateless functions/constants over explicit state. Migrate when that subsystem is next changed, after checking target-boundary and generated-C evidence. |
| Retain as stateful owners | `TerrainChunkCache`, `TerrainRenderer` | Their mutable derived face data has a real lifetime across frames. Classes make that ownership explicit without moving world authority out of `GameSession`. |
| Retain as a named boundary | `Main`, `GameInputFrames`, `ScenarioMessages`/`ScenarioMessageLookup`, `ScenarioParser`, and `ScenarioValidator` | The current name is an intentional application, factory, lookup, or public parsing/validation boundary. Revisit only with an API-focused reason, not to remove a class count. |
| Runtime text | `RuntimeUiCatalog`, `RuntimeLevelPresentation` | The staged package supplies reusable interface text and active-map presentation text. The application keeps only stable message slots and draws the selected runtime strings. A content edit therefore changes the next launch without rebuilding Caxecraft. |
| Generated | no other Caxecraft runtime modules | Generated raylib bindings live outside this game-source audit and follow their generator contract. |
| Blocked by a compiler gap | none known in the migrated slice | If a later module conversion exposes a real gap, reduce it to a compiler fixture and track it rather than restoring a wrapper silently. |

Classes remain the right Haxe source model for values with instance state,
identity, construction/lifetime rules, inheritance, or interface behavior.
For example, editor sessions, histories, cursors, executors, and loaded resource
owners remain real instances. This source decision is separate from C storage:
haxe.c should choose the cheapest correct direct struct, stack value, specialized
function, dispatch table, or managed reference instead of assigning a heap
object and virtual table to every Haxe class automatically.

The default `split` tree mirrors the Haxe module ownership under
`include/hxc/modules/` and `src/modules/`. It exists so generated C is
navigable, diffable, incrementally compilable, and easier to inspect beside
the Haxe modules that own it. The bounded domain now passes the structural
control-flow, human-oriented naming, conservative temporary-cleanup, and
[generated-C maintainability](generated-c-maintainability.md) gates. This is
strong evidence that this particular generated tree remains navigable; it is
not a claim that arbitrary Haxe output is already a comfortable handwritten-C
handoff. “Conservative” matters here: a temporary is removed only when the
compiler can prove that moving its expression to the use site cannot change
evaluation order, aliasing, failure, or lifetime behavior.
The optional `unity` layout puts the same declaration/function plan in
`src/program.c` for single-file inspection or simple build systems. The runner
also checks `package`, which combines the domain and QA modules into one
header/source pair per Haxe package while preserving function-level source
ownership. It compares HxcIR, runtime intent, externally visible symbols, and
behavior across all three layouts. Layout selection is therefore not allowed
to become a second semantic pipeline.

Native evidence uses the shared argument-array C fixture harness. Available
identity-matched GCC and Clang compile and execute at O0, O2, and combined
ASan/UBSan settings. The reports retain compiler identity, normalized argument
arrays, input hashes, exits, stdout, and stderr. The test also inspects undefined
symbols in every generated module/support object and rejects `malloc`,
`calloc`, `realloc`, `free`, or any `hxrt_` symbol. Inspecting compiler-emitted
objects rather than a sanitizer-linked executable keeps the proof scoped to
code the compiler emitted; sanitizer support libraries legitimately allocate. The
compiler runtime plan must be the complete `hxc_runtime=none`
proof, the stdlib report must stay empty, and HxcIR must contain no runtime,
allocation, or cleanup instruction.

Run the fast edit-time contract with:

```sh
npm run test:caxecraft-domain
```

It runs Eval, all three layouts, exact split/package/unity snapshots,
semantic-layout parity, and one strict optimized native differential for each
layout. The exhaustive lane additionally repeats the real split and package
outputs across cold builds, reversed discovery order, an alternate locale, and
warm compiler-server reuse, then runs the complete native matrix used by CI:

```sh
npm run test:caxecraft-domain:full
```

Regenerate reviewable evidence only after inspecting a semantic change:

```sh
npm run snapshots:update -- --suite caxecraft-domain
```

This evidence proves the bounded domain slice. A separate registered playable
snapshot proves the current C adapter emits direct Raylib window, input, and
draw calls with no `hxrt`, allocation call, or generated `goto`; the documented
native command also compiles and links it against pinned Raylib. Neither proof
claims infinite chunks, persistence, networking, general collection or String
support, a public C ABI, optimized rendering, or cross-target equivalence
beyond the declared Eval oracle.
