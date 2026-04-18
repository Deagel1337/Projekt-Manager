#include "../include/command.h"
#include <string.h>

Command parse_command(const char *arg) {
	if(arg == NULL) return CMD_UNKNOWN;
	if(strcmp(arg, "add") == 0) return CMD_ADD;
	if(strcmp(arg, "delete") == 0) return CMD_DELETE;
    if(strcmp(arg, "edit") == 0) return CMD_EDIT;
	if(strcmp(arg, "ls") == 0) return CMD_LS;


	return CMD_UNKNOWN;
}