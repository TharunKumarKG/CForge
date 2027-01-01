#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cforge/array.h"

void cfArrayPrint(const int *a, size_t n) {
    for (size_t i = 0; i < n; i++) printf("%d ", a[i]);
    printf("\n");
}

static void mergeSort(int *a, int *tmp, size_t n) {
    if (n < 2) return;
    size_t mid = n / 2, i = 0, j = mid, k = 0;
    mergeSort(a, tmp, mid);
    mergeSort(a + mid, tmp, n - mid);
    while (i < mid && j < n) tmp[k++] = a[j] < a[i] ? a[j++] : a[i++];
    while (i < mid) tmp[k++] = a[i++];
    memcpy(a, tmp, k * sizeof *a);
}

static int compare(const void *x, const void *y) {
    int a = *(const int *)x, b = *(const int *)y;
    return (a > b) - (a < b);
}

void cfArraySort(int *a, size_t n) {
    if (n < 2) return;
    int *tmp = malloc(n * sizeof *tmp);
    if (!tmp) { qsort(a, n, sizeof *a, compare); return; }
    mergeSort(a, tmp, n);
    free(tmp);
}

int cfArrayIsSorted(const int *a, size_t n) {
    for (size_t i = 1; i < n; i++) if (a[i] < a[i - 1]) return 0;
    return 1;
}

int cfArrayMin(const int *a, size_t n) {
    int m = a[0];
    for (size_t i = 1; i < n; i++) if (a[i] < m) m = a[i];
    return m;
}

int cfArrayMax(const int *a, size_t n) {
    int m = a[0];
    for (size_t i = 1; i < n; i++) if (a[i] > m) m = a[i];
    return m;
}

void cfArrayReverse(int *a, size_t n) {
    for (size_t i = 0; i < n / 2; i++) {
        int t = a[i]; a[i] = a[n - 1 - i]; a[n - 1 - i] = t;
    }
}

void cfArrayRotateRight(int *a, size_t n) {
    if (n < 2) return;
    int last = a[n - 1];
    memmove(a + 1, a, (n - 1) * sizeof *a);
    a[0] = last;
}

long long cfArraySum(const int *a, size_t n) {
    long long s = 0;
    for (size_t i = 0; i < n; i++) s += a[i];
    return s;
}

long long cfArrayProd(const int *a, size_t n) {
    long long p = 1;
    for (size_t i = 0; i < n; i++) p *= a[i];
    return p;
}

size_t cfArrayCount(const int *a, size_t n, int value) {
    size_t c = 0;
    for (size_t i = 0; i < n; i++) c += a[i] == value;
    return c;
}

ptrdiff_t cfArrayLinearSearch(const int *a, size_t n, int value) {
    for (size_t i = 0; i < n; i++) if (a[i] == value) return (ptrdiff_t)i;
    return -1;
}

int cfArrayContains(const int *a, size_t n, int value) {
    return cfArrayLinearSearch(a, n, value) >= 0;
}

ptrdiff_t cfArrayBinarySearch(const int *a, size_t n, int value) {
    size_t lo = 0, hi = n;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (a[mid] == value) return (ptrdiff_t)mid;
        if (a[mid] < value) lo = mid + 1; else hi = mid;
    }
    return -1;
}
