#ifndef PROJECT_MANAGER_H
#define  PROJECT_MANAGER_H

#include "stdbool.h"

#define MAX_PROJECTS 10

typedef struct Project {
	char name[100];
	char path[100];
} Project;

typedef enum Command {
	CMD_ADD,
	CMD_DELETE,
	CMD_LS,
	CMD_UNKNOWN
} Command;

extern Project projects[MAX_PROJECTS];
extern int project_count;
bool add_project(Project *p);
void get_project_input(Project *p);
bool load_storage_from_file(void);
bool save_storage_to_file(void);
bool delete_project_from_storage(char* name);
Command parse_command(const char *arg);

#endif