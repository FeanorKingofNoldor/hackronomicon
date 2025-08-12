#ifndef UI_H
#define UI_H

#include <ncurses.h>

// Color pairs
#define GREEN_TEXT 1
#define YELLOW_BORDER 2

void ui_init(void);
void ui_cleanup(void);
void ui_draw_welcome(void);
int ui_draw_menu(const char *title, const char *options[], int num_options);
char *ui_get_input(const char *prompt);

#endif