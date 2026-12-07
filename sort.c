#define POSIX_C_SOURCE 200809L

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
#define INSERTION_SORT_BORDER 27
#define CLEANUP(file, line, array) \
    do {                           \
        free(line);                \
        free(array);               \
        if (file != NULL)          \
            fclose(file);          \
    } while (0)

#define SET_ELAPSED_TICKS(result, start, end) \
    do { \
        if ((start) == (clock_t)-1 || (end) == (clock_t)-1) { \
            (result) = (clock_t)-1; \
        } else { \
            (result) = (end) - (start); \
        } \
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
    printf("[+] SORT \"%s\": %ld", name, numbers[0]);
    for (size_t i = 1; i < size; i++) {
        printf(", %ld", numbers[i]);
    }
    printf("\n");
}

static void insertion_sort(long int numbers[], size_t size, unsigned long int *movements, unsigned long int *comparisons) {
    for (size_t i = 1; i < size; i++) {
        long int key = numbers[i];
        *movements += 1;
        size_t j = i;

        while (j > 0) {
            *comparisons += 1;

            if (numbers[j - 1] <= key) {
                break;
            }

            numbers[j] = numbers[j - 1];
            *movements += 1;
            j -= 1;
        }

        numbers[j] = key;
        *movements += 1;
    }
}

static void merge(long int array[], size_t left, size_t mid, size_t right, unsigned long int *comparisons, unsigned long int *movements) {
    long int temp_array[right - left];
    memset(temp_array, 0, sizeof(temp_array));
    size_t caret_left = 0;
    size_t caret_right = 0;

    while ((left + caret_left < mid) && (mid + caret_right < right)) {
        *comparisons += 1;
        if (array[left + caret_left] < array[mid + caret_right]) {
            temp_array[caret_left + caret_right] = array[left + caret_left];
            *movements += 1;
            caret_left += 1;
        } else {
            temp_array[caret_left + caret_right] = array[mid + caret_right];
            *movements += 1;
            caret_right += 1;
        }
    }

    while (left + caret_left < mid) {
        temp_array[caret_left + caret_right] = array[left + caret_left];
        *movements += 1;
        caret_left += 1;
    }

    while (mid + caret_right < right) {
        temp_array[caret_left + caret_right] = array[mid + caret_right];
        *movements +=1;
        caret_right += 1;
    }

    for (size_t i = 0; i < caret_left + caret_right; i++) {
        *movements +=1;
        array[left + i] = temp_array[i];
    }
}

static void merge_sort(long int array[], size_t left_index, size_t right_index, unsigned long int *comparisons, unsigned long int *movements) {
    // Base Case: array of size == 1 is already sorted
    if (left_index + 1 >= right_index) {
        return;
    }

    size_t mid_index = (left_index + right_index) / 2;
    merge_sort(array, left_index, mid_index, comparisons, movements);
    merge_sort(array, mid_index, right_index, comparisons, movements);
    merge (array, left_index, mid_index, right_index, comparisons, movements);
}

static void swap(long int* x, long int* y) {
    long int temp;
    temp = *x;
    *x = *y;
    *y = temp;
}

// Bubble sort
void bubble_sort(long int arr[], int size, unsigned long int* comparisons, unsigned long int* movements) {
    if (size < 2) return;

    int i, j;
    bool not_yet_sorted = true;

    for (i = 0; not_yet_sorted; i++) {
        not_yet_sorted = false; // has already sorted
        for (j = size - 1; j > i; j--) {  // backwards
            // if next > current => swap
            *comparisons += 1;
            if (arr[j - 1] > arr[j]) {
                swap(&arr[j - 1], &arr[j]);
                *movements += 1;
                not_yet_sorted = true; // there was a swap => not yet sorted
            }
        }
    }
}


// quicksort (Hoare partition)
static void quicksort(long int arr[], int left, int right, unsigned long int* comparisons, unsigned long int* movements) {
    if (left >= right) return; //if there's more than 1 elem => already sorted

    long int pivot = arr[left];

    int i = left - 1;
    int j = right + 1;

    while (true) {

        do { 
            i++;
            *comparisons += 1;
        } while (arr[i] < pivot); //searching for elem >= pivot from left (do-while)

        do { 
            j--;
            *comparisons += 1; 
        } while (arr[j] > pivot); //searching or elem =< pivot from right (do-while)

        if (i >= j) break;   //pointers crossed

        swap(&arr[i], &arr[j]);
        *movements += 1;
    }

    //after partition there will be 2 arrays [left.......j] [j+1.......right]
    //recursion sort for both arrays
    quicksort(arr, left, j, comparisons, movements);
    quicksort(arr, j + 1, right, comparisons, movements);
}

// Dual-pivot quicksort
static void dual_pivot_quick_sort(long int arr[], int left, int right, unsigned long int* comparisons, unsigned long int* movements) {
    int len = right - left + 1;

    if (left >= right) {
        return;
    }

    // insertion sort for small arrays
    if (len < INSERTION_SORT_BORDER) {
        insertion_sort(arr + left, len, movements, comparisons);
        return;
    }

    *comparisons += 1;
    if (arr[left] > arr[right]) {
        swap(&arr[left], &arr[right]);
        *movements += 1;
    }

    long int pivot1 = arr[left];
    long int pivot2 = arr[right];

    //pointers (not literally):
    // L — border of part I (elems < pivot1),   [left+1 .. L-1]
    // K — current elem (part IV),         [K .. G]
    // G — bordet of part III (elems > pivot2),  [G+1 .. right-1]
    int L = left + 1;
    int K = left + 1;
    int G = right - 1;

    //part IV
    while (K <= G) {
        *comparisons += 1;
        if (arr[K] < pivot1) {  //if elem < pivot 1 => part I
            swap(&arr[K], &arr[L]);
            *movements += 1;
            L++;
            K++;
        }
        
        else if (arr[K] > pivot2) {  //if elem > pivot2 => part III, searching for right elem to swap
            *comparisons += 1;
            while (K < G && arr[G] > pivot2) {
                *comparisons += 1;
                G--;
            }
            swap(&arr[K], &arr[G]);
            *movements += 1;
            G--;

            //after swap (arr[K] < pivot) or (arr[K] in [pivot1, pivot2])
            //check again
            *comparisons += 1;
            if (arr[K] < pivot1) {
                swap(&arr[K], &arr[L]);
                *movements += 1;
                L++;
            }
            K++;
        }
        else {
            //elem in part II (pivot1 <= arr[K] <= pivot2)
            K++;
        }
    }

    //put pivots back to their places
    //pivot1 (arr[left]) swap with the last elem in part I (arr[L-1])
    L--;
    swap(&arr[left], &arr[L]);
    *movements += 1;

    //pivot2 (arr[right]) swap with the first elem in part III (arr[G+1])
    G++;
    swap(&arr[right], &arr[G]);
    *movements += 1;

    //recursion sort
    dual_pivot_quick_sort(arr, left, L - 1, comparisons, movements);   // part I, pivot1 = L
    dual_pivot_quick_sort(arr, L + 1, G - 1, comparisons, movements);  // part II, pivot2 = G
    dual_pivot_quick_sort(arr, G + 1, right, comparisons, movements);  // part III
}

void output_stats(size_t number, const char *name, clock_t ticks, unsigned long int movements, unsigned long int comparisons) {
    printf("sort %zu: %s\n", number, name);

    if (ticks == (clock_t)-1) {
        printf("  time: unavailable\n");
    } else {
        printf("  time: %.0f ticks (%.9f seconds)\n", (double)ticks, (double)ticks / CLOCKS_PER_SEC);
    }

    printf("  comparisons: %lu \n", comparisons);
    printf("  moves: %lu \n\n", movements);
}

int main (int argc, char *argv[]) {
    bool path_is_given = false;

    if (check_input(argc, argv, &path_is_given) == 1) {
        printf("Aborting the process...\n");
        return 1;
    }

    clock_t merge_ticks = (clock_t)-1;
    clock_t insertion_ticks = (clock_t)-1;
    clock_t quick_ticks = (clock_t)-1;
    clock_t bubble_ticks = (clock_t)-1;

    clock_t start_time;
    clock_t end_time;

    unsigned long int merge_movements = 0;
    unsigned long int merge_comparisons = 0;
    unsigned long int insertion_movements = 0;
    unsigned long int insertions_comparisons = 0;
    unsigned long int quick_movements = 0;
    unsigned long int quick_comparisons = 0;
    unsigned long int bubble_movements = 0;
    unsigned long int bubble_comparisons = 0;

    if (path_is_given == false) {
        long int numbers_1[MINIMUM_ARRAY_SIZE];
        size_t size = sizeof(numbers_1) / sizeof(numbers_1[0]);
        generate_array(numbers_1);

        long int numbers_2[MINIMUM_ARRAY_SIZE], numbers_3[MINIMUM_ARRAY_SIZE], numbers_4[MINIMUM_ARRAY_SIZE], numbers_5[MINIMUM_ARRAY_SIZE];
        memcpy(numbers_2, numbers_1, sizeof(numbers_1));
        memcpy(numbers_3, numbers_1, sizeof(numbers_1));
        memcpy(numbers_4, numbers_1, sizeof(numbers_1));
        memcpy(numbers_5, numbers_1, sizeof(numbers_1));

        start_time = clock();
        merge_sort(numbers_1, 0, size, &merge_comparisons, &merge_movements);
        end_time = clock();

        SET_ELAPSED_TICKS(merge_ticks, start_time, end_time);

        output_sort("merge_sort", numbers_1, size);

        start_time = clock();
        insertion_sort(numbers_2, size, &insertion_movements, &insertions_comparisons);
        end_time = clock();

        SET_ELAPSED_TICKS(insertion_ticks, start_time, end_time);

        output_sort("insertion_sort", numbers_2, size);

        start_time = clock();
        quicksort(numbers_3, 0, (sizeof(numbers_3) / sizeof(numbers_3[0])) - 1, &quick_comparisons, &quick_movements);
        end_time = clock();

        SET_ELAPSED_TICKS(quick_ticks, start_time, end_time);

        output_sort("quick_sort", numbers_3, size);

        start_time = clock();
        bubble_sort(numbers_4, sizeof(numbers_4) / sizeof(numbers_4[0]), &bubble_comparisons, &bubble_movements);
        end_time = clock();

        SET_ELAPSED_TICKS(bubble_ticks, start_time, end_time);

        output_sort("bubble_sort", numbers_4, size);

        printf("\nSTATS\n\n");

        output_stats(1, "merge_sort", merge_ticks, merge_movements, merge_comparisons);
        output_stats(2, "insertion_sort", insertion_ticks, insertion_movements, insertions_comparisons);
        output_stats(3, "quick_sort", quick_ticks, quick_movements, quick_comparisons);
        output_stats(4, "bubble_sort", bubble_ticks, bubble_movements, bubble_comparisons);

        // dual_pivot_quick_sort(numbers_5, 0, (int)size - 1);
        // output_sort("dual-pivot-quick-sort", numbers_5, size);

    } else {
        long int *numbers_1 = NULL;
        size_t size = 0;

        numbers_1 = read_file(argv[1], &size);

        if (numbers_1 == NULL) {
            return 2;
        }

        long int numbers_2[size], numbers_3[size], numbers_4[size], numbers_5[size];
        memcpy(numbers_2, numbers_1, size * sizeof(*numbers_1));
        memcpy(numbers_3, numbers_1, size * sizeof(*numbers_1));
        memcpy(numbers_4, numbers_1, size * sizeof(*numbers_1));
        memcpy(numbers_5, numbers_1, size * sizeof(*numbers_1));

        start_time = clock();
        merge_sort(numbers_1, 0, size, &merge_comparisons, &merge_movements);
        end_time = clock();

        SET_ELAPSED_TICKS(merge_ticks, start_time, end_time);

        output_sort("merge_sort", numbers_1, size);

        start_time = clock();
        insertion_sort(numbers_2, size, &insertion_movements, &insertions_comparisons);
        end_time = clock();

        SET_ELAPSED_TICKS(insertion_ticks, start_time, end_time);

        output_sort("insertion_sort", numbers_2, size);

        start_time = clock();
        quicksort(numbers_3, 0, (sizeof(numbers_3) / sizeof(numbers_3[0])) - 1, &quick_comparisons, &quick_movements);
        end_time = clock();

        SET_ELAPSED_TICKS(quick_ticks, start_time, end_time);

        output_sort("quick_sort", numbers_3, size);

        start_time = clock();
        bubble_sort(numbers_4, sizeof(numbers_4) / sizeof(numbers_4[0]), &bubble_comparisons, &bubble_movements);
        end_time = clock();

        SET_ELAPSED_TICKS(bubble_ticks, start_time, end_time);

        output_sort("bubble_sort", numbers_4, size);

        printf("\nSTATS\n\n");

        output_stats(1, "merge_sort", merge_ticks, merge_movements, merge_comparisons);
        output_stats(2, "insertion_sort", insertion_ticks, insertion_movements, insertions_comparisons);
        output_stats(3, "quick_sort", quick_ticks, quick_movements, quick_comparisons);
        output_stats(4, "bubble_sort", bubble_ticks, bubble_movements, bubble_comparisons);

        free(numbers_1);
    }

    return 0;
}
