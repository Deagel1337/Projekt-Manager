#include "../include/hook_system.h"
#include "stdlib.h"
#include "string.h"
#include "stdio.h"

static int hook_count = 0;

static Hook *hooks[MAX_HOOKS] = { NULL };

int register_hook(char *name, char *path, HookHandler handler) {
    Hook *hook = malloc(sizeof(Hook));
    hook->name = strdup(name);
    hook->path = strdup(path);
    hook->handler = handler;

    Hook **hook_array = (Hook **) hooks;
    while(*hook_array) hook_array++;

    *hook_array = hook;
    hook_count++;
    return 0;
}

int free_hooks() {
    if(hook_count <= 0) return 1;

    for(int i = 0; i < hook_count; i++) {
        Hook *current_hook = hooks[i];
        free(current_hook);
    }

    return 0;
}

int execute_hooks() {
    if(hook_count <= 0) return 1;

    // Hier das skript im Ordner ausführen
    for(int i = 0; i < hook_count; i++) {
        Hook *hook = get_hook(i);
        system(hook->path);
    }
    return 0;
}

Hook *get_hook(int index) {
    if(index < 0 || index >= hook_count) {
        return NULL;
    }

    return hooks[index];
}
