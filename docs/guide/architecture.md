# Architecture

`my_paint` is a single-threaded, immediate-mode GUI. There is no widget tree
and no retained scene graph: every frame the program clears the window, redraws
the whole interface, reads the mouse position and reacts to it, then displays
the frame.

## Bird's-eye view

```
main()                              src/main.c
  └── crt_window()                  src/create_window.c   (setup + main loop)
        ├── help_paint()            src/window.c
        │     ├── call() / call2()  src/help_event.c, src/call.c
        │     │     • create the render window
        │     │     • build the 12-entry button table
        │     │     • build the palette + size-preview circles
        │     │     • load the font and menu-bar texts
        │     ├── outils()          src/outils.c
        │     │     • preload the 3 cursor textures
        │     │     • load the toolbar icons (make_icon)
        │     └── helping()         src/help_button.c
        │           • build the Help widget
        │
        ├── main loop (while the window is open)
        │     ├── actu_tool()       move the cursor sprite      (src/cursor.c)
        │     ├── even()            poll events + selection      (src/help_event.c)
        │     ├── help_crt_window() add a brush point            (src/window.c)
        │     ├── help_events2()    shape-tool clicks            (src/events.c)
        │     └── display()         draw the whole frame         (src/events.c)
        │
        └── destroy_points() + destroy()   free everything       (src/destroy.c)
```

## Design principles

**One big state struct.** All long-lived state lives in a single
[`win_t`](./structures#win-t) allocated in `crt_window()` and passed by pointer
everywhere. It is zeroed with `memset` right after allocation, so every handle
starts as `NULL` and lazy-initialisation / teardown guards are well defined.

**Nothing is allocated per frame.** Textures, sprites, shapes and texts are
created once during setup. The per-frame functions only move and redraw them.
This is the single most important property for both performance and memory
safety — see [Resource management](./resources).

**Immediate-mode interaction.** There is no event dispatch table. Each frame,
functions compare the mouse position against hard-coded rectangles for each
button and act accordingly. This keeps the code tiny at the cost of a lot of
coordinate literals.

**One concern per file.** Each `.c` file owns a small, cohesive slice of the
program (see [Modules](./modules)). They all share the single public header
[`include/paint.h`](./modules#include-paint-h).

## Coordinate system

The window is `1920×1080`. Fixed regions:

| Region                     | Approximate bounds            | Purpose                     |
|----------------------------|-------------------------------|-----------------------------|
| Toolbar                    | `y` `0 → ~140`                | Buttons, icons, palette     |
| Canvas (drawing area)      | `x` `311 → 1600`, `y` `229 → 860` | Where brush points land |
| Palette                    | top-right, two rows of circles | Colour selection           |
| Help button                | top-right corner `1780,0`     | Opens the Help window       |

Because interaction is coordinate-based, these literals appear throughout the
event code. They are documented per-function in [Key functions](./functions).
