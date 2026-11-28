#ifndef KMP_H
#define KMP_H

int kmpSearch(const char *text, const char *pattern,
              int verbose, int positions[], int maxPositions);

#endif