# Event handling

`my_paint` mixes two input styles:

- **Windowing events** (close, resize) come from the SFML event queue.
- **Interaction** (which button/tool/colour is under the mouse) is polled every
  frame by comparing the mouse position against fixed rectangles.

## Windowing events

`even()` ([`src/help_event.c`](./modules#help-event-c)) drains the SFML queue
and then runs the interaction handler:

```c
void even(win_t *evt)
{
    while (sfRenderWindow_pollEvent(evt->win, &(evt->event))) {
        if (evt->event.type == sfEvtClosed)
            sfRenderWindow_close(evt->win);
    }
    events(evt);
}
```

Closing the window ends the main loop, which triggers the normal teardown path.

## Tool and colour selection

`events()` + `help_events()` handle clicks on the toolbar while the left mouse
button is pressed:

- **Pencil / eraser / brush** — set `win->texture` to the matching preloaded
  texture and adjust the brush circle (`win->point`) colour and radius.
- **Palette** — `verif_color()` tests the mouse against each of the 10 palette
  circles; a hit sets the brush colour.
- **Paint-bucket** — copies the current brush colour into `win->font_color`,
  which is the colour the canvas is cleared to each frame.
- **Size sub-menu** — `size_pen()` sets the brush radius from the size buttons.

::: info Selection never allocates
Switching tools only re-points `win->texture` at one of the three textures that
`outils()` preloaded once. Nothing is loaded from disk during interaction — see
[Resource management](./resources#tool-textures).
:::

## Drawing points

`help_crt_window()` ([`src/window.c`](./modules#window-c)) appends a point each
frame the left button is held over the canvas:

```c
if (sfMouse_isButtonPressed(sfMouseLeft) && win->nbPoints < MAX_POINTS
    && /* mouse inside the canvas rectangle */) {
    win->points[win->nbPoints] = sfCircleShape_create();
    /* copy the current brush radius, colour and position */
    win->nbPoints++;
}
```

Each point is an independent `sfCircleShape` styled like the current brush.
They are stored in `win->points[]` and redrawn every frame by `display()`. The
`win->nbPoints < MAX_POINTS` guard makes the append bounded.

## Shape tools

`help_events2()` ([`src/events.c`](./modules#events-c)) toggles the rectangle
and circle shapes:

- Clicking the **square** button sets `win->check1`, so `help_display()` draws
  the pre-built `win->forme_rec`.
- Clicking the **circle** button builds `win->forme_circle` once (guarded by
  `win->check2`) and draws it thereafter.

## The Help sub-window

Clicking the Help icon calls `create_helping()`
([`src/help_button.c`](./modules#help-button-c)), which opens a second window,
loads `assets/help.txt` and displays it. Its own event loop closes on the
window-close event or when **Q** is pressed. The sub-window and the loaded text
are freed when it closes.
