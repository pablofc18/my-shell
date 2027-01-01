#include "builtins.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int run_builtin(char *args[], int *running) {
    // compare if command is a builtin
    // args[0] always not null in here
    if (strcmp(args[0], "cd") == 0) {
        // check if next arg is null
        if (args[1] == NULL) {
            // check $HOME
            char *home_path = getenv("HOME");

            if (home_path == NULL) {
                fprintf(stderr, "cd: HOME not set\n");
            } else if (chdir(home_path) < 0) {
                perror(home_path);
            }
        } else if (chdir(args[1]) < 0) {
            perror(args[1]);
        }

        return 1;
    } else if (strcmp(args[0], "exit") == 0) {
        *running = 0;
        return 1;
    }

    return 0;
}
