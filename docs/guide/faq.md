# FAQ

## The window does not open — `Failed to open X11 display`

`my_paint` is a GUI program and needs an X display. Options:

- Run it on a desktop session.
- Forward the host X server into Docker (see [Build & run](./getting-started#docker-recommended-for-a-clean-environment)).
- For automated checks that don't need a window, use `make memtest` or the
  container's `scripts/memcheck.sh`.

::: info
When SFML cannot obtain an OpenGL context (no display at all) it aborts inside
window creation before returning. `my_paint`'s own guard reports
`cannot open the render window` and exits `84` for the cases where window
creation returns `NULL`.
:::

## Icons or labels are missing

The binary was not started from the repository root, so it cannot find
`assets/`. `cd` to the project root and run `./my_paint`. A missing **font** is
non-fatal: labels render blank and a warning is printed.

## Where is my saved image?

The **Save** button writes `my_paint.jpg` to the current working directory (the
repository root when you launch from there).

## Which image formats can I import?

The file browser lists `.png` and `.jpg` files found in the working directory.

## Why is everything in one big `win_t` struct?

It keeps the call signatures simple (almost every function takes `win_t *win`)
and gives teardown a single object to walk. The trade-off is a large struct;
see [Data structures](./structures#win-t).

## Why are there so many coordinate literals?

Interaction is immediate-mode: each frame the code compares the mouse position
against fixed rectangles for every button. There is no layout engine, so the
positions are hard-coded. They are documented per function in
[Key functions](./functions).

## How do I know the memory management is correct?

Run `make memtest` — it exercises the allocation-heavy, display-independent
paths under AddressSanitizer, LeakSanitizer and UBSan. For a full GUI run under
a memory tool, use `docker compose run --rm my_paint-memcheck` (ASan) or
`scripts/memcheck.sh valgrind`.

## Can I build with warnings-as-errors?

Yes: `make strict`. It adds `-Werror` and silences only SFML's own header
deprecation warnings, so your code is held to the strict standard.
