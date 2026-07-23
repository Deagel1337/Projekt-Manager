#ifndef PROCESS_REGISTRY_H
#define PROCESS_REGISTRY_H

#include <linux/limits.h>

typedef struct {
    char active_project[PATH_MAX];
    char previous_project[PATH_MAX];
} AppState;

void save_state(AppState *state);
void load_state(AppState *state);


#endif