#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define ARGS_ALLOWED 2
#define MINIMUM_ARRAY_SIZE 10000

long int rand_number(void) {
    long int number = rand();

    if (rand() % 2 == 0) {
        number = -number;
    }

    return number;
}

void generate_array(long int * numbers) {
    srand(time(0));

    for (int i = 0; i < MINIMUM_ARRAY_SIZE; i++) {
        numbers[i] = rand_number();
    }
}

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
        printf("Aborting the process...\n");
        return 1;
    }

    if (path_is_given == false) {
        long int numbers[MINIMUM_ARRAY_SIZE];
        generate_array(numbers);

        printf("yasdfasdfas");
    }


    return 0;
}