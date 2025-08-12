#ifndef CONFIG_H
#define CONFIG_H

typedef struct {
    char *output_path;
    char *shodan_api;
    char *ai_prompt;
} Config;

Config *config_load(const char *path);
void config_default(const char *path);
void config_free(Config *cfg);

#endif