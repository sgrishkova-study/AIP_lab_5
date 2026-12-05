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
void Bubble_sort(int* arr, int size) {
    int i, j, already_sorted = 1;
    for (i = 0; already_sorted; i++) {
        already_sorted = 0; //has already sorted
        for (j = size - 1; j >= i; j--) {  //backwards
            //if next > current => swap
            if (arr[j - 1] > arr[j]) {  
                Swap(&arr[j - 1], &arr[j]);
                already_sorted = 1; //there was a swap => not yet sorted
            }
        }
    }
}

//Quicksort (Hoare part[ition)
void Quicksort(int arr[], int left, int right) {
    int i, j, pivot;
    i = left; j = right;
    //safe calc of middle elem (to prev int overflow)
    pivot = arr[(left + (left + (right - left))) / 2]; //choosing pivot from middle of array
    while (i <= j) {   ////repeat until pointers cross
        while (arr[i] < pivot) i++; //looking for element >= pivot from left
        while (arr[j] > pivot) j--; //looking for element <= pivot from right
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
