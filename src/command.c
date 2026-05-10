#include "../include/command.h"
#include "../include/print.h"
#include "../include/storage.h"
#include <bits/getopt_core.h>
#include <linux/limits.h>
#include <stdio.h>
#include <string.h>

GlobalFlags gflags;

static int commands_count = 0;

static Command *commands[10] = { NULL };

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

int register_command(char *name, char *short_help, char *long_help, CommandHandler handler) {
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

int free_commands() {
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

// TODO
int cmd_edit(int argc, char **argv) {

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