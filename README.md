<h1 align="center">🎨 my_paint</h1>

<p align="center">
  A minimalist <em>Paint</em>-like picture editor written in C with
  <a href="https://www.sfml-dev.org/download/csfml/">CSFML</a>.<br>
  Draw with a pencil or eraser, pick colours, add shapes, import and save images.
</p>

<p align="center">
  <a href="https://github.com/Jordanamouzoun/MY_PAINT">github.com/Jordanamouzoun/MY_PAINT</a>
</p>

<p align="center">
  <img src="docs/screenshots/app-overview.jpg" alt="my_paint main window" width="720">
</p>

---

## Table of contents

- [Overview](#overview)
- [Features](#features)
- [Repository structure](#repository-structure)
- [Architecture](#architecture)
- [Dependencies](#dependencies)
- [Getting started (Docker – recommended)](#getting-started-docker--recommended)
- [Getting started (native build)](#getting-started-native-build)
- [Running the editor](#running-the-editor)
- [How to use](#how-to-use)
- [Useful commands](#useful-commands)
- [Troubleshooting](#troubleshooting)
- [Documentation](#documentation)
- [Authors](#authors)

---

## Overview

`my_paint` is a graphical user interface (GUI) project: a small raster image
editor inspired by MS Paint / GIMP. The goal of the assignment was to build a
GUI from scratch — a toolbar, buttons with several visual states, tool
sub-menus, a colour palette and a drawing canvas — using the C binding of SFML
(**CSFML**).

The program opens a `1920×1080` window with a toolbar at the top and a drawing
area below. You paint on the canvas by holding the left mouse button, and you
switch tools, colours, sizes and shapes from the toolbar.

Per the project subject, the binary is named `my_paint`, it is built through a
`Makefile` (`all` / `clean` / `fclean` / `re`), and it exits with **0** on
success and **84** on error.

## Features

| Area          | What you can do                                                        |
|---------------|------------------------------------------------------------------------|
| **Pencil**    | Free-hand drawing; adjustable thickness (small / medium / large)       |
| **Eraser**    | Paint with the background colour; adjustable radius                     |
| **Brush**     | A wider drawing tip                                                     |
| **Colours**   | 10-colour palette (red, orange, yellow, green, blue, indigo, purple, pink, black, white) |
| **Fill**      | Paint-bucket icon sets the canvas background to the current colour      |
| **Shapes**    | Drop a rectangle or a circle onto the canvas                           |
| **New file**  | Clear the canvas                                                        |
| **Open**      | Import a `.png` / `.jpg` from the working directory (file browser)      |
| **Save**      | Export the canvas to `my_paint.jpg`                                     |
| **Help**      | In-app help window (top-right corner) describing the tools              |

## Repository structure

```
.
├── src/              C source files (one concern per file)
├── include/          paint.h — the single public header (types, prototypes, asset paths)
├── assets/           Runtime resources loaded by the program
│   ├── icons/        Toolbar icons (PNG/JPG)
│   ├── fonts/        UI font (paint.otf)
│   └── help.txt      Text shown in the in-app Help window
├── tests/            mem_test.c — headless AddressSanitizer memory test
├── scripts/          Docker helper scripts (run / screenshot / memcheck / entrypoint)
├── docs/             Developer documentation (VitePress) + screenshots
├── Makefile          Build rules (all / strict / debug / memtest / clean / fclean / re)
├── Dockerfile        Reproducible build & run image
├── docker-compose.yml
└── README.md
```

> **Why the binary must run from the repository root:** all assets are resolved
> relative to the current working directory (`assets/icons/…`, `assets/fonts/…`,
> `assets/help.txt`). Launch `./my_paint` from the project root so it can find
> them. The saved image, `my_paint.jpg`, is also written to the working
> directory.

## Architecture

The program is a single-threaded event loop. `main()` calls `crt_window()`,
which sets everything up and then loops until the window is closed:

```
main()
  └── crt_window()                     src/create_window.c
        ├── help_paint()               create window, buttons, tools, palette, help
        │     ├── call() / call2()     window + button table + palette circles
        │     ├── outils()             preload tool textures + toolbar icons
        │     └── helping()            help widget
        └── run loop:
              ├── actu_tool()          move the cursor sprite
              ├── even()               poll events + tool/colour selection
              ├── help_crt_window()    add a brush point under the mouse
              ├── help_events2()       shape-tool clicks
              └── display()            clear → draw everything → display
        └── destroy() / destroy_points()   free the whole object graph
```

All long-lived state lives in a single `win_t` struct (see
[`include/paint.h`](include/paint.h)). GPU resources (textures, sprites,
shapes, texts) are created once during setup and released in `destroy.c`;
nothing is allocated per frame. A full description lives in the
[developer documentation](#documentation).

## Dependencies

- **gcc** (or clang) and **make**
- **CSFML ≥ 2.5** — graphics, window, system and audio modules
  (Debian/Ubuntu package: `libcsfml-dev`)
- An **X11 display** to actually show the window (a GUI app needs one; see
  Docker/Xvfb below for headless environments)

## Getting started (Docker – recommended)

Docker gives you a reproducible environment with the compiler, CSFML and a
virtual display already set up — no system-wide installs.

```bash
# 1. Clone the repository and enter it
git clone https://github.com/Jordanamouzoun/MY_PAINT.git
cd MY_PAINT

# 2. Build the image (compiles the project inside it)
docker build -t my_paint .

# 3a. Run the GUI on a Linux host running X11
xhost +local:docker
docker run --rm -it \
    -e DISPLAY="$DISPLAY" \
    -v /tmp/.X11-unix:/tmp/.X11-unix:ro \
    my_paint

# 3b. …or use the helper script (does the two steps above)
./scripts/run.sh
```

With **docker compose**:

```bash
xhost +local:docker
docker compose run --rm my_paint            # interactive GUI
docker compose run --rm my_paint-memcheck   # headless AddressSanitizer run
```

## Getting started (native build)

On Debian/Ubuntu:

```bash
sudo apt-get update
sudo apt-get install -y build-essential libcsfml-dev

make            # builds ./my_paint
./my_paint
```

## Running the editor

```bash
./my_paint          # run from the repository root
```

The window title is **myPaint**. Close it with the window manager’s close
button (the program then exits cleanly with code 0).

## How to use

- **Draw:** hold the **left mouse button** over the white canvas.
- **Pick a colour:** click a circle in the palette (top-right).
- **Pencil / eraser / brush:** click the corresponding icon in the *Tools* area.
- **Change size:** open the *Size* sub-menu and click one of the size previews.
- **Shapes:** click the square or circle icon under *Forms* to drop a shape.
- **New file:** click *File* to clear the canvas.
- **Open an image:** click *Modify* to open the file browser and pick a
  `.png`/`.jpg` located in the working directory.
- **Save:** click *Save* — the canvas is written to `my_paint.jpg`.
- **Help:** click the help icon in the top-right corner; press **Q** to close it.

## Useful commands

Object files are built into `build/`. See the
[build-system reference](docs/guide/build-system.md) for a full breakdown.

| Command             | Description                                                     |
|---------------------|-----------------------------------------------------------------|
| `make`              | Build `./my_paint` (objects go to `build/`)                    |
| `make re`           | Rebuild from scratch                                            |
| `make clean`        | Remove the `build/` object directory                          |
| `make fclean`       | Remove `build/` and the binaries                             |
| `make run`          | Build (if needed) and launch the editor                       |
| `make strict`       | Build with `-Werror` (CI-grade strictness)                    |
| `make debug`        | Build with `-g3` + Address/UB sanitizers                      |
| `make memtest`      | Run the headless memory test under ASan/LSan/UBSan (no display)|
| `make docker`       | Build the image and run the GUI on the host display           |
| `make docker-build` | Just build the Docker image                                   |
| `make docker-run`   | Run the **already-built** image directly (no rebuild)         |
| `make docker-clean` | Remove the `my_paint` Docker image to free disk space         |
| `make docs`         | Install and serve the VitePress documentation locally          |
| `./scripts/screenshot.sh out.png` | Capture a headless screenshot (inside the container) |
| `./scripts/memcheck.sh valgrind`  | Headless Valgrind run (inside the container)         |

> `make docker` pins the local Docker daemon (`--context default`) and falls
> back to `sudo` automatically if your user is not in the `docker` group; it
> also runs `xhost +local:` and mounts the host X socket so the window shows.

## Troubleshooting

- **`Failed to open X11 display`** — the program needs a display. Run it on a
  desktop session, forward the host X server into Docker (see above), or use
  the headless helpers (`make memtest`, `scripts/memcheck.sh`,
  `scripts/screenshot.sh`).
- **`my_paint: cannot open the render window`** — same cause; the program now
  reports this and exits with code 84 instead of crashing.
- **Icons/labels are missing or blank** — the binary was not started from the
  repository root, so it cannot find `assets/`. `cd` to the project root first.
  A missing font is non-fatal (labels render blank and a warning is printed).
- **`libcsfml-graphics.so… not found` at run time** — install `libcsfml-dev`
  (or the runtime `libcsfml-*` packages).
- **`make` cannot find `SFML/Graphics.h`** — install the CSFML development
  headers (`libcsfml-dev`).

## Documentation

Developer documentation (architecture, modules, data structures, the main
loop, event handling, rendering, resource management, FAQ and a contributing
guide) lives in [`docs/`](docs/) and is built with
[VitePress](https://vitepress.dev/):

```bash
cd docs
npm install
npm run docs:dev     # local preview at http://localhost:5173
npm run docs:build   # static site in docs/.vitepress/dist
```

## Authors

- **deschanel** — original author
- **mondote** — original author

Maintained and hardened (memory safety, robustness, tooling and documentation)
as a professional-reference overhaul.

---

<p align="center"><sub>EPITECH — B-MUL-200 · my_paint</sub></p>
