#include "menu.h"
#include "ui.h"

int menu_main(void) {
    const char *options[] = {
        "Reconnaissance",
        "Weaponization",
        "Delivery",
        "Exploitation",
        "Installation",
        "Command and Control",
        "Actions on Objectives",
        "Run All Stages",
        "Edit Config",
        "Exit"
    };
    return ui_draw_menu("Hackronomicon Main Grimoire", options, 10);
}

int menu_sub(int stage) {
    const char *recon_options[] = {"Nmap", "theHarvester", "Run All Tools", "Back"};
    // Placeholder for other stages
    if (stage == 1) { // Recon
        return ui_draw_menu("Reconnaissance Runes", recon_options, 4);
    }
    return 0; // Back for unimplemented stages
}