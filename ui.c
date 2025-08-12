#include "ui.h"
#include <string.h>
#include <stdlib.h>

static const char *banner = \
"#     #\n"
"#     #   ##    ####  #    # #####   ####\n"
"#     #  #  #  #    # #   #  #    # #    #\n"
"####### #    # #      ####   #    # #    #\n"
"#     # ###### #      #  #   #####  #    #\n"
"#     # #    # #    # #   #  #   #  #    #\n"
"#     # #    #  ####  #    # #    #  ####\n";

void ui_init(void) {
    initscr();
    start_color();
    init_pair(GREEN_TEXT, COLOR_GREEN, COLOR_BLACK);
    init_pair(YELLOW_BORDER, COLOR_YELLOW, COLOR_BLACK);
    attron(COLOR_PAIR(GREEN_TEXT));
    curs_set(0);
    keypad(stdscr, TRUE);
}

void ui_cleanup(void) {
    endwin();
}

void ui_draw_welcome(void) {
    clear();
    mvprintw(0, 0, "%s", banner);
    mvprintw(8, 0, "Hackronomicon v0.1 - Summon the Dark Arts of Pentesting");
    mvprintw(9, 0, "Press any key to enter the grimoire...");
    refresh();
    getch();
}

int ui_draw_menu(const char *title, const char *options[], int num_options) {
    WINDOW *menu_win = newwin(num_options + 4, 50, 5, 15);
    wattron(menu_win, COLOR_PAIR(YELLOW_BORDER));
    box(menu_win, 0, 0);
    wattron(menu_win, COLOR_PAIR(GREEN_TEXT));
    mvwprintw(menu_win, 1, 2, "%s", title);

    int highlight = 0;
    int ch;

    while (1) {
        for (int i = 0; i < num_options; i++) {
            if (i == highlight) wattron(menu_win, A_REVERSE);
            mvwprintw(menu_win, i + 2, 2, "%d) %s", i + 1, options[i]);
            if (i == highlight) wattroff(menu_win, A_REVERSE);
        }
        wrefresh(menu_win);

        ch = getch();
        switch (ch) {
            case KEY_UP:
                if (highlight > 0) highlight--;
                break;
            case KEY_DOWN:
                if (highlight < num_options - 1) highlight++;
                break;
            case '\n':
                delwin(menu_win);
                return highlight + 1; // 1-based
            case 27: // Esc
                delwin(menu_win);
                return 0; // Back/Exit
        }
    }
}

char *ui_get_input(const char *prompt) {
    WINDOW *input_win = newwin(5, 50, 10, 15);
    wattron(input_win, COLOR_PAIR(YELLOW_BORDER));
    box(input_win, 0, 0);
    wattron(input_win, COLOR_PAIR(GREEN_TEXT));
    mvwprintw(input_win, 1, 2, "%s", prompt);
    wmove(input_win, 2, 2);
    wrefresh(input_win);

    char *input = malloc(256);
    if (!input) return NULL;

    echo();
    curs_set(1);
    wgetnstr(input_win, input, 255);
    noecho();
    curs_set(0);

    delwin(input_win);
    return input;
}