#include "exec.h"

#include <errno.h>
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

int run_command(char *args[]) {
    pid_t pid = fork();

    if (pid == -1) {
        perror("fork");
        return -1;
    }

    if (pid == 0) {
        execvp(args[0], args);
        // if executes next -> error
        if (errno == ENOENT)
            fprintf(stderr, "%s: command not found\n", args[0]);
        else
            perror(args[0]);
        _exit(127);
    }

    int status;
    if (waitpid(pid, &status, 0) == -1) {
        perror("waitpid");
        return -1;
    }

    // return ok
    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    }

    // return by signal (128 shell convention)
    return 128 + WTERMSIG(status);
}
