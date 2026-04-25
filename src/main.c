#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "../include/project_manager.h"
#include"../include/command.h"
#include "../include/print.h"
#include "../include/storage.h"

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
// 7. [x] Eintrag bearbeiten
// 8. [ ] Bei add kann man noch --name und --path hinzufügen, damit können Skripte von außen auf die Funktion zugreifen
// 9. [ ] Projekte sollte man auch über die ID löschen
// 10. [x] Eine Hilfefunktion für jede cmd implementieren



int main(int argc, char **argv) {
	if(argc == 1) {
		print_help();
		return 1;
	}

	Command cmd = parse_command(argv[1]);
	bool name_tag_flag = false;
	bool path_tag_flag = false;

	if(cmd == CMD_ADD && argc > 3) {
		if(!(strcmp(argv[2], "--name") == 0 && strcmp(argv[4], "--path") == 0)) {
			print_add_help();
		}

		name_tag_flag = true;
		path_tag_flag = true;
	}

	if(cmd == CMD_DELETE && argc > 3) {
		int is_input_equal = strcmp(argv[2],"--name"); 
		if(is_input_equal == 0) {
			print_delete_help();
			return 1;
		}

		name_tag_flag = true;
	}

	if(cmd == CMD_EDIT && argc > 4) {
		print_edit_help();
		return 1;
	}

	if(!load_storage_from_file()) {
		printf("Beim Laden der Datei ist ein Fehler aufgetreten!\n");
		return 1;
	}

	switch(cmd) {
		case CMD_ADD: {
			Project p;

			if(name_tag_flag && path_tag_flag) {
				strncpy(p.name, argv[3], sizeof(p.name) - 1);
				p.name[sizeof(p.name) - 1] = '\0';
				strncpy(p.path, argv[5], sizeof(p.path) - 1);
				p.path[sizeof(p.path) - 1] = '\0';
			} else {
				get_project_input(&p);
			}

			if(!add_project(&p)) {
				printf("Projekt konnte nicht hinzugefügt werden\n");
				return 1;
			} else {
				printf("Das Projekt %s konnte hinzugefügt werden!", p.name);
			}

			break;
		}
		case CMD_DELETE: {
				if(project_count <= 0) {
					printf("Keine Projekte eingetragen");
					return 1;
				}

				if(!name_tag_flag) {
					int index = *argv[2] - '0';
	
					if(index >= project_count) {
						printf("Bitte den Index des Projekts angeben\n");
						return 1;
					}
	
					char project_name[100];
					strcpy(project_name, projects[index].name);

					if(delete_project_from_storage_index(index)) {	
						printf("Das Projekt %s wurde vom Storage entfernt\n", project_name);
					} else {
						printf("Das Projekt %s wurde im Storage nicht gefunden\n", project_name);
					}
				} else {
					char *name = argv[3];

					if(!delete_project_from_storage(name)) {
						printf("Das Projekt %s konnte nicht gefunden werden", name);
						return 1;
					}

					printf("Das Projekt %s wurde entfernt", name);
					return 0;
				}

				break;
		}
		case CMD_LS: {
			print_projects(projects, project_count);
			break;
		}
		case CMD_EDIT: {
			if(project_count <= 0) {
				printf("Keine Projekte eingetragen");
				return 1;
			}

			char *name = argv[2];
			char *new_path = argv[3];

			if(!name || !new_path) {
				print_edit_help();
				return 1;
			}

			Project *project_to_edit = get_project(name);
			
			if(!project_to_edit) {
				printf("Das Projekt wurde nicht gefunden!\n");
				return 0; 
			}

			if(!edit_project_path_entry(project_to_edit, new_path)) {
				printf("Das Bearbeiten des Projekt-Pfads ist fehlgeschlagen!\n");
				return 1;
			} else {
				save_storage_to_file();
				printf("Die Bearbeitung ist erfolgreich!\n");
				return 0;
			}
			break;
		}
		case CMD_UNKNOWN:
			return 1;
	}

	return 0;
}
