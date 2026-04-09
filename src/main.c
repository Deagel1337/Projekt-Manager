#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#define MAX_PROJECTS 10

// Das Programm soll die folgenden Ziele erreichen:
// 1. [x] Es soll den Projektnamen und den Pfad zum Projekt, sowie eine Notiz speichern können
// 2. [x] Es muss Persistent sein, also Die Daten in einem eigenen Format spichern
// 2.1 [x] Dafür sollen die folgenden Funktionen implementiert werden:
// 2.1.1 [x] load_storage_from_file 
// 2.1.2 [x] save_storage_to_file
// 3. [x] Das Format für die Speicherung sieht wie gefolgt aus: <name>|<pfad> z. B. ebs-master|/home/user/<user>/ebs
// 4. [x] Die | Pipe ist das Trennzeichen
// 5. [x] Es soll Projekte aus der Liste entnehmen können
// 6. [ ] Eine Path-Validierung einbauen
// 7. [ ] Eintrag bearbeiten
// 8. [ ] Bei add kann man noch --name und --path hinzufügen, damit können Skripte von außen auf die Funktion zugreifen
// 9. [ ] Projekte sollte man auch über die ID löschen
// 10. [ ] Eine Hilfefunktion für jede cmd implementieren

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
static int project_count = 0;

bool add_project(Project *p) {
	if(!p) return false;
	if(project_count < 0 || project_count >= MAX_PROJECTS) {
		printf("Keine Projekte können mehr hinzugefügt werden\n");
		return false;
	}
	projects[project_count++] = *p;		
	return true;
} 

void set_dynamic_table_width(int *max_name, int *max_path) {
	*max_name = 4;
	*max_path = 4;

	for(int i = 0; i < project_count; i++) {
		int name_len = strlen(projects[i].name);
		int path_len = strlen(projects[i].path);

		if(name_len > *max_name) *max_name = name_len;
		if(path_len > *max_path ) *max_path = path_len;
	}
}

void list_projects() {
	int max_name, max_path;
	
	set_dynamic_table_width(&max_name, &max_path);
	
	if(max_name == 0 && max_path == 0) {
		printf("Beim setzen der dynamischen Breite der Tabelle ist ein Fehler aufgetreten");
	} 
	
	printf("%-5s %-*s %-*s\n", "ID", max_name, "NAME", max_path, "PATH");

	for (int i = 0; i < project_count; i++) {
    		printf("%-5d %-*s %-*s\n",
           		i,
           		max_name, 
			projects[i].name,
        	   	max_path, 
			projects[i].path
			);
	}
}

void print_help() {
    printf("Benutzung: proj <command>\n\n");
    printf("Befehle:\n");
    printf("  add      Speichert den Projektnamen und den Pfad\n");
    printf("  delete   Löscht den Projekteintrag\n");
    printf("  ls       Zeigt alle Einträge\n");
}

void print_delete_help() {
	printf("Benutzung: delete <project_name>\n\n");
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

int main(int argc, char **argv) {
	if(argc == 1) {
		print_help();
		return 1;
	}

	Command cmd = parse_command(argv[1]);

	if(cmd == CMD_DELETE && argc > 3) {
		print_delete_help();
		return 1;
	}

	if(!load_storage_from_file()) {
		printf("Beim Laden der Datei ist ein Fehler aufgetreten!\n");
		return 1;
	}

	switch(cmd) {
		case CMD_ADD: {
				Project p;
				
				// Setzt die Felder des Projekts mit Benutzereingaben
				get_project_input(&p);

				if(add_project(&p)) {
						if (save_storage_to_file()) {
							printf("Der Projekteintrag wurde erfolgreich hinzugefügt\n");
						} else {
							printf("Speichern fehlgeschlagen\n");
						}
				}
				break;
		}
		case CMD_DELETE: {
				char *name = argv[2];
				if(name == NULL) {
					printf("Bitte den Namen des Projekts mitgeben\n");
					return -1;
				}
				
				if(delete_project_from_storage(name)) {
					printf("Das Projekt %s wurde vom Storage entfernt\n", name);
				} else {
					printf("Das Projekt %s wurde im Storage nicht gefunden\n", name);
				}
				break;
		}
		case CMD_LS: {
			list_projects();
			break;
		}
		case CMD_UNKNOWN:
			return 1;
	}

	return 0;
}

