#ifndef TARGETS_H
#define TARGETS_H

#include "target.h"

typedef struct {
    TargetInfo **targets;
    int count;
} TargetList;

TargetList *targets_load(const char *path);
void targets_save(TargetList *list, const char *path);
TargetInfo *targets_create(TargetList *list);
TargetInfo *targets_read(TargetList *list, const char *name);
void targets_update(TargetList *list, TargetInfo *info);
void targets_delete(TargetList *list, const char *name);
void targets_free(TargetList *list);

#endif