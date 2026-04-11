#include "../include/project_manager.h"
#include <stdbool.h>
#include <string.h>
#include <stdio.h>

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

bool load_storage_from_file(void) {
	FILE* fptr;
	char *file_name = ".projects.proj";
	
	project_count = 0;

	fptr = fopen(file_name, "r");

	if(fptr == NULL) {
		fptr = fopen(file_name, "w");
		if(fptr == NULL) {
			printf("Die Datei konnte nicht geöffnet werden\n");
			return false;
		}
		printf("Eine neue Datei wurde erstellt\n");	
		fclose(fptr);
		return true;
	}
	

	// Hier wird der Inhalt der Datei in den static storage geladen
	char line[100];

	while(fgets(line, sizeof(line), fptr)) {
		if(project_count >= MAX_PROJECTS) {
		 printf("Warnung! Die maximale Anzahl an Projekten wurde erreicht!\n");
		 	fclose(fptr);
			return false;
		}

		line[strcspn(line, "\n")] = 0;
		
		char *name = strtok(line, "|");
		char *path = strtok(NULL, "|");
		
		if(name && path) {
			strcpy(projects[project_count].name, name);
			strcpy(projects[project_count].path, path);		
			project_count++;
		}
	}

	fclose(fptr);
	return true;
}

bool save_storage_to_file(void) {
	if(project_count > MAX_PROJECTS) {
		printf("Maximale Anzahl an Projekten erreicht!\n");
		return false;
	}

	FILE *fptr;
	char *file_name = ".projects.proj";

	fptr = fopen(file_name, "w");

	if(fptr == NULL) {
		printf("Die Datei konnte nicht geöffnet werden!\n");
		return false;
	}
	
	for(int i = 0; i < project_count; i++) {
		char* name = projects[i].name;
		char* path = projects[i].path;
		fprintf(fptr, "%s|%s\n", name, path);
	}

	fclose(fptr);
	return true;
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