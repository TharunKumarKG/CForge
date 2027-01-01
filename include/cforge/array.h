#ifndef CFORGE_ARRAY_H
#define CFORGE_ARRAY_H

#include <stddef.h>

#define CF_LENGTH(a) (sizeof(a) / sizeof((a)[0]))

void cfArrayPrint(const int *a, size_t n);
void cfArraySort(int *a, size_t n);               /* merge sort, ascending */
int  cfArrayIsSorted(const int *a, size_t n);
int  cfArrayMin(const int *a, size_t n);          /* n must be > 0 */
int  cfArrayMax(const int *a, size_t n);          /* n must be > 0 */
void cfArrayReverse(int *a, size_t n);
void cfArrayRotateRight(int *a, size_t n);
long long cfArraySum(const int *a, size_t n);     /* 0 if empty */
long long cfArrayProd(const int *a, size_t n);    /* 1 if empty; may overflow */
size_t cfArrayCount(const int *a, size_t n, int value);
int  cfArrayContains(const int *a, size_t n, int value);
ptrdiff_t cfArrayLinearSearch(const int *a, size_t n, int value); /* -1 if absent */
ptrdiff_t cfArrayBinarySearch(const int *a, size_t n, int value); /* sorted input */

#endif
