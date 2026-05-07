#ifndef COMMAND_H
#define COMMAND_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>


// Alte Command Struktur
typedef enum Command_alt {
	CMD_ADD,
	CMD_DELETE,
	CMD_LS,
    CMD_EDIT,
	CMD_UNKNOWN
} Command_alt;

Command_alt parse_command(const char *arg);

typedef struct {
	int verbose;
} GlobalFlags;

typedef int (*CommandHandler)(int argc, char **argv);

typedef struct {
	char *name;
	char *short_help;
	char *long_help;
	CommandHandler handler;
} Command;

int register_command(char *name, char *short_help, char *long_help, CommandHandler handler);
int free_commands();
int cmd_add(int argc, char **argv);
int cmd_ls(int argc, char **argv);
int cmd_delete(int argc, char **argv);
int cmd_edit(int argc, char **argv);
int command_main(int argc, char **argv);
#endif