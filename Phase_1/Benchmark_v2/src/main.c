#include <stdio.h>
#include <string.h>
#include <time.h>
#include "loader.h"
#include "naive.h"
#include "kmp.h"

int main(void) {
    Case c1 = {0};
    char pattern[100];
    int choice;

    #define MAX_MATCHES 10000

    int naivePositions[MAX_MATCHES];
    int kmpPositions[MAX_MATCHES];

    const char *filename = "data/real_cases/judgements/101.txt";

    if (!loadJudgment(filename, &c1)) {
        printf("Error: Unable to load judgment.\n");
        return 1;
    }

    printf("========== CASETRACE ==========\n");
    printf("Judgment loaded successfully!\n");

    printf("\nEnter keyword to search: ");

    if (fgets(pattern, sizeof(pattern), stdin) == NULL) {
        freeJudgment(&c1);
        return 1;
    }

    pattern[strcspn(pattern, "\n")] = '\0';

    if (pattern[0] == '\0') {
        printf("Error: Empty search pattern.\n");
        freeJudgment(&c1);
        return 1;
    }

    printf("\nSelect Search Algorithm:\n");
    printf("1. Naive String Matching\n");
    printf("2. KMP String Matching\n");
    printf("3. Compare Both Algorithms\n");
    printf("Enter choice: ");

    if (scanf("%d", &choice) != 1) {
        printf("Invalid input.\n");
        freeJudgment(&c1);
        return 1;
    }

    clock_t start, end;
    int count;

    switch (choice) {
        case 1:
            start = clock();
            count = naiveSearch(c1.judgment, pattern, 1,
                    naivePositions, MAX_MATCHES);
            end = clock();

            printf("\nNaive Matches: %d\n", count);
            printf("Execution Time: %.6f seconds\n",
                   (double)(end - start) / CLOCKS_PER_SEC);
            break;

        case 2:
            start = clock();
            count = kmpSearch(c1.judgment, pattern, 1,
                  kmpPositions, MAX_MATCHES);
            end = clock();

            printf("\nKMP Matches: %d\n", count);
            printf("Execution Time: %.6f seconds\n",
                   (double)(end - start) / CLOCKS_PER_SEC);
            break;

        case 3: { int repetitions = 1000;
                int naiveCount = 0, kmpCount = 0;
                double naiveTime, kmpTime;

                start = clock();

                for (int i = 0; i < repetitions; i++) {
                    naiveCount = naiveSearch(c1.judgment, pattern, 0,
                         naivePositions, MAX_MATCHES);
            } 

end = clock();

naiveTime = (double)(end - start) /
            CLOCKS_PER_SEC / repetitions;

start = clock();

for (int i = 0; i < repetitions; i++) {
    kmpCount = kmpSearch(c1.judgment, pattern, 0,
                     kmpPositions, MAX_MATCHES);
}

end = clock();

kmpTime = (double)(end - start) /
          CLOCKS_PER_SEC / repetitions;

printf("\n========== BENCHMARK ==========\n");
printf("Repetitions: %d\n", repetitions);
printf("Naive Matches: %d\n", naiveCount);
printf("KMP Matches: %d\n", kmpCount);

printf("Naive Average Time: %.9f seconds\n", naiveTime);
printf("KMP Average Time:   %.9f seconds\n", kmpTime);

if (naiveCount == kmpCount)
    printf("Match counts are equal.\n");
else
    printf("Warning: Match counts differ!\n");

    int positionsMatch = 1;

if (naiveCount != kmpCount || naiveCount > MAX_MATCHES) {
    positionsMatch = 0;
} else {
    for (int i = 0; i < naiveCount; i++) {
        if (naivePositions[i] != kmpPositions[i]) {
            positionsMatch = 0;
            printf("Mismatch at index: %d\n", i);
            break;
        }
    }
}

if (positionsMatch)
    printf("All matching positions are identical.\n");
else
    printf("Position verification failed.\n");

            break;
        }

        default:
            printf("Invalid choice.\n");
    }

    freeJudgment(&c1);
    return 0;
}