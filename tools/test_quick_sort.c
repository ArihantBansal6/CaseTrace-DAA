
#include <stdio.h>
#include <string.h>

#include "case.h"
#include "quick_sort.h"

int main(void) {
    Case cases[5] = {0};

    const char *ids[] = {
        "105", "102", "104", "101", "103"
    };

    for (int i = 0; i < 5; i++) {
        strcpy(cases[i].case_id, ids[i]);
    }

    printf("Before Sorting:\n");

    for (int i = 0; i < 5; i++)
        printf("%s ", cases[i].case_id);

    quickSort(cases, 0, 4);

    printf("\nAfter Sorting:\n");

    for (int i = 0; i < 5; i++)
        printf("%s ", cases[i].case_id);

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
