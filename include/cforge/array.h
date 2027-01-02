#ifndef CFORGE_ARRAY_H
#define CFORGE_ARRAY_H

#include <stddef.h>

#define CF_LENGTH(a) (sizeof(a) / sizeof((a)[0]))

void arrayPrint(const int *a, size_t n);
void arraySort(int *a, size_t n);               /* merge sort, ascending */
int  arrayIsSorted(const int *a, size_t n);
int  arrayMin(const int *a, size_t n);          /* n must be > 0 */
int  arrayMax(const int *a, size_t n);          /* n must be > 0 */
void arrayReverse(int *a, size_t n);
void arrayRotateRight(int *a, size_t n);
long long arraySum(const int *a, size_t n);     /* 0 if empty */
long long arrayProd(const int *a, size_t n);    /* 1 if empty; may overflow */
size_t arrayCount(const int *a, size_t n, int value);
int  arrayContains(const int *a, size_t n, int value);
ptrdiff_t arrayLinearSearch(const int *a, size_t n, int value); /* -1 if absent */
ptrdiff_t arrayBinarySearch(const int *a, size_t n, int value); /* sorted input */

#endif
