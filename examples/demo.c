#include <stdio.h>
#include "cforge.h"

int main(void) {
    int a[] = {3, 1, 2};
    arraySort(a, CF_LENGTH(a));
    arrayPrint(a, CF_LENGTH(a));

    cf_hashset set;
    hashSetInit(&set);
    hashSetInsert(&set, 10);
    hashSetInsert(&set, 20);
    hashSetPrint(&set);

    cf_root r[2];
    int n = solveQuadratic(1, 2, 5, r);
    for (int i = 0; i < n; i++) printf("%g%+gi\n", r[i].re, r[i].im);
    return 0;
}
