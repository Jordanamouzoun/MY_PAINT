# Rendering

Rendering is immediate-mode: every frame the window is cleared and the whole
interface is redrawn from scratch.

## The frame

`display()` ([`src/events.c`](./modules#events-c)) draws one frame:

```c
void display(win_t *win, tab_button_t *tab, sfCircleShape **points, int nbPoints)
{
    sfRenderWindow_clear(win->win, win->font_color);   // 1. background
    display1(win, tab);                                // 2. buttons + tool sub-menus
    // 3. toolbar icons (file, modify, save, tools, size, formes, gum, ...)
    sfRenderWindow_drawSprite(win->win, win->file, NULL);
    // ...
    help_display(win);                                 // 4. shapes overlay
    for (int i = 0; i < nbPoints; i++)                 // 5. the drawing
        sfRenderWindow_drawCircleShape(win->win, points[i], NULL);
    if (/* mouse over canvas */)                        // 6. cursor preview
        sfRenderWindow_drawSprite(win->win, win->actu_tool, NULL);
    drawing_search(win, tab);                           // 7. open/save/help hit-tests
    sfRenderWindow_display(win->win);                   // 8. present
}
```

Draw order (back to front):

1. **Background** — the window is cleared to `win->font_color` (also the
   canvas colour, which the paint-bucket can change).
2. **Buttons and sub-menus** — `display1()` draws the button rectangles and the
   pencil-size / eraser sub-menu when active.
3. **Toolbar icons** — the sprites loaded by `outils()`.
4. **Shape overlay** — `help_display()` draws the rectangle/circle if placed.
5. **The drawing** — every point in `win->points[]`.
6. **Cursor preview** — `win->actu_tool`, the sprite that follows the mouse.
7. **Hit-tests** — `drawing_search()` also processes the Open/Save/Help buttons.
8. **Present** — `sfRenderWindow_display()` swaps the buffers.

## The cursor sprite

`actu_tool()` ([`src/cursor.c`](./modules#cursor-c)) draws the tool that follows
the mouse. It is created **once** and then only re-pointed at the active tool
texture and repositioned:

```c
void actu_tool(win_t *win)
{
    if (win->actu_tool == NULL) {
        win->actu_tool = sfSprite_create();
        sfSprite_setScale(win->actu_tool, (sfVector2f){0.15, 0.15});
    }
    sfSprite_setTexture(win->actu_tool, win->texture, sfTrue);
    sfSprite_setPosition(win->actu_tool, /* mouse position */);
}
```

The `NULL` guard is only safe because `win_t` was zero-initialised.

## Saving {#saving}

The **Save** button (`display2()` in [`src/display2.c`](./modules#display2-c))
snapshots the window into the reusable `win->txt` texture, copies it to an
image, writes `my_paint.jpg`, and immediately frees the temporary image:

```c
static void save_canvas(win_t *win)
{
    sfImage *image;

    sfTexture_updateFromRenderWindow(win->txt, win->win, 0, 0);
    image = sfTexture_copyToImage(win->txt);
    sfImage_saveToFile(image, OUTPUT_IMAGE);   // "my_paint.jpg"
    sfImage_destroy(image);
}
```

## Importing

The **Open** flow (`draw_image()` in [`src/color.c`](./modules#color-c)) loads
the selected file into a sprite scaled to fit the canvas. Re-opening releases
the previous sprite and texture first, and a missing/invalid file is reported
rather than crashing. Scaling uses floating-point maths so wide images are not
collapsed to zero size.
