#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <limits.h>
#include <sys/stat.h>
#include <unistd.h>
#include "../include/utils.h"

bool normalize_path(const char* input, char* output, size_t size) {
    char* resolved = realpath(input, NULL);

    if(resolved == NULL) {
        return false;
    }

    strncpy(output, resolved, size -1);
    output[size - 1] = '\0';

    free(resolved);

    return true;
}


bool validate_project_path(const char* input, char *resolved, size_t size) {
    if(input == NULL || strlen(input) == 0) {
        printf("Pfad ist leer\n");
        return false;
    }

    if(!normalize_path(input, resolved, size)) {
        printf("Pfad konnte nicht aufgelöst werden\n");
        return false;
    }

    struct stat st;
    if(stat(resolved, &st) != 0) {
        printf("Pfad existiert nicht\n");
        return false;
    }

    if(!S_ISDIR(st.st_mode)) {
        printf("Pfad ist kein Verzeichnis\n");
        return false;
    }

    if(access(resolved, R_OK) != 0) {
        printf("Keine Leserechte\n");
        return false;
    }

    return true;
}

