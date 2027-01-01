#include "builtins.h"
#include "exec.h"
#include "parser.h"
#include "signals.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char *line = NULL;
    size_t size = 0;
    int running = 1;
    catch_sigint();

    while (running) {
        printf("> ");
        fflush(stdout);

        errno = 0;
        ssize_t len = getline(&line, &size, stdin);
        if (len < 0) {
            printf("\n");

            if (errno == EINTR) {
                clearerr(stdin);
                continue;
            }
            break;
        }

        // rm \n -> \0
        if (len > 0 && line[len - 1] == '\n')
            line[len - 1] = '\0';

        // execute commands
        char *args[MAX_ARGS];
        int n = parse_line(line, args);
        if (n == 0)
            continue;

        if (!run_builtin(args, &running))
            run_command(args);
    }

    free(line);

    return 0;
}
