#ifndef CFORGE_ALGORITHMS_H
#define CFORGE_ALGORITHMS_H

#include <stddef.h>

/* Classic algorithms for learning. Sorts are ascending. */
void algoBubbleSort(int *a, size_t n);
void algoSelectionSort(int *a, size_t n);
void algoInsertionSort(int *a, size_t n);
void algoQuickSort(int *a, size_t n);
unsigned long long algoGcd(unsigned long long a, unsigned long long b);
unsigned long long algoLcm(unsigned long long a, unsigned long long b); /* may overflow */
int algoIsPrime(unsigned long long n);
size_t algoPrimes(int limit, int *out, size_t max);   /* sieve, primes <= limit */
int algoFactorial(unsigned n, unsigned long long *out); /* 0 if too large (n > 20) */
int algoFibonacci(unsigned n, unsigned long long *out); /* 0 if too large (n > 93) */
size_t algoLcsLength(const char *a, const char *b);     /* longest common subsequence */

#endif
