# The main loop

The whole program lives in `crt_window()`
([`src/create_window.c`](./modules#create-window-c)).

```c
int crt_window(int argc, char **argv)
{
    win_t *win = malloc(sizeof(win_t));
    tab_button_t *tab = malloc(12 * sizeof(tab_button_t));

    (void)argc;
    (void)argv;
    if (win == NULL || tab == NULL) {
        PUT_ERR("my_paint: out of memory\n");
        return (free(win), free(tab), ERROR);
    }
    memset(win, 0, sizeof(*win));
    memset(tab, 0, 12 * sizeof(*tab));
    win->forme_rec = create_rectangle((sfVector2f){550, 300});
    help_paint(win, tab);
    if (win->win == NULL) {
        PUT_ERR("my_paint: cannot open the render window\n");
        destroy(win, tab);
        return ERROR;
    }
    run_loop(win, tab);
    destroy_points(win->points, win->nbPoints);
    destroy(win, tab);
    return SUCCESS;
}
```

## Step by step

1. **Allocate** the state (`win_t`) and the 12-entry button table, and bail out
   with exit code `84` if either allocation fails.
2. **Zero-initialise** both blocks. This is what makes the lazy-init and
   teardown guards safe: unused handles are `NULL`, not garbage.
3. **`help_paint()`** builds everything: the window, buttons, palette, tool
   textures, toolbar icons, font, texts and the Help widget.
4. If the window could not be created (for example, no display), report it and
   exit `84` — the teardown still runs.
5. **`run_loop()`** iterates until the window closes.
6. On exit, **`destroy_points()`** frees the drawn brush points and
   **`destroy()`** frees the entire object graph.

## The loop body

```c
static void run_loop(win_t *win, tab_button_t *tab)
{
    win->txt = sfTexture_create(1920, 1080);
    while (sfRenderWindow_isOpen(win->win)) {
        actu_tool(win);          // 1. move the cursor sprite
        even(win);               // 2. poll events + handle selection
        help_crt_window(win);    // 3. add a brush point under the mouse
        help_events2(win);       // 4. shape-tool clicks
        display(win, tab, win->points, win->nbPoints);   // 5. draw the frame
    }
}
```

Each iteration:

| Step | Function            | Responsibility                                                |
|------|---------------------|---------------------------------------------------------------|
| 1    | `actu_tool()`       | Re-point and reposition the cursor sprite (created once).     |
| 2    | `even()`            | Poll the SFML event queue; handle close, tool and colour picks.|
| 3    | `help_crt_window()` | If the left button is held over the canvas, append a point.   |
| 4    | `help_events2()`    | Detect clicks on the rectangle/circle shape buttons.          |
| 5    | `display()`         | Clear, redraw the whole UI + canvas, and present the frame.   |

`win->txt` is a full-window texture allocated once and reused by the **Save**
action to snapshot the window (see [Rendering](./rendering#saving)).

::: tip Why the point cap matters
`help_crt_window()` appends to a fixed-size `points[MAX_POINTS]` array and stops
at `MAX_POINTS`, so holding the mouse forever can never overflow the buffer.
:::
