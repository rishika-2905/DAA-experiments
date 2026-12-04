// Experiment 2: Merge Sort vs Quick Sort
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void merge(int arr[], int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int *L = (int *)malloc(n1 * sizeof(int));.\
    int *R = (int *)malloc(n2 * sizeof(int));

    for (i = 0; i < n1; i++)
        L[i] = arr[left + i];

    for (j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    i = 0;
    j = 0;
    k = left;

    while (i < n1 && j < n2) {
        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    while (i < n1)
        arr[k++] = L[i++];

    while (j < n2)
        arr[k++] = R[j++];

    free(L);
    free(R);
}

void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = (left + right) / 2;

        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1, j, temp;

    for (j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;

    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pivotIndex = partition(arr, low, high);

        quickSort(arr, low, pivotIndex - 1);
        quickSort(arr, pivotIndex + 1, high);
    }
}

int main() {
    int n = 10000, i;
    int *arr1 = (int *)malloc(n * sizeof(int));
    int *arr2 = (int *)malloc(n * sizeof(int));

    srand(time(NULL));

    for (i = 0; i < n; i++) {
        arr1[i] = rand() % 100000;
        arr2[i] = arr1[i];
    }

    clock_t start, end;
    double mergeTime, quickTime;

    start = clock();
    mergeSort(arr1, 0, n - 1);
    end = clock();
    mergeTime = ((double)(end - start)) / CLOCKS_PER_SEC;

    start = clock();
    quickSort(arr2, 0, n - 1);
    end = clock();
    quickTime = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("Merge Sort time: %lf seconds\n", mergeTime);
    printf("Quick Sort time: %lf seconds\n", quickTime);

    if (mergeTime < quickTime)
        printf("Merge Sort is faster for this dataset.\n");
    else
        printf("Quick Sort is faster for this dataset.\n");

    free(arr1);
    free(arr2);
    return 0;
}
