#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define SIZE_BUF 4096

struct state_n {
    int line;
    int at_start;
};

int copy(int fd) {
    char buf[SIZE_BUF];
    ssize_t r;

    while ((r = read(fd, buf, sizeof(buf))) > 0) {
        ssize_t total = 0;

        while (total < r) {
            ssize_t w = write(STDOUT_FILENO, buf + total, r - total);

            if (w == -1) {
                return -1;
            }

            total += w;
        }
    }

    return r == -1 ? -1 : 0;
}

// -n flag
int copy_n(int fd, struct state_n *st) {
    char buf[SIZE_BUF];
    ssize_t r;
    while ((r = read(fd, buf, sizeof(buf))) > 0) {
        for (ssize_t i = 0; i < r; i++) {
            if (st->at_start) {
                // print line num
                printf("%6d\t", st->line);
                st->at_start = 0;
                st->line++;
            }

            putchar(buf[i]);

            if (buf[i] == '\n') {
                st->at_start = 1;
            }
        }
    }

    return r == -1 ? -1 : 0;
}

int main(int argc, char *argv[]) {
    // return var
    int state = 0;
    struct state_n st = {1, 1};

    int nums = 0;
    int files = 0;
    // if -n then num lines
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-n") == 0) {
            nums = 1;
        } else {
            files++;
        }
    }

    // stdin "echo"
    if (files == 0) {
        int res = 0;

        if (nums) {
            res = copy_n(STDIN_FILENO, &st);
        } else {
            res = copy(STDIN_FILENO);
        }

        if (res < 0) {
            perror("my_cat");
            state = 1;
        }
    }

    // iterate arguments
    for (int i = 1; i < argc; i++) {
        // if -n == argv[i] continue
        if (strcmp(argv[i], "-n") == 0)
            continue;

        int fd = open(argv[i], O_RDONLY);
        if (fd == -1) {
            perror(argv[i]);
            state = 1;
            continue;
        }

        int res = 0;
        if (nums) {
            res = copy_n(fd, &st);
        } else {
            res = copy(fd);
        }

        if (res < 0) {
            perror(argv[i]);
            state = 1;
        }

        close(fd);
    }

    if (fflush(stdout) == EOF || ferror(stdout)) {
        perror("stdout");
        state = 1;
    }

    return state;
}
