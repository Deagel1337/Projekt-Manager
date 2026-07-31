#ifndef PROJECT_MANAGER_H
#define  PROJECT_MANAGER_H

#include "stdbool.h"

#define MAX_PROJECTS 10
#define NAME_LENGTH 100

typedef struct Project {
	char name[NAME_LENGTH];
	char path[100];
	char hook_dir[100];
} Project;

extern Project projects[MAX_PROJECTS];
extern int project_count;

bool add_project(Project *p);
void get_project_input(Project *p);
bool edit_project_path_entry(Project *p, const char* new_path);
bool edit_project_hook_dir_entry(Project *p, const char* new_hook_dir_path);
char* get_project_name(const int *index);
Project *get_project(const char *name);
Project *get_project_index(const int index);

#endif