#include <stdio.h>
#include <stdlib.h>
#include "cforge/matrix.h"

static const cf_matrix NONE = {NULL, 0, 0};

int cfMatrixInit(cf_matrix *m, int rows, int cols) {
    *m = NONE;
    if (rows <= 0 || cols <= 0) return 0;
    int **a = calloc((size_t)rows, sizeof *a);
    if (!a) return 0;
    *m = (cf_matrix){a, rows, cols};
    for (int i = 0; i < rows; i++)
        if (!(a[i] = calloc((size_t)cols, sizeof **a))) { cfMatrixFree(m); return 0; }
    return 1;
}

void cfMatrixFree(cf_matrix *m) {
    if (m->arr) for (int i = 0; i < m->rows; i++) free(m->arr[i]);
    free(m->arr);
    *m = NONE;
}

static int inside(const cf_matrix *m, int r, int c) {
    return r >= 0 && r < m->rows && c >= 0 && c < m->cols;
}

int cfMatrixGet(const cf_matrix *m, int r, int c, int *out) {
    if (!inside(m, r, c)) return 0;
    *out = m->arr[r][c];
    return 1;
}

int cfMatrixSet(cf_matrix *m, int r, int c, int v) {
    if (!inside(m, r, c)) return 0;
    m->arr[r][c] = v;
    return 1;
}

int cfMatrixRead(cf_matrix *m) {
    for (int i = 0; i < m->rows; i++)
        for (int j = 0; j < m->cols; j++) {
            printf("Element [%d][%d]: ", i, j);
            if (scanf("%d", &m->arr[i][j]) != 1) return 0;
        }
    return 1;
}

void cfMatrixPrint(const cf_matrix *m) {
    for (int i = 0; i < m->rows; i++) {
        for (int j = 0; j < m->cols; j++) printf("%d ", m->arr[i][j]);
        printf("\n");
    }
}

void cfMatrixFill(cf_matrix *m, int v) {
    for (int i = 0; i < m->rows; i++)
        for (int j = 0; j < m->cols; j++) m->arr[i][j] = v;
}

void cfMatrixIdentity(cf_matrix *m) {
    for (int i = 0; i < m->rows; i++)
        for (int j = 0; j < m->cols; j++) m->arr[i][j] = i == j;
}

void cfMatrixArrange(cf_matrix *m, int start, int end, int step) {
    long long v = start;
    for (int i = 0; i < m->rows; i++)
        for (int j = 0; j < m->cols; j++, v += step) {
            if (step >= 0 ? v > end : v < end) return;
            m->arr[i][j] = (int)v;
        }
}

static cf_matrix combine(const cf_matrix *a, const cf_matrix *b, int sign) {
    cf_matrix r = NONE;
    if (a->rows != b->rows || a->cols != b->cols || !cfMatrixInit(&r, a->rows, a->cols))
        return r;
    for (int i = 0; i < r.rows; i++)
        for (int j = 0; j < r.cols; j++) r.arr[i][j] = a->arr[i][j] + sign * b->arr[i][j];
    return r;
}

cf_matrix cfMatrixAdd(const cf_matrix *a, const cf_matrix *b) { return combine(a, b, 1); }
cf_matrix cfMatrixSub(const cf_matrix *a, const cf_matrix *b) { return combine(a, b, -1); }

cf_matrix cfMatrixMul(const cf_matrix *a, const cf_matrix *b) {
    cf_matrix r = NONE;
    if (a->cols != b->rows || !cfMatrixInit(&r, a->rows, b->cols)) return r;
    for (int i = 0; i < r.rows; i++)
        for (int j = 0; j < r.cols; j++)
            for (int k = 0; k < a->cols; k++) r.arr[i][j] += a->arr[i][k] * b->arr[k][j];
    return r;
}

cf_matrix cfMatrixTranspose(const cf_matrix *m) {
    cf_matrix r;
    if (!cfMatrixInit(&r, m->cols, m->rows)) return r;
    for (int i = 0; i < m->rows; i++)
        for (int j = 0; j < m->cols; j++) r.arr[j][i] = m->arr[i][j];
    return r;
}

/* Bareiss algorithm: exact integer determinant while values fit. */
long long cfMatrixDeterminant(const cf_matrix *m) {
    int n = m->rows;
    if (n != m->cols || n <= 0) return 0;
    long long *a = malloc((size_t)n * (size_t)n * sizeof *a), prev = 1, det = 0;
    if (!a) return 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) a[i * n + j] = m->arr[i][j];
    int sign = 1;
    for (int k = 0; k < n - 1; k++) {
        if (a[k * n + k] == 0) {
            int p = k + 1;
            while (p < n && a[p * n + k] == 0) p++;
            if (p == n) goto done;
            for (int j = 0; j < n; j++) {
                long long t = a[k * n + j]; a[k * n + j] = a[p * n + j]; a[p * n + j] = t;
            }
            sign = -sign;
        }
        for (int i = k + 1; i < n; i++)
            for (int j = k + 1; j < n; j++)
                a[i * n + j] = (a[i * n + j] * a[k * n + k]
                              - a[i * n + k] * a[k * n + j]) / prev;
        prev = a[k * n + k];
    }
    det = sign * a[n * n - 1];
done:
    free(a);
    return det;
}

long long cfMatrixTrace(const cf_matrix *m) {
    long long s = 0;
    if (m->rows == m->cols) for (int i = 0; i < m->rows; i++) s += m->arr[i][i];
    return s;
}

cf_matrix cfMatrixAdjoint(const cf_matrix *m) {
    int n = m->rows;
    cf_matrix adj = NONE, sub;
    if (n != m->cols || !cfMatrixInit(&adj, n, n)) return adj;
    if (n == 1) { adj.arr[0][0] = 1; return adj; }
    if (!cfMatrixInit(&sub, n - 1, n - 1)) { cfMatrixFree(&adj); return adj; }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            for (int r = 0; r < n - 1; r++)
                for (int c = 0; c < n - 1; c++)
                    sub.arr[r][c] = m->arr[r + (r >= i)][c + (c >= j)];
            adj.arr[j][i] = (int)(((i + j) % 2 ? -1 : 1) * cfMatrixDeterminant(&sub));
        }
    cfMatrixFree(&sub);
    return adj;
}

static cf_matrixd toDouble(const cf_matrix *m) {
    cf_matrixd r;
    if (!cfMatrixDInit(&r, m->rows, m->cols)) return r;
    for (int i = 0; i < m->rows; i++)
        for (int j = 0; j < m->cols; j++) r.arr[i][j] = m->arr[i][j];
    return r;
}

cf_matrixd cfMatrixInverse(const cf_matrix *m) {
    cf_matrixd d = toDouble(m), inv = {NULL, 0, 0};
    if (d.arr) inv = cfMatrixDInverse(&d);
    cfMatrixDFree(&d);
    return inv;
}

int cfMatrixRank(const cf_matrix *m) {
    cf_matrixd d = toDouble(m);
    if (!d.arr) return -1;
    int r = cfMatrixDRank(&d);
    cfMatrixDFree(&d);
    return r;
}
