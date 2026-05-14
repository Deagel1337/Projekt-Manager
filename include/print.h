#ifndef PRINT_H
#define PRINT_H

#include "project_manager.h"

void print_help();
void print_delete_help();
void set_dynamic_table_width(Project *projects, int count, int *max_name, int *max_path, int *max_hook_dir);
void print_projects(Project *projects, int count);
void print_edit_help();
void print_add_help();
void print_switch_help();

#endif
