/*
** EPITECH PROJECT, 2023
** my_paint
** File description:
** Save-to-disk button and the Help launcher shown in the top-right corner.
*/

#include "paint.h"

// Snapshot the window and write it to OUTPUT_IMAGE. The temporary sfImage is
// released immediately -- previously it leaked on every Save.
static void save_canvas(win_t *win)
{
    sfImage *image;

    sfTexture_updateFromRenderWindow(win->txt, win->win, 0, 0);
    image = sfTexture_copyToImage(win->txt);
    sfImage_saveToFile(image, OUTPUT_IMAGE);
    sfImage_destroy(image);
}

void display2(win_t *win, tab_button_t *tab)
{
    if (verif_click(tab[2].button, win->pos_mouse.x, win->pos_mouse.y)
    == sfTrue)
        save_canvas(win);
    sfRenderWindow_drawRectangleShape(win->win, win->help_rect, NULL);
    sfRenderWindow_drawSprite(win->win, win->help_spt, NULL);
    sfRenderWindow_drawText(win->win, win->text[6], NULL);
    if (verif_hovering(win->help_rect, win->pos_mouse.x, win->pos_mouse.y)
    == sfTrue) {
        sfRectangleShape_setFillColor(win->help_rect,
        creat_color(255, 128, 128, 128));
        if (sfMouse_isButtonPressed(sfMouseLeft))
            create_helping(win);
    } else
        sfRectangleShape_setFillColor(win->help_rect, sfWhite);
}
