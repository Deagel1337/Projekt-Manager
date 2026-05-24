#ifndef UTILS_H
#define UTILS_H

#include <linux/limits.h>
#include <stdbool.h>
#include <stdio.h>

typedef struct {
    char name[64];
    char path[256];
    char ide[32];
} AddArgs;

bool validate_project_path(const char* input, char *resolved, size_t size);
bool normalize_path(const char* input, char* output, size_t size);
int get_hook_dir_scripts(const char scripts_path[PATH_MAX], char scripts_output[10][PATH_MAX]);
int execute_bash_script(const char scripts_path[PATH_MAX]);
#endif