/*
** EPITECH PROJECT, 2023
** my_paint
** File description:
** The file browser opened by "Modify": lists importable images and lets the
** user pick one.
*/

#include "paint.h"

static void calling(menu_t *win, win_t *wins, lis_t *list)
{
    win->mod.width = 1200;
    win->mod.height = 800;
    win->mod.bitsPerPixel = 32;
    win->win = sfRenderWindow_create(win->mod, "File",
    sfClose | sfResize, NULL);
    setting_file(&list, wins);
}

static void displaying(menu_t *win, lis_t *list, win_t *wins)
{
    sfBool hover;

    sfRenderWindow_clear(win->win, creat_color(255, 255, 206, 200));
    win->pos_mouse = sfMouse_getPositionRenderWindow(win->win);
    for (lis_t *temp = list; temp != NULL; temp = temp->next) {
        hover = verif_hovering(temp->rect, win->pos_mouse.x,
            win->pos_mouse.y);
        if (hover == sfTrue)
            sfRectangleShape_setFillColor(temp->rect,
                creat_color(255, 128, 128, 128));
        else
            sfRectangleShape_setFillColor(temp->rect, sfTransparent);
        if (hover == sfTrue && sfMouse_isButtonPressed(sfMouseLeft)) {
            free(wins->src);
            wins->src = my_strdup(temp->str);
            sfRenderWindow_close(win->win);
        }
    }
    help_scan(win, list);
    sfRenderWindow_display(win->win);
}

// Free the browser window, every list node (shape, text, string and the node
// itself) and the menu_t. The original freed only the head node's neighbours
// and leaked the rest of the list plus the menu_t.
static void destroying(menu_t *win, lis_t *list)
{
    lis_t *next;

    sfRenderWindow_destroy(win->win);
    while (list != NULL) {
        next = list->next;
        sfRectangleShape_destroy(list->rect);
        sfText_destroy(list->text);
        free(list->str);
        free(list);
        list = next;
    }
    free(win);
}

static void evens(menu_t *evt)
{
    while (sfRenderWindow_pollEvent(evt->win, &(evt->event))) {
        if (evt->event.type == sfEvtClosed)
            sfRenderWindow_close(evt->win);
    }
}

void scan(win_t *wins)
{
    menu_t *win = malloc(sizeof(menu_t));
    lis_t *list = NULL;

    if (win == NULL)
        return;
    memset(win, 0, sizeof(*win));
    show2(&list);
    calling(win, wins, list);
    while (sfRenderWindow_isOpen(win->win)) {
        evens(win);
        displaying(win, list, wins);
    }
    destroying(win, list);
}
