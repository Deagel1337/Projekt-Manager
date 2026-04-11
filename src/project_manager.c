#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include "../include/project_manager.h"
#include "../include/command.h"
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

Command parse_command(const char *arg) {
	if(arg == NULL) return CMD_UNKNOWN;
	if(strcmp(arg, "add") == 0) return CMD_ADD;
	if(strcmp(arg, "delete") == 0) return CMD_DELETE;
	if(strcmp(arg, "ls") == 0) return CMD_LS;


	return CMD_UNKNOWN;
}