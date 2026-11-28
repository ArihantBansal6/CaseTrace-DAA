#include <string.h>
#include "recursive_binary_search.h"
static int locate(const Case a[], int low, int high, const char *target) {
    if (low>high) return -1;
    int mid=low+(high-low)/2;
    int cmp=strcmp(a[mid].case_id,target);
    if (cmp==0) return mid;
    return cmp<0 ? locate(a,mid+1,high,target) : locate(a,low,mid-1,target);
}
int recursiveBinarySearch(const Case cases[], int count, const char *targetId) {
    if (!cases || !targetId || count<=0) return -1;
    return locate(cases,0,count-1,targetId);
}
