/*
** EPITECH PROJECT, 2023
** my_paint
** File description:
** Draw the list of importable files in the file browser.
*/

#include "paint.h"

int help_scan(menu_t *win, lis_t *list)
{
    for (; list != NULL; list = list->next) {
        sfRenderWindow_drawRectangleShape(win->win, list->rect, NULL);
        sfRenderWindow_drawText(win->win, list->text, NULL);
    }
    return SUCCESS;
}
