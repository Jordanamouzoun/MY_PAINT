/*
** EPITECH PROJECT, 2024
** my_paint
** File description:
** Toolbar icon loading. Every icon sprite is built through make_icon(), which
** keeps ownership of the loaded texture so it can be freed at teardown.
*/
#include "paint.h"

// Load a texture, register it for later destruction, and return a ready-to-use
// sprite. The texture is remembered in win->icon_tex[] because CSFML sprites do
// not own their texture -- it must be destroyed separately (see destroy()).
sfSprite *make_icon(win_t *win, const char *path, sfVector2f pos, float scale)
{
    sfTexture *texture = sfTexture_createFromFile(path, NULL);
    sfSprite *sprite = sfSprite_create();

    if (texture != NULL && win->icon_tex_count < 16)
        win->icon_tex[win->icon_tex_count++] = texture;
    sfSprite_setTexture(sprite, texture, sfTrue);
    sfSprite_setScale(sprite, (sfVector2f){scale, scale});
    sfSprite_setPosition(sprite, pos);
    return sprite;
}

// The "New file" entry needs a backing button in addition to its icon.
static void setup_new_file_button(win_t *win)
{
    win->new_file.position = setting_size(310, 230, 700, 400);
    win->new_file.cont = setting_color(sfBlack, sfWhite);
    win->new_file.size_bord = 0.5;
    win->new_file.button = init_button(win->new_file);
}

// Preload the three cursor textures once. win->texture is a *borrowed* pointer
// to whichever tool is active, so switching tools never allocates.
static void load_tool_textures(win_t *win)
{
    win->tex_pencil = sfTexture_createFromFile(ASSET_ICON("crayon.png"), NULL);
    win->tex_eraser = sfTexture_createFromFile(ASSET_ICON("gomme.png"), NULL);
    win->tex_brush = sfTexture_createFromFile(ASSET_ICON("brush.png"), NULL);
    win->texture = win->tex_pencil;
}

void outils(win_t *win)
{
    load_tool_textures(win);
    win->point = sfCircleShape_create();
    sfCircleShape_setRadius(win->point, 2.0);
    sfCircleShape_setFillColor(win->point, sfBlack);
    win->paint = make_icon(win, ASSET_ICON("paint.png"), (sfVector2f){310, 60}, 0.06);
    win->circle = make_icon(win, ASSET_ICON("dry-clean.png"), (sfVector2f){700, 25}, 0.1);
    win->gum = make_icon(win, ASSET_ICON("gomme.png"), (sfVector2f){370, 7}, 0.06);
    win->pinceau = make_icon(win, ASSET_ICON("brush.png"), (sfVector2f){380, 60}, 0.06);
    win->file = make_icon(win, ASSET_ICON("fichier.png"), (sfVector2f){15, 15}, 0.15);
    win->modify = make_icon(win, ASSET_ICON("save.jpg"), (sfVector2f){110, 20}, 0.15);
    win->save = make_icon(win, ASSET_ICON("save.png"), (sfVector2f){210, 18}, 0.15);
    win->tools = make_icon(win, ASSET_ICON("crayon.png"), (sfVector2f){310, 10}, 0.15);
    win->size = make_icon(win, ASSET_ICON("expand.png"), (sfVector2f){450, 10}, 0.15);
    win->formes = make_icon(win, ASSET_ICON("square.png"), (sfVector2f){600, 25}, 0.1);
    setup_new_file_button(win);
}
