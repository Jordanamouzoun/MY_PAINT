/*
** EPITECH PROJECT, 2024
** my_paint
** File description:
** The cursor sprite that follows the mouse and previews the active tool.
*/
#include "paint.h"

// Created once, then only re-pointed at the active tool texture and
// repositioned each frame -- the previous version leaked one sprite per frame.
void actu_tool(win_t *win)
{
    sfVector2f position = {win->pos_mouse.x - 2, win->pos_mouse.y - 20};
    sfVector2f scale = {0.15, 0.15};

    if (win->actu_tool == NULL) {
        win->actu_tool = sfSprite_create();
        sfSprite_setScale(win->actu_tool, scale);
    }
    sfSprite_setTexture(win->actu_tool, win->texture, sfTrue);
    sfSprite_setPosition(win->actu_tool, position);
}
