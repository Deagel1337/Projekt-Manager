#include "../include/print.h"
#include "../include/project_manager.h"
#include <stdio.h>
#include <string.h>

void print_help() {
    printf("Benutzung: proj <command>\n\n");
    printf("Befehle:\n");
    printf("  add      Speichert den Projektnamen und den Pfad\n");
    printf("  delete   Löscht den Projekteintrag\n");
    printf("  ls       Zeigt alle Einträge\n");
	printf("  edit     Bearbeitet einen Eintrag\n");
	printf("  switch   Wechsel zum neuen Projekt\n");
}

void print_delete_help() {
	printf("Benutzung: delete -i <index>\n\n");
	printf("Oder: delete -n <project_name>\n");
}

void set_dynamic_table_width(Project *projects, int count, int *max_name, int *max_path, int *max_hook_dir) {
	*max_name = 4;
	*max_path = 4;
	*max_hook_dir = 4;

	for(int i = 0; i < count; i++) {
		int name_len = strlen(projects[i].name);
		int path_len = strlen(projects[i].path);
		int hook_dir_len = strlen(projects[i].hook_dir);
		if(name_len > *max_name) *max_name = name_len;
		if(path_len > *max_path ) *max_path = path_len;
		if(hook_dir_len > *max_hook_dir) *max_hook_dir = hook_dir_len;
	}
}

void print_projects(Project *projects, int count) {
    int max_name, max_path, max_hook_dir;
	
	set_dynamic_table_width(projects, count, &max_name, &max_path, &max_hook_dir);
	
	if(max_name == 0 && max_path == 0) {
		printf("Beim setzen der dynamischen Breite der Tabelle ist ein Fehler aufgetreten");
	} 
	
	printf("%-5s %-*s %-*s %-*s\n", "ID", max_name, "NAME", max_path, "PATH", max_hook_dir, "HOOK_DIR");

	for (int i = 0; i < count; i++) {
    		printf("%-5d %-*s %-*s %-*s\n",
           		i,
           		max_name, 
			projects[i].name,
        	   	max_path, 
			projects[i].path,
				max_hook_dir,
			projects[i].hook_dir
			);
	}
}

void print_edit_help() {
	printf("Benutzung: edit -n <project_name> -p <new_project_path> -h <new_hook_dir>\n");
	printf("Oder     : edit -i <project_index> -p <new_project_path> -h <new_hook_dir>\n");
}

void print_add_help() {
	printf("Benutzung: add\n\n");
	printf("Oder: \n -n <project_name> --p <project_path> -h <hook_dir>\n");
}

void print_switch_help() {
	printf("Benutzung: switch -i <project_index>\n");
}