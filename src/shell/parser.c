#include "parser.h"

#include <string.h>

int parse_line(char *line, char *args[MAX_ARGS]) {
    char *token = strtok(line, " \t");
    int n = 0;
    while (token != NULL && n < MAX_ARGS - 1) {
        args[n] = token;
        n++;
        token = strtok(NULL, " \t");
    }

    args[n] = NULL;
    return n;
}
