# Key functions

A reference to the functions you are most likely to touch. Prototypes are in
[`include/paint.h`](./modules#include-paint-h).

## Lifecycle

### `int crt_window(int argc, char **argv)`
The whole program. Allocates and zeroes `win_t` + the button table, runs setup,
loops until the window closes, and tears everything down. Returns `SUCCESS`
(0) or `ERROR` (84). See [The main loop](./main-loop).

### `int help_paint(win_t *win, tab_button_t *tab)`
Setup orchestration: `call()` (window + buttons + palette + texts), `outils()`
(tools + icons), the default canvas colour, and `helping()` (Help widget).

### `void destroy(win_t *win, tab_button_t *tab)`
Frees the entire object graph. See [Resource management](./resources#teardown).

## Rendering

### `void display(win_t *win, tab_button_t *tab, sfCircleShape **points, int nbPoints)`
Draws one whole frame and presents it. See [Rendering](./rendering#the-frame).

### `void actu_tool(win_t *win)`
Creates the cursor sprite once, then re-points and repositions it each frame.

### `sfSprite *make_icon(win_t *win, const char *path, sfVector2f pos, float scale)`
Loads a texture (recording it for teardown) and returns a configured sprite.
The single icon loader — see [Resource management](./resources#tool-textures).

## Interaction

### `void even(win_t *evt)`
Polls the SFML event queue (handling window close) then runs `events()`.

### `int help_crt_window(win_t *win)`
Appends a brush point under the mouse while the left button is held over the
canvas, bounded by `MAX_POINTS`.

### `int help_events(win_t *win, sfColor *Colors)`
Colour-palette hits and eraser/brush selection + the paint-bucket.

### `int help_events2(win_t *win)`
Rectangle/circle shape-tool clicks.

## Buttons & hit-testing

### `button_s_t *init_button(tab_button_t tab)`
Allocates a `button_s_t` (`sizeof(*button)` — the correct struct size),
initialises its state and styles its rectangle from `tab.position` / `tab.cont`.
Returns `NULL` on allocation failure.

### `sfBool verif_click(struct button_s *button, float x, float y)`
True when the left button is pressed and `(x, y)` is inside the button.

### `sfBool verif_hover(struct button_s *button, float x, float y)` / `sfBool verif_hovering(sfRectangleShape *rect, float x, float y)`
Point-in-rectangle tests for a button or a bare rectangle.

## Colours & images

### `int verif_image(char *str)`
True when `str` ends with `.png` or `.jpg`. Guards against reading before the
start of short names.

### `int draw_image(win_t *win)`
Imports `win->src` into the canvas, releasing any previously imported image and
returning `ERROR` on a missing/invalid file. Scales with floating-point maths.

## File browser & helpers

### `void scan(win_t *win)`
Opens the file-browser window, lets the user pick a `.png`/`.jpg` from the
working directory (storing it in `win->src`), and frees the whole list + the
window on close.

### `int show2(lis_t **list)` / `int add_fin(void *data, char *str)`
Enumerate the current directory (`opendir` is checked) and append each image to
the linked list. `add_fin` guards its allocation.

### `char *my_strdup(char *str)` / `int my_strlen(char *str)`
Minimal string helpers (part of the project's libc whitelist). `my_strdup`
returns `NULL` if allocation fails.
