#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "kmp.h"

void computeLPS(const char *pattern, size_t m, size_t lps[]) {
    size_t len = 0;
    size_t i = 1;

    lps[0] = 0;

    while (i < m) {
        if (pattern[i] == pattern[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if (len != 0) {
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }
}   
int kmpSearch(const char *text, const char *pattern,
              int verbose, int positions[], int maxPositions) {
    if (text == NULL || pattern == NULL)
        return 0;

    size_t n = strlen(text);
    size_t m = strlen(pattern);

    if (m == 0 || m > n)
        return 0;

    if (m > SIZE_MAX / sizeof(size_t))
        return 0;

    size_t *lps = malloc(m * sizeof(size_t));

    if (lps == NULL)
        return 0;

    computeLPS(pattern, m, lps);

    size_t i = 0, j = 0;
    int count = 0;

    while (i < n) {
        if (text[i] == pattern[j]) {
            i++;
            j++;
        }

        if (j == m) {
    if (positions != NULL && count < maxPositions && count >= 0)
        positions[count] = (int)(i - j);

    if (verbose)
        printf("Match found at position: %zu\n", i - j);

    count++;
    j = lps[j - 1];
} else if (i < n && text[i] != pattern[j]) {
            if (j != 0)
                j = lps[j - 1];
            else
                i++;
        }
    }

    free(lps);
    return count;
}