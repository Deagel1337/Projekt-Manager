#include <stdio.h>
#include <stdbool.h>
#include"../include/command.h"
#include "../include/storage.h"

int main(int argc, char **argv) {
	if(!load_storage_from_file()) {
		printf("Beim Laden der Datei ist ein Fehler aufgetreten!\n");
		return 1;
	}

	register_command("add", "Add a new project", "Add a new project with specified parameters", cmd_add);
	register_command("ls", "Lists all projects", "Lists all projects saved in the custom file", cmd_ls);
	register_command("delete", "Deletes a project", "Deletes a project with either an index or the project name", cmd_delete);
	register_command("edit", "Edits an entry", "Edit and saves an entry with new content", cmd_edit);
	register_command("switch", "Switch Project and setup environment", "Pauses current project and loads new project", cmd_switch);
	int ret = command_main(argc, argv);
	free_commands();
	return ret;
}