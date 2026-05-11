#include "../include/storage.h"
#include "../include/project_manager.h"
#include <string.h>
#include <stdio.h>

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
		char *hook_dir = strtok(NULL, "|");

		if(hook_dir == NULL)  {
			hook_dir = "";
		}

		if(name == NULL) {
			name = "0";
		}

		if(path == NULL) {
			path = "";
		}
		
		if(name && path) {
			strcpy(projects[project_count].name, name);
			strcpy(projects[project_count].path, path);
			strcpy(projects[project_count].hook_dir, hook_dir);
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
		char* hook_dir = projects[i].hook_dir;
		fprintf(fptr, "%s|%s|%s\n", name, path, hook_dir);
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

bool delete_project_from_storage_index(int index) {
	if(index >= project_count || strcmp(projects[index].name,"") == 0) {
		return false;
	}

	for(int i = index; i < project_count; i++) {
		projects[i] = projects[i + 1];
	}

	project_count--;

	save_storage_to_file();

	return true;
}