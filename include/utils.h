#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>
#include <stdio.h>

typedef struct {
    char name[64];
    char path[256];
    char ide[32];
} AddArgs;

bool validate_project_path(const char* input, char *resolved, size_t size);
bool normalize_path(const char* input, char* output, size_t size);

#endif