
#include <string.h>
#include "binary_search.h"

int binarySearch(const Case cases[], int count,
                 const char *targetId) {

    if (cases == NULL || targetId == NULL || count <= 0)
        return -1;

    int left = 0;
    int right = count - 1;

    while (left <= right) {

        int mid = left + (right - left) / 2;

        int comparison = strcmp(
            cases[mid].case_id, targetId
        );

        if (comparison == 0) {
            return mid;
        }

        if (comparison < 0) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return -1;
}