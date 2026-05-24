#include <linux/limits.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <limits.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include <unistd.h>
#include <dirent.h>     /* for DIR, opendir, readdir, and dirent */
#include <errno.h>      /* for errno */
#include "../include/utils.h"

bool normalize_path(const char* input, char* output, size_t size) {
    if (input == NULL || output == NULL || size < PATH_MAX) {
        return false;
    }

    char* resolved = realpath(input, NULL);
    if (resolved == NULL) {
        return false; 
    }

    strncpy(output, resolved, size - 1);
    output[size - 1] = '\0';

    free(resolved);
    return true;
}



bool validate_project_path(const char* input, char *resolved, size_t size) {
    if(input == NULL || strlen(input) == 0) {
        printf("Pfad ist leer\n");
        return false;
    }

    if(size < PATH_MAX) {
        printf("Zielpuffer ist zu klein für sichere Pfadauflösung (mindestens %d Bytes benötigt)\n", PATH_MAX);
        return false;
    }

    if(!normalize_path(input, resolved, size)) {
        printf("Pfad konnte nicht aufgelöst werden\n");
        return false;
    }

    struct stat st;
    if(stat(resolved, &st) != 0) {
        printf("Pfad existiert nicht\n");
        return false;
    }

    if(!S_ISDIR(st.st_mode)) {
        printf("Pfad ist kein Verzeichnis\n");
        return false;
    }

    if(access(resolved, R_OK) != 0) {
        printf("Keine Leserechte\n");
        return false;
    }

    return true;
}

// TODO: Fehlernachrichten aus dieser Funktion entfernen und im User-Code nutzen
int get_hook_dir_scripts(const char scripts_path[PATH_MAX], char scripts_output[10][PATH_MAX]) {
    DIR* FD;
    struct dirent* in_file;

    FD = opendir(scripts_path);
    if(FD == NULL) {
        fprintf(stderr, "Error: Failed to open input directory - %s\n", strerror(errno));
        return 0;
    }
    int index = 0;

    while((in_file = readdir(FD))) {

        // "." und ".." ignorieren
        if(strcmp(in_file->d_name, ".") == 0 ||
           strcmp(in_file->d_name, "..") == 0) {
            continue;
        }

        char fullpath[PATH_MAX];

        snprintf(fullpath, PATH_MAX, "%s/%s",
                 scripts_path,
                 in_file->d_name);

        struct stat buffer;

        if(stat(fullpath, &buffer) == -1) {
            fprintf(stderr, "Error: Failed to stat item - %s\n", strerror(errno));
            continue;
        }

        if(S_ISREG(buffer.st_mode)) {
            // printf("%s is file\n", in_file->d_name);

            snprintf(scripts_output[index],
                     PATH_MAX,
                     "%s",
                     fullpath);
        }
        index++;
    }

    closedir(FD);
    return 1;
}

int execute_bash_script(const char scripts_path[PATH_MAX]) {
    pid_t pid = fork();

    if(pid < 0) {
        perror("fork failed");
        return -1;
    }

    if(pid == 0) {
        execl("/bin/sh", "sh", scripts_path, (char *) NULL);

        perror("exec failed");
        _exit(127);
    }

    int status;
    if(waitpid(pid, &status, 0) < 0) {
        perror("waitpid failed");
        return -1;
    }

    if(WIFEXITED(status)) {
        return WEXITSTATUS(status);
    }

    return -1;
}