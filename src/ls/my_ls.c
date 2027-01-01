#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>

int list_dir(const char *path, int show_hidden, int *shown) {
    DIR *dir = opendir(path);

    if (dir == NULL) {
        perror(path);
        return -1;
    }

    if (shown != NULL) {
        if (*shown > 0)
            printf("\n");
        printf("%s:\n", path);
        (*shown)++;
    }

    struct dirent *e;

    while (errno = 0, (e = readdir(dir)) != NULL) {
        if (!show_hidden && e->d_name[0] == '.')
            continue;

        printf("%s\n", e->d_name);
    }

    if (errno != 0) {
        perror("readdir");
        closedir(dir);
        return -1;
    }

    if (closedir(dir) < 0) {
        perror("closedir");
        return -1;
    }

    return 0;
}

int main(int argc, char *argv[]) {
    int show_hidden = 0;
    int dirs = 0;
    int state = 0;
    int shown = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-a") == 0) {
            show_hidden = 1;
        } else {
            dirs++;
        }
    }

    if (dirs == 0) {
        if (list_dir(".", show_hidden, NULL) < 0) {
            state = 1;
        }
    }

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-a") == 0)
            continue;

        if (list_dir(argv[i], show_hidden, dirs > 1 ? &shown : NULL) < 0) {
            state = 1;
        }
    }

    return state;
}
