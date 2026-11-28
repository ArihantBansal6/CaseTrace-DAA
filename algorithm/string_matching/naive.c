
#include <stdio.h>
#include <string.h>
#include "naive.h"

int naiveSearch(const char *text, const char *pattern,
                int verbose, int positions[], int maxPositions) {

    if (text == NULL || pattern == NULL)
        return 0;

    size_t n = strlen(text);
    size_t m = strlen(pattern);
    int count = 0;

    if (m == 0 || m > n)
        return 0;

    for (size_t i = 0; i <= n - m; i++) {
        size_t j = 0;

        while (j < m && text[i + j] == pattern[j]) {
            j++;
        }

        if (j == m) {
            if (positions != NULL &&
                count < maxPositions) {
                positions[count] = (int)i;
            }

            if (verbose)
                printf("Match found at position: %zu\n", i);

            count++;
        }
    }

    return count;
}
