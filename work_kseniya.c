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
// Quicksort (Hoare partition)
void Quicksort(int arr[], int left, int right) {

    long int pivot = arr[left];  

    int i = left - 1;
    int j = right + 1;

    while (true) {

        do { i++; } while (arr[i] < pivot); //searching for elem >= pivot from left (do-while)

        do { j--; } while (arr[j] > pivot); //searching or elem <= pivot frok right (do-while)

        if (i >= j) break;   //pointers crossed

        Swap(&arr[i], &arr[j]);
    }

    //after partition there will be 2 arrays [left.......j] [j+1.......right]
    //recursion sort for both arrays if there's more than 1 elem (if left == j => there's only 1 elem or same with j + 1 == right) 
    if (left < j) Quicksort(arr, left, j);
    if (j + 1 < right) Quicksort(arr, j + 1, right);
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
