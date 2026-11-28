
#include <stdio.h>
#include <string.h>

#include "case_manager.h"
#include "loader.h"

int loadCases(Case cases[], int maxCases,
              const char *folder) {

    if (cases == NULL || folder == NULL ||
        maxCases <= 0)
        return 0;

    int count = 0;
    char filename[512];

    
const int caseIds[] = {
    115, 103, 120, 101, 109,
    117, 105, 112, 108, 119,
    102, 114, 106, 118, 110,
    104, 116, 107, 113, 111
};

int totalIds = (int)(
    sizeof(caseIds) / sizeof(caseIds[0])
);

for (int index = 0;
     index < totalIds && count < maxCases;
     index++) {

    int id = caseIds[index];


        int length = snprintf(
            filename, sizeof(filename),
            "%s/%d.txt", folder, id
        );

        if (length < 0 ||
            (size_t)length >= sizeof(filename)) {
            printf("File path too long.\n");
            break;
        }

        // Initialize the case before loading
        Case temp = {0};

        if (loadJudgment(filename, &temp)) {

            snprintf(
                temp.case_id,
                sizeof(temp.case_id),
                "%d", id
            );

            // Store the successfully loaded case
            cases[count] = temp;
            count++;

        } else {
            printf("Could not load: %s\n", filename);
        }
    }

    return count;
}

void displayCases(const Case cases[], int count) {

    if (cases == NULL || count <= 0) {
        printf("No cases available.\n");
        return;
    }

    printf("\n========== LOADED CASES ==========\n");

    for (int i = 0; i < count; i++) {
        printf("%d. Case ID: %s\n",
               i + 1, cases[i].case_id);
    }
}

void freeCases(Case cases[], int count) {

    if (cases == NULL || count <= 0)
        return;

    for (int i = 0; i < count; i++) {
        freeJudgment(&cases[i]);
    }
}
