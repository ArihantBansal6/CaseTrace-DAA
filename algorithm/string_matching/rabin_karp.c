
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <limits.h>

#include "rabin_karp.h"

#define BASE 256U
#define MOD 1000000007U

int rabinKarpSearch(const char *text,
                    const char *pattern,
                    int verbose,
                    int positions[],
                    int maxPositions) {

    if (text == NULL || pattern == NULL)
        return 0;

    size_t n = strlen(text);
    size_t m = strlen(pattern);

    if (m == 0 || m > n)
        return 0;

    uint64_t patternHash = 0;
    uint64_t windowHash = 0;
    uint64_t highestPower = 1;
    int count = 0;

    for (size_t i = 1; i < m; i++)
        highestPower = (highestPower * BASE) % MOD;

    for (size_t i = 0; i < m; i++) {
        patternHash = (patternHash * BASE +
                       (unsigned char)pattern[i]) % MOD;

        windowHash = (windowHash * BASE +
                      (unsigned char)text[i]) % MOD;
    }

    for (size_t i = 0; i <= n - m; i++) {

        if (patternHash == windowHash &&
            memcmp(text + i, pattern, m) == 0) {

            if (positions != NULL &&
                count < maxPositions &&
                i <= INT_MAX) {
                positions[count] = (int)i;
            }

            if (verbose)
                printf("Match found at position: %zu\n", i);

            if (count == INT_MAX)
                return count;

            count++;
        }

        if (i < n - m) {
            uint64_t outgoing =
                ((unsigned char)text[i] *
                 highestPower) % MOD;

            windowHash =
                (windowHash + MOD - outgoing) % MOD;

            windowHash =
                (windowHash * BASE +
                 (unsigned char)text[i + m]) % MOD;
        }
    }

    return count;
}
