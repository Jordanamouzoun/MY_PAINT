/*
** EPITECH PROJECT, 2023
** my_paint
** File description:
** Full teardown of every resource owned by win_t / the button table.
** win_t is zero-initialised in crt_window(), so unused handles are NULL and
** the CSFML *_destroy() calls (which are NULL-safe) simply do nothing.
*/

#include "paint.h"

// Free the brush points drawn on the canvas (called before destroy()).
int destroy_points(sfCircleShape **points, int nbPoints)
{
    for (int i = 0; i < nbPoints; i++)
        sfCircleShape_destroy(points[i]);
    return SUCCESS;
}

static void destroy_button(tab_button_t *button)
{
    if (button->button != NULL) {
        sfRectangleShape_destroy(button->button->rect);
        free(button->button);
    }
    free(button->position);
    free(button->cont);
}

static void destroy_sprites_textures(win_t *win)
{
    sfSprite *sprites[] = {win->file, win->modify, win->save, win->tools,
        win->size, win->formes, win->gum, win->paint, win->pinceau,
        win->circle, win->actu_tool, win->help_spt, win->image_spt};

    for (size_t i = 0; i < sizeof(sprites) / sizeof(*sprites); i++)
        sfSprite_destroy(sprites[i]);
    for (int i = 0; i < win->icon_tex_count; i++)
        sfTexture_destroy(win->icon_tex[i]);
    sfTexture_destroy(win->tex_pencil);
    sfTexture_destroy(win->tex_eraser);
    sfTexture_destroy(win->tex_brush);
    sfTexture_destroy(win->help_txt);
    sfTexture_destroy(win->image_txt);
    sfTexture_destroy(win->txt);
}

static void destroy_shapes_texts(win_t *win)
{
    for (int a = 0; a < 16; a++)
        sfCircleShape_destroy(win->cercle[a]);
    free(win->cercle);
    sfCircleShape_destroy(win->point);
    sfCircleShape_destroy(win->forme_circle);
    sfRectangleShape_destroy(win->forme_rec);
    sfRectangleShape_destroy(win->help_rect);
    for (int a = 0; a < 7; a++)
        sfText_destroy(win->text[a]);
    free(win->text);
    sfText_destroy(win->test);
    sfFont_destroy(win->font);
}

void destroy(win_t *win, tab_button_t *tab)
{
    destroy_sprites_textures(win);
    destroy_shapes_texts(win);
    for (int a = 0; a < 12; a++)
        destroy_button(&tab[a]);
    destroy_button(&win->new_file);
    free(win->src);
    free(win->helpos);
    sfRenderWindow_destroy(win->win);
    free(win);
    free(tab);
}
