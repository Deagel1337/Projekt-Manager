#include "../include/command.h"
#include "../include/print.h"
#include <bits/getopt_core.h>
#include <stdio.h>
#include <string.h>

Command_alt parse_command(const char *arg) {
	if(arg == NULL) return CMD_UNKNOWN;
	if(strcmp(arg, "add") == 0) return CMD_ADD;
	if(strcmp(arg, "delete") == 0) return CMD_DELETE;
    if(strcmp(arg, "edit") == 0) return CMD_EDIT;
	if(strcmp(arg, "ls") == 0) return CMD_LS;


	return CMD_UNKNOWN;
}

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

int cmd_delete(int argc, char **argv) {
	if(project_count <= 0) {
		printf("Keine Projekte eingetragen");
		return 1;
	}
}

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