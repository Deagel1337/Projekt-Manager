#ifndef HOOK_SYSTEM_H
#define HOOK_SYSTEM_H

#define MAX_HOOKS 10

typedef int (*HookHandler)();

typedef struct {
    char *name;
    char *path;
    HookHandler handler;
} Hook;

int register_hook(char *name, char *path, HookHandler handler);
int free_hooks();
int execute_hooks();

#endif