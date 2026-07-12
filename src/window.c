/*
** EPITECH PROJECT, 2023
** my_paint
** File description:
** Window bootstrap helpers and per-frame canvas drawing.
*/

#include "paint.h"

int help_paint(win_t *win, tab_button_t *tab)
{
    win->nbPoints = 0;
    win->verif = 0;
    win->verif3 = 0;
    call(win, tab);
    outils(win);
    win->font_color = creat_color(255, 255, 206, 200);
    helping(win);
    return SUCCESS;
}

int help2(win_t *win)
{
    if (win->pos_mouse.x >= 310 && win->pos_mouse.x <= 1600 &&
        win->pos_mouse.y >= 230 && win->pos_mouse.y <= 660)
        sfRenderWindow_setMouseCursorVisible(win->win, sfFalse);
    else
        sfRenderWindow_setMouseCursorVisible(win->win, sfTrue);
    return SUCCESS;
}

int help_crt_window(win_t *win)
{
    sfVector2f positionPoint = {0, 0};

    if (sfMouse_isButtonPressed(sfMouseLeft) && win->nbPoints < MAX_POINTS
        && win->pos_mouse.x >= 311 && win->pos_mouse.x <= 1600 &&
        win->pos_mouse.y >= 229 && win->pos_mouse.y <= 860) {
        positionPoint.x = (float)win->pos_mouse.x;
        positionPoint.y = (float)win->pos_mouse.y;
        win->points[win->nbPoints] = sfCircleShape_create();
        sfCircleShape_setRadius(win->points[win->nbPoints],
            sfCircleShape_getRadius(win->point));
        sfCircleShape_setFillColor(win->points[win->nbPoints],
            sfCircleShape_getFillColor(win->point));
        sfCircleShape_setPosition(win->points[win->nbPoints], positionPoint);
        sfRenderWindow_setMouseCursorVisible(win->win, sfFalse);
        win->nbPoints++;
    }
    help2(win);
    return SUCCESS;
}
