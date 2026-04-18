#ifndef COMMAND_H
#define COMMAND_H

typedef enum Command {
	CMD_ADD,
	CMD_DELETE,
	CMD_LS,
    CMD_EDIT,
	CMD_UNKNOWN
} Command;

Command parse_command(const char *arg);

#endif