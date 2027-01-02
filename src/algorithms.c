#include <stdlib.h>
#include <string.h>
#include "cforge/algorithms.h"

static void swap(int *a, int *b) { int t = *a; *a = *b; *b = t; }

void algoBubbleSort(int *a, size_t n) {
    for (size_t end = n; end > 1; end--) {
        int swapped = 0;
        for (size_t i = 1; i < end; i++)
            if (a[i - 1] > a[i]) { swap(&a[i - 1], &a[i]); swapped = 1; }
        if (!swapped) break;
    }
}

void algoSelectionSort(int *a, size_t n) {
    for (size_t i = 0; i + 1 < n; i++) {
        size_t min = i;
        for (size_t j = i + 1; j < n; j++) if (a[j] < a[min]) min = j;
        swap(&a[i], &a[min]);
    }
}

void algoInsertionSort(int *a, size_t n) {
    for (size_t i = 1; i < n; i++) {
        int v = a[i];
        size_t j = i;
        for (; j && a[j - 1] > v; j--) a[j] = a[j - 1];
        a[j] = v;
    }
}

/* three-way partition; recurses into the smaller side to limit depth */
void algoQuickSort(int *a, size_t n) {
    while (n > 1) {
        int pivot = a[n / 2];
        size_t lt = 0, i = 0, gt = n;
        while (i < gt) {
            if (a[i] < pivot) swap(&a[lt++], &a[i++]);
            else if (a[i] > pivot) swap(&a[i], &a[--gt]);
            else i++;
        }
        if (lt < n - gt) { algoQuickSort(a, lt); a += gt; n -= gt; }
        else { algoQuickSort(a + gt, n - gt); n = lt; }
    }
}

unsigned long long algoGcd(unsigned long long a, unsigned long long b) {
    while (b) { unsigned long long t = a % b; a = b; b = t; }
    return a;
}

unsigned long long algoLcm(unsigned long long a, unsigned long long b) {
    return a && b ? a / algoGcd(a, b) * b : 0;
}

int algoIsPrime(unsigned long long n) {
    if (n < 4) return n > 1;
    if (n % 2 == 0) return 0;
    for (unsigned long long d = 3; d <= n / d; d += 2) if (n % d == 0) return 0;
    return 1;
}

size_t algoPrimes(int limit, int *out, size_t max) {
    if (limit < 2) return 0;
    char *composite = calloc((size_t)limit + 1, 1);
    if (!composite) return 0;
    size_t count = 0;
    for (long long i = 2; i <= limit && count < max; i++) {
        if (composite[i]) continue;
        out[count++] = (int)i;
        for (long long j = i * i; j <= limit; j += i) composite[j] = 1;
    }
    free(composite);
    return count;
}

int algoFactorial(unsigned n, unsigned long long *out) {
    if (n > 20) return 0;
    *out = 1;
    for (unsigned i = 2; i <= n; i++) *out *= i;
    return 1;
}

int algoFibonacci(unsigned n, unsigned long long *out) {
    if (n > 93) return 0;
    unsigned long long a = 0, b = 1;
    for (unsigned i = 0; i < n; i++) { unsigned long long t = a + b; a = b; b = t; }
    *out = a;
    return 1;
}

size_t algoLcsLength(const char *a, const char *b) {
    size_t m = strlen(b), *row = calloc(m + 1, sizeof *row), result;
    if (!row) return 0;
    for (; *a; a++) {
        size_t diagonal = 0;
        for (size_t j = 1; j <= m; j++) {
            size_t above = row[j];
            if (*a == b[j - 1]) row[j] = diagonal + 1;
            else if (row[j - 1] > row[j]) row[j] = row[j - 1];
            diagonal = above;
        }
    }
    result = row[m];
    free(row);
    return result;
}
