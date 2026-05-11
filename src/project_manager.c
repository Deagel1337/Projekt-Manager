#include <stdbool.h>
#include <string.h>
#include <stdio.h>

#include "../include/storage.h"
#include "../include/project_manager.h"

Project projects[MAX_PROJECTS] = {0};
int project_count = 0;

bool add_project(Project *p) {
	if(!p) return false;
	if(project_count < 0 || project_count >= MAX_PROJECTS) {
		printf("Keine Projekte können mehr hinzugefügt werden\n");
		return false;
	}
	projects[project_count++] = *p;		
	return save_storage_to_file();
} 

void get_project_input(Project *p) {
	printf("Den Namen des Projekts eingeben\n");
	scanf("%s",p->name);
	printf("Den Pfad des Projekts eingeben\n");
	scanf("%s",p->path);
}

bool edit_project_path_entry(Project *p, const char *new_path) {
    if (!p || !new_path) return false;

    strncpy(p->path, new_path, sizeof(p->path) - 1);
    p->path[sizeof(p->path) - 1] = '\0';

    return true;
}

bool edit_project_hook_dir_entry(Project *p, const char* new_hook_dir_path) {
	if(!p || !new_hook_dir_path) return false;
	
	strncpy(p->hook_dir, new_hook_dir_path, sizeof(p->hook_dir) - 1);
	p->hook_dir[sizeof(p->hook_dir) -1] = '\0';

	return true;
}


// Holt das erste Projekt mit diesem Namen
Project *get_project(const char *name) {
    if (!name || project_count <= 0) return NULL;

    for (int i = 0; i < project_count; i++) {
        if (strcmp(projects[i].name, name) == 0) {
            return &projects[i];
        }
    }

    return NULL;
}

char* get_project_name(const int *index) {
	if(*index < 0 || *index >= project_count) {
		return "";
	}

	return projects[*index].name;
}

Project *get_project_index(const int index) {
	if (index < 0 || index > project_count) return NULL;

	return &projects[index];
}