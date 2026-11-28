#ifndef CASE_H
#define CASE_H

#define MAX_ID 50
#define MAX_TITLE 200
#define MAX_COURT 100
#define MAX_DATE 20

typedef struct {
    char case_id[MAX_ID];
    char title[MAX_TITLE];
    char court[MAX_COURT];
    char date[MAX_DATE];
    char *judgment;
} Case;

#endif