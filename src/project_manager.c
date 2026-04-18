#include <stdbool.h>
#include <string.h>
#include <stdio.h>

#include "../include/storage.h"
#include "../include/project_manager.h"

Project projects[MAX_PROJECTS];
int project_count = 0;

bool add_project(Project *p) {
	if(!p) return false;
	if(project_count < 0 || project_count >= MAX_PROJECTS) {
		printf("Keine Projekte können mehr hinzugefügt werden\n");
		return false;
	}
	projects[project_count++] = *p;		
	return true;
} 

void get_project_input(Project *p) {
	printf("Den Namen des Projekts eingeben\n");
	scanf("%s",p->name);
	printf("Den Pfad des Projekts eingeben\n");
	scanf("%s",p->path);
}

bool delete_project_from_storage(char* name) {
	// Index finden
	int i = 0;
	while(i < project_count && strcmp(projects[i].name,name)) {
		i++;
	}

	if(i == project_count) {
		return false;
	}

	for(int j = i; j < project_count - 1; j++) {
		projects[j] = projects[j + 1];
	}

	project_count--;

	save_storage_to_file();

	return true;
}

bool edit_project_path_entry(Project *p, const char *new_path) {
    if (!p || !new_path) return false;

    strncpy(p->path, new_path, sizeof(p->path) - 1);
    p->path[sizeof(p->path) - 1] = '\0';

    return true;
}


Project* get_project(const char *name) {
    if (!name || project_count <= 0) return NULL;

    for (int i = 0; i < project_count; i++) {
        if (strcmp(projects[i].name, name) == 0) {
            return &projects[i];
        }
    }

    return NULL;
}