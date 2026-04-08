#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#define MAX_PROJECTS 10

// Das Programm soll die folgenden Ziele erreichen:
// 1. Es soll den Projektnamen und den Pfad zum Projekt, sowie eine Notiz speichern können
// 2. Es muss Persistent sein, also Die Daten in einem eigenen Format spichern
// 2.1 Dafür sollen die folgenden Funktionen implementiert werden:
// 2.1.1 load_storage_from_file 
// 2.1.2 save_storage_to_file
// 3. Das Format für die Speicherung sieht wie gefolgt aus:// <name>|<pfad> z. B. ebs-master|/home/user/<user>/ebs
// Die | Pipe ist das Trennzeichen
// 4. Es soll Projekte aus der Liste entnehmen können
// 5. Eine Path-Validierung einbauen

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

static Project projects[MAX_PROJECTS];
static int projectCount = 0;

bool add_project(Project *p) {
	if(!p) return false;
	if(projectCount < 0 || projectCount >= MAX_PROJECTS) {
		printf("Keine Projekte können mehr hinzugefügt werden\n");
		return false;
	}
	projects[projectCount++] = *p;		
	return true;
} 

void list_projects() {
	printf("Projektlistenausgabe\n");
	for(int i = 0; i < projectCount; i++) {
		printf("[%i] %s | %s\n", i, projects[i].name, projects[i].path);
	}
}

void print_help() {
	printf("Keine Argumente angegeben\nBitte einer der folgenden Funktion auswählen\n");
	printf("- [0] add\n- [1] delete\n- [2] ls");

}

void get_project_input(Project *p) {
	printf("Den Namen des Projekts eingeben\n");
	scanf("%s",p->name);
	printf("Den Pfad des Projekts eingeben\n");
	scanf("%s",p->path);
}

bool load_storage_from_file(void) {
	FILE* fptr;
	char *fileName = ".projects.proj";
	
	projectCount = 0;

	fptr = fopen(fileName, "r");

	if(fptr == NULL) {
		fptr = fopen(fileName, "w");
		if(fptr == NULL) {
			printf("Die Datei konnte nicht geöffnet werden\n");
			return false;
		}
		printf("Eine neue Datei wurde erstellt");	
		fclose(fptr);
		return true;
	}
	

	// Hier wird der Inhalt der Datei in den static storage geladen
	char line[100];

	while(fgets(line, sizeof(line), fptr)) {
		if(projectCount >= MAX_PROJECTS) {
		 printf("Warnung! Die maximale Anzahl an Projekten wurde erreicht!");
		 	fclose(fptr);
			return false;
		}

		line[strcspn(line, "\n")] = 0;
		
		char *name = strtok(line, "|");
		char *path = strtok(NULL, "|");
		
		if(name && path) {
			strcpy(projects[projectCount].name, name);
			strcpy(projects[projectCount].path, path);		
			projectCount++;
		}
	}

	fclose(fptr);
	return true;
}

bool save_storage_to_file(void) {
	if(projectCount > MAX_PROJECTS) {
		printf("Maximale Anzahl an Projekten erreicht!");
		return false;
	}

	FILE *fptr;
	char *fileName = ".projects.proj";

	fptr = fopen(fileName, "w");

	if(fptr == NULL) {
		printf("Die Datei konnte nicht geöffnet werden!");
		return false;
	}

	char line[100];
	
	for(int i = 0; i < projectCount; i++) {
		char* name = projects[i].name;
		char* path = projects[i].path;
		fprintf(fptr, "%s|%s\n", name, path);
	}

	fclose(fptr);
	return true;
}

Command parse_command(const char *arg) {
	if(strcmp(arg, "add") == 0) return CMD_ADD;
	if(strcmp(arg, "delete") == 0) return CMD_DELETE;
	if(strcmp(arg, "ls") == 0) return CMD_LS;


	return CMD_UNKNOWN;
}

int main(int argc, char **argv) {
	if(argc <= 1 || argc > 2) {
		print_help();
		return 1;
	}

	if(!load_storage_from_file()) {
		printf("Beim Laden der Datei ist ein Fehler aufgetreten!");
		return 1;
	}

	Command cmd = parse_command(argv[1]);

	switch(cmd) {
		case CMD_ADD:
			printf("Add ausgewählt\n");
			Project p;
			get_project_input(&p);
			if(add_project(&p)) {
    				if (save_storage_to_file()) {
        printf("Der Projekteintrag wurde erfolgreich hinzugefügt\n");
    				} else {
        				printf("Speichern fehlgeschlagen\n");
			    	}
			    	list_projects();
			}
			break;
		case CMD_DELETE:
			printf("Delete ausgewählt\n");
			printf("Nicht implementiert\n");
			break;
		case CMD_LS:
			printf("Ls ausgewählt\n");
			list_projects();
			break;
	}

	return 0;
}

