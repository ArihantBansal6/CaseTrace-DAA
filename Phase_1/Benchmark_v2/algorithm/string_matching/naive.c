#include <stdio.h>
#include <string.h>
#include "naive.h"

int naiveSearch(const char *text, const char *pattern, int verbose) {
    if (text == NULL || pattern == NULL)
        return 0;

    int n = strlen(text);
    int m = strlen(pattern);
    int count = 0;

    if (m == 0 || m > n)
        return 0;

    for (int i = 0; i <= n - m; i++) {
        int j = 0;

        while (j < m && text[i + j] == pattern[j]) {
            j++;
        }

        if (j == m) {
    if (verbose)
        printf("Match found at position: %d\n", i);

    count++;
}
    }

    return count;
}