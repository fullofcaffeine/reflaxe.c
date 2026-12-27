# Pictures of the front page

These files are used by the repository's main [README](../../README.md).

- `reflaxe-c-mark.svg`, `reflaxe-c-logo-light.svg`, and
  `reflaxe-c-logo-dark.svg` are the logo: a block shaped like the letter C, with
  a small finished cube inside. They are original drawings made for this
  repository. All letters are plain lines, so no font is needed or included.
  "Light" and "dark" name the page behind the logo.
- `caxecraft-nia.jpg`, `caxecraft-ivvy.jpg`, `caxecraft-sign.jpg`,
  `caxecraft-ceesh.jpg`, and `caxecraft-forge.gif` show the real game, drawn
  off-screen at 1280x720 from the first level, and then made smaller. They are
  not mock-ups. The art inside them is listed in the
  [Caxecraft asset manifest](../../examples/caxecraft/assets/manifest.json).
- `caxecraft-build.jpg`, `caxecraft-say.jpg`, `caxecraft-rule.jpg`, and
  `caxecraft-world.jpg` show the real editor and the real game, drawn off-screen
  at 1280x720 and then made 960 wide. A script wrote the small world in them;
  nobody built it by hand in the editor. A few extra lines in a separate copy of
  the game chose the view, opened the page, and placed the block outline.
- `caxecraft-editor-*.jpg` are drawings of the level editor, not pictures of
  the running game. The front page does not use them.

Take new pictures when the first level, the font, or the screen layout changes,
so that the front page shows the game you can start.

There is no command for the four editor pictures yet. To take them again:

1. Make a separate copy of the repository, so that no extra line can reach a
   commit.
2. Write a small level with a house, a garden wall, a gate, Nia, and one rule:
   when the player talks to Nia, she speaks and the gate opens. Give it the size
   64 x 16 x 32, like the level of New World.
3. In the copy, let the editor open this level, choose the view and the page, and
   call `TakeScreenshot`.
4. Build and run the copy with
   `npm run caxecraft:play -- --pilot editor-shell --raylib-configuration memory-software`.
   This needs no window. The raw pictures are upside down, with red and blue
   exchanged; correct both.
5. Look at each picture, and make it 960 wide.
