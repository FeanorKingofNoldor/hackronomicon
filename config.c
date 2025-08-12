#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Config *config_load(const char *path) {
    FILE *fp = fopen(path, "r");
    if (!fp) return NULL;

    Config *cfg = malloc(sizeof(Config));
    if (!cfg) {
        fclose(fp);
        return NULL;
    }

    // Simple manual parsing (assumes fixed format for now)
    char line[512];
    cfg->output_path = NULL;
    cfg->shodan_api = NULL;
    cfg->ai_prompt = NULL;

    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, "output_path")) {
            cfg->output_path = strdup(strchr(line, '"') + 1);
            *strchr(cfg->output_path, '"') = '\0';
        } else if (strstr(line, "shodan_api")) {
            cfg->shodan_api = strdup(strchr(line, '"') + 1);
            *strchr(cfg->shodan_api, '"') = '\0';
        } else if (strstr(line, "ai_prompt")) {
            cfg->ai_prompt = strdup(strchr(line, '"') + 1);
            *strchr(cfg->ai_prompt, '"') = '\0';
        }
    }

    fclose(fp);
    return cfg;
}

void config_default(const char *path) {
    FILE *fp = fopen(path, "w");
    if (!fp) return;

    fprintf(fp, "{\n");
    fprintf(fp, "  \"output_path\": \"./hackronomicon_results/\",\n");
    fprintf(fp, "  \"shodan_api\": \"\",\n");
    fprintf(fp, "  \"ai_prompt\": \"You’re a pentesting grimoire. Analyze outputs. Return JSON: next_stage (str), tool (str), reason (str). Follow Cyber Kill Chain.\"\n");
    fprintf(fp, "}\n");

    fclose(fp);
}

void config_free(Config *cfg) {
    if (cfg) {
        free(cfg->output_path);
        free(cfg->shodan_api);
        free(cfg->ai_prompt);
        free(cfg);
    }
}