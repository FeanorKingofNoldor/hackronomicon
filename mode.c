#include "mode.h"
#include "ui.h"

char mode_select(void) {
    const char *options[] = {"Manual", "AI-driven"};
    int choice = ui_draw_menu("Choose your incantation:", options, 2);
    if (choice == 0) return 'M'; // Default on Esc
    return (choice == 1) ? 'M' : 'A';
}