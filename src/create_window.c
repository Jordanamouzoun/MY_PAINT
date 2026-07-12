/*
** EPITECH PROJECT, 2024
** my_paint
** File description:
** Application bootstrap and the main render loop.
*/
#include "paint.h"

static void run_loop(win_t *win, tab_button_t *tab)
{
    win->txt = sfTexture_create(1920, 1080);
    while (sfRenderWindow_isOpen(win->win)) {
        actu_tool(win);
        even(win);
        help_crt_window(win);
        help_events2(win);
        display(win, tab, win->points, win->nbPoints);
    }
}

int crt_window(int argc, char **argv)
{
    win_t *win = malloc(sizeof(win_t));
    tab_button_t *tab = malloc(12 * sizeof(tab_button_t));

    (void)argc;
    (void)argv;
    if (win == NULL || tab == NULL) {
        PUT_ERR("my_paint: out of memory\n");
        return (free(win), free(tab), ERROR);
    }
    memset(win, 0, sizeof(*win));
    memset(tab, 0, 12 * sizeof(*tab));
    win->forme_rec = create_rectangle((sfVector2f){550, 300});
    help_paint(win, tab);
    if (win->win == NULL) {
        PUT_ERR("my_paint: cannot open the render window\n");
        destroy(win, tab);
        return ERROR;
    }
    run_loop(win, tab);
    destroy_points(win->points, win->nbPoints);
    destroy(win, tab);
    return SUCCESS;
}
