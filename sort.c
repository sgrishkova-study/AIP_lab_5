#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define ARGS_ALLOWED 2
#define MINIMUM_ARRAY_SIZE 10

// god knows how does this work
// im too dehydrated to get it rn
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

long int *read_file_dynamic(const char *filepath, size_t *out_size) {
    FILE *file = fopen(filepath, "r");
    if (!file) return NULL;

    int capacity = MINIMUM_ARRAY_SIZE; //start buffer capacity
    int size = 0;
    long int *arr = malloc(capacity * sizeof(int));
    if (!arr) {
        fclose(file);
        return NULL;
    }

    int val;
    //read all numbers
    while (fscanf(file, "%d", &val) == 1) {
        if (size >= capacity) {
            capacity *= 2; //double capacity if no more space left
            long int *tmp = realloc(arr, capacity * sizeof(int));
            if (!tmp) {
                free(arr);
                fclose(file);
                return NULL;
            }
            arr = tmp;
        }
        arr[size++] = val;
    }

    fclose(file);

    if (size == 0) {
        free(arr);
        return NULL;
    }

    *out_size = size;
    return arr;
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

void merge(long int array[], size_t array_size, size_t left, size_t mid, size_t right) {
    long int temp_array[right - left];
    memset(temp_array, 0, sizeof(temp_array));
    size_t caret_left = 0;
    size_t caret_right = 0;

    while ((left + caret_left < mid) && (mid + caret_right < right)) {
        if (array[left + caret_left] < array[mid + caret_right]) {
            temp_array[caret_left + caret_right] = array[left + caret_left];
            caret_left += 1;
        } else {
            temp_array[caret_left + caret_right] = array[mid + caret_right];
            caret_right += 1;
        }
    }

    while (left + caret_left < mid) {
        temp_array[caret_left + caret_right] = array[left + caret_left];
        caret_left += 1;
    }

    while (mid + caret_right < right) {
        temp_array[caret_left + caret_right] = array[mid + caret_right];
        caret_right += 1;
    }

    for (size_t i = 0; i < caret_left + caret_right; i++) {
        array[left + i] = temp_array[i];
    }
}

void merge_sort(long int array[], const size_t array_size, size_t left_index, size_t right_index) {
    // Base Case: array of size == 1 is already sorted
    if (left_index + 1 >= right_index) {
        return;
    }

    size_t mid_index = (left_index + right_index) / 2;
    merge_sort(array, array_size, left_index, mid_index);
    merge_sort(array, array_size, mid_index, right_index);
    merge (array, array_size, left_index, mid_index, right_index);
}

// Quicksort (Hoare partition)
void Qsort(long int *Arr, size_t left, size_t right) {
    size_t i, j;
    long int pivot, temp;
    i = left; j = right;
    //safe calc of middle elem (to prev int overflow)
    pivot = Arr[(left + (right - left)) / 2]; //choosing pivot from middle of array
    do {
        while (Arr[i] < pivot) i++; //looking for element >= pivot from left
        while (Arr[j] > pivot) j++; //looking for element <= pivot from right
        if (i <= j) {
            //swap
            temp = Arr[i];
            Arr[i] = Arr[j];
            Arr[j] = temp;
            i++; j--;
        }
    } while (i <= j); //repeat until pointers cross

    //recursion sort for left and right parts
    if (j > left) Qsort(Arr, left, j);
    if (i < right) Qsort(Arr, i, right);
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

        // Qsort(numbers, 0, size - 1);
        // output_sort("quick-sort", numbers, size);

        merge_sort(numbers, size, 0, size);
        output_sort("merge-sort", numbers, size);

        // insertion_sort(numbers, size);
        // output_sort("insertion-sort", numbers, size);





    } else {
        long int *numbers = NULL;
        size_t size = 0;

        numbers = read_file_dynamic(argv[1], &size);
        if (!numbers) {
            printf("File is empty, invalid, or out of memory.\n");
            return 1;
        }

        if (size > 1) {
            Qsort(numbers, 0, size - 1);
        }

        output_sort("Qsort", numbers, size);
        free(numbers);
    }

    return 0;
}