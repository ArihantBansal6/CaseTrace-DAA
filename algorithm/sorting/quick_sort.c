
#include <string.h>
#include "quick_sort.h"

// Swap two complete case records
static void swapCases(Case *a, Case *b) {
    Case temp = *a;
    *a = *b;
    *b = temp;
}

// Partition using the last element as pivot
static int partition(Case cases[], int low, int high) {
    const char *pivot = cases[high].case_id;
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (strcmp(cases[j].case_id, pivot) <= 0) {
            i++;
            swapCases(&cases[i], &cases[j]);
        }
    }

    swapCases(&cases[i + 1], &cases[high]);

    return i + 1;
}

// Recursive Quick Sort
void quickSort(Case cases[], int low, int high) {
    if (cases == NULL || low >= high)
        return;

    int pivotIndex = partition(cases, low, high);

    quickSort(cases, low, pivotIndex - 1);
    quickSort(cases, pivotIndex + 1, high);
}
