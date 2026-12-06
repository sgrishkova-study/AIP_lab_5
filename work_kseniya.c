#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>


#define INSERTION_SORT_BORDER 27

static void swap(int* x, int* y) {
    int temp;
    temp = *x;
    *x = *y;
    *y = temp;
}

//bubble sort
static void bubble_sort(int arr[], int size) {
    if (size < 2) return;

    int i, j;
    bool not_yet_sorted = true;

    for (i = 0; not_yet_sorted; i++) {
        not_yet_sorted = false; //has already sorted
        for (j = size - 1; j > i; j--) {  //backwards
            //if next > current => swap
            if (arr[j - 1] > arr[j]) {  
                swap(&arr[j - 1], &arr[j]);
                not_yet_sorted = true; //there was a swap => not yet sorted
            }
        }
    }
}


//quicksort (Lomuto partition)
static void quicksort(int arr[], int left, int right) {
    if (left >= right) return;  // 0 or 1 elem => already sorted

    long int pivot = arr[right];
    int i = left - 1;

    for (int j = left; j < right; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[right]);  //position for pivot

    int pivot_index = i + 1;   //new pivot


    quicksort(arr, left, pivot_index - 1);
    quicksort(arr, pivot_index + 1, right);
}


//quicksort (Hoare partition)
static void quicksort(int arr[], int left, int right) {
    if (left >= right) return; //if there's more than 1 elem => already sorted

    long int pivot = arr[left];  

    int i = left - 1;
    int j = right + 1;

    while (true) {

        do { i++; } while (arr[i] < pivot); //searching for elem >= pivot from left (do-while)

        do { j--; } while (arr[j] > pivot); //searching or elem <= pivot frok right (do-while)

        if (i >= j) break;   //pointers crossed

        swap(&arr[i], &arr[j]);
    }

    //after partition there will be 2 arrays [left.......j] [j+1.......right]
    //recursion sort for both arrays
    quicksort(arr, left, j);
    quicksort(arr, j + 1, right);
}


static void insertion_sort(long int numbers[], size_t size) {    //from work.c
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


//dual-pivot quicksort
static void dual_pivot_quick_sort(int arr[], int left, int right) {
    int len = right - left + 1;

    //insertion sort for small arrays
    if (len < INSERTION_SORT_BORDER) {
        insertion_sort(arr, len);
        return;
    }
    
    int third = len / 3; //choosing 2 middle elems, a little optimization in some cases, doesnt ruin the main partition
    int pivot1 = arr[left + third];
    int pivot2 = arr[right - third];

    //pivot1 < pivot2 else swap
    if (pivot1 > pivot2) {
        swap(&arr[left], &arr[right]);
        pivot1 = arr[left];
        pivot2 = arr[right];
    }

    //pointers (not literally): 
    // L — border of part I (elems < pivot1),   [left+1 .. L-1]
    // K — current elem (part IV),         [K .. G]
    // G — bordet of part III (elems > pivot2),  [G+1 .. right-1]
    int L = left + 1;
    int K = left + 1;
    int G = right - 1;

    //part IV
    while (K <= G) {
        if (arr[K] < pivot1) {  //if elem < pivot 1 => part I
            swap(&arr[K], &arr[L]);
            L++;
            K++;
        }
        else if (arr[K] > pivot2) {  //if elem > pivot2 => part III, searching for right elem to swap
            while (K < G && arr[G] > pivot2) {
                G--;
            }
            swap(&arr[K], &arr[G]);
            G--;

            //after swap (arr[K] < pivot) or (arr[K] in [pivot1, pivot2])
            //check again
            if (arr[K] < pivot1) {
                swap(&arr[K], &arr[L]);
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

    //pivot2 (arr[right]) swap with the first elem in part III (arr[G+1])
    G++;
    swap(&arr[right], &arr[G]);

    //recursion sort
    dual_pivot_quick_sort(arr, left, L - 1);   // part I, pivot1 = L
    dual_pivot_quick_sort(arr, L + 1, G - 1);  // part II, pivot2 = G
    dual_pivot_quick_sort(arr, G + 1, right);  // part III
}



//TEST (change later)
int main(void) {
    int arr[30] = { 1, 89, -43, 0, 999, 88888, -8855, 3333, -4, -99, 0, 55, 52, 323, 444, 404, 202, 1000, -9999, 2244, 88843, 111, 1, 35, 55, 88, 4343, 6, 55, 90};
    bubble_sort(arr, 30);
    printf("[+] SORT \"bubble_sort\": ");
    for (int i = 0; i < 30; i++) printf("%d ", arr[i]);

    dual_pivot_quick_sort(arr, 0, 29);
    printf("\n[+] SORT \"quicksort\": ");
    for (int i = 0; i < 30; i++) printf("%d ", arr[i]);

}
