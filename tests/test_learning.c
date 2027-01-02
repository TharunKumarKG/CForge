#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cforge.h"

static double f(double x) { return x * x - 2; }
static double g(double x) { return (x - 3) * (x - 3); }

int main(void) {
    void (*sorts[])(int *, size_t) = {algoBubbleSort, algoSelectionSort,
                                      algoInsertionSort, algoQuickSort};
    for (int s = 0; s < 4; s++) {
        int a[200];
        for (int i = 0; i < 200; i++) a[i] = rand() % 20 - 10;
        sorts[s](a, 200);
        for (int i = 1; i < 200; i++) assert(a[i - 1] <= a[i]);
    }
    int p[10];
    unsigned long long v;
    assert(algoPrimes(30, p, 10) == 10 && p[9] == 29 && algoIsPrime(97) && !algoIsPrime(91));
    assert(algoGcd(48, 18) == 6 && algoLcm(4, 6) == 12);
    assert(algoFactorial(5, &v) && v == 120 && !algoFactorial(21, &v));
    assert(algoFibonacci(10, &v) && v == 55 && algoLcsLength("ABCBDAB", "BDCABA") == 4);

    double r, x[] = {0, 10}, y[] = {0, 100}, a[] = {2, 1, 1, 3}, b[] = {3, 5};
    assert(sciBisect(f, 0, 2, &r) && fabs(r - sqrt(2)) < 1e-9);
    assert(sciNewton(f, 1, &r) && fabs(r - sqrt(2)) < 1e-9);
    assert(fabs(sciIntegrate(f, 0, 3, 100) - 3) < 1e-9);
    assert(fabs(sciMinimize(g, 0, 10) - 3) < 1e-6);
    assert(sciInterpolate(x, y, 2, 2.5, &r) && r == 25);
    assert(sciSolve(a, b, 2) && fabs(b[0] - 0.8) < 1e-12 && fabs(b[1] - 1.4) < 1e-12);
    puts("All learning tests passed");
    return 0;
}
