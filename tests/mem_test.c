/*
** EPITECH PROJECT, 2023
** my_paint
** File description:
** Headless memory test for the display-independent code paths.
**
** It calls the project's real functions and frees with the same patterns as
** destroy.c / scan.c, so AddressSanitizer + LeakSanitizer + UBSan validate the
** memory-safety fixes without needing an X display:
**   - init_button() allocation size (heap-buffer-overflow on the old code)
**   - file-browser list build + teardown (leak / double-free on the old code)
**   - verif_image() bounds guard (heap out-of-bounds read on the old code)
**   - my_strdup() / my_strlen() / shape create + destroy
**
** Build & run:  make memtest
*/
#include "paint.h"
#include <unistd.h>

static void test_strings(void)
{
    char *s = my_strdup("hello my_paint");

    if (my_strlen(s) != 14)
        PUT_ERR("mem_test: strdup length mismatch\n");
    free(s);
}

static void test_verif_image(void)
{
    const char *cases[] = {"photo.png", "img.jpg", "g", "ng", "png",
        ".", "..", "a.p", "noext", "", "x.PNG", NULL};

    for (int i = 0; cases[i] != NULL; i++)
        (void)verif_image((char *)cases[i]);
}

static void test_shapes(void)
{
    win_t *win = malloc(sizeof(win_t));
    sfRectangleShape *r = create_rectangle((sfVector2f){10, 10});
    sfCircleShape *c = create_circle((sfVector2f){0, 0}, 15);
    sfCircleShape *c2;

    memset(win, 0, sizeof(*win));
    c2 = create_circle2((sfVector2f){0, 0}, 20, win);
    sfRectangleShape_destroy(r);
    sfCircleShape_destroy(c);
    sfCircleShape_destroy(c2);
    free(win);
}

// Mirror call2()'s button allocation and destroy_button()'s teardown.
static void test_buttons(void)
{
    tab_button_t tab[12];

    memset(tab, 0, sizeof(tab));
    for (int a = 0; a < 12; a++) {
        tab[a].position = setting_size(a * 100, 0, 100, 140);
        tab[a].cont = setting_color(sfBlack, sfWhite);
        tab[a].size_bord = 0.5;
        tab[a].button = init_button(tab[a]);
    }
    for (int a = 0; a < 12; a++) {
        if (tab[a].button != NULL) {
            sfRectangleShape_destroy(tab[a].button->rect);
            free(tab[a].button);
        }
        free(tab[a].position);
        free(tab[a].cont);
    }
}

// Mirror show2()/add_fin() list building and scan.c's destroying() teardown.
static void test_list(void)
{
    lis_t *list = NULL;
    lis_t *next;

    add_fin(&list, "one.png");
    add_fin(&list, "two.jpg");
    add_fin(&list, "three.png");
    while (list != NULL) {
        next = list->next;
        sfRectangleShape_destroy(list->rect);
        sfText_destroy(list->text);
        free(list->str);
        free(list);
        list = next;
    }
}

int main(void)
{
    test_strings();
    test_verif_image();
    test_shapes();
    test_buttons();
    test_list();
    write(1, "ALL MEMORY TESTS COMPLETED\n", 27);
    return 0;
}
