#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include "../include/project_manager.h"
#include"../include/command.h"
#include "../include/print.h"
#include "../include/storage.h"

// int main(int argc, char **argv) {
// 	if(argc == 1) {
// 		print_help();
// 		return 1;
// 	}

// 	Command_alt cmd = parse_command(argv[1]);
// 	bool name_tag_flag = false;
// 	bool path_tag_flag = false;

// 	if(cmd == CMD_ADD && argc > 3) {
// 		if(!(strcmp(argv[2], "--name") == 0 && strcmp(argv[4], "--path") == 0)) {
// 			print_add_help();
// 		}

// 		name_tag_flag = true;
// 		path_tag_flag = true;
// 	}

// 	if(cmd == CMD_DELETE && argc > 3) {
// 		if(strcmp(argv[2],"--name") == 0) {
// 			print_delete_help();
// 			return 1;
// 		}

// 		name_tag_flag = true;
// 	}

// 	if(cmd == CMD_EDIT && argc > 4) {
// 		print_edit_help();
// 		return 1;
// 	}

// 	if(!load_storage_from_file()) {
// 		printf("Beim Laden der Datei ist ein Fehler aufgetreten!\n");
// 		return 1;
// 	}

// 	switch(cmd) {
// 		case CMD_ADD: {
// 			Project p;

// 			if(name_tag_flag && path_tag_flag) {
// 				strncpy(p.name, argv[3], sizeof(p.name) - 1);
// 				p.name[sizeof(p.name) - 1] = '\0';
// 				strncpy(p.path, argv[5], sizeof(p.path) - 1);
// 				p.path[sizeof(p.path) - 1] = '\0';
// 			} else {
// 				get_project_input(&p);
// 			}

// 			if(!add_project(&p)) {
// 				printf("Projekt konnte nicht hinzugefügt werden\n");
// 				return 1;
// 			} else {
// 				printf("Das Projekt %s konnte hinzugefügt werden!", p.name);
// 			}

// 			break;
// 		}
// 		case CMD_DELETE: {
// 				if(project_count <= 0) {
// 					printf("Keine Projekte eingetragen");
// 					return 1;
// 				}

// 				if(!name_tag_flag) {
// 					int index = *argv[2] - '0';
	
// 					if(index >= project_count) {
// 						printf("Bitte den Index des Projekts angeben\n");
// 						return 1;
// 					}
	
// 					char project_name[100];
// 					strcpy(project_name, projects[index].name);

// 					if(delete_project_from_storage_index(index)) {	
// 						printf("Das Projekt %s wurde vom Storage entfernt\n", project_name);
// 					} else {
// 						printf("Das Projekt %s wurde im Storage nicht gefunden\n", project_name);
// 					}
// 				} else {
// 					char *name = argv[3];

// 					if(!delete_project_from_storage(name)) {
// 						printf("Das Projekt %s konnte nicht gefunden werden", name);
// 						return 1;
// 					}

// 					printf("Das Projekt %s wurde entfernt", name);
// 					return 0;
// 				}

// 				break;
// 		}
// 		case CMD_LS: {
// 			print_projects(projects, project_count);
// 			break;
// 		}
// 		case CMD_EDIT: {
// 			if(project_count <= 0) {
// 				printf("Keine Projekte eingetragen");
// 				return 1;
// 			}

// 			char *name = argv[2];
// 			char *new_path = argv[3];

// 			if(!name || !new_path) {
// 				print_edit_help();
// 				return 1;
// 			}

// 			Project *project_to_edit = get_project(name);
			
// 			if(!project_to_edit) {
// 				printf("Das Projekt wurde nicht gefunden!\n");
// 				return 0; 
// 			}

// 			if(!edit_project_path_entry(project_to_edit, new_path)) {
// 				printf("Das Bearbeiten des Projekt-Pfads ist fehlgeschlagen!\n");
// 				return 1;
// 			} else {
// 				save_storage_to_file();
// 				printf("Die Bearbeitung ist erfolgreich!\n");
// 				return 0;
// 			}
// 			break;
// 		}
// 		case CMD_UNKNOWN:
// 			return 1;
// 	}

// 	return 0;
// }

int main(int argc, char **argv) {
	if(!load_storage_from_file()) {
		printf("Beim Laden der Datei ist ein Fehler aufgetreten!\n");
		return 1;
	}

	register_command("add", "Add a new project", "Add a new project with specified parameters", cmd_add);
	register_command("ls", "Lists all projects", "Lists all projects saved in the custom file", cmd_ls);
	register_command("delete", "Deletes a project", "Deletes a project with either an index or the project name", cmd_delete);
	register_command("edit", "Edits an entry", "Edit and saves an entry with new content", cmd_edit);
	int ret = command_main(argc, argv);
	free_commands();
	return ret;
}