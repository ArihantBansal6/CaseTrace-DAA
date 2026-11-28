
#ifndef LEGAL_DATA_H
#define LEGAL_DATA_H

#include <stddef.h>

// Existing legal record exploration
void exploreLegalCase(void);

// Retrieve case title using case ID
int getCaseTitle(const char *caseId,
                 char *title,
                 size_t titleSize);

void printCasePathEvidence(const char *caseId);

#endif
