# Third-party notices and provenance

`reflaxe.c` repository-owned source is licensed under
[`GPL-3.0-only`](LICENSE). This document is an engineering provenance
inventory, not legal advice. An external tool listed here is not thereby part
of a `reflaxe.c` distribution.

The machine-readable source of truth for distribution-sensitive compiler and
runtime provenance, last verified on 2026-09-01, is
[`docs/specs/third-party-provenance.json`](docs/specs/third-party-provenance.json).
It distinguishes tools used to build or validate the project from source and
binaries actually redistributed with it.

## Current upstream inventory

| Component | Current use and provenance | Upstream license | Included here? |
| --- | --- | --- | --- |
| Reflaxe | Compiler framework dependency by `SomeRanDev`. Version `4.0.0-beta`, commit `73a983112e039daad46b37912ab238df6bf0cf53`, Git tree `05ab4abc670b6e3ed5424e78c622b92979b5affb`; the selected 62-file compiler bundle and two target-owned patches to `ReflectCompiler.hx` (a rebuild-path diagnostic and typed-since-publication tokens) are independently SHA-256 locked and described in `toolchain-lock.json`. | [MIT](vendor/reflaxe/LICENSE) | Compiler-only source is vendored under `vendor/reflaxe`; it is not linked into generated programs and is not an `hxrt` runtime feature. |
| Lix | Scoped Haxe toolchain and library resolver. npm package `17.0.2` is locked by exact registry integrity. | [MIT](https://github.com/lix-pm/lix/blob/v17.0.2/LICENSE) | No Lix source or binary; `npm ci` installs it as a development tool. |
| Gitleaks | Repository secret scanner `8.30.0`, source revision `6eaad039603a4de39fddd1cf5f727391efe9974e`; CI verifies the official Linux x64 release archive against SHA-256 `79a3ab579b53f71efd634f3aaf7e04a0fa0cf206b7ed434638d1547a2470a66e` before execution. | [MIT](https://github.com/gitleaks/gitleaks/blob/6eaad039603a4de39fddd1cf5f727391efe9974e/LICENSE) | No Gitleaks source or binary; it is an external development/CI tool. |
| Haxe Formatter | Repository source formatter `1.18.0`, source revision `93ba289893d515614298f4ce7cee8619c31b420c`. | [MIT](https://github.com/HaxeCheckstyle/haxe-formatter/blob/93ba289893d515614298f4ce7cee8619c31b420c/LICENSE) | No formatter source or binary; contributors and CI install it as an external development tool. |
| Haxe compiler | External build tool. The accepted language contract is Haxe `5.0.0-preview.1`, tag commit `2c1e544e0a2c7524ef4c8e103f1b0580362ea538`. | [GPL-2.0-or-later](https://github.com/HaxeFoundation/haxe/blob/2c1e544e0a2c7524ef4c8e103f1b0580362ea538/src/typing/typeload.ml) for compiler source | No compiler source or binary. |
| Haxe standard library | Source basis for the C target `_std` surface, Haxe `5.0.0-preview.1`, tag commit `2c1e544e0a2c7524ef4c8e103f1b0580362ea538`. The adapted `haxe.io.Bytes` declaration comes from `std/eval/_std/haxe/io/Bytes.hx`; its exact repository content and upstream path are recorded in the per-file ledger. | [MIT](https://github.com/HaxeFoundation/haxe/blob/2c1e544e0a2c7524ef4c8e103f1b0580362ea538/extra/LICENSE.txt); retained text in [`LICENSES/HAXE-STDLIB-MIT.txt`](LICENSES/HAXE-STDLIB-MIT.txt) | One derived declaration surface is included at `std/c/_std/haxe/io/Bytes.hx`; it contains no target implementation or generated-program runtime code. |
| LLVM/Clang tooling | External syntax/ABI authority planned for bindgen and layout validation. The tool version remains to be selected; license evidence was observed at upstream revision `c4830afdbbc7b16a52a05d6a5b56e6c3fc14fb98`. | [Apache-2.0 WITH LLVM-exception](https://github.com/llvm/llvm-project/blob/c4830afdbbc7b16a52a05d6a5b56e6c3fc14fb98/LICENSE.TXT) | No LLVM/Clang source or binary. |
| Meson | Generated build-adapter validation tool `1.11.1`; CI installs the PyPI wheel only after checking SHA-256 `9b3a023657e393dbc5335b95c561337d49b7a458f5541e47ec44f2cc566e0d80`. | [Apache-2.0](https://github.com/mesonbuild/meson/blob/1.11.1/COPYING) | No Meson source or binary; it is an external development/CI tool. |
| raylib | Native framework dependency for RaylibHx/Caxecraft integration evidence. Release `6.0` (`6.0.0`), commit `dbc56a87da87d973a9c5baa4e7438a9d20121d28`; the immutable commit archive is SHA-256 `81b06ce7c19cf3b634b0271c23c361ba6ad8bf45fb8b036abbfeb4260ec1e126`, and the complete extracted source tree is independently content-locked by `raylib-provisioning-lock.json`. Builds apply the locked patches in `scripts/raylib/patches/` to a private copy, so the library in a finished program is an altered Raylib. | [Zlib](https://github.com/raysan5/raylib/blob/dbc56a87da87d973a9c5baa4e7438a9d20121d28/LICENSE) | No raylib source or binary is included. CI provisions it as a separately supplied native application dependency; importing RaylibHx selects no `hxrt` feature. |
| Atkinson Hyperlegible | Font that the Caxecraft example draws its text with. Version `1.006`, regular weight, from the Google Fonts repository at commit `5e5a3e04a1af8effa6e5708e4e963a49faff93ab`; the font file is SHA-256 `7fb917c89019896d0b52ee84b7cbb3304c18cb90b19a62f5e32712bd23e97669`. Copyright 2020 Braille Institute of America, Inc. The licence file declares no reserved font name, and the font bytes are not modified. | [OFL-1.1](examples/caxecraft/assets/fonts/AtkinsonHyperlegible-OFL.txt) | The font and its licence text are included under `examples/caxecraft/assets/fonts` and in Caxecraft game packages. Compiler output and `hxrt` do not contain them. |
| miniaudio | Audio device and mixer `0.11.24` by David Reid. Raylib's pinned source tree contains it as `src/external/miniaudio.h`, and the desktop Raylib library compiles it. A desktop Caxecraft program therefore contains it; a build without sound does not. | [Unlicense OR MIT-0](https://github.com/raysan5/raylib/blob/dbc56a87da87d973a9c5baa4e7438a9d20121d28/src/external/miniaudio.h) | No source or binary is included. The licence text is [below](#miniaudio-and-dr_wav-licence-text). |
| dr_wav | WAV file reader `0.14.5` by David Reid. Raylib's pinned source tree contains it as `src/external/dr_wav.h`, and the desktop Raylib library compiles it. A desktop Caxecraft program therefore contains it; a build without sound does not. | [Unlicense OR MIT-0](https://github.com/raysan5/raylib/blob/dbc56a87da87d973a9c5baa4e7438a9d20121d28/src/external/dr_wav.h) | No source or binary is included. The licence text is [below](#miniaudio-and-dr_wav-licence-text). |
| Third-party runtime dependencies | None selected or included. `hxrt` is currently repository-authored source; future third-party runtime code must be declared before it is added. | Not applicable today | None. |

## Redistribution rules

- Files under `vendor/`, `third_party/`, `runtime/vendor/`,
  `runtime/third_party/`, or `examples/caxecraft/assets/fonts/` must be owned by a manifest entry with an immutable
  source revision, license expression, local license evidence, and exact paths.
- Every file under `std/c/_std/` must appear in the derived-source ledger. An
  upstream-derived entry records its upstream path and revision, content hash,
  license, and retained notice; repository-authored overrides are classified
  separately.
- Adding a third-party runtime dependency requires a concrete
  `runtimeDependencies` entry. An empty array means none, not “not audited.”
- Release packages must carry `LICENSE`, this notice, the provenance manifest,
  and every local license file required by that manifest. CI compares those
  package files byte-for-byte with the reviewed repository copies.

## miniaudio and dr_wav licence text

Both libraries give the same choice of two licences. The text below is copied from
the pinned `src/external/miniaudio.h`. The text in `dr_wav.h` differs only in the
copyright year, which is 2023. A person who distributes a desktop build with sound
can include this text.

```text
This software is available as a choice of the following licenses. Choose
whichever you prefer.

===============================================================================
ALTERNATIVE 1 - Public Domain (www.unlicense.org)
===============================================================================
This is free and unencumbered software released into the public domain.

Anyone is free to copy, modify, publish, use, compile, sell, or distribute this
software, either in source code form or as a compiled binary, for any purpose,
commercial or non-commercial, and by any means.

In jurisdictions that recognize copyright laws, the author or authors of this
software dedicate any and all copyright interest in the software to the public
domain. We make this dedication for the benefit of the public at large and to
the detriment of our heirs and successors. We intend this dedication to be an
overt act of relinquishment in perpetuity of all present and future rights to
this software under copyright law.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION
WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

For more information, please refer to <http://unlicense.org/>

===============================================================================
ALTERNATIVE 2 - MIT No Attribution
===============================================================================
Copyright 2025 David Reid

Permission is hereby granted, free of charge, to any person obtaining a copy of
this software and associated documentation files (the "Software"), to deal in
the Software without restriction, including without limitation the rights to
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies
of the Software, and to permit persons to whom the Software is furnished to do
so.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## Generated application output

The repository license does not automatically become the license of a user's
program. The project makes no copyright claim over C and headers derived only
from user input. When the user supplies no license assertion, the manifest
records SPDX `NOASSERTION`. This value means no determination was made. It does
not grant permission.

Compiler-created manifests, reports, and build adapters use the
[`MIT`](LICENSES/HAXE-C-OUTPUT-SUPPORT-MIT.txt) output-support terms. Exact
`runtime/hxrt/include/hxrt/` and `runtime/hxrt/src/` files copied into an
application package use the same terms. This treatment also covers those
`hxrt` portions when they are compiled into a binary. Validated records in
`runtime/hxrt/features.json` define the exact eligible file set.

Third-party input keeps its declared component license and provenance. A
source file with mixed origins must be split or rejected. Packaging must not
guess one license for unlike inputs.

`hxc.manifest.json` records each artifact's origin and derived license
conclusion. Application packages that contain MIT output support must include
`LICENSES/HAXE-C-OUTPUT-SUPPORT-MIT.txt`. The policy uses SPDX License List
version `3.28.0` and decision `haxe_c-od2.5`.

These terms do not require users to contribute changes back. They also do not
replace a distributor's review of user code, third-party code, or other linked
libraries. A qualified rights-chain review remains required before the first
project release.
