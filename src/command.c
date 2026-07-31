#include "../include/command.h"
#include "../include/print.h"
#include "../include/storage.h"
#include "../include/utils.h"
#include <bits/getopt_core.h>
#include <linux/limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

GlobalFlags gflags;

static int commands_count = 0;

static Command *commands[MAX_COMMANDS] = { NULL };

static int parse_global_flags(int argc, char **argv, GlobalFlags *flags) {
	for(int i = 0; i < argc; i++) {
		if(strcmp(argv[i], "--") == 0) {
			int opt = *argv[++i];
			switch(opt) {
				case 'h':
					print_help();
					break;
				case 'v':
					gflags.verbose = 1;
					break;
				default:
					break;
			}
		}
	}
	return 0;
}

static bool edit_project_path(Project *p, char* new_path) {
	if(strcmp(new_path, "") != 0) {
		bool has_success = edit_project_path_entry(p, new_path);
		if(has_success) {
			save_storage_to_file();
			printf("Der Pfad zum Projekt wurde angepasst\n");
			return true;
		}
	}

	printf("Der Pfad konnte nicht ausgebessert werden!\n");
	return false;
}

static bool edit_project_hook_dir(Project *p, char* new_hook_dir) {
	if(strcmp(new_hook_dir, "") != 0) {
		bool has_success = edit_project_hook_dir_entry(p, new_hook_dir);
		if(has_success) {
			save_storage_to_file();
			printf("Der Hook-Ordners des Projekts wurde angepasst\n");
			return true;
		}

	}

	printf("Der Pfad für den Hook-Ordners wurde nicht angepasst\n");
	return false;
}

int register_command(char *name, char *short_help, char *long_help, CommandHandler handler) {
	if(commands_count >= MAX_COMMANDS) return 1;
	
	Command *cmd = malloc(sizeof(Command));
	cmd->name = strdup(name);
	cmd->short_help = strdup(short_help);
	cmd->long_help = strdup(long_help);
	cmd->handler = handler;

	Command **cmd_array = (Command **) commands;
	while(*cmd_array) cmd_array++;

	*cmd_array = cmd;
	commands_count++;
	return 0;
}

int free_commands(void) {
	if(commands_count <= 0) return 0;

	for(int i = 0; i < commands_count; i++) {
		Command *current_command = commands[i];
		free(current_command->name);
		free(current_command->short_help);
		free(current_command->long_help);
		free(current_command);
	}

	return 0;
}

int cmd_add(int argc, char **argv) {
	int opt;
	char *name = NULL;
	char *path = NULL;
	char *hook_dir = NULL;

	while((opt = getopt(argc, argv, "n:p:h:")) != -1) {
		switch(opt) {
			case 'n':
				name = optarg;
				break;
			case 'p':
				path = optarg;
				break;
			case 'h':
				hook_dir = optarg;
				break;
			default:
				printf("Unknown option: %c\n", opt);
				print_add_help();
				return 1;
		}
	}

	if(!name || !path || !hook_dir) {
		printf("Usage: %s --name <name> --path <path> --hook-dir <dir>\n", argv[0]);
		return 1;
	}

	Project p;
	strncpy(p.name, name, sizeof(p.name) - 1);
	p.name[sizeof(p.name) - 1] = '\0';
	
	strncpy(p.path, path, sizeof(p.path) - 1);
	p.path[sizeof(p.path) - 1] = '\0';

	strncpy(p.hook_dir, hook_dir, sizeof(p.hook_dir) -1);
	p.hook_dir[sizeof(p.hook_dir) - 1] = '\0';

	if(!add_project(&p)) {
		printf("Projekt konnte nicht hinzugefügt werden\n");
		return 1;
	} 
	
	printf("Das Projekt %s konnte hinzugefügt werden!\n", p.name);
	return 0;
}

int cmd_ls(int argc, char **argv) {
	print_projects(projects, project_count);
	return 0;
}

// Mit name ist hier der Projektname gemeint
int cmd_delete(int argc, char **argv) {
	if(argc > 3) {
		printf("Bitte zwischen den Namen und dem Index entscheiden!");
		print_delete_help();
		return 1;
	}

	if(project_count <= 0) {
		printf("Keine Projekte eingetragen\n");
		return 1;
	}

	int opt;
	int index;
	char *name;
	bool is_index;

	while((opt= getopt(argc, argv, "i:n:")) != -1) {
		switch(opt) {
			case 'i':
				is_index = true;
				index = atoi(optarg);
				
				if(index >= project_count) {
					printf("An diesem Index gibt es kein Projekt!\n");
					return 1;
				}
				break;
			case 'n':
				is_index = false;
				name = optarg;
				break;
			default:
				print_delete_help();
				break;
		}
	}
	
	if(is_index) {
		char project_name[NAME_LENGTH];
		strcpy(project_name, get_project_name(&index));
		
		if(delete_project_from_storage_index(index)) {
			printf("Das Projekt %s wurde vom Storage entfernt\n", project_name);
			return 0;
		}

		printf("Das Projekt %s konnte nicht vom Storage entfernt werden\n", name);
		return 1;
	} else {
		if(delete_project_from_storage(name)) {
			printf("Das Projekt %s wurde vom Storage entfernt\n", name);
			return 0;
		}

		printf("Das Projekt %s konnte nicht vom Storage entfernt werden\n", name);
		return 1;
	}

	printf("Etwas ist beim Löschen schiefgegangen!");
	return 1;
}

int cmd_edit(int argc, char **argv) {
	if(argc <= 1 || argc >= 7) {
		print_edit_help();
		return 1;
	}

	int opt, index;
	char *name, *path = "", *hook_dir = "";

	while((opt = getopt(argc, argv, "n:p:h:i:")) != -1) {
		switch(opt) {
			case 'n':
				name = optarg;
				break;
			case 'p':
				path = optarg;
				break;
			case 'h':
				hook_dir = optarg;
				break;
			case 'i':
				index = atoi(optarg);
				break;
			default:
				return 1;
		}
	}

	Project *project_to_edit;
	bool is_name_set = name != NULL && strcmp(name,"") == 0; 

	if(is_name_set) {
		project_to_edit = get_project(name);
		if(!project_to_edit) return 1;
		
		if(!(strcmp(path, "") == 0) && !edit_project_path(project_to_edit, path)) {
			printf("Etwas ist schiefgelaufen!\n");
		}

		if(!(strcmp(hook_dir, "") == 0) && !edit_project_hook_dir(project_to_edit, hook_dir)) {
			printf("Etwas ist schiefgelaufen!\n");
		}
	}

	if(!is_name_set && index < project_count && index >= 0) {
		project_to_edit = get_project_index(index);
		if(!project_to_edit) return 1;

		if(!(strcmp(path, "") == 0) && !edit_project_path(project_to_edit, path)) {
			printf("Path wurde nicht geändert");
		}

		if(!(strcmp(hook_dir, "") == 0) && !edit_project_hook_dir(project_to_edit, hook_dir)) {
			printf("Hook_dir wurde nicht geändert");
		}
	}

	return 0;
}

int cmd_switch(int argc, char **argv) {
	if(argc < 3 || argc > 5) {
		print_switch_help();
		return 1;
	}

	int opt, index = -1;
	while((opt = getopt(argc, argv, "i:")) != -1) {
		switch(opt) {
			case 'i':
				index = atoi(optarg);
				if(index >= project_count) {
					printf("Ungültiger Index. Bitte geben Sie einen gültigen Index ein!\n");
					return 1;
				}
				break;
			default:
				print_switch_help();
				return 1;
		}
	}

	Project *p = get_project_index(index);
	if(!p) {
		printf("Projekt nicht gefunden!\n");
		return 1;
	}
	char resolved_path[PATH_MAX];

	if(!validate_project_path(p->hook_dir, resolved_path, sizeof(resolved_path))) {
		printf("Ungültiger Projekt-Pfad! Bitte tragen Sie einen gültigen Pfad ein!\n");
		return 1;
	}
	
	char script_paths[10][PATH_MAX];
	int scripts = get_hook_dir_scripts(resolved_path,script_paths);
	
	if(scripts == 0) {
		printf("Error: Keine Scripts gefunden");
	}
	
	for(int i = 0; i < 10; i++) {
		char *current_path = script_paths[i];
		
		if(strlen(current_path)<= 0) {
			return 0;
		}

		execute_bash_script(current_path);
	}

	return 0;
}

int cmd_activate(int argc, char **argv) {
	if (argc > 3 || argc < 2) {
		printf("Usage: activate -i <project_index> \n");
		return 1;
	}

	int opt, index = -1;
	while((opt = getopt(argc, argv, "i:")) != -1) {
		switch(opt) {
			case 'i':
				index = atoi(optarg);
				if(index >= project_count) {
					printf("Ungültiger Index. Bitte geben Sie einen gültigen Index ein!\n");
					return 1;
				}
				break;
			default:
				printf("Usage: activate -i <project_index> \n");
				return 1;
		}
	}

	Project *p = get_project_index(index);
	if(!p) {
		printf("Usage: activate -i <project_index> \n");
		return 1;
	}

	
	return 0;
}

int command_main(int argc, char **argv) {
	int ret;
	int cmd_index = -1;

	// Global Flags
	if((ret = parse_global_flags(argc, argv, &gflags)) != 0) {
		return ret;
	}

	if(argc <= 1) {
		print_help();
		return 1;
	}

	// Find the command 
	char *cmd_name = argv[1];

	for(int i = 0; i < commands_count; i++) {
		if(strcmp(cmd_name,commands[i]->name) == 0) {
			cmd_index = i;
			break;
		}
	}
	
	if(cmd_index == -1) {
		printf("Unbekannter Befehl: %s\n\n", cmd_name);
		print_help();
		return 1;
	}

	ret = commands[cmd_index]->handler(argc - optind, argv + optind);

	return ret;
}