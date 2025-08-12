#ifndef TOOLS_H
#define TOOLS_H

#include "target.h"

void tools_run(int stage, int tool, const char *target, const char *output_dir, char mode, TargetInfo *info);
void tools_run_all(int stage, const char *target, const char *output_dir, char mode, TargetInfo *info);

#endif