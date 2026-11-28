
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "merge_sort.h"

// Merge two sorted parts of the array
static void merge(Case cases[], int left,
                  int mid, int right) {

    int n1 = mid - left + 1;
    int n2 = right - mid;

    Case *L = malloc((size_t)n1 * sizeof(Case));
    Case *R = malloc((size_t)n2 * sizeof(Case));

    if (L == NULL || R == NULL) {
        printf("Memory allocation failed.\n");
        free(L);
        free(R);
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < n1; i++)
        L[i] = cases[left + i];

    for (int j = 0; j < n2; j++)
        R[j] = cases[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        if (strcmp(L[i].case_id, R[j].case_id) <= 0) {
            cases[k++] = L[i++];
        } else {
            cases[k++] = R[j++];
        }
    }

    while (i < n1)
        cases[k++] = L[i++];

    while (j < n2)
        cases[k++] = R[j++];

    free(L);
    free(R);
}

// Recursive Merge Sort
void mergeSort(Case cases[], int left, int right) {

    if (left >= right)
        return;

    int mid = left + (right - left) / 2;

    mergeSort(cases, left, mid);
    mergeSort(cases, mid + 1, right);

    merge(cases, left, mid, right);
}
