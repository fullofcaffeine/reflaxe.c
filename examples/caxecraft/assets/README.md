# Caxecraft art pack

This directory contains the first original Caxecraft visual-design pack and the
third-party game font. The
native game now packages and loads the title panorama, wordmark, HUD atlas,
base and Adventure item atlases, entity atlas, base and Adventure terrain
atlases, and voxel world props. Props can use separate model files for their
idle, transition, and active frames. The Adventure character atlas and the Ivvy
atlas are packaged too. The Ivvy atlas has more poses than the game shows: her
collar, her finds, and her pointing pose wait for later work. The cutscene-editor
atlas remains a design input: its presence is not evidence that the native game
uses its icons. The
complete scope is described by the
[game design document](../../../docs/caxecraft-game-design.md) and
[domain design](../../../docs/caxecraft-domain.md).

`manifest.json` is the machine-readable authority for every asset byte, size,
atlas grid, semantic cell name, source record, and
rights record. Validate it offline with:

```bash
python3 examples/caxecraft/check_assets.py
```

The larger raster originals were produced with the built-in OpenAI image-generation
workflow and selected through human review. The checked-in PNGs are explicitly
classified as primary design-source inputs, licensed under the repository's
`GPL-3.0-only` license; their interactive creation history is provenance, not a
byte-regeneration command. Online generation is never part of a clean build.
Any future resize, packing, compression, conversion, or runtime-ready derivative
must have deterministic source-to-byte regeneration. One such step is done: the
packaged PNG files were packed again without loss, because the image tools use
fast settings and the package has a 15 MiB limit. Repeat it after each new PNG:

```bash
python3 examples/caxecraft/recompress_png.py FILE...
python3 examples/caxecraft/recompress_png.py --same-pixels-as REVISION FILE...
```

The first command packs again only when every channel of every pixel, alpha
included, stays equal. It prints the new length and SHA-256. Put the digest in
`assets/manifest.json`, put both values in `caxecraft.package.json`, and run
`npm run caxecraft:content:refresh`. The second command proves that the files
still have the pixels and metadata of an earlier Git revision.

 `haxe_c-xge.15` still owns
those derived-asset tools, runtime sampling/lifetime decisions, visual goldens,
Git/LFS growth policy, and human review before these assets can be called
shipped art. The primary runtime files need no regeneration recipe because
packaging copies the hash-verified primary bytes without changing them.

## The game font

`fonts/` holds the only third-party work in this pack: the regular weight of
Atkinson Hyperlegible and its licence text (SIL Open Font License 1.1). The font
bytes are unmodified. `docs/specs/third-party-provenance.json` records the exact
source, and the manifest gives both files their own rights record. The licence
permits sharing the font only together with its text, so both files are packaged.
`check_assets.py` reads the font tables and proves that the font has every letter
that the game loads and that the shipped texts use.

## Small pictures drawn in Haxe

`atlases/running-boot.png` is the mark that the game shows beside the hotbar while the
player runs. `atlases/flying-wing.png` stands in the same place while the player flies in
Creative. `atlases/editor-icons.png` holds the eight marks on the editor's buttons.
`tools/CaxecraftPictures.hx` is their editable source: each letter there is
one dot of a picture. The tool always writes the same bytes. After a change, put the
new length and digest where the section above says, and use these commands:

```bash
npm run caxecraft:pictures:refresh
npm run caxecraft:pictures:check
```

## Sounds

`sounds/` holds eight short original effects. The game itself starts `place`,
`mine`, `pick-up`, `menu`, and `goal`. A level starts `mark-lights`,
`marks-go-out`, and `vault-gate-opens` with an `effect` action; the list `effects`
in `cues.json` connects the content ID of an effect with its sound. No recording and no other
game's sound was used.

`sounds/cues.json` is the editable authority. For each cue it gives the file, the
volume, the shortest time between two starts, the visible sign for a player who
does not hear it, and the **recipe**. The Haxe source in
`tools/CaxecraftSounds.hx` turns a recipe into a WAV file:

| Recipe setting | Effect |
| --- | --- |
| `milliseconds` | length of the sound |
| `startHertz`, `endHertz` | pitch at the start and the end; a rise sounds happy, a fall sounds heavy |
| `tone`, `noise` | amount of clear tone and of rough noise, 0 to 256 |
| `brightness` | how sharp the noise is, 1 (dull) to 256 |
| `attackMilliseconds` | time to full strength; a longer attack sounds softer |
| `peak` | loudest sample; 12,000 is common here |

To change a sound, edit its recipe and run:

```bash
npm run caxecraft:sounds:refresh
npm run test:caxecraft-sound
```

The first command writes the WAV files, updates their digests in `manifest.json`
and `caxecraft.package.json`, and checks every limit. The synthesizer uses only
whole numbers, so each computer writes the same bytes.

The limits are a careful project choice for children and small speakers. They
are not a hearing standard. Each file is mono, 16-bit, and 22,050 Hz:

- the peak is at most -8 dBFS, and -12 dBFS for the menu (**dBFS** counts
  decibels below the loudest value that a file can hold);
- the loudest 50 ms have an average level from -26 to -12 dBFS;
- the sound needs at least 4 ms to become loud, and starts and ends at zero, so
  it does not click;
- at most 10 percent of the energy is above 4 kHz and 60 percent below 200 Hz.

Each sound has a record in `manifest.json` with its purpose, tool, input, date,
rights, and review. The record's `review` starts as `pending`. A person listens
and writes `keep`, `change`, or `remove`. New bytes always reset the review to
`pending`.

## Voxel world props

The files below `models/` are original voxel props. They include the forge
relay, gate winch, field note, and four route-glyph stones with illuminated
interaction states. The vault has a gate (`vault-gate-wave.vox`) and a dark and a
lit wave sign (`vault-wave-dark.vox`, `vault-wave-lit.vox`). Three solid boundary
treatments follow: a thicket, a root fan, and a mossy boulder. The `.vox` files
use the MagicaVoxel 150 format. Raylib reads this standard format directly.

The Haxe source in `tools/CaxecraftVoxels.hx` is the editable authority. It
defines each colored cell in a 32×32×32 volume. The `.vox` files are generated
game assets. They do not contain hidden LLM state.

The workflow has two separate parts:

1. A person or an agent designs the shape, colors, scale, and silhouette.
2. The Haxe builder converts that exact source into the same `.vox` bytes.

An LLM can help with the first part, but it is not required. The second part is
fully deterministic and does not use a network connection or image model.

Regenerate all files with:

```bash
npm run caxecraft:voxels:refresh
```

Make sure that the checked-in files match the Haxe source with:

```bash
npm run caxecraft:voxels:check
npm run test:caxecraft-assets
```

The first command rebuilds each model in memory and compares its exact bytes.
The second command checks its dimensions, hash, source record, and package
inventory. Update `manifest.json` after an intentional asset change.

Use these steps for a new prop:

1. Start with a clear purpose and a readable outline from several angles.
2. Use broad voxel forms before small surface details.
3. Keep important colors in one reviewed palette.
4. Put the model path and world bounds in reloadable content.
5. For an interactive prop, give each meaningful state a visibly different
   animation clip. Show a physical action, a clear light or color change, and
   a final pose that remains visible. A reset clip must restore the idle pose.
6. Keep a 2D atlas cell for the HUD or a bounded load-error fallback.
7. Review the result from a real gameplay camera before publication.

Do not extrude every sprite pixel into a cube. That process usually creates a
flat slab with noisy edges. Treat the sprite as a reference, then author a real
volume with a useful side and back silhouette.

### Voxel frame animation

Reloadable content can define a one-shot clip as a list of complete `.vox`
models. Each frame also gives its duration in committed simulation ticks.

```json
"model": {
  "frames": [
    { "path": "assets/models/forge-relay.vox", "durationTicks": 3 },
    { "path": "assets/models/forge-relay-switching.vox", "durationTicks": 3 },
    { "path": "assets/models/forge-relay-active.vox", "durationTicks": 1 }
  ],
  "cellsPerAxis": 32
}
```

The generic animation player starts a clip when it observes an object-state
change. It advances the frames with the fixed game clock and holds the final
frame. A pause therefore stops the animation. A display-frame rate change does
not change its speed.

The first observation of a loaded level shows the final frame for its current
state. This rule prevents every active switch from replaying when a player
enters a level. A new state change starts the selected clip from its first
frame.

Content owns the frame paths, order, and durations. The engine owns playback
and model resources. CaxeFlow owns the object state and collision, so a visual
frame never delays or changes gameplay.

Use complete models for short prop actions. They give each frame a clear and
reviewable shape. A future character system can add rigid parts or a skeleton
when a real animated character needs that extra structure.

The pack deliberately contains no official Haxe logo binary. The Haxe branding
page makes marks downloadable and governs visual use, but the reviewed page did
not state an SPDX redistribution license. A future “built with Haxe” badge needs
explicit permission/provenance review first. The current engineering wordmark
and future Haxeforge tool must remain original Caxecraft designs, not altered or
embellished Haxe marks.

The Ivvy atlas was visually inspired by a private user-provided photograph of
the family's Siamese cat. Repository evidence proves that the photograph, its
path, and identifying metadata are not included in or distributed from this
repository. Only the original stylized output and a deliberately non-identifying
reference description are checked in.

All atlases use row-major coordinates from the top left. The validator pins the
exact semantic cell order, the complete asset-directory file set, and a minimal
PNG metadata profile containing only sRGB intent and pixel dimensions. Future
Item icons are named by the content pack and drawn by `AuthoredItemRenderer`, so
a new item can use any declared cell without a Haxe change. Material and face
mappings are centralized in `TerrainAtlas`; adding a used terrain cell requires
updating that presentation table and the manifest-owned semantic order rather
than scattering integer rectangles through gameplay.

`atlases/cutscene-editor.png` is the design source for the planned visual
cinematic tools. Its 16 cells cover camera placement and movement, shot
transitions, waits, actor staging, dialogue, music/effects, branching, and
skip. It is deliberately classified as design-only until the public editor
selects those cells through a typed presentation table and native UI tests.
