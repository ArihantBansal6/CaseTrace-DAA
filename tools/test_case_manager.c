
#include <stdio.h>
#include <string.h>

#include "case_manager.h"
#include "merge_sort.h"

#define MAX_CASES 20

int main(void) {
    Case cases[MAX_CASES] = {0};

    int count = loadCases(
    cases,
    MAX_CASES,
    "data/real_cases/judgements"
);

    printf("\nTotal cases loaded: %d\n", count);

    if (count == 0) {
        printf("TEST FAILED: No cases loaded.\n");
        return 1;
    }

    printf("\nBefore Sorting:\n");
    displayCases(cases, count);

    mergeSort(cases, 0, count - 1);

    printf("\nAfter Sorting:\n");
    displayCases(cases, count);

    // Verify sorted order
    int sorted = 1;

    for (int i = 1; i < count; i++) {
        if (strcmp(cases[i - 1].case_id,
                   cases[i].case_id) > 0) {
            sorted = 0;
            break;
        }
    }

    if (sorted && count == MAX_CASES) {
        printf("\nTEST PASSED!\n");
    } else {
        printf("\nTEST FAILED!\n");
    }

    freeCases(cases, count);

    return (sorted && count == MAX_CASES) ? 0 : 1;
}
