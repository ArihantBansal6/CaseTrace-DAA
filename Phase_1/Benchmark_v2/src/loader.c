#include <stdio.h>
#include <stdlib.h>
#include "loader.h"

int loadJudgment(const char *filename, Case *c) {
    if (filename == NULL || c == NULL)
        return 0;

    FILE *file = fopen(filename, "rb");

    if (file == NULL)
        return 0;

    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        return 0;
    }

    long size = ftell(file);

    if (size < 0 || fseek(file, 0, SEEK_SET) != 0) {
        fclose(file);
        return 0;
    }

    char *text = malloc((size_t)size + 1);

    if (text == NULL) {
        fclose(file);
        return 0;
    }

    size_t bytesRead = fread(text, 1, (size_t)size, file);

    if (bytesRead != (size_t)size) {
        free(text);
        fclose(file);
        return 0;
    }

    text[bytesRead] = '\0';

    fclose(file);

    free(c->judgment);
    c->judgment = text;

    return 1;
}

void freeJudgment(Case *c) {
    if (c != NULL) {
        free(c->judgment);
        c->judgment = NULL;
    }
}