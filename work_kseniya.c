#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

void Swap(int* x, int* y) {
    int temp;
    temp = *x;
    *x = *y;
    *y = temp;
}

//Bubble sort
void Bubble_sort(int arr[], int size) {
    if (size < 2) return;

    int i, j;
    bool not_yet_sorted = true;

    for (i = 0; not_yet_sorted; i++) {
        not_yet_sorted = false; //has already sorted
        for (j = size - 1; j > i; j--) {  //backwards
            //if next > current => swap
            if (arr[j - 1] > arr[j]) {  
                Swap(&arr[j - 1], &arr[j]);
                not_yet_sorted = true; //there was a swap => not yet sorted
            }
        }
    }
}

//Quicksort (Hoare partition)
void Quicksort(int arr[], int left, int right) {
    int i, j;
    i = left; j = right;

    long int pivot = arr[left + (right - left) / 2]; //choosing pivot from middle of array, safe calc of middle elem (to prev int overflow)

    while (i <= j) {   ////repeat until pointers cross
        while (arr[i] < pivot && arr[i] < pivot) i++; //looking for element >= pivot from left
        while (arr[j] > pivot && arr[j] > pivot) j--; //looking for element <= pivot from right
        if (i <= j) {
            Swap(&arr[i], &arr[j]);
            i++; j--;
        }
    }
    //recursion sort for left and right parts
    if (j > left) Quicksort(arr, left, j);
    if (i < right) Quicksort(arr, i, right);
}

//TEST (change later)
int main(void) {
    int arr[5] = { 1, 89, -43, 0, 999 };
    Bubble_sort(arr, 5);
    printf("[+] SORT \"Bubble_sort\": ");
    for (int i = 0; i < 5; i++) printf("%d ", arr[i]);

    Quicksort(arr, 0, 4);
    printf("\n[+] SORT \"Quicksort\": ");
    for (int i = 0; i < 5; i++) printf("%d ", arr[i]);

}
