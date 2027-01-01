#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "cforge.h"

#define NEAR(a, b) (fabs((a) - (b)) < 1e-6)

static void checkEigen(int n, const double *v) {
    cf_matrixd m;
    assert(cfMatrixDInit(&m, n, n));
    for (int i = 0; i < n * n; i++) m.arr[i / n][i % n] = v[i];
    cf_matrixd val = cfMatrixDEigenvalues(&m), vec = cfMatrixDEigenvectors(&m);
    assert(val.arr && vec.arr);
    for (int k = 0; k < n; k++) {
        double norm = 0;
        for (int i = 0; i < n; i++) {
            double av = 0;
            for (int j = 0; j < n; j++) av += m.arr[i][j] * vec.arr[j][k];
            assert(NEAR(av, val.arr[0][k] * vec.arr[i][k]));
            norm += vec.arr[i][k] * vec.arr[i][k];
        }
        assert(NEAR(norm, 1));
    }
    if (n == 3 && v[1] == 0 && v[3] == 0)  /* diagonal: vectors independent */
        assert(cfMatrixDRank(&vec) == 3);
    cfMatrixDFree(&m); cfMatrixDFree(&val); cfMatrixDFree(&vec);
}

int main(void) {
    int a[] = {5, 1, 4, 2, 3}, x;
    cfArraySort(a, 5);
    assert(cfArrayIsSorted(a, 5) && cfArrayBinarySearch(a, 5, 4) == 3);
    assert(cfArraySum(a, 5) == 15 && cfArrayProd(a, 5) == 120);

    cf_list l;
    assert(cfListInit(&l, 0));
    for (int i = 4; i >= 1; i--) assert(cfListAdd(&l, i));
    assert(NEAR(cfStatMean(&l), 2.5) && NEAR(cfStatVariance(&l), 1.25));
    assert(cfStatRange(&l) == 3 && cfStatRank(&l, 3) == 3);
    cfListFree(&l);

    cf_stack s;
    assert(cfStackInit(&s, 1) && cfStackPush(&s, -1) && !cfStackPush(&s, 2));
    assert(cfStackPop(&s, &x) && x == -1 && !cfStackPop(&s, &x));
    cfStackFree(&s);

    cf_queue q;
    assert(cfQueueInit(&q, 2));
    for (int i = 0; i < 10; i++)
        assert(cfQueueEnqueue(&q, i) && cfQueueDequeue(&q, &x) && x == i);
    cfQueueFree(&q);

    cf_deque d;
    assert(cfDequeInit(&d, 2) && cfDequePushFront(&d, 1) && cfDequePushBack(&d, 2));
    assert(cfDequePopBack(&d, &x) && x == 2);
    cfDequeFree(&d);

    cf_hashset h;
    cfHashSetInit(&h);
    assert(cfHashSetInsert(&h, 1) && cfHashSetInsert(&h, 102));
    assert(cfHashSetRemove(&h, 1) && cfHashSetContains(&h, 102));
    assert(!cfHashSetInsert(&h, 102));

    char buf[16] = "  hi there  ";
    cfStrTrim(buf);
    assert(!strcmp(buf, "hi there"));
    assert(cfStrReplace(buf, sizeof buf, "hi", "hello") && !strcmp(buf, "hello there"));
    assert(!cfStrReplace(buf, sizeof buf, "hello", "a very long greeting"));
    assert(cfStrCount(buf, "e") == 3 && cfStrCount(buf, "") == 0);
    cfStrTrim(strcpy(buf, "   "));
    assert(buf[0] == '\0');

    cf_root r[3];
    assert(cfSolveCubic(1, -6, 11, -6, r) == 3);
    assert(NEAR(r[0].re + r[1].re + r[2].re, 6) && NEAR(r[0].re * r[1].re * r[2].re, 6));

    cf_matrix m;
    assert(cfMatrixInit(&m, 2, 3));
    cfMatrixArrange(&m, 1, 6, 1);
    assert(cfMatrixRank(&m) == 2 && !cfMatrixGet(&m, 2, 0, &x));
    cfMatrixFree(&m);
    assert(cfMatrixInit(&m, 3, 3));
    int v[] = {0, 2, 1, 1, 0, 0, 0, 0, 4};
    for (int i = 0; i < 9; i++) m.arr[i / 3][i % 3] = v[i];
    assert(cfMatrixDeterminant(&m) == -8);
    cf_matrixd inv = cfMatrixInverse(&m);
    assert(inv.arr && NEAR(inv.arr[1][0], 0.5));
    cfMatrixDFree(&inv);
    cfMatrixArrange(&m, 1, 9, 1);
    inv = cfMatrixInverse(&m);
    assert(!inv.arr && cfMatrixRank(&m) == 2);
    cfMatrixFree(&m);

    checkEigen(2, (double[]){2, 0, 0, 3});
    checkEigen(2, (double[]){2, 1, 1, 2});
    checkEigen(3, (double[]){1, 0, 0, 0, 1, 0, 0, 0, 1});
    checkEigen(3, (double[]){2, 0, 0, 0, 2, 0, 0, 0, 5});
    checkEigen(3, (double[]){2, 1, 0, 1, 2, 0, 0, 0, 3});

    puts("All tests passed");
    return 0;
}
