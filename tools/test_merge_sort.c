
#include <stdio.h>
#include <string.h>

#include "case.h"
#include "merge_sort.h"

int main(void) {
    Case cases[5] = {0};

    const char *ids[] = {
        "105", "102", "104", "101", "103"
    };

    const char *titles[] = {
        "Case A", "Case B", "Case C",
        "Case D", "Case E"
    };

    for (int i = 0; i < 5; i++) {
        strcpy(cases[i].case_id, ids[i]);
        strcpy(cases[i].title, titles[i]);
    }

    printf("Before Sorting:\n");

    for (int i = 0; i < 5; i++) {
        printf("%s - %s\n",
               cases[i].case_id, cases[i].title);
    }

    mergeSort(cases, 0, 4);

    printf("\nAfter Sorting:\n");

    for (int i = 0; i < 5; i++) {
        printf("%s - %s\n",
               cases[i].case_id, cases[i].title);
    }

    // Verify sorted order
    for (int i = 1; i < 5; i++) {
        if (strcmp(cases[i - 1].case_id,
                   cases[i].case_id) > 0) {
            printf("\nTEST FAILED!\n");
            return 1;
        }
    }

    printf("\nTEST PASSED!\n");

    return 0;
}
