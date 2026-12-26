# Caxecraft game design document

Document version: 1.0-draft
Product owner: `haxe_c-xge`
Audience: players, designers, contributors, compiler engineers, and reviewers

Status: accepted product and technical direction; implementation is staged.
The deterministic domain, first original art pack, and first native Raylib
feasibility slice exist today. That slice can move, collide, jump, select,
remove, and place colored blocks; it now has the textured title, a typed
nine-slot inventory/hotbar, reviewed item/HUD art, and deterministic native
input pilots. A small authored spawn meadow now introduces Nia through
content-owned dialogue and berries, and renders Nia and one fixed-step Mossling from
their reviewed original entity-atlas cells, with code-drawn fallbacks if the
GPU texture cannot load. The Mossling has bounded rest/wander/notice/chase/
return behavior. Adventure now adds the first complete
combat exchange. A nearby Mossling shows a red warning for sixteen
50 ms game ticks (0.8 s), produces at most one impact, then rests for 28 ticks
(1.4 s). Leaving its
marked range cancels the pending hit. The Copper Sword likewise consumes queued
input on that fixed game clock and has a four-tick cooldown; three aimed hits
defeat the Mossling and create a visible berry drop. Health uses three
half-step hearts, a selected berry restores one heart without exceeding the
limit, and a fallen player can return to the meadow. Full stacks preserve
authored pickups, any uncollected part of a world drop, and a mined block whose
matching stack is full instead of silently deleting items. Adventure checks
capacity before changing the world; Creative removal remains unlimited. This
is the first actor loop, not the planned finished game. The
in-game editor uses these same levels for editing and Test Play. The title
menu also offers Creative and Adventure. Adventure starts in Evergrove.
The [campaign manifest](../examples/caxecraft/campaigns/first-adventure/campaign.json)
lists the available levels and connections. Ivvy has a first small form: she
follows or stays, catches up, waits beside water, travels between levels, and
purrs. Her help cues, retrieval, checkpoint comfort, and bubble collar remain
unimplemented. Broader combat and enemies, persistence, complete localization,
additional Adventure-cast art, music, and most sounds also remain unimplemented.
Eight short sounds exist: place, mine, pick up, menu, goal, and three for the
marks and the gate of the vault in Western Falls.

Evergrove now has one authored west road, and its bridge is broken. The player asks
the forge beside the river for a safe bridge. The bridge appears, and then the road
loads a 64 by 16 by 32 outdoor level. The level joins an
Evergrove river road to Western Falls. It includes a ridge route, a lower
streambank route, and an overlook story beat. A walk-through root arch frames
the split. A bread cache and Ceesh survey note reward the quieter lower side.
The two routes rejoin near the Fallskeeper. Moss directs the player to that
distinct character.
The Fallskeeper gives the four-mark sequence and adds a clue to the journal.
Each mark has its own control at the wooden bridge by the waterfall. The ground in
front of each mark is free, so nobody has to jump over one or squeeze past it.
Using the controls in order opens the vault. Two blue waves light up with it:
one at the corner of the wall, in sight of the last mark, and one above the
gate. The player dives, swims through the open gate, and collects Tideweave. The
walls of the vault are bedrock, so only the marks open it. Then the player dives
for the grotto lantern. After the pickup, the player can use the flooded relay
to reach Flooded Ruins, or surface and take the road to Frostmere. The [Western Falls map](../examples/caxecraft/scenarios/first-adventure/western-falls.caxemap)
owns the dialogue, controls, rewards, and exit rules.

The [pilot guide](caxecraft-game-pilot.md) describes the tested route from
the overlook to the lantern and the two exits.
The [Act 1 brief and fun rubric](caxecraft-act1.md) plans and measures the first three places.

Evergrove itself is now a compact authored village rather than the former flat
meadow: the runtime-loaded CAXEMAP includes the arrival road and gate, a house,
garden, well, bridge, wooded edges, and a continuous deep stream. The real
native Adventure path can enter a genuinely submerged state in that stream and
climb back onto dry ground with held rise. The Flooded Ruins pilot equips
Tideweave and mines a sand block underwater. This proves those bounded
interactions only; it does not yet implement the planned
flooded ruins, complete village story, Ivvy route, or finished campaign.

The Castle Courtyard is also playable from the Adventure level picker. The
player reads Ceesh's note, sets two tower controls, fights an Ember Wisp, and
opens the outer gate. Ceesh now appears beyond the sealed inner gate from the
reloadable `adventure-characters` atlas. This scene proves pack-defined
character art, but it does not prove the castle interior or Browser boss.

The durable work owners are:

- `haxe_c-xge.7`: first playable C/raylib vertical slice;
- `haxe_c-xge.15`: original visual and UX direction;
- `haxe_c-xge.17`: bounded inventory, items, creatures, and NPC loop;
- `haxe_c-xge.19`: CaxeMap format, scenario editor, and CaxeFlow rules;
- `haxe_c-xge.20`: Creative mode and the authored Adventure;
- `haxe_c-xge.20.1`: broad, rewarding authored world and region traversal;
- `haxe_c-xge.20.2`: multi-level campaign packages and typed transitions;
- `haxe_c-xge.20.3`: simple data-driven cutscenes;
- `haxe_c-xge.21`: English and Mexican Spanish localization;
- `haxe_c-xge.22`: Ivvy companion behavior and presentation;
- `haxe_c-xge.8`: measured chunked rendering;
- `haxe_c-xge.12`: public showcase and release evidence;
- `haxe_c-xge.35`: clean extraction into a standalone game repository.

## Product promise

Caxecraft should be a small, attractive voxel game and haxe.c's current
flagship product-level E2E/QA workload. It demonstrates that ordinary typed
Haxe can express readable game logic, compile through Reflaxe.C to direct,
inspectable C, and call raylib without an engine-shaped runtime hiding the
boundary. It should be enjoyable to play and useful to inspect. When it exposes
a compiler weakness, the project reduces that weakness to a focused reusable
test, fixes the owning compiler layer, and retains the game path as integrated
regression evidence; game-only compiler workarounds are not acceptable.

The primary audience is a child or family who wants to explore, build, follow
a short adventure, or create a small scenario. The secondary audience is a
programmer who wants to inspect the Haxe and generated C and understand where
the ergonomics and costs come from. Neither audience should need compiler lore
to enjoy or understand the game.

### A real game incubated inside compiler QA

Caxecraft lives in this repository today because a complete application finds
compiler problems that isolated language examples miss. That location does not
make it disposable sample code. The game, editor, content formats, assets, and
player experience should be designed as a coherent product that can later move
to its own repository without taking private haxe.c implementation code with
it.

The intended split is straightforward:

```text
ordinary Haxe game, editor, and content packages
  -> public RaylibHx/RayguiHx and c.* surfaces
  -> haxe.c in this repository today

after extraction:
standalone Caxecraft repository
  -> the same public packages and compiler release
  -> a small pinned integration workload retained in haxe.c
```

This separation protects both goals. Caxecraft can become a polished,
customizable voxel game rather than an oversized test fixture, while haxe.c
keeps a realistic end-to-end regression that proves the public integration
still works. Product tests own playability, usability, save compatibility, and
content safety. Compiler tests own generated-C shape, runtime selection, native
toolchains, and language semantics. The integrated lane runs both boundaries
together without duplicating the game.

Creation is a central product feature. A child should be able to build a place,
add a character or trigger, connect large visual condition/action cards, press
**Test**, and understand the result from friendly English or Mexican-Spanish
feedback. Advanced authors inspect and edit the same versioned CaxeMap and
CaxeFlow data rather than graduating to an incompatible toy language. Shared
content remains bounded and data-only: it cannot contain native code, shell
commands, arbitrary file access, or downloaded scripts.

The extraction owner is `haxe_c-xge.35`. Until its clean-checkout, dependency,
licensing, packaging, privacy, accessibility, and usability gates pass,
“standalone product” and “teaches programming” remain goals rather than shipped
claims.

## Design pillars

1. **Warm, legible voxel adventure.** Landmarks, silhouettes, interactions,
   and objectives are readable without copying another game's presentation.
2. **Create at two depths.** Creative mode offers immediate building, while
   CaxeMap and visual CaxeFlow let a child make a small playable story and let
   an advanced author inspect the same typed data.
3. **Helpful, never punishing.** Checkpoints, journal hints, reversible
   puzzles, Ivvy, and safe recovery prevent soft locks without playing the
   game for the player.
4. **One honest implementation.** Built-in content uses the public editor and
   scenario format. The game does not hide special campaign logic or compiler
   shortcuts behind an example-only path.
5. **Show the machine.** Haxe stays readable, the generated C is intended to
   be readable and performant, and QA exposes runtime selection, ownership,
   output shape, and costs rather than concealing them.

## Core player loop

| Moment | Player verb | Immediate feedback | Longer purpose |
| --- | --- | --- | --- |
| Explore | move, look, swim, inspect | landmark, visible cue, optional spatial sound, Ivvy reaction | discover routes, materials, NPCs, and secrets |
| Gather | mine, pick up, exchange | block crack, pickup arc, hotbar count | obtain building blocks, healing, tools, and route items |
| Shape | place, remove, select | outline, placement preview, undo-safe result | build in Creative or solve spatial problems |
| Interact | talk, activate, equip | prompt, dialogue card, journal update | learn objectives, codes, mechanics, and story |
| Survive | dodge, strike, use item | telegraph, health/stamina response | clear bounded encounters and reach checkpoints |
| Create | paint, place, connect rules, test | live overlay, validation, immediate test play | author and share a finite scenario |

The first playable and automated test maps stay deliberately small so a new
mechanic can be understood and verified quickly. They are not the size target
for the finished game. The complete authored world should feel broad enough
for a player to choose a direction, recognize a distant destination, become
curious about a side route, and return later with a new ability. Creative and
editor sessions are open-ended within explicit finite-world and entity limits.
These are design targets, not shipped performance or content claims until
their owning gates pass.

### A broad world without empty distance

“Vast” means that the world offers many worthwhile places and route choices,
not that it generates endless terrain. Caxecraft uses a large but finite,
authored collection of connected regions. The critical Adventure route remains
clear enough for a child to follow, while optional land, caves, water, ruins,
high paths, and building sites make the world feel much larger than that route.

Each region needs all of the following before added area counts as progress:

- a silhouette or landmark that helps the player understand where they are;
- a distinct material, weather, light, movement, or sound identity;
- at least one meaningful activity, such as a secret, useful resource, NPC
  moment, encounter, puzzle, shortcut, view, or strong Creative building site;
- a reason to connect to another region or revisit it after gaining an item,
  clue, route, or ability;
- measured traversal and rendering behavior that does not introduce obvious
  terrain pop-in, long stalls, lost edits, or unbounded memory use.

Long empty corridors, repeated filler hills, and raw map dimensions do not
satisfy this goal. Playtests should measure how long players travel without a
new decision or discovery and shorten, enrich, or remove dull stretches. The
first release can grow in authored stages, but every shipped boundary should
look intentional and preserve room for later regions.

### Worlds, regions, and levels

These names describe different scales and must not become interchangeable:

- a **chunk** is a small technical group of voxel cells used for storage,
  rendering, and local rebuilds;
- a **region** is a named area with a coherent identity inside one seamless
  world, such as Evergrove or the Western Falls; it usually contains many
  chunks and crossing its boundary does not load a different level;
- a **level** is one independently loadable CaxeMap world with declared entry
  points and exits;
- a **campaign** is a validated set of levels and the typed transitions that
  connect them.

A Creative map or small child-authored story remains one level and needs no
campaign boilerplate. Adventure may keep its broad outdoor route in one level
while using separate levels for places that genuinely benefit from independent
loading or reset rules, such as a castle interior, boss arena, challenge map,
or a different minigame. A transition names an existing destination level and
entry point; it is never an arbitrary file path hidden in gameplay code.

Campaign, player, and quest progress can cross a level boundary. Level-local
objects, timers, and temporary rule work cannot leak accidentally into another
level. Save data records the current level and the required changes for every
visited level without copying unchanged authored terrain. The editor presents
the campaign as connected maps and validates every entrance, exit, reference,
and persistence boundary before test play or save. This work is owned by
`haxe_c-xge.20.2`; CAXEMAP 1 remains a focused one-level format until that
separate capability is designed and implemented.

The familiar block-building vocabulary is intentional, but the identity is
original. Caxecraft must not copy Minecraft or another game's textures, mobs,
fonts, logo, screen layout, sounds, architecture, or other trade dress. The
visual language uses slate, teal, honey wood, meadow green, copper, and Haxe
orange, with asymmetric compiler circuits and split-wedge tool forms as
recurring motifs.

The name and mark encode the technical story:

- the cyan circuit-trace **C** represents readable, idiomatic C output;
- the orange diagonal **X** represents cross-target compilation;
- **craft** is both world building and careful source construction.

The current game mark contains no official Haxe glyph. A future “built with
Haxe” badge may use an unmodified official mark only after explicit brand and
redistribution review. The fictional Haxeforge instead uses an asymmetric
orange split-wedge head, graphite handle, cyan circuits, and subtle H-shaped
negative space; it must not reproduce or embellish the official four-facet
glyph.

## Modes

### Creative

Creative is the low-pressure finite sandbox. It provides free block placement
and removal, exploration, the full inventory, friendly NPCs, scenario loading,
and a direct path into Edit and Test Play. Flight, damage, resources, enemies,
and world reset are explicit settings, not undocumented debug flags.

### Adventure

Adventure is a short authored minigame with a complete beginning and ending.
It opens with a small, readable story window that can be advanced by mouse,
keyboard, or controller, skipped immediately, and replayed later.

The reference campaign begins in a compact village level. The village gives
Haxirio a home, introduces Ivvy and friendly characters, and teaches the first
interactions without pretending to be the full world. The west gate shows the
next outdoor level through a checked doorway. Crossing that doorway publishes
the level that the player could already see.

Other level gates can use a branded loading screen. Use a separate level only
when independent loading, reset, or presentation helps. Good examples include
a castle interior, boss arena, challenge map, or different minigame.

A loading screen is a real transition state, not a frozen rendered frame. It
names the destination, keeps the application responsive, allows a safe quit,
and shows real bounded progress when the loader can measure it. It never uses
a fake percentage to hide a hang. Its original art and bilingual tips follow
the same asset and localization rules as the rest of the interface. The loader
validates the destination, stages resources, releases the previous level at
the declared ownership boundary, and installs the new level only after the
complete candidate is valid.

A seamless doorway uses the same safe loader before the player reaches it.
Content names an anchor in each level. The engine checks both anchors and shows
one inactive destination. If this check fails, the game uses the loading
screen. Content chooses the transition style; the game loop does not know a
campaign route.

Haxirio is a young explorer who uses the Haxeforge. Princess Ceesh is a capable
engineer-princess. Haxirio first showed her how Haxe and Caxe can produce
beautiful, efficient, idiomatic C; she quickly became a collaborator, improved
the approach with him, and the two fell in love. Their affection is warm and
understated rather than the reward for a rescue. Browser is an original, ugly,
charismatic T-rex-like tyrant who wants the realm to carve repetitive and
unsafe C by hand. The joke is affectionate toward C: Browser represents
needless boilerplate and unsafe repetition, not the language or C programmers.
Ceesh remains an active character in the resolution rather than a passive
prize.

The opening prose stays concise. The exact final copy is owned by UX review,
but it should communicate this shape:

> Browser has seized Ceesh and the Forge Archive, forcing every craftsperson to
> write the old boilerplate by hand. Haxirio follows the river toward the
> castle with the Haxeforge and the better idea they discovered together:
> express intent clearly in Haxe, then let Caxe shape careful C.

### Simple authored cutscenes

Cutscenes are short CaxeFlow-authored sequences, not videos or privileged Haxe
branches. They can combine a bounded vocabulary of localized dialogue or
narration, camera markers and smooth moves, actor facing or simple movement,
fixed-tick waits or explicit player advance, fades, typed music/effect
requests, objective or world-state changes, and a level transition. The editor
shows these steps in order and previews the same stored data used by the game.

Every cutscene declares when movement and camera controls are locked, whether
the player advances each card, and whether it may be skipped or replayed.
Skipping does not merely stop the visuals: it applies the same required final
story, objective, reward, and world state exactly once, then restores the
camera and controls at a declared safe point. Normal completion, skipping,
pause/resume, and save/load therefore cannot duplicate a reward, lose a quest
fact, strand Haxirio, or leave the game in cinematic mode.

The first use is the village departure: a brief view establishes the road and
distant world, Haxirio and Ivvy approach the gate, and control returns through
the typed loading transition. Later moments can introduce Browser, reveal the
castle, and let Ceesh participate in the finale. Essential information always
has subtitles and a visible cue in both launch languages. This bounded system
is owned by `haxe_c-xge.20.3`; it must not grow into an arbitrary scripting or
timeline engine without demonstrated content pressure.

The bounded model can still create appealing in-engine mini movies. A
**camera anchor** is a named position and viewing target placed in the level.
A **shot** chooses anchors plus field of view, duration, and cut or smooth-move
behavior. A **beat** groups presentation that should happen together: for
example, move Ivvy toward a marker while the camera follows and music fades,
then wait for both movement and the authored duration before showing dialogue.
The editor presents ordered beats and a few parallel presentation lanes rather
than exposing an unrestricted animation graph.

Actors use named staging markers for position, facing, look target, and a
small registered animation state. Camera choices cover hard cuts, holds,
smooth blends, paths, follow/look-at shots, and a reduced-motion substitute.
Dialogue, subtitles, fades, music, effects, actor blocking, CaxeFlow actions,
and level transitions all use typed content references. A branch may inspect a
bounded CaxeFlow predicate or present an authored choice, but each branch must
declare where it rejoins and which persistent facts it completes.

Persistent story changes and transient presentation remain separate. The
normal path applies persistent changes at declared commit beats. The skip path
applies one validated, idempotent completion batch, which means running it
twice has the same effect as running it once, then restores controls, cursor,
camera, and audio policy. The editor previews both normal and skipped final
state, checks missing markers and impossible durations, and lets tests start,
advance, pause, skip, or observe a cutscene through ordinary player input.

### Cast and emotional roles

| Character | Game role | Personality and readability | Mechanical contract |
| --- | --- | --- | --- |
| Haxirio | player hero | curious, capable, kind; teal coat and Haxeforge silhouette | every required action is player-controlled; no fixed gendered voice is needed |
| Ivvy | Siamese-cat companion | affectionate, alert, a little mischievous; dark mask, ears, paws, and tail | follows or stays, helps within limits, never dies or becomes a fail condition |
| Ceesh | engineer-princess and collaborator | clever, active, warm, visually associated with copper and the Forge Archive | participates in the resolution and teaches or operates part of the finale |
| Fallskeeper | western clue NPC | patient and memorable beside the falls | repeats the four-glyph clue and ensures it enters the journal |
| Moss and Nia | friendly world NPCs | grounded guides rather than exposition machines | introduce exploration, building, inventory, and exchanges in small steps |
| Browser | final boss | theatrical, ugly T-rex-like tyrant; original silhouette | telegraphed deterministic phases and a non-soft-locking defeat sequence |

Ivvy is inspired by the player's real Siamese family cat, using the private
photo only as a generation reference. Repository evidence proves the photo and
its path are not copied into or distributed from this repository. The stylized
Ivvy atlas is original Caxecraft art and the manifest retains only a
non-identifying reference description.

Ivvy remains a companion rather than an automation system. The list below is the
complete design. Today the game has follow and stay, catch-up, a purr that only
shows a picture and a text, no harm, and safe waiting beside water:

- **Follow / stay:** a simple interaction controls positioning; Ivvy avoids
  the crosshair, build target, doors, and narrow traversal space.
- **Catch up safely:** local steering and last-safe-position recovery handle
  ordinary obstacles. A deterministic visual catch-up is allowed only after a
  declared distance or stuck-time limit.
- **Point and warn:** Ivvy can face, paw, or call attention to a nearby secret,
  the suit trail, or an approaching enemy, but never reveals the vault code,
  solves the bridge, completes an objective, or attacks the boss for Haxirio.
- **Retrieve and comfort:** eligible small drops may be returned within a
  bounded range. A checkpoint purr restores a modest declared amount and
  cannot be farmed outside its cooldown/state rule.
- **Water safety:** the Tideweave sequence gives Ivvy a visible bubble collar.
  Ivvy follows admitted safe underwater routes or waits and reunites safely;
  the companion cannot drown or strand progression.
- **No harm loop:** hostile targeting and damage exclude Ivvy. Hazards cause
  cover, retreat, or recovery, never death, injury spectacle, lost quest items,
  or a child-facing failure caused by the pet.

The renderer-independent companion state is closed and inspectable. The module
`caxecraft.domain.Companion` has two orders, follow and stay, and six
activities: rest, walk, give way, come into view, catch up, and purr. When a quiet
player has stood for one second, a following companion walks once to a free place
three blocks ahead and 1.5 blocks to the side, so the purr can be seen. PointSecret, Warn,
Retrieve, Swim, Cover, and Sleep remain design vocabulary. Exact variants may be
revised before implementation, but behavior must remain bounded, deterministic,
serializable, and covered by C-versus-Eval checks.

### Player systems and bounded content

| System | First complete scope | Explicit first-version limit |
| --- | --- | --- |
| Movement | first-person and collision-safe behind-player cameras; walk, step, jump, swim, collision, safe respawn | no front-facing camera, vehicles, mounts, climbing system, or physics sandbox |
| Building | pick, remove, place, selection preview, finite world bounds | no infinite terrain, automation machines, or multiplayer edits |
| Inventory | nine-slot hotbar, bounded backpack, stackable blocks/items, clear full state | no large crafting tree or arbitrary item scripting |
| Tools | Haxeforge mining, combat, and interaction forms | no durability grind or dozens of weapon tiers |
| Survival | health, bounded stamina/air where relevant, consumable recovery, checkpoints | no hunger treadmill unless playtesting proves it improves the short campaign |
| Enemies | Mossling, Ember Wisp, biome-justified additions, Browser | no unbounded spawn ecology or general pathfinding engine |
| NPCs | concise dialogue, hint, exchange, objective, and journal updates | no procedural dialogue or opaque reputation simulation |
| Powerups | Bounds Ward, Inlining Spark, Zero-Cost Charm, Cleanup Crest | effects are obvious and temporary or explicitly persisted |
| Companion | Ivvy follow/stay, help cues, retrieval, purr, underwater safety | no pet combat, death, breeding, or maintenance burden |

## Authored route

The critical route is compact enough to learn inside a much broader explorable
world. Landmarks reveal two meaningful ways to reach Browser's castle, while
optional paths branch outward and reconnect without obscuring this route:

```text
Evergrove start and house
        |
        +--> western falls --> Fallskeeper clue --> hidden suit vault
        |                                          |
        |                                  Tideweave Suit
        |                                          |
        |                                  flooded ruins/tunnel --+
        |                                                          |
        +--> Frostmere snow shelf --> Ashfall bridge puzzle --------+--> castle
                                                                        |
                                                                 Browser boss
```

The exact route order may bend spatially, but these gameplay contracts do not:

- Forest, water, underwater ruins, snow, ash, the house, bridge machinery,
  castle exterior, courtyard, and boss room are distinct readable spaces.
- The player may discover both blocked approaches before choosing one.
- The western Fallskeeper repeats a four-glyph suit-vault clue. The quest
  journal records it; progression never tests the player's memory or hearing.
- The Tideweave Suit is hidden elsewhere. It adds a bounded air reserve,
  swimming control, underwater mining, and cold-water protection. Without it,
  the submerged tunnel remains visibly unsafe but recoverable.
- The bridge route is independently completable and deliberately harder. Its
  signal/evaluation-order puzzle has reset, partial, hint, solved, and
  enemy-interruption states; it is not a guessing lock.
- Either route reaches the castle. Completing both can award a bounded secret
  or powerup but never blocks the ending.
- Checkpoints precede costly challenges, and death cannot strand quest items,
  corrupt rule state, or soft-lock the map.

The bounded combat catalog begins with Mosslings and Ember Wisps, then adds
only enemies justified by a biome or encounter. Browser has telegraphed,
deterministic phases: roar/space control, charge, tail sweep, a vulnerable
stun, and an ending that cannot leave the arena locked. Powerups use compiler-
themed names such as Bounds Ward, Inlining Spark, Zero-Cost Charm, and Cleanup
Crest, but each has an obvious game effect without requiring compiler lore.

The implemented Mossling is the small reference encounter for this rule. Its
warning, one impact tick, recovery, cancellation, sword cooldown, and bounded
square wander route depend only on fixed game ticks. Rendering may run faster
or slower without granting extra attacks. The target-neutral gameplay probe
checks those exact transitions, while the native `combat-drop` pilot waits for
one warned impact, performs three paced sword actions, and requires both the
damage-feedback color and the surviving berry drop in a presented framebuffer.

## One public authoring path

The shipped Creative defaults and Adventure are data authored with the same
editor and format available to players. Haxe source may implement reusable
game mechanics, but it must not contain a privileged copy of the campaign's
geometry, placement, dialogue, objectives, gates, or encounter graph.

### CaxeMap

`.caxemap` is a versioned, deterministic, scalar-UTF-8 text format. The first
version is deliberately line-oriented and typed rather than general JSON or a
serialized dynamic object graph. This keeps it human-diffable, permits a small
validated parser, and avoids making `Dynamic` the scenario model.

The exact version-1 grammar, bounds, canonical ordering, CaxeFlow vocabulary,
execution boundaries, recovery rules, and first review fixture are published
in the [CAXEMAP 1 reference](caxemap-1.md). The broad editor feature is split
into `haxe_c-xge.19.1` through `.19.6`, so the format/model, codec, rule engine,
native persistence, editor semantics, and child-friendly Raylib UI each have a
separate acceptance boundary.

A scenario contains:

- format version, logical asset pack, title, and bounded world dimensions;
- a typed block palette, z/y/x-ordered RLE voxel chunks, and authored fluid
  sources or initial volumes;
- stable object IDs plus author-facing tags;
- typed prefab, entity, item, NPC, spawn, checkpoint, and trigger placements;
- dialogue, journal entries, objectives, routes, and mode settings;
- CaxeFlow state declarations, rules, and reusable action sequences.

The required `asset-pack` record resolves to the checked-in schema-2 manifest
at `packs/caxecraft/base/content.json`. That data defines the current blocks,
items, actors, selected engine behavior profiles, drops, effects, and logical
presentation references. At launch, the package store reads the exact staged
JSON bytes and `RuntimeContentPack` validates every field and reference before
publishing one immutable `RuntimeContentRegistry`. CaxeMap validation, level
construction, actor planning, editor lookups, and the playable session then
read that same registry. Editing a map, pack, or UI data file does not rebuild
the executable; launch preparation revalidates and restages the changed bytes.

This is a bounded runtime package path, not yet arbitrary installed-mod
discovery or dependency activation. `assets/manifest.json` remains the separate
owner of reviewed image identity, dimensions, hashes, provenance, and packaged
bytes; content data refers to those logical visuals instead of copying their
hashes. Directory and ZIP readers prove the transport boundary, while a public
import/install command and broader package selection remain future work.

The distributable unit is a **scenario package**. CAXEMAP 1 keeps stable
language-neutral message IDs and each complete locale catalog in the same
human-diffable document:

```text
first-playable/
  map.caxemap
```

This boundary keeps Nia's dialogue, objectives, location names, encounter
feedback, and other authored prose atomically with the content that uses them.
It also avoids a second synchronization rule between a map and a same-scope
sidecar. Reusable
interface text—menus, controls, pause, settings, and generic engine errors—uses
a separate game-wide UI catalog. Gameplay code and saved state see only typed
message IDs; neither contains English/Spanish branches or translated prose.
The editor edits the map and embedded scenario catalog through one typed model
and validates that every referenced message is complete before test play or
save. Larger asset files may still sit beside the map; “one document” applies
to small structured scenario data, not images, music, or arbitrary binary data.

The canonical writer uses one ordering and escaping policy, writes no absolute
paths or timestamps, and saves to a sibling temporary file before an atomic
replace. Loading validates the complete scenario before it can replace a
known-good world. Unknown required features, malformed UTF-8, invalid runs,
duplicate IDs, unresolved references, and impossible placements fail with
actionable diagnostics.

### CaxeFlow: simplest system powerful enough

CaxeFlow is not a Build-sector clone, Minecraft command-block clone, or
embedded Luanti/Lua runtime. It borrows the useful ideas visible in modern
voxel authoring systems—events, composable predicates, ordered actions,
scoped state, reusable behavior, and developer extensions—then gives them one
small typed and deterministic model.

The fundamental rule is:

```text
WHEN <event>
IF   <predicate>       # optional, composable with all/any/not
DO   <action>
DO   <action>          # ordered
```

The complete mental model is:

```text
typed event -> optional conditions -> ordered actions -> deferred new events
```

An **event source** is a small engine adapter that reports an authoritative
fact such as “player entered this volume” or “this objective completed.” An
**action** requests one admitted engine capability. Entering an area therefore
does not imply a cutscene: the same event can open a bridge, start music, spawn
an encounter, change weather, update a quest, call a reusable sequence, start
a cutscene, or combine several compatible actions in a declared order.

The admitted first-version events cover entering/leaving a zone, interaction,
block change, item use or collection, entity defeat, signal receipt, timer
expiry, objective or fixed-tick state change, level entry, and campaign-exit
requests. Predicates cover typed flags/counters,
entity or object state, inventory, quest state, proximity, mode, and bounded
comparisons. Actions cover state updates, dialogue/journal, give/take,
spawn/despawn, door/bridge/object state, checkpoint/objective changes, effects,
fixed-tick scheduling, named sequence calls, and deferred signals.

Rules evaluate against a defined fixed-tick state. Their action list retains
source order. Cross-rule signals and scheduled work enter a deferred queue, so
there is no same-stack re-entrant cascade. Rules run by explicit priority and
then stable ID. Calls, events, scheduled actions, spawned entities, and nested
predicate depth have hard budgets. Exhausting a budget produces a visible
scenario diagnostic instead of a hang or silent truncation. Seeded choices are
explicit; unseeded randomness and wall-clock timing are not part of scenario
semantics.

#### Event sources and spatial trigger volumes

CAXEMAP 1 has axis-aligned `trigger-zone` placements, closed enter/leave event
context, and deterministic spatial delivery in the game session. The shared
event, predicate, and action registries now drive parser, validator, runtime,
trace, and card metadata. The native editor provides a compact canonical edit
path for spatial WHEN/IF/DO cards and retains the latest bounded Test Play
trace. The polished child-facing card library and live in-play overlay remain
owned by the editor stages below.

Each emitted event has a closed typed source and context. The source carries its
declared zone, object, item, block, timer, objective, variable, level, or exit
identity. Context is one of no context, actor context, or spatial actor context
with stable previous/current positions and a swept-crossing flag. It is not a
dynamic string-to-value map. Conditions and actions may read only the fields
declared for that event family, and the editor offers only compatible choices.
Adding a vehicle-entered event, for example, requires one typed Haxe adapter,
registry schema, validator/executor handling, editor copy, and focused tests; a
content file cannot install an arbitrary callback.

Spatial volumes use visible stable IDs and explicit actor filters. They define
global or per-actor once/repeat/cooldown policy, enabled state, and half-open
boundaries so a point on a shared edge belongs to only one side. Normal
movement tests the segment between fixed-tick positions so a fast actor cannot
skip a thin volume. A teleport leaves the old occupancy and enters only the
destination occupancy; it does not pretend the actor walked through every
intervening volume. Spawning inside a volume produces its first entry after
the level-ready boundary. Save data preserves occupancy, once/cooldown facts,
and pending work, so loading does not grant a second reward merely because the
player is still standing inside the same area.

When several contacts happen together, path order comes first, then stable
volume and actor IDs. Event adapters only report facts; they never mutate the
world directly. Rules still observe the stable tick view, execute admitted
actions in authored order, and defer signals or resulting state events to the
next rule boundary. Audio completion, frame count, raw keyboard keys, and
other presentation/device facts cannot be the sole authority for required
gameplay progress because a headless or muted game must behave the same.

The useful event families are deliberately broad but closed: spatial
enter/leave, interaction and item use, object or block changes, actor spawn or
defeat, health/state thresholds, dialogue or choice completion, objective and
quest changes, timers and signals, level ready/exit, and cutscene completion
markers. New families are admitted only when shipped mechanics need them.
This is an extensible registry, not a universal event bus or embedded scripting
virtual machine.

### Child-friendly visual rules

The default editor is intended to be usable by a curious seven- or eight-year-
old with basic reading ability:

1. select a zone, switch, NPC, enemy, door, or other object in the world;
2. choose **Add rule**;
3. fill large icon-backed sentence cards such as
   **When player enters this area -> say this -> open that door**;
4. pick referenced objects in the world rather than typing IDs;
5. press **Test** and see the result immediately;
6. undo safely or follow a plain-language validation message.

Templates cover a door and key, treasure hunt, NPC conversation, checkpoint,
enemy wave, bridge switch, and simple win condition. A world overlay draws
event/signal relationships and highlights broken references. Text and icons
coexist for accessibility; important state does not depend on color alone.

Trigger editing has two synchronized views. In the world view, creators place,
name, resize, filter, enable, copy, and select translucent volumes or object
event sources. The logic view turns the selection into large WHEN/IF/DO cards;
object and action references are picked from the world rather than typed. A
live event-flow overlay can show which source fired, which condition passed or
failed, which actions ran, and which follow-up event was deferred. Test play
may pause on one of those steps, but it still drives the real executor rather
than an editor-only simulation.

A cutscene appears in this editor as an ordinary available action. Selecting
it opens the focused shot-and-beat editor described above; returning to the
rule shows “start this cutscene” like any other action. Doors, weather, audio,
encounters, objectives, and level transitions follow the same pattern. This
keeps the general rule graph readable while allowing mini movies to have a
purpose-built timeline view over the same canonical scenario data.

An **Advanced** disclosure expands the same rule—not a second toy format—to
show nested predicates, typed local/map/player/quest variables, fixed-tick
delays, reusable parameterized action sequences, signals, and seeded choices.
Planned developer-defined mechanics will be ordinary typed Haxe
conditions/actions admitted through a reviewed compile-time catalog change.
The current catalog is closed and explicit; it does not yet provide a public
extension API or macro. Version 1 maps never embed arbitrary Lua, native code,
shell commands, or downloaded scripts, which keeps shared child-created content
substantially safer and keeps C emission inspectable.

An expert or agent can open **Text** and edit the exact CaxeMap/CaxeFlow source
behind those cards. Syntax coloring, registry-backed completion, world-object
lookup, formatting, inline diagnostics, and jump-to-world references make the
text view practical without creating a privileged developer language. Applying
text parses and validates a typed draft before it can replace the last playable
snapshot. Returning to visual mode must represent the complete admitted rule;
it cannot discard nested logic or replace it with an opaque “custom script”
card. Canonical formatting and comment-preservation behavior are part of the
format contract rather than editor guesswork.

The first action-catalog foundation is now executable under the pinned Eval
oracle, with a deliberately narrow scope. Each of the 19 existing `FlowAction`
constructors has one stable CAXEMAP ID, a closed ordered argument schema, a
world/presentation/control family, editor label/help message IDs, and an
explicit consumer-authority record. Parsing, canonical writing, registry
validation, and the renderer-independent editor palette query use that catalog.
Engine execution does not come from the catalog: it remains an exhaustive typed
switch, so a data file cannot install behavior. Only CaxeFlow document authoring
is enabled today. The planned cutscene, console, and CaxeTest integrations
remain denied until their individual runtime, validation, localization, and QA
owners land; the presence of their consumer names is not evidence that those
features ship. Generated-C/native registry evidence also remains blocked by
the String and Array enum-payload owners `haxe_c-2ph` and `haxe_c-45z`.

The editor itself supports bounded paint/erase/fill, selection, prefab stamps,
entity and trigger placement, dialogue/objective editing, undo/redo, validation,
save/load, and reversible Edit <-> Test Play transitions. The Adventure must
round-trip through this public path with byte and semantic parity.

The renderer-independent part of that contract is now executable: closed
commands, bounded exact undo/redo, last-playable recovery, in-memory canonical
reload, and disposable CaxeFlow test play are documented in
[Caxecraft editor semantics](caxecraft-editor.md). The native editor creates,
saves, and opens player-made levels through
[My Worlds](caxecraft-editor.md#my-worlds-the-players-own-levels).

## Music, sound, and audio authoring

Caxecraft uses a small original audio identity rather than imitating another
voxel game's melodies or effects. The first cue sheet covers menu/title,
Evergrove exploration, the falls and submerged Tideweave route, Frostmere,
Ashfall/castle tension, Browser's boss encounter, and victory. Short effects
cover UI focus/confirm/cancel, footsteps by broad material family, block
remove/place, pickup and inventory feedback, water, damage and combat,
checkpoint recovery, bridge/suit mechanisms, enemies, and Ivvy's helpful
reactions. The final list stays bounded and each cue has a stated gameplay
purpose.

MIDI is an editable composition source, not the shipped playback format.
Raylib 6.0 streams WAV, QOA, OGG, MP3, FLAC, XM, and MOD, but does not provide a
MIDI synthesizer. Caxecraft therefore keeps type-1 MIDI and a pinned composition
or synthesis recipe where useful, exports looped music to Ogg Vorbis, and uses
short lossless PCM WAV files for effects. Every source, instrument or synthesis
recipe, offline render tool/version, loop point, export setting, license, and
output hash is recorded. A clean build never calls an online music service.

Shared gameplay emits typed requests using stable content IDs; it does not
load files or own a native audio handle. CaxeFlow's shipped `PlayEffect` action
already produces a target-neutral `EffectRequested` value in deterministic
action order. That semantic step loads and plays nothing. The application's one sound
owner, `GameAudio`, receives the value after the tick. It finds the cue, limits
how often and how many sounds play, and releases every resource. Later work adds
music streams and separate music, effects, and ambience volumes.
CaxeMap asset packs will map audio IDs to logical files. Music selection,
stopping, restart, fade, and missing-asset behavior remain unadmitted until
their exact semantics are specified. Scenario rules never contain host paths.

The editor will select and preview registered cues, stop preview immediately,
author simple region music and trigger-driven effects, and validate missing or
wrong-kind IDs. Essential information always has a visible cue or optional
caption; puzzles, Ivvy hints, danger warnings, and objectives never depend on
hearing alone. Settings and captions support English and es-MX, while stored
audio identity remains language-neutral.

The first part works now (`haxe_c-bf3.1`): five original effects for placing a
block, mining a block, picking up an item, menus, and a complete objective. The
[sound section of the asset guide](../examples/caxecraft/assets/README.md#sounds)
explains how to change one. The rules are:

- **One direction.** The game announces a moment, and `GameAudio` decides if a
  sound starts. No game rule reads sound state. `npm run test:caxecraft-sound`
  plays one level with sound, muted, and without a device, and compares the
  complete traces.
- **Quiet by default.** The game starts at 50 percent. M turns sound off and on,
  except in the editor, where M is a letter. A short sign answers the key during
  play, and the Pause panel shows the state. Both use the player's language. The
  choice is not saved yet. Each cue has volume 100 in the cue sheet, so a later
  volume menu can still make the game louder.
- **Nobody hears a test.** Pilots, agent sessions, benchmarks, and builds without
  a window write `caxecraft: sound-cue=<id>` to the log and contain no audio call.
- **No device, no problem.** The game writes one line and continues in silence.
- **Never only a sound.** The cue sheet names the visible sign of each cue. A
  complete objective shows a short sign in Adventure and in Creative. A talk does
  not use up its time.
- **Only our own files.** The game compares the complete header of each file before
  Raylib gets it, because a wrong header can make Raylib write outside of its
  memory. A refused file means one log line and one silent cue.

Music, steps, damage, water, the forge, Ivvy, a volume menu, captions, and the
editor surface remain planned work under `haxe_c-bf3`. No level uses `PlayEffect`
yet. CAXEMAP carries only the effect ID, not files, buses, or native resources.

## UX, accessibility, and localization

The main menu exposes **Adventure**, **Creative**, **Editor**, **Settings**,
and **Quit** without hiding the editor behind a developer flag. The first-run
flow asks for language before story text and then teaches only movement, look,
interaction, and pause. Other mechanics arrive in context. Keyboard/mouse and
controller actions use the same semantic input names so prompts can switch
without changing gameplay state.

Every modal or overlay has a clear close/continue action, focus order, pause
behavior, and controller equivalent. Story and dialogue never auto-advance;
the opening is immediately skippable and replayable. Objectives appear in a
compact journal, the latest important clue remains recoverable, and puzzle
hints never depend only on color, sound, memory, or English wordplay. Crosshair,
selection outline, damage, low air, interaction, and focus state each have a
shape or motion cue in addition to color.

English (`en`) and Mexican Spanish (`es-MX`) are equal launch languages for
all built-in content:

- menu, settings, controls, pause, save/load, errors, credits, and help;
- Adventure story, dialogue, objectives, journal, item/powerup descriptions,
  boss feedback, and Ivvy prompts/status;
- Creative options and all editor/CaxeFlow cards, templates, validation, and
  the five-minute first-map tutorial.

Player-visible text uses stable typed message IDs and whole localized
templates with typed named placeholders. Gameplay rules, object IDs, tags,
saves, and trigger identity stay language-neutral. Required text is never
baked into bitmap art. The font path must cover scalar-UTF-8 Spanish glyphs,
including `á é í ó ú ü ñ Ñ ¿ ¡`, at every admitted UI scale. Layout snapshots
exercise both languages, long strings, wrapping, input prompts, and small and
large viewports. A native Spanish speaker and a child-oriented usability pass
review the final copy before showcase closure.

The current first playable establishes this ownership boundary before native
catalog loading exists. [`examples/caxecraft/locales/ui.json`](../examples/caxecraft/locales/ui.json)
owns reusable interface copy, while
[`examples/caxecraft/scenarios/first-playable/map.caxemap`](../examples/caxecraft/scenarios/first-playable/map.caxemap)
owns Nia, Mossling, and Adventure prose together with scenario structure. A
deterministic build step validates both sources and emits a small typed lookup
catalog. Eval returns ordinary Haxe `String`; C returns only a `c.CString`
selected from embedded-NUL-free literals with static lifetime. Rendering remains
in the application/UI layer. The UI JSON and
complete CaxeMap are also packaged beside the executable. This build-time
catalog is an explicit bridge: native String/Bytes/filesystem support will let
the game load the already-shared CaxeMap model directly. It must not become a
permanent alternate content path.

## Saves, recovery, and user content

Creative worlds, Adventure progress, editor drafts, and exported scenarios are
distinct typed records with explicit versions. A save records stable IDs and
state, never translated display strings, absolute paths, wall-clock-derived
ordering, or raw process data. The game validates a complete load before it
replaces live state and writes through a temporary sibling plus atomic replace
where the platform supports it.

Adventure saves preserve the active checkpoint, objectives, journal clues,
route/puzzle state, inventory, equipped suit, Ivvy state, and boss progression
needed for exact recovery. Quest-critical items cannot be dropped, consumed by
Ivvy, lost on death, or duplicated across a retry. Editor test play operates on
a reversible snapshot: stopping the test returns to the draft unless the user
explicitly imports a supported change.

The storage roles are deliberately separate:

- An authored `.caxemap` contains the designed finite world, placements,
  dialogue, objectives, and CaxeFlow rules. The editor saves this format.
- A live game save refers to its source map and stores only the complete typed
  state needed to resume play, including changed blocks, player state,
  inventory, objects and characters, objectives, variables, timers, and the
  deterministic choice state.
- Editor test play uses a temporary in-memory snapshot. It does not silently
  turn play-time changes into edits.

The target-neutral map codec exists, but native map-file writes remain owned by
`haxe_c-xge.19.4`. The live world/save-game model and codec are owned by
`haxe_c-4my`; they are not implemented yet. The save format's public filename
extension will be chosen with that codec rather than guessed in advance.

User scenarios are local, finite, data-only `.caxemap` files in version 1.
Sharing a map does not grant shell, native-code, arbitrary Lua, network, or
filesystem authority. Loading still treats authored text and references as
untrusted input and reports bounded, localized diagnostics.

## Why Haxe is the reusable layer

The informal pitch is that Haxe feels like a "superpowered TypeScript": its
syntax and static types are approachable to many TypeScript developers, while
abstracts, exhaustive algebraic data types, macros, conditional compilation,
multiple established targets, and compiler extensibility can shape very
different outputs. Caxecraft should make that advantage concrete without
turning the slogan into a false claim that every target works automatically.

The source itself is part of that proof. A TypeScript developer should be able
to open the game and recognize modules, records, arrays, functions, and familiar
control flow, then see Haxe add useful nominal abstracts, closed enums, and
exhaustive pattern matching where they prevent mistakes. Prefer small cohesive
readers and domain operations over framework-style boilerplate, numeric type
tags, giant controllers, or C-shaped procedural code. Target-specific storage,
ownership, and ABI details belong behind narrow typed adapters with a plain-
language reason. This standard applies to tools and codecs as well as gameplay;
passing Eval or generating C is not enough if the Haxe is unpleasant to learn
from.

Shared Haxe owns gameplay, CaxeMap/CaxeFlow, quests, editor semantics, and
deterministic traces. Narrow adapters own:

- storage and allocation representation;
- filesystem and user-content locations;
- fixed clock and input collection;
- rendering, audio, and window lifecycle;
- native resources, build, and packaging.

The authoritative first implementation is C plus raylib. A JavaScript/browser,
WebAssembly, Rust, or Go experiment may reuse most typed source and tests while
replacing those adapters. WebAssembly might come through a C toolchain or a
different Haxe backend; that is an experiment, not a current platform claim.
No universal Reflaxe IR or lowest-common-denominator renderer is required.
Observable Haxe behavior and differential traces are the shared contract.

The explicit boundaries, closed variants, limited target conditionals, typed
scenario schema, and semantic tests should also reduce the surface that a human
or an LLM must understand during a port. A capable LLM may translate a small
adapter and repair target-specific edges with fewer tokens than a from-scratch
rewrite; a smaller model or manual porter should benefit from the same local
structure. This remains a hypothesis until measured. A later port study records
changed lines, adapter size, reused source/tests, model and token usage when an
LLM is used, human review time, target-specific defects, runtime/code size, and
semantic trace parity. Do not publish "fewer tokens" or "easy portability" as
a result before that evidence exists.

The narrower `#if c` representation seam and longer cross-target sequence are
specified in [the deterministic domain design](caxecraft-domain.md).

## Visual assets and Haxe identity

The checked-in first art pack lives under `examples/caxecraft/assets/`. Its
machine-readable inventory, grid coordinates, hashes, source/generation IDs,
processing history, and license notes live in that directory. The pack covers:

- base and Adventure terrain materials;
- inventory, suit, powerup, quest, and puzzle icons;
- two friendly NPCs, two ordinary enemies, Haxirio, Ceesh, Browser, and Ivvy;
- HUD and cutscene-editor states, the C/Haxe-aware engineering wordmark, and
  title panorama.

These are original Caxecraft primary source assets. They deliberately avoid
existing game marks and characters, and the current pack contains no official
Haxe logo binary. The exact selected PNGs are pinned and offline; online image
generation is never a clean-build dependency. The registered validator checks
their hashes, semantic atlas order, complete file inventory, and minimal PNG
metadata. The title panorama, wordmark, HUD, item atlases, and Adventure
character atlas are now packaged as exact verified primary bytes. Explicit
texture owners release these files before the graphics device closes. However,
the game has native title and hotbar screenshots, but not pinned
software-render goldens. Before `haxe_c-xge.15` closes, any derived runtime
assets need a deterministic conversion pipeline, and the complete visual pass
still needs filtering/lifetime review, software-render goldens, real-renderer
screenshots, Git/LFS growth policy, and human visual review. The Haxeforge
atlas is intentionally deferred until its original asymmetric design passes
the same review.

### Visual reference board

These pinned design sources establish the intended warmth, palette, silhouettes,
and C/Haxe identity. They are not renderer screenshots.

![Caxecraft title panorama showing the valley, river, village, and distant castle](../examples/caxecraft/assets/showcase/title-panorama.png)

![Caxecraft engineering wordmark with a cyan circuit C and orange diagonal X](../examples/caxecraft/assets/branding/caxecraft-wordmark.png)

![Adventure character atlas for Haxirio, Ceesh, and Browser](../examples/caxecraft/assets/atlases/adventure-characters.png)

![Ivvy companion atlas with follow, help, water-safe, rest, and celebration poses](../examples/caxecraft/assets/atlases/ivvy.png)

![Cutscene-editor atlas with camera, actor, dialogue, audio, branch, and skip controls](../examples/caxecraft/assets/atlases/cutscene-editor.png)

## QA and compiler value

Every layer contributes executable compiler evidence:

- fixed-step terrain, physics, inventory, AI, combat, quests, boss phases, and
  CaxeFlow use closed types and large structured control flow;
- CaxeMap exercises scalar UTF-8, bounded parsing, collections, filesystem I/O,
  deterministic serialization, validation, and failure cleanup;
- editor and HUD exercise direct raylib calls, resource ownership, input,
  clipping, responsive layout, and stateful UI without a hidden engine;
- split generated C snapshots should mirror Haxe modules and retain structured,
  readable control flow rather than a literal label/goto dump;
- Eval and generated C compare exact semantic traces independent of pixels;
- the pinned software renderer owns exact screenshot goldens, while real GPU
  runs provide reviewed screenshots without pretending cross-GPU bytes match;
- GCC/Clang, O0/O2, sanitizers, deterministic rebuilds, scenario round-trips,
  malformed inputs, resource cleanup, frame/update time, draw calls,
  allocations, generated size, binary size, and selected `hxrt` features are
  explicit gates.

### Code-quality flywheel

Caxecraft is allowed to expose compiler limitations; it is not allowed to hide
them. Application and editor code use small cohesive modules, closed enums and
records, exhaustive switches, explicit bounds and ownership, fixed-step state,
and renderer-independent semantic tests. Target-specific code is isolated in
narrow platform adapters. Repeated `#if c` branches, dynamic bags, raw C,
string-built foreign calls, unchecked casts, or game-specific compiler name
checks are architecture failures, not acceptable showcase shortcuts.

The accepted staged runtime design is documented in
[Caxecraft runtime architecture](caxecraft-architecture.md). It keeps the
existing deterministic functional mechanics, adds a stateful application and
session shell, composes shared character capabilities once, binds human, AI,
cutscene, and test controllers to the same intent and mechanic paths,
constructs generic actors from content, communicates cross-system effects
through typed events and commands, and keeps presentation read-only. A weapon,
life rule, water response, inventory operation, or status effect is shared by
every eligible character role; authored profiles decide who has or modifies
that capability. The action descriptor connects that same Haxe mechanic to
CaxeFlow, the visual/text editor, cutscenes, console commands, and CaxeTest with
explicit authority per consumer. `haxe_c-xge.20.4.2` owns this active migration;
this is not a claim that the current `Main.hx` already has that shape.

Ordinary typed Haxe is the default implementation tool. A compile-time macro
may later derive repeated registry/schema/editor/console/test descriptors from
one typed capability declaration, but only after the explicit form demonstrates
real duplication. It cannot inject a second copy of gameplay behavior into
player and NPC types, hide simulation order, add runtime reflection, or make
authored content executable. The macro-admission and mixin rules are defined in
the runtime architecture record and owned by `haxe_c-xge.19.9` for the shared
action catalog.

When the game finds a compiler gap:

1. reduce it to the smallest ordinary-Haxe reproducer;
2. create or update a general compiler/runtime/stdlib owner;
3. add a focused semantic, generated-shape, negative, or native fixture there;
4. implement the general fix with no Caxecraft-specific branch;
5. retain the game path as end-to-end regression evidence;
6. inspect the generated C for structure, names, runtime selection, warnings,
   allocations, and performance before calling the result showcase-quality.

The generated C goal is stronger than native compilation: split mode should
make source ownership recognizable, control flow should use structured C where
semantics allow it, temporary names should be concise and stable, and the
result should be usable by a C programmer as a maintained handoff. Unity mode
remains available for embedding, debugging, or distribution needs. The current
domain corpus now has structured reducible control flow, source-shaped ordinary
names, conservative temporary coalescing, exact split/package/unity snapshots,
and a [schema-validated maintainability
report](generated-c-maintainability.md).
Those fixed-corpus gates prevent silent regression, but declaration cleanup and
broad arbitrary-program handoff evidence remain separate; this slice alone is
not a universal C-programmer handoff claim.

The implementation sequence is the completed first feasibility slice and
RaylibHx core, followed by visual integration, inventory/entities, CaxeMap plus
editor/CaxeFlow, authored Adventure, measured rendering, and finally
public-showcase evidence. Art and design can develop earlier, but no
documentation may collapse the first slice into "finished" or
"showcase-ready."

## Second phase: local two-player creation

Local two-player split screen is intentionally scheduled after the complete
single-player showcase milestone. It must not delay the first honest Creative,
Adventure, editor, localization, and compiler-QA release. The durable owner is
`haxe_c-xge.28`.

That phase should open a general creation space instead of bolting one co-op
campaign onto the game. CaxeMap and CaxeFlow will gain the smallest closed
concepts needed to address a player or team, share or separate state, assign
spawn/checkpoint groups, and express cooperative, race, and versus completion
rules. Creators should then be able to make asymmetric puzzle adventures in
the spirit of two-person co-op games, races, or small arenas without editing
Haxe source or embedding an unrestricted scripting language. Existing
single-player maps must keep working unchanged.

Controllers are part of the product contract, not an optional polish pass.
The two-player phase includes clear device assignment, two common gamepads,
documented keyboard fallback, hot-plug/reconnect behavior, pause/focus rules,
and English/Spanish prompts. Both viewports render one deterministic world
simulation, while headless tests cover input ordering plus shared and
per-player state. Online multiplayer is separate research: split screen does
not silently commit the format to networking, rollback, or matchmaking.

## Definition of the first showcase release

The first showcase release is reached only when all of the following are true:

- a clean checkout can build and launch the pinned raylib application through
  the documented developer command on every platform explicitly claimed;
- Adventure has a complete start, both route solutions, boss, resolution,
  saves/retries, bilingual copy, and Ivvy behavior with no known soft lock;
- Creative and the editor can create, validate, save, reload, and test a small
  scenario, and the shipped content round-trips through the same path;
- input, focus, pause, resize, controller, child-readable Spanish/English UI,
  and accessibility states have recorded human review;
- generated C snapshots, semantic traces, native e2e, real-raylib integration,
  deterministic software-render goldens, strict GCC/Clang, sanitizers,
  packaging, and resource cleanup all pass;
- frame/update time, draw calls, allocations, runtime features, generated C
  size, binary size, and representative hand-written-C comparisons are
  measured and reported without unsupported marketing claims;
- every bitmap/font/native dependency has offline bytes, hashes, provenance,
  license/brand handling, and an explicit runtime lifetime.

Until then, individual assets, deterministic domain traces, the current
feasibility executable, or compiler fixtures are evidence for their bounded
slices only—not evidence that the complete designed game is finished.
