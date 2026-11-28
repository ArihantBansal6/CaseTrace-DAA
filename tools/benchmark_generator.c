#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void generateFile(const char *filename, size_t size) {
    FILE *file = fopen(filename, "wb");

    if (file == NULL) {
        printf("Error creating %s\n", filename);
        return;
    }

    const char *text = "The borrower received a loan from the bank. ";
    size_t textLength = strlen(text);
    size_t written = 0;

    while (written < size) {
        size_t remaining = size - written;
        size_t bytes = remaining < textLength ? remaining : textLength;

        if (fwrite(text, 1, bytes, file) != bytes) {
            printf("Error writing %s\n", filename);
            fclose(file);
            return;
        }

        written += bytes;
    }

    fclose(file);

    printf("Generated: %s (%zu bytes)\n", filename, written);
}

int main(void) {
    const char *folder = "data/synthetic_cases/benchmarks/";

    char filename[256];

    const char *names[] = {
        "10KB.txt",
        "100KB.txt",
        "1MB.txt",
        "5MB.txt"
    };

    size_t sizes[] = {
        10 * 1024,
        100 * 1024,
        1024 * 1024,
        5 * 1024 * 1024
    };

    for (int i = 0; i < 4; i++) {
        snprintf(filename, sizeof(filename), "%s%s", folder, names[i]);
        generateFile(filename, sizes[i]);
    }

    return 0;
}