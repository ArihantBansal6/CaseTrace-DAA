#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "legal_data.h"

#define MAX_LINE 8192
#define MAX_FIELDS 8

/* Pipe-separated files are prepared from cases.xlsx.
   Every exported field is nonempty; embedded pipes/newlines are sanitized. */
static int split(char *line, char *fields[], int expected) {
    int n = 0;
    char *start = line;
    for (char *p = line; ; ++p) {
        if (*p == '|' || *p == '\n' || *p == '\r' || *p == '\0') {
            char end = *p;
            *p = '\0';
            if (n >= MAX_FIELDS) return 0;
            fields[n++] = start;
            if (end != '|') break;
            start = p + 1;
        }
    }
    return n == expected;
}

static void displayRelated(const char *path, const char *caseId,
                           int fieldCount, int mode) {
    FILE *fp = fopen(path, "r");
    if (!fp) { printf("Cannot open %s\n", path); return; }
    char line[MAX_LINE];
    int found = 0;
    while (fgets(line, sizeof line, fp)) {
        if (!strchr(line, '\n') && !feof(fp)) {
            int ch;
            while ((ch = fgetc(fp)) != '\n' && ch != EOF) {}
            continue;
        }
        char *f[MAX_FIELDS];
        if (!split(line, f, fieldCount) || strcmp(f[0], caseId)) continue;
        ++found;
        if (mode == 1) {
            printf("  Cites: %s\n  Target: %s | Paragraph: %s | Status: %s\n",
                   f[2], f[1], f[3], f[4]);
        } else if (mode == 2) {
            printf("  %s, %s %s (paragraph %s)\n", f[1], f[2], f[3], f[4]);
        } else {
            printf("  %s (paragraph %s): %s\n  Verification: %s\n",
                   f[1], f[3], f[2], f[4]);
        }
    }
    if (!found) printf("  No records in dataset.\n");
    fclose(fp);
}

void exploreLegalCase(void) {
    char id[64];
    printf("Enter case ID (example CASE_0001): ");
    if (!fgets(id, sizeof id, stdin)) return;
    id[strcspn(id, "\r\n")] = '\0';
    if (!*id) { puts("Empty case ID."); return; }

    FILE *fp = fopen("data/legal_csv/cases.psv", "r");
    if (!fp) { puts("Missing data/legal_csv/cases.psv"); return; }
    char line[MAX_LINE];
    int found = 0;
    while (fgets(line, sizeof line, fp)) {
        char *f[MAX_FIELDS];
        if (!split(line, f, 7) || strcmp(f[0], id)) continue;
        printf("\nCASE: %s\nTitle: %s\nCourt: %s\nDate: %s\nDomain: %s\nFile: %s\nVerification: %s\n",
               f[0], f[2], f[3], f[4], f[5], f[1], f[6]);
        found = 1;
        break;
    }
    fclose(fp);
    if (!found) { puts("Case not found in metadata."); return; }

    puts("\n--- Citation candidates (not verified links) ---");
    displayRelated("data/legal_csv/citations.psv", id, 5, 1);
    puts("\n--- Legal provisions ---");
    displayRelated("data/legal_csv/legal_provisions.psv", id, 5, 2);
    puts("\n--- Evidence references ---");
    displayRelated("data/legal_csv/evidence_links.psv", id, 5, 3);
    puts("\nNote: Candidate citations are not confirmed graph edges.");
}


int getCaseTitle(const char *caseId,
                 char *title,
                 size_t titleSize) {

    if (caseId == NULL || title == NULL ||
        titleSize == 0)
        return 0;

    title[0] = '\0';

    FILE *fp = fopen(
        "data/legal_csv/cases.psv", "r"
    );

    if (fp == NULL)
        return 0;

    char line[MAX_LINE];

    while (fgets(line, sizeof(line), fp)) {

        char *fields[MAX_FIELDS];

        if (!split(line, fields, 7))
            continue;

        // Column 0: Case ID
        if (strcmp(fields[0], caseId) == 0) {

            // Column 2: Case title
            snprintf(
                title,
                titleSize,
                "%s",
                fields[2]
            );

            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

/* Compact, source-labelled context for a graph path node. This does not
   assert that any graph edge is a verified legal citation. */
void printCasePathEvidence(const char *caseId) {
    if (caseId == NULL || caseId[0] == '\0') return;
    char title[200];
    printf("\n  Case: %s\n", caseId);
    if (getCaseTitle(caseId, title, sizeof title))
        printf("  Title: %s\n", title);
    else
        puts("  Title: Not found in real-case metadata");

    const char *files[2] = {
        "data/legal_csv/legal_provisions.psv",
        "data/legal_csv/evidence_links.psv"
    };
    for (int type = 0; type < 2; ++type) {
        printf("  %s:\n", type == 0 ? "Legal provisions" : "Evidence references");
        FILE *fp = fopen(files[type], "r");
        if (!fp) { printf("    Dataset unavailable: %s\n", files[type]); continue; }
        char line[MAX_LINE];
        int shown = 0;
        while (fgets(line, sizeof line, fp)) {
            if (!strchr(line, '\n') && !feof(fp)) {
                int ch; while ((ch = fgetc(fp)) != '\n' && ch != EOF) {}
                continue;
            }
            char *f[MAX_FIELDS];
            if (!split(line, f, 5) || strcmp(f[0], caseId) != 0) continue;
            if (shown < 3) {
                if (type == 0)
                    printf("    %s: %s %s (paragraph %s)\n", f[1], f[2], f[3], f[4]);
                else
                    printf("    %s (paragraph %s, verification %s): %.140s%s\n",
                           f[1], f[3], f[4], f[2], strlen(f[2]) > 140 ? "..." : "");
            }
            ++shown;
        }
        if (!shown) puts("    No records in dataset.");
        else if (shown > 3) printf("    ... %d more record(s)\n", shown - 3);
        fclose(fp);
    }
}
