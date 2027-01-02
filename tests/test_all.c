#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "cforge.h"

#define NEAR(a, b) (fabs((a) - (b)) < 1e-6)

static void checkEigen(int n, const double *v) {
    cf_matrixd m;
    assert(matrixDInit(&m, n, n));
    for (int i = 0; i < n * n; i++) m.arr[i / n][i % n] = v[i];
    cf_matrixd val = matrixDEigenvalues(&m), vec = matrixDEigenvectors(&m);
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
        assert(matrixDRank(&vec) == 3);
    matrixDFree(&m); matrixDFree(&val); matrixDFree(&vec);
}

int main(void) {
    int a[] = {5, 1, 4, 2, 3}, x;
    arraySort(a, 5);
    assert(arrayIsSorted(a, 5) && arrayBinarySearch(a, 5, 4) == 3);
    assert(arraySum(a, 5) == 15 && arrayProd(a, 5) == 120);

    cf_list l;
    assert(listInit(&l, 0));
    for (int i = 4; i >= 1; i--) assert(listAdd(&l, i));
    assert(NEAR(statMean(&l), 2.5) && NEAR(statVariance(&l), 1.25));
    assert(statRange(&l) == 3 && statRank(&l, 3) == 3);
    listFree(&l);

    cf_stack s;
    assert(stackInit(&s, 1) && stackPush(&s, -1) && !stackPush(&s, 2));
    assert(stackPop(&s, &x) && x == -1 && !stackPop(&s, &x));
    stackFree(&s);

    cf_queue q;
    assert(queueInit(&q, 2));
    for (int i = 0; i < 10; i++)
        assert(queueEnqueue(&q, i) && queueDequeue(&q, &x) && x == i);
    queueFree(&q);

    cf_deque d;
    assert(dequeInit(&d, 2) && dequePushFront(&d, 1) && dequePushBack(&d, 2));
    assert(dequePopBack(&d, &x) && x == 2);
    dequeFree(&d);

    cf_hashset h;
    hashSetInit(&h);
    assert(hashSetInsert(&h, 1) && hashSetInsert(&h, 102));
    assert(hashSetRemove(&h, 1) && hashSetContains(&h, 102));
    assert(!hashSetInsert(&h, 102));

    char buf[16] = "  hi there  ";
    strTrim(buf);
    assert(!strcmp(buf, "hi there"));
    assert(strReplace(buf, sizeof buf, "hi", "hello") && !strcmp(buf, "hello there"));
    assert(!strReplace(buf, sizeof buf, "hello", "a very long greeting"));
    assert(strCount(buf, "e") == 3 && strCount(buf, "") == 0);
    strTrim(strcpy(buf, "   "));
    assert(buf[0] == '\0');

    cf_root r[3];
    assert(solveCubic(1, -6, 11, -6, r) == 3);
    assert(NEAR(r[0].re + r[1].re + r[2].re, 6) && NEAR(r[0].re * r[1].re * r[2].re, 6));

    cf_matrix m;
    assert(matrixInit(&m, 2, 3));
    matrixArrange(&m, 1, 6, 1);
    assert(matrixRank(&m) == 2 && !matrixGet(&m, 2, 0, &x));
    matrixFree(&m);
    assert(matrixInit(&m, 3, 3));
    int v[] = {0, 2, 1, 1, 0, 0, 0, 0, 4};
    for (int i = 0; i < 9; i++) m.arr[i / 3][i % 3] = v[i];
    assert(matrixDeterminant(&m) == -8);
    cf_matrixd inv = matrixInverse(&m);
    assert(inv.arr && NEAR(inv.arr[1][0], 0.5));
    matrixDFree(&inv);
    matrixArrange(&m, 1, 9, 1);
    inv = matrixInverse(&m);
    assert(!inv.arr && matrixRank(&m) == 2);
    matrixFree(&m);

    checkEigen(2, (double[]){2, 0, 0, 3});
    checkEigen(2, (double[]){2, 1, 1, 2});
    checkEigen(3, (double[]){1, 0, 0, 0, 1, 0, 0, 0, 1});
    checkEigen(3, (double[]){2, 0, 0, 0, 2, 0, 0, 0, 5});
    checkEigen(3, (double[]){2, 1, 0, 1, 2, 0, 0, 0, 3});

    puts("All tests passed");
    return 0;
}
