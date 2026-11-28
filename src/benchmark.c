
#include <stdio.h>
#include <time.h>

#include "benchmark.h"
#include "naive.h"
#include "kmp.h"

#define MAX_MATCHES 10000

BenchmarkResult runBenchmark(const char *text,
                             const char *pattern,
                             int repetitions) {
    BenchmarkResult result = {0};

    if (text == NULL || pattern == NULL ||
        repetitions <= 0) {
        result.positionsMatch = 0;
        return result;
    }

    clock_t start, end;

    // Benchmark Naive Search
    start = clock();

    for (int i = 0; i < repetitions; i++) {
        result.naiveMatches = naiveSearch(
            text, pattern, 0, NULL, 0
        );
    }

    end = clock();

    result.naiveTime =
        ((double)(end - start) / CLOCKS_PER_SEC)
        / repetitions;

    // Benchmark KMP Search
    start = clock();

    for (int i = 0; i < repetitions; i++) {
        result.kmpMatches = kmpSearch(
            text, pattern, 0, NULL, 0
        );
    }

    end = clock();

    result.kmpTime =
        ((double)(end - start) / CLOCKS_PER_SEC)
        / repetitions;

    // Verify matching positions outside timed section
    int naivePositions[MAX_MATCHES];
    int kmpPositions[MAX_MATCHES];

    result.positionsMatch = 1;

    if (result.naiveMatches != result.kmpMatches ||
        result.naiveMatches > MAX_MATCHES ||
        result.naiveMatches < 0) {
        result.positionsMatch = 0;
    } else {
        int naiveCount = naiveSearch(
            text, pattern, 0,
            naivePositions, MAX_MATCHES
        );

        int kmpCount = kmpSearch(
            text, pattern, 0,
            kmpPositions, MAX_MATCHES
        );

        if (naiveCount != kmpCount ||
            naiveCount != result.naiveMatches) {
            result.positionsMatch = 0;
        } else {
            for (int i = 0; i < naiveCount; i++) {
                if (naivePositions[i] != kmpPositions[i]) {
                    result.positionsMatch = 0;
                    break;
                }
            }
        }
    }

    return result;
}

void printBenchmarkResult(BenchmarkResult result,
                          int repetitions) {
    printf("\n========== BENCHMARK ==========\n");

    printf("Repetitions: %d\n", repetitions);

    printf("Naive Matches: %d\n",
           result.naiveMatches);

    printf("KMP Matches: %d\n",
           result.kmpMatches);

    printf("Naive Average Time: %.9f seconds\n",
           result.naiveTime);

    printf("KMP Average Time:   %.9f seconds\n",
           result.kmpTime);

    if (result.naiveMatches == result.kmpMatches) {
        printf("Match counts are equal.\n");
    } else {
        printf("Warning: Match counts differ!\n");
    }

    if (result.positionsMatch) {
        printf("All matching positions are identical.\n");
    } else {
        printf("Position verification failed or exceeded capacity.\n");
    }
}
