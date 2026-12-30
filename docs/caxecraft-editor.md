# Caxecraft editor semantics

Status: the renderer-independent command, history, validation, save, and
test-play layer is implemented under `haxe_c-xge.19.5` and
`haxe_c-xge.19.6.3.12`. The native Raylib/Raygui screen opens the same CAXEMAP
bytes as the active game generation. Build shows the map's visible height
surface with the terrain renderer and atlases from ordinary play. It also shows
a grid at the selected layer. Plan shows the exact cells and objects that cross
that layer. The screen shows the CaxeFlow rule count and each object's stable
ID. Build uses validated pack art for NPCs, entities, items, and stateful
objects. Player starts and checkpoints use clear editor markers.

The editor core provides revision-checked changes, bounded command groups, and
copy-owned observations. Its World Name field commits literal titles through
the same command and history boundary. Tab and Shift-Tab move through one
device-neutral focus order. Enter or Space activates the focused control. A
high-contrast ring shows the next target.

The Text control in the More panel, or `T`, opens the complete canonical CAXEMAP document. Source
edits stay separate until Apply + Format or Close succeeds. Text with a mistake
stays open and cannot replace the visual draft or its last playable snapshot.

The native screen can select and edit each horizontal voxel layer. The minus
and plus controls change only presentation state; they do not create history,
mark the package dirty, or alter Test Play. It moves and rotates selected
objects and edits the world environment through typed commands. Its Test Play
button starts a fresh ordinary game level from the editor's in-memory CAXEMAP
bytes. The editor keeps the draft, camera, selection, tools, panels, history,
and recovery state.

Save and Ctrl/Cmd+S write the world to the player's own folder, described in
[My Worlds](#my-worlds-the-players-own-levels). Save and the visual controls use
one `EditorSession`, so they cannot drift into separate drafts. A failed save
keeps the draft, the history, and the last good file so the creator can retry. The current
visual CaxeFlow slice edits canonical rules; more kinds of cards for a new rule and the
cutscene editor remain separate work. A local JSON Lines process can also open, inspect,
edit, validate, and save one verified package level.

## My Worlds: the player's own levels

The title's third choice opens **My Worlds**. A child can make a level with one
more press:

```text
title -> My Worlds -> + New World -> editor -> Test Play -> editor -> Save
              ^                                                         |
              +------------------- Back: the world is in the list <-----+
```

The list has three kinds of rows. **New World** is first and already selected.
Saved worlds follow, each with its number, because two worlds may have the same
name. The last row starts a copy of the shipped Evergrove level. Mouse,
keyboard, and controller all reach every row.

New World starts from `scenarios/starters/meadow.caxemap`, a small flat level
with a tree, loose blocks, and berries. It is ordinary CAXEMAP data, so its
shape can change without a rebuild. The new world can be played at once.

A world exists only in the editor until its first Save. Leaving with unsaved
work asks **Keep building**, **Save and leave**, or **Leave without saving**.
Closing the window asks the same question, and also stops Test Play first. The
letter Q does not close the game in My Worlds, the editor, or Test Play.

Mistakes in the child's own level do not close the game either. A broken rule
shows a message in Test Play, and the editor then names that rule. If the engine
finds a level state that it cannot continue, Test Play stops and returns to the
draft. The same fault in a campaign level still closes the game.

**The folder.** Each world is one file, `world-001.caxemap` to
`world-099.caxemap`, in one ordinary content package outside the game's own
files. The names come from numbers, never from the title, so any title is safe.
`play.py` selects the folder and writes its path to `caxecraft-user-folder.txt`
beside the executable. `--user-folder PATH` selects another folder. Pilots and
agent sessions use an empty isolated folder, so they cannot change real worlds.

**What Save guarantees.** `CreatorWorldStore` writes the new bytes beside the old
file, reads them back, and then renames them over the old file. Before the
rename, a failure leaves the old world as it was. No path from this screen writes
to a shipped level.

Save first reads the draft with the same parser that opens a world. If a name or
rule could not be read again, Save refuses, the old file stays, and the message
advises Undo. The editor also refuses such names when they are typed.

If another window changed the same world, or took the same new number, Save uses
the next free number, keeps both, and shows the new number. If the player's folder
was moved or deleted, Save says "not saved" and the draft stays open. Each Save
looks for the folder again, so it works when the folder is back.

Open text fields belong to the Save. If a typed name is refused, nothing is
saved, the typed name stays in its field, and the message names that field. If
the name has an accent or another letter that a level cannot store, the message also
lists the allowed letters. When the card of the thing was closed, it opens again to show the field.

Selecting another object also applies a typed name first. A refused name keeps
the old object selected, so the creator can repair the name. If the field
disappears, for example when the card closes, the typed name is applied. A
refused name keeps its field visible. Undo and Redo also apply a name that is still
being typed. The name is then a step of its own, so Redo can bring it back. While a
name is refused, Undo and Redo do nothing, so the typed text stays. Escape drops it.

Closing the Text workspace applies its changes. If they contain a mistake, the
workspace stays open. The creator then repairs the marked line, or presses Reset
from Visual to discard the text. Reset asks first, because Undo cannot bring the
text back. So text never waits behind a closed panel,
where a later change of the world would make it impossible to apply. The window
can close while such text is open. Save and Leave then saves the rest of the
world, stays in the editor, and says that the text is not saved.

The world files are the authority, and the package manifest is derived from them.
A damaged manifest is moved to `caxecraft.package.damaged.json` and written
again. More damaged ones get the names `caxecraft.package.damaged-2.json` and so
on, so none replaces another. A damaged world stays in the list as "needs repair", and its file is not
changed. The list cannot yet delete, reorder, or share worlds.

## What this layer owns

The editor core answers “what does this edit mean?” without knowing how a
button, mouse drag, controller focus ring, or voxel highlight is drawn. Both the
headless test and the current first Raylib viewport use the same public
operations:

```text
Scenario -> EditorSession -> closed EditorCommand -> updated draft
                         \-> validate -> last playable snapshot
                         \-> local test -> disposable CaxeFlow simulation
                         \-> native Test Play bytes -> ordinary game runtime
```

An `EditorCommand` is a closed Haxe enum. Closed means the possible edit kinds
are listed in the type rather than encoded as strings. Haxe can therefore make
callers handle new command kinds intentionally. The first command set covers:

- the authored scenario title, with a stable changed-title identity;
- bounded world resize, palette entries, fluid sources, and initial fluid
  volumes;
- single-voxel and bounded multi-voxel paint/erase plus selection fill;
- bounded selection and clear-selection;
- typed prefab stamps and general object placements;
- dialogue, objective, and CaxeFlow rule replacement/removal; and
- explicit recovery to the last validated playable scenario.

The command model deliberately contains no Raylib event, C pointer, file path,
raw target text, or `Dynamic` payload. The native screen translates pointer and
Raygui tool input into these commands. `PaintVoxels` and `EraseVoxels` commit
one bounded drag as one edit, rather than creating history on every rendered
frame.

## One command boundary for humans and automation

The visual editor primarily serves human and child creators. It must make
terrain, objects, triggers, flow links, cutscenes, and transitions visible and
selectable. Agents can edit the canonical Caxe files directly.

The visual editor and an optional automation client must not have different
rules for changing a map. Both use `EditorSession.mutate`, which combines an
operation with the draft revision its caller inspected:

```text
query state -> revision 12
                  |
                  v
mutate(base 12, commands [place house, place trigger, connect rule])
                  |
          +-------+--------+
          | all succeed    | any command fails
          v                v
   revision 13       revision remains 12
   one undo entry    no draft/history change
```

A **revision** is a non-negative counter for committed draft changes. A caller
includes its last observed revision with a mutation. If the editor is already
at a newer revision, it returns `RevisionConflict` before applying anything.
This prevents an agent, delayed UI gesture, or second editor view from
overwriting work created after it last read the draft. Successful single edits,
transactions, undo, and redo each advance the counter once. Rejected and
semantically unchanged work does not.

An **atomic transaction** means a group of typed `EditorCommand` values becomes
visible all at once or not at all. `EditorSession` applies each command to a
private deep scenario image, passes every intermediate result through the
ordinary reducer and canonical CAXEMAP snapshot boundary, and publishes one
history entry only after the complete group succeeds. A later failing command
therefore cannot leave an earlier terrain, object, or rule edit behind.
Transactions are limited to 128 commands by default and can never exceed 256;
the limit bounds one request's CPU, memory, and history work.

`EditorSession.query` is the matching read-only side. Its closed `EditorQuery`
values return small session state, a deep typed draft, copied canonical bytes,
or a deterministic campaign tree. The tree is a flat list with explicit typed
parent references: a toolbar can draw it hierarchically without receiving
nested mutable arrays, and each palette, chunk, fluid, object, story record,
flow record, locale, message, and extension retains its real semantic ID.
`InspectNode` returns one compact row by that typed ID, while
`InspectValidation` returns fresh playable bytes or source-linked diagnostics
without updating the session's last-known-playable recovery snapshot. Every
observation carries the revision it describes. Returned arrays, diagnostics,
and bytes belong to the caller, so changing them cannot change the live editor.

An applied mutation also returns a typed `EditorChangeId` list. For example,
two replacements of the same object in one transaction report that object once
in first-command order. The exact list is stored with the history entry, so
undo and redo can identify the restored object set without asking a UI or
automation adapter to compare two complete maps. Whole-document recovery says
`ChangedDocument` explicitly because pretending to know a narrower change
would be misleading. The native 3D screen sends voxel edits, undo, and redo
through this revision-aware path.

The local JSON Lines adapter now uses this implemented boundary. It opens one
verified package level and returns one JSON response for each input line. It
supports state, terrain-surface, and single-column queries. It also supports
bounded paint, erase, undo, redo, validation, save, and quit commands.

The save command uses the same content-refresh planner as normal content work.
It validates the complete draft before it replaces the map and its receipts as
one group. A stale revision or invalid draft leaves all package files unchanged.

Run this command from the repository root:

```sh
npm run caxecraft:editor -- \
  --level scenarios/first-adventure/frostmere.caxemap
```

The process first writes a `ready` response. Then send one request per line:

```json
{"schemaVersion":1,"requestId":1,"command":"column","x":54,"z":23}
{"schemaVersion":1,"requestId":2,"command":"erase","baseRevision":0,"points":[{"x":54,"y":5,"z":23}]}
{"schemaVersion":1,"requestId":3,"command":"validate"}
{"schemaVersion":1,"requestId":4,"command":"save","baseRevision":1}
{"schemaVersion":1,"requestId":5,"command":"quit"}
```

This process is local and uses standard input and standard output. It opens no
network port. A later MCP adapter can translate tools into the same protocol.
It must not add a private mutation path or unrestricted host access. Issue
`haxe_c-xge.19.6.3` owns the broader visual authoring surface. The adapter is a
lower-priority convenience because direct file editing remains supported.

## First 3D visual viewport

The first 3D slice lets a creator see depth, fly around the finite voxel world,
and use Select, Paint, Erase, or Fill without creating a second editable copy
of the map.

```text
current CAXEMAP draft
    |
    | accepted edit / undo / redo / open another world
    v
cached read-only voxel volume
    |
    +-- playable shape -> fixed-layout presentation copy -> TerrainRenderer
    +-- custom shape -> compact surface fallback
    +-- camera ray -> visible voxel or empty floor cell
                         |
                         v
                 EditorCommand -> EditorSession.mutate
```

A **projection** means a read-only shape prepared for presentation.
`EditorWorldViewport.projectWorld` decodes the complete finite draft into one
volume ordered as `(z * height + y) * width + x`.
`CaxecraftEditorScreen` caches that projection. For a playable world shape, it
also resolves palette codes into the fixed byte order used by gameplay. Build
passes this read-only copy to the ordinary `TerrainRenderer`. This gives Build
the same textured terrain while the CAXEMAP draft remains the only editable
world.

The projection also contains a compact height surface. This surface is a
fallback for custom-size or incomplete drafts that gameplay cannot represent.
Exact voxel cells remain available for picking and edits in both paths. Plan
reads one exact horizontal slice, so a creator can inspect hidden cells.

A normal displayed frame reads both caches. It does not serialize the CAXEMAP
draft or allocate a replacement volume. New World and broad terrain changes
rebuild the caches from the session's new draft. A one-voxel paint, erase,
undo, or redo patches that cell in the 3D cache and in the selected Plan layer.
It does not copy every object, rebuild Flow links, or scan the complete Plan
layer. If a cache is missing or inconsistent, the editor uses the complete
rebuild path.

Moving the pointer between cells also reads this cache. The screen translates
the selected tool into a possible command, but it does not serialize the map or
run a complete transaction for each new hover cell. A green placement ghost
means that the visible gesture has its required local inputs. The click remains
authoritative: `EditorSession.mutate` checks the revision, reducer, canonical
format, and history budget before it changes the draft. If one of those checks
rejects the command, the draft remains unchanged and the editor shows the
invalid state.

Each private editor image records whether its complete chunk layout passed the
editor decoder. A one-voxel edit on a trusted layout splits or merges runs only
in the owning chunk. It keeps every other chunk owner and does not expand the
complete world into a temporary cell array. Repair-mode drafts without that
evidence still use the complete decoder and fail closed on gaps, overlaps, or
invalid runs.

Voxel edits retain no caller-owned records. The session can therefore write
canonical bytes and record history without parsing those bytes again on the
click path. Validate, Save, and Test Play reconstruct exact source coordinates
from the canonical bytes before they report diagnostics. Commands for
placement deep-copy each retained record and tag array. These commands also
defer the parse. Other structured commands keep the complete write-and-parse
boundary.

The interaction hierarchy puts direct in-world editing first. Creators can
point at textured terrain, place or remove cells and objects, and see the result
immediately. Authored NPCs, enemies, items, and mechanisms use the same
validated atlas cells as ordinary play. Exact selection bounds appear when an
object is selected or targeted.

Things opens a searchable list. Click the Things button, press `4`, or press `B`
from either editor view. The
browser lists every admitted terrain material, item, character, enemy, and
editor mechanism. Its rows come from the validated content pack; translated
names and help come from the UI catalog.
Choosing terrain selects the Blocks tool and adds a normal undoable map-palette
entry only when the map does not have that material. The row of blocks above the
workbench does the same with one click. Choosing another row selects the ordinary
object-placement tool. Either choice closes the list and returns to the world. It
does not place anything by itself; the next click in the world does.

Choose an enemy by name to place one. A wave marked **×3** places three
enemies and a trigger. They appear during play when the player enters the
trigger. One Undo removes the whole wave, including its rules.

A new character brings its own words, so it works in a level that has none yet. It
says one first sentence in the language of the editor. The character, its words,
and the rule that opens them are placed in one step, so one Undo takes all three.
Duplicate gives the copy its own words too, in every language of the level. The
copy always speaks: it does not take a condition or other rules of the first
character along. New words for one character never change another one. Delete
takes the words and the rule along, but only when nothing else uses them. When two
characters share their words, Delete takes only the rule of the deleted one,
because it cannot run without its character. When something still names the
deleted character, Ivvy says it.

**Known limit:** the editor has no field for these words yet; Text can change them.
`haxe_c-xge.19.6.13` owns the field. When the words of a copy were translated, Delete
leaves their texts in the level. They do nothing there.

The Text control in the More panel opens advanced source authoring over the same scenario. Press
`T` from Build or Plan to open or close it. Select a numbered row, edit its
complete line, then use Apply + Format to publish valid source as one undoable
document change. Add Line and Delete Line change only the isolated source
draft. Reset from Visual discards those source-only edits. Close
applies valid text too, and does not close while the text has a mistake.

Complete replaces only the final bare token on the selected line. Event,
condition, and action words come from the same typed registries used by the
parser, cards, validator, and runtime. Compatible IDs come from the current
typed scenario and validated content registry. The helper never invents a
second syntax catalog. With keyboard or controller navigation, Right applies
the first matching completion. Left selects the first world object named by
the line and returns to the 3D view. Quoted text and comments are not treated
as object references.

Apply runs the public UTF-8 decoder, lexer, parser, semantic validator, and
canonical writer. A source-located diagnostic selects the first failing line.
Malformed, incomplete, oversized, or semantically invalid source stays
in Text and leaves the visual model, history, selection, and Test Play snapshot
unchanged. A successful Apply refreshes every visual view from the one typed
scenario. Syntax colors distinguish structural records, flow events,
conditions, and actions. Completion can leave a line incomplete because the
creator must still fill its typed arguments. Such text remains an isolated
draft until the ordinary Apply validation succeeds.

Plan is an advanced tool for hidden layers, trigger volumes, logic links, large
selections, and fast navigation. It is not the default authoring experience.
Build shows trigger bounds when the trigger tool is active or the creator
targets that trigger. Plan keeps these volumes visible for precise work. Issue
`haxe_c-xge.19.6.3` owns the remaining navigation and authoring work.

History assigns a small state identity to each accepted edit, undo, and redo.
Save records that identity only after publication succeeds, so a normal frame
does not serialize the draft to decide whether it is dirty. The CAXEMAP lexer
also splits the decoded document once before it tokenizes short lines. This
avoids repeatedly scanning the full UTF-8 document from its beginning during
an interaction.

Raylib turns one screen pixel into a **ray**: a starting point and direction in
the 3D world. `EditorWorldViewport.pickWorld` enters the finite map once. It
then visits only the voxel cells crossed by that ray. Map size no longer
controls hover-picking cost.

The picker returns the nearest solid cell. If it finds no solid cell, it checks
the floor of the current edit layer. This path lets a creator paint an empty
cell. The selected tool converts the typed `VoxelPoint` into the same
`EditorCommand` that history uses. An invalid pick changes nothing.

## The editor screen

The screen shows the world above a wooden workbench. A child of about eight
years should be able to read and use each part. The approved drawing below is
the design; the real screen follows it, with small differences.

![Approved drawing: the world above a workbench with four large tools](images/caxecraft-editor-build-1280-en.jpg)

- The top row holds **Worlds**, **Save**, the name of the world, **?** for help, and **Play**.
- The workbench holds **Undo**, **Redo**, the four tools **Hand**, **Blocks**,
  **Dig**, and **Things**, and **More**.
- With Blocks, a row shows all blocks and the name of the chosen one.
  The field `editorOrder` of each block in the content pack gives its place, and
  the first block is chosen in a new world. Worlds name their blocks by ID, so a
  new order never changes a saved world.
- A light box with dark edges shows where the new block goes, and with Dig it
  shows the block that goes away.
- In Build, choose a thing and click the top of a block to put it on the surface.
  Its **Change** tab opens. Use **Y+** to raise it one cell or **Y−** to lower
  it. To move it again later, choose **Hand** and click the thing.
- Ivvy says in one sentence what the next click does, or what went wrong.
- **More** holds everything else: the sky, the camera, Build and Plan, the
  layers, the list of the world, More Details, checkpoint and trigger, Text, and
  the advanced rules.
- In **Environment**, the colored square previews the sky. Click the left or
  right answer to switch a setting off or on. A yellow button with a line under
  it shows the current choice. Use **−** and **+** to change a number. The
  outline shows which row the keyboard controls. **Done** returns to the world.

`EditorLayout` computes all places from the window size. The drawing code, the
pointer, and the tests read the same rectangles, so they cannot disagree. The
editor probe checks 800x450, 1280x720, and three planned touch sizes. On the main
screen, the controls, the row of blocks, Ivvy, her sentence, and the plate at the
right side do not overlap. No control is too small, and each one has one place.

### The plate at the right side: one page at a time

The plate shows either the list of the world, or the card of one thing, or the place
of chosen blocks. Each page has the whole plate, so its rows also fit at 800x450. The
plate belongs to the Hand: Blocks, Dig, and Things close it, and the row of blocks
gets the place. `EditorPlate` decides the page and computes its rows.

- **The list** shows the names of all things, 8 at a time at 800x450 and 14 at
  1280x720. The buttons `<` and `>` show the other names and go around. The mouse
  wheel does the same, but it stops at both ends and turns one part at a time. The list
  opens at the chosen thing. A click on a name opens the card of that thing. When a
  rule waits for a thing, the click answers the rule instead.
- **Names.** The card, the list, and Ivvy show a name to read and not the ID: `garden-wheel`
  is "Garden wheel", and `editor.nia.n2` is "Nia 2". When two things would read alike, the
  second one gets the next free number. Only the Text workspace shows IDs. The field on the
  card still renames the thing itself: the typed name becomes its new ID, and every rule and
  talk that names the thing follows in the same step of Undo. Spaces become dashes, large
  letters become small, and a number stands at the end. A child can also type an ID.
  A level file can hold a name that is too long for the field. The field is then empty,
  the card shows the first letters, and the name stays until somebody types a new one.
  **Known limits:** the rule cards do not count things that read alike, so there two of them
  can have the same name. The names come from IDs, so they are not translated.
- **The card** has the name of the thing and its sides. **Change** holds the place,
  moves, turns, the size of a trigger, copy, and delete. **Rules** holds every rule
  that names the thing. When the rules need more room than the card has, `<` and `>`
  show the others. Each row is in exactly one part, and the head of a rule never
  stands alone at the end of a part. A new connection shows its rule at once.
- **Say** is a third side of the card, only for a character. It shows one sentence at a
  time; `<`, `>`, and the mouse wheel show the others. The field takes the letters, and
  the whole sentence stands below it. **Add** puts a new sentence after the shown one
  and opens its field. **Remove** takes the shown one away; the last one stays.
- **X** and Escape close the page. A card from the list goes back to the list. In
  Plan, which always shows the card of a chosen thing, they also end the choice.
  While a rule waits for a thing, they only end this waiting, as every other tool does.

A click on a thing in the world chooses it and keeps the world large. More Details
in the More panel then opens its card. When nothing is chosen, More Details opens the
list instead. While the list is open, a click in the world marks the name in the list.

A new page puts other buttons under the mouse. So the end of the same click, and a
second click within 0.3 seconds, do nothing. The same rest follows every change of
the number of rule cards. A card that moves changes no count, and the arrows, `<`, and
`>` keep their place, so quick clicks on these buttons still count.

#### Rules as sentences

The Rules side shows each rule as a sentence made of cards, for example:

```text
WHEN      I use "snow winch"
ONLY IF   "snow gate" is closed
AND       "signal gate" is open
THEN      "snow gate" opens
This happens only one time.
```

A child can read this without learning the terms of the rule text. `EditorRuleCards`
makes the cards from the rule each time the level or the language changes. The cards are
only a view, so showing them never changes the level.

- A tap marks a card. The line at the bottom then has the buttons for it: **Change** picks
  another kind of card, **Choose** picks another thing, **Words** opens the sentences of a
  talk (Spanish: **Frases**), the arrows move an action, and **Remove** takes the card away. The order of conditions changes nothing, so
  they have no arrows. The beginning of a rule cannot go alone. The buttons work only on a
  card that shows. Another chosen thing, Undo, and Redo take the mark away.
- **+ Then** below the cards asks who says something new, and **something else** opens the
  older list of all actions. **+ Only if** adds the first condition from the older list.
- The last line says how often the rule happens. A tap changes between "only one time" and
  "every time". A wait or a rule for each character comes from the text of the level, so a
  tap on it opens that text and never loses the value.
- A tap on the head of a rule marks the whole rule. **Remove** then takes the rule away as
  one step of Undo.
- The rules stand in the order in which the game runs them. The number for this order is
  not on the screen. Rules from the cards keep the normal number, and no card changes a
  number that a level has. The Text workspace still shows and changes it.
- A name of a player stands in quotes, because no language can know its article. A name
  is its ID without technical parts: `zone.castle-road` reads "castle road". Long names are
  cut, but never the words around them.

Some parts of a rule cannot change on the cards yet: variables, counters, "not", "one of
these", chance, timers, sequences, the journal, secret goals, and effects. Such a part is a
grey card with a plain sentence, for example "the count of "berries found" is 3". It is
never left out, and other cards can move past it. It has only **Text**, which opens the text
of the level, and **Remove**. It has no **Change**, because another kind of card would drop
everything inside without a word. When it is marked, it also shows what is inside. When a
whole rule has such a card, Ivvy says before Remove that these parts go too.

When a thing, a goal, or the words of a card were deleted, the card says that it is gone.
**Choose** then replaces exactly that part. For a talk, **Words** writes a new first sentence.
It repairs every place that names the deleted words, also the character. A
grey card says so also when one of its things is gone. It keeps **Text** and the rows
inside, because the part can hold more than the missing thing.

**Words on a card.** The sentences open in the place of the rules, with the same field and
buttons as on the Say side. **Back to the rule** or X ends this. When the rule is about a
talk to a character, the words are the ones of the character, so both places change. For
every other card, the words can also stand somewhere else: with a character, in another
rule, in a sequence, inside a chance, or in a second card of the same rule. Then the first
change gives this card its own copy, and the other place keeps the old words. A line says so
before and after this change, and Ivvy repeats it. The text, the copy, and the changed rule
are one step of Undo. Words that a removed card showed stay in the level, because the
Text workspace can still use them. **Known limit:** a card can no longer point to the words
of another talk. Only the Text workspace can do that.

**A new rule.** **+ New rule** is the first row on the Rules side of a thing. The editor asks
"How does the rule begin?" and then "What happens then?". A question with only one answer is
left out. The answers are cards with the same words as in the finished rule.

- The first question offers only what the game does with this kind of thing. A character
  begins with a talk, a mechanism with its use, an enemy with its defeat, an area with going
  in or out, and an item with getting it. A mechanism that nobody can use, a friend that
  follows the player, a start, and a checkpoint begin no rule. Their button is grey, and
  a tap on it says so.
- For now, a new rule always shows words. In a talk, the character itself speaks, with the
  words that it already has. In every other rule, the first answer is "I read something",
  which has no speaker, and then come the characters of the level.
- A character has one talk rule here. When it has one already, the button goes to it, also
  when that rule has a condition. **Known limit:** "with the lantern Nia says this, and
  without it that" needs a second talk rule, which only the Text workspace can add.
- In Build, click the top of a floor block to put a new area where the player
  walks. If an older area is buried, select it in the world list and use
  **Change → Y+** to lift it one block. Save and walk into it from outside.
- Tap the **WHEN** card of an area rule. Use **Change** to switch between
  walking in and walking out of the same area. To move the rule to a different
  area, use **Choose**, then click that area in the world. If you deleted
  the original area, choose a replacement before changing direction.
- The game reports an area for everyone who goes in or out, also for a character that stands
  there at the start. So a new rule about an area, and one from **Connect**, has the
  condition that the player did it. "I walk into" on the first card says this, and the
  condition has no card of its own. Without it, the card says "somebody walks into". When
  **Change** gives the rule another beginning, this condition goes or comes with the area.
- A talk happens every time, and every other new rule happens one time. The last line of the
  rule changes this.
- A pickup rule works for every copy of that item. Each copy shows the same
  rule under **Rules**, marked **All copies**. Editing it from one copy changes it
  for all of them. If you remove the last copy, find it under **Other rules**.
- To collect an item, walk up to it or aim at it from nearby and press **E**.
  A wall or closed gate blocks the aimed pickup. A placed stack must fit in
  your hotbar before a pickup rule runs. When a placed item has a pickup rule,
  Test Play leaves room in its starting stack for one whole pickup.
  This changes only the Test Play kit.
- In **+ Then → something else**, scroll to browse. A new action has no
  check mark. When you edit a card, the list opens at the checked choice
  already in your rule. Press Enter on a yellow row to choose it. A gray
  row explains what you need first. Press Escape to leave the rule as it was.
- Use **?** or **F1** for help with the current tool or rule. Pick another
  topic or use the arrows. Escape takes you back to the same step.
- In **More**, switch to **Plan** to see a horizontal slice of the world.
  Layer 1 is the bottom (Y = 0). Use minus or plus to see beneath a roof
  or work on a different floor. Changing layers never moves an object.
- After testing, open **Rules** and tap **Last test run** to see recent events
  from the whole world. If a card is selected, tap it again first. These events
  are read-only. **Back to rules** takes you back to the same page.
- The level changes only with the last answer. The words and the rule are then one step of
  Undo, and the sentences open. Type your message and use **Save** or **Cmd/Ctrl+S**
  to save the world, including that rule. If you still see a question, Save keeps it
  open. Answer it or choose **Back to the rule** to cancel before saving. X, Undo,
  Redo, Play and selecting another thing also cancel unfinished questions.

`EditorNewRule` has the answers and makes the commands from them.

**Other rules.** A rule can name no thing at all, for example a pickup rule for an item with no placed copies. It
can also lose its last thing, when that thing is deleted. The last row of the list then
opens the page **Other rules**, with the number of these rules. The cards work as on the
Rules side. So each rule is either on the cards of its things or on this page, never on
both and never on neither. Only a rule whose thing was deleted has a card that says
so. When **Choose** gives such a rule a new thing, the screen goes with it to the card of
this thing. After a delete, Ivvy says when a rule went to this page.

The words for a state, such as "opens" for `open`, are data in `locales/ui.json`. A state
without words of its own reads `"gate" changes to: half asleep`.

The checks read every shipped level, show it as cards in both languages, and compare the
bytes after it. The text fit puts every beginning, condition, and action together, also
with the longest name.

#### What a character says

`EditorCharacterWords` turns one change of a sentence into one step of the history. So
one Undo takes it back, and the card then shows the sentence that changed.

- In a level with several languages, a change writes only the language of the screen. A
  new sentence starts with the same words in every language.
- Two characters of an older level can share their words. The first change gives the
  changed character its own copy, so the other one keeps its text. Both stay separate,
  also when they say the same again.
- A rule of something else can show the own words of a character too. Then it shows the new
  words, because the character still owns them. A change on the card of that rule makes the
  copy; see [Rules as sentences](#rules-as-sentences).
- The game shows the words that a rule names. So a new copy also goes into every rule about
  a talk to this character, also when the rule does more, for example gives a berry.
  **Known limit:** a sequence that such a rule calls keeps the old words, because rules of
  other characters can call it too.
- A typed sentence follows the rules of a typed name. X, another side, another
  sentence, another thing, another tool, Undo, Save, and Play apply it first, and a
  refused one stays in its field. Escape drops it. An empty field gives the old words
  back, because a character always says something.
- Delete and Duplicate also apply a typed sentence first. While a sentence is refused,
  they do nothing, so Backspace cannot take the words away with their character. A
  refused name does not stop them, because a name is quick to type again.
- The fields for names and sentences have dark letters on a light surface, also while a
  child types. The letters are as large as the ones on the buttons, because they are the
  own words of the child. `drawEditorField` sets the colors and the size only for the
  drawing of one field.
- When the speech bubble of the game cannot show the whole sentence, a warning stands
  below the field. The sentence is still kept. The smallest window decides, so the
  words fit for every player.
- The field takes up to 1023 bytes. A longer sentence from the Text workspace only shows
  a hint to change it there.

**Known limit:** only the mouse reaches the names, the sides, `<`, `>`, the field, Add,
Remove, the rule cards, and X. The sizes of the plate for touch are not designed yet; the
tests check its rows at the two mouse sizes. `haxe_c-xge.19.6.14` owns both, and also the
simple choice of the other cards: until then, **Change**, **+ Only if**, and **something else**
open the older list of all cards.

The probe also checks that every pair of letters and surface in `EditorPalette` has a contrast of at
least 4.5 to 1. The font test measures each word in both languages.

The other approved drawings are the [small window](images/caxecraft-editor-build-800-es.jpg)
and the [question about unsaved work](images/caxecraft-editor-unsaved-1280-en.jpg).
The [card for the chosen thing](images/caxecraft-editor-rule-1280-en.jpg) is built in a
plainer form: it has the sides Change, Say, and Rules, but not the line to the thing in the
world (`haxe_c-xge.19.6.14`). Two drawings are planned and not built:
[Things](images/caxecraft-editor-things-1280-en.jpg) as a page of pictures, and the final
[More panel](images/caxecraft-editor-more-1280-en.jpg). They belong to
`haxe_c-xge.19.6.18`. Until then, the older panels do that work.

### Pointer, keys, and controller

The mouse is always free. No click captures it, so every button works at once.

- **A tap works when the button is released.** The place shows before, and
  sliding away takes the tap back.
- **A drag looks around** and never changes the world. A shake of up to 8 pixels
  in a small window, or 12 in a large one, is still a tap. Therefore one block is
  one tap and one Undo step. There is no painting by dragging, so the older rule
  "one drag is one Undo step" does not apply to this screen.
- **The right button digs** while Blocks is chosen. This is only a shortcut for Dig.
- **A long press** in the world while Blocks is chosen, or the middle button,
  takes the block below the pointer into the row of blocks. Everywhere else a
  slow press is an ordinary tap, because many children press slowly.
- **Newly exposed buttons wait 0.3 seconds** so a double click cannot press
  whatever just appeared under the pointer. Undo and Redo stay in place when
  the side card changes, so they work immediately. A panel that covered them
  still starts the pause. The editor and My Worlds start with the same pause.
  Typed letters still work.
- **What covers the world takes the click.** This holds for an open panel, the
  plate at the right side, the row of blocks, and Ivvy with her sentence.
- Tab and Shift-Tab, a D-pad, or the left stick move a ring from control to
  control. Enter, Space, or the south face button presses the marked control.
  When it marks the tool that is already chosen, the same key uses the tool at
  the cross in the middle of the view.
- Escape or the east face button first drops a held thing, then closes a panel or a
  page of the plate, then returns to the Hand, and at last asks to leave.
- `1` to `4` choose the four tools; the mouse wheel goes through them.
- `[` and `]` change the block among those that the map already uses.
- W, A, S, and D move the camera; Q and E move it up and down in Fly.
- `C` changes the camera, and `F` shows the chosen thing or the whole world.
- With the Hand and a chosen thing, the arrow keys move it by one cell, and `R` turns
  it. `G` holds it instead, and the next tap puts it there; the arrow keys do not
  move a held thing. Ctrl/Cmd+D copies the chosen thing, and Backspace
  removes it. The name of the thing goes in the same step, and one Undo brings both
  back. When a talk or a rule still needs the thing, Ivvy says so at once. The only
  player start can move, but it cannot be removed or copied, because every world has
  exactly one start. A friend that travels with the player can be moved and removed,
  but a second one is refused, because a level with two of them cannot be saved.
- `B` opens and closes Things, and `T` opens and closes Text. In Things, use
  left/right to change the category, up/down to choose a row, Enter to use it,
  and Tab to enter or leave the search text.
- While a name or a sentence is typed, Enter applies it and Escape puts the old one back; other
  keys stay with the text and press no button. A click in the world only ends the
  typing.

Mouse and keys use one path: a click first moves the ring to its control and then
presses it. Ivvy's sentence speaks about the device that was used last. Only one
case differs: walking with W while the mouse is in use keeps the mouse sentences.
A press is lost on purpose when the window loses the focus.

Only one panel is in front, and only that panel gets clicks and keys. The question
about unsaved work always comes first and closes More. After **Keep building**,
the ring goes back to its old place. If that was Worlds, it goes to the chosen
tool, so that the next Enter does not ask again. No ring shows while Enter would
place a checkpoint or a trigger, because their buttons are hidden in More.

**Known limit:** the view turns only with a mouse drag, and Plan takes clicks only.
A player with only a keyboard or a controller cannot aim at every block yet.
`haxe_c-xge.19.6.20` owns this work.

`EditorPointer` holds the rules for taps and drags and knows no device. A touch
screen can fill the same value later; no touch input exists today.

The focus order is target-neutral: it names editor actions, not Raylib key
codes, controller brands, or screen coordinates. Keyboard and controller
adapters produce the same small navigation commands. Up/left move backward,
down/right move forward, Confirm activates, and Cancel goes back one step.
The list control then moves its own selected item when it receives activation.

Controller sampling and interaction policy have separate owners:

```text
Raylib device state
  -> normalized direction/button snapshot
  -> dead zone + held-direction repeat
  -> device-neutral navigation command
  -> editor focus/action
```

A **dead zone** is the quiet center of an analog stick. Caxecraft ignores the
inner 35% so small hardware drift cannot move focus. A new direction moves
immediately, repeats after 350 ms, then at 100 ms intervals. One rendered frame
can produce at most one repeated move, so a stall cannot jump across several
controls. Releasing the stick, pressing opposite directions, changing screens,
or disconnecting resets the repeat clock. Reconnecting therefore starts with
one fresh move instead of inheriting an invisible held action.

The deterministic Haxe editor probe owns those timing and disconnect rules on
Eval. The real native editor pilot feeds controller-shaped snapshots through
the same repeater and screen handler, then verifies the visible focus ring and
activation result. The pinned Raylib integration separately compiles strict
C11 and C++17 consumers of the exact gamepad ABI. No automated test claims to
press a particular physical controller through the host operating system.

Camera state and the current hover are presentation values: they are not saved in
CAXEMAP, do not participate in undo, and cannot mutate terrain. The workbench and
all buttons are drawn after the world, so even a nearby voxel cannot cover them.

The renderer-independent `EditorViewport` module owns exact top-down layer
projection and pixel-edge mapping. The shipped Plan view uses it directly.
Layer changes copy one compact slice from the cached volume instead of parsing
or serializing CAXEMAP again.

The editor opens only a world from [My Worlds](#my-worlds-the-players-own-levels):
a new one, a saved one, or a copy of the shipped level. The running game and
its shipped levels are never the editor's document. The reusable editor factory
receives the starter level and the name; it does not know campaign names.

## Draft versus playable scenario

An editor must let a person pass through an incomplete state. Removing the only
player spawn, for example, is a useful edit even though the result cannot be
played yet. `EditorSession` therefore keeps two independent values:

- the **draft**, which may temporarily fail semantic validation; and
- the **last playable snapshot**, updated only after the complete draft passes
  `ScenarioValidator`.

The session never exposes its mutable arrays directly. `draftSnapshot()` and
`lastPlayableSnapshot()` return deep in-memory copies. An invalid draft does
not replace the last known-good scenario, and test play never silently falls
back to old content: pressing Test validates the current draft and reports its
exact typed diagnostics if it is not playable.

`ScenarioWriter` provides the deterministic byte spelling used for in-memory
draft copies as well as valid saved scenarios. Structural serialization alone
does not declare a draft playable: only `ScenarioValidator` does. Play and Apply +
Format run it. A child can save an unfinished world: Save only makes sure that the
file opens again, and `CreatorWorldStore` then writes it, as
[My Worlds](#my-worlds-the-players-own-levels) describes. Saving a package level
through the local command process is stricter and refuses a level that is not valid.

## Exact undo and redo

Each accepted command records canonical CAXEMAP bytes before and after the
edit, plus the selection before and after it. Re-reading those bytes provides a
deep copy and makes undo/redo exact even for temporarily invalid drafts. It also
exercises the same public codec used by imported maps instead of adding a
private object serializer.

History is bounded in two ways:

- at most 64 entries; and
- at most 64 MiB under the absolute policy, with a 32 MiB default.

Both undo and redo share those limits. A new edit discards the redo branch and
evicts the oldest undo entries deterministically. If one entry cannot fit the
configured byte budget, the command is rejected before the draft changes. The
byte figure counts the exact before/after CAXEMAP payload; the separate entry
bound also caps the small bookkeeping and selection records around those bytes.
Adjacent entries share their private immutable state buffer instead of copying
the same middle state twice. This reduces interaction-time allocation without
weakening the logical byte budget or exposing mutable history storage.
Selections have their own 65,536-cell absolute bound. The same setting limits
the number of points submitted by one batch paint or erase gesture, including
duplicate points; it is the editor's shared “one gesture” work budget. Smaller
bounds may be selected when opening a session, which makes device- or
mode-specific limits testable without weakening the format limits.

The separate transaction-command bound limits how many typed commands may be
grouped into one all-or-nothing edit. It does not raise the voxel gesture,
selection, history-entry, or history-byte bounds: every command inside the
transaction must still satisfy those existing limits.

The editor keeps exact canonical bytes after each accepted edit. Voxel and
placement reducers also own all changed arrays and records. These reducers can
defer the parse that restores source coordinates until validation, Save, or
Test Play needs it. Other commands still use the complete write-and-parse path.

This boundary reduced a repeated Frostmere object rotation from an 18.811 ms
median to 2.144 ms on the same loaded development host. The diagnostic used 60
accepted edits before and after the change. This result describes interaction
latency on that host, not an uncontended compiler or game benchmark.

The native screen does not request a complete scenario copy after an accepted
edit. It asks `EditorSession` for fresh presentation values from the retained
draft. Exact history continues to use canonical before-and-after bytes.

Build displays a voxel selection as one exact outer volume. It does not draw a
separate wire box for every selected cell. A maximum 65,536-cell selection
therefore keeps one selection draw call per frame instead of making rendering
work grow with the selected volume.

Plan caches the non-air cells on its selected layer after an edit. Steady
frames draw one empty background, those painted cells, shared grid lines, and
at most two lines around the complete selection. Empty cells and selected cells
do not each add their own border calls.

The screen resolves a selected object's stable ID to its projected gizmo index
when selection or presentation changes. Frame drawing, prompts, and direct
Build controls reuse that index instead of repeatedly scanning up to 4,096
objects and copying the same workspace selection.

If history snapshots become the next bottleneck, a later slice can introduce
typed command-specific inverse data. It must retain bounded paint gestures,
exact undo bytes, hard memory limits, and the same public commands. A later
optimization must not trade correctness for an unmeasured speedup.

## Reversible test play

The editor core keeps a small renderer-independent CaxeFlow test. The
`enterTestPlay()` function deep-copies a valid scenario and creates a new
`CaxeFlowExecutor`. The `leaveTestPlay()` function removes this local test.

The native button uses a separate ordinary-engine path. First, the editor
returns copy-owned canonical bytes without changing `lastPlayable`. Then the
application uses the normal parser, resolver, `GameSession`, and presentation
checks. The application locks editing only after all these checks pass.

Escape or focus loss removes the disposable runtime before another game tick.
The application then restores the exact normal play state and returns to the
same editor object. A second start creates a new runtime generation.

One process-owned sequence issues generation IDs for normal loads, campaign
preloads, transitions, and Test Play. A rejected load still consumes its ID.
Therefore, renderer caches cannot confuse a later level with rejected or
retired content. This is a process-lifetime guarantee, not a persistent or
cross-process identity. If the positive integer range is exhausted, allocation
returns an invalid ID and level construction fails before publication.

There is intentionally no “keep whatever happened while playing” operation in
this version. Importing selected play changes later would need its own closed
command and clear ownership rules. Silent import would make a test run mutate
the map and defeat reversible experimentation.

## Current visual event authoring and planned cinematic depth

The native editor will not have separate trigger systems for doors, encounters,
music, quests, and cutscenes. They all use one CaxeFlow relationship:

```text
event source -> conditions -> ordered actions
```

A spatial volume is one event source. The world view can place, name, resize,
duplicate, and select its visible gizmo. Selecting any world object shows the
sentences of every rule that names that object, including references inside
nested predicates and weighted actions; see [Rules as sentences](#rules-as-sentences).
Only trigger volumes show zone connection and overlap controls. The cards can
replace an event, a condition, or an action, add and remove them, reorder
actions, and replace an object by selecting another one in the world. The
renderer-independent command can also change the priority, which the cards
leave alone. Each card edit uses the ordinary `PutRule`
command, so Undo, Redo, validation, save, and Advanced mode observe the same
CaxeFlow data. A world-pick gesture records the document revision and rejects a
stale target instead of applying it to a changed card.

When you edit a card or change which object it refers to, the check mark
shows the current choice. Click the checked row or press Enter on it to keep
the existing settings. For example, confirming a checked dialogue action
keeps the words you wrote. The second line of a gray row tells you what to
do before you can pick it. For example, if there are no areas, place one.
If the rule lost its area and another exists, go back to **WHEN → Choose**
and click the replacement.

The arrow keys wrap from one end of the list to the other. The mouse wheel
and scroll bar stop at each end. Drag the scroll bar to browse or click
above or below its handle to move one page. If you scroll past the highlighted
row, the highlight moves to the nearest visible row. The check mark stays
with the saved choice. [EditorChoiceWindow](../examples/caxecraft/src/caxecraft/editor/EditorChoiceWindow.hx)
keeps these two positions separate so the list stays where you scrolled.

The **Last test run** log keeps up to twelve steps from the latest tick
that had events. It shows the event, the conditions it tested, and the actions
it ran or scheduled. The log has separate pages from the editable rules.
If a rule interrupts the run, Test Play names the rule and explains why.
Ivvy repeats the explanation in the editor after the test. The next Test
Play starts with fresh rules. The list for a new card still shows every
technical entry. A live log during play and forms with filters and controls
for individual fields remain planned work.

The same typed draft has three authoring depths. **Guided** mode uses large
icon-and-sentence cards, templates, and world picking. **Advanced visual** mode
now reveals nested predicates and exact weighted-branch weights while preserving
those cards. Event-context predicates,
variable and sequence references, and scheduled sequence timing use the same
registry-backed card sentences and typed pickers. The Advanced declaration view
can add, edit, rename, and safely remove typed variables and reusable sequences.
It can also edit sequence actions and parameter signatures. Reference-aware
checks reject a rename or removal that would leave invalid logic. **Text** mode
edits the exact bounded CaxeMap/CaxeFlow source. It provides line editing, syntax
colors, canonical formatting, source-positioned diagnostics, shared-registry
completion, and jump-to-world references. It is useful for experienced creators
and automation agents.

Moving between views must parse and validate the same model. Text mode cannot
call a mechanic unavailable to cards, and the visual views cannot flatten or
hide advanced logic behind an opaque custom-script block. Invalid text remains
an editor draft and cannot replace the last playable scenario. “Text script”
therefore means the data-only CaxeFlow language, not arbitrary Haxe, C, Lua,
shell commands, file access, or native callbacks.

Starting a cutscene will be one possible action, not a privileged trigger; no such
action exists yet. Its
focused editor will arrange named camera anchors, actor staging markers,
ordered beats, limited parallel movement/camera/audio lanes, localized cards,
fades, choices, and persistent CaxeFlow changes. Normal and skip previews must
reach the same required persistent state and restore camera and controls. The
remaining visual depth is tracked under `haxe_c-xge.19.6` and cinematic
authoring under `haxe_c-xge.20.3`. The current native trigger-card slice does not
yet provide the polished child-facing field forms or cinematic timeline.

## Executable evidence

Run the focused proof from the repository root:

```sh
npm run test:caxecraft-editor
```

The probe builds a small complete scenario through the public command API. It
checks revision advancement, stale-request rejection, complete batch rollback,
one-entry transaction undo/redo, copied observations, exact undo and redo for
every command family, canonical serialize/reload, invalid-draft recovery,
deterministic history eviction, byte and gesture limits, two independent
test-play sessions, the optional top-down projection, complete-volume
projection, camera bounds, solid and empty-space ray picking, and all four tool
translations. It also checks complete Text round trips, invalid and stale
recovery, advanced CaxeFlow forms, undo/redo, and Test Play. It runs under C and
a second installed locale (Spanish when available). It scans reusable editor
sources for C, Raylib, target-condition, raw-code, and untyped-boundary leakage.

The native graphical proof uses the real renderer in Raylib's deterministic
in-memory configuration:

```sh
python3 examples/caxecraft/play.py \
  --pilot editor-shell \
  --raylib-configuration memory-software \
  --allow-network
```

That pilot compiles the application through haxe.c. It enters the editor from
the title screen and opens the active level bytes. It changes one literal
title, selects layer 2, moves the production camera, paints the first available
air cell, and saves the resulting package. It applies one valid Text edit, then
keeps one invalid closing record isolated with its visible diagnostic. It then
selects the painted cell through `CaxecraftEditorScreen` and `EditorSession`.
Before Test Play it saves with unconfirmed typing in each kind of field: text
with a mistake, text followed by a world name, an object name, and a rule name.
It also selects another object while a name is open, presses Space and Escape
in every text field, and removes objects whose refused name is still open.

The framebuffer check requires the top row, the workbench, the chosen tool,
textured terrain, sky, and the box that shows the next block. It requires enough terrain color variation
to reject the former flat overview. The pilot repeats the journey and requires
identical reports and screenshots. The headless software renderer has a
90-second process limit for this complete editor and game journey.

The pilot proves active-level presentation, a revision-neutral layer change,
one terrain change, the object list, scene gizmos, the rule count, the title
path, and native package Save. It checks the changed map and refreshed receipts
and rejects leftover staging or backup files. The runner restores the source
package before each repeat, so both runs must publish the same bytes. It also
starts and stops two ordinary-engine Test Play runs in one process. Each run
completes a fixed game tick and uses a new disposable generation.

The final report also proves that the normal generation and publication count
did not change. The renderer-independent proof covers canonical CaxeFlow card
edits and typed world picks; native pointer-control coverage, cutscenes, and
crash-durable filesystem publication remain separate evidence.
