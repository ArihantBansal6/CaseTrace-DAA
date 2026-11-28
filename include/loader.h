#ifndef LOADER_H
#define LOADER_H

#include "case.h"

int loadJudgment(const char *filename, Case *c);

void freeJudgment(Case *c);

#endif