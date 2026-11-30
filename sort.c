#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define ARGS_ALLOWED 2
#define MINIMUM_ARRAY_SIZE 10000

// god knows how does this work
long int rand_number(void) {
    const uint64_t base = (uint64_t)RAND_MAX + 1;
    const uint64_t span = base * base;

    uint64_t bound = (span - 1) / 2;

    if (bound > (uint64_t)LONG_MAX) {
        bound = (uint64_t)LONG_MAX;
    }

    const uint64_t width = 2 * bound + 1;
    const uint64_t limit = span - (span % width);

    uint64_t number;

    do {
        number = (uint64_t)rand() * base + (uint64_t)rand();
    } while (number >= limit);

    uint64_t offset = number % width;

    if (offset <= bound) {
        return (long int)offset - (long int)bound;
    }

    return (long int)(offset - bound);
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

void output_sort(char * name, long int numbers[], size_t size) {
    printf("SORT \"%s\": %ld", name, numbers[0]);
    for (size_t i = 1; i < size; i++) {
        printf(", %ld", numbers[i]);
    }
    printf("\n");
}

// улучшить до binary insertion?
void insertion_sort(long int numbers[], size_t size) {
    for (size_t i = 1; i < size; i++) {
        long int key = numbers[i];
        size_t j = i;

        while (j > 0 && numbers[j - 1] > key) {
            numbers[j] = numbers[j - 1];
            j -= 1;
        }

        numbers[j] = key;
    }
}


int main (int argc, char *argv[]) {
    srand((unsigned int)(time(NULL) ^ clock()));
    bool path_is_given = false;

    if (check_input(argc, argv, &path_is_given) == 1) {
        printf("Aborting the process...\n");
        return 1;
    }

    if (path_is_given == false) {
        long int numbers[MINIMUM_ARRAY_SIZE];
        size_t size = sizeof(numbers) / sizeof(numbers[0]);
        generate_array(numbers);

        insertion_sort(numbers, size);
        output_sort("insertion-sort", numbers, size);
    }

    return 0;
}