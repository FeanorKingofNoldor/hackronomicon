#include "hackronomicon.h"
#include <stdlib.h>
#include <string.h>


int main() {
    ui_init();
    ui_draw_welcome();

    Config *cfg = config_load("config.json");
    if (!cfg) {
        config_default("config.json");
        cfg = config_load("config.json");
    }

    TargetList *targets = targets_load("targets.json");
    if (!targets) {
        targets = malloc(sizeof(TargetList));
        targets->targets = NULL;
        targets->count = 0;
    }

    char mode = mode_select();
    int stage;

    while ((stage = menu_main()) != 0) {
        if (stage == 9) {
            const char *crud_options[] = {"Create Target", "List Targets", "Update Target", "Delete Target", "Back"};
            int crud_choice = ui_draw_menu("Manage Targets", crud_options, 5);
            switch (crud_choice) {
                case 1: targets_create(targets); break;
                case 2: /* List - TBD */ break;
                case 3: /* Update - TBD */ break;
                case 4: /* Delete - TBD */ break;
                case 0: case 5: break;
            }
            targets_save(targets, "targets.json");
            continue;
        }

        TargetInfo *target = target_get_info();
        if (!target) continue;

        if (stage == 8) {
            tools_run_all(0, target->target, cfg->output_path, mode, target);
        } else {
            int tool = menu_sub(stage);
            if (tool != 0) {
                tools_run(stage, tool, target->target, cfg->output_path, mode, target);
            }
        }

        int exists = 0;
        for (int i = 0; i < targets->count; i++) {
            if (strcmp(targets->targets[i]->name, target->name) == 0) {
                exists = 1;
                break;
            }
        }
        if (!exists) {
            targets_create(targets);
            targets->targets[targets->count - 1] = target;
        } else {
            target_free(target);
        }
    }

    targets_save(targets, "targets.json");
    targets_free(targets);
    config_free(cfg);
    ui_cleanup();
    return 0;
}