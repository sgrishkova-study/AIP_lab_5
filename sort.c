#include <ctype.h>
#include <errno.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define ARGS_ALLOWED 2
#define MINIMUM_ARRAY_SIZE 10000
#define CLEANUP(file, line, array) \
    do {                           \
        free(line);                \
        free(array);               \
        if (file != NULL)          \
            fclose(file);          \
    } while (0)

long int rand_number(void) {
    long int random_num = rand() % 100;
    if (random_num % 2 == 1) {
        return -random_num;
    } else {
        return random_num;
    }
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

long int *read_file(const char *filepath, size_t *out_size) {
    FILE *file = fopen(filepath, "r");
    if (!file) {
        printf("Could not open the file.\n");
        return NULL;
    }

    size_t capacity = MINIMUM_ARRAY_SIZE;
    size_t size = 0;
    long int *array = malloc(capacity * sizeof(long int));

    if (array == NULL) {
        fclose(file);
        printf("Failed to allocate %ld bytes.\n", capacity * sizeof(long int));
        return NULL;
    }

    char *line = NULL;
    size_t line_capacity = 0;

    while (getline(&line, &line_capacity, file) != -1) {
        char *end = NULL;
        errno = 0;
        long int value = strtol(line, &end, 10);

        if (end == line) {
            printf("Empty line found.\n");
            CLEANUP(file, line, array);
            return NULL;
        }

        if (errno == ERANGE) {
            printf("Value out of range.\n");
            CLEANUP(file, line, array);
            return NULL;
        }

        while (isspace((unsigned char)*end)) {
            end++;
        }

        if (*end != '\0') {
            printf("Invalid characters after number.\n");
            CLEANUP(file, line, array);
            return NULL;
        }

        if (size >= capacity) {
            capacity *= 2;
            long int *temp = realloc(array, capacity * sizeof(long int));

            if (temp == NULL) {
                printf("Failed to reallocate %ld bytes.\n", capacity * sizeof(long int));
                CLEANUP(file, line, array);
                return NULL;
            }

            array = temp;
        }

        array[size] = value;
        size += 1;
    }

    if (ferror(file)) {
        printf("Error reading file.\n");
        CLEANUP(file, line, array);
        return NULL;
    }

    if (size == 0) {
        CLEANUP(file, line, array);
        printf("File is empty.\n");
        return NULL;
    }

    free(line);
    fclose(file);
    *out_size = size;
    return array;
}

void output_sort(char * name, long int numbers[], size_t size) {
    printf("SORT \"%s\": %ld", name, numbers[0]);
    for (size_t i = 1; i < size; i++) {
        printf(", %ld", numbers[i]);
    }
    printf("\n");
}

// улучшить до binary insertion?
static void insertion_sort(long int numbers[], size_t size) {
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

static void merge(long int array[], size_t left, size_t mid, size_t right) {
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

static void merge_sort(long int array[], size_t left_index, size_t right_index) {
    // Base Case: array of size == 1 is already sorted
    if (left_index + 1 >= right_index) {
        return;
    }

    size_t mid_index = (left_index + right_index) / 2;
    merge_sort(array, left_index, mid_index);
    merge_sort(array, mid_index, right_index);
    merge (array, left_index, mid_index, right_index);
}

static void swap(long int* x, long int* y) {
    long int temp;
    temp = *x;
    *x = *y;
    *y = temp;
}

// Bubble sort
void bubble_sort(long int arr[], int size) {
    if (size < 2) return;

    int i, j;
    bool not_yet_sorted = true;

    for (i = 0; not_yet_sorted; i++) {
        not_yet_sorted = false; // has already sorted
        for (j = size - 1; j > i; j--) {  // backwards
            // if next > current => swap
            if (arr[j - 1] > arr[j]) {
                swap(&arr[j - 1], &arr[j]);
                not_yet_sorted = true; // there was a swap => not yet sorted
            }
        }
    }
}

// Quicksort (Hoare partition)
void quicksort(long int arr[], int left, int right) {
    int i, j;
    i = left; j = right;

    long int pivot = arr[left + (right - left) / 2]; //choosing pivot from middle of array, safe calc of middle elem (to prev int overflow)

    while (i <= j) {   ////repeat until pointers cross
        while ((arr[i] < pivot) && (arr[i] < pivot)) i++; //looking for element >= pivot from left
        while ((arr[j] > pivot) && (arr[j] > pivot)) j--; //looking for element <= pivot from right
        if (i <= j) {
            swap(&arr[i], &arr[j]);
            i++; j--;
        }
    }
    //recursion sort for left and right parts
    if (j > left) quicksort(arr, left, j);
    if (i < right) quicksort(arr, i, right);
}

int main (int argc, char *argv[]) {
    bool path_is_given = false;

    if (check_input(argc, argv, &path_is_given) == 1) {
        printf("Aborting the process...\n");
        return 1;
    }

    if (path_is_given == false) {
        long int numbers_1[MINIMUM_ARRAY_SIZE];
        size_t size = sizeof(numbers_1) / sizeof(numbers_1[0]);
        generate_array(numbers_1);

        long int numbers_2[MINIMUM_ARRAY_SIZE], numbers_3[MINIMUM_ARRAY_SIZE], numbers_4[MINIMUM_ARRAY_SIZE];
        memcpy(numbers_2, numbers_1, sizeof(numbers_1));
        memcpy(numbers_3, numbers_1, sizeof(numbers_1));
        memcpy(numbers_4, numbers_1, sizeof(numbers_1));

        merge_sort(numbers_1, 0, size);
        output_sort("merge-sort", numbers_1, size);

        insertion_sort(numbers_2, size);
        output_sort("insertion-sort", numbers_2, size);

        quicksort(numbers_3, 0, (sizeof(numbers_3) / sizeof(numbers_3[0])) - 1);
        output_sort("quick-sort", numbers_3, size);

        bubble_sort(numbers_4, sizeof(numbers_4) / sizeof(numbers_4[0]));
        output_sort("bubble-sort", numbers_4, size);

    } else {
        long int *numbers_1 = NULL;
        size_t size = 0;

        numbers_1 = read_file(argv[1], &size);

        if (numbers_1 == NULL) {
            return 2;
        }

        long int numbers_2[size], numbers_3[size], numbers_4[size];
        memcpy(numbers_2, numbers_1, size * sizeof(*numbers_1));
        memcpy(numbers_3, numbers_1, size * sizeof(*numbers_1));
        memcpy(numbers_4, numbers_1, size * sizeof(*numbers_1));

        merge_sort(numbers_1, 0, size);
        output_sort("merge-sort", numbers_1, size);

        insertion_sort(numbers_2, size);
        output_sort("insertion-sort", numbers_2, size);

        quicksort(numbers_3, 0, (sizeof(numbers_3) / sizeof(numbers_3[0])) - 1);
        output_sort("quick-sort", numbers_3, size);

        bubble_sort(numbers_4, sizeof(numbers_4) / sizeof(numbers_4[0]));
        output_sort("bubble-sort", numbers_4, size);

        free(numbers_1);
    }

    return 0;
}