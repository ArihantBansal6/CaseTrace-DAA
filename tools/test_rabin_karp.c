
#include <stdio.h>
#include "rabin_karp.h"

int main(void) {
    struct {
        const char *text;
        const char *pattern;
        int expected;
    } tests[] = {
        {"justice", "justice", 1},
        {"aaaaa", "aaa", 3},
        {"law", "legal", 0},
        {"abcabcabc", "abc", 3},
        {"hello world", "xyz", 0},
        {"abc", "", 0}
    };

    int total = (int)(sizeof(tests) / sizeof(tests[0]));
    int passed = 0;

    for (int i = 0; i < total; i++) {
        int result = rabinKarpSearch(
            tests[i].text,
            tests[i].pattern,
            0, NULL, 0
        );

        printf("Test %d: Expected %d, Got %d\n",
               i + 1, tests[i].expected, result);

        if (result == tests[i].expected)
            passed++;
    }

    printf("\nTests Passed: %d/%d\n", passed, total);

    return passed == total ? 0 : 1;
}
