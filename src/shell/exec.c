#include "exec.h"
#include "signals.h"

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
        restore_sigint();

        execvp(args[0], args);
        // if executes next -> error
        if (errno == ENOENT)
            fprintf(stderr, "%s: command not found\n", args[0]);
        else
            perror(args[0]);
        _exit(127);
    }

    int status;
    while (waitpid(pid, &status, 0) == -1) {
        if (errno != EINTR) {
            perror("waitpid");
            return -1;
        }
    }

    // return ok
    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    }

    // print \n if ctrl+c
    if (WTERMSIG(status) == SIGINT)
        printf("\n");

    // return by signal (128 shell convention)
    return 128 + WTERMSIG(status);
}
