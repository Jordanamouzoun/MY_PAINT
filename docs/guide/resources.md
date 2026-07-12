# Resource management

CSFML objects are manually managed: whatever you `_create()` you must
`_destroy()`, and — importantly — **a CSFML sprite does not own its texture**.
`my_paint` centralises this so there is exactly one place that allocates each
kind of resource and exactly one place that frees it.

## Ownership model

| Resource                         | Created in            | Freed in                         |
|----------------------------------|-----------------------|----------------------------------|
| Toolbar icon sprites + textures  | `make_icon()` (`outils.c`) | `destroy_sprites_textures()` |
| Tool cursor textures (3)         | `outils.c`            | `destroy_sprites_textures()`     |
| Palette / size circles (16)      | `colors.c`, `create.c`| `destroy_shapes_texts()`         |
| Menu texts (7) + font            | `text.c`              | `destroy_shapes_texts()`         |
| Buttons + position/colour blocks | `call2.c`, `outils.c` | `destroy_button()`               |
| Brush points                     | `window.c`            | `destroy_points()`               |
| Imported image sprite/texture    | `color.c`             | replaced on reopen, freed in `destroy()` |
| Help window + help text          | `help_button.c`       | freed when Help closes           |

## Tracking icon textures {#tool-textures}

`make_icon()` ([`src/outils.c`](./modules#outils-c)) is the single icon loader.
It loads a texture, **remembers it** in `win->icon_tex[]`, and returns a
configured sprite:

```c
sfSprite *make_icon(win_t *win, const char *path, sfVector2f pos, float scale)
{
    sfTexture *texture = sfTexture_createFromFile(path, NULL);
    sfSprite *sprite = sfSprite_create();

    if (texture != NULL && win->icon_tex_count < 16)
        win->icon_tex[win->icon_tex_count++] = texture;   // remembered for teardown
    sfSprite_setTexture(sprite, texture, sfTrue);
    sfSprite_setScale(sprite, (sfVector2f){scale, scale});
    sfSprite_setPosition(sprite, pos);
    return sprite;
}
```

Because the texture is recorded, `destroy()` can free every icon texture in a
loop — none are orphaned. A missing icon file yields a `NULL` texture and an
empty sprite, so the UI degrades gracefully instead of crashing.

The three **cursor** textures (pencil, eraser, brush) are preloaded once into
`win->tex_pencil/eraser/brush`. `win->texture` is a *borrowed* pointer to
whichever tool is active, so switching tools never allocates and is never
freed twice.

## Teardown

`destroy()` ([`src/destroy.c`](./modules#destroy-c)) frees the entire object
graph in three helpers plus the top-level struct:

```c
void destroy(win_t *win, tab_button_t *tab)
{
    destroy_sprites_textures(win);   // sprites, icon textures, tool textures, save texture
    destroy_shapes_texts(win);       // circles, rectangles, texts, palette, font
    for (int a = 0; a < 12; a++)
        destroy_button(&tab[a]);     // rect, button struct, position[], cont[]
    destroy_button(&win->new_file);
    free(win->src);
    free(win->helpos);
    sfRenderWindow_destroy(win->win);
    free(win);
    free(tab);
}
```

The render window is destroyed **last**, after the GPU resources that depend on
its context. Every `_destroy()` is `NULL`-safe (`delete nullptr` is a no-op in
C++), which — combined with the zero-initialised `win_t` — means unused handles
simply do nothing.

## Asset paths

All runtime paths live in one place, [`include/paint.h`](./modules#include-paint-h):

```c
#define ASSET_ICON(name) ("assets/icons/" name)
#define ASSET_FONT       ("assets/fonts/paint.otf")
#define ASSET_HELP_TEXT  ("assets/help.txt")
#define OUTPUT_IMAGE     ("my_paint.jpg")
```

They are resolved relative to the working directory, which is why the binary
must be launched from the repository root.
