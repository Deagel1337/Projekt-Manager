#ifndef COMMAND_H
#define COMMAND_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>

#define MAX_COMMANDS 10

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
int cmd_switch(int argc, char **argv);
int cmd_acivate(int argc, char **argv);
int command_main(int argc, char **argv);
#endif