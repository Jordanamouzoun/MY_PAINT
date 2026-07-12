# Introduction

`my_paint` is a minimalist **Paint**-like picture editor written in **C** using
**CSFML**, the C binding of [SFML](https://www.sfml-dev.org/). It was built for
the EPITECH *B-MUL-200* GUI assignment: the goal is to design a graphical user
interface — a toolbar, buttons with visual states, tool sub-menus, a colour
palette and a canvas — without a GUI toolkit, using only the SFML drawing
primitives.

![The my_paint main window](../screenshots/app-overview.jpg)

## What it does

The program opens a `1920×1080` window with a toolbar across the top and a
drawing area below. You paint on the canvas by holding the left mouse button,
and you drive everything else from the toolbar:

- **Pencil**, **eraser** and **brush** tools, each with an adjustable size.
- A **10-colour palette**.
- A **paint-bucket** that recolours the canvas background.
- **Rectangle** and **circle** shapes.
- **New file** (clear), **Open** (import a `.png`/`.jpg`) and **Save**
  (export to `my_paint.jpg`).
- An in-app **Help** window.

## Project conventions

The project follows the constraints of the subject:

- The binary is named **`my_paint`** and is built with a `Makefile`
  (`all` / `clean` / `fclean` / `re`).
- It exits with **`0`** on success and **`84`** on error, printing error
  messages to the standard error output.
- Only a small whitelist of libc functions is used (`malloc`, `free`,
  `memset`, `open`, `read`, `close`, `write`, `opendir`, `readdir`,
  `closedir`, `stat`, …) plus the CSFML and math libraries.

## How this documentation is organised

- **[Build & run](./getting-started)** — get it compiling and running.
- **[Architecture](./architecture)** — the big picture and the main loop.
- **[The main loop](./main-loop)**, **[Event handling](./events)**,
  **[Rendering](./rendering)** and **[Resource management](./resources)** —
  how each part works internally.
- **[Modules](./modules)**, **[Data structures](./structures)** and
  **[Key functions](./functions)** — the reference.
- **[FAQ](./faq)** and **[Contributing](./contributing)**.
