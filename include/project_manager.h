#ifndef PROJECT_MANAGER_H
#define  PROJECT_MANAGER_H

#include "stdbool.h"

#define MAX_PROJECTS 10

typedef struct Project {
	char name[100];
	char path[100];
	char hook_dir[100];
} Project;

extern Project projects[MAX_PROJECTS];
extern int project_count;

bool add_project(Project *p);
void get_project_input(Project *p);
bool edit_project_path_entry(Project *p, const char* new_path);
Project *get_project(const char *name);
Project *get_project_index(const int index);

#endif