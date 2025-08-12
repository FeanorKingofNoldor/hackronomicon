#ifndef TARGET_H
#define TARGET_H

typedef struct {
    char *name;
    char *target;
    char **results;
    int result_count;
} TargetInfo;

TargetInfo *target_get_info(void);
void target_free(TargetInfo *info);

#endif