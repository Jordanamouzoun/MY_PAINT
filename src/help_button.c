/*
** EPITECH PROJECT, 2023
** my_paint
** File description:
** The "Help" window: loads the help text file and shows it in a sub-window.
*/

#include "paint.h"

static void evening(win_t *pt, help_t *win)
{
    while (sfRenderWindow_pollEvent(win->win, &(win->event))) {
        if (win->event.type == sfEvtClosed)
            sfRenderWindow_close(win->win);
        if (sfKeyboard_isKeyPressed(sfKeyQ))
            sfRenderWindow_close(pt->win);
    }
}

// Read a whole file into a NUL-terminated buffer. Returns NULL (instead of
// crashing) on any failure, and allocates st_size + 1 bytes so the terminator
// never writes past the buffer -- the original code did neither.
static char *load_file_in_mem(char const *filepath)
{
    struct stat inf;
    char *s;
    int fd;
    long size;

    if (stat(filepath, &inf) == -1)
        return NULL;
    fd = open(filepath, O_RDONLY);
    if (fd == -1)
        return NULL;
    s = malloc(inf.st_size + 1);
    if (s == NULL)
        return (close(fd), NULL);
    size = read(fd, s, inf.st_size);
    close(fd);
    if (size < 0)
        return (free(s), NULL);
    s[size] = '\0';
    return s;
}

int create_helping(win_t *pt)
{
    help_t *win = malloc(sizeof(help_t));
    char *text = load_file_in_mem(ASSET_HELP_TEXT);

    if (win == NULL)
        return (free(text), ERROR);
    memset(win, 0, sizeof(*win));
    if (text != NULL) {
        free(pt->helpos);
        pt->helpos = text;
        sfText_setString(pt->test, pt->helpos);
    }
    win->mod = (sfVideoMode){1920, 1080, 32};
    win->win = sfRenderWindow_create(win->mod, "HELP", sfClose | sfResize, NULL);
    while (sfRenderWindow_isOpen(win->win)) {
        evening(pt, win);
        sfRenderWindow_clear(win->win, sfWhite);
        sfRenderWindow_drawText(win->win, pt->test, NULL);
        sfRenderWindow_display(win->win);
    }
    sfRenderWindow_destroy(win->win);
    free(win);
    return SUCCESS;
}

int helping(win_t *win)
{
    win->help_rect = sfRectangleShape_create();
    win->test = sfText_create();
    sfText_setFont(win->test, win->font);
    sfText_setFillColor(win->test, sfBlack);
    sfText_setScale(win->test, (sfVector2f){1, 1});
    sfText_setPosition(win->test, (sfVector2f){20, 20});
    sfRectangleShape_setPosition(win->help_rect, (sfVector2f){1780, 0});
    sfRectangleShape_setOutlineColor(win->help_rect, sfBlack);
    sfRectangleShape_setOutlineThickness(win->help_rect, 1);
    sfRectangleShape_setFillColor(win->help_rect, sfWhite);
    sfRectangleShape_setSize(win->help_rect, (sfVector2f){140, 140});
    win->help_spt = sfSprite_create();
    win->help_txt = sfTexture_createFromFile(ASSET_ICON("helping.png"), NULL);
    sfSprite_setTexture(win->help_spt, win->help_txt, sfTrue);
    sfSprite_setPosition(win->help_spt, (sfVector2f){1790, 5});
    sfSprite_setScale(win->help_spt, (sfVector2f){0.5, 0.5});
    return SUCCESS;
}
