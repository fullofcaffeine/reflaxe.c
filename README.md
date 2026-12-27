<h1 align="center">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="docs/images/reflaxe-c-logo-dark.svg">
    <img src="docs/images/reflaxe-c-logo-light.svg" alt="reflaxe.c" width="460">
  </picture>
</h1>

<p align="center">
  <strong>Write friendly Haxe. Get C that you can read.</strong>
</p>

<p align="center">
  <a href="#see-the-c-you-get">See the C</a> ·
  <a href="#caxecraft-a-game-that-tests-the-compiler">Play the game</a> ·
  <a href="docs/capabilities.md">What works today</a>
</p>

<p align="center">
  <img src="docs/images/caxecraft-forge.gif" alt="Caxecraft: the player asks the forge for a bridge, the bridge appears over the river, and the player walks across" width="720">
</p>

<p align="center"><em>
  Caxecraft, the voxel game in this repository. Its rules, world, and app are written in Haxe,<br>
  compiled to C11 by reflaxe.c, and drawn with Raylib.
</em></p>

> [!NOTE]
> This is an experiment, and there is no supported release.
> [State of the project](#state-of-the-project) says what works.

reflaxe.c compiles [Haxe](https://haxe.org), a typed high-level language, to
C11 that you can read. It is a [Reflaxe](https://github.com/SomeRanDev/reflaxe)
target: it works inside the normal Haxe compiler and its build files.

C runs almost everywhere, but it takes much care to write by hand. Here you
write most of a program in ordinary Haxe. Where it matters, you can go as close
to C as you need.

## See the C you get

This is the whole [`examples/hello`](examples/hello/) program:

```haxe
class Main {
	static function main():Void {
		Sys.println("Hello from hxc");
	}
}
```

And this is the C that the compiler writes for it, taken from the
[checked-in output](examples/hello/expected/src/program.c):

```c
#include "hxc/program.h"

void hxc_Main_main(void)
{
  if (hxc_io_println((hxc_string){ (const uint8_t *)"Hello from hxc", 14, true, NULL }) != HXC_STATUS_OK)
  {
    abort();
  }
  return;
}

int main(void)
{
  hxc_Main_main();
  return 0;
}
```

You can still find your class and your function. Only the small runtime parts
that this program needs are added.

Try it with Node.js 20 or newer, Python 3, and GCC or Clang:

```sh
npm ci
python3 examples/hello/run.py
```

## What you get today

| What you get | What is true today |
| --- | --- |
| Less to read and write, for people and AI agents | In [three small programs](docs/haxe-next-to-c.md), the Haxe took 33 to 56 percent fewer tokens than the C. Tokens are the units that AI models read and write. Three samples, not a rule. |
| Errors that a person or an agent can act on | Forget one case of an `enum` in a `switch`, and the build stops ([example](docs/haxe-next-to-c.md#loot)). Unsupported code stops it too, with a stable error code and a source position, and no C is written. Where that rule fails, we treat it as a compiler bug. |
| Code that travels | The same samples gave the same results in C, JavaScript, Python, and PHP, and through our [Rust](https://github.com/fullofcaffeine/reflaxe.rust) and [Go](https://github.com/fullofcaffeine/reflaxe.go) compilers. Checked by hand, once. |
| Costs in plain sight | A build report lists each runtime helper in your program and why it is there. |

Plain C is still the better choice for a library that is already good C, or when
you must control every line. For C++ libraries, choose
[hxcpp](https://github.com/HaxeFoundation/hxcpp), the mature Haxe compiler for
C++: here, a C++ library first needs a C wrapper (`extern "C"`).
[The comparison](docs/haxe-next-to-c.md#reflaxec-next-to-hxcpp) sets our goals
beside it and says which of them work today.

## Two profiles: comfortable, or close to C

Ordinary Haxe keeps its meaning in the default `portable` profile. Where C
itself matters, the `c.*` types name the C struct, header, or pointer that you
mean. The [typed C guide](docs/typed-c-authoring.md) shows how.

The `metal` profile is stricter, not faster. Both profiles take the same path
to C, and `metal` also warns at each place that needs a runtime helper. A
separate setting says which helpers a build accepts:

- `auto` adds each helper that the program needs.
- `minimal` refuses some helpers. Today it refuses only exception handling.
- `none` refuses every helper.

```sh
node_modules/.bin/haxe --cwd examples/hello build.hxml \
  -D reflaxe_c_profile=metal -D hxc_runtime=none --custom-target c=_build/c
```

This build stops on purpose: printing a line needs a helper. Without
`-D hxc_runtime=none`, the C project appears in `examples/hello/_build/c`. The
[configuration guide](docs/configuration.md) explains every setting.

## Caxecraft: a game that tests the compiler

A compiler can pass small tests and still fail on a real program. So this
repository also contains a real one: [Caxecraft](examples/caxecraft/), a small
voxel adventure with its own story, puzzles, and level editor. When the game
finds a gap in the compiler, we fix the compiler, not the game.

<table>
  <tr>
    <td width="50%"><img src="docs/images/caxecraft-nia.jpg" alt="Nia tells the player that Browser took Princess Ceesh and all the plans"></td>
    <td width="50%"><img src="docs/images/caxecraft-ivvy.jpg" alt="Ivvy the cat walks through the grass; a line says that Ivvy comes with you"></td>
  </tr>
  <tr>
    <td align="center">Nia has bad news: Browser took Ceesh.</td>
    <td align="center">Ivvy the cat comes along.</td>
  </tr>
  <tr>
    <td><img src="docs/images/caxecraft-sign.jpg" alt="A sign of Browser, the grumpy T-Rex king, beside a broken bridge"></td>
    <td><img src="docs/images/caxecraft-ceesh.jpg" alt="Ceesh speaks to the player beside the finished bridge"></td>
  </tr>
  <tr>
    <td align="center">Browser, the grumpy T-Rex king, left a sign.</td>
    <td align="center">Ceesh calls after the forge builds the bridge.</td>
  </tr>
</table>

```sh
npm ci
npm run caxecraft:play -- --allow-network
```

You also need CMake, and Ninja or Make. On Linux you need the OpenGL and X11
development packages too. The first start downloads Raylib and Raygui, then
compiles them and the whole game, so it takes several minutes.
After that, `npm run caxecraft:play` is enough.

### Build your own world

Caxecraft has a level editor that is designed for children from 8 years. Choose
**My Worlds** on the title screen, build something, press Play, and stand inside
it.

<table>
  <tr>
    <td width="50%"><img src="docs/images/caxecraft-build.jpg" alt="The editor: a wooden house in a garden, a row of blocks to choose from, and Ivvy the cat with a hint"></td>
    <td width="50%"><img src="docs/images/caxecraft-say.jpg" alt="The editor: Nia and the page with the sentences that she says"></td>
  </tr>
  <tr>
    <td align="center">Build with blocks.</td>
    <td align="center">Give Nia her words.</td>
  </tr>
  <tr>
    <td><img src="docs/images/caxecraft-rule.jpg" alt="The editor: rule cards that say when I talk to Nia, then she speaks and the garden gate opens"></td>
    <td><img src="docs/images/caxecraft-world.jpg" alt="The same world in the game, with Nia beside the closed gate"></td>
  </tr>
  <tr>
    <td align="center">Make a rule.</td>
    <td align="center">Play it.</td>
  </tr>
</table>

- **Four big tools** with pictures: Hand, Blocks, Dig, Things.
- **Ivvy the cat** says what a click in the world does, or what went wrong. Undo
  takes back one step at a time.
- **Rules read like sentences:** when I talk to Nia, then the gate opens.
  Programs work with the same idea.
- **English and Spanish**, and your worlds stay apart from the game's levels.

A level is a readable text file, so developers and agents can change it too: see
the [creator guide](docs/caxecraft-modding.md) and the
[editor guide](docs/caxecraft-editor.md). The editor is written in Haxe and
becomes C, like the rest of the game.

## State of the project

Today the compiler accepts functions and control flow, classes and interfaces,
enums, and bounded forms of strings, arrays, and generic functions. It can call
a C library through typed declarations. That is enough to build Caxecraft. Most
of the Haxe standard library is still missing, and there is no stable C
interface for other programs yet.

The [capability table](docs/capabilities.md) names each part, its state, and
its limit.

### Where this is going

Our goal is to become the best way to write C without writing C by hand, for
people and for AI agents. That is a goal, not a result. These steps come next:

- **C that reads and runs like handwritten C.** Your names and functions are
  already there, but so are extra variables and checks. We have not measured
  speed, memory, or size against handwritten C yet.
- **More places to play.** Caxecraft runs on macOS and Linux. On Windows, our
  tests generate its C but do not build or run it yet. Android with touch is
  planned.
- **A native compiler.** Today the compiler runs inside Haxe. Later it may
  become a native program through
  [hxhx](https://github.com/fullofcaffeine/hxhx), our Haxe compiler written in
  Haxe; the normal Haxe compiler stays supported.

## Find your way

| You want to | Start here |
| --- | --- |
| Play the game | [Caxecraft guide](examples/caxecraft/) |
| Build a world | [Creator guide](docs/caxecraft-modding.md) |
| Compare Haxe with C | [Haxe next to C](docs/haxe-next-to-c.md) |
| Write code close to C, or use a C library | [Typed C guide](docs/typed-c-authoring.md) |
| Understand the compiler | [Architecture](docs/architecture.md) and the [documentation map](docs/README.md) |
| Contribute | [Contributing](CONTRIBUTING.md), [Security policy](SECURITY.md), [Agent rules](AGENTS.md) |

## License

Repository-owned source is licensed under [GPL-3.0-only](LICENSE).
[Third-party notices and provenance](THIRD_PARTY_NOTICES.md) has the terms for
the C that the compiler generates, for the runtime parts in your program, and
for code from other projects.
