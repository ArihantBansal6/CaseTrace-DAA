#include <stdio.h>
#include "legal_data.h"
int main(void) {
    char title[200];
    if (!getCaseTitle("CASE_0001", title, sizeof title)) return 1;
    puts("LEGAL PATH CONTEXT TEST");
    printCasePathEvidence("CASE_0001");
    printCasePathEvidence("CASE_9999");
    return 0;
}
