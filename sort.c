#include <stdbool.h>
#include <stdio.h>
#include <unistd.h>

#define ARGS_ALLOWED 2

int check_input(int argc, char *path[], bool* path_is_given) {
    if (argc > ARGS_ALLOWED) {
        printf("Too many arguments.\n");
        return 1;
    } else if (argc == 1) {
        return 0;
    }

    if (access(path[1], R_OK) == 0) {
        *path_is_given = true;
        return 0;
    } else {
        printf("No such file or directory.\n");
        return 1;
    }
}

int main (int argc, char *argv[]) {
    bool path_is_given = false;

    if (check_input(argc, argv, &path_is_given) == 1) {
        printf("Aborting the sort...\n");
        return 1;
    }
    // arr >= 10000
    // either set limit or use malloc
    // reading file twice is bad so malloc it is???

    return 0;
}