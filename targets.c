#include "targets.h"
#include "ui.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

TargetList *targets_load(const char *path) {
    FILE *fp = fopen(path, "r");
    if (!fp) return NULL;

    TargetList *list = malloc(sizeof(TargetList));
    list->count = 0;
    list->targets = NULL;

    char buffer[4096];
    size_t len = fread(buffer, 1, sizeof(buffer) - 1, fp);
    buffer[len] = '\0';
    fclose(fp);

    for (char *p = buffer; *p; p++) {
        if (*p == '{') list->count++;
    }

    list->targets = malloc(sizeof(TargetInfo *) * list->count);
    char *p = buffer;
    for (int i = 0; i < list->count; i++) {
        list->targets[i] = malloc(sizeof(TargetInfo));
        list->targets[i]->results = NULL;
        list->targets[i]->result_count = 0;

        p = strchr(p, '"') + 1; // "name"
        p = strchr(p, '"') + 1; // Value start
        char *end = strchr(p, '"');
        list->targets[i]->name = strndup(p, end - p);

        p = strstr(p, "\"target\"") + 9; // ":\""
        p = strchr(p, '"') + 1;
        end = strchr(p, '"');
        list->targets[i]->target = strndup(p, end - p);

        p = strstr(p, "\"results\"") + 10; // "["
        if (*p == '[') {
            p++;
            while (*p != ']') {
                if (*p == '"') {
                    p++;
                    end = strchr(p, '"');
                    list->targets[i]->results = realloc(list->targets[i]->results,
                                                        sizeof(char *) * (list->targets[i]->result_count + 1));
                    list->targets[i]->results[list->targets[i]->result_count] = strndup(p, end - p);
                    list->targets[i]->result_count++;
                    p = end + 1;
                }
                p++;
            }
        }
    }
    return list;
}

void targets_save(TargetList *list, const char *path) {
    FILE *fp = fopen(path, "w");
    if (!fp) return;

    fprintf(fp, "[\n");
    for (int i = 0; i < list->count; i++) {
        fprintf(fp, "  {\"name\": \"%s\", \"target\": \"%s\", \"results\": [", list->targets[i]->name, list->targets[i]->target);
        for (int j = 0; j < list->targets[i]->result_count; j++) {
            fprintf(fp, "\"%s\"", list->targets[i]->results[j]);
            if (j < list->targets[i]->result_count - 1) fprintf(fp, ",");
        }
        fprintf(fp, "]}");
        if (i < list->count - 1) fprintf(fp, ",\n");
        else fprintf(fp, "\n");
    }
    fprintf(fp, "]\n");
    fclose(fp);
}

TargetInfo *targets_create(TargetList *list) {
    TargetInfo *info = target_get_info();
    if (!info) return NULL;

    list->targets = realloc(list->targets, sizeof(TargetInfo *) * (list->count + 1));
    list->targets[list->count] = info;
    list->count++;
    return info;
}

TargetInfo *targets_read(TargetList *list, const char *name) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->targets[i]->name, name) == 0) return list->targets[i];
    }
    return NULL;
}

void targets_update(TargetList *list, TargetInfo *info) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->targets[i]->name, info->name) == 0) {
            target_free(list->targets[i]);
            list->targets[i] = info;
            return;
        }
    }
}

void targets_delete(TargetList *list, const char *name) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->targets[i]->name, name) == 0) {
            target_free(list->targets[i]);
            for (int j = i; j < list->count - 1; j++) {
                list->targets[j] = list->targets[j + 1];
            }
            list->count--;
            list->targets = realloc(list->targets, sizeof(TargetInfo *) * list->count);
            return;
        }
    }
}

void targets_free(TargetList *list) {
    if (list) {
        for (int i = 0; i < list->count; i++) {
            target_free(list->targets[i]);
        }
        free(list->targets);
        free(list);
    }
}