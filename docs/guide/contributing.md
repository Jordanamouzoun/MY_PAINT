# Contributing

Thanks for improving `my_paint`! This guide keeps changes consistent and safe.
Open issues and pull requests on the project repository:
[github.com/Jordanamouzoun/MY_PAINT](https://github.com/Jordanamouzoun/MY_PAINT).

## Ground rules

- **Preserve behaviour.** Refactors should not change what the program does for
  the user unless that is the explicit goal of the change.
- **Stay within the function whitelist.** The project restricts itself to a
  small set of libc functions (`malloc`, `free`, `memset`, `open`, `read`,
  `close`, `write`, `opendir`, `readdir`, `closedir`, `stat`, …) plus CSFML and
  `libm`. Use `write(2, …)` / `PUT_ERR()` for error output, not `printf`.
- **One concern per file.** New behaviour usually belongs in a new, small
  translation unit rather than a growing catch-all.

## Coding style

- Match the surrounding style (4-space indent, `snake_case`, K&R braces).
- Keep functions short and single-purpose.
- Prefer `void` for procedures; return `SUCCESS` / `ERROR` where a status is
  meaningful.
- Route every runtime path through the asset macros in `paint.h`
  (`ASSET_ICON`, `ASSET_FONT`, …) — never hard-code a path.

## Resource rules

These are the invariants that keep the program leak-free:

1. **Allocate once.** Never `_create()` inside the render loop. Build resources
   during setup and reuse them.
2. **A sprite does not own its texture.** If you load a texture, record it so it
   can be destroyed — for icons, go through `make_icon()`.
3. **Free in `destroy.c`.** Every owned handle in `win_t` must have a matching
   `_destroy()` / `free()` in the teardown path.
4. **Borrowed pointers are not freed.** `win->texture` aliases a preloaded tool
   texture; do not free it separately.

## Before you open a PR

```bash
make strict     # must build with -Werror, zero warnings
make memtest    # must print "ALL MEMORY TESTS COMPLETED" with no ASan report
```

For GUI-affecting changes, also run the app under a memory tool:

```bash
docker compose run --rm my_paint-memcheck
```

## Extending the memory test

`tests/mem_test.c` covers the display-independent paths. When you add a
display-independent function that allocates, add a small `test_*()` that
builds and frees using the same pattern as the real teardown, and call it from
`main()`.

## Ideas from the subject not yet implemented

Good first contributions, taken from the project subject:

- True drop-down menus for *File* / *Edit* / *Help*.
- An *About* entry that shows the author login.
- Layer management, zoom, selection + cut/copy/paste.
- Saving to `.bmp` / `.png` in addition to `.jpg`.
- Undo / redo.
