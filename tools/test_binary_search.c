
#include <stdio.h>
#include <string.h>

#include "case.h"
#include "merge_sort.h"
#include "binary_search.h"

int main(void) {
    Case cases[5] = {0};

    const char *ids[] = {
        "105", "102", "104", "101", "103"
    };

    for (int i = 0; i < 5; i++) {
        strcpy(cases[i].case_id, ids[i]);
    }

    // Binary Search requires sorted data
    mergeSort(cases, 0, 4);

    printf("Sorted Case IDs:\n");

    for (int i = 0; i < 5; i++) {
        printf("%s ", cases[i].case_id);
    }

    printf("\n\n");

    const char *targets[] = {
        "101", "103", "105", "999"
    };

    const int expected[] = {
        0, 2, 4, -1
    };

    int passed = 0;
    int total = 4;

    for (int i = 0; i < total; i++) {
        int index = binarySearch(
            cases, 5, targets[i]
        );

        printf("Search %s: ", targets[i]);

        if (index == -1) {
            printf("Not Found\n");
        } else {
            printf("Found at index %d\n", index);
        }

        if (index == expected[i]) {
            passed++;
        } else {
            printf("TEST FAILED for %s\n", targets[i]);
        }
    }

    printf("\nTests Passed: %d/%d\n", passed, total);

    if (passed == total) {
        printf("ALL TESTS PASSED!\n");
        return 0;
    }

    printf("SOME TESTS FAILED!\n");
    return 1;
}
