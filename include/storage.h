#ifndef STORAGE_H
#define STORAGE_H

#include <stdbool.h>

bool load_storage_from_file(void);
bool save_storage_to_file(void);
bool delete_project_from_storage(char* name);
bool delete_project_from_storage_index(int index);

#endif