
#include <stdio.h>
#include <stdlib.h>

void printArray(int array[], int size) {
    for (int index = 0; index < size; ++index) {
        printf("%d", array[index]);

        if (index + 1 == size)
        printf("\n");
        else printf(" ");
    }
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}


void merge(int array[], int temp[], int left, int middle, int right, int *comparisons) {

    int leftPartitionIndex = left;
    int rightPartitionIndex = middle + 1;
    int tempIndex = left;

    while (leftPartitionIndex <= middle && rightPartitionIndex <= right) {

        ++(*comparisons);

        if (array[leftPartitionIndex] <= array[rightPartitionIndex]) {
            temp[tempIndex++] = array[leftPartitionIndex++];
        } else {
            temp[tempIndex++] = array[rightPartitionIndex++];
        }
    }

    while (leftPartitionIndex <= middle)
        temp[tempIndex++] = array[leftPartitionIndex++];

    while (rightPartitionIndex <= right)
        temp[tempIndex++] = array[rightPartitionIndex++];

    for (int index = left; index <= right; ++index) {
        array[index] = temp[index];
    }
}

void MergeSort(int array[], int temp[], int left, int right, int *comparisons) {

    if (left >= right) return;

    int middle = left + (right - left) / 2;

    MergeSort(array, temp, left, middle, comparisons);
    MergeSort(array, temp, middle + 1, right, comparisons);

    merge(array, temp, left, middle, right, comparisons);
}


int partition(int array[], int left, int right, int *comparisons) {

    int pivot = array[right];
    int smallerIndex = left - 1;

    for (int scanIndex = left; scanIndex < right; ++scanIndex) {

        ++(*comparisons);

        if (array[scanIndex] < pivot) {
            ++smallerIndex;

            swap(&array[smallerIndex], &array[scanIndex]);
        }
    }

    swap(&array[smallerIndex + 1], &array[right]);

    return smallerIndex + 1;
}

void QuickSort(int array[], int left, int right, int *comparisons) {

    if (left >= right)
        return;

    int pivotIndex = partition(array, left, right, comparisons);

    QuickSort(array, left, pivotIndex - 1, comparisons);

    QuickSort(array, pivotIndex + 1, right, comparisons);
}


void mergeSortedArrays(int array[], int newArray[],int updatedArray[], int size, int newSize) {

    int leftIndex = 0;
    int rightIndex = 0;
    int updatedIndex = 0;

    while (leftIndex < size && rightIndex < newSize) {

        if (array[leftIndex] <= newArray[rightIndex]) {
            updatedArray[updatedIndex++] = array[leftIndex++];
        }
        else
        {
            updatedArray[updatedIndex++] = newArray[rightIndex++];
        }
    }

    while (leftIndex < size)
        updatedArray[updatedIndex++] = array[leftIndex++];

    while (rightIndex < newSize)
        updatedArray[updatedIndex++] = newArray[rightIndex++];
}

int main(void) {

    FILE *file = fopen("input.txt", "r");
    int size, newSize;

    fscanf(file, "%d %d", &size, &newSize);

    int array[size], quickArray[size], temp[size];
    int newArray[newSize];
    int updatedArray[size + newSize];

    for (int index = 0; index < size; ++index) {
        fscanf(file, "%d", &array[index]);

        quickArray[index] = array[index];
    }

    for (int index = 0; index < newSize; ++index) {
        fscanf(file, "%d", &newArray[index]);
    }

    fclose(file);

    int mergeComparisons = 0;
    int quickComparisons = 0;

    MergeSort(array, temp, 0, size - 1, &mergeComparisons);

    QuickSort(quickArray, 0, size - 1, &quickComparisons);

    mergeSortedArrays(array, newArray, updatedArray, size, newSize);

    printf("Merge Sort: ");
    printArray(array, size);

    printf("Quick Sort: ");
    printArray(quickArray, size);

    printf("Merge Comparisons: %d\n", mergeComparisons);

    printf("Quick Comparisons: %d\n", quickComparisons);

    printf("Updated Array: ");
    printArray(updatedArray, size + newSize);

    return 0;
}

