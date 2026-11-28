
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int generateWorstCase(const char *filename, size_t size) {
    FILE *file = fopen(filename, "wb");

    if (file == NULL) {
        printf("Error creating %s\n", filename);
        return 0;
    }

    char buffer[4096];
    memset(buffer, 'a', sizeof(buffer));

    size_t written = 0;

    while (written < size) {
        size_t remaining = size - written;
        size_t bytes = remaining < sizeof(buffer)
                     ? remaining : sizeof(buffer);

        if (fwrite(buffer, 1, bytes, file) != bytes) {
            printf("Error writing %s\n", filename);
            fclose(file);
            return 0;
        }

        written += bytes;
    }

    if (fclose(file) != 0) {
        printf("Error closing %s\n", filename);
        return 0;
    }

    printf("Generated: %s (%zu bytes)\n",
           filename, written);

    return 1;
}

int main(void) {
    const char *folder =
        "data/synthetic_cases/benchmarks/";

    const char *names[] = {
        "worst_10KB.txt",
        "worst_100KB.txt",
        "worst_1MB.txt",
        "worst_5MB.txt"
    };

    const size_t sizes[] = {
        10 * 1024,
        100 * 1024,
        1024 * 1024,
        5 * 1024 * 1024
    };

    char filename[256];

    for (int i = 0; i < 4; i++) {
        int length = snprintf(
            filename, sizeof(filename),
            "%s%s", folder, names[i]
        );

        if (length < 0 ||
            (size_t)length >= sizeof(filename)) {
            printf("Filename too long\n");
            return 1;
        }

        if (!generateWorstCase(filename, sizes[i]))
            return 1;
    }

    return 0;
}
