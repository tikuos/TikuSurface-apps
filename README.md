# TikuSurface apps

Each directory contains the source and manifest for an installable
`.tsp` application. [TikuSurface](https://github.com/tikuos/tikuSurface)
pins this repository at `packages/apps`. A board profile can link the same
source into the desktop or load it from a package.

| Directory | Output | Build input |
| --- | --- | --- |
| [editor](editor/) | `editor.tsp` | ESP32-P4X or S31 SDK with Editor and BASIC jobs |
| [terminal](terminal/) | `terminal.tsp` | SDK with the Terminal stream service |
| [reader](reader/) | `reader.tsp` (TikuMarkup) | Reader-enabled P4X SDK |
| [calculator](calculator/) | `calculator.tsp` | EK-RA8P1 SDK |
| [magnify](magnify/) | `magnify.tsp` | EK-RA8P1 SDK |
| [vfs_explorer](vfs_explorer/) | `vfs_explorer.tsp` | EK-RA8P1 SDK |
| [swatches](swatches/) | `swatches.tsp` | SDK with package assets |

## Build a package

Use the SDK exported by the firmware that will load the package. Set
`SDK` to the archive path and run the command for the application from
this directory. The build needs Python 3, pyelftools and the board
toolchain on PATH. The RISC-V scripts accept `--cross` for the compiler
prefix. The EK-RA8P1 rules use `arm-none-eabi-` and `unzip`.

```sh
mkdir -p build
python3 editor/package.py --sdk "$SDK" --output build/editor.tsp
python3 terminal/package.py --sdk "$SDK" --output build/terminal.tsp
make -f ra8p1.mk TSP_SDK="$SDK" ra8p1-packages
```

The last command builds the four EK-RA8P1 packages in `build/ra8p1/`.
Set `TSP_FIRMWARE` to the matching firmware ELF to check each module
against its exports. The firmware target `ra8p1-packages` sets this path.

Editor uses the [TikuDesktop board port](https://github.com/tikuos/TikuDesktop/tree/6125c2028aeee46eb181261e9630fac61931d3dc/apps/editor)
and the BASIC runner here. Stomme supplies the shared Editor sources and
Terminal implementation. The Terminal package uses the panel keyboard
in `terminal/tiku_term_touch.h` and the key map from TikuSurface.
When cloning this repository separately, pass `--foundation /path/to/tikuSurface/foundation`
to Editor and `--surface /path/to/tikuSurface` to Terminal.

## Build TikuMarkup

TikuMarkup keeps the application ID `reader`. This board port needs the
Reader SDK with the HTML, Markdown and text layout headers and matching
firmware exports. The standard P4X SDK lacks these interfaces. The tested
Reader SDK has 296 exports and fingerprint
`3e5bee6fe0166d6d77dbad7968392564203b5c85b71eacd29988b305e5821bc3`.

```sh
mkdir -p build
python3 reader/package.py --sdk "$READER_SDK" --output build/reader.tsp
```

## Source ownership

Keep the manifest, application code, resources and build instructions in
the application's directory. Shared kits belong to Stomme. The firmware
loader, SDK exporter, bundled applications and board services belong to
TikuSurface. Installable widgets live in
[TikuSurface-widgets](https://github.com/tikuos/TikuSurface-widgets).
