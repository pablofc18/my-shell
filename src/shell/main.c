#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char *line = NULL;
    size_t size = 0;
    while (1) {
        printf("> ");
        fflush(stdout);

        ssize_t len = getline(&line, &size, stdin);
        if (len < 0) {
            printf("\n");
            break;
        }

        // rm \n -> \0
        if (len > 0 && line[len - 1] == '\n')
            line[len - 1] = '\0';

        printf("%s\n", line);
    }

    free(line);

    return 0;
}
