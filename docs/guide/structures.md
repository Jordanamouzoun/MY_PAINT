# Data structures

All types are declared in [`include/paint.h`](./modules#include-paint-h).

## `win_t` {#win-t}

The central state struct. One instance is allocated in `crt_window()`, zeroed,
and passed by pointer throughout the program. Selected fields:

```c
typedef struct win {
    sfRenderWindow *win;          // the main window
    sfEvent event;                // last polled event
    sfVideoMode mod;              // video mode (1920x1080x32)
    sfVector2i pos_mouse;         // mouse position (updated each frame)

    sfCircleShape **cercle;       // 16 circles: 10 palette + 6 size previews
    sfText **text;                // 7 menu-bar labels
    sfFont *font;                 // UI font

    sfCircleShape *point;         // the "brush" prototype (colour + radius)
    sfCircleShape *points[MAX_POINTS];  // the drawing (one shape per point)
    int nbPoints;                 // number of points drawn (bounded by MAX_POINTS)

    sfSprite *file, *modify, *save, *tools, *size, *formes;  // toolbar icons
    sfSprite *gum, *paint, *pinceau, *circle;               //   "
    sfSprite *actu_tool;          // cursor sprite that follows the mouse
    tab_button_t new_file;        // the "New file" button

    sfTexture *tex_pencil, *tex_eraser, *tex_brush;  // preloaded cursor textures
    sfTexture *texture;           // BORROWED: points at the active tool texture
    sfTexture *icon_tex[16];      // owns every icon texture (for teardown)
    int icon_tex_count;

    sfColor font_color;           // canvas / clear colour
    sfCircleShape *forme_circle;  // circle shape overlay
    sfRectangleShape *forme_rec;  // rectangle shape overlay
    int check1, check2;           // shape-tool toggles

    sfSprite *image_spt;          // imported image sprite
    sfTexture *image_txt;         // imported image texture
    char *src;                    // path of the image being imported
    int verif, verif3;            // UI state flags

    sfSprite *help_spt;           // Help button sprite
    sfTexture *help_txt;          // Help button texture
    sfRectangleShape *help_rect;  // Help button background
    sfText *test;                 // the Help text object
    char *helpos;                 // loaded help text buffer
    sfTexture *txt;               // 1920x1080 texture used by Save
} win_t;
```

::: tip Owned vs borrowed
`win->texture` is the one pointer that is **borrowed** — it always aliases one
of `tex_pencil/eraser/brush`, so `destroy()` never frees it directly. Everything
else in `win_t` is owned and freed exactly once.
:::

## `tab_button_t` and `button_s_t`

A toolbar button and its geometry/colour blocks.

```c
typedef struct button_s {
    sfRectangleShape *rect;       // the drawn rectangle
    sfBool (*is_clicked)(struct button_s *, sfMouseButtonEvent *);  // reserved
    sfBool (*is_hover)(struct button_s *, sfMouseMoveEvent *);      // reserved
    enum e_gui_state state;       // NONE / HOVER / PRESSED / RELEASED
} button_s_t;

typedef struct tab_button {
    button_s_t *button;           // the button itself
    sfVector2f *position;         // [0] = position, [1] = size (malloc'd pair)
    float size_bord;              // outline thickness
    sfColor *cont;                // [0] = outline, [1] = fill (malloc'd pair)
} tab_button_t;
```

`setting_size()` and `setting_color()` allocate the two-element `position` and
`cont` arrays; `init_button()` consumes them to style the rectangle. All three
allocations are freed together in `destroy_button()`.

## `lis_t`

A node in the file-browser list (one importable file per node).

```c
typedef struct lis {
    sfRectangleShape *rect;       // the clickable row
    sfText *text;                 // the file name label
    char *str;                    // the file name (strdup'd)
    struct lis *next;
} lis_t;
```

Built by `add_fin()`, drawn by `help_scan()`, and fully freed (each node's
shape, text, string and the node itself) when the browser closes.

## `menu_t` and `help_t`

Lightweight per-window state for the two secondary windows — the file browser
(`menu_t`) and the Help window (`help_t`). Each holds a render window, an event
and a video mode.

## `e_gui_state`

```c
enum e_gui_state { NONE = 0, HOVER, PRESSED, RELEASED };
```

The button-state enum. Buttons currently signal state visually by changing
fill colour on hover; the enum is initialised on each button and is the natural
place to grow richer state handling.
