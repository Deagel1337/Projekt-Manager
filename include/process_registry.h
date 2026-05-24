#ifndef PROCESS_REGISTRY_H
#define PROCESS_REGISTRY_H

#include <linux/limits.h>
#include "project_manager.h"

typedef struct {
    char active_project[PATH_MAX];
    Project projects[MAX_PROJECTS];
} ProcessRegistry;

#endif