/*
** EPITECH PROJECT, 2023
** my_paint
** File description:
** Public interface, data structures and asset paths for my_paint.
*/

#ifndef PAINT_H
    #define PAINT_H

    #include <SFML/Graphics.h>
    #include <SFML/Audio.h>
    #include <sys/stat.h>
    #include <fcntl.h>
    #include <stdlib.h>
    #include <string.h>
    #include <unistd.h>
    #include <math.h>
    #include <dirent.h>
    #include <stddef.h>

/*
** Exit codes mandated by the project subject: 0 on success, 84 on error.
*/
    #define SUCCESS 0
    #define ERROR 84

/* Write a string literal to the error output (length known at compile time). */
    #define PUT_ERR(s) (write(2, (s), sizeof(s) - 1))

/*
** Every runtime resource is resolved relative to the current working
** directory (the project root). Centralising the paths here keeps a single
** source of truth and makes the asset layout trivial to change.
*/
    #define ASSET_ICON(name) ("assets/icons/" name)
    #define ASSET_FONT ("assets/fonts/paint.otf")
    #define ASSET_HELP_TEXT ("assets/help.txt")
    #define OUTPUT_IMAGE ("my_paint.jpg")

/* Maximum number of brush points the canvas can hold (see win_t::points). */
    #define MAX_POINTS 500000

enum e_gui_state {
    NONE = 0,
    HOVER,
    PRESSED,
    RELEASED
};
typedef struct help {
    sfRenderWindow *win;
    sfEvent event;
    sfVideoMode mod;
} help_t;
typedef struct lis {
    sfRectangleShape *rect;
    sfText *text;
    char *str;
    struct lis *next;
} lis_t;
typedef struct menu {
    sfRenderWindow *win;
    sfEvent event;
    sfVideoMode mod;
    sfVector2i pos_mouse;
} menu_t;
typedef struct button_s {
    sfRectangleShape *rect;
    sfBool (*is_clicked)(struct button_s *, sfMouseButtonEvent *);
    sfBool (*is_hover)(struct button_s *, sfMouseMoveEvent *);
    enum e_gui_state state;
}button_s_t;
typedef struct tab_button {
    button_s_t *button;
    sfVector2f *position;
    float size_bord;
    sfColor *cont;
} tab_button_t;
typedef struct win {
    sfRenderWindow *win;
    sfEvent event;
    sfVideoMode mod;
    sfVector2i pos_mouse;
    sfCircleShape **cercle;
    sfText **text;
    sfFont *font;
    sfCircleShape *point;
    sfSprite *file;
    sfSprite *actu_tool;
    tab_button_t new_file;
    sfSprite *gum;
    sfSprite *paint;
    sfSprite *pinceau;
    sfSprite *tools;
    sfCircleShape *points[MAX_POINTS];
    sfColor font_color;
    sfSprite *circle;
    int nbPoints;
    sfSprite *size;
    sfSprite *formes;
    sfSprite *save;
    sfSprite *modify;
    sfCircleShape *forme_circle;
    sfRectangleShape *forme_rec;
    sfTexture *tex_pencil;
    sfTexture *tex_eraser;
    sfTexture *tex_brush;
    sfTexture *texture;
    sfTexture *icon_tex[16];
    int icon_tex_count;
    sfSprite *image_spt;
    sfTexture *image_txt;
    char *src;
    int verif;
    int check1;
    int check2;
    int verif3;
    sfSprite *help_spt;
    sfTexture *help_txt;
    sfRectangleShape *help_rect;
    char *helpos;
    sfText *test;
    sfTexture *txt;
} win_t;

/* --- Program lifecycle --- */
int crt_window(int argc, char **argv);
int help_paint(win_t *win, tab_button_t *tab);
void call(win_t *win, tab_button_t *tab);
int call2(win_t *win, tab_button_t *tab);
void destroy(win_t *win, tab_button_t *tab);
int destroy_points(sfCircleShape **points, int nbPoints);

/* --- Event handling --- */
void even(win_t *evt);
int events(win_t *win);
int help_events(win_t *win, sfColor *Colors);
int help_events2(win_t *win);
int help_crt_window(win_t *win);
int help2(win_t *win);

/* --- Rendering --- */
void display(win_t *win, tab_button_t *tab,
    sfCircleShape **points, int nbPoints);
void display1(win_t *win, tab_button_t *tab);
void display2(win_t *win, tab_button_t *tab);
int help_display(win_t *win);
int draw_cercle(win_t *win);
int drawing_circle(win_t *win);
int drawing_search(win_t *win, tab_button_t *tab);
void actu_tool(win_t *win);

/* --- Tools, widgets and assets --- */
void outils(win_t *win);
sfSprite *make_icon(win_t *win, const char *path, sfVector2f pos, float scale);
int setting_text(win_t *win);
int size_pen(win_t *win);
int new_file(win_t *win);
int create_button(win_t *win, tab_button_t *tab);
int verif_button(win_t *win, tab_button_t *tab);
int create_ep(win_t *win);
int circle_create(win_t *win);
int helping(win_t *win);
int create_helping(win_t *pt);

/* --- Buttons and geometry helpers --- */
button_s_t *init_button(tab_button_t tab);
sfBool verif_click(struct button_s *button, float x, float y);
sfBool verif_hover(struct button_s *button, float x, float y);
sfBool verif_hovering(sfRectangleShape *rect, float x, float y);
sfVector2f *setting_size(float xp, float yp, float xs, float ys);
sfColor *setting_color(sfColor outline, sfColor fill);
sfColor creat_color(sfUint8 a, sfUint8 b, sfUint8 g, sfUint8 r);
sfCircleShape *create_circle(sfVector2f position, double radius);
sfCircleShape *create_circle2(sfVector2f position, double radius, win_t *win);
sfRectangleShape *create_rectangle(sfVector2f position);

/* --- Colours and image import --- */
sfBool verif_color(sfCircleShape *circle, win_t *win);
int verif_image(char *str);
int draw_image(win_t *win);

/* --- File browser and string helpers --- */
void scan(win_t *win);
int help_scan(menu_t *win, lis_t *list);
int show2(lis_t **list);
int setting_file(lis_t **list, win_t *wins);
int add_fin(void *data, char *str);
int my_strlen(char *str);
char *my_strdup(char *str);
#endif
