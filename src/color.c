/*
** EPITECH PROJECT, 2023
** my_paint
** File description:
** Colour helpers and image import into the canvas.
*/

#include "paint.h"

sfColor creat_color(sfUint8 a, sfUint8 b, sfUint8 g, sfUint8 r)
{
    sfColor couleur;

    couleur.a = a;
    couleur.b = b;
    couleur.g = g;
    couleur.r = r;
    return couleur;
}

// True when 'str' ends with ".png" or ".jpg". The length guard prevents the
// suffix comparison from reading before the start of short file names.
int verif_image(char *str)
{
    int a = my_strlen(str) - 1;

    if (a < 3)
        return 0;
    if (str[a] == 'g' && str[a - 1] == 'n' && str[a - 2] == 'p' &&
        str[a - 3] == '.')
        return 1;
    if (str[a] == 'g' && str[a - 1] == 'p' && str[a - 2] == 'j' &&
        str[a - 3] == '.')
        return 1;
    return 0;
}

// Load win->src into the canvas. Any previously imported image is released
// first, and a missing/invalid file is reported instead of crashing.
int draw_image(win_t *win)
{
    sfVector2u size;
    sfTexture *texture;

    if (win->src == NULL)
        return SUCCESS;
    texture = sfTexture_createFromFile(win->src, NULL);
    if (texture == NULL)
        return ERROR;
    sfSprite_destroy(win->image_spt);
    sfTexture_destroy(win->image_txt);
    win->image_txt = texture;
    win->image_spt = sfSprite_create();
    sfSprite_setTexture(win->image_spt, win->image_txt, sfTrue);
    size = sfTexture_getSize(win->image_txt);
    sfSprite_setScale(win->image_spt,
        (sfVector2f){1300.0f / size.x, 600.0f / size.y});
    sfSprite_setPosition(win->image_spt, (sfVector2f){310, 230});
    win->verif3 = 1;
    return SUCCESS;
}

sfBool verif_color(sfCircleShape *circle, win_t *win)
{
    sfVector2f position = sfCircleShape_getPosition(circle);

    if (win->pos_mouse.x >= position.x &&
        win->pos_mouse.x <= (position.x + 30) &&
        win->pos_mouse.y >= position.y &&
        win->pos_mouse.y <= (position.y + 30))
            return sfTrue;
    return sfFalse;
}
