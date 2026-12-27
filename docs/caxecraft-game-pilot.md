# Caxecraft deterministic game pilot

Status: named input scripts, real native Raylib execution, framebuffer capture,
structural image checks, a versioned semantic report, repeated-run comparison,
and bounded automatic exit are implemented under `haxe_c-xge.31`. Linux CI
runs the title proof on a virtual desktop and the movement/edit proof through
Raylib's pinned in-memory software renderer. Both preserve the report plus a
review image. Runtime Piloscript checkpoints also emit versioned JSON world
observations. A pilot-only live session can now exchange bounded action batches
and observations with one running game process.

## What the pilot does

The pilot is a small supported way for a test—or an engineering agent—to play
a known part of Caxecraft without asking a person to press keys at the right
time:

```text
ordinary build: Raylib devices -> immutable GameInputFrame -> named intent
pilot build:    fixed script -----------------------------> named intent
                                                               |
                          movement / edit / UI / render <-------+
                                                               |
                    semantic report + review screenshot + clean exit
```

`GameInputFrame` describes intent rather than hardware buttons: move, look,
jump, use the selected item's primary or secondary action, interact, pause,
recapture, quit, and hotbar selection. A secondary action places a block or
uses a selected consumable. The real
Raylib adapter samples keyboard and mouse once per rendered frame. A pilot
selects one closed `PilotAction` for that frame. After that small provider
choice, both paths use the same gameplay and presentation code.

Pilot builds also provide exactly one 50 ms game step per rendered frame.
Interactive builds use Raylib's measured elapsed time and may run zero or
several fixed steps to catch up. The exact pilot clock makes enemy warnings,
damage, weapon cooldowns, and screenshots repeatable even when the host or GPU
is busy; it changes only the time source, not the gameplay transition code.

That exact one-tick-per-frame clock is not evidence that display-rate motion is
smooth. Interactive builds now sample a presentation-only position between the
previous and current committed bodies. The focused Eval/native presentation
test owns its arithmetic and reset rules; a real interactive movement pass (or
a future pilot with an explicitly authored variable render cadence) owns feel
at representative refresh rates. Collision, raycasts, edits, and telemetry
remain tied to the committed body in both cases.

This is **Playwright-like** in one limited sense. Playwright drives a program
through named actions and inspects deliberate checkpoints. Caxecraft does the
same for a native game. Engine-regression pilots compile a named action script.
Content journeys load a validated Piloscript file after startup. Both run the
real generated C executable, flush and capture the final frame,
presents it through `EndDrawing`, validates visible scene roles, and exits by
itself. It is not a
general macro recorder or a replacement for manual checks of mouse feel,
focus, resizing, controller ergonomics, animation, or artistic quality.

## Available scripts

Run these from the repository root:

```sh
# Text-only, sub-second contract for every exact action/checkpoint.
npm run test:caxecraft-pilot

# Title art, first presented frames, and bounded quit.
npm run caxecraft:play -- --smoke

# Movement, look, jump, mine, place, hotbar cycle, Nia interaction, scene
# capture, and quit.
npm run caxecraft:play -- --pilot move-jump-edit

# Run that same game pilot without a desktop or GPU. This builds the pinned
# PLATFORM=Memory/software Raylib configuration when it is not cached.
npm run caxecraft:play -- \
  --raylib-configuration memory-software \
  --pilot move-jump-edit

# Linux-only generated-C safety profile used by the required GCC/Clang jobs.
npm run caxecraft:play -- \
  --raylib-configuration memory-software \
  --pilot move-jump-edit \
  --sanitizers

# Pause, recapture without click-through mining, scene capture, and quit.
npm run caxecraft:play -- --pilot pause-recapture

# Survive one warned attack, pace three sword hits, prove the drop, and quit.
npm run caxecraft:play -- --pilot combat-drop

# Start one heart below full, consume berries, prove recovery feedback, and quit.
npm run caxecraft:play -- --pilot recovery-use

# Fill all block stacks, try to mine, prove the block is not discarded, and quit.
npm run caxecraft:play -- --pilot full-inventory-mining

# Resize the real native window to 960x540, prove the title reflows, and quit.
npm run caxecraft:play -- --pilot resize-layout

# Walk to the Evergrove stream, go under water without a suit, swim back to dry
# ground with held rise, show the result, and quit.
npm run caxecraft:play -- --pilot aquatic-gear

# Move and jump through the ordinary game loop at deterministic 8/17/25 ms
# display intervals and prove the camera rendered between simulation states.
npm run caxecraft:play -- --pilot smooth-motion

# Open a copied world through My Worlds, draw the native raygui
# shell twice, validate its working regions and typed screen state, then quit.
npm run caxecraft:play -- --pilot editor-shell

# Ask the runtime campaign for its sole authored way forward, load Western
# Falls without recompiling, publish generation 3, render it, and quit.
npm run caxecraft:play -- --pilot campaign-travel

# Begin on the real title screen, highlight Adventure, show and launch the
# staged campaign through ordinary menu transitions, continue to Western Falls,
# render it, and quit.
npm run caxecraft:play -- --pilot adventure-journey
```

One more journey walks for a second, runs for a second, and jumps out of the run. It
checks the three places where the player must then stand. `forward-run` is the
Piloscript action for a player who goes forward and holds the run key; `run` holds that
key alone, for a player who stands still:

```sh
npm run caxecraft:play -- --pilot adventure-journey --piloscript pilots/run.piloscript
```

`pilots/creative-fly.piloscript` flies in Creative. `fly` is the Piloscript action for the
button that starts and ends a flight; two `jump` actions with at most eight ticks between
them do the same. A flying player answers `rise`, `forward-rise`, `descend`, and
`forward-descend`. A recording flies only with the record `allow flight` after `frames`.
Older recordings do not have it, so they stay on the ground and keep their old results.
In a live agent session each request needs the record; one without it ends the flight:

```sh
npm run caxecraft:play -- --pilot adventure-journey --piloscript pilots/creative-fly.piloscript
```

Seven more journeys use small levels with a faulty rule, a damaged next level, or two
enemies. They prove message, pause, menu, restart, the question before a building is
erased, the return after a defeat with a question in between, the sign at an exit in
Creative, and the free sky above a level, in the real program.
They need a built game. They refuse an older one, and one that was built with another
PATH or compiler; the refusal names the cause:

```sh
npm run caxecraft:play -- --pilot adventure-journey --raylib-configuration memory-software
python3 examples/caxecraft/test/level_problem_pilots.py
```

No npm test, commit hook, or CI lane runs them, so they protect nothing until a
person runs them. `haxe_c-xge.20.21` owns that for all pilots.

The compiled scripts are `LaunchSmoke`, `MoveJumpEdit`, `PauseRecapture`,
`CombatDrop`, `RecoveryUse`, `FullInventoryMining`, `ResizeLayout`,
`AquaticGear`, `SmoothMotion`, `EditorShell`, and `CampaignTravel`.
`secondary-locale` reuses `LaunchSmoke` with a different locale. The
`adventure-journey` content journey loads
[`active.piloscript`](../examples/caxecraft/pilots/active.piloscript) at runtime.
Each compiled engine pilot has a fixed frame limit at or below 150. The
reloadable content journey may declare up to 400 frames so it can cover a real
chapter route without compiling campaign steps into Haxe. Its final and every
later action is `Quit`, which protects against a script accidentally becoming
an unattended interactive session. The Python runner adds an independent
15-second wall-clock timeout.

## Where pilot metadata lives

[`PilotCatalog.hx`](../examples/caxecraft/src/caxecraft/pilot/PilotCatalog.hx)
is the only authored owner of host-facing pilot metadata. Each row connects one
Haxe script to its command name, telemetry code, frame bound, compile define,
and review-image name. The catalog also records whether the actions are
compiled engine checks or a runtime content journey.

The Haxe command below exports that typed catalog to
[`pilot-catalog.json`](../examples/caxecraft/pilot-catalog.json):

```sh
npm run caxecraft:pilot-catalog:refresh
npm run caxecraft:pilot-catalog:check
```

The JSON file is derived data for the host runner. It includes the SHA-256
digest of its Haxe authority. `play.py` checks that digest and validates every
field before it accepts a pilot option. A stale, malformed, duplicated, unsafe,
or unknown record fails before Haxe compilation or native launch begins.

To add a compiled pilot, add its actions and checkpoints to `PilotScript`, then
add one host-metadata row and its closed name, code, and frame facts to
`PilotCatalog`. Refresh the manifest and run `npm run test:caxecraft-pilot`.
For campaign-specific play, prefer a runtime Piloscript journey. Do not add its
route, objective IDs, or expected game state to the catalog.

Python still owns suitable host work: starting compilers and processes,
enforcing wall-clock timeouts, decoding the bounded telemetry carrier, and
checking portable PNG and report structure. It does not own the pilot registry,
game actions, checkpoints, or expected gameplay state.

The launch image check requires the staged panorama and wordmark by semantic
color/region evidence. Gameplay checks require independent terrain, heads-up
display, light UI, and enough color variety. Pilots whose camera remains near
the horizon also require open sky and the sun. `MoveJumpEdit` deliberately aims
at a reachable block, so its stronger evidence is a visible selected terrain
view plus telemetry proving one removal, one placement, no rejection, and a
final ray hit; it is not rejected merely because the player looked away from
the sun. The stationary full-inventory interaction also
requires small color fingerprints from Nia's and the Mossling's reviewed atlas
cells. That is semantic evidence that the native billboard path presented both
original actors, not a whole-image golden. The checks do not compare whole GPU
images byte-for-byte because drivers and platforms may rasterize the same
scene differently. Exact pixel goldens belong to the separately pinned
software renderer.

The combat pilot intentionally has a different actor check. Its 149
fixed frames walk to the south meadow and wait there. The Mossling comes, warns,
and lands one bounded attack. The pilot then steps back and
makes three sword strikes, five frames apart, so that each one
comes after the four-tick cooldown. Finally, it steps
back, turns north, and looks up.

The step back is necessary. The game collects a drop within 1.5 blocks at once,
before it draws the frame, and a Mossling bites from within 1.4 blocks. If the
player defeats it at that distance, the berries go directly into the hotbar and
nobody sees them on the ground.

The picture check requires the exact berry-drop color and a broad area of open sky
with the sun. The warning color must be absent, because the enemy is defeated and
nothing attacks any more. The state check requires one lost half-heart, which
proves the bite. This makes the screenshot a small state
assertion rather than merely another nonblack frame.

The recovery pilot begins at two of three hearts through a typed fixture fact,
selects berries, performs the same secondary action as a real right click, and
requires the unique successful-recovery color in the presented framebuffer.
Because a full-health or empty-stack decision cannot produce that feedback,
the screenshot proves the shared recovery transition reached the renderer.

The full-inventory pilot begins with exactly 64 berries, advances Nia to the
gift step, and tries the interaction again. Its frame must show both the unique
capacity-warning color and Nia still offering the gift. It is also the stable
native frame that proves both original actor sprites. The renderer-free test
separately proves that partial world pickup leaves the remainder active.

The full-inventory mining pilot is deliberately separate. It begins with all
three collectable block stacks at 64, follows the same approach and mining
actions as the successful edit pilot, and requires the capacity warning in a
presented native frame. The shared `Mining.attempt` operation checks capacity
before it changes the world. The renderer-free test proves that free capacity
moves exactly one block, while a full matching stack leaves both the block and
inventory unchanged. Creative mode still removes blocks directly because its
building inventory is intentionally unlimited.

The resize pilot makes one target-neutral logical-size request. The C/raylib
application adapter performs the actual window call, waits for later presented
frames, and captures the title at exactly 960x540 (or its admitted 2x Retina
framebuffer). The same responsive title layout and asset ownership code runs at
both sizes; the scripted request and screenshot path are absent from release
builds.

The aquatic-gear pilot starts in Adventure mode and walks into the Evergrove
stream. The ordinary fixed tick, collision, water, renderer, and HUD paths
perform the result. The host requires that the player went under water, came
back to dry ground, and wears no suit. The pilot kept the name from the time
when the stream held a Tideweave suit. The reloadable
[`flooded-ruins.piloscript`](../examples/caxecraft/pilots/flooded-ruins.piloscript)
now proves the suit: it collects and equips Tideweave through the ordinary
item path, goes under water, mines one sand block there, and returns to dry
ground. Protocol version 7 records the `aquaticGearEquipped` flag and appends exposed-face, current-rebuild, cumulative-rebuild, and cache-valid
counters. A gameplay frame must report a valid initial sixteen-chunk build, and
the edit pilot must report later rebuild work while its final steady frame
reports no unnecessary dirty rebuild. These are semantic renderer facts, not
timing claims. These two pilots are narrow integration proofs for swimming and
for the suit. They do not replace the Eval/native
aquatics tests that own buoyancy, breath, drowning, and profile rules.

The smooth-motion pilot walks and jumps while keeping gameplay at exact 50 ms
ticks and feeding the
real outer game loop a deterministic sequence of 8, 17, and 25 ms render
intervals. The application sets a pilot-only observation bit only after its
actual camera sample lies strictly between two different committed positions.
The native report must also finish above the authored spawn with positive
vertical speed and `grounded=false`; this proves the jump reached gameplay,
not merely that the script requested one.
The host requires that bit and also requires fewer fixed ticks than rendered
frames. This proves that variable display cadence reaches the shipped
interpolation path without feeding visual coordinates back into gameplay. A
human playtest still owns the subjective question of whether movement feels
pleasant.

The editor-shell pilot begins on the title screen and calls the same typed
`openEditor` transition as the menu. It bypasses only operating-system pointer
input so an unattended run can enter the editor; drawing still passes through
the shipped `CaxecraftEditorScreen`, Haxe raygui wrappers, generated C, pinned
raygui implementation, Raylib framebuffer, and native window. The screenshot
check looks for the top row, the world with the box of the next block, the
workbench, the green Play button, and the chosen Blocks tool. It does not demand
byte-identical font rasterization. Faster localization and editor-domain tests own
exact labels and command behavior. Protocol version 8 retains a distinct editor-screen bit
so a title or gameplay frame cannot accidentally satisfy this proof.

Its first Test Play ends with Escape. For the second one, the pilot build injects a
level fault. The run can only finish if that fault returns to the draft instead of
closing the game. The pilot then saves with a broken line in the Text workspace,
checks that the message says so, repairs the line, and saves again.

The campaign-travel pilot sends one target-neutral “continue” action. The
manifest supplies the sole outgoing typed edge; the script contains no level
path or destination name. The app prepares Western Falls through the ordinary
runtime loader, publishes it through `ActiveContent`, then renders a frame whose
HUD reads `western-falls`. Telemetry must report generation 3, one publication,
and a completed transition into the independently authored destination. The start
level is number 1. Number 2 is the level that the game prepares behind the exit;
a player who walks through the exit gets that one. The travel key loads the level
again as number 3. The
headless campaign tracer remains responsible for malformed manifests, stale
receipts, missing destinations, and unchanged-state failures. Neither owner
freezes the destination's spawn coordinates or decoration.

The default Adventure journey starts in Evergrove. It opens the campaign
from the title screen, talks to Nia, asks the forge for a bridge, and crosses it.
On the other side, the pilot checks that Western Falls is active and that the
player has the objective to find the Fallskeeper. Its final frame shows
the game paused in Western Falls. The expected screens, objectives, and
level changes live in the [reloadable journey](../examples/caxecraft/pilots/active.piloscript).

Live play continues from that arrival. The Mossling chased the player on
the descent and turned back when the player kept moving. From the
Fallskeeper's ledge, the wooden bridge by the waterfall led to the marks.
The crossing farther downstream was easy to mistake for the vault bridge.

On the earlier map, approaching the sealed gate from the pool collected
Tideweave through the gate. Replaying the same inputs on the revised map
left the suit inside. After opening the gate, the player mined two sand
blocks, equipped Tideweave, and collected the lantern underwater. About
66 seconds of active simulation elapsed between the first Western Falls
observation and the lantern pickup. Dialogue and time spent looking at
paused frames are outside that measure.

The reloadable [`western-falls.piloscript`](../examples/caxecraft/pilots/western-falls.piloscript)
walks the first part of this level: it asks the Fallskeeper, uses the four marks
in order, dives through the open vault gate, and takes Tideweave. It fails when the
gate is open too early or when the way to the suit needs mining. The two sand blocks
of the live play above are gone.

The flooded relay leads to Flooded Ruins. Players can also surface and
follow the road to Frostmere. Beads issue `haxe_c-xge.20.1.3` records the
native playthroughs and their frames.

## How semantic state leaves the native game

A screenshot can prove that the game drew a scene, but it cannot reliably tell
us an exact player coordinate, world hash, or rejected edit count. Pilot builds
therefore draw a tiny machine-readable strip along the bottom edge of a second
frame capture. Each colored mark represents one hexadecimal digit. Forty-two
fixed-width words carry a magic number, protocol version, script identity and
input hash, completed frames and fixed ticks, player motion, world selection
and edit counts, render counters, inventory/actor state, presentation flags,
and four benchmark-only timing counters. Version 8 records exposed terrain
faces, dirty-chunk rebuilds, cumulative rebuilds, whether the fixed cache
capacity remained valid, whether the editor rather than title or gameplay is
visible, and whether Raylib could observe the review screenshot immediately
after writing it. Ordinary pilots require every timing counter to be zero,
proving that their executable does not accidentally retain benchmark
instrumentation. The final two words identify the active content generation and
the number of successful publications, so a rendered startup level cannot pass
the campaign transition proof.

This strip is test instrumentation, not game content or a public save format.
It is used because it exercises the same real Raylib framebuffer without adding
a JSON writer, filesystem service, socket, or general runtime dependency to the
generated game. The host runner accepts only the exact opaque colors, word
count, version, logical framebuffer scale, and closed field ranges. Unknown
colors, changed magic, unsupported versions, impossible counts, and unknown
flags fail before a report is written.

`TakeScreenshot` itself returns no status. The generated Haxe pilot therefore
calls Raylib's typed `FileExists` query immediately afterward and carries that
one result into the final telemetry frame. The runner deletes both old captures
before every launch and decodes the final state image before it opens the review
image. A missing capture can consequently say “the native checkpoint ran but
Raylib did not publish the file” instead of looking like a generic host-side
path failure. This observation neither creates file ownership nor replaces the
runner's independent PNG and scene validation.

The edit and render counters that feed the strip are also inside the
`caxecraft_pilot` compile-time boundary. An interactive/release build therefore
does not merely hide the strip: it contains no pilot counter storage,
counter-increment branches, explicit batch flush, state screenshot, or report
transport. The ordinary playable snapshot is the fail-closed check for that
separation.

Raylib normally submits its queued draw work and swaps front/back buffers in
`EndDrawing`. A screenshot taken after that swap can read the previous back
buffer on some desktop systems. The pilot therefore calls the reviewed rlgl
batch flush only at explicit review/state capture points, captures the
now-complete back buffer, and then calls `EndDrawing` to present that same
frame. Ordinary builds contain no extra flush or state strip; frequent manual
flushes would split useful GPU batches and hurt rendering performance.

The runner converts the validated strip to
`caxecraft-pilot-report.json`. An ordinary pilot runs the same executable twice and compares
the complete normalized report, including native compiler and pinned Raylib
identity. Checkout paths and temporary directories are deliberately absent;
the report names the review screenshot only by its packaged filename. The
whole screenshot remains a broad visual/scene check rather than a
cross-driver pixel golden.

`--benchmark-renderer` is a separate opt-in form of the `move-jump-edit`
pilot. It discards the first two frames as warmup, measures the next twelve
terrain submissions with Raylib's monotonic clock, and repeats the bounded
native run seven times. Semantic reports and screenshots must still match;
only the timing samples may vary. The report retains every sample plus its
median and per-frame median. The paired `--renderer immediate-baseline` mode
compiles the former full-world face-discovery loop while sharing the same
world, atlas, submission, pilot, compiler, and Raylib path.

The pinned Raylib 6.0 Memory backend originally returned a constant `GetTime()`
on macOS because its platform implementation omitted Apple. Provisioning now
applies a narrowly scoped, content-addressed patch to a private build copy and
runs a positive monotonic-clock probe; the verified upstream cache remains
untouched. Linux remains the required CI comparison lane, while macOS can run
the same headless benchmark locally. See
[Raylib 6.0 provisioning](raylib-provisioning.md#reviewed-macos-memory-clock-patch)
for the patch and provenance contract.

On Linux or macOS, `npm run benchmark:caxecraft-renderer` requires separate
timing and instrumented correctness builds for each Haxe renderer variant.
The [comparison gate](../examples/caxecraft/benchmark_renderer.py) requires
matching gameplay reports and byte-identical final images, plus the focused
handwritten-C reference. It binds each build to the same source, tools, native
inputs, and staged content, with only the declared renderer or observer change.

Terrain acceptance requires valid native observations for all twelve measured
frames and static call coverage from the same native build. The measured
interval must contain zero allocation, reallocation, and collection attempts.
The report preserves warmup counts and reports root push/pop API attempts
separately; these counts do not prove successful or balanced root lifetimes.
Instrumented correctness samples cannot supply timing results.

The static call coverage walks every function the measured interval can call,
using Clang's syntax trees of the exact compiled sources. A call with no body
to walk is accepted only in three cases, and everything else is rejected:

- one of the eight reviewed Raylib drawing and clock calls listed in
  [`renderer_native_contract.py`](../examples/caxecraft/renderer_native_contract.py);
- `abort`, which haxe.c emits on fail-stop edges such as a null receiver, an
  out-of-bounds index, or an impossible `switch` value;
- `__builtin_inff`, `__builtin_nanf` with the empty tag `""`, and
  `__builtin_signbit`: the constants and inline sign test that glibc's `NAN`,
  `INFINITY`, and `signbit` become inside the helper that keeps Haxe's IEEE
  result for division by zero.

`abort` is accepted because an aborted run exits before the interval's end
marker, and the runner rejects any run that exits that way. An accepted
measurement therefore always describes the success path, and the walk still
checks every call on that path. No signal handler that could resume the
interval was found in the generated sources, `hxrt`, the observer, or the
pinned Raylib units. `exit`, `quick_exit`, `longjmp`, `raise`, `__builtin_abort`,
and every other builtin stay unreviewed and are rejected.

The builtin list matches glibc, so it covers the required Linux lanes. The macOS
SDK spells `INFINITY` and `signbit` differently, and terrain coverage on macOS
still fails closed. Removing the guards themselves is compiler work, not part
of this audit: non-null receiver contracts (`haxe_c-oogu.4`, on the dataflow
framework of `haxe_c-oogu.2`) and bounds proofs (`haxe_c-oogu.9`).

Building those syntax trees is the slow part: about 190 generated C files,
each preprocessed by the native compiler, parsed by Clang, and certified
in Python. The files are independent, so `play.py` extracts them in up to
four worker processes (`TERRAIN_COVERAGE_MAX_WORKERS`; fewer when fewer CPUs
are available). Every file still gets the same checks and its own evidence
folder, and results and the first failure are reported in source order. The
same worker builds the file's part of the call graph from the syntax tree it
just certified. The parts merge in source order and the walk itself runs once.
Every stored file is then compared with its recorded hash. The
coverage receipt records
the worker count and the extraction and walk times, and the run prints one
line with them.

The comparison report under `examples/caxecraft/_build/benchmarks/` retains
scene/input hashes, viewport, native tool identities, warmup and sample details,
terrain/update/preparation times, draw/rebuild counts, cache payload, and source/binary
sizes. Whole-project allocator-call and `hxrt` reference counts remain static
metrics; they do not measure runtime attempts within the terrain interval.
The whole-project `goto` rejection remains required.

The three comparison points answer different questions:

1. The retained Haxe immediate renderer shows the old algorithm after haxe.c
   lowering.
2. The Haxe chunk cache shows the new algorithm after the same lowering.
3. [`renderer_immediate.c`](../examples/caxecraft/benchmarks/renderer_immediate.c)
   is an independent native reference for the narrow terrain operation.

The third algorithm could also be written in Haxe, and haxe.c could compile it.
That would make it another useful generated-Haxe comparison, but it would no
longer be an independent C reference: both sides would share haxe.c's lowering
choices and any lowering defect. The direct C is therefore an intentional,
narrow benchmark/test exception, never game implementation or an escape route
around a compiler limitation. The runner generates only immutable cell bytes
from the same CAXEMAP named by the Haxe adapter, then the reviewed C owns
discovery, tinting, two atlas submissions, edit replay, timing, and cleanup. It
uses the same C compiler, `-O2`, Raylib library, clock, warmup, sample count, and
final face count as the Haxe paths.

The C reference excludes simulation, water, actors, HUD, and telemetry because
those are outside the measured terrain operation. Its binary size is recorded
but is not compared as though it were a second complete game. Results remain
measurement evidence—not a general “faster than C” or zero-cost claim—and the
required Linux GCC/Clang lanes remain the publication authority.

Raylib 6.0's pinned software readback has one backend-specific byte convention.
Its software `swReadPixels` path already returns top-down BGRA bytes, while the
shared screenshot helper assumes bottom-up RGBA and flips them again. The host
runner converts only those memory/software captures back to ordinary top-down
RGBA before visual checks, telemetry decoding, and artifact upload. A focused
four-color fixture locks the direction and channel conversion. Desktop images
are never converted, and no gameplay or expected colors change. Linux CI keeps
the resulting renderer-scoped image and semantic report as review evidence;
this is not yet a checked-in exact-pixel golden.

The memory platform has one other explicit boundary: pinned Raylib 6.0 does
not implement `SetWindowSize` there. The runner therefore rejects the
`resize-layout` pilot before compilation instead of spending a full build and
then accepting the unchanged framebuffer. Live resize remains a desktop/Xvfb
check. Other deterministic pilots continue to use the display-free software
backend.

The Linux headless job has isolated GCC and Clang variants. Both compile every
generated C file and the final link with AddressSanitizer, which detects invalid
memory access, and UndefinedBehaviorSanitizer, which detects invalid C
operations such as bad shifts. Recovery is disabled, frame pointers stay
available for useful stack traces, and leak detection is enabled. The report's
`native.sanitizers` array makes that profile reviewable. The checksum-verified
Raylib static library is executed under the sanitizer runtime but is not itself
rebuilt with instrumentation in this slice; the claim is deliberately limited
to instrumented generated C linked to and running through real Raylib.

The sanitized pilot runs in the `pilots` part of the headless workflow, a
separate job beside the renderer comparison. After each compiler completes both
`move-jump-edit` runs, that part uploads the JSON report and the frame before
it starts the reloadable journey. Look for
`caxecraft-sanitized-pilot-linux-gcc` or
`caxecraft-sanitized-pilot-linux-clang` in the run's artifacts. Those files
remain available if the journey later times out.

### Why this carrier is temporary

The colored strip is acceptable for one small final observation because all of
its behavior is written in Haxe, compiled through haxe.c, removed from release
builds, and carried by Raylib APIs the game already proves. It adds no hidden C
helper, file path, port, socket lifecycle, JSON runtime, or second gameplay
implementation. It also forces the native graphical test to prove that a
complete frame really reached the framebuffer.

It would be a poor general control protocol. It has little bandwidth, spends
framebuffer pixels, depends on capture timing and display scale, and cannot
carry interactive requests back into the game. Adding more colored words would
make the test harder to understand without improving the compiler. The strip
therefore freezes at this bounded version and must not become the console,
CaxeTest language, save format, or live agent bridge.

| Carrier | Useful property | Cost or risk | Decision |
| --- | --- | --- | --- |
| framebuffer strip | works through the already admitted Haxe/Raylib path and proves a rendered frame | low bandwidth and tied to graphics | keep only for the current one-shot bootstrap |
| Haxe standard output | simplest final structured report; the launcher already owns the child process | needs strings, framing, and limits | implemented for checkpoint world observations; final telemetry replacement remains open |
| Haxe standard input/output pipes | private two-way channel with no port, firewall, discovery, or remote bind | needs framing, limits, backpressure, and clean end-of-file behavior | preferred live agent transport when the runner launches the game |
| Haxe file output | easy to inspect after a crash | introduces paths, stale files, permissions, and atomic-write policy | use for ordinary evidence/save artifacts after filesystem support, not live control |
| loopback socket | permits attaching to an existing process or multiple tools | port allocation, authentication, firewall, timeout, and platform socket policy | add only if a real attach/multi-client need justifies it |

The preferred live path is therefore a versioned, length-bounded protocol over
the child process's inherited standard input and output. The encoder, decoder,
command dispatch, and observations stay Haxe. A host runner may remain Python
because it launches compilers and processes, but it cannot own or duplicate game
semantics. `haxe_c-8al` owns standard Haxe streams, `haxe_c-0bx` owns general
JSON support if JSON Lines remains the selected message spelling, and
`haxe_c-xge.19.8.1` owns the disabled-by-default Caxecraft agent bridge. A
Caxecraft-specific C function or application-owned `extern` shim is explicitly
not an alternative.

## JSON world observations

A runtime Piloscript checkpoint now produces one `CAXECRAFT_AGENT_OBSERVATION`
line. The line contains a versioned JSON object from the committed game state.
The host copies this object into the pilot report. The host does not calculate
gameplay results.

The object reports the current screen, level, objective, dialogue, journal,
player position, heading, health, breath, hotbar, crosshair target, and recent
events. It also reports nearby actors, companions, and mechanisms within 12 blocks. A
clipped 7-by-7 floor list gives the agent a small navigation view.

### The floor list

Each entry of `terrain` describes one column of blocks near the player:

```json
{"x":11,"z":5,"floorY":4,"material":"grass"}
```

`floorY` is the first solid block, searched down from one block above the
player's feet. A tree crown or a roof above the player is therefore not reported
as the floor. In this table, the player's feet are in the cell `y = 5`:

| Place | `floorY` | Meaning |
| --- | --- | --- |
| Level ground, also below a tree or roof | 4 | The player can walk there. |
| One step up | 5 | The player can jump there. |
| Wall | 6 | The search starts inside a solid block. |
| On a bridge made of blocks | 4 | The deck. For a player in the river below it, the list shows the river bed. |
| Water | the bed | The entry also has `"water":true`. |
| No solid block | -1 | Open drop; `material` is `air`. |

`"water":true` means that water lies directly on the floor. Dry entries do not
have this field.

The list has two limits. It knows blocks only: a plank bridge or a gate is an
object, so look for it in `nearby`, which also gives its state. The list also
shows the floor behind a wall, although the player cannot see it.

Observations have `schemaVersion` 2. Version 1 had `surfaceY`, the highest block
of the column, which was often a tree crown. An error reply is a separate record
and still has `schemaVersion` 1.

Each checkpoint JSON object names its matching framebuffer capture. The JSON
explains what the game knows. The image remains the authority for appearance,
layout, animation, and other visual results.

The ordinary checkpoint path still reads one complete Piloscript and exits at
its bounded final frame. The live path uses the same parser and action
vocabulary:

```sh
npm run caxecraft:play -- \
  --agent-session \
  --raylib-configuration memory-software
```

The command prints one initial `CAXECRAFT_AGENT_RESPONSE` line. Then it accepts
one JSON envelope per standard-input line:

```json
{"piloscript":"PILOSCRIPT 1\nname agent-session-1\nframes 3\naction 0 interact\nend\n"}
```

The host copies the Piloscript bytes into one confined staged request file. The
running Haxe game checks this file at 20 Hz. It accepts a changed batch only
after the normal parser validates its size, name, actions, frames, and optional
inspection radius.

Each batch produces one final host response. Native observations carry a
Boolean `terminal` field: `false` marks an intermediate `capture` checkpoint,
and `true` marks completion of the batch, not termination of the game. The host
validates intermediate observations and waits for the final one before it
returns control. Observation sequence numbers must increase throughout the
session. A missing completion marker, stale sequence, unexpected screenshot
name, or incomplete response fails the batch instead of returning a checkpoint
as its result. Ordinary checkpoint runs retain their existing screenshots.

A session never plays a sound. When a player would hear one, the reply has a
`soundCues` list with the names in order, for example `["mine", "pick-up"]`.
The list is absent when there was no sound.

For the memory-software renderer, the host corrects the known Raylib row and
channel convention before it publishes each response. The screenshot path can
therefore be reviewed directly. Desktop captures do not use this conversion.

This request file is a private transitional carrier. It exists because typed
Haxe standard input is not available in the current compiler slice. Bead
`haxe_c-8al` owns that stream support. Bead `haxe_c-xge.19.8.1.1` must replace
the request file with inherited standard input when the stream support lands.
The JSON observation schema and Piloscript meaning do not depend on this
carrier.

Add `inspect-radius 0` through `inspect-radius 6` to a request for a smaller or
larger floor list. The radius remains bounded and never requests the complete
world. Use `action 0 quit` in the final batch to close the game through its
normal input path.

In Pause and in a question, `menu-next` chooses the other button and `menu-confirm`
presses the chosen one. The first button is the safe one and is chosen first. `pause`
and `capture` give the safe answer. The events of an observation name an open question:
`question:leave-level`, `question:close-game`, or `question:erase-building`. Its second
answer works after eight frames. `ask-close` is the letter Q, which asks first; `quit`
never asks. The event `defeat-panel` means that the player can return with `interact`.

In My Worlds and the editor, `menu-next` moves to the next control,
`menu-confirm` presses it, and `pause` goes back. On the title and in My Worlds,
`change-language` selects the next language. The observed screen names are
`my-worlds` and `editor`. A session starts without saved worlds, in an isolated
folder. To keep worlds between sessions, add `--user-folder <directory>`.

Add `--agent-record-dir <empty-directory>` to preserve each accepted batch.
The host writes the exact validated bytes as numbered `.piloscript` files. Each
file remains independently reloadable and reviewable. The host does not merge,
rewrite, or interpret its actions.

## Why the native path has one compile-time condition

Interactive releases must contain no scripted-input channel. The application
therefore makes one compile-time provider choice:

- an ordinary build samples `RaylibGameInput` into `GameInputFrame`;
- a build with the internal `caxecraft_pilot` define asks `PilotScript` for
  the current closed engine-test action or asks the validated runtime
  Piloscript for a content-journey action.

Haxe removes the inactive branch before haxe.c sees the program. This is an
appropriate `#if` boundary: it selects a test adapter with different external
inputs; it does not duplicate movement, world, inventory, or rendering rules,
and there is no per-frame target test in generated C. The damaged recovery
fixture is selected at this same boundary and is removed from ordinary builds;
it is not a hidden user command or duplicated health rule. The provider
immediately projects to common scalar intent so the native loop adds neither an allocated
input object nor interface dispatch.

The broader conditional-light adapter experiment is tracked by
`haxe_c-xge.34`. A future source-set or composition-root design may localize
this choice further, but it must retain the important property that ordinary
builds contain no pilot behavior.

## Why named scripts come before live IPC

Inter-process communication (IPC) means a runner sends commands while the game
is running and receives observations back. The live session now provides this
loop. The named scripts remain the first authority:

- the action vocabulary and ordering are closed and typed;
- no JSON parser, socket, port, queue, or timing race can obscure an input bug;
- the complete input is known before launch and is easy to reproduce; and
- CI can establish deterministic semantics before transport is introduced.

The live adapter translates validated messages into this same intent
vocabulary. It does not implement gameplay or interpret campaign content.

The pilot is not the cutscene system either. A cutscene is shipped CaxeFlow
content that sequences authorized world/presentation actions and defines its
skip result. A pilot supplies player input such as start, advance, or skip and
then observes the real cutscene result. They may share the fixed clock and
engine driver, but never the same script authority or story source.

## Current evidence and remaining work

The target-neutral probe runs under pinned Haxe Eval in two installed locales.
It proves exact repeated samples, every action/checkpoint, hotbar intent,
permanent bounded quit, and absence of C/Raylib/untyped leakage.

Native pilot tooling compiles through production `--custom-target c` and
validates the declared selective `hxrt` plan. It builds pinned Raylib, stages
hash-verified assets, and checks the real RGBA framebuffer and versioned state
record. Ordinary native pilots require equal reports and clean exits across
two runs. Generated-C checks retain texture load/validity/unload ownership rules.
An empty runtime plan belongs to focused runtime-free fixtures, not the managed
game as a whole.

The renderer acceptance gate is implemented, but its latest full-game native
observations and static coverage remain pending on `haxe_c-rl9u`. The normal
120-second Haxe build budget remains pending on `haxe_c-xty2`. Focused host tests
check the gate's acceptance logic; they do not establish these game results.

The Linux desktop workflow runs `resize-layout` with the optimized game
under Xvfb, a virtual display. The pilot opens the title screen, resizes
the window to 960×540, and captures the resized frame. Open
`caxecraft-pilot-linux-gcc` for the JSON report and
`caxecraft-pilot-resize.png`. For a local launch check, use `--smoke`.

A macOS desktop executable also needs access to the logged-in graphical
session. A normal Terminal window has that access. A background automation
shell may not: GLFW then reports that it could not initialize the platform
before any gameplay frame exists. Treat that message as a launcher/environment
failure, not as a blank-frame game result. Use `--build-only` for a headless
local compile/link check, run the pilot from a normal Terminal for local visual
evidence, or use the Linux Xvfb lane for unattended graphical evidence.
