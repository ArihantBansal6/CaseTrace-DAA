
#ifndef CASE_MANAGER_H
#define CASE_MANAGER_H

#include "case.h"

int loadCases(Case cases[], int maxCases,
              const char *folder);

void displayCases(const Case cases[], int count);

void freeCases(Case cases[], int count);

#endif
