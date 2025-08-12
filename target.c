#include "target.h"
#include "ui.h"
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

TargetInfo *target_get_info(void) {
    TargetInfo *info = malloc(sizeof(TargetInfo));
    if (!info) return NULL;

    info->name = ui_get_input("Name your quarry (e.g., evilcorp):");
    if (!info->name || strlen(info->name) == 0) {
        free(info);
        return NULL;
    }

    info->target = ui_get_input("Target (IP/domain) or tome of targets (e.g., targets.txt):");
    if (!info->target || strlen(info->target) == 0) {
        free(info->name);
        free(info);
        return NULL;
    }

    info->results = NULL;
    info->result_count = 0;
    return info;
}

void target_free(TargetInfo *info) {
    if (info) {
        free(info->name);
        free(info->target);
        for (int i = 0; i < info->result_count; i++) {
            free(info->results[i]);
        }
        free(info->results);
        free(info);
    }
}