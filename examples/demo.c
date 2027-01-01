#include <stdio.h>
#include "cforge.h"

int main(void) {
    int a[] = {3, 1, 2};
    cfArraySort(a, CF_LENGTH(a));
    cfArrayPrint(a, CF_LENGTH(a));

    cf_hashset set;
    cfHashSetInit(&set);
    cfHashSetInsert(&set, 10);
    cfHashSetInsert(&set, 20);
    cfHashSetPrint(&set);

    cf_root r[2];
    int n = cfSolveQuadratic(1, 2, 5, r);
    for (int i = 0; i < n; i++) printf("%g%+gi\n", r[i].re, r[i].im);
    return 0;
}
