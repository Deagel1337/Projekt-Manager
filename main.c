#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_PROJECTS 10

// Das Programm soll die folgenden Ziele erreichen:
// 1. Es soll den Projektnamen und den Pfad zum Projekt, sowie eine Notiz speichern können
// 2. Es soll zum Projekt wechseln können
// 3. Es muss Persistent sein, also Die Daten in einem eigenen Format spichern
// 3.1 Dafür sollen die folgenden Funktionen implementiert werden:
// 3.1.1 save_project_to_file
// 3.1.2 load_file
// 3.1.3 delete_project_from_file
// 4. Das Format für die Speicherung sieht wie gefolgt aus:// <name>|<pfad> z. B. ebs-master|/home/user/<user>/ebs
// Die | Pipe ist das Trennzeichen
// 5. Es soll Projekte aus der Liste entnehmen können
// 6. Eine Path-Validierung einbauen

typedef struct Project {
	char name[100];
	char path[100];
} Project;

typedef enum Command {
	CMD_ADD = 0,
	CMD_DELETE = 1,
	CMD_LS = 2
} Command;

static Project projects[MAX_PROJECTS];
static int projectCount = 0;

bool add_project(Project *p) {
	if(!p) return false;
	if(projectCount < 0 || projectCount >= MAX_PROJECTS) {
		printf("Keine Projekte können mehr hinzugefügt werden\n");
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

int main(int argc, char **argv) {
	if(argc <= 1 || argc > 2) {
		print_help();
		return 1;
	}

	// Argument überprüfen
	int numericArgument = atoi(argv[1]);
	switch((int) numericArgument) {
		case CMD_ADD:
			printf("Add ausgewählt\n");
			Project p;
			get_project_input(&p);
			if(add_project(&p)) {
				printf("Der Projekteintrag wurde erfolgreich hinzugefügt\n");
				list_projects();
			} else {
				printf("Das Einfügen des Projekts ist Fehlgeschlagen\n");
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

