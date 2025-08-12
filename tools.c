#include "tools.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdio.h>

void tools_run(int stage, int tool, const char *target, const char *output_dir, char mode, TargetInfo *info) {
    (void)mode; // Silence warning for now
    char cmd[512];
    char timestamp[20];
    time_t now = time(NULL);
    strftime(timestamp, sizeof(timestamp), "%Y%m%d_%H%M%S", localtime(&now));

    if (stage == 1) { // Recon
        const char *tool_name = (tool == 1) ? "nmap" : "theHarvester";
        snprintf(cmd, sizeof(cmd), "%s %s > %s/recon/%s_%s.txt 2>/dev/null",
                 tool_name, target, output_dir, tool_name, timestamp);
        system(cmd);

        // Stub: Fake results for now
        info->results = realloc(info->results, sizeof(char *) * (info->result_count + 1));
        info->results[info->result_count] = strdup("Port 80 open"); // Placeholder
        info->result_count++;
    }
    // Placeholder for other stages
}

void tools_run_all(int stage, const char *target, const char *output_dir, char mode, TargetInfo *info) {
    if (stage == 0 || stage == 1) { // All or Recon
        tools_run(1, 1, target, output_dir, mode, info); // Nmap
        tools_run(1, 2, target, output_dir, mode, info); // theHarvester
    }
    // Placeholder for full chain
}