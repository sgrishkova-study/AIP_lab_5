//Quicksort (Hoare partition)
void Qsort(int *Arr, int left, int right) {
    int i, j;
    int pivot, temp;
    i = left; j = right;
    //safe calc of middle elem (to prev int overflow)
    pivot = Arr[(l + (r - l)) / 2]; //choosing pivot from middle of array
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
    if (j > left) Qsort(left, j);
    if (i < right) Qsort(i, right);
}
